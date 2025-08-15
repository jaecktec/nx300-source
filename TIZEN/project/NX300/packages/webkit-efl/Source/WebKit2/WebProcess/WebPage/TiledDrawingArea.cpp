/*
 * Copyright (C) 2010, 2011 Nokia Corporation and/or its subsidiary(-ies)
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. AND ITS CONTRIBUTORS ``AS IS''
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL APPLE INC. OR ITS CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "TiledDrawingArea.h"

#if USE(TILED_BACKING_STORE)

#include "DrawingAreaProxyMessages.h"
#include "MessageID.h"
#include "UpdateInfo.h"
#include "WebCoreArgumentCoders.h"
#include "WebPage.h"
#include "WebProcess.h"

using namespace WebCore;

namespace WebKit {
#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
static const double cSemaphoreWaitTime = std::numeric_limits<double>::max(); // infinite time value for BinarySemaphore
#endif
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
class TilePoolEfl;
#endif
TiledDrawingArea::TiledDrawingArea(WebPage* webPage)
    : DrawingArea(DrawingAreaTypeTiled, webPage)
    , m_suspended(false)
    , m_isWaitingForUIProcess(false)
    , m_didSendTileUpdate(false)
    , m_mainBackingStore(adoptPtr(new TiledBackingStore(this, TiledBackingStoreRemoteTileBackend::create(this))))
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
    , m_tilePool(adoptPtr(new TilePoolEfl()))
#endif
{
#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
    m_recordingSurfaceSet = new RecordingSurfaceSet();
    m_recordingSurfaceSetStatus = RecordingSurfaceSetInit;
    m_changedZoomSet = false;
    m_finishLoadForRecordingSurfaceSet = false;
    m_paintWholeContentAfterLoadFinished = false;
    m_mainBackingStore->setDirtyUnionRect(IntRect(0, 0, 0, 0));
#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
    m_waitForSyncSemaphore.signal();
    m_isRenderNextFrame = false;
#endif
#endif
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
    m_tilePool->setTileSize(m_mainBackingStore->tileSize());
#endif
}

TiledDrawingArea::~TiledDrawingArea()
{
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
    m_tilePool.release();
#endif
}

void TiledDrawingArea::scroll(const IntRect& scrollRect, const IntSize& scrollDelta)
{
    // FIXME: Do something much smarter.
    setNeedsDisplay(scrollRect);
}

#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
bool TiledDrawingArea::recordingSurfaceSetEnableGet()
{
    return m_webPage->m_recordingSurfaceSetEnable;
}

void TiledDrawingArea::recordingSurfaceSetLoadStartSet()
{
    if (!recordingSurfaceSetEnableGet())
        return;

    m_recordingSurfaceSetStatus = RecordingSurfaceSetInit;
    m_recordingSurfaceSet->clear();
}

void TiledDrawingArea::recordingSurfaceSetLoadFinishedSet(bool isFinishLoad)
{
    if (!recordingSurfaceSetEnableGet())
        return;

    m_finishLoadForRecordingSurfaceSet = isFinishLoad;
}

void TiledDrawingArea::recordingSurfaceSetRebuild(RecordingSurfaceSet* recordingSurfaceSet, float scale)
{
    size_t size = recordingSurfaceSet->size();

    for (size_t index = 0; index < size; index++) {
        if (recordingSurfaceSet->upToDate(index))
            continue;

        const WebCore::IntRect& contentRect = recordingSurfaceSet->bounds(index);

        // Create Recording surface
        cairo_surface_t * recordingSurfaceCairo;
        cairo_t * recordingContextCairo;
        cairo_rectangle_t extents = {0, 0, ceil(contentRect.width()*scale), ceil(contentRect.height()*scale)};

        recordingSurfaceCairo = cairo_recording_surface_create(CAIRO_CONTENT_COLOR_ALPHA, &extents);
        recordingContextCairo = cairo_create(recordingSurfaceCairo);

        cairo_status_t status = cairo_status(recordingContextCairo);
        if (status != CAIRO_STATUS_SUCCESS) {
            printf("failed to create cairo: %s", cairo_status_to_string(status));
            cairo_surface_destroy(recordingSurfaceCairo);
            return;
        }

        // Recording
        IntRect rect(contentRect.x(), contentRect.y(), contentRect.width(), contentRect.height());
        cairo_scale(recordingContextCairo, scale, scale);
        cairo_translate(recordingContextCairo, -contentRect.x(), -contentRect.y());

        WebCore::GraphicsContext gc(recordingContextCairo);
        cairo_save(recordingContextCairo);
        gc.save();
        gc.clip(rect);

        m_webPage->recordingSurfaceSetPaintContents(&gc, rect);

        status = cairo_status(recordingContextCairo);
        if (status != CAIRO_STATUS_SUCCESS) {
            printf("failed to create cairo: %s", cairo_status_to_string(status));
            cairo_surface_destroy(recordingSurfaceCairo);
            return;
        }

        gc.restore();
        cairo_restore(recordingContextCairo);

        recordingSurfaceSet->setRecordingSurface(index, recordingSurfaceCairo, recordingContextCairo);
    }
}

void TiledDrawingArea::recordingSurfaceSetRecord(const WebCore::IntRect& rect, float scale)
{
    IntSize contentSize = m_webPage->contentsSize();
    IntRect contentRect(0, 0, ceil(contentSize.width()), ceil(contentSize.height()));

    if (rect.isEmpty() || contentRect.isEmpty())
        return;

    IntRect intersectRect(rect.x(), rect.y(), rect.width(), rect.height());

    if (rect.x() < contentRect.x() || rect.y() < contentRect.y() || rect.width() > contentRect.width() || rect.height() > contentRect.height())
        intersectRect.intersect(contentRect);

     if (intersectRect.isEmpty())
        return;

    m_recordingSurfaceSetStatus = RecordingSurfaceSetInit;

    if ((m_finishLoadForRecordingSurfaceSet && !m_paintWholeContentAfterLoadFinished) || (m_finishLoadForRecordingSurfaceSet && m_changedZoomSet)) {
        m_recordingSurfaceSet->clear();
        m_recordingSurfaceSet->add(contentRect, scale);
        m_paintWholeContentAfterLoadFinished = true;
    } else
        m_recordingSurfaceSet->add(intersectRect, scale);

    recordingSurfaceSetRebuild(m_recordingSurfaceSet, scale);
    m_recordingSurfaceSetStatus = RecordingSurfaceSetComplete;
    m_changedZoomSet = false;
}

void TiledDrawingArea::recordingSurfaceSetReplay(WebCore::GraphicsContext& graphicsContext, const WebCore::IntRect& rect)
{
    if (m_recordingSurfaceSetStatus == RecordingSurfaceSetComplete) {
        cairo_t* cairoContext = ((WebCore::PlatformContextCairo *)graphicsContext.platformContext())->cr();
        m_recordingSurfaceSet->draw(cairoContext, rect);
    }
}

void TiledDrawingArea::setNeedsDisplay(const IntRect& rect)
{
    if (recordingSurfaceSetEnableGet()) {
        IntSize contentSize = m_webPage->contentsSize();
        IntRect contentRect(0, 0, ceil(contentSize.width()), ceil(contentSize.height()));

        if (rect.isEmpty() || contentRect.isEmpty())
            return;

        IntRect intersectRect(rect.x(), rect.y(), rect.width(), rect.height());

        if (m_finishLoadForRecordingSurfaceSet) {
            if (rect.x() < contentRect.x() || rect.y() < contentRect.y() || rect.width() > contentRect.width() || rect.width() > contentRect.height())
                intersectRect.intersect(contentRect);
        }

        m_mainBackingStore->uniteDirtyUnionRect(intersectRect);
#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
        m_mainBackingStore->startTileBufferUpdateTimer();
#else
        m_mainBackingStore->invalidate(rect);
#endif
    } else
        m_mainBackingStore->invalidate(rect);
}

#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
void TiledDrawingArea::updateTileBuffers()
{
    m_mainBackingStore->updateTileBuffers();
    m_waitForSyncSemaphore.signal();
}

void TiledDrawingArea::scheduleUpdateTileBuffersAsync()
{
    if (m_mainBackingStore->contentsFrozen()  || !tiledBackingStoreUpdatesAllowed())
        return;

    m_waitForSyncSemaphore.wait(cSemaphoreWaitTime);
    m_mainBackingStore->updateTileBuffersBegin();
    WebProcess::shared().paintThreadWorkQueue()->dispatch(bind(&TiledDrawingArea::updateTileBuffers, this));
}
#endif
#else
void TiledDrawingArea::setNeedsDisplay(const IntRect& rect)
{
    m_mainBackingStore->invalidate(rect);
}
#endif

void TiledDrawingArea::setSize(const IntSize& viewSize)
{
    ASSERT(!m_suspended);
    ASSERT_ARG(viewSize, !viewSize.isEmpty());

    m_webPage->setSize(viewSize);
}

void TiledDrawingArea::setVisibleContentRectAndScale(const WebCore::IntRect& visibleContentsRect, float scale)
{
#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
    if (recordingSurfaceSetEnableGet())
        m_waitForSyncSemaphore.wait(cSemaphoreWaitTime);
#endif
    m_visibleContentRect = visibleContentsRect;

    if (scale != m_mainBackingStore->contentsScale()) {
#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
        if (recordingSurfaceSetEnableGet()) {
            m_changedZoomSet = true;
            recordingSurfaceSetRecord(visibleContentsRect, scale);
            m_mainBackingStore->setDirtyUnionRect(IntRect(0, 0, 0, 0));
        }
#endif
        // Keep the tiles for the previous scale until enough content is available to be shown on the screen for the new scale.
        // If we already have a previous set of tiles it means that two scale changed happened successively.
        // In that case, make sure that our current main tiles have more content to show than the "previous previous"
        // within the visible rect before replacing it.
        if (!m_previousBackingStore)
            m_previousBackingStore = m_mainBackingStore.release();

        m_mainBackingStore = adoptPtr(new TiledBackingStore(this, TiledBackingStoreRemoteTileBackend::create(this)));
        m_mainBackingStore->setContentsScale(scale);
    }/* else
        m_mainBackingStore->adjustVisibleRect();*/

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
    m_tilePool->setMaxTileCount(m_mainBackingStore->maxTileCount());
