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

#include "config.h"

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)

#include "TilePoolEfl.h"

#include <stdio.h>

using namespace WebCore;

namespace WebKit {
#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
static const double cSemaphoreWaitTime = std::numeric_limits<double>::max(); // infinite time value for BinarySemaphore
#endif
TilePoolEfl::TilePoolEfl()
    : m_sizeMultiplier(3)
    , m_maxTileCount(0)
{
#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
    m_waitForSyncSemaphore.signal();
#endif
}

TilePoolEfl::~TilePoolEfl()
{
    TilePoolMap::iterator end = m_tilePoolMap.end();
    for (TilePoolMap::iterator iter = m_tilePoolMap.begin(); iter != end; ++iter) {
        RefPtr<PixmapTileInfo> tileInfo = iter->second;
        tileInfo.release();
    }
}

SharedPixmapEfl* TilePoolEfl::getPixmapFromTilePool()
{
    TilePoolMap::iterator end = m_tilePoolMap.end();
    for (TilePoolMap::iterator iter = m_tilePoolMap.begin(); iter != end; ++iter) {
        RefPtr<PixmapTileInfo> tileInfo = iter->second;
        if (!tileInfo->m_used) {
            tileInfo->m_used = true;
            return tileInfo->m_sharedPixampEfl.get();
        }
    }
    if (canCreateTile())
        return createTile();
    return 0;
}

bool TilePoolEfl::canCreateTile()
{
    int size = m_maxTileCount * m_sizeMultiplier;

    // FIXME : It's temporary value for the memory limitation.
    if (size > 100)
        size = 100;

    if (m_tilePoolMap.size() < size)
        return true;
    else
        return false;
}

SharedPixmapEfl* TilePoolEfl::createTile()
{
    RefPtr<PixmapTileInfo> newTile = new PixmapTileInfo(m_defaultTileSize);
    if (!newTile->m_sharedPixampEfl.get())
        return 0;

    m_tilePoolMap.add(newTile->m_sharedPixampEfl->id(), newTile);
    newTile->m_used = true;
    return newTile->m_sharedPixampEfl.get();
}

void TilePoolEfl::freeTile(int pixmapId)
{
#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
    if (!m_tilePoolWaitSyncThreadWorkQueue)
        m_tilePoolWaitSyncThreadWorkQueue = adoptPtr(new WorkQueue("TilePoolWaitThreadWorkQueue"));
    RefPtr<PixmapTileInfo> tileInfo = m_tilePoolMap.get(pixmapId);

    m_waitForSyncSemaphore.wait(cSemaphoreWaitTime);
    m_freeTiles.append(tileInfo);
    m_waitForSyncSemaphore.signal();

    m_tilePoolWaitSyncThreadWorkQueue->dispatch(bind(&TilePoolEfl::tilePoolWaitSyncThreadWork, this));
#else
    RefPtr<PixmapTileInfo> tileInfo = m_tilePoolMap.get(pixmapId);
    tileInfo->m_used = false;
#endif
}

#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
void TilePoolEfl::tilePoolWaitSyncThreadWork()
{
    m_waitForSyncSemaphore.wait(cSemaphoreWaitTime);
    RefPtr<PixmapTileInfo> tileInfo = m_freeTiles[0];
    m_waitForSyncSemaphore.signal();

    tileInfo->m_sharedPixampEfl->lockSurface();
    tileInfo->m_sharedPixampEfl->unlockSurface();
    tileInfo->m_used = false;

    m_waitForSyncSemaphore.wait(cSemaphoreWaitTime);
    m_freeTiles.remove(0);
    m_waitForSyncSemaphore.signal();
}
#endif


TilePoolEfl::PixmapTileInfo::PixmapTileInfo(IntSize& tileSize)
    : m_used(false)
{
    m_sharedPixampEfl =  WebCore::SharedPixmapEfl::create(tileSize.width(), tileSize.height(), true);
}

}
#endif

