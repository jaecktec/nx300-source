/*
    Copyright (C) 2011 Samsung Electronics

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/

#ifndef Accelerated_Compositor_h
#define Accelerated_Compositor_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
#include "GraphicsLayer.h"
#include "IntSize.h"
#endif

#include <wtf/PassOwnPtr.h>
#include <wtf/RefCounted.h>

namespace WebCore {

class GraphicsLayer;
class GraphicsContext3D;
class HostWindow;
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
class Node;
#endif

class AcceleratedCompositor : public RefCounted<AcceleratedCompositor> {
public:
    static PassOwnPtr<AcceleratedCompositor> create(HostWindow*);

    virtual ~AcceleratedCompositor() {}

    virtual void update(int width, int height) = 0;
    virtual void render() = 0;

    virtual void resize(Evas_Object* evasObject) = 0;

    virtual void readPixelData(int x, int y, int w, int h, unsigned char* pixel) = 0;

    virtual void setRootLayer(GraphicsLayer* root) = 0;

    virtual void setWeakZoom(float startZoom, float zoom, int x, int y) = 0;
    virtual void setZoom(float) = 0;

    virtual void disableRenderer() = 0;
    virtual void enableRenderer() = 0;

    virtual GraphicsContext3D* context() const { return 0; }

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
    virtual void addOrUpdateScrollingLayer(PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer, const IntSize& scrollSize) = 0;
    virtual void removeScrollingLayer(PlatformLayer*, PlatformLayer*) = 0;
#endif

protected:
    AcceleratedCompositor() {}

    virtual bool initialize(HostWindow* hostWindow) { return true; }
};

} // namespace WebCore

#endif

#endif // Accelerated_Compositor_h
