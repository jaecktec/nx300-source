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

#ifndef GestureProcessor_h
#define GestureProcessor_h

#include "GestureClient.h"
#include "PageClientImpl.h"
#include <Ecore.h>
#include <Evas.h>
#include <wtf/PassOwnPtr.h>

namespace WebCore {
    class IntPoint;
}

namespace WebKit {

#define USE_SMOOTH_MOVE 1
#if USE_SMOOTH_MOVE
class SmoothAlgorithm;
#endif

class GestureProcessor {
public:
    static PassOwnPtr<GestureProcessor> create(PageClientImpl* pageClientImpl)
    {
        return adoptPtr(new GestureProcessor(pageClientImpl));
    }
    ~GestureProcessor();

    void setEnableGesture(bool enable);
    bool holdHorizontalPanning() { return m_holdHorizontalPanning; }
    void setHoldHorizontalPanning(bool hold) { m_holdHorizontalPanning = hold; }
    bool holdVerticalPanning() { return m_holdVerticalPanning; }
    void setHoldVerticalPanning(bool hold) { m_holdVerticalPanning = hold; }
    void processDelayedTap(int x, int y, unsigned int timestamp);
#if ENABLE(TIZEN_SMART_ZOOM)
    void setUseSmartSelection(bool use) { m_useSmartSelection = use; }
#endif

private:
    GestureProcessor(PageClientImpl*);
    void initializeCallbacks();

    void setPressedPoint(int x, int y);
    void setIsTapDelayed(bool delayed) { m_isTapDelayed = delayed; }
    const WebCore::IntPoint& currentMomentum() { return m_currentMomentum; }
    Ecore_Animator* panAnimator() { return m_panAnimator; }

#if USE_SMOOTH_MOVE
    void setEventPropagationTime(double time) { m_eventPropagationTime = time; }
    SmoothAlgorithm* smoothMove() { return m_smoothAlgorithm.get(); }
#endif

    void startFocusTimer();
    void clearFocus();
    void setFocus();

    void processTap(int x, int y, unsigned int timestamp);
    void processLongTap(int x, int y, unsigned int timestamp);

    void finishLongTap(const WebCore::IntPoint&);
    void moveLongTap(const WebCore::IntPoint&);

    bool isPanned();
    void initializePan(const WebCore::IntPoint&);
    void processPan();
    void updatePanInformation(const WebCore::IntPoint& point, const WebCore::IntPoint& momentum);
    void finishPan(bool);
    bool processFlick();

    static Evas_Event_Flags onTapStart(void* data, void* eventInfo);
    static Evas_Event_Flags onTapAbort(void* data, void* eventInfo);
    static Evas_Event_Flags onTapEnd(void* data, void* eventInfo);
    static Evas_Event_Flags onLongTapStart(void* data, void* eventInfo);
    static Evas_Event_Flags onLongTapEnd(void* data, void* eventInfo);
    static Evas_Event_Flags onMomentumStart(void* data, void* eventInfo);
    static Evas_Event_Flags onMomentumMove(void* data, void* eventInfo);
    static Evas_Event_Flags onMomentumEnd(void* data, void* eventInfo);
    static Evas_Event_Flags onMomentumAbort(void* data, void* eventInfo);
    static Eina_Bool focusTimerCallback(void* data);
    static Eina_Bool panAnimatorCallback(void* data);
    static Eina_Bool flickAnimatorCallback(void* data);
    static void onMouseDown(void* data, Evas*, Evas_Object*, void* eventInfo);
    static void onMouseMove(void* data, Evas*, Evas_Object*, void* eventInfo);
    static void onMouseUp(void* data, Evas*, Evas_Object*, void* eventInfo);

#if ENABLE(TIZEN_PINCH_ZOOM)
    void initializeZoom(int x, int y);
    void processZoom();
    void updateZoomInformation(const double, const WebCore::IntPoint&);
    void finishZoom();

    static Evas_Event_Flags onZoomStart(void* data, void* eventInfo);
    static Evas_Event_Flags onZoomMove(void* data, void* eventInfo);
    static Evas_Event_Flags onZoomEnd(void* data, void* eventInfo);
    static Evas_Event_Flags onZoomAbort(void* data, void* eventInfo);
    static Eina_Bool zoomAnimatorCallback(void* data);
#endif

#if ENABLE(TIZEN_SMART_ZOOM)
    void initializeSmartSelection(int x, int y);
    bool processSmartSelection();

    static Evas_Event_Flags onDoubleTapEnd(void* data, void* eventInfo);
    static Eina_Bool smartSelectionAnimatorCallback(void* data);
#endif

private:
    static const int s_focusTimerTime = 100;
    static const int s_defaultFramerate = 60;
    static const double s_thumbscrollMomentumThreshold;
    static const int s_tapThreshold = 500;
#if ENABLE(TIZEN_SMART_ZOOM)
    static const int s_numberOfCosineValue = 18;
    static const float s_cosine[s_numberOfCosineValue];
#endif

private:
    GestureClient m_gestureClient;
    PageClientImpl* m_pageClientImpl;
    Evas_Object* m_gestureObject;
    bool m_enableGesture;

    Ecore_Timer* m_focusTimer;

    // variable for tap.
    WebCore::IntPoint m_pressedPoint;
    bool m_isTapDelayed;

    // variables for pan and flick.
    // if horizontal/vertical panning is holded, do not pan horizontally/vertically.
    bool m_holdHorizontalPanning;
    bool m_holdVerticalPanning;
    WebCore::IntPoint m_lastPoint;
    WebCore::IntPoint m_currentPoint;
    Ecore_Animator* m_panAnimator;
    WebCore::IntPoint m_currentMomentum;
    int m_flickIndex;
    Ecore_Animator* m_flickAnimator;

    // variables for zoom.
#if ENABLE(TIZEN_PINCH_ZOOM) || ENABLE(TIZEN_SMART_ZOOM)
    bool m_isZoomed;
    double m_baseScaleFactor;
    double m_newScaleFactor;
    WebCore::IntPoint m_baseScrollPosition;
    WebCore::IntPoint m_basisPoint;
    Ecore_Animator* m_zoomAnimator;
#endif

#if ENABLE(TIZEN_SMART_ZOOM)
    // variables for smart selection.
    double m_smartSelectionScaleFactor;
    int m_smartSelectionIndex;
    bool m_useSmartSelection;
#endif

#if USE_SMOOTH_MOVE
    double m_eventPropagationTime;
    OwnPtr<SmoothAlgorithm> m_smoothAlgorithm;
#endif
};

} // namespace WebKit

#endif // GestureProcessor_h
