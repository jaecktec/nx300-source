/*
 * Copyright (C) 2011 Samsung Electronics
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. AND ITS CONTRIBUTORS ``AS IS''
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL APPLE INC. OR ITS CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "GestureProcessor.h"

#include "ewk_util.h"
#include <Elementary.h>
#include <WebCore/IntSize.h>
#include <WebCore/IntPoint.h>

using namespace WebCore;

namespace WebKit {

class SmoothAlgorithm {
public:
    static PassOwnPtr<SmoothAlgorithm> create()
    {
        return adoptPtr(new SmoothAlgorithm());
    }

    void initialize()
    {
        m_lastIndex = -1;
        m_count = 0;
    }

    void save(int x, int y, double timestamp)
    {
        int index = (m_lastIndex + 1) % s_historySize;
        m_lastIndex = index;
        m_data[index].x = x;
        m_data[index].y = y;
        m_data[index].timestamp = timestamp;
        if (m_count < s_historySize)
            m_count++;
    }

    // Raw move data's updating term can be short and long(it is not smooth),
    // so this code makes virtual move data to make data smooth
    // when user want to get current move data.
    void getCurrentPoint(IntPoint& point, double eventPropagationTime)
    {
        if (!m_count)
            return;

        struct {
            int x, y;
            double t;
        } pos[s_historySize];
        double currentTime = ecore_time_get() - eventPropagationTime;

        // get data from history.
        int historyIndex = m_lastIndex;
        for (int i = 0; i < m_count; i++, historyIndex--) {
            historyIndex = (historyIndex < 0) ? historyIndex + s_historySize : historyIndex;
            pos[i].x = m_data[historyIndex].x;
            pos[i].y = m_data[historyIndex].y;
            pos[i].t = currentTime - m_data[historyIndex].timestamp;
        }

        // get sum of data with weighting.
        int xSum = pos[0].x;
        int ySum = pos[0].y;
        int sumCount = 1;
        double interval = s_timeInterval;
        int posIndex = 0;
        for (int i = 1; i < m_count && posIndex < m_count; i++) {
            // add weighting.
            while ((posIndex < m_count) && (pos[posIndex].t < interval * i))
                posIndex++;

            // sum pos data.
            if (posIndex < m_count) {
                xSum += pos[posIndex].x;
                ySum += pos[posIndex].y;
                sumCount++;
            }
        }

        point = IntPoint(xSum / sumCount, ySum / sumCount);
    }

private:
    static const int s_historySize = 10;
    static const float s_timeInterval;

private:
    SmoothAlgorithm()
    {
        initialize();
    }

    int m_lastIndex;
    int m_count;
    struct {
        int x;
        int y;
        double timestamp;
    } m_data[s_historySize];
};
const float SmoothAlgorithm::s_timeInterval = 0.008; // second

const double GestureProcessor::s_thumbscrollMomentumThreshold = 400;
#if ENABLE(TIZEN_SMART_ZOOM)
const float GestureProcessor::s_cosine[s_numberOfCosineValue] =
{ 1.0f, 0.99f, 0.96f, 0.93f, 0.88f, 0.82f, 0.75f, 0.67f, 0.59f, 0.5f, 0.41f, 0.33f, 0.25f, 0.18f, 0.12f, 0.07f, 0.01f, 0.0f };
#endif

GestureProcessor::GestureProcessor(PageClientImpl* pageClientImpl)
    : m_pageClientImpl(pageClientImpl)
    , m_enableGesture(false)
    , m_focusTimer(0)
    , m_pressedPoint()
    , m_isTapDelayed(false)
    , m_holdHorizontalPanning(false)
    , m_holdVerticalPanning(false)
    , m_lastPoint()
    , m_currentPoint()
    , m_panAnimator(0)
    , m_currentMomentum()
    , m_flickIndex(0)
    , m_flickAnimator(0)
#if ENABLE(TIZEN_PINCH_ZOOM) || ENABLE(TIZEN_SMART_ZOOM)
    , m_isZoomed(false)
    , m_baseScaleFactor(0)
    , m_newScaleFactor(0)
    , m_baseScrollPosition()
    , m_basisPoint()
    , m_zoomAnimator(0)
#endif
#if ENABLE(TIZEN_SMART_ZOOM)
    , m_smartSelectionScaleFactor(0)
    , m_smartSelectionIndex(0)
    , m_useSmartSelection(true)
#endif
#if USE_SMOOTH_MOVE
    , m_eventPropagationTime(0)
    , m_smoothAlgorithm(SmoothAlgorithm::create())
#endif
{
    ASSERT(m_pageClientImpl);

    m_gestureObject = elm_gesture_layer_add(m_pageClientImpl->viewWidget());
    elm_gesture_layer_hold_events_set(m_gestureObject, true);
    elm_gesture_layer_attach(m_gestureObject, m_pageClientImpl->viewWidget());
    ecore_animator_frametime_set(1.0 / s_defaultFramerate); // it should be done in the application??
    elm_config_scroll_thumbscroll_momentum_threshold_set(s_thumbscrollMomentumThreshold);
    initializeCallbacks();
}

GestureProcessor::~GestureProcessor()
{
    if (m_gestureObject)
        evas_object_del(m_gestureObject);

    if (m_focusTimer)
        ecore_timer_del(m_focusTimer);
    if (m_panAnimator)
        ecore_animator_del(m_panAnimator);
    if (m_flickAnimator)
        ecore_animator_del(m_flickAnimator);
#if ENABLE(TIZEN_PINCH_ZOOM) || ENABLE(TIZEN_SMART_ZOOM)
    if (m_zoomAnimator)
        ecore_animator_del(m_zoomAnimator);
#endif

    evas_object_event_callback_del(m_pageClientImpl->viewWidget(), EVAS_CALLBACK_MOUSE_DOWN, onMouseDown);
    evas_object_event_callback_del(m_pageClientImpl->viewWidget(), EVAS_CALLBACK_MOUSE_MOVE, onMouseMove);
}

void GestureProcessor::initializeCallbacks()
{
    // Add gesture callbacks.
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_N_TAPS, ELM_GESTURE_STATE_START, onTapStart, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_N_TAPS, ELM_GESTURE_STATE_ABORT, onTapAbort, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_N_TAPS, ELM_GESTURE_STATE_END, onTapEnd, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_N_LONG_TAPS, ELM_GESTURE_STATE_START, onLongTapStart, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_N_LONG_TAPS, ELM_GESTURE_STATE_END, onLongTapEnd, this);

    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_MOMENTUM, ELM_GESTURE_STATE_START, onMomentumStart, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_MOMENTUM, ELM_GESTURE_STATE_MOVE, onMomentumMove, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_MOMENTUM, ELM_GESTURE_STATE_END, onMomentumEnd, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_MOMENTUM, ELM_GESTURE_STATE_ABORT, onMomentumAbort, this);

#if ENABLE(TIZEN_PINCH_ZOOM)
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_ZOOM, ELM_GESTURE_STATE_START, onZoomStart, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_ZOOM, ELM_GESTURE_STATE_MOVE, onZoomMove, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_ZOOM, ELM_GESTURE_STATE_END, onZoomEnd, this);
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_ZOOM, ELM_GESTURE_STATE_ABORT, onZoomAbort, this);
#endif

#if ENABLE(TIZEN_SMART_ZOOM)
    elm_gesture_layer_cb_set(m_gestureObject, ELM_GESTURE_N_DOUBLE_TAPS, ELM_GESTURE_STATE_END, onDoubleTapEnd, this);
#endif

    // add evas callbacks.
    evas_object_event_callback_add(m_pageClientImpl->viewWidget(), EVAS_CALLBACK_MOUSE_DOWN, onMouseDown, this);
    evas_object_event_callback_add(m_pageClientImpl->viewWidget(), EVAS_CALLBACK_MOUSE_MOVE, onMouseMove, this);
}

void GestureProcessor::setPressedPoint(int x, int y)
{
    m_currentPoint = m_pressedPoint = IntPoint(x, y);
}

void GestureProcessor::setEnableGesture(bool enable)
{
    m_enableGesture = enable;
    if (!enable) {
        // stop pan animator.
        if (m_panAnimator) {
            ecore_animator_del(m_panAnimator);
            m_panAnimator = 0;
        }
        // stop flick animator.
        if (m_flickAnimator) {
            ecore_animator_del(m_flickAnimator);
            m_flickAnimator = 0;
        }
#if ENABLE(TIZEN_PINCH_ZOOM) || ENABLE(TIZEN_SMART_ZOOM)
        // stop zoom animator.
        if (m_zoomAnimator) {
            ecore_animator_del(m_zoomAnimator);
            m_zoomAnimator = 0;
        }
#endif
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
        m_pageClientImpl->setGestureState(PageClientImpl::GestureInactive);
#endif
    }
}

Evas_Event_Flags GestureProcessor::onTapStart(void* data, void* eventInfo)
{
    Elm_Gesture_Taps_Info* event = static_cast<Elm_Gesture_Taps_Info*>(eventInfo);
    //printf("[tap start]: [x, y]=[%d, %d], n[%d], timestamp[%d]\n", event->x, event->y, event->n, event->timestamp);

    GestureProcessor* gestureProcessor = static_cast<GestureProcessor*>(data);
    gestureProcessor->setPressedPoint(event->x, event->y);
    gestureProcessor->setIsTapDelayed(false);
    gestureProcessor->startFocusTimer();

    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onTapAbort(void* data, void* eventInfo)
{
    //Elm_Gesture_Taps_Info* event = static_cast<Elm_Gesture_Taps_Info*>(eventInfo);
    //printf("[tap abort]: [x, y]=[%d, %d], n[%d], timestamp[%d]\n", event->x, event->y, event->n, event->timestamp);

    // Process tap when touch is finished
    // if page is not scrolled and tap is aborted with small momentum.
    GestureProcessor* gestureProcessor = static_cast<GestureProcessor*>(data);
    gestureProcessor->setIsTapDelayed(true);

    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onTapEnd(void* data, void* eventInfo)
{
    Elm_Gesture_Taps_Info* event = static_cast<Elm_Gesture_Taps_Info*>(eventInfo);
    //printf("[tap end]: [x, y]=[%d, %d], n[%d], timestamp[%d]\n", event->x, event->y, event->n, event->timestamp);

    // Process tap if the number of fingers is one.
    if (event->n == 1)
        static_cast<GestureProcessor*>(data)->processTap(event->x, event->y, event->timestamp);

    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onLongTapStart(void* data, void* eventInfo)
{
    Elm_Gesture_Taps_Info* event = static_cast<Elm_Gesture_Taps_Info*>(eventInfo);
    //printf("[long tap start]: [x, y]=[%d, %d], n[%d], timestamp[%d]\n", event->x, event->y, event->n, event->timestamp);

    GestureProcessor* gestureProcessor = static_cast<GestureProcessor*>(data);
    // We have to check page is panned or not because long tap is occured even though finger is moved.
    if (!gestureProcessor->isPanned()) {
        gestureProcessor->setIsTapDelayed(false);
        if (event->n == 1) {
            gestureProcessor->processLongTap(event->x, event->y, event->timestamp);
            gestureProcessor->clearFocus();
        }
    }

    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onLongTapEnd(void* data, void* eventInfo)
{
    Elm_Gesture_Taps_Info* event = static_cast<Elm_Gesture_Taps_Info*>(eventInfo);
    //printf("[tap end]: [x, y]=[%d, %d], n[%d], timestamp[%d]\n", event->x, event->y, event->n, event->timestamp);

    if (event->n == 1) {
        GestureProcessor* processor = static_cast<GestureProcessor*>(data);
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
        if (processor->m_pageClientImpl->isTextSelectionLongTap())
            processor->finishLongTap(IntPoint(event->x, event->y));
#endif
    }
    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onMomentumStart(void* data, void* eventInfo)
{
    Elm_Gesture_Momentum_Info* event = static_cast<Elm_Gesture_Momentum_Info*>(eventInfo);
    //printf("[momentum start]: [x1, y1]=[%d, %d], [x2, y2]=[%d, %d], [mx, my]=[%d, %d], [tx, ty]=[%d, %d], n=[%d]\n",
    //        event->x1, event->y1, event->x2, event->y2, event->mx, event->my, event->tx, event->ty, event->n);

    // Start panning if the number of fingers is one.
    if (event->n == 1)
        static_cast<GestureProcessor*>(data)->initializePan(IntPoint(event->x2, event->y2));
    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onMomentumMove(void* data, void* eventInfo)
{
    Elm_Gesture_Momentum_Info* event = static_cast<Elm_Gesture_Momentum_Info*>(eventInfo);
    //printf("[momentum  move]: [x1, y1]=[%d, %d], [x2, y2]=[%d, %d], [mx, my]=[%d, %d], [tx, ty]=[%d, %d]\n",
    //        event->x1, event->y1, event->x2, event->y2, event->mx, event->my, event->tx, event->ty);

    // Update current point if the number of fingers is one.
    if (event->n == 1)
        static_cast<GestureProcessor*>(data)->updatePanInformation(IntPoint(event->x2, event->y2), IntPoint(event->mx, event->my));
    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onMomentumEnd(void* data, void* eventInfo)
{
    Elm_Gesture_Momentum_Info* event = static_cast<Elm_Gesture_Momentum_Info*>(eventInfo);
    //printf("[momentum   end]: [x1, y1]=[%d, %d], [x2, y2]=[%d, %d], [mx, my]=[%d, %d], [tx, ty]=[%d, %d]\n",
    //        event->x1, event->y1, event->x2, event->y2, event->mx, event->my, event->tx, event->ty);

    if (event->n == 1) { // Number of fingers
        GestureProcessor* processor = static_cast<GestureProcessor*>(data);
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
        if (processor->m_pageClientImpl->isTextSelectionLongTap())
            processor->finishLongTap(IntPoint(event->x2, event->y2));
#endif
        // Stop panning
        processor->finishPan(true);
    }
    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onMomentumAbort(void* data, void* eventInfo)
{
    Elm_Gesture_Momentum_Info* event = static_cast<Elm_Gesture_Momentum_Info*>(eventInfo);
    //printf("[momentum abort]: [x1, y1]=[%d, %d], [x2, y2]=[%d, %d], [mx, my]=[%d, %d], [tx, ty]=[%d, %d]\n",
    //        event->x1, event->y1, event->x2, event->y2, event->mx, event->my, event->tx, event->ty);

    if (event->n == 1) { // Number of fingers
        GestureProcessor* processor = static_cast<GestureProcessor*>(data);
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
        if (processor->m_pageClientImpl->isTextSelectionLongTap())
            processor->finishLongTap(IntPoint(event->x2, event->y2));
#endif
        // Stop panning
        processor->finishPan(false);
    }
    return EVAS_EVENT_FLAG_NONE;
}

Eina_Bool GestureProcessor::focusTimerCallback(void* data)
{
    static_cast<GestureProcessor*>(data)->setFocus();
    return ECORE_CALLBACK_CANCEL;
}

Eina_Bool GestureProcessor::panAnimatorCallback(void* data)
{
    static_cast<GestureProcessor*>(data)->processPan();
    return ECORE_CALLBACK_RENEW;
}

Eina_Bool GestureProcessor::flickAnimatorCallback(void* data)
{
    return static_cast<GestureProcessor*>(data)->processFlick();
}

void GestureProcessor::onMouseDown(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    Evas_Event_Mouse_Down* event = static_cast<Evas_Event_Mouse_Down*>(eventInfo);
    static_cast<GestureProcessor*>(data)->setEventPropagationTime(ecore_loop_time_get() - ((double)event->timestamp / 1000.0));
}

void GestureProcessor::onMouseMove(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    Evas_Event_Mouse_Move* event = static_cast<Evas_Event_Mouse_Move*>(eventInfo);
    GestureProcessor* gestureProcessor = static_cast<GestureProcessor*>(data);

#if USE_SMOOTH_MOVE
    if (gestureProcessor->panAnimator())
        gestureProcessor->smoothMove()->save(event->cur.canvas.x, event->cur.canvas.y, event->timestamp / 1000.0);
#endif
}

void GestureProcessor::startFocusTimer()
{
    if (m_focusTimer)
        ecore_timer_del(m_focusTimer);
    m_focusTimer = ecore_timer_add((double)s_focusTimerTime/1000.0, focusTimerCallback, this);
}

void GestureProcessor::clearFocus()
{
    if (m_focusTimer)
        ecore_timer_del(m_focusTimer);
    m_focusTimer = 0;
    //FIXME: clearFocus affects IME operation.
    //m_pageClientImpl->page()->setFocusToNodeAtPoint(IntPoint(-1, -1));
}

void GestureProcessor::setFocus()
{
    m_focusTimer = 0;
    if (!m_enableGesture)
        return;

    int x, y;
    evas_pointer_canvas_xy_get(evas_object_evas_get(m_pageClientImpl->viewWidget()), &x, &y);
    Evas_Point viewPosition = {0, 0};
    evas_object_geometry_get(m_pageClientImpl->viewWidget(), &viewPosition.x, &viewPosition.y, 0, 0);
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    float revertScale = 1 / m_pageClientImpl->scaleFactor();
    IntPoint scrollPosition = m_pageClientImpl->scrollPosition();
    x = (scrollPosition.x() + (x - viewPosition.x)) * revertScale;
    y = (scrollPosition.y() + (y - viewPosition.y)) * revertScale;
#else
    x -= viewPosition.x;
    y -= viewPosition.y;
#endif
    m_pageClientImpl->page()->setFocusToNodeAtPoint(IntPoint(x, y));
}

void GestureProcessor::processTap(int x, int y, unsigned int timestamp)
{
    if (!m_enableGesture)
        return;

    m_gestureClient.click(m_pageClientImpl, m_pressedPoint, IntPoint(x, y), timestamp);
    clearFocus();
}

void GestureProcessor::processLongTap(int x, int y, unsigned int timestamp)
{
    if (!m_enableGesture)
        return;

    m_gestureClient.longTap(m_pageClientImpl, IntPoint(x, y), timestamp);
    // clear focus for long tap.
    //FIXME: clearFocus affects IME operation.
    //m_pageClientImpl->page()->setFocusToNodeAtPoint(IntPoint(-1, -1));
}

void GestureProcessor::moveLongTap(const IntPoint& point)
{
    if (!m_enableGesture)
        return;

    m_gestureClient.longTapMove(m_pageClientImpl, point);
}

void GestureProcessor::finishLongTap(const IntPoint& point)
{
    if (!m_enableGesture)
        return;

    m_gestureClient.longTapEnd(m_pageClientImpl, point);
}

void GestureProcessor::processDelayedTap(int x, int y, unsigned int timestamp)
{
#if ENABLE(TIZEN_PINCH_ZOOM) || ENABLE(TIZEN_SMART_ZOOM)
    if (m_isTapDelayed && !isPanned() && !m_isZoomed)
#else
    if (m_isTapDelayed && !isPanned())
#endif
        processTap(x, y, timestamp);
    clearFocus();
}

bool GestureProcessor::isPanned()
{
    int xDistance = m_pressedPoint.x() - m_currentPoint.x();
    int yDistance = m_pressedPoint.y() - m_currentPoint.y();
    if ((xDistance * xDistance + yDistance * yDistance) < s_tapThreshold)
        return false;
    else
        return true;
}

void GestureProcessor::initializePan(const IntPoint& point)
{
    // stop flick.
    if (m_flickAnimator) {
        ecore_animator_del(m_flickAnimator);
        m_flickAnimator = 0;
    }

    // start pan.
    m_gestureClient.clearEdges();
    m_lastPoint = m_currentPoint = point;
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    m_pageClientImpl->setGestureState(PageClientImpl::GestureInactive);
#endif
    if (m_panAnimator)
        ecore_animator_del(m_panAnimator);
    m_panAnimator = ecore_animator_add(panAnimatorCallback, this);

#if USE_SMOOTH_MOVE
    // initialize smart move history.
    m_smoothAlgorithm->initialize();
#endif
}

void GestureProcessor::processPan()
{
    if (!m_enableGesture)
        return;

#if USE_SMOOTH_MOVE
    m_smoothAlgorithm->getCurrentPoint(m_currentPoint, m_eventPropagationTime);
#endif
    int deltaX = m_lastPoint.x() - m_currentPoint.x();
    int deltaY = m_lastPoint.y() - m_currentPoint.y();

    if (deltaX || deltaY) {
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
        if (m_pageClientImpl->isTextSelectionLongTap())
            moveLongTap(m_currentPoint);
        else {
#endif
            if (m_gestureClient.pan(m_pageClientImpl, deltaX, deltaY)) {
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
                m_pageClientImpl->setGestureState(PageClientImpl::GesturePanning);
#endif
                clearFocus();
            }
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
        }
#endif
        // update lastPoint with currentPoint.
        m_lastPoint = m_currentPoint;
    }
}

void GestureProcessor::updatePanInformation(const IntPoint& point, const IntPoint& momentum)
{
    m_currentPoint = point;
    m_currentMomentum = momentum;

    // If panAnimator is not running, we have to restart panning.
    if (m_enableGesture && !m_panAnimator)
        initializePan(point);
}

void GestureProcessor::finishPan(bool doFlick)
{
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    m_pageClientImpl->setGestureState(PageClientImpl::GestureInactive);
#endif

    // stop panning.
    if (m_panAnimator) {
        ecore_animator_del(m_panAnimator);
        m_panAnimator = 0;
    }

    // start flick.
    if (doFlick && m_enableGesture) {
        //printf("frametime[%lf], [mx, my] = [%lf, %lf]\n", frametime, priv->flick.mxPerFrame, priv->flick.myPerFrame);
        m_flickIndex = 0;
        if (m_currentMomentum.x() || m_currentMomentum.y()) {
            if (m_flickAnimator)
                ecore_animator_del(m_flickAnimator);
            m_flickAnimator = ecore_animator_add(flickAnimatorCallback, this);
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
            m_pageClientImpl->setGestureState(PageClientImpl::GestureFlicking);
#endif
        }
    }
}

bool GestureProcessor::processFlick()
{
    if (!m_enableGesture)
        return false;

    // calculate deltaX, deltaY.
    double frametime = ecore_animator_frametime_get();
    double velocity = ewk_util_velocity_easeinoutcubic(s_defaultFramerate, m_flickIndex);
    Evas_Coord deltaX = -1 * m_currentMomentum.x() * frametime * velocity;
    Evas_Coord deltaY = -1 * m_currentMomentum.y() * frametime * velocity;
    m_flickIndex++;

    // stop flicking if deltaX and deltaY are zero, scroll otherwise.
    if (!deltaX && !deltaY) {
        m_flickAnimator = 0;
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
        m_pageClientImpl->setGestureState(PageClientImpl::GestureInactive);
#endif
        return false;

    } else {
        m_gestureClient.flick(m_pageClientImpl, deltaX, deltaY);
        return true;
    }
}

#if ENABLE(TIZEN_PINCH_ZOOM)
Evas_Event_Flags GestureProcessor::onZoomStart(void* data, void* eventInfo)
{
    Elm_Gesture_Zoom_Info* event = static_cast<Elm_Gesture_Zoom_Info*>(eventInfo);
    GestureProcessor* gestureProcessor = static_cast<GestureProcessor*>(data);
    //printf("[zoom start]: [x, y] = [%d, %d], radius[%d], zoom[%lf]\n", event->x, event->y, event->radius, event->zoom);
    gestureProcessor->initializeZoom(event->x, event->y);
    gestureProcessor->clearFocus();
    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onZoomMove(void* data, void* eventInfo)
{
    Elm_Gesture_Zoom_Info* event = static_cast<Elm_Gesture_Zoom_Info*>(eventInfo);
    //printf("[zoom  move]:  [x, y] = [%d, %d], radius[%d], zoom[%lf]\n", event->x, event->y, event->radius, event->zoom);
    // update newScaleFactor and centerPoint.
    static_cast<GestureProcessor*>(data)->updateZoomInformation(event->zoom, IntPoint(event->x, event->y));
    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onZoomEnd(void* data, void* eventInfo)
{
    //Elm_Gesture_Zoom_Info* event = static_cast<Elm_Gesture_Zoom_Info*>(eventInfo);
    //printf("[zoom   end]:   [x, y] = [%d, %d], radius[%d], zoom[%lf]\n", event->x, event->y, event->radius, event->zoom);
    static_cast<GestureProcessor*>(data)->finishZoom();
    return EVAS_EVENT_FLAG_NONE;
}

Evas_Event_Flags GestureProcessor::onZoomAbort(void* data, void* eventInfo)
{
    //Elm_Gesture_Zoom_Info* event = static_cast<Elm_Gesture_Zoom_Info*>(eventInfo);
    //printf("[zoom abort]:   [x, y] = [%d, %d], radius[%d], zoom[%lf]\n", event->x, event->y, event->radius, event->zoom);
    static_cast<GestureProcessor*>(data)->finishZoom();
    return EVAS_EVENT_FLAG_NONE;
}

Eina_Bool GestureProcessor::zoomAnimatorCallback(void *data)
{
    static_cast<GestureProcessor*>(data)->processZoom();
    return ECORE_CALLBACK_RENEW;
}

void GestureProcessor::initializeZoom(int x, int y)
{
    // stop panning.
    if (m_panAnimator) {
        ecore_animator_del(m_panAnimator);
        m_panAnimator = 0;
    }

    // start zooming.
    m_isZoomed = false;
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    m_pageClientImpl->setGestureState(PageClientImpl::GestureInactive);
#endif

    m_baseScaleFactor = m_pageClientImpl->scaleFactor();
    m_baseScrollPosition = m_pageClientImpl->scrollPosition();
    m_newScaleFactor = m_baseScaleFactor;

    int viewX, viewY;
    evas_object_geometry_get(m_pageClientImpl->viewWidget(), &viewX, &viewY, 0, 0);
    m_basisPoint.setX(x - viewX);
    m_basisPoint.setY(y - viewY);

    if (m_zoomAnimator)
        ecore_animator_del(m_zoomAnimator);
    m_zoomAnimator = ecore_animator_add(zoomAnimatorCallback, this);

    // Notify that zoom is started.
    evas_object_smart_callback_call(m_pageClientImpl->viewWidget(), "zoom,started", 0);
}

void GestureProcessor::processZoom()
{
    if (!m_enableGesture)
        return;

    // scale page.
    m_isZoomed = m_gestureClient.zoomAnimation(m_pageClientImpl, m_baseScrollPosition,
                                               m_basisPoint, m_baseScaleFactor, m_newScaleFactor);
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    m_pageClientImpl->setGestureState(PageClientImpl::GestureZooming);
#endif
}

void GestureProcessor::updateZoomInformation(const double zoom, const IntPoint& centerPoint)
{
    PageClientImpl::ViewportConstraints constraints = m_pageClientImpl->viewportConstraints();
    double newScaleFactor = m_baseScaleFactor * zoom;
    if (newScaleFactor > constraints.maximumScale)
        newScaleFactor = constraints.maximumScale;
    if (newScaleFactor < constraints.minimumScale)
        newScaleFactor = constraints.minimumScale;
    m_newScaleFactor = newScaleFactor;
    m_basisPoint = centerPoint;
}

void GestureProcessor::finishZoom()
{
    // stop zooming.
    if (m_zoomAnimator) {
        ecore_animator_del(m_zoomAnimator);
        m_zoomAnimator = 0;
    }

    if (!m_enableGesture) {
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
        m_pageClientImpl->setGestureState(PageClientImpl::GestureInactive);
#endif
        return;
    }

    m_isZoomed = m_gestureClient.zoom(m_pageClientImpl, m_baseScrollPosition,
                                      m_basisPoint, m_baseScaleFactor, m_newScaleFactor);

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    m_pageClientImpl->setGestureState(PageClientImpl::GestureInactive);
#endif

    // Notify that zoom is finished.
    evas_object_smart_callback_call(m_pageClientImpl->viewWidget(), "zoom,finished", 0);
}
#endif // #if ENABLE(TIZEN_PINCH_ZOOM)

#if ENABLE(TIZEN_SMART_ZOOM)
Evas_Event_Flags GestureProcessor::onDoubleTapEnd(void* data, void* eventInfo)
{
    Elm_Gesture_Taps_Info* event = static_cast<Elm_Gesture_Taps_Info*>(eventInfo);
    //printf("[double tap end]: [x, y]=[%d, %d], n[%d], timestamp[%d]\n", event->x, event->y, event->n, event->timestamp);

    if (event->n == 1)
        static_cast<GestureProcessor*>(data)->initializeSmartSelection(event->x, event->y);

    return EVAS_EVENT_FLAG_NONE;
}

Eina_Bool GestureProcessor::smartSelectionAnimatorCallback(void *data)
{
    return static_cast<GestureProcessor*>(data)->processSmartSelection();
}

void GestureProcessor::initializeSmartSelection(int x, int y)
{
    if (!m_useSmartSelection)
        return;

    // Stop other animators.
    if (m_panAnimator)
        ecore_animator_del(m_panAnimator);
    if (m_flickAnimator)
        ecore_animator_del(m_flickAnimator);
    if (m_zoomAnimator)
        ecore_animator_del(m_zoomAnimator);

    int viewX = 0;
    int viewY = 0;
    int viewWidth = 0;
    int viewHeight = 0;
    evas_object_geometry_get(m_pageClientImpl->viewWidget(), &viewX, &viewY, &viewWidth, &viewHeight);

    IntPoint scrollPosition = m_pageClientImpl->scrollPosition();
    float scaleFactor = m_pageClientImpl->scaleFactor();

    // Convert (x, y) to contents coordinate from Evas coordinate.
    x = x - viewX + scrollPosition.x();
    y = y - viewY + scrollPosition.y();
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    // We have to divide with scaleFactor for TILED_BACKING_STORE because its scaleFactor is
    // applied only in the UIProcess.
    x /= scaleFactor;
    y /= scaleFactor;
#endif

    IntRect smartSelectionRect = m_pageClientImpl->page()->getSmartSelectionRect(IntPoint(x, y));

    // Calculate smartSelectionScaleFactor.
    PageClientImpl::ViewportConstraints constraints = m_pageClientImpl->viewportConstraints();
    float smartSelectionScaleFactor = constraints.minimumScale;
    if (smartSelectionRect.width()) {
        smartSelectionScaleFactor = static_cast<float>(viewWidth) / static_cast<float>(smartSelectionRect.width());
        if (smartSelectionScaleFactor < constraints.minimumScale)
            smartSelectionScaleFactor = constraints.minimumScale;
        if (smartSelectionScaleFactor > constraints.maximumScale)
            smartSelectionScaleFactor = constraints.maximumScale;
    }

    float scaleDifference = smartSelectionScaleFactor / scaleFactor;
    // If smartSelectionScaleFactor and scaleFactor is same, we don't have to do anything.
    if (scaleDifference == 1.0)
        return;

    // Adjust to contents boundary.
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    // We have to multiply with scaleFactor for TILED_BACKING_STORE because it has its own
    // scaleFactor only in the UIProcess.
    IntPoint smartSelectionRectCenter = smartSelectionRect.center();
    smartSelectionRectCenter.scale(scaleFactor, scaleFactor);
    IntSize contentsSize = m_pageClientImpl->page()->contentsSize();
    contentsSize.scale(scaleFactor);
#else
    IntPoint smartSelectionRectCenter(smartSelectionRect.x() + smartSelectionRect.width() * scaleFactor / 2,
                                      smartSelectionRect.y() + smartSelectionRect.height() * scaleFactor / 2);
    IntSize contentsSize = m_pageClientImpl->page()->contentsSize();
#endif
    IntPoint viewCenter(viewX + (viewWidth / 2), viewY + (viewHeight / 2));
    IntPoint positionToGo = viewCenter;
    // Get amount of contents on the left, right, top and bottom side of smartSelectionRectCenter after smartSelection.
    int leftContents = smartSelectionRectCenter.x() * scaleDifference;
    int rightContents = contentsSize.width() * scaleDifference - leftContents;
    int topContents = smartSelectionRectCenter.y() * scaleDifference;
    int bottomContents = contentsSize.height() * scaleDifference - topContents;
    // Get amount of view on the left, right, top and bottom side of viewCenter.
    int leftView = viewCenter.x() - viewX;
    int rightView = viewWidth - leftView;
    int topView = viewCenter.y() - viewY;
    int bottomView = viewHeight - topView;
    // Adjust position to go.
    if (leftContents < leftView)
        positionToGo.setX(viewCenter.x() - (leftView - leftContents));
    else if (rightContents < rightView)
        positionToGo.setX(viewCenter.x() + (rightView - rightContents));
    if (topContents < topView)
        positionToGo.setY(viewCenter.y() - (topView - topContents));
    else if (bottomContents < bottomView)
        positionToGo.setY(viewCenter.y() + (bottomView - bottomContents));

    // Convert smartSelectionRectCenter to Evas coordinate.
    smartSelectionRectCenter.setX(smartSelectionRectCenter.x() - scrollPosition.x() + viewX);
    smartSelectionRectCenter.setY(smartSelectionRectCenter.y() - scrollPosition.y() + viewY);

    // Set initial values for zooming.
    m_basisPoint.setX((positionToGo.x() - scaleDifference * smartSelectionRectCenter.x()) / (1 - scaleDifference) - viewX);
    m_basisPoint.setY((positionToGo.y() - scaleDifference * smartSelectionRectCenter.y()) / (1 - scaleDifference) - viewY);
    m_baseScaleFactor = scaleFactor;
    m_baseScrollPosition = scrollPosition;
    m_smartSelectionScaleFactor = smartSelectionScaleFactor;
    m_smartSelectionIndex = s_numberOfCosineValue - 1;

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    // Run smartSelection animator.
    if (m_zoomAnimator)
        ecore_animator_del(m_zoomAnimator);
    m_zoomAnimator = ecore_animator_add(smartSelectionAnimatorCallback, this);
#else
    m_isZoomed = m_gestureClient.smartSelection(m_pageClientImpl, m_baseScrollPosition,
                                                m_basisPoint, m_baseScaleFactor, m_smartSelectionScaleFactor);
#endif
}

bool GestureProcessor::processSmartSelection()
{
    if (!m_enableGesture) {
        m_zoomAnimator = 0;
        return false;
    }

    if (m_smartSelectionIndex < 0) {
        m_isZoomed = m_gestureClient.smartSelection(m_pageClientImpl, m_baseScrollPosition,
                                                    m_basisPoint, m_baseScaleFactor, m_newScaleFactor);
        m_zoomAnimator = 0;
        return false;
    }

    m_newScaleFactor = m_baseScaleFactor + ((m_smartSelectionScaleFactor - m_baseScaleFactor) * s_cosine[m_smartSelectionIndex]);
    m_isZoomed = m_gestureClient.smartSelectionAnimation(m_pageClientImpl, m_baseScrollPosition,
                                                         m_basisPoint, m_baseScaleFactor, m_newScaleFactor);
    if (!m_isZoomed) {
        m_isZoomed = m_gestureClient.smartSelection(m_pageClientImpl, m_baseScrollPosition,
                                                    m_basisPoint, m_baseScaleFactor, m_newScaleFactor);
        m_zoomAnimator = 0;
        return false;
    }

    m_smartSelectionIndex--;
    return true;
}
#endif // #if ENABLE(TIZEN_SMART_ZOOM)

} // namespace WebKit
