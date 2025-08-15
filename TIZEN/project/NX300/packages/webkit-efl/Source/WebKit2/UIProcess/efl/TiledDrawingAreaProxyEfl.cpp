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
#include "TiledDrawingAreaProxy.h"

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
#include "ewk_private.h"
#include "ShareableBitmap.h"
#include "UpdateInfo.h"
#include "WKAPICast.h"
#include "WebPageProxy.h"
#include "DrawingAreaMessages.h"
#include "DrawingAreaProxyMessages.h"
#include "MessageID.h"
#include "NotImplemented.h"
#include "WebCoreArgumentCoders.h"
#include "WebPageProxy.h"
#include "WebProcessProxy.h"
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
#include "Ecore_X.h"
#include <EGL/egl.h>
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
#include <EGL/eglext.h>
#endif
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>

// Below is defined In X.h
#undef None
#undef Above
#undef Below
#undef Auto
#undef Complex
#undef Status
#undef CursorShape
#undef FocusIn
#undef FocusOut
#undef KeyPress
#undef KeyRelease
#undef Unsorted
#undef Bool
#undef FontChange
#undef GrayScale
#undef NormalState
#undef True
#undef False

#define VERTEX_ARRAY 0
#define TEXCOORD_ARRAY 1
#define RENDER_OUTPUT_PIXEL 24

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
PFNEGLCREATEIMAGEKHRPROC glTileEglCreateImageKHR;
PFNEGLDESTROYIMAGEKHRPROC glTileEglDestroyImageKHR;
PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glTileGlEGLImageTargetTexture2DOES2;
#endif

const unsigned short glTileIndexVer[] = { 0, 1, 2, 0, 2, 3 };

float glScaleMatrix[] = {
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    0, 0, 0, 1
};

float glTileMatrixVerticesData[] = {
    -1, 1, 0, // Top left
    0, 0,
    1, 1, 0, // Top right
    1, 0,
    1, -1, 0, // Bottom right
    1, 1,
    -1, -1, 0, // Bottom left
    0, 1
};

EGLint glTileConfigAttribs[] = {
    EGL_LEVEL, 0,
    EGL_ALPHA_SIZE, 8,
    EGL_BLUE_SIZE, 8,
    EGL_GREEN_SIZE, 8,
    EGL_RED_SIZE, 8,
    EGL_SURFACE_TYPE, EGL_PIXMAP_BIT,
    EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
    EGL_DEPTH_SIZE, 0,
    EGL_STENCIL_SIZE, 0,
    EGL_NONE
};
EGLint glTileContextAttribs[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };

const char* glTileFShaderStr = "\
    uniform sampler2D sampler2d;\
    varying mediump vec2 myTexCoord;\
    void main (void)\
    {\
        gl_FragColor = texture2D(sampler2d, myTexCoord);\
    }";

const char* glTileVShaderStr = "\
    attribute highp vec4 myVertex;\
    attribute mediump vec4 myUV;\
    uniform mediump mat4 myPMVMatrix;\
    varying mediump vec2 myTexCoord;\
    void main(void)\
    {\
        gl_Position = myPMVMatrix * myVertex;\
        myTexCoord = myUV.st;\
    }";
#endif

using namespace WebCore;

