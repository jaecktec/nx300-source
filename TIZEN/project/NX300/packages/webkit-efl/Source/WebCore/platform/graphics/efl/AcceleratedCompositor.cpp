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

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "AcceleratedCompositor.h"

#include "GraphicsContext3D.h"
#include "HostWindow.h"
#include "Logging.h"
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
#include "EflLayer.h"
#include "Node.h"
#include "RenderLayer.h"
#endif
#include "NotImplemented.h"
#if USE(TIZEN_TEXTURE_MAPPER)
#include "TextureMapperEvasGL.h"
#include "TextureMapperNode.h"
#else
#include "GraphicsLayerRenderer.h"
#endif

#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
#include <Ecore_Evas.h>
#endif
#include <Evas.h>

namespace WebCore {

#if USE(TIZEN_TEXTURE_MAPPER)
class TextureMapperCompositor : public AcceleratedCompositor {
public:
    TextureMapperCompositor();
    virtual ~TextureMapperCompositor();

    virtual void update(int width, int height);
    virtual void render();

    virtual void resize(Evas_Object* evasObject);

    virtual void readPixelData(int x, int y, int w, int h, unsigned char* pixel);

    virtual void setRootLayer(GraphicsLayer* root);

    virtual void setWeakZoom(float startZoom, float zoom, int x, int y);
    virtual void setZoom(float);

    virtual void disableRenderer() { notImplemented(); }
    virtual void enableRenderer() { notImplemented(); }

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
    virtual void addOrUpdateScrollingLayer(PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer, const IntSize& scrollSize) { notImplemented(); }
    virtual void removeScrollingLayer(PlatformLayer*, PlatformLayer*) { notImplemented(); }
#endif

    virtual GraphicsContext3D* context() const { return m_context.get(); }
protected:
    virtual bool initialize(HostWindow* hostWindow);

    OwnPtr<WebCore::TextureMapper> m_textureMapper;
    OwnPtr<WebCore::GraphicsLayer> m_rootLayer;

    RefPtr<GraphicsContext3D> m_context;

    IntSize m_viewport;

    TransformationMatrix m_viewMatrix;

