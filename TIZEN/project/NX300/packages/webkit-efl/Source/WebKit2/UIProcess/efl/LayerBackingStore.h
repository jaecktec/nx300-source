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

#ifndef LayerBackingStore_h
#define LayerBackingStore_h

#include "HashMap.h"
#include "ShareableBitmap.h"
#include "TextureMapper.h"
#include "TextureMapperBackingStore.h"

namespace WebKit {
class LayerBackingStoreTile : public WebCore::TextureMapperTile {
public:
    LayerBackingStoreTile(float scale = 1)
        : TextureMapperTile(WebCore::FloatRect())
        , m_scale(scale)
#if ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
        , m_pixmapId(0)
        , m_textureId(0)
#endif
    {
    }

    inline float scale() const { return m_scale; }
    void swapBuffers(WebCore::TextureMapper*);
    void setBackBuffer(const WebCore::IntRect&, const WebCore::IntRect&, ShareableBitmap* buffer);

#if ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
    void paintPixmapTile(WebCore::TextureMapper*, const WebCore::TransformationMatrix&, float, WebCore::BitmapTexture* mask);
    void setPixmapTexture(const WebCore::IntRect& sourceRect, const WebCore::IntRect& targetRect, int pixmapId, uint32_t texId);
    int pixmapId() { return m_pixmapId; }
#endif

private:
    RefPtr<ShareableBitmap> m_backBuffer;
    WebCore::IntRect m_sourceRect;
    WebCore::IntRect m_targetRect;
    float m_scale;

#if ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
    int m_pixmapId;
    uint32_t m_textureId;
#endif

};

class LayerBackingStore : public WebCore::TextureMapperBackingStore {
public:
    void createTile(int, float);
    void removeTile(int);
    void updateTile(int, const WebCore::IntRect&, const WebCore::IntRect&, ShareableBitmap*);
    static PassRefPtr<LayerBackingStore> create() { return adoptRef(new LayerBackingStore); }
    void swapBuffers(WebCore::TextureMapper*);
    PassRefPtr<WebCore::BitmapTexture> texture() const;
    virtual void paintToTextureMapper(WebCore::TextureMapper*, const WebCore::FloatRect&, const WebCore::TransformationMatrix&, float, WebCore::BitmapTexture*);

#if ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
    ~LayerBackingStore();
    void clearFreePixmapTiles() { m_freePixmaps.clear(); }
    const Vector<int>* freePixmapTiles() { return &m_freePixmaps; }
    int layerId() const { return m_layerId; }
    void updatePixmapTile(int id, const WebCore::IntRect& sourceRect, const WebCore::IntRect& target, int layerId, int pixmapId, WebCore::TextureMapper* textureMapper);
    int tilePixmapId(int tileId);
#endif

private:
    LayerBackingStore()
        : m_scale(1.)
#if ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
        , m_layerId(0)
#endif
    { }
    HashMap<int, LayerBackingStoreTile> m_tiles;
    float m_scale;

#if ENABLE(TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP)
    Vector<int> m_freePixmaps;
    uint32_t m_layerId;
    HashMap<int, RefPtr<WebCore::PixmapTexture> > m_pixmapTextures;
#endif

};

}
#endif // LayerBackingStore_h