namespace WebKit {

static const int defaultTileSize = 512;

static WebCore::IntPoint innerBottomRight(const WebCore::IntRect& rect)
{
    // Actually, the rect does not contain rect.maxX(). Refer to IntRect::contain.
    return WebCore::IntPoint(rect.maxX() - 1, rect.maxY() - 1);
}

static WebCore::Tile::Coordinate tileCoordinateForPoint(const WebCore::IntPoint& point)
{
    int x = point.x() / defaultTileSize;
    int y = point.y() / defaultTileSize;
    return WebCore::Tile::Coordinate(std::max(x, 0), std::max(y, 0));
}

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
TiledDrawingAreaProxy::TileInfoEfl::TileInfoEfl(WebCore::Tile::Coordinate coordinate, float scaleFactor, const WebCore::IntRect& tileRect)
    : m_coordinate(coordinate)
    , m_scaleFactor(scaleFactor)
    , m_isUpdated(false)
    , m_rect(tileRect)
    , m_pixmapId(0)
    , m_img(0)
{
    glGenTextures(1, &m_texture);
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
    m_rect.setWidth(defaultTileSize);
    m_rect.setHeight(defaultTileSize);
#endif
}
TiledDrawingAreaProxy::TileInfoEfl::~TileInfoEfl()
{
    glDeleteTextures(1, &m_texture);
}
#endif

void TiledDrawingAreaProxy::updateWebView(const Vector<IntRect>& paintedArea)
{

}

WebPageProxy* TiledDrawingAreaProxy::page()
{
    return m_webPageProxy;
}

void TiledDrawingAreaProxy::displayViewportIfNeeded(const WebCore::IntRect& visibleContentRect, float scale)
{
    Tile::Coordinate topLeft = tileCoordinateForPoint(visibleContentRect.location());
    Tile::Coordinate bottomRight = tileCoordinateForPoint(innerBottomRight(visibleContentRect));
    HashMap<unsigned int, RefPtr<TileInfoEfl> >::iterator end = m_tileInfoMap.end();
    RefPtr<TileInfoEfl> tileInfo;
    bool isViewportTileUpdated = false;

    // Check tiles of viewport is updated.
    // If tiles in the viewport are updated, call displayViewport() to display them.
    for (HashMap<unsigned int, RefPtr<TileInfoEfl> >::iterator iter = m_tileInfoMap.begin(); iter != end; ++iter) {
        tileInfo = iter->second;
        if (tileInfo->coordinate().x() >= topLeft.x() && tileInfo->coordinate().x() <= bottomRight.x()
            && tileInfo->coordinate().y() >= topLeft.y() && tileInfo->coordinate().y() <= bottomRight.y()
            && tileInfo->scaleFactor() == scale
            && tileInfo->isUpdated()) {
            isViewportTileUpdated = true;
            tileInfo->setIsUpdated(false);
        }
    }

    if (isViewportTileUpdated)
        displayViewport(visibleContentRect, scale);
}

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
void TiledDrawingAreaProxy::displayViewport(const WebCore::IntRect& visibleContentRect, float scale)
{
    // The weak zooming is over when displayViewport() is called, so set m_zooming to false.
    m_zooming = false;

    int x, y, width, height;
    m_visibleContentRect = visibleContentRect;
    Evas_Object* image = ewk_view_image_get(m_webView);
    evas_object_geometry_get(image, &x, &y, &width, &height);

    if (width == 0)
        width = m_windowW;

    if (height == 0)
        height = m_windowH;

    if ((m_windowW != width) || (m_windowH != height))
        setEglSurfaceSize(width, height);

    setGlDrawing(1);

    Tile::Coordinate topLeft = tileCoordinateForPoint(visibleContentRect.location());
    Tile::Coordinate bottomRight = tileCoordinateForPoint(innerBottomRight(visibleContentRect));
    TileHashMap::iterator end = m_tileInfoMap.end();
    RefPtr<TileInfoEfl> tileInfo;

    bool isTileDrawn = false;
    for (int yCoordinate = topLeft.y(); yCoordinate <= bottomRight.y(); ++yCoordinate) {
        for (int xCoordinate = topLeft.x(); xCoordinate <= bottomRight.x(); ++xCoordinate) {
            TileHashMap::iterator end = m_tileInfoMap.end();
            bool tileExist = false;
            Tile::Coordinate tileCoord(xCoordinate, yCoordinate);
            for (TileHashMap::iterator iter = m_tileInfoMap.begin(); iter != end; ++iter) {
                tileInfo = iter->second;
                if (tileInfo->coordinate() == Tile::Coordinate(xCoordinate, yCoordinate)
                     && (tileInfo->scaleFactor() == scale)) {
                    tileExist = true;
                    break;
                }
            }
            if (tileExist)
                drawTexture(tileInfo, xCoordinate, yCoordinate, WebCore::IntPoint(0, 0), 1, false);
            else
                drawTexture(0, xCoordinate, yCoordinate, WebCore::IntPoint(0, 0), 1, false);
            isTileDrawn = true;
        }
    }
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
    if (!freePixmaps.isEmpty())
        freePixmap();
#else
    if (!freePixmaps.isEmpty())
        ewk_view_gl_tiled_callback_post_render_set(m_webView);
#endif
#endif
    if (isTileDrawn)
        evas_object_image_data_update_add(image, 0, 0, width, height);
}

bool TiledDrawingAreaProxy::scaleViewport(const IntPoint& baseScrollPosition, const IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor)
{
    if (m_zooming)
        return false;
    m_zooming = true;

    int width, height;
    Evas_Object* image = ewk_view_image_get(m_webView);
    evas_object_geometry_get(m_webView, 0, 0, &width, &height);

    Tile::Coordinate topLeft = tileCoordinateForPoint(baseScrollPosition);
    Tile::Coordinate bottomRight = tileCoordinateForPoint(innerBottomRight(IntRect(baseScrollPosition, IntSize(width, height))));

    TileHashMap::iterator end = m_tileInfoMap.end();
    for (TileHashMap::iterator iter = m_tileInfoMap.begin(); iter != end; ++iter) {
        int tileX = iter->second->coordinate().x();
        int tileY = iter->second->coordinate().y();
        if (tileX < topLeft.x())
            topLeft.setX(tileX);
        if (tileY < topLeft.y())
            topLeft.setY(tileY);
        if (tileX > bottomRight.x())
            bottomRight.setX(tileX);
        if (tileY > bottomRight.y())
            bottomRight.setY(tileY);
    }
    double scaleDiff = newScaleFactor / baseScaleFactor;
    setGlDrawing(scaleDiff);

    RefPtr<TileInfoEfl> tileInfo;
    bool isTileDrawn = false;
    for (int yCoordinate = topLeft.y(); yCoordinate <= bottomRight.y(); ++yCoordinate) {
        for (int xCoordinate = topLeft.x(); xCoordinate <= bottomRight.x(); ++xCoordinate) {
            TileHashMap::iterator end = m_tileInfoMap.end();
            bool tileExist = false;
            Tile::Coordinate tileCoord(xCoordinate, yCoordinate);
            for (TileHashMap::iterator iter = m_tileInfoMap.begin(); iter != end; ++iter) {
                tileInfo = iter->second;
                if (tileInfo->coordinate() == tileCoord && (tileInfo->scaleFactor() == baseScaleFactor)) {
                    tileExist = true;
                    break;
                }
            }
            if (tileExist)
                drawTexture(tileInfo, xCoordinate, yCoordinate, basisPoint, scaleDiff, true);
            else
                drawTexture(0, xCoordinate, yCoordinate, basisPoint, scaleDiff, true);
            isTileDrawn = true;
        }
    }
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
#if ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
    if (!freePixmaps.isEmpty())
        freePixmap();
#else
    if (!freePixmaps.isEmpty())
        ewk_view_gl_tiled_callback_post_render_set(m_webView);
#endif
#endif
    if (isTileDrawn)
        evas_object_image_data_update_add(image, 0, 0, width, height);

    return true;
}
#else
void TiledDrawingAreaProxy::displayViewport(const WebCore::IntRect& visibleContentRect, float scale)
{
    // The weak zooming is over when displayViewport() is called, so set m_zooming to false.
    m_zooming = false;

    int x, y, width, height, xCoordinate, yCoordinate;
    Evas_Object* image = ewk_view_image_get(m_webView);
    evas_object_geometry_get(image, &x, &y, &width, &height);

    // The stride is always a multiple of 8 when we set image's content hint as
    // EVAS_IMAGE_CONTENT_HINT_DYNAMIC, so 'stride / 4' can be different from image's width.
    // We have to set image's width with 'stride / 4' in this case in order to show correct image.
    int realImageWidth = evas_object_image_stride_get(image) / 4;
    if (realImageWidth != width) {
        evas_object_image_size_set(image, realImageWidth, height);
        width = realImageWidth;
    }

    uint8_t* pixels = static_cast<uint8_t*>(evas_object_image_data_get(image, true));
    cairo_surface_t* cairo_surface = cairo_image_surface_create_for_data(pixels, CAIRO_FORMAT_ARGB32, width, height, width*4);
    cairo_t* mainCr = cairo_create(cairo_surface);
    cairo_set_operator (mainCr, CAIRO_OPERATOR_SOURCE);

    Tile::Coordinate topLeft = tileCoordinateForPoint(visibleContentRect.location());
    Tile::Coordinate bottomRight = tileCoordinateForPoint(innerBottomRight(visibleContentRect));
    HashMap<unsigned int, RefPtr<TileInfoEfl> >::iterator end = m_tileInfoMap.end();
    for (yCoordinate = topLeft.y(); yCoordinate <= bottomRight.y(); ++yCoordinate) {
        for (xCoordinate = topLeft.x(); xCoordinate <= bottomRight.x(); ++xCoordinate) {
            RefPtr<TileInfoEfl> tileInfo;
            bool tileExist = false;
            for (HashMap<unsigned int, RefPtr<TileInfoEfl> >::iterator iter = m_tileInfoMap.begin(); iter != end; ++iter) {
                tileInfo = iter->second;
                if (tileInfo->coordinate() == WebCore::Tile::Coordinate(xCoordinate, yCoordinate)
                    && tileInfo->scaleFactor() == scale) {
                    tileExist = true;
                    break;
                }
            }

            int sourceX = (xCoordinate * defaultTileSize) - visibleContentRect.x();
            int sourceY = (yCoordinate * defaultTileSize) - visibleContentRect.y();
            cairo_save(mainCr);
            cairo_rectangle(mainCr, (sourceX < 0) ? 0 : sourceX,
                                    (sourceY < 0) ? 0 : sourceY,
                                    (sourceX < 0) ? (defaultTileSize + sourceX) : (((sourceX + defaultTileSize) > width) ? (width - sourceX) : defaultTileSize),
                                    (sourceY < 0) ? (defaultTileSize + sourceY) : (((sourceY + defaultTileSize) > height) ? (height - sourceY) : defaultTileSize));
            cairo_clip(mainCr);

            if (tileExist) {
                cairo_set_source_surface(mainCr, tileInfo->cairoSurface(), sourceX, sourceY);
            } else {
                cairo_set_source_rgb(mainCr, 1.0, 1.0, 1.0);
                cairo_fill(mainCr);
            }

            cairo_paint(mainCr);
            cairo_restore(mainCr);
        }
    }
    cairo_destroy(mainCr);
    evas_object_image_data_set(image, cairo_image_surface_get_data(cairo_surface));
    evas_object_image_data_update_add(image, 0, 0, width, height);
    cairo_surface_destroy(cairo_surface);
}

bool TiledDrawingAreaProxy::scaleViewport(const IntPoint& baseScrollPosition, const IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor)
{
    if (m_zooming)
        return false;
    m_zooming = true;

    int width, height;
    cairo_surface_t* cairo_surface = NULL;

    Evas_Object* image = ewk_view_image_get(m_webView);
    evas_object_geometry_get(image, 0, 0, &width, &height);

    // The stride is always a multiple of 8 when we set image's content hint as
    // EVAS_IMAGE_CONTENT_HINT_DYNAMIC, so 'stride / 4' can be different from image's width.
    // We have to set image's width with 'stride / 4' in this case in order to show correct image.
    int realImageWidth = evas_object_image_stride_get(image) / 4;
    if (realImageWidth != width) {
        evas_object_image_size_set(image, realImageWidth, height);
        width = realImageWidth;
    }

    uint8_t *pixels = (uint8_t*)evas_object_image_data_get(image, EINA_TRUE);
    cairo_surface = cairo_image_surface_create_for_data(pixels, CAIRO_FORMAT_ARGB32, width, height, width*4);
    cairo_t* mainCr = cairo_create(cairo_surface);
    cairo_set_operator (mainCr, CAIRO_OPERATOR_SOURCE);
    cairo_rectangle(mainCr,  0, 0, width, height);
    cairo_set_source_rgb(mainCr, 1.0, 1.0, 1.0);
    cairo_fill(mainCr);

    double scaleDiff = newScaleFactor / baseScaleFactor;
    float roundedScale = (int)(scaleDiff / (1.0 / (float)defaultTileSize)) * (1.0 / (float)defaultTileSize);
    int newTileSize = defaultTileSize * roundedScale;

    Tile::Coordinate topLeft = tileCoordinateForPoint(baseScrollPosition);
    Tile::Coordinate bottomRight = tileCoordinateForPoint(innerBottomRight(IntRect(baseScrollPosition, IntSize(width, height))));

    HashMap<unsigned int, RefPtr<TileInfoEfl> >::iterator end = m_tileInfoMap.end();
    for (HashMap<unsigned int, RefPtr<TileInfoEfl> >::iterator iter = m_tileInfoMap.begin(); iter != end; ++iter) {
        int tileX = iter->second->coordinate().x();
        int tileY = iter->second->coordinate().y();
        if (tileX < topLeft.x())
            topLeft.setX(tileX);
        if (tileY < topLeft.y())
            topLeft.setY(tileY);
        if (tileX > bottomRight.x())
            bottomRight.setX(tileX);
        if (tileY > bottomRight.y())
            bottomRight.setY(tileY);
    }
    int newTopLeftX = (((topLeft.x() * defaultTileSize) - (baseScrollPosition.x() + basisPoint.x())) * roundedScale) + basisPoint.x();
    int newTopLeftY = (((topLeft.y() * defaultTileSize) - (baseScrollPosition.y() + basisPoint.y())) * roundedScale) + basisPoint.y();

    for (int yCoordinate = topLeft.y(); yCoordinate <= bottomRight.y(); ++yCoordinate) {
        for (int xCoordinate = topLeft.x(); xCoordinate <= bottomRight.x(); ++xCoordinate) {
            HashMap<unsigned int, RefPtr<TileInfoEfl> >::iterator end = m_tileInfoMap.end();
            bool tileExist = false;
            RefPtr<TileInfoEfl> tileInfo;
            for (HashMap<unsigned int, RefPtr<TileInfoEfl> >::iterator iter = m_tileInfoMap.begin(); iter != end; ++iter) {
                tileInfo = iter->second;
                if (tileInfo->coordinate() == WebCore::Tile::Coordinate(xCoordinate, yCoordinate)
                     && (tileInfo->scaleFactor() == baseScaleFactor)) {
                    tileExist = true;
                    break;
                }
            }
            int newTileX = newTopLeftX + ((xCoordinate - topLeft.x()) * newTileSize);
            int newTileY = newTopLeftY + ((yCoordinate - topLeft.y()) * newTileSize);

            cairo_save(mainCr);
            cairo_translate(mainCr, newTileX, newTileY);
            cairo_rectangle(mainCr,  0, 0, newTileSize, newTileSize);
            cairo_clip(mainCr);
            cairo_scale(mainCr, roundedScale, roundedScale);

            if (tileExist) {
                cairo_set_source_surface(mainCr, tileInfo->cairoSurface(), 0, 0);
                cairo_pattern_set_extend (cairo_get_source (mainCr), CAIRO_EXTEND_PAD);
            }
            else {
                cairo_set_source_rgb(mainCr, 1.0, 1.0, 1.0);
                cairo_fill(mainCr);
            }
            cairo_paint(mainCr);
            cairo_restore(mainCr);
        }
    }
    cairo_destroy(mainCr);
    evas_object_image_data_set(image, cairo_image_surface_get_data(cairo_surface));
    evas_object_image_data_update_add(image, 0, 0, width, height);
    cairo_surface_destroy(cairo_surface);

    return true;
}
#endif

void TiledDrawingAreaProxy::createTile(int tileID, const UpdateInfo& updateInfo)
{
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
    Tile::Coordinate tileCoord = tileCoordinateForPoint(updateInfo.updateRectBounds.location());
    eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);
    m_tileInfoMap.set(tileID, adoptRef(new TileInfoEfl(tileCoord, updateInfo.updateScaleFactor, updateInfo.updateRectBounds)));
#else
    cairo_surface_t* tileSurface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, defaultTileSize, defaultTileSize);
    cairo_t* tileCr = cairo_create(tileSurface);
    cairo_set_operator(tileCr, CAIRO_OPERATOR_SOURCE);
    cairo_rectangle(tileCr,  0, 0, defaultTileSize, defaultTileSize);
    cairo_set_source_rgb(tileCr, 1.0, 1.0, 1.0);
    cairo_fill(tileCr);
    cairo_destroy(tileCr);

    Tile::Coordinate tileCoord = tileCoordinateForPoint(updateInfo.updateRectBounds.location());
    m_tileInfoMap.set(tileID, adoptRef(new TileInfoEfl(tileCoord, updateInfo.updateScaleFactor, tileSurface)));
