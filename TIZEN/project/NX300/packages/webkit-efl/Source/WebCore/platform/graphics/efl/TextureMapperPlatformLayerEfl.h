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

#ifndef TextureMapperPlatformLayerEfl_h
#define TextureMapperPlatformLayerEfl_h

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)

#include "Image.h"
#include "OwnPtr.h"

#include "TextureMapperPlatformLayer.h"
namespace WebCore {

class TextureMapper;
class BitmapTexture;
class PixmapTexture;
class Image;

class TextureMapperPlatformLayerEfl : public TextureMapperPlatformLayer, public RefCounted<TextureMapperPlatformLayerEfl> {
public:
    static PassRefPtr<TextureMapperPlatformLayerEfl> create(int);
    ~TextureMapperPlatformLayerEfl();
    virtual void paintToTextureMapper(TextureMapper*, const FloatRect&, const TransformationMatrix& modelViewMatrix = TransformationMatrix(), float opacity = 1.0, BitmapTexture* mask = 0);
    virtual PassRefPtr<Image> paintToImage() { }
    virtual void setPixmapID(int pixmapID) { m_pixmapID = pixmapID; }
    virtual int pixmapID() { return m_pixmapID; }
protected:
    TextureMapperPlatformLayerEfl(int pixmapID);
private:
    int m_pixmapID;
    RefPtr<PixmapTexture> m_pixmapTexture;
};
} // namespace WebCore
#endif
#endif // TextureMapperPlatformLayerEfl_h

