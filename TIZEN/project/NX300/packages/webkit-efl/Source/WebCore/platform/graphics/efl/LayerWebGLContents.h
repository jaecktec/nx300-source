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

#ifndef LayerWebGLContents_h
#define LayerWebGLContents_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "LayerContents.h"

namespace WebCore {
class GraphicsContext3D;

class LayerWebGLContents : public LayerContents {
public:
    static PassRefPtr<LayerContents> create(EflLayer* owner);

    virtual ~LayerWebGLContents();

    virtual EflLayer::ContentsType type() const { return EflLayer::WebGLContentsType; }

    virtual void releaseResources(LayerTextureManager*);

    virtual void drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor);
    virtual void updateTexture(LayerTextureManager*);

    virtual void saveImage(int frame, int tileIndex, const String& dir);

    GraphicsContext3D* context() const { return m_context; }
    void setContext(GraphicsContext3D* context) { m_context = context; }

protected:
    LayerWebGLContents(EflLayer* owner);

    GraphicsContext3D* m_context;

    IntRect m_updateRect;

    IntSize m_fbSize;
    IntSize m_scaledDrawRect;

    bool m_needToUpdateTexture;

    float m_zoomFactor;
};

} // namespace WebCore

#endif

#endif // LayerWebGLContents_h