#endif
    updateTile(tileID, updateInfo);
}

void TiledDrawingAreaProxy::updateTile(int tileID, const UpdateInfo& updateInfo)
{
    RefPtr<TileInfoEfl> tileInfo = m_tileInfoMap.get(tileID);
    if (tileInfo) {
        tileInfo->setIsUpdated(true);
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
        eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);

        if (tileInfo->pixmap() > 0)
            freePixmaps.append(tileInfo->pixmap());

        if (tileInfo->eglImage() > 0)
            freeEglImage.append(tileInfo->eglImage());
        tileInfo->setPixmap(updateInfo.pixmapID, m_eglDisplay);
#else
        RefPtr<ShareableBitmap> bitmap = ShareableBitmap::create(updateInfo.bitmapHandle);
        Tile::Coordinate tileCoord = tileCoordinateForPoint(updateInfo.updateRectBounds.location());

        eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);
        glBindTexture(GL_TEXTURE_2D, tileInfo->tileTexture());
        glTexImage2D(GL_TEXTURE_2D, 0, GL_BGRA_EXT, updateInfo.updateRectBounds.width(), updateInfo.updateRectBounds.height()
            , 0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, (unsigned char*) bitmap->sharedMemoryData());
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glFinish();

        bitmap.release();
#endif
#else
        RefPtr<cairo_t> context(adoptRef(cairo_create(tileInfo->cairoSurface())));
        GraphicsContext graphicsContext(context.get());

        // Clear dirty area before updating.
        // The old image is remained in the tile after rotation if background is transparent,
        // so we have to clear the dirtyRect before updating.
        for (size_t i = 0; i < updateInfo.updateRects.size(); ++i) {
            IntRect updateRect = updateInfo.updateRects[i];
            updateRect.move(-updateInfo.updateRectBounds.x(), -updateInfo.updateRectBounds.y());
            if (page()->drawsTransparentBackground())
                graphicsContext.clearRect(updateRect);
            else
                graphicsContext.fillRect(updateRect, Color::white, ColorSpaceDeviceRGB);
        }
        // Clear unused right area.
        // The real evas_object_image's width can be bigger than WebCore's width
        // because real evas_object_image's width is always a multiple of 8
        // when we set image's content hint as EVAS_IMAGE_CONTENT_HINT_DYNAMIC,
        // so we have to clear unused right area to prevent coping trash area.
        IntRect unusedRightRect(0, 0, defaultTileSize, defaultTileSize);
        unusedRightRect.shiftXEdgeTo(updateInfo.updateRectBounds.width());
        if (!unusedRightRect.isEmpty()) {
            if (page()->drawsTransparentBackground())
                graphicsContext.clearRect(unusedRightRect);
            else
                graphicsContext.fillRect(unusedRightRect, Color::white, ColorSpaceDeviceRGB);
        }

        RefPtr<ShareableBitmap> bitmap = ShareableBitmap::create(updateInfo.bitmapHandle);
        bitmap->paint(graphicsContext, IntPoint(0, 0),
                        IntRect(0, 0, updateInfo.updateRectBounds.width(), updateInfo.updateRectBounds.height()));
        bitmap.release();
