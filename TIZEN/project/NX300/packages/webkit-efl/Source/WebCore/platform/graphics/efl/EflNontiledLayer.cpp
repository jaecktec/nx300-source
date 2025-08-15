/*
    Copyright (C) 2012 Samsung Electronics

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

#include "EflNontiledLayer.h"

#include "GraphicsContext3D.h"
#include "GraphicsLayerRenderer.h"
#include "LayerCanvasContents.h"
#include "LayerHTMLContents.h"
#include "LayerImageContents.h"
#include "LayerPluginContents.h"
#include "LayerQuadManager.h"
#include "LayerShaderManager.h"
#include "LayerTextureManager.h"
#include "LayerVideoContents.h"
#include "LayerWebGLContents.h"
#include "Logging.h"

namespace WebCore {

EflNontiledLayer::EflNontiledLayer(GraphicsLayerTexture* owner)
    : EflLayer(owner, false)
    , m_isHugeLayer(false)
{
    LOG(AcceleratedCompositing, "EflNontiledLayer[%p/%p] EflNontiledLayer::%s() - CONSTRUCTOR\n", m_owner, this, __func__);
}

EflNontiledLayer::~EflNontiledLayer()
{
    releaseResources();
}

void EflNontiledLayer::setDrawsContent(bool b)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - DRAW: %s\n", m_owner, this, __func__, (b?"true":"false"));

    if (b) {
        if (!m_layerContents) {
            m_layerContents = LayerHTMLContents::create(this);
            m_contentsType = EflLayer::HTMLContentsType;
            LOG(AcceleratedCompositing, "---> The HTML content is created : %p\n", m_layerContents.get());
        }
        setNeedsDisplay();
    } else {
        LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - The HTML content is removed\n", m_owner, this, __func__);
        m_layerContents = nullptr;
        m_contentsType = EflLayer::NoneContents;
    }
}

void EflNontiledLayer::setContentsToImage(Image* image)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - IMAGE: %p\n", m_owner, this, __func__, image);

    if (image) {
        if (!m_layerContents || m_contentsType != EflLayer::ImageContentsType) {
            m_layerContents = LayerImageContents::create(this);
            m_contentsType = EflLayer::ImageContentsType;
            LOG(AcceleratedCompositing, "---> The image content is created : %p\n", m_layerContents.get());
        }
        static_cast<LayerImageContents*>(m_layerContents.get())->setImage(image);
    } else {
        LOG(AcceleratedCompositing, "---> The image content is removed\n");
        m_layerContents = nullptr;
        m_contentsType = EflLayer::NoneContents;
    }
}

void EflNontiledLayer::setContentsToCanvas(const CanvasRenderingContext2D* context)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - CONTEXT2D: %p\n", m_owner, this, __func__, context);

    if (context) {
        if (!m_layerContents || m_contentsType != EflLayer::CanvasContentsType) {
            m_layerContents = LayerCanvasContents::create(this);
            m_contentsType = EflLayer::CanvasContentsType;
            LOG(AcceleratedCompositing, "---> The canvas content is created : %p\n", m_layerContents.get());
        }
        static_cast<LayerCanvasContents*>(m_layerContents.get())->setContext(context);
    } else {
        LOG(AcceleratedCompositing, "---> The canvas content is removed\n");
        m_layerContents = nullptr;
        m_contentsType = EflLayer::NoneContents;
    }
}

void EflNontiledLayer::setContentsToVideo(MediaPlayerPrivate* video)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - VIDEO: %p\n", m_owner, this, __func__, video);

    if (video) {
        if (!m_layerContents.get() || m_contentsType != EflLayer::VideoContentsType) {
            m_layerContents = LayerVideoContents::create(this);
            m_contentsType = EflLayer::VideoContentsType;
            LOG(AcceleratedCompositing, "---> The video content is created : %p\n", m_layerContents.get());
        }
        static_cast<LayerVideoContents*>(m_layerContents.get())->setVideo(video);
    } else {
        LOG(AcceleratedCompositing, "---> The video content is removed\n");
        m_layerContents = nullptr;
        m_contentsType = NoneContents;
    }
}

void EflNontiledLayer::setContentsToCanvas(GraphicsContext3D* context)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - CONTEXT3D: %p\n", m_owner, this, __func__, context);
    if (context) {
        if (!m_layerContents.get() || m_contentsType != EflLayer::WebGLContentsType) {
            m_layerContents = LayerWebGLContents::create(this);
            m_contentsType = EflLayer::WebGLContentsType;
            LOG(AcceleratedCompositing, "---> The WebGL content is created : %p\n", m_layerContents.get());
        }
        static_cast<LayerWebGLContents*>(m_layerContents.get())->setContext(context);
        m_layerTransformation->setFlipY(true);
    } else {
        LOG(AcceleratedCompositing, "---> The WebGL content is removed\n");
        m_layerContents = nullptr;
        m_contentsType = EflLayer::NoneContents;
    }
}

void EflNontiledLayer::setContentsToPlugin(PluginView* pluginView)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - PLUGIN: %p\n", m_owner, this, __func__, pluginView);

    if (pluginView) {
        if (!m_layerContents.get() || m_contentsType != EflLayer::PluginContentsType) {
            m_layerContents = LayerPluginContents::create(this);
            m_contentsType = EflLayer::PluginContentsType;
            LOG(AcceleratedCompositing, "---> The Plugin content is created : %p\n", m_layerContents.get());
        }
        static_cast<LayerPluginContents*>(m_layerContents.get())->setPluginView(pluginView);
    } else {
        LOG(AcceleratedCompositing, "---> The Plugin content is removed\n");
        m_layerContents = nullptr;
        m_contentsType = EflLayer::NoneContents;
    }
}

void EflNontiledLayer::setContentsToColor(const Color& color)
{
}

void EflNontiledLayer::update()
{
    if (maskLayer()) {
        EflNontiledLayer* maskLayers = static_cast<EflNontiledLayer*>(maskLayer());
        maskLayers->drawContents();

        if (maskLayers->m_layerContents)
            maskLayers->m_layerContents->updateTexture(m_renderer->textureManager());
    }

    updateMatrix();
    updateOpacity();

    if (!m_dirtyRect.isEmpty() || m_isHugeLayer) {
        clipHugeLayer();
        drawContents();
    }
}

void EflNontiledLayer::render()
{
    if (!m_layerContents)
        return;

    AcceleratedCompositingInspector* inspector = m_renderer->inspector();
    if (inspector->enabled()) {
        inspector->endRender();
        inspector->startUpdate();

        m_layerContents->updateTexture(m_renderer->textureManager());

        inspector->endUpdate();
        inspector->startRender();
    } else
        m_layerContents->updateTexture(m_renderer->textureManager());

    if (!m_layerContents->IsReadyToRender())
        return;

    if (!m_screenRect.intersects(m_renderer->viewport()))   // visibility check
        return;

    if (inspector->enabled()) {
        inspector->increaseVisibleLayerCount();
        inspector->addTextureSize(IntSize(m_layerContents->textureSize().width(), m_layerContents->textureSize().height()));
    }

    if (m_owner->backfaceVisibility())
        m_renderer->context()->disable(GraphicsContext3D::CULL_FACE);
    else
        m_renderer->context()->enable(GraphicsContext3D::CULL_FACE);

    LayerShaderManager* shaderManager = m_renderer->shaderManager();

    if (maskLayer()) {
        LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() MaskLayer found \n", m_owner, this, __func__);

        EflNontiledLayer* maskLayers = static_cast<EflNontiledLayer*>(maskLayer());
        shaderManager->useMaskShader();
        shaderManager->setMaskSampler(1);
        m_renderer->textureManager()->useMaskTexture(maskLayers->contentsId());
    }
    else
        shaderManager->use(m_contentsType);

    shaderManager->setMatrix(m_layerTransformation->renderMatrix());
    shaderManager->setAlpha(m_accumulatedOpacity);
    shaderManager->setSampler(0);

    m_renderer->textureManager()->useTexture(m_layerContents->textureID());

    m_renderer->quadManager()->renderQuad();

    renderDebugBorders(TransformationMatrix());
}

unsigned EflNontiledLayer::contentsId()
{
    if (m_layerContents)
        return m_layerContents->textureID();
    else
        return 0;
}
void EflNontiledLayer::dumpLayer()
{
    AcceleratedCompositingInspector* inspector = m_renderer->inspector();
    if ((!inspector || !inspector->dumpFullLayersEnabled()) && !m_layerContents)
        return;

    EflLayer::dumpLayer();
}

void EflNontiledLayer::saveImage(int frame, const String& dir)
{
    if (m_layerContents)
        m_layerContents->saveImage(frame, 0, dir);
}

void EflNontiledLayer::clipHugeLayer()
{
    if (!m_layerContents || hasContentsLayer()) {
        m_isHugeLayer = false;
        m_clippedContentRect = FloatRect();
        return;
    }

    float zoomFactor = m_renderer->cairoZoomFactor();
    int maxTexSize = m_renderer->textureManager()->maxTextureSize();

    FloatSize layerSize = m_layerTransformation->size();
    layerSize.scale(zoomFactor);

    if (layerSize.width() > maxTexSize || layerSize.height() > maxTexSize) {
        m_layerTransformation->updateLayerMatrix();
        computeScreenRect();

        IntRect clipRect = m_screenRect;
        clipRect.intersect(m_renderer->viewport());

        if (!clipRect.isEmpty()) {
            float tempX = (float)(clipRect.x() - m_screenRect.x()) / (float)m_screenRect.width();
            float tempY = (float)(clipRect.y() - m_screenRect.y()) / (float)m_screenRect.height();

            FloatPoint newContentPosition;
            newContentPosition.setX(m_layerTransformation->size().width() * tempX);
            newContentPosition.setY(m_layerTransformation->size().height() * tempY);

            FloatSize newContentSize;
            newContentSize.setWidth(clipRect.width() / zoomFactor);
            newContentSize.setHeight(clipRect.height() / zoomFactor);

            m_clippedContentRect.setLocation(newContentPosition);
            m_clippedContentRect.setSize(newContentSize);
        } else {
            m_clippedContentRect.setLocation(m_layerTransformation->contentsPosition());
            m_clippedContentRect.setSize(m_layerTransformation->contentsSize());
        }

        m_layerTransformation->updateContentsMatrix(m_clippedContentRect);

        updateRenderMatrix();

        computeScreenRect();
        m_isHugeLayer = true;
    }
    else {
        m_isHugeLayer = false;
        m_clippedContentRect = FloatRect();
    }
}

void EflNontiledLayer::drawContents()
{
    if (m_layerContents
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
            && !hasScrollingLayer()
#endif
       ) {
        FloatRect contentRect;
        FloatRect dirtyRect;
        if (m_isHugeLayer) {
            contentRect = m_clippedContentRect;
            dirtyRect = m_clippedContentRect;
        } else {
            contentRect.setSize(m_layerTransformation->size());
            dirtyRect = m_dirtyRect;
        }
        m_layerContents->drawContents(contentRect, dirtyRect, m_renderer->cairoZoomFactor());
    }
    m_dirtyRect = FloatRect();
}

void EflNontiledLayer::updateMatrix()
{
    m_layerTransformation->updateLayerMatrix();

    if (m_layerContents) {
        switch (m_layerContents->type()) {
        case EflLayer::ImageContentsType:
        case EflLayer::VideoContentsType:
        case EflLayer::WebGLContentsType:
        case EflLayer::CanvasContentsType:
        case EflLayer::PluginContentsType:
            m_layerTransformation->updateContentsMatrix();
            break;

        case EflLayer::HTMLContentsType:
            if (m_isHugeLayer)
                m_layerTransformation->updateContentsMatrix(m_clippedContentRect);
            break;
        default:
            break;
        }
    }

    computeScreenRect();

    updateRenderMatrix();
}

void EflNontiledLayer::updateRenderMatrix()
{
    TransformationMatrix renderMatrix = m_renderer->projectionMatrix();
    renderMatrix.multiply(m_renderer->webViewMatrix());
    m_layerTransformation->updateRenderMatrix(renderMatrix);
}

void EflNontiledLayer::updateOpacity()
{
    EflLayer* parentLayer = parent();
    m_accumulatedOpacity = parentLayer ? m_opacity * parentLayer->accumulatedOpacity() : m_opacity;
}

void EflNontiledLayer::releaseResources()
{
    if (m_layerContents && m_renderer)
        m_layerContents->releaseResources(m_renderer->textureManager());
}

void EflNontiledLayer::renderDebugBorders(const TransformationMatrix& transform)
{
    if (!borderColor().alpha())
        return;

    m_renderer->shaderManager()->use(DebugBordersType);
    m_renderer->shaderManager()->setMatrix(m_layerTransformation->renderMatrix());
    m_renderer->shaderManager()->setColor(borderColor());

    m_renderer->context()->lineWidth(borderWidth());

    m_renderer->quadManager()->renderLines();
}

} // namespace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)

