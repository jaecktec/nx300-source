/*
*   Copyright (C) 2011 Samsung Electronics
*
*   This library is free software; you can redistribute it and/or
*   modify it under the terms of the GNU Library General Public
*   License as published by the Free Software Foundation; either
*   version 2 of the License, or (at your option) any later version.
*
*   This library is distributed in the hope that it will be useful,
*   but WITHOUT ANY WARRANTY; without even the implied warranty of
*   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
*   Library General Public License for more details.
*
*   You should have received a copy of the GNU Library General Public License
*   along with this library; see the file COPYING.LIB.  If not, write to
*   the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
*   Boston, MA 02110-1301, USA.
*/

#ifndef TilePoolEfl_h
#define TilePoolEfl_h

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)

#include "TiledBackingStore.h"
#include "efl/SharedPixmapEfl.h"
#include <wtf/HashMap.h>
#include <wtf/RefPtr.h>
#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
#include "WorkQueue.h"
#include "BinarySemaphore.h"
namespace CoreIPC {
class BinarySemaphore;
}
#endif

namespace WebCore {
class SharedPixmapEfl;
}
using namespace WebCore;

namespace WebKit {
#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
class TilePoolEfl : public ThreadSafeRefCounted<TilePoolEfl>{
#else
class TilePoolEfl {
#endif
public :
    TilePoolEfl();
    ~TilePoolEfl();
    SharedPixmapEfl* getPixmapFromTilePool();
    void freeTile(int pixmapId);
    const IntSize& tileSize() const { return m_defaultTileSize; }
    void setTileSize(const IntSize& defaultTileSize) { m_defaultTileSize = defaultTileSize; }
    void setMaxTileCount(unsigned maxTileCount) { m_maxTileCount = maxTileCount; }
private :
    bool canCreateTile();
    SharedPixmapEfl* createTile();
#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
    void tilePoolWaitSyncThreadWork();
#endif
    class PixmapTileInfo : public RefCounted<PixmapTileInfo>  {
    public :
        PixmapTileInfo(IntSize& tileSize);
        bool m_used;
        OwnPtr<WebCore::SharedPixmapEfl> m_sharedPixampEfl;
    };
    typedef HashMap<int, RefPtr<PixmapTileInfo> > TilePoolMap;
    TilePoolMap m_tilePoolMap;
    IntSize m_defaultTileSize;
    unsigned m_maxTileCount;

    // FIXME: this value shoule be set as same value as TiledBackingStore::m_keepAreaMultiplier by TiledDrawingArea.
    float m_sizeMultiplier;
#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
    Vector<RefPtr<PixmapTileInfo> > m_freeTiles;
    OwnPtr<WorkQueue> m_tilePoolWaitSyncThreadWorkQueue;
    CoreIPC::BinarySemaphore m_waitForSyncSemaphore;
#endif
};
}
#endif
#endif
#endif
