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

#ifndef LayerImageContents_h
#define LayerImageContents_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "ImageSource.h"
#include "LayerContents.h"

namespace WebCore {

class Image;

class LayerImageContents : public LayerContents {
public:
    static PassRefPtr<LayerContents> create(EflLayer*);

    virtual ~LayerImageContents();

    virtual EflLayer::ContentsType type() const { return EflLayer::ImageContentsType; }

    virtual void drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor);
    virtual void updateTexture(LayerTextureManager*);

    virtual void saveImage(int frame, int tileIndex, const String& dir);

    void setImage(Image*);

protected:
    LayerImageContents(EflLayer*);

    void calculateTexSize(const IntSize& imageSize);

    Image* m_image;
    NativeImagePtr m_currentFrame;

    bool m_texSizeChanged;
    bool m_needToUpdateTexture;

    void* m_contentPixels;

#if USE(CAIRO)
    cairo_surface_t* m_cairoSurface;
#endif
};

} // namespace WebCore

#endif

#endif // LayerImageContents_h