    Evas_Object* m_view;
};


TextureMapperCompositor::TextureMapperCompositor()
    : m_view(0)
{
    LOG(AcceleratedCompositing, "TextureMapperCompositor::%s() - CONSTRUCTOR\n", __func__);
}

TextureMapperCompositor::~TextureMapperCompositor()
{
    LOG(AcceleratedCompositing, "TextureMapperCompositor::%s() - DESTRUCTOR\n", __func__);
}

bool TextureMapperCompositor::initialize(HostWindow* hostWindow)
{
    m_context = GraphicsContext3D::create(GraphicsContext3D::Attributes(), hostWindow, WebCore::GraphicsContext3D::RenderDirectlyToHostWindow);
    if (!m_context) {
        LOG(AcceleratedCompositing, "AcceleratedCompositor::%s() - Failed to create GraphicsContext3D\n", __func__);
        return false;
    }
    m_context->makeContextCurrent();

    m_view = static_cast<Evas_Object*>(hostWindow->platformPageClient());
    return true;
}

void TextureMapperCompositor::update(int width, int height)
{
    if (m_rootLayer)
        m_rootLayer->syncCompositingStateForThisLayerOnly();

    if (m_viewport.width() != width)
        m_viewport.setWidth(width);

    if (m_viewport.height() != height)
        m_viewport.setHeight(height);
}

void TextureMapperCompositor::render()
{
    if (m_rootLayer) {
        TextureMapperNode* rootTextureMapperNode = toTextureMapperNode(m_rootLayer.get());

        m_textureMapper->setViewportSize(m_viewport);

        rootTextureMapperNode->setTransform(m_viewMatrix);
        rootTextureMapperNode->setOpacity(1.0);

        FloatRect clip(0.0, 0.0, static_cast<float>(m_viewport.width()), static_cast<float>(m_viewport.height()));
        m_textureMapper->beginPainting();
        m_textureMapper->beginClip(m_viewMatrix, clip);
        rootTextureMapperNode->paint();
        m_textureMapper->endClip();
        m_textureMapper->endPainting();
    }
}

void TextureMapperCompositor::resize(Evas_Object* evasObject)
{
}

void TextureMapperCompositor::readPixelData(int x, int y, int w, int h, unsigned char* pixel)
{
    notImplemented();
}

void TextureMapperCompositor::setRootLayer(GraphicsLayer* layer)
{
    LOG(AcceleratedCompositing, "-------------------------------------------------------------\n");
    LOG(AcceleratedCompositing, "\nROOT Graphics Layer: %p\n\n", layer);
    LOG(AcceleratedCompositing, "-------------------------------------------------------------\n");

    if (layer) {
        m_rootLayer = WebCore::GraphicsLayer::create(0);
        m_rootLayer->addChild(layer);
        m_rootLayer->setDrawsContent(false);
        m_rootLayer->setMasksToBounds(false);
        m_rootLayer->setSize(WebCore::IntSize(1, 1));

        m_textureMapper = TextureMapperEvasGL::create(m_context.get());
        TextureMapperNode* rootNode = toTextureMapperNode(m_rootLayer.get());
        rootNode->setTextureMapper(m_textureMapper.get());
    } else {
        m_rootLayer.clear();
        m_textureMapper.clear();
    }
}

void TextureMapperCompositor::setWeakZoom(float startZoom, float zoom, int x, int y)
{
    float diffX = x - x * (zoom / startZoom);
    float diffY = y - y * (zoom / startZoom);

    m_viewMatrix.makeIdentity();
    m_viewMatrix.setM41(diffX);
    m_viewMatrix.setM42(diffY);

    m_viewMatrix.setM11(zoom);
    m_viewMatrix.setM22(zoom);
}

void TextureMapperCompositor::setZoom(float zoom)
{
    m_viewMatrix.makeIdentity();

    m_viewMatrix.setM11(zoom);
    m_viewMatrix.setM22(zoom);
}

PassOwnPtr<AcceleratedCompositor> AcceleratedCompositor::create(HostWindow* hostWindow)
{
    OwnPtr<AcceleratedCompositor> compositor = adoptPtr(new TextureMapperCompositor);
    if (!compositor->initialize(hostWindow)) {
        LOG(AcceleratedCompositing, "AcceleratedCompositor::%s() - Failed to create AcceleratedCompositor\n", __func__);
        return nullptr;
    }

    LOG(AcceleratedCompositing, "AcceleratedCompositor::%s() - return %p\n", __func__, compositor.get());
    return compositor.release();
}

#else
class SingleThreadCompositor : public AcceleratedCompositor {
public:
    SingleThreadCompositor();
    virtual ~SingleThreadCompositor();

    virtual void update(int width, int height);
    virtual void render();

    virtual void resize(Evas_Object* evasObject);

    virtual void readPixelData(int x, int y, int w, int h, unsigned char* pixel);

    virtual void setRootLayer(GraphicsLayer* root);

    virtual void setWeakZoom(float startZoom, float zoom, int x, int y);
    virtual void setZoom(float);

    virtual void disableRenderer();
    virtual void enableRenderer();

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
    virtual void addOrUpdateScrollingLayer(PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer, const IntSize& scrollSize);
    virtual void removeScrollingLayer(PlatformLayer*, PlatformLayer*);
#endif

    virtual GraphicsContext3D* context() const;
protected:
    virtual bool initialize(HostWindow* hostWindow);

    RefPtr<GraphicsLayerRenderer> m_renderer;
};

class MultiThreadCompositor : public AcceleratedCompositor {
public:
    MultiThreadCompositor();
    ~MultiThreadCompositor();

    virtual void update(int width, int height);
    virtual void render();

    virtual void resize(Evas_Object* evasObject);

    void runThread();

protected:
    virtual bool initialize(HostWindow* hostWindow);

    void createThread();
    void destroyThread();

    pthread_t m_thread;
    pthread_cond_t m_cond;
    pthread_mutex_t m_mutex;

    bool m_bThreadRunning;
    bool m_bResizeSurface;

