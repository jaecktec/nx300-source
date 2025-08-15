/*
    Copyright (C) 2009 Nokia Corporation and/or its subsidiary(-ies)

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

#ifndef TextureMapperPlatformLayer_h
#define TextureMapperPlatformLayer_h

#include "TransformationMatrix.h"

namespace WebCore {

class TextureMapper;
class BitmapTexture;
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
class Image;
#endif

class TextureMapperPlatformLayer {
public:
    virtual void paintToTextureMapper(TextureMapper*, const FloatRect&, const TransformationMatrix& modelViewMatrix = TransformationMatrix(), float opacity = 1.0, BitmapTexture* mask = 0) = 0;
    virtual void swapBuffers() { }
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    virtual PassRefPtr<WebCore::Image> paintToImage() { return 0; }
    virtual void markLayerComposited() { }
    virtual int pixmapID() { return 0; }
    virtual bool swapPixmaps() { return false; }
    virtual void freePixmap(int id) { }
    virtual void setPixmapID(int pixmapID) { }
#endif
};

};

#endif // TextureMapperPlatformLayer_h