#endif

#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
    if (recordingSurfaceSetEnableGet())
        m_waitForSyncSemaphore.signal();
#endif
}

void TiledDrawingArea::setVisibleContentRectTrajectoryVector(const WebCore::FloatPoint& trajectoryVector)
{
#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
    if (recordingSurfaceSetEnableGet())
        m_waitForSyncSemaphore.wait(cSemaphoreWaitTime);
#endif
    //m_mainBackingStore->setVisibleRectTrajectoryVector(trajectoryVector);
#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
    if (recordingSurfaceSetEnableGet())
        m_waitForSyncSemaphore.signal();
#endif
}

void TiledDrawingArea::renderNextFrame()
{
#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
    if (recordingSurfaceSetEnableGet()) {
        m_waitForSyncSemaphore.wait(cSemaphoreWaitTime);
        m_waitForSyncSemaphore.signal();
    }
#endif
    m_isWaitingForUIProcess = false;
#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
    if (recordingSurfaceSetEnableGet())
        scheduleUpdateTileBuffersAsync();
    else
        m_mainBackingStore->updateTileBuffers();
#else
    m_mainBackingStore->updateTileBuffers();
#endif
}

void TiledDrawingArea::suspendPainting()
{
    ASSERT(!m_suspended);

    m_suspended = true;
}

