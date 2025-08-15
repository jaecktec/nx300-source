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
#include "GestureClient.h"

#include "NativeWebMouseEvent.h"
#include "ewk_view.h"
#include <Evas.h>
#include <WebCore/IntPoint.h>

using namespace WebCore;

namespace WebKit {

void GestureClient::clearEdges()
{
    m_isHorizontalEdge = false;
    m_isVerticalEdge = false;
}

void GestureClient::click(PageClientImpl* pageClientImpl, IntPoint startPoint, IntPoint endPoint, unsigned int timestamp)
{
    Evas_Point viewPosition = {0, 0};
    evas_object_geometry_get(pageClientImpl->viewWidget(), &viewPosition.x, &viewPosition.y, 0, 0);

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    float revertScale = 1 / pageClientImpl->scaleFactor();
    IntPoint scrollPosition = pageClientImpl->scrollPosition();
    startPoint.setX((scrollPosition.x() + (startPoint.x() - viewPosition.x)) * revertScale + viewPosition.x);
    startPoint.setY((scrollPosition.y() + (startPoint.y() - viewPosition.y)) * revertScale + viewPosition.y);
    endPoint.setX((scrollPosition.x() + (endPoint.x() - viewPosition.x)) * revertScale + viewPosition.x);
    endPoint.setY((scrollPosition.y() + (endPoint.y() - viewPosition.y)) * revertScale + viewPosition.y);
#endif

    Evas* evas = evas_object_evas_get(pageClientImpl->viewWidget());

    // send mouse move to move the cursor position.
    Evas_Event_Mouse_Move mouseMove;
    mouseMove.buttons = 0;
    mouseMove.cur.output.x = mouseMove.cur.canvas.x = endPoint.x();
    mouseMove.cur.output.y = mouseMove.cur.canvas.y = endPoint.y();
    mouseMove.prev.output.x = mouseMove.prev.canvas.x = endPoint.x();
    mouseMove.prev.output.y = mouseMove.prev.canvas.y = endPoint.y();
    mouseMove.data = 0;
    mouseMove.modifiers = const_cast<Evas_Modifier*>(evas_key_modifier_get(evas));
    mouseMove.locks = const_cast<Evas_Lock*>(evas_key_lock_get(evas));
    mouseMove.timestamp = timestamp;
    mouseMove.event_flags = EVAS_EVENT_FLAG_NONE;
    mouseMove.dev = 0;
    pageClientImpl->page()->handleMouseEvent(NativeWebMouseEvent(&mouseMove, &viewPosition));

    // send mouse down.
    Evas_Event_Mouse_Down mouseDown;
    mouseDown.button = 1;
    mouseDown.output.x = mouseDown.canvas.x = startPoint.x();
    mouseDown.output.y = mouseDown.canvas.y = startPoint.y();
    mouseDown.data = 0;
    mouseDown.modifiers = const_cast<Evas_Modifier*>(evas_key_modifier_get(evas));
    mouseDown.locks = const_cast<Evas_Lock*>(evas_key_lock_get(evas));
    mouseDown.flags = EVAS_BUTTON_NONE;
    mouseDown.timestamp = timestamp;
    mouseDown.event_flags = EVAS_EVENT_FLAG_NONE;
    mouseDown.dev = 0;
    pageClientImpl->page()->handleMouseEvent(NativeWebMouseEvent(&mouseDown, &viewPosition));

    // send mouse up.
    Evas_Event_Mouse_Up mouseUp;
    mouseUp.button = 1;
    mouseUp.output.x = mouseUp.canvas.x = endPoint.x();
    mouseUp.output.y = mouseUp.canvas.y = endPoint.y();
    mouseUp.data = 0;
    mouseUp.modifiers = const_cast<Evas_Modifier*>(evas_key_modifier_get(evas));
    mouseUp.locks = const_cast<Evas_Lock*>(evas_key_lock_get(evas));
    mouseUp.flags = EVAS_BUTTON_NONE;
    mouseUp.timestamp = timestamp;
    mouseUp.event_flags = EVAS_EVENT_FLAG_NONE;
    mouseUp.dev = 0;
    pageClientImpl->page()->handleMouseEvent(NativeWebMouseEvent(&mouseUp, &viewPosition));
}

void GestureClient::longTap(PageClientImpl* pageClientImpl, IntPoint point, unsigned int timestamp)
{
    Evas_Point viewPosition = {0, 0};
    evas_object_geometry_get(pageClientImpl->viewWidget(), &viewPosition.x, &viewPosition.y, 0, 0);

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    float revertScale = 1 / pageClientImpl->scaleFactor();
    IntPoint scrollPosition = pageClientImpl->scrollPosition();
    point.setX((scrollPosition.x() + (point.x() - viewPosition.x)) * revertScale + viewPosition.x);
    point.setY((scrollPosition.y() + (point.y() - viewPosition.y)) * revertScale + viewPosition.y);
#endif

    IntPoint pointForHitTest(point.x() - viewPosition.x, point.y() - viewPosition.y);
    WebHitTestResult::Data hitTestResultData = pageClientImpl->page()->hitTestResultAtPoint(pointForHitTest);
    // If there is no url and image, do text Selection.
    if (hitTestResultData.absoluteImageURL.isEmpty()
        && hitTestResultData.absoluteLinkURL.isEmpty()
        && hitTestResultData.absoluteMediaURL.isEmpty()) {
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
        pageClientImpl->longTapStartForTextSelection(pointForHitTest);
#endif
    } else { // Send right button click event to show context menu.
        Evas* evas = evas_object_evas_get(pageClientImpl->viewWidget());
        // send mouse down.
        Evas_Event_Mouse_Down mouseDown;
        mouseDown.button = 3;
        mouseDown.output.x = mouseDown.canvas.x = point.x();
        mouseDown.output.y = mouseDown.canvas.y = point.y();
        mouseDown.data = 0;
        mouseDown.modifiers = const_cast<Evas_Modifier*>(evas_key_modifier_get(evas));
        mouseDown.locks = const_cast<Evas_Lock*>(evas_key_lock_get(evas));
        mouseDown.flags = EVAS_BUTTON_NONE;
        mouseDown.timestamp = timestamp;
        mouseDown.event_flags = EVAS_EVENT_FLAG_NONE;
        mouseDown.dev = 0;
        pageClientImpl->page()->handleMouseEvent(NativeWebMouseEvent(&mouseDown, &viewPosition));

        // send mouse up.
        Evas_Event_Mouse_Up mouseUp;
        mouseUp.button = 3;
        mouseUp.output.x = mouseUp.canvas.x = point.x();
        mouseUp.output.y = mouseUp.canvas.y = point.y();
        mouseUp.data = 0;
        mouseUp.modifiers = const_cast<Evas_Modifier*>(evas_key_modifier_get(evas));
        mouseUp.locks = const_cast<Evas_Lock*>(evas_key_lock_get(evas));
        mouseUp.flags = EVAS_BUTTON_NONE;
        mouseUp.timestamp = timestamp;
        mouseUp.event_flags = EVAS_EVENT_FLAG_NONE;
        mouseUp.dev = 0;
        pageClientImpl->page()->handleMouseEvent(NativeWebMouseEvent(&mouseUp, &viewPosition));
    }
}

void GestureClient::longTapMove(PageClientImpl* pageClientImpl, const IntPoint& point)
{
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
    pageClientImpl->longTapMoveForTextSelection(point);
#endif
}

void GestureClient::longTapEnd(PageClientImpl* pageClientImpl, const IntPoint& point)
{
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
    pageClientImpl->longTapEndForTextSelection(point);
#endif
}

bool GestureClient::pan(PageClientImpl* pageClientImpl, int deltaX, int deltaY)
{
    bool canScroll = sendScrollEvent(pageClientImpl, deltaX, deltaY);
    if (ewk_view_horizontal_panning_hold_get(pageClientImpl->viewWidget()))
        deltaX = 0;
    if (ewk_view_vertical_panning_hold_get(pageClientImpl->viewWidget()))
        deltaY = 0;

    // Get scrollPosition before scrolling.
    IntPoint scrollPosition = pageClientImpl->scrollPosition();
    scrollBy(pageClientImpl, deltaX, deltaY);
    sendEdgeEvent(pageClientImpl, scrollPosition, deltaX, deltaY);

    return canScroll;
}

bool GestureClient::flick(PageClientImpl* pageClientImpl, int deltaX, int deltaY)
{
    sendScrollEvent(pageClientImpl, deltaX, deltaY);
    if (ewk_view_horizontal_panning_hold_get(pageClientImpl->viewWidget()))
        deltaX = 0;
    if (ewk_view_vertical_panning_hold_get(pageClientImpl->viewWidget()))
        deltaY = 0;

    // Get scrollPosition before scrolling.
    IntPoint scrollPosition = pageClientImpl->scrollPosition();
    scrollBy(pageClientImpl, deltaX, deltaY);
    sendEdgeEvent(pageClientImpl, scrollPosition, deltaX, deltaY);

    return true;
}

#if ENABLE(TIZEN_PINCH_ZOOM)
bool GestureClient::zoomAnimation(PageClientImpl* pageClientImpl, const IntPoint& baseScrollPosition,
                                  const IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor)
{
    imageZoom(pageClientImpl, baseScrollPosition, basisPoint, baseScaleFactor, newScaleFactor);
    return true;
}

bool GestureClient::zoom(PageClientImpl* pageClientImpl, const IntPoint& baseScrollPosition,
                         const IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor)
{
    realZoom(pageClientImpl, baseScrollPosition, basisPoint, baseScaleFactor, newScaleFactor);
    return true;
}
#endif

#if ENABLE(TIZEN_SMART_ZOOM)
bool GestureClient::smartSelectionAnimation(PageClientImpl* pageClientImpl, const IntPoint& baseScrollPosition,
                                            const IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor)
{
    imageZoom(pageClientImpl, baseScrollPosition, basisPoint, baseScaleFactor, newScaleFactor);
    return true;
}

bool GestureClient::smartSelection(PageClientImpl* pageClientImpl, const IntPoint& baseScrollPosition,
                                   const IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor)
{
    realZoom(pageClientImpl, baseScrollPosition, basisPoint, baseScaleFactor, newScaleFactor);
    return true;
}
#endif

bool GestureClient::sendScrollEvent(PageClientImpl* pageClientImpl, int deltaX, int deltaY)
{
    IntPoint scrollPosition = pageClientImpl->scrollPosition();
    IntSize contentsSize = pageClientImpl->page()->contentsSize();
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    contentsSize.scale(pageClientImpl->scaleFactor());
#endif

    int viewWidth, viewHeight;
    evas_object_geometry_get(pageClientImpl->viewWidget(), 0, 0, &viewWidth, &viewHeight);
    // some website's contents size is smaller than view size,
    // so we have to adjust contents size to view size for that case.
    if (contentsSize.width() < viewWidth)
        contentsSize.setWidth(viewWidth);
    if (contentsSize.height() < viewHeight)
        contentsSize.setHeight(viewHeight);

    bool canScroll = false;
    // call "scroll,down" if webview can be scrolled down.
    if (deltaY > 0 && (scrollPosition.y() + viewHeight) < contentsSize.height()) {
        evas_object_smart_callback_call(pageClientImpl->viewWidget(), "scroll,down", 0);
        canScroll = true;

    // call "scroll,up" if webview can be scrolled up.
    } else if (deltaY < 0 && scrollPosition.y() > 0) {
        evas_object_smart_callback_call(pageClientImpl->viewWidget(), "scroll,up", 0);
        canScroll = true;
    }

    // call "scroll,right" if webview can be scrolled down.
    if (deltaX > 0 && (scrollPosition.x() + viewWidth) < contentsSize.width()) {
        evas_object_smart_callback_call(pageClientImpl->viewWidget(), "scroll,right", 0);
        canScroll = true;

    // call "scroll,left" if webview can be scrolled up.
    } else if (deltaX < 0 && scrollPosition.x() > 0) {
        evas_object_smart_callback_call(pageClientImpl->viewWidget(), "scroll,left", 0);
        canScroll = true;
    }

    return canScroll;
}

void GestureClient::sendEdgeEvent(PageClientImpl* pageClientImpl, const IntPoint& scrollPosition, int deltaX, int deltaY)
{
    IntSize contentsSize = pageClientImpl->page()->contentsSize();
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    contentsSize.scale(pageClientImpl->scaleFactor());
#endif

    int viewWidth, viewHeight;
    evas_object_geometry_get(pageClientImpl->viewWidget(), 0, 0, &viewWidth, &viewHeight);

    // send edge event.
    int maxScrollY = contentsSize.height() - viewHeight;
    if (!m_isVerticalEdge) {
        if (deltaY < 0 && (scrollPosition.y() + deltaY) <= 0) {
            evas_object_smart_callback_call(pageClientImpl->viewWidget(), "edge,top", NULL);
            m_isVerticalEdge = true;
        } else if (deltaY > 0 && (scrollPosition.y() + deltaY) >= maxScrollY) {
            evas_object_smart_callback_call(pageClientImpl->viewWidget(), "edge,bottom", NULL);
            m_isVerticalEdge = true;
        }
    } else {
        if (maxScrollY && ((scrollPosition.y() == 0 && deltaY > 0)
                           || (scrollPosition.y() == maxScrollY && deltaY < 0)))
            m_isVerticalEdge = false;
    }

    int maxScrollX = contentsSize.width() - viewWidth;
    if (!m_isHorizontalEdge) {
        if (deltaX < 0 && (scrollPosition.x() + deltaX) <= 0) {
            evas_object_smart_callback_call(pageClientImpl->viewWidget(), "edge,left", NULL);
            m_isHorizontalEdge = true;
        } else if (deltaX > 0 && (scrollPosition.x() + deltaX) >= maxScrollX) {
            evas_object_smart_callback_call(pageClientImpl->viewWidget(), "edge,right", NULL);
            m_isHorizontalEdge = true;
        }
    } else {
        if (maxScrollX && ((scrollPosition.x() == 0 && deltaX > 0)
                           || (scrollPosition.x() == maxScrollX && deltaX < 0)))
            m_isHorizontalEdge = false;
    }
}

void GestureClient::scrollBy(PageClientImpl* pageClientImpl, int deltaX, int deltaY)
{
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    IntPoint newScrollPosition = pageClientImpl->scrollPosition();
    newScrollPosition.move(deltaX, deltaY);
    pageClientImpl->setScrollPosition(newScrollPosition);
    pageClientImpl->displayViewport();
    pageClientImpl->updateVisibleContentRectAndScale();
    if (pageClientImpl->drawingArea())
        pageClientImpl->drawingArea()->setVisibleContentRectTrajectoryVector(IntPoint(deltaX, deltaY));
#else
    pageClientImpl->page()->scrollMainFrameBy(IntSize(deltaX, deltaY));
#endif
}

#if ENABLE(TIZEN_PINCH_ZOOM) || ENABLE(TIZEN_SMART_ZOOM)
void GestureClient::realZoom(PageClientImpl* pageClientImpl, const IntPoint& baseScrollPosition,
                             const IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor)
{
    double scaleDiff = newScaleFactor / baseScaleFactor;
    int newScrollOffsetX = (baseScrollPosition.x() + basisPoint.x()) * scaleDiff - basisPoint.x();
    int newScrollOffsetY = (baseScrollPosition.y() + basisPoint.y()) * scaleDiff - basisPoint.y();
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    pageClientImpl->setScaleFactorAndScrollPosition(newScaleFactor, IntPoint(newScrollOffsetX, newScrollOffsetY));
    pageClientImpl->displayViewport();
    pageClientImpl->updateVisibleContentRectAndScale();
#else
    pageClientImpl->page()->scalePage(newScaleFactor, IntPoint(newScrollOffsetX, newScrollOffsetY));
#endif
}

void GestureClient::imageZoom(PageClientImpl* pageClientImpl, const IntPoint& baseScrollPosition,
                              const IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor)
{
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
    pageClientImpl->imageZoom();
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    pageClientImpl->scaleViewport(baseScrollPosition, basisPoint, baseScaleFactor, newScaleFactor);
#else
    // There is no image zoom for non TILED_BACKING_STORE.
    realZoom(pageClientImpl, baseScrollPosition, basisPoint, baseScaleFactor, newScaleFactor);
#endif
}
#endif // #if ENABLE(TIZEN_PINCH_ZOOM) || ENABLE(TIZEN_SMART_ZOOM)

} // namespace WebKit