#endif
    }
}

void TiledDrawingAreaProxy::didRenderFrame()
{
    renderNextFrame();
    page()->displayView();
}

void TiledDrawingAreaProxy::removeTile(int tileID)
{
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
    eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
    RefPtr<TileInfoEfl> tileInfo = m_tileInfoMap.get(tileID);
    glTileEglDestroyImageKHR(m_eglDisplay, tileInfo->eglImage());
    tileInfo->setEglImage(0);
    page()->process()->send(Messages::DrawingArea::FreePixmap(tileInfo->pixmap()), page()->pageID());
#endif // ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)

#endif
    m_tileInfoMap.remove(tileID);
}

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
void TiledDrawingAreaProxy::freePixmap()
{
    if (freePixmaps.isEmpty())
        return;

    eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);

    for (unsigned n = 0; n < freeEglImage.size(); ++n)
       glTileEglDestroyImageKHR(m_eglDisplay, freeEglImage[n]);

    freeEglImage.clear();

    for (unsigned n = 0; n < freePixmaps.size(); ++n)
        page()->process()->send(Messages::DrawingArea::FreePixmap(freePixmaps[n]), page()->pageID());

    freePixmaps.clear();
#if !ENABLE(TIZEN_WEBKIT2_EGL_INTERNAL_SYNC)
    ewk_view_gl_tiled_callback_post_render_set_free(m_webView);
