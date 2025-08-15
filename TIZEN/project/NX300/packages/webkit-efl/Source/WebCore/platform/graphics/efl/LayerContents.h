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

#ifndef LayerContents_h
#define LayerContents_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "EflLayer.h"

#include <wtf/text/CString.h>

namespace WebCore {

class LayerTextureManager;
class LayerShaderManager;
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
class Node;
#endif

class LayerContents : public RefCounted<LayerContents> {
public:
    LayerContents(EflLayer* owner);
    virtual ~LayerContents() {}

    unsigned textureID() const { return m_textureId; }
    IntSize textureSize() const { return m_textureSize; }

    bool IsReadyToRender() const { return m_readyToRender; }

    virtual void releaseResources(LayerTextureManager*);

    virtual EflLayer::ContentsType type() const = 0;

    virtual void drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor) = 0;
    virtual void updateTexture(LayerTextureManager*) = 0;

    virtual void saveImage(int frame, int tileIndex, const String& dir) {}

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
    virtual void drawScrollingLayerContents(EflLayer* scrollingLayer, EflLayer* scrollingContentsLayer, const IntSize&, const FloatSize&, float zoomFactor) { }
    virtual cairo_surface_t* imageSurface() { return 0; }
#endif

protected:
    EflLayer* m_owner;

    unsigned m_textureId;
    IntSize m_textureSize;

    bool m_readyToRender;
};

} // namespace WebCore

#endif

#endif // LayerContents_h
