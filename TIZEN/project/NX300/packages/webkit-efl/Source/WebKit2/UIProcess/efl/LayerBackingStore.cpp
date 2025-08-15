/*
 Copyright (C) 2012 Nokia Corporation and/or its subsidiary(-ies)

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
#include "LayerBackingStore.h"

#include "GraphicsLayer.h"
#include "TextureMapper.h"

#include "stdio.h"

using namespace WebCore;

namespace WebKit {

void LayerBackingStoreTile::swapBuffers(TextureMapper* textureMapper)
{
    if (!m_backBuffer)
        return;

    FloatRect targetRect(m_targetRect);
    targetRect.scale(1. / m_scale);
    bool shouldReset = false;
    if (targetRect != rect()) {
        setRect(targetRect);
        shouldReset = true;
    }
    RefPtr<BitmapTexture> texture = this->texture();
    if (!texture) {
        texture = textureMapper->createTexture();
        setTexture(texture.get());
        shouldReset = true;
    }
    cairo_surface_t* image = m_backBuffer->createCairoSurface().leakRef();
    cairo_content_t content = cairo_surface_get_content(image);
    bool hasAlpha = (content == CAIRO_CONTENT_ALPHA) || (content == CAIRO_CONTENT_COLOR_ALPHA) ;
    if (shouldReset)
        texture->reset(m_sourceRect.size(), hasAlpha ? BitmapTexture::SupportsAlpha : 0);

    texture->updateContents((void *)cairo_image_surface_get_data(image), m_sourceRect);
    cairo_surface_destroy(image);

    m_backBuffer.clear();
}

void LayerBackingStoreTile::setBackBuffer(const IntRect& targetRect, const IntRect& sourceRect, ShareableBitmap* buffer)
{
    m_sourceRect = sourceRect;
    m_targetRect = targetRect;
    m_backBuffer = buffer;
}

#if ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
void LayerBackingStoreTile::paintPixmapTile(WebCore::TextureMapper* textureMapper, const WebCore::TransformationMatrix& transform, float opacity, WebCore::BitmapTexture* mask)
{
    FloatRect targetRect(m_targetRect);
    targetRect.scale(1. / m_scale);
    if (targetRect != rect())
        setRect(targetRect);
    textureMapper->drawTexture(m_textureId, 0x01, WebCore::FloatSize(1, 1), rect(), transform, opacity, mask);
}

void LayerBackingStoreTile::setPixmapTexture(const IntRect& sourceRect, const IntRect& targetRect, int pixmapId, uint32_t texId)
{
    m_sourceRect = sourceRect;
    m_targetRect = targetRect;
    m_pixmapId = pixmapId;
    m_textureId = texId;
}
#endif

void LayerBackingStore::createTile(int id, float scale)
{
    m_tiles.add(id, LayerBackingStoreTile(scale));
    m_scale = scale;
}

void LayerBackingStore::removeTile(int id)
{
    m_tiles.remove(id);
}

void LayerBackingStore::updateTile(int id, const IntRect& sourceRect, const IntRect& targetRect, ShareableBitmap* backBuffer)
{
    HashMap<int, LayerBackingStoreTile>::iterator it = m_tiles.find(id);
    ASSERT(it != m_tiles.end());
    it->second.setBackBuffer(targetRect, sourceRect, backBuffer);
}

PassRefPtr<BitmapTexture> LayerBackingStore::texture() const
{
    HashMap<int, LayerBackingStoreTile>::const_iterator end = m_tiles.end();
    for (HashMap<int, LayerBackingStoreTile>::const_iterator it = m_tiles.begin(); it != end; ++it) {
        RefPtr<BitmapTexture> texture = it->second.texture();
        if (texture)
            return texture;
    }

    return PassRefPtr<BitmapTexture>();
}

void LayerBackingStore::paintToTextureMapper(TextureMapper* textureMapper, const FloatRect&, const TransformationMatrix& transform, float opacity, BitmapTexture* mask)
{
#if !ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
    Vector<TextureMapperTile*> tilesToPaint;
#else
    Vector<LayerBackingStoreTile*> tilesToPaint;
#endif

    // We have to do this every time we paint, in case the opacity has changed.
    HashMap<int, LayerBackingStoreTile>::iterator end = m_tiles.end();

    FloatRect coveredRect;
    for (HashMap<int, LayerBackingStoreTile>::iterator it = m_tiles.begin(); it != end; ++it) {
        LayerBackingStoreTile& tile = it->second;

#if !ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
        if (!tile.texture())
            continue;
#else
        if (!tile.pixmapId())
            continue;
#endif

        if (tile.scale() == m_scale) {
            tilesToPaint.append(&tile);
            coveredRect.unite(tile.rect());
            continue;
        }

        // Only show the previous tile if the opacity is high, otherwise effect looks like a bug.
        // We show the previous-scale tile anyway if it doesn't intersect with any current-scale tile.
        if (opacity < 0.95 && coveredRect.intersects(tile.rect()))
            continue;

        tilesToPaint.prepend(&tile);
        coveredRect.unite(tile.rect());
    }

#if !ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
    for (size_t i = 0; i < tilesToPaint.size(); ++i)
        tilesToPaint[i]->paint(textureMapper, transform, opacity, mask);
#else
    for (size_t i = 0; i < tilesToPaint.size(); ++i)
        tilesToPaint[i]->paintPixmapTile(textureMapper, transform, opacity, mask);
#endif

}

void LayerBackingStore::swapBuffers(TextureMapper* textureMapper)
{
    HashMap<int, LayerBackingStoreTile>::iterator end = m_tiles.end();
    for (HashMap<int, LayerBackingStoreTile>::iterator it = m_tiles.begin(); it != end; ++it)
        it->second.swapBuffers(textureMapper);
}

#if ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
LayerBackingStore::~LayerBackingStore()
{
    m_pixmapTextures.clear();
}

void LayerBackingStore::updatePixmapTile(int id, const IntRect& sourceRect, const WebCore::IntRect& targetRect, int layerId, int pixmapId, TextureMapper* textureMapper)
{
    if(!m_layerId)
        m_layerId = layerId;

    HashMap<int, LayerBackingStoreTile>::iterator it = m_tiles.find(id);
    ASSERT(it != m_tiles.end());

    RefPtr<PixmapTexture> pixmapTexture;
    if (!m_pixmapTextures.contains(pixmapId)) {
        pixmapTexture = textureMapper->createPixmapTexture(pixmapId);
        m_pixmapTextures.add(pixmapId, pixmapTexture);
    } else {
        pixmapTexture = m_pixmapTextures.get(pixmapId);
    }

    if (it->second.pixmapId() > 0)
        m_freePixmaps.append(it->second.pixmapId());

    it->second.setPixmapTexture(sourceRect, targetRect, pixmapId, pixmapTexture->id());
}

int LayerBackingStore::tilePixmapId(int tileId)
{
    HashMap<int, LayerBackingStoreTile>::iterator it = m_tiles.find(tileId);
    return it->second.pixmapId();
}

#endif


}
