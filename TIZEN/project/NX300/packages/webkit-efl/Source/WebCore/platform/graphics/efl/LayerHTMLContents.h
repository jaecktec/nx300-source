/*
    Copyright (C) 2011-2012 Samsung Electronics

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

#ifndef LayerHTMLContents_h
#define LayerHTMLContents_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "LayerContents.h"

namespace WebCore {

class LayerHTMLContents : public LayerContents {
public:
    static PassRefPtr<LayerContents> create(EflLayer* owner);

    virtual ~LayerHTMLContents();

    virtual EflLayer::ContentsType type() const { return EflLayer::HTMLContentsType; }

    virtual void drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor);
    virtual void updateTexture(LayerTextureManager*);

    virtual void saveImage(int frame, int tileIndex, const String& dir);

protected:
    LayerHTMLContents(EflLayer* owner);

    void calculateTextureSize(const FloatRect& scaledContentRect);
    void calculateDrawRect(const FloatRect& dirtyRect, float zoomFactor);

    bool createCairoSurface();
    void destroyCairoSurface();
    cairo_t* createCairoContext();

    cairo_surface_t* m_cairoSurface;

    IntRect m_scaledDrawRect;
    IntRect m_texRect;

    bool m_texSizeChanged;
    bool m_needToUpdateTexture;

    void* m_contentPixels;
};

} // namespace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#endif // LayerHTMLContents_h
