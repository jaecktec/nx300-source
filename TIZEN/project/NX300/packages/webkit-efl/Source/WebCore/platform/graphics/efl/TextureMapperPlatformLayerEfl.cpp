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

#include "config.h"

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
#include "TextureMapperPlatformLayerEfl.h"
#include "TextureMapperGL.h"

namespace WebCore {

PassRefPtr<TextureMapperPlatformLayerEfl> TextureMapperPlatformLayerEfl::create(int pixmapID)
{
    return adoptRef(new TextureMapperPlatformLayerEfl(pixmapID));
}

TextureMapperPlatformLayerEfl::TextureMapperPlatformLayerEfl(int pixmapID)
    : m_pixmapID(pixmapID)
    , m_pixmapTexture(0)
{
}

TextureMapperPlatformLayerEfl::~TextureMapperPlatformLayerEfl()
{
    m_pixmapTexture.clear();
}

void TextureMapperPlatformLayerEfl::paintToTextureMapper(TextureMapper* textureMapper, const FloatRect& targetRect, const TransformationMatrix& modelViewMatrix, float opacity, BitmapTexture* mask)
{
    if (!m_pixmapID)
        return;

    if (!m_pixmapTexture)
        m_pixmapTexture = textureMapper->createPixmapTexture(m_pixmapID);

    textureMapper->drawTexture(m_pixmapTexture->id(), TextureMapperGL::SupportsBlending, FloatSize(1, 1), targetRect, modelViewMatrix, opacity, mask);
}
}
#endif
