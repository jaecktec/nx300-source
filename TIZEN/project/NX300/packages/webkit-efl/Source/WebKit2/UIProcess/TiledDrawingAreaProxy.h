/*
 * Copyright (C) 2010 Nokia Corporation and/or its subsidiary(-ies)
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

#ifndef TiledDrawingAreaProxy_h
#define TiledDrawingAreaProxy_h

#if USE(TILED_BACKING_STORE)

#include "DrawingAreaProxy.h"
#include <WebCore/GraphicsContext.h>
#include <WebCore/IntRect.h>
#include <WebCore/RunLoop.h>
#include <wtf/HashSet.h>

#if PLATFORM(MAC)
#include <wtf/RetainPtr.h>
#ifdef __OBJC__
@class WKView;
#else
class WKView;
#endif
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
#include "Tile.h"
#include "WebCore/IntRect.h"

#include <RefPtrCairo.h>
#include <wtf/RefCounted.h>

#include <Evas.h>
#endif

namespace WebCore {
class GraphicsContext;
}

#if PLATFORM(QT)
class QQuickWebPage;
typedef QQuickWebPage PlatformWebView;
#endif

namespace WebKit {

class ShareableBitmap;
class TiledDrawingAreaTileSet;
class WebPageProxy;

#if PLATFORM(MAC)
typedef WKView PlatformWebView;
#elif PLATFORM(WIN)
class WebView;
typedef WebView PlatformWebView;
#elif PLATFORM(QT)
class TouchViewInterface;
typedef TouchViewInterface PlatformWebView;
#elif ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
typedef Evas_Object PlatformWebView;
#endif

class TiledDrawingAreaProxy : public DrawingAreaProxy {
public:
    static PassOwnPtr<TiledDrawingAreaProxy> create(PlatformWebView* webView, WebPageProxy*);

    TiledDrawingAreaProxy(PlatformWebView*, WebPageProxy*);
    virtual ~TiledDrawingAreaProxy();

    void setVisibleContentRectAndScale(const WebCore::IntRect&, float);
    void setVisibleContentRectTrajectoryVector(const WebCore::FloatPoint&);
    void renderNextFrame();

#if USE(ACCELERATED_COMPOSITING)
    virtual void attachCompositingContext(uint32_t /* contextID */) { }
    virtual void detachCompositingContext() { }
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    void displayViewportIfNeeded(const WebCore::IntRect&, float);
    void displayViewport(const WebCore::IntRect&, float);
    bool scaleViewport(const WebCore::IntPoint&, const WebCore::IntPoint&, double, double);
#endif

private:
    WebPageProxy* page();
    void updateWebView(const Vector<WebCore::IntRect>& paintedArea);

    // DrawingAreaProxy
    virtual void sizeDidChange();
    virtual void deviceScaleFactorDidChange();

    virtual void createTile(int tileID, const UpdateInfo&);
    virtual void updateTile(int tileID, const UpdateInfo&);
    virtual void didRenderFrame();
    virtual void removeTile(int tileID);

private:
    bool m_isWaitingForDidSetFrameNotification;

    PlatformWebView* m_webView;
#if PLATFORM(QT)
    // Maps tile IDs to node IDs.
    HashMap<int, int> m_tileNodeMap;
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    class TileInfoEfl  : public RefCounted<TileInfoEfl> {
    public:
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
        TileInfoEfl(WebCore::Tile::Coordinate, float scaleFactor, const WebCore::IntRect&);
        ~TileInfoEfl();
        unsigned int tileTexture() const { return m_texture; }
        WebCore::IntRect tileRect() const { return m_rect; }

#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
        void setEglImage(void* eglImage) { m_img = eglImage; }
        void* eglImage() const { return m_img; }
        void setPixmap(int pixmapId, void* currentEglDisplay);
        int pixmap() const { return m_pixmapId; }
#endif // ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)

#else
        TileInfoEfl(WebCore::Tile::Coordinate coordinate, float scaleFactor, cairo_surface_t* tileSurface)
                        : m_coordinate(coordinate)
                        , m_scaleFactor(scaleFactor)
                        , m_cairoSurface(tileSurface)
                        , m_isUpdated(false) { }
        ~TileInfoEfl() { if (m_cairoSurface) cairo_surface_destroy(m_cairoSurface); }
#endif // ENABLE(TIZEN_GL_TILED_BACKING_STORE)
        WebCore::Tile::Coordinate coordinate() const { return m_coordinate; }
        float scaleFactor() const { return m_scaleFactor; }
        cairo_surface_t* cairoSurface() const { return m_cairoSurface; }
        bool isUpdated() { return m_isUpdated; }
        void setIsUpdated(bool isUpdated) { m_isUpdated = isUpdated; }

    private:
        WebCore::Tile::Coordinate m_coordinate;
        float m_scaleFactor;
        cairo_surface_t* m_cairoSurface;
        bool m_isUpdated;
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
        unsigned int m_texture;
        WebCore::IntRect m_rect;
        int m_pixmapId;
        void* m_img;
#endif
    };
    typedef HashMap<unsigned int, RefPtr<TileInfoEfl> > TileHashMap;
    TileHashMap m_tileInfoMap;
    bool m_zooming;
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
    void initGlDrawing();
    void destroyGlDrawing();
    void setEglSurfaceSize(int , int);
    void setGlDrawing(float scale);
    void drawTexture(PassRefPtr<TiledDrawingAreaProxy::TileInfoEfl>, int, int, const WebCore::IntPoint&, float, bool);
    void createEmptyTexture();
    void destroyEmptyTexture();
    inline float toGLX(int);
    inline float toGLY(int);
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
public:
    void freePixmap();
private:
    typedef HashMap<int, void*> EglImageMap;
    Vector<unsigned int> freePixmaps;
    Vector<void*> freeEglImage;
#endif

    unsigned int m_tileVertexBuffer;
    void* m_eglDisplay;
    void* m_xDisp;
    int m_currentWindow, m_rootWindow;
    void* m_eglWindow;
    int m_major, m_minor;
    void* m_eglConfig;
    void* m_eglSurface;
    void* m_eglContext;
    void* m_eglImage;
    int m_programObject;
    unsigned int m_vertexShader, m_fragmentShader;
    int m_configCount;
    int m_pixmapID;
    unsigned char* m_emptySurfData;
    unsigned int m_emptyTexture;
    int m_windowW, m_windowH;
    int m_uniformLocation;
    WebCore::IntRect m_visibleContentRect;
#endif
#endif
};

} // namespace WebKit

#endif // USE(TILED_BACKING_STORE)

#endif // TiledDrawingAreaProxy_h