void TiledDrawingArea::resumePainting()
{
    ASSERT(m_suspended);

    m_suspended = false;
#if ENABLE(TIZEN_RECORDING_SURFACE_PAINT_THREAD)
    if (recordingSurfaceSetEnableGet())
        scheduleUpdateTileBuffersAsync();
    else
        m_mainBackingStore->updateTileBuffers();
#else
    m_mainBackingStore->updateTileBuffers();
#endif
}

void TiledDrawingArea::tiledBackingStorePaintBegin()
{
    m_webPage->layoutIfNeeded();

#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
    if (recordingSurfaceSetEnableGet()) {
        if (m_mainBackingStore->dirtyUnionRect().isEmpty())
            return;

        recordingSurfaceSetRecord(m_mainBackingStore->dirtyUnionRect(), m_mainBackingStore->contentsScale());
        m_mainBackingStore->setDirtyUnionRect(IntRect(0, 0, 0, 0));
    }
#endif
}

void TiledDrawingArea::tiledBackingStorePaint(GraphicsContext* graphicsContext, const IntRect& contentRect)
{
#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
    if (recordingSurfaceSetEnableGet())
        recordingSurfaceSetReplay(*graphicsContext, contentRect);
    else
        m_webPage->drawRect(*graphicsContext, contentRect);
#else
    m_webPage->drawRect(*graphicsContext, contentRect);
#endif
}

