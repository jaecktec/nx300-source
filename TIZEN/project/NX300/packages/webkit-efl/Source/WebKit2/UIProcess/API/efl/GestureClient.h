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

#ifndef GestureClient_h
#define GestureClient_h

#include "PageClientImpl.h"

namespace WebCore {
class IntPoint;
}

namespace WebKit {

class GestureClient {
public:
    void clearEdges();
    void click(PageClientImpl*, WebCore::IntPoint startPoint, WebCore::IntPoint endPoint, unsigned int timestamp);
    void longTap(PageClientImpl*, WebCore::IntPoint, unsigned int timestamp);
    void longTapMove(PageClientImpl*, const WebCore::IntPoint&);
    void longTapEnd(PageClientImpl*, const WebCore::IntPoint&);
    bool pan(PageClientImpl*, int deltaX, int deltaY);
    bool flick(PageClientImpl*, int deltaX, int deltaY);
#if ENABLE(TIZEN_PINCH_ZOOM)
    bool zoomAnimation(PageClientImpl*, const WebCore::IntPoint& baseScrollPosition,
                       const WebCore::IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor);
    bool zoom(PageClientImpl*, const WebCore::IntPoint& baseScrollPosition,
              const WebCore::IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor);
#endif
#if ENABLE(TIZEN_SMART_ZOOM)
    bool smartSelectionAnimation(PageClientImpl*, const WebCore::IntPoint& baseScrollPosition,
                                 const WebCore::IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor);
    bool smartSelection(PageClientImpl*, const WebCore::IntPoint& baseScrollPosition,
                        const WebCore::IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor);
#endif

private:
    bool sendScrollEvent(PageClientImpl*, int deltaX, int deltaY);
    void sendEdgeEvent(PageClientImpl*, const WebCore::IntPoint& scrollPosition, int deltaX, int deltaY);
    void scrollBy(PageClientImpl*, int deltaX, int deltaY);
#if ENABLE(TIZEN_PINCH_ZOOM) || ENABLE(TIZEN_SMART_ZOOM)
    void realZoom(PageClientImpl*, const WebCore::IntPoint& baseScrollPosition,
                  const WebCore::IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor);
    void imageZoom(PageClientImpl*, const WebCore::IntPoint& baseScrollPosition,
                   const WebCore::IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor);
#endif

private:
    bool m_isHorizontalEdge;
    bool m_isVerticalEdge;
};

} // namespace WebKit

#endif // GestureClient_h
