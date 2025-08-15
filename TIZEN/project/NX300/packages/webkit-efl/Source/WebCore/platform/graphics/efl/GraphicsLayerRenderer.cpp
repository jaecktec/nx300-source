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

#include "GraphicsLayerRenderer.h"

#include "EflLayer.h"
#include "LayerQuadManager.h"
#include "LayerShaderManager.h"
#include "LayerTextureManagerImpl.h"
#include "LayerTextureManagerSEC.h"
#include "Logging.h"

namespace WebCore {

static inline bool compareLayerZ(const EflLayer* a, const EflLayer* b)
{
    const TransformationMatrix& transformA = a->contentsTransform();
    const TransformationMatrix& transformB = b->contentsTransform();

    return transformA.m43() < transformB.m43();
}

PassRefPtr<GraphicsLayerRenderer> GraphicsLayerRenderer::create(PassRefPtr<GraphicsContext3D> context)
{
    return adoptRef(new GraphicsLayerRenderer(context));
}

GraphicsLayerRenderer::GraphicsLayerRenderer(PassRefPtr<GraphicsContext3D> context)
    : m_rootLayer(0)
    , m_context(context)
#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
    , m_angle(0)
#endif
    , m_bDepthTest(false)
    , m_cairoZoomFactor(1.0)
    , m_frameCount(0)
    , m_dumpLayerLog(false)
    , m_dumpLayerImage(false)
    , m_tileDimension(512)    // default
    , m_isRendererEnabled(true)
    , m_useExtensions(false)  // default
    , m_dumpLayerTreeCurrentFrame(false)
{
    LOG(AcceleratedCompositing, "GraphicsLayerRenderer::%s() - CONSTRUCTOR\n", __func__);
}

GraphicsLayerRenderer::~GraphicsLayerRenderer()
{
    m_context.clear();
    m_textureManager.clear();
    m_shaderManager.clear();
    m_quadManager.clear();
    m_inspector.clear();

    LOG(AcceleratedCompositing, "GraphicsLayerRenderer::%s() - DESTRUCTOR\n", __func__);
}

bool GraphicsLayerRenderer::initialize()
{
    m_inspector = AcceleratedCompositingInspector::create();
    initDebugOptions();

    if (m_useExtensions) {
        Extensions3D* extensions = m_context->getExtensions();
        if (extensions) {
            m_textureManager = LayerTextureManagerSEC::create(m_context.get());
            if (!m_textureManager->initialized())
                m_textureManager = nullptr;
        }
    }

    if (!m_textureManager)
        m_textureManager = LayerTextureManagerImpl::create(m_context.get());

    m_shaderManager = LayerShaderManager::create(m_context.get());
    m_quadManager = LayerQuadManager::create(m_context.get());

    if (!m_textureManager->initialized() || !m_shaderManager->initialized() || !m_quadManager->initialized())
        return false;

    initState();

    return true;
}

void GraphicsLayerRenderer::update(int width, int height)
{
    if (!m_rootLayer)
        return;

    if (m_dumpLayerLog)
        inspector()->increaseFrameCount();

    ++m_frameCount;

    LOG(AcceleratedCompositing, "[UPDATE] Begin ======================================================= %u\n", m_frameCount);

#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
    m_viewport.setSize(IntSize(width, height));

    if (m_angle == 90 || m_angle == 270)
        m_projectionMatrix = orthoMatrix(0, height, width, 0, -1000, 1000);
    else
        m_projectionMatrix = orthoMatrix(0, width, height, 0, -1000, 1000);

    calculateRotationMatrix();
#else
    if (m_viewport.width() != width || m_viewport.height() != height) {
        m_viewport.setSize(IntSize(width, height));
        m_projectionMatrix = orthoMatrix(0, width, height, 0, -1000, 1000);
    }
#endif

    const Vector<GraphicsLayer*>& layers = m_rootLayer->children();
    for (size_t i = 0; i < layers.size(); ++i)
        updateLayersRecursive((EflLayer*)layers[i]->platformLayer());

    LOG(AcceleratedCompositing, "[UPDATE] End ========================================================= %u\n", m_frameCount);
}

void GraphicsLayerRenderer::render()
{
    if (!m_rootLayer || !m_isRendererEnabled)
        return;

    if (m_dumpLayerLog && inspector()->enabled() && inspector()->needsDumpLayerTree()) {
        m_dumpLayerTreeCurrentFrame = true;
        inspector()->initializeDepth();
    } else
        m_dumpLayerTreeCurrentFrame = false;

    LOG(AcceleratedCompositing, "[RENDER] Begin ======================================================= %u\n", m_frameCount);

    if (m_dumpLayerTreeCurrentFrame)
        printf("[RENDER] Begin ======================================================= %u\n", m_frameCount);

    if (inspector()->enabled())
        inspector()->startRender();

    m_context->viewport(0, 0, m_viewport.width(), m_viewport.height());
    m_context->scissor(0, 0, m_viewport.width(), m_viewport.height());

    m_context->clear(GraphicsContext3D::COLOR_BUFFER_BIT | GraphicsContext3D::DEPTH_BUFFER_BIT);

    const Vector<GraphicsLayer*>& layers = m_rootLayer->children();
    for (size_t i = 0; i < layers.size(); ++i)
        renderLayersRecursive((EflLayer*)layers[i]->platformLayer(), IntRect(), IntPoint());

    if (inspector()->enabled())
        inspector()->endRender();

    if (m_dumpLayerTreeCurrentFrame) {
        inspector()->printRenderingInformation();
        inspector()->initializeDumpLayerTreeTime();
        inspector()->reset();
        m_dumpLayerTreeCurrentFrame = false;
        printf("[RENDER] End ========================================================= %u\n", m_frameCount);
    }

    LOG(AcceleratedCompositing, "[RENDER] End ========================================================= %u\n", m_frameCount);
}

void GraphicsLayerRenderer::release()
{
    m_textureManager->release();
    m_shaderManager->release();
    m_quadManager->release();
    m_rootLayer = 0;
}

void GraphicsLayerRenderer::clearDeferredDelete()
{
    m_textureManager->clearDeferredDelete();
}

void GraphicsLayerRenderer::updateLayersRecursive(EflLayer* layer)
{
    layer->setRenderer(this);

    if (inspector()->enabled())
        inspector()->startDrawContents();

    layer->update();

    if (inspector()->enabled())
        inspector()->endDrawContents();

    if (m_dumpLayerImage)
        layer->saveImage(m_frameCount, m_dumpDirectories);

    GraphicsLayerTexture* graphicsLayer = layer->owner();
    const Vector<GraphicsLayer*>& layers = graphicsLayer->children();
    for (size_t i = 0; i < layers.size(); ++i)
        updateLayersRecursive((EflLayer*)layers[i]->platformLayer());
}


void GraphicsLayerRenderer::renderLayersRecursive(EflLayer* layer, const IntRect& boundRect, const IntPoint& boundPoint)
{
    bool mustClearDepth = false;
    IntRect currentBoundRect(boundRect.x(), boundRect.y(), boundRect.width(), boundRect.height());
    IntPoint currentBoundPosition(boundPoint.x(), boundPoint.y());

    if (layer->owner()->preserves3D()) {
        if (!m_bDepthTest) {
            m_context->enable(GraphicsContext3D::DEPTH_TEST);
            mustClearDepth = true;
            m_bDepthTest = true;
        }
    }

    layer->render();

    if (inspector()->enabled() && layer->contentsType())
        inspector()->increaseLayerCount();

    if (inspector()->enabled() && m_dumpLayerTreeCurrentFrame)
        layer->dumpLayer();

    GraphicsLayerTexture* graphicsLayer = layer->owner();
    const Vector<GraphicsLayer*>& layers = graphicsLayer->children();

    if (graphicsLayer->masksToBounds()) {
        IntRect scissorRect;         // bound rect of this layer
        IntRect scissorResultRect;   // Intersected rect with parent layer's rect

        TransformationMatrix contentWebViewMatrix = layer->contentsTransform();
        TransformationMatrix layerWebViewMatrix = layer->layerTransform();

        // If graphiclayer is root bound layer, then no need to intersect with parent clipping layer
        if (currentBoundRect.width() * currentBoundRect.height() == 0) {
            currentBoundRect.setLocation(IntPoint(layerWebViewMatrix.m41() * m_webViewMatrix.m11() + m_webViewMatrix.m41(), layerWebViewMatrix.m42() * m_webViewMatrix.m22() + m_webViewMatrix.m42()));
            currentBoundRect.setSize(IntSize(contentWebViewMatrix.m11()* m_webViewMatrix.m11(), contentWebViewMatrix.m22()* m_webViewMatrix.m22()));

            currentBoundPosition.setX(layerWebViewMatrix.m41() * m_webViewMatrix.m11() + m_webViewMatrix.m41());
            currentBoundPosition.setY(layerWebViewMatrix.m42() * m_webViewMatrix.m22() + m_webViewMatrix.m42());
        } else {
            scissorRect.setLocation(IntPoint(layerWebViewMatrix.m41() * m_webViewMatrix.m11() + m_webViewMatrix.m41(), layerWebViewMatrix.m42() * m_webViewMatrix.m22()+ m_webViewMatrix.m42()));
            scissorRect.setSize(IntSize(contentWebViewMatrix.m11()* m_webViewMatrix.m11(), contentWebViewMatrix.m22()* m_webViewMatrix.m22()));

            currentBoundRect.intersect(scissorRect);
        }

        // Intersect with screen rect and do clip
        scissorResultRect = currentBoundRect;
        scissorResultRect.setY((m_viewport.height()) - (scissorResultRect.height() + scissorResultRect.y()));
        scissorResultRect.intersect(m_viewport);

        m_context->scissor(scissorResultRect.x(), scissorResultRect.y(), scissorResultRect.width(), scissorResultRect.height());
    }

    if (inspector()->enabled() && m_dumpLayerTreeCurrentFrame)
        inspector()->increaseDepth();

    if (m_bDepthTest) {
        Vector<EflLayer*> eflLayers;
        for (size_t i = 0; i < layers.size(); ++i)
            eflLayers.append((EflLayer*)layers[i]->platformLayer());

        for (size_t i = 0; i < eflLayers.size(); ++i)
            std::stable_sort(eflLayers.begin(), eflLayers.end(), compareLayerZ);

        for (size_t i = 0; i < eflLayers.size(); ++i)
            renderLayersRecursive(eflLayers[i], currentBoundRect, currentBoundPosition);
    } else {
        for (size_t i = 0; i < layers.size(); ++i)
            renderLayersRecursive((EflLayer*)layers[i]->platformLayer(), currentBoundRect, currentBoundPosition);
    }

    if (inspector()->enabled() && m_dumpLayerTreeCurrentFrame)
        inspector()->decreaseDepth();

    if (mustClearDepth) {
        m_context->disable(GraphicsContext3D::DEPTH_TEST);
        m_context->clear(GraphicsContext3D::DEPTH_BUFFER_BIT);
        m_bDepthTest = false;
    }

    // restore scissor rect (clipping);
    IntRect restoreRect;
    restoreRect = boundRect;
    restoreRect.setY(m_viewport.height() - (restoreRect.height() + restoreRect.y()));
    restoreRect.intersect(m_viewport);
    m_context->scissor(restoreRect.x(), restoreRect.y(), restoreRect.width(), restoreRect.height());
}

void GraphicsLayerRenderer::setNeedsRedraw(GraphicsLayer* layer)
{
    static_cast<EflLayer*>(layer->platformLayer())->setNeedsRedraw();

    const Vector<GraphicsLayer*>& layers = layer->children();
    for (size_t i = 0; i < layers.size(); ++i)
        setNeedsRedraw(layers[i]);
}

void GraphicsLayerRenderer::setWeakZoom(float startZoom, float zoom, int x, int y)
{
    float diffX = x - x * (zoom / startZoom);
    float diffY = y - y * (zoom / startZoom);

    m_webViewMatrix.makeIdentity();

    m_webViewMatrix.setM41(diffX);
    m_webViewMatrix.setM42(diffY);

    m_webViewMatrix.setM11(zoom);
    m_webViewMatrix.setM22(zoom);
}

void GraphicsLayerRenderer::setZoom(float zoom)
{
    m_webViewMatrix.makeIdentity();

    m_webViewMatrix.setM11(zoom);
    m_webViewMatrix.setM22(zoom);

    m_cairoZoomFactor = zoom;

    setNeedsRedraw(m_rootLayer);
}

void GraphicsLayerRenderer::resize(Evas_Object* evasObject)
{
    int w = 0, h = 0;
    evas_object_image_size_get(evasObject, &w, &h);
    m_context->reshape(w, h);
}

void GraphicsLayerRenderer::makeContextCurrent()
{
    m_context->makeContextCurrent();
}

void GraphicsLayerRenderer::finish()
{
    m_context->finish();
}

void GraphicsLayerRenderer::readPixelDataFromFrameBuffer(int x, int y, int w, int h, void* pixels)
{
    m_context->makeContextCurrent();
    m_context->readPixels(x, y, w, h,
                          GraphicsContext3D::RGBA,
                          GraphicsContext3D::UNSIGNED_BYTE,
                          pixels);
}

void GraphicsLayerRenderer::initDebugOptions()
{
    String str = String(getenv("AC_RENDERLAYER_INFO"));
    if (str.isEmpty())
        m_dumpLayerLog = false;
    else
        m_dumpLayerLog = str.toInt() ? true : false;

    if (m_dumpLayerLog && inspector())
        inspector()->setEnabled(true);

    str = String(getenv("AC_RENDERLAYER_FULLINFO"));
    if (!str.isEmpty())
        inspector()->setDumpFullLayersEnabled(str.toInt() > 0);

    str = String(getenv("AC_DUMP_LAYERIMAGE"));
    if (str.isEmpty())
        m_dumpLayerImage = false;
    else {
        m_dumpLayerImage = true;
        if (str.right(1) == String("/")) {
            m_dumpDirectories = str.substring(0, str.length()-1);
        } else
            m_dumpDirectories = str;
    }

    str = String(getenv("AC_TILE_DIMENSION"));
    if (!str.isEmpty())
        m_tileDimension = str.toInt();

    str = String(getenv("AC_EXT"));
    if (!str.isEmpty())
        m_useExtensions = static_cast<bool>(str.toInt());
}

#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
void GraphicsLayerRenderer::calculateRotationMatrix()
{
    m_rotationMatrix.makeIdentity();
    m_rotationMatrix.rotate3d(0.0, 0.0, 1.0, 360 - m_angle);

    if (m_angle == 270)
        m_rotationMatrix.translate(0, -m_viewport.height());
    else if (m_angle == 90)
        m_rotationMatrix.translate(-m_viewport.width(), 0);
    else if (m_angle == 180)
        m_rotationMatrix.translate(-m_viewport.width(), -m_viewport.height());

    m_projectionMatrix.multiply(m_rotationMatrix);
}

void GraphicsLayerRenderer::setOrientationAngle(int angle)
{
    m_angle = angle;
    LOG(AcceleratedCompositing, "GraphicsLayerRenderer::setOrientaionAngle( %d )\n", angle);
}
#endif

void GraphicsLayerRenderer::initState()
{
    m_context->clearColor(0.0, 0.0, 0.0, 0.0);
    m_context->clearDepth(1.0);

    m_context->disable(GraphicsContext3D::STENCIL_TEST);
    m_context->clearStencil(0);

    m_context->enable(GraphicsContext3D::BLEND);
    m_context->blendFunc(GraphicsContext3D::ONE, GraphicsContext3D::ONE_MINUS_SRC_ALPHA);

    m_context->disable(GraphicsContext3D::DEPTH_TEST);
    m_context->depthFunc(GraphicsContext3D::LEQUAL);

    m_context->enable(GraphicsContext3D::CULL_FACE);
    m_context->cullFace(GraphicsContext3D::BACK);
    m_context->frontFace(GraphicsContext3D::CW);

    m_context->disable(GraphicsContext3D::DITHER);

    m_context->enable(GraphicsContext3D::SCISSOR_TEST);
    m_context->scissor(0, 0, m_viewport.width(), m_viewport.height());

    m_context->viewport(0, 0, m_viewport.width(), m_viewport.height());

    m_quadManager->readyToRender();
}

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
void GraphicsLayerRenderer::addOrUpdateScrollingLayer(PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer, const IntSize& scrollSize)
{
    GraphicsLayer* parentLayer = scrollingLayer ? scrollingLayer->owner()->parent() : 0;
    if (!parentLayer || !contentsLayer)
        return;

    parentLayer->platformLayer()->setHasScrollingLayer(true);

    // FIXME: We might need to call setNeedsDisplay for some case.
    // parentLayer->platformLayer()->setNeedsDisplay();
    FloatPoint offset(-scrollingLayer->owner()->boundsOrigin());
    contentsLayer->owner()->setPosition(offset);
}

void GraphicsLayerRenderer::removeScrollingLayer(PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer)
{
    GraphicsLayer* parentLayer = scrollingLayer ? scrollingLayer->owner()->parent() : 0;
    if (!parentLayer)
        return;

    parentLayer->platformLayer()->setHasScrollingLayer(false);
}
#endif

TransformationMatrix GraphicsLayerRenderer::orthoMatrix(float left, float right, float bottom, float top, float nearZ, float farZ)
{
    float deltaX = right - left;
    float deltaY = top - bottom;
    float deltaZ = farZ - nearZ;
    TransformationMatrix ortho;
    if (!deltaX || !deltaY || !deltaZ)
        return ortho;
    ortho.setM11(2.0f / deltaX);
    ortho.setM41(-(right + left) / deltaX);
    ortho.setM22(2.0f / deltaY);
    ortho.setM42(-(top + bottom) / deltaY);
    ortho.setM33(-2.0f / deltaZ);
    ortho.setM43(-(nearZ + farZ) / deltaZ);
    return ortho;
}

} // namespace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