void TiledDrawingArea::tiledBackingStorePaintEnd(const Vector<IntRect>& paintedArea)
{
    if (m_didSendTileUpdate) {
        // Since we know that all tile updates following a page invalidate will all be rendered
        // in one paint pass for all the tiles, we can send the swap tile message here.
        m_webPage->send(Messages::DrawingAreaProxy::DidRenderFrame());
        m_isWaitingForUIProcess = true;
        m_didSendTileUpdate = false;

        // Make sure that we destroy the previous backing store and remove its tiles only after DidRenderFrame
        // was sent to swap recently created tiles' buffer. Else a frame could be rendered after the previous
        // tiles were removed and before the new tile have their first back buffer swapped.
        if (m_previousBackingStore/* && m_mainBackingStore->coverageRatio(m_visibleContentRect) >= 1.0f*/)
            m_previousBackingStore.clear();
    }
}

bool TiledDrawingArea::tiledBackingStoreUpdatesAllowed() const
{
    return !m_suspended && !m_isWaitingForUIProcess;
}

IntRect TiledDrawingArea::tiledBackingStoreContentsRect()
{
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    IntSize contentsSize = m_webPage->contentsSize();

    if (contentsSize.width() == 0 || contentsSize.height() == 0)
        contentsSize = m_webPage->size();

    return IntRect(IntPoint::zero(), contentsSize);
#else
    return IntRect(IntPoint::zero(), m_webPage->size());
#endif
}

IntRect TiledDrawingArea::tiledBackingStoreVisibleRect()
{
    return m_visibleContentRect;
}

Color TiledDrawingArea::tiledBackingStoreBackgroundColor() const
{
    return Color::transparent;
}

void TiledDrawingArea::createTile(int tileID, const UpdateInfo& updateInfo)
{
    m_webPage->send(Messages::DrawingAreaProxy::CreateTile(tileID, updateInfo));
    m_didSendTileUpdate = true;
}
void TiledDrawingArea::updateTile(int tileID, const UpdateInfo& updateInfo)
{
    m_webPage->send(Messages::DrawingAreaProxy::UpdateTile(tileID, updateInfo));
    m_didSendTileUpdate = true;
}
void TiledDrawingArea::removeTile(int tileID)
{
    m_webPage->send(Messages::DrawingAreaProxy::RemoveTile(tileID));
}
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
void TiledDrawingArea::freePixmap(int pixmapId)
{
    tilePool()->freeTile(pixmapId);
}
#endif

#if USE(ACCELERATED_COMPOSITING) && USE(TEXTURE_MAPPER)
void TiledDrawingArea::didReceiveLayerTreeHostMessage(CoreIPC::Connection* connection, CoreIPC::MessageID, CoreIPC::ArgumentDecoder* arguments)
{
}
#endif
} // namespace WebKit

#endif // USE(TILED_BACKING_STORE)