#endif
}

void TiledDrawingAreaProxy::TileInfoEfl::setPixmap(int pixmapId,  EGLDisplay currentEglDisplay)
{
    EGLint attribs[] = { EGL_IMAGE_PRESERVED_KHR, EGL_TRUE, EGL_NONE };
    m_pixmapId = pixmapId;
    m_img = glTileEglCreateImageKHR(currentEglDisplay, EGL_NO_CONTEXT, EGL_NATIVE_PIXMAP_KHR, (EGLClientBuffer)pixmapId, attribs);
    int err = eglGetError();
    if (err != EGL_SUCCESS)
       m_img = 0;
}
#endif // ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
void TiledDrawingAreaProxy::initGlDrawing()
{
    // FIXME: These constants should be changed to variables.
    m_windowW = 480;
    m_windowH = 702;

    m_emptyTexture = 0;
    m_emptySurfData = (unsigned char*)calloc(4 * defaultTileSize * defaultTileSize, sizeof(unsigned char));
    memset(m_emptySurfData, 0xFF, sizeof(m_emptySurfData));

    m_xDisp = ecore_x_display_get();
    m_rootWindow = ecore_x_window_root_first_get();
    m_currentWindow = ecore_x_window_new(m_rootWindow, 0, 0, m_windowW, m_windowH);

    m_eglDisplay = eglGetCurrentDisplay();
    eglChooseConfig(m_eglDisplay, glTileConfigAttribs, &m_eglConfig, 1, &m_configCount);
    m_pixmapID = ecore_x_pixmap_new(m_rootWindow, m_windowW, m_windowH, RENDER_OUTPUT_PIXEL);
    m_eglSurface =  eglCreatePixmapSurface(m_eglDisplay, m_eglConfig, (EGLNativePixmapType)m_pixmapID, 0);
    m_eglContext = eglCreateContext(m_eglDisplay, m_eglConfig, 0, glTileContextAttribs);
    ewk_view_gl_tiled_image_set(m_webView, m_pixmapID, m_windowW, m_windowH);

    eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    m_fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(m_fragmentShader, 1, (const char**)&glTileFShaderStr, 0);
    glCompileShader(m_fragmentShader);

    m_vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(m_vertexShader, 1, (const char**)&glTileVShaderStr , 0);
    glCompileShader(m_vertexShader);

    m_programObject = glCreateProgram();

    glAttachShader(m_programObject, m_vertexShader);
    glAttachShader(m_programObject, m_fragmentShader);

    glBindAttribLocation(m_programObject, 0, "myVertex");
    glBindAttribLocation(m_programObject, 1, "myUV");

    glLinkProgram(m_programObject);
    glUniform1i(glGetUniformLocation(m_programObject, "sampler2d"), 0);

    glGenBuffers(1, &m_tileVertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, m_tileVertexBuffer);

    m_uniformLocation = glGetUniformLocation(m_programObject, "myPMVMatrix");

    unsigned int uiSize = 5 * sizeof(GLfloat);

    glEnableVertexAttribArray(VERTEX_ARRAY);
    glVertexAttribPointer(VERTEX_ARRAY, 3, GL_FLOAT, GL_FALSE, uiSize, 0);

    glEnableVertexAttribArray(TEXCOORD_ARRAY);
    glVertexAttribPointer(TEXCOORD_ARRAY, 2, GL_FLOAT, GL_FALSE, uiSize, (void*) (3 * sizeof(GLfloat)));

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
    glTileEglDestroyImageKHR = (PFNEGLDESTROYIMAGEKHRPROC)eglGetProcAddress("eglDestroyImageKHR");
    glTileEglCreateImageKHR = (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");
#endif
}

void TiledDrawingAreaProxy::destroyGlDrawing()
{
    eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
    TileHashMap::iterator end = m_tileInfoMap.end();
    RefPtr<TileInfoEfl> tileInfo;
    for (TileHashMap::iterator iter = m_tileInfoMap.begin(); iter != end; ++iter) {
        tileInfo = iter->second;
        if (tileInfo->pixmap() > 0)
            freePixmaps.append(tileInfo->pixmap());
        if(tileInfo->eglImage() > 0)
            glTileEglDestroyImageKHR(m_eglDisplay, tileInfo->eglImage());
    }
    freePixmap();
#endif

    destroyEmptyTexture();
    eglDestroySurface(m_eglDisplay, m_eglSurface);
    ecore_x_pixmap_free(m_pixmapID);
    ecore_x_window_free(m_currentWindow);

    glDeleteShader(m_vertexShader);
    glDeleteShader(m_fragmentShader);
    glDeleteProgram(m_programObject);
    glDeleteBuffers(1, &m_tileVertexBuffer);
}

void TiledDrawingAreaProxy::setEglSurfaceSize(int windowWidth, int windowHeight)
{
    m_windowW = windowWidth;
    m_windowH = windowHeight;

    eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);

    if (m_pixmapID)
        ecore_x_pixmap_free(m_pixmapID);
     m_pixmapID = ecore_x_pixmap_new(m_rootWindow, m_windowW, m_windowH, RENDER_OUTPUT_PIXEL);

    if (m_eglSurface)
        eglDestroySurface(m_eglDisplay, m_eglSurface);
     m_eglSurface =  eglCreatePixmapSurface(m_eglDisplay, m_eglConfig, (EGLNativePixmapType)m_pixmapID, 0);

    ewk_view_gl_tiled_image_set(m_webView, m_pixmapID, m_windowW, m_windowH);
}

