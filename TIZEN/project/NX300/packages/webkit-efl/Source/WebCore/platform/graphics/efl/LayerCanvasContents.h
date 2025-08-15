/*
    Copyright (C) 2009-2010 Samsung Electronics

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

#ifndef LayerCanvasContents_h
#define LayerCanvasContents_h

#if USE(ACCELERATED_COMPOSITING)

#include "LayerContents.h"

namespace WebCore {
class LayerCanvasContents : public LayerContents {
public:
    static PassRefPtr<LayerContents> create(EflLayer* owner);

    virtual ~LayerCanvasContents();

    virtual EflLayer::ContentsType type() const { return EflLayer::CanvasContentsType; }

    virtual void drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor);
    virtual void updateTexture(LayerTextureManager*);

    virtual void saveImage(int frame, int tileIndex, const String& dir);

    void setContext(const CanvasRenderingContext2D*);

protected:
    LayerCanvasContents(EflLayer* owner);

    void failedToUpdateTexture(const char* log);

    IntRect m_updateRect;
    bool m_needToUpdateTexture;
    bool m_useSubImageUpdate;
    const CanvasRenderingContext2D* m_renderingContext;

#if USE(CAIRO)
    cairo_surface_t* m_cairoSurface;
#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
    int m_pixmapID;
#endif
#endif
};

} // namespace WebCore

#endif // USE(ACCELERATED_COMPOSITING)

#endif // LayerCanvasContents_h
