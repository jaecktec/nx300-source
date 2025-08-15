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
#include "TiledBackingStoreRemoteTile.h"

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
#include "GraphicsContext.h"
#include "TiledBackingStoreClient.h"
#include "TilePoolEfl.h"
#include <WebCore/CairoUtilities.h>
#include <WebCore/PlatformContextCairo.h>
#include <wtf/RefPtr.h>

// timestamp
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>

static unsigned int timeDiff(struct timeval *begin, struct timeval *end) // timestamp
{
    return (end->tv_usec < begin->tv_usec)?(end->tv_usec + 1000000 - begin->tv_usec) : (end->tv_usec - begin->tv_usec);
}

using namespace WebCore;

namespace WebKit {
bool TiledBackingStoreRemoteTileBufferEfl::drawPixmap()
{
    SharedPixmapEfl* sharedPixmap = m_client->tilePool()->getPixmapFromTilePool();
    if (!sharedPixmap)
        return false;

    if (!sharedPixmap->lockSurface()) {
        m_client->tilePool()->freeTile(sharedPixmap->id());
        return false;
    }
    if (!sharedPixmap->querySurface((int*)&m_eglImgData)) {
        sharedPixmap->unlockSurface();
        m_client->tilePool()->freeTile(sharedPixmap->id());
        return false;
    }

    RefPtr<cairo_surface_t> surface = cairo_image_surface_create_for_data(static_cast<unsigned char*>(m_eglImgData), CAIRO_FORMAT_ARGB32,
        m_client->tilePool()->tileSize().width(), m_client->tilePool()->tileSize().height(), 4 * m_client->tilePool()->tileSize().width());
    RefPtr<cairo_t> bitmapContext = adoptRef(cairo_create(surface.get()));

    OwnPtr<WebCore::GraphicsContext> graphicsContext = adoptPtr(new GraphicsContext(bitmapContext.get()));
    graphicsContext->clearRect(WebCore::FloatRect(WebCore::FloatPoint(0, 0), m_client->tilePool()->tileSize()));

#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
    if (m_tiledBackingStore->client()->recordingSurfaceSetEnableGet()) {
        m_tiledBackingStore->client()->tiledBackingStorePaint(graphicsContext.get(), m_rect);
    } else
#endif
    {
        graphicsContext->translate(-m_rect.x(), -m_rect.y());
        graphicsContext->scale(FloatSize(m_tiledBackingStore->contentsScale(), m_tiledBackingStore->contentsScale()));
        m_tiledBackingStore->client()->tiledBackingStorePaint(graphicsContext.get(), m_tiledBackingStore->mapToContents(m_rect));
    }

    m_pixmapID = sharedPixmap->id();

     if (!sharedPixmap->unlockSurface())
        return false;
    return true;
}
} // namespace WebKit

#endif // ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