void TiledDrawingAreaProxy::setGlDrawing(float scale)
{
    eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);

    glViewport(0, 0, m_windowW, m_windowH);
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    glScaleMatrix[0] = scale;
    glScaleMatrix[5] = scale;
    glScaleMatrix[10] = scale;
    glScaleMatrix[15] = scale;

    glActiveTexture(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void TiledDrawingAreaProxy::drawTexture(PassRefPtr<TiledDrawingAreaProxy::TileInfoEfl> tileInfo, int xCoordinate, int yCoordinate, const WebCore::IntPoint& basisPoint, float scale, bool zooming)
{
    if (xCoordinate < 0 || yCoordinate < 0)
        return;

    int topLeftX, topLeftY, bottomRightX, bottomRightY;
    IntRect tileRect;

    Tile::Coordinate topLeft = tileCoordinateForPoint(m_visibleContentRect.location());

    if (tileInfo)
        tileRect = tileInfo->tileRect();
    else
        tileRect = IntRect(0, 0, defaultTileSize, defaultTileSize);

    if (zooming) {
        float roundedScale = (int)(scale / (1.0 / (float)defaultTileSize)) * (1.0 / (float)defaultTileSize);
        float roundedScaleX = (int)(scale / (1.0 / (float)tileRect.width())) * (1.0 / (float)tileRect.width());
        float roundedScaleY = (int)(scale / (1.0 / (float)tileRect.height())) * (1.0 / (float)tileRect.height());

        int newTileSize = defaultTileSize * roundedScale;
        int newTopLeftX = (((topLeft.x() * defaultTileSize) - (m_visibleContentRect.x() + basisPoint.x())) * roundedScale) + basisPoint.x();
        int newTopLeftY = (((topLeft.y() * defaultTileSize) - (m_visibleContentRect.y() + basisPoint.y())) * roundedScale) + basisPoint.y();

        topLeftX = newTopLeftX + ((xCoordinate - topLeft.x()) * newTileSize);
        topLeftY = newTopLeftY + ((yCoordinate - topLeft.y()) * newTileSize);
        bottomRightX = topLeftX + tileRect.width() * roundedScaleX;
        bottomRightY = topLeftY + tileRect.height() * roundedScaleY;
    } else {
        topLeftX = (xCoordinate * defaultTileSize) - m_visibleContentRect.x();
        topLeftY = (yCoordinate * defaultTileSize) - m_visibleContentRect.y();
        bottomRightX = topLeftX + tileRect.width();
        bottomRightY = topLeftY + tileRect.height();
    }

    glTileMatrixVerticesData[0] = toGLX(topLeftX);
    glTileMatrixVerticesData[1] = toGLY(topLeftY);

    glTileMatrixVerticesData[5] = toGLX(bottomRightX);
    glTileMatrixVerticesData[6] = glTileMatrixVerticesData[1];

    glTileMatrixVerticesData[10] = glTileMatrixVerticesData[5];
    glTileMatrixVerticesData[11] = toGLY(bottomRightY);

    glTileMatrixVerticesData[15] = glTileMatrixVerticesData[0];
    glTileMatrixVerticesData[16] = glTileMatrixVerticesData[11];

    unsigned int uiSize = 5 * sizeof(GLfloat);
    glBufferData(GL_ARRAY_BUFFER, 4 * uiSize, glTileMatrixVerticesData, GL_STATIC_DRAW);
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
    if (!tileInfo || !tileInfo->eglImage())
#else
    if (!tileInfo)
#endif
    {
        createEmptyTexture();
        glBindTexture(GL_TEXTURE_2D, m_emptyTexture);
    } else {
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
        glTileGlEGLImageTargetTexture2DOES2 = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");
        glTileGlEGLImageTargetTexture2DOES2(GL_TEXTURE_2D, (GLeglImageOES)tileInfo->eglImage());
#else
        glBindTexture(GL_TEXTURE_2D, tileInfo->tileTexture());
#endif
}
    glUseProgram(m_programObject);
    glUniformMatrix4fv(m_uniformLocation, 1, GL_FALSE, glScaleMatrix);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, glTileIndexVer);
    glUseProgram(0);
}

void TiledDrawingAreaProxy::createEmptyTexture()
{
    eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);
    glGenTextures(1, &m_emptyTexture);
    glBindTexture(GL_TEXTURE_2D, m_emptyTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_BGRA_EXT, defaultTileSize, defaultTileSize, 0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, m_emptySurfData);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void TiledDrawingAreaProxy::destroyEmptyTexture()
{
    free(m_emptySurfData);
    glDeleteTextures(1, &m_emptyTexture);
}

inline float TiledDrawingAreaProxy::toGLX(int x)
{
    return (float)((2.0 * (float)x) / (float)m_windowW) - 1.0;
}

inline float TiledDrawingAreaProxy::toGLY(int y)
{
    return (float)1.0 - ((2.0 * (float)y) / (float)m_windowH);
}
#endif // TIZEN_GL_TILED_BACKING_STORE
} // namespace WebKit

#endif