    Evas_Object* m_evas;
};

SingleThreadCompositor::SingleThreadCompositor()
{
    LOG(AcceleratedCompositing, "SingleThreadCompositor::%s() - CONSTRUCTOR\n", __func__);
}

SingleThreadCompositor::~SingleThreadCompositor()
{
    m_renderer.clear();
    LOG(AcceleratedCompositing, "SingleThreadCompositor::%s() - DESTRUCTOR\n", __func__);
}

bool SingleThreadCompositor::initialize(HostWindow* hostWindow)
{
#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
    if (!setenv("EVAS_GL_DIRECT_OVERRIDE", "1", 1))
        LOG(AcceleratedCompositing, "export EVAS_GL_DIRECT_OVERIDE=1\n");
    else
        LOG(AcceleratedCompositing, "failed to set EVAS_GL_DIRECT_OVERIDE\n");
#endif

    RefPtr<GraphicsContext3D> context = GraphicsContext3D::create(GraphicsContext3D::Attributes(), hostWindow, WebCore::GraphicsContext3D::RenderDirectlyToHostWindow);
    if(!context) {
        LOG(AcceleratedCompositing, "AcceleratedCompositor::%s() - Failed to create GraphicsContext3D\n", __func__);
        return false;
    }

    m_renderer = GraphicsLayerRenderer::create(context.release());
    if(!m_renderer.get() || !(m_renderer->initialize())) {
        LOG(AcceleratedCompositing, "AcceleratedCompositor::%s() - Failed to create GraphicsLayerRenderer\n", __func__);
        m_renderer = nullptr;
        return false;
    }

#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
    Evas_Object* view = static_cast<Evas_Object*>(hostWindow->platformPageClient());
    Ecore_Evas* ee = ecore_evas_ecore_evas_get(evas_object_evas_get(view));
    int angle = ecore_evas_rotation_get(ee);
    m_renderer->setOrientationAngle(angle);
#endif
    return true;
}

void SingleThreadCompositor::update(int width, int height)
{
    if (m_renderer)
        m_renderer->update(width, height);
}

void SingleThreadCompositor::render()
{
    if (m_renderer)
        m_renderer->render();
}

void SingleThreadCompositor::resize(Evas_Object* evasObject)
{
    if (m_renderer) {
        m_renderer->resize(evasObject);

#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
        Ecore_Evas* ee = ecore_evas_ecore_evas_get(evas_object_evas_get(evasObject));
        int angle = ecore_evas_rotation_get(ee);
        m_renderer->setOrientationAngle(angle);
#endif
    }
}

void SingleThreadCompositor::readPixelData(int x, int y, int w, int h, unsigned char* pixel)
{
    if (m_renderer)
        m_renderer->readPixelDataFromFrameBuffer(x, y, w, h, (void*)pixel);
}

void SingleThreadCompositor::setRootLayer(GraphicsLayer* root)
{
    if (m_renderer)
        m_renderer->setRootLayer(root);

    LOG(AcceleratedCompositing, "-------------------------------------------------------------\n");
    LOG(AcceleratedCompositing, "\nROOT Graphics Layer: %p\n\n", root);
    LOG(AcceleratedCompositing, "-------------------------------------------------------------\n");
}

void SingleThreadCompositor::setWeakZoom(float startZoom, float zoom, int x, int y)
{
    if (m_renderer)
        m_renderer->setWeakZoom(startZoom, zoom, x, y);
}

void SingleThreadCompositor::setZoom(float zoom)
{
    if (m_renderer)
        m_renderer->setZoom(zoom);
}

void SingleThreadCompositor::enableRenderer()
{
    if (m_renderer)
        m_renderer->enableRenderer();
}

void SingleThreadCompositor::disableRenderer()
{
    if (m_renderer)
        m_renderer->disableRenderer();
}

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
void SingleThreadCompositor::addOrUpdateScrollingLayer(PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer, const IntSize& scrollSize)
{
    if (m_renderer)
        m_renderer->addOrUpdateScrollingLayer(scrollingLayer, contentsLayer, scrollSize);
}

void SingleThreadCompositor::removeScrollingLayer(PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer)
{
    if (m_renderer)
        m_renderer->removeScrollingLayer(scrollingLayer, contentsLayer);
}
#endif

GraphicsContext3D* SingleThreadCompositor::context() const
{
    if (m_renderer)
        return m_renderer->context();
    return 0;
}

PassOwnPtr<AcceleratedCompositor> AcceleratedCompositor::create(HostWindow* hostWindow)
{
    OwnPtr<AcceleratedCompositor> compositor = adoptPtr(new SingleThreadCompositor);
    if (!compositor->initialize(hostWindow)) {
        LOG(AcceleratedCompositing, "AcceleratedCompositor::%s() - Failed to create AcceleratedCompositor\n", __func__);
        return nullptr;
    }

    LOG(AcceleratedCompositing, "AcceleratedCompositor::%s() - return %p\n", __func__, compositor.get());

    return compositor.release();
}
#endif

} // namespace WebCore

#endif
