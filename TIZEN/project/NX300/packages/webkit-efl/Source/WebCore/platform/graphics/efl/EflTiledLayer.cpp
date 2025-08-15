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

#include "EflTiledLayer.h"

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

EflTiledLayer::EflTiledLayer(GraphicsLayerTexture* owner)
    : EflLayer(owner, true)
    , m_isVisible(false)
    , m_resetTiles(false)
{
    LOG(AcceleratedCompositing, "EflTiledLayer[%p/%p] EflTiledLayer::%s() - CONSTRUCTOR\n", m_owner, this, __func__);
}

EflTiledLayer::~EflTiledLayer()
{
    releaseResources();
}

void EflTiledLayer::setSize(const FloatSize& size)
{
    EflLayer::setSize(size);
    m_resetTiles = true;
}

void EflTiledLayer::setNeedsRedraw()
{
    EflLayer::setNeedsRedraw();
    m_resetTiles = true;
}

void EflTiledLayer::setDrawsContent(bool b)
{
    if (b) {
        if (!hasContentsLayer())
            m_contentsType = EflLayer::HTMLContentsType;
    } else {
        m_tiles.clear();
        m_contentsType = EflLayer::NoneContents;
    }
}

void EflTiledLayer::setContentsToImage(Image* image)
{
    if (image) {
        if (!m_contentsLayer || m_contentsType != ImageContentsType)
            m_contentsLayer = LayerImageContents::create(this);

        m_tiles.clear();
        m_contentsType = ImageContentsType;
        static_cast<LayerImageContents*>(m_contentsLayer.get())->setImage(image);
    } else {
        m_contentsLayer = 0;
        m_contentsType = NoneContents;
    }
}

void EflTiledLayer::setContentsToCanvas(const CanvasRenderingContext2D* context)
{
    if (context) {
        if (!m_contentsLayer || m_contentsType != CanvasContentsType)
            m_contentsLayer = LayerCanvasContents::create(this);

        m_tiles.clear();
        m_contentsType = CanvasContentsType;
        static_cast<LayerCanvasContents*>(m_contentsLayer.get())->setContext(context);
    } else {
        m_contentsLayer = 0;
        m_contentsType = NoneContents;
    }
}

void EflTiledLayer::setContentsToVideo(MediaPlayerPrivate* video)
{
    if (video) {
        if (!m_contentsLayer || m_contentsType != VideoContentsType)
            m_contentsLayer = LayerVideoContents::create(this);

        m_tiles.clear();
        m_contentsType = VideoContentsType;
        static_cast<LayerVideoContents*>(m_contentsLayer.get())->setVideo(video);
    } else {
        m_contentsLayer = 0;
        m_contentsType = NoneContents;
    }
}

void EflTiledLayer::setContentsToCanvas(GraphicsContext3D* context)
{
    if (context) {
        if (!m_contentsLayer || m_contentsType != WebGLContentsType)
            m_contentsLayer = LayerWebGLContents::create(this);

        m_tiles.clear();
        m_contentsType = WebGLContentsType;
        static_cast<LayerWebGLContents*>(m_contentsLayer.get())->setContext(context);
    } else {
        m_contentsLayer = 0;
        m_contentsType = NoneContents;
    }
}

void EflTiledLayer::setContentsToPlugin(PluginView* pluginView)
{
    if (pluginView) {
        if (!m_contentsLayer || m_contentsType != PluginContentsType)
            m_contentsLayer = LayerPluginContents::create(this);

        m_tiles.clear();
        m_contentsType = PluginContentsType;
        static_cast<LayerPluginContents*>(m_contentsLayer.get())->setPluginView(pluginView);
    } else {
        m_contentsLayer = 0;
        m_contentsType = NoneContents;
    }
}

void EflTiledLayer::setContentsToColor(const Color& color)
{
}

void EflTiledLayer::update()
{
    computeOpacity();

    computeLayerTransform();

    if ((m_contentsType != EflLayer::NoneContents) || masksToBounds()) {
        computeContentsTransform();
        computeScreenRect();

        m_isVisible = m_screenRect.intersects(m_renderer->viewport());
        if (!m_isVisible)
            return;

        computeRenderTransform();

        if (hasContentsLayer())
            drawContents();
        else {
            computeTiles();
            computeTileTransform();
            computeDirtyRect();

            drawTiles();
        }
    }
}

void EflTiledLayer::drawTiles()
{
    for (size_t i = 0; i < m_tiles.size(); ++i) {
        if (!isVisible(m_tiles[i]))
            continue;

        FloatRect dirtyRect;
        if (m_tiles[i].needsReset) {
            dirtyRect = m_tiles[i].rect;
            m_tiles[i].needsReset = false;
        } else
            dirtyRect = m_tiles[i].dirtyRect;

        if (dirtyRect.isEmpty())
            continue;

        if (!m_tiles[i].htmlContents)
            m_tiles[i].htmlContents = LayerHTMLContents::create(this);

        m_tiles[i].htmlContents->drawContents(m_tiles[i].rect, dirtyRect, m_renderer->cairoZoomFactor());

        m_tiles[i].dirtyRect = FloatRect();
    }
}

void EflTiledLayer::drawContents()
{
    if (m_contentsLayer && !m_dirtyRect.isEmpty()
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
            && !hasScrollingLayer()
#endif
       ) {
        FloatRect contentRect(FloatPoint(), m_owner->size());
        m_contentsLayer->drawContents(contentRect, m_dirtyRect, m_renderer->cairoZoomFactor());
        m_dirtyRect = FloatRect();
    }
}

void EflTiledLayer::render()
{
    if (!m_isVisible)
        return;

    if (hasContentsLayer() || masksToBounds())
        renderContents();
    else
        renderTiles();
}

void EflTiledLayer::renderTiles()
{
    if (m_tiles.isEmpty())
        return;

    TransformationMatrix viewProjectionTransform = m_renderer->projectionMatrix();
    viewProjectionTransform.multiply(m_renderer->webViewMatrix());

    for (size_t i = 0; i < m_tiles.size(); ++i) {
        if (!isVisible(m_tiles[i]))
            continue;

        LayerContents* contents = m_tiles[i].htmlContents.get();

        AcceleratedCompositingInspector* inspector = m_renderer->inspector();
        if (inspector->enabled()) {
            inspector->endRender();
            inspector->startUpdate();

            contents->updateTexture(m_renderer->textureManager());

            inspector->endUpdate();
            inspector->startRender();
        } else
            contents->updateTexture(m_renderer->textureManager());

        if (!contents->IsReadyToRender())
            continue;

        if (inspector->enabled()) {
            inspector->increaseVisibleLayerCount();
            inspector->addTextureSize(IntSize(contents->textureSize().width(), contents->textureSize().height()));
        }

        if (m_owner->backfaceVisibility())
            m_renderer->context()->disable(GraphicsContext3D::CULL_FACE);
        else
            m_renderer->context()->enable(GraphicsContext3D::CULL_FACE);

        TransformationMatrix renderTransform = viewProjectionTransform;
        renderTransform.multiply(m_tiles[i].transform);

        float glMatrix[16];
        toFloatArray(glMatrix, renderTransform);

        LayerShaderManager* shaderManager = m_renderer->shaderManager();
        shaderManager->use(m_contentsType);
        shaderManager->setAlpha(m_accumulatedOpacity);
        shaderManager->setMatrix(glMatrix);
        shaderManager->setSampler(0);

        m_renderer->textureManager()->useTexture(contents->textureID());

        m_renderer->quadManager()->renderQuad();

        renderDebugBorders(renderTransform);
    }
}

void EflTiledLayer::renderContents()
{
    if (m_contentsLayer) {
        AcceleratedCompositingInspector* inspector = m_renderer->inspector();
        if (inspector->enabled()) {
            inspector->endRender();
            inspector->startUpdate();

            m_contentsLayer->updateTexture(m_renderer->textureManager());

            inspector->endUpdate();
            inspector->startRender();
        } else
            m_contentsLayer->updateTexture(m_renderer->textureManager());

        if (!m_contentsLayer->IsReadyToRender())
            return;

        if (inspector->enabled()) {
            inspector->increaseVisibleLayerCount();
            inspector->addTextureSize(IntSize(m_contentsLayer->textureSize().width(), m_contentsLayer->textureSize().height()));
        }

        if (m_owner->backfaceVisibility())
            m_renderer->context()->disable(GraphicsContext3D::CULL_FACE);
        else
            m_renderer->context()->enable(GraphicsContext3D::CULL_FACE);

        float glMatrix[16];
        toFloatArray(glMatrix, m_renderTransform);

        LayerShaderManager* shaderManager = m_renderer->shaderManager();
        shaderManager->use(m_contentsType);
        shaderManager->setAlpha(m_accumulatedOpacity);
        shaderManager->setMatrix(glMatrix);
        shaderManager->setSampler(0);

        m_renderer->textureManager()->useTexture(m_contentsLayer->textureID());

        m_renderer->quadManager()->renderQuad();
    }

    if (m_contentsLayer || masksToBounds())
        renderDebugBorders(m_renderTransform);
}

void EflTiledLayer::dumpLayer()
{
    AcceleratedCompositingInspector* inspector = m_renderer->inspector();
    if ((!inspector || !inspector->dumpFullLayersEnabled()) && m_tiles.isEmpty() && !m_contentsLayer)
        return;

    EflLayer::dumpLayer();
}

void EflTiledLayer::saveImage(int frame, const String& dir)
{
    if (m_contentsLayer)
        m_contentsLayer->saveImage(frame, 0, dir);

    for (size_t i = 0; i < m_tiles.size(); ++i) {
        if (m_tiles[i].htmlContents)
            m_tiles[i].htmlContents->saveImage(frame, i, dir);
    }
}

void EflTiledLayer::computeLayerTransform()
{
    float centerOffsetX = (0.5 - m_owner->anchorPoint().x()) * m_owner->size().width();
    float centerOffsetY = (0.5 - m_owner->anchorPoint().y()) * m_owner->size().height();

    EflLayer* parentLayer = parent();
    m_layerTransform = parentLayer ? parentLayer->layerTransform() : TransformationMatrix();

    m_layerTransform.translate3d(m_owner->position().x() + m_owner->anchorPoint().x() * m_owner->size().width(),
                                 m_owner->position().y() + m_owner->anchorPoint().y() * m_owner->size().height(),
                                 m_owner->anchorPoint().z());

    m_layerTransform.multiply(m_owner->transform());
    m_layerTransform.translate3d(centerOffsetX, centerOffsetY, -m_owner->anchorPoint().z());

    m_contentsTransform = m_layerTransform;
    m_contentsTransform.scale3d(m_owner->size().width(), m_owner->size().height(), 1);

    if (!m_owner->preserves3D()) {
        m_layerTransform.setM13(0);
        m_layerTransform.setM23(0);
        m_layerTransform.setM31(0);
        m_layerTransform.setM32(0);
        m_layerTransform.setM33(1);
        m_layerTransform.setM34(0);
        m_layerTransform.setM43(0);
    }

    m_layerTransform.multiply(m_owner->childrenTransform());
    m_layerTransform.translate3d(-m_owner->size().width() * 0.5, -m_owner->size().height() * 0.5, 0);
}

void EflTiledLayer::computeContentsTransform()
{
    if (hasContentsLayer()) {
        m_contentsTransform = m_layerTransform;
        m_contentsTransform.translate3d(m_owner->contentsRect().x() + (m_owner->contentsRect().width() * 0.5),
                                        m_owner->contentsRect().y() + (m_owner->contentsRect().height() * 0.5),
                                        0);

        m_contentsTransform.scale3d(m_owner->contentsRect().width(), m_owner->contentsRect().height(), 1);
    }
}

void EflTiledLayer::computeRenderTransform()
{
    m_renderTransform = m_renderer->projectionMatrix();
    m_renderTransform.multiply(m_renderer->webViewMatrix());
    m_renderTransform.multiply(m_contentsTransform);

    if (m_contentsType == EflLayer::WebGLContentsType)
        m_renderTransform.flipY();
}

void EflTiledLayer::computeTileTransform()
{
    for (size_t i = 0; i < m_tiles.size(); ++i) {
        m_tiles[i].transform = m_layerTransform;

        m_tiles[i].transform.translate3d(m_tiles[i].rect.x() + (m_tiles[i].rect.width() * 0.5),
                                         m_tiles[i].rect.y() + (m_tiles[i].rect.height() * 0.5),
                                         0);

        m_tiles[i].transform.scale3d(m_tiles[i].rect.width(), m_tiles[i].rect.height(), 1);

        TransformationMatrix screenMatrix = m_renderer->webViewMatrix();
        screenMatrix.multiply(m_tiles[i].transform);

        FloatRect quad(-0.5, -0.5, 1.0, 1.0);
        FloatRect transformedQuad = screenMatrix.mapRect(quad);

        m_tiles[i].screenRect.setX(clampToInteger(floorf(transformedQuad.x()+0.5)));
        m_tiles[i].screenRect.setY(clampToInteger(floorf(transformedQuad.y()+0.5)));
        m_tiles[i].screenRect.setWidth(clampToInteger(floorf(transformedQuad.width()+0.5)));
        m_tiles[i].screenRect.setHeight(clampToInteger(floorf(transformedQuad.height()+0.5)));
    }
}

void EflTiledLayer::computeTiles()
{
    if (m_contentsType != EflLayer::HTMLContentsType) {
        m_tiles.clear();
        return;
    }

    if (!m_resetTiles)
        return;

    Vector<FloatRect> tilesToAdd;
    Vector<int> tilesToRemove;

    FloatSize scaledLayerSize = m_owner->size();
    scaledLayerSize.scale(m_renderer->cairoZoomFactor());
    FloatRect scaledLayerRect(0, 0, scaledLayerSize.width(), scaledLayerSize.height());

    const float tileDimension = static_cast<float>(m_renderer->tileDimension());

    for (float y = 0; y < scaledLayerRect.height(); y += tileDimension) {
        for (float x = 0; x < scaledLayerRect.width(); x += tileDimension) {
            FloatRect tileRect(x, y, tileDimension, tileDimension);
            tileRect.intersect(scaledLayerRect);
            tilesToAdd.append(tileRect);
        }
    }

    for (int i = m_tiles.size() - 1; i >= 0; --i) {
        const FloatRect oldTile = m_tiles[i].scaledRect;
        bool found = false;

        for (int j = tilesToAdd.size() - 1; j >= 0; --j) {
            const FloatRect newTile = tilesToAdd[j];
            if (oldTile != newTile)
                continue;

            found = true;
            tilesToAdd.remove(j);
            break;
        }

        if (!found)
            tilesToRemove.append(i);
    }

    for (size_t i = 0; i < tilesToAdd.size(); ++i) {
        if (!tilesToRemove.isEmpty()) {
            Tile& tile = m_tiles[tilesToRemove[0]];
            tile.scaledRect = tilesToAdd[i];
            tile.needsReset = true;
            tilesToRemove.remove(0);
            continue;
        }

        // TODO: better codes?
        Tile tile;
        m_tiles.append(tile);
        m_tiles[m_tiles.size()-1].scaledRect = tilesToAdd[i];
        m_tiles[m_tiles.size()-1].needsReset = true;
    }

    for (size_t i = 0; i < tilesToRemove.size(); ++i)
        m_tiles.remove(tilesToRemove[i]);

    float scaleFactor = m_owner->size().width() / scaledLayerSize.width();
    for (size_t i = 0; i < m_tiles.size(); ++i) {
        m_tiles[i].rect = m_tiles[i].scaledRect;
        m_tiles[i].rect.scale(scaleFactor);

        m_tiles[i].dirtyRect = FloatRect();
    }

    m_resetTiles = false;
}

void EflTiledLayer::computeOpacity()
{
    EflLayer* parentLayer = parent();
    m_accumulatedOpacity = parentLayer ? m_opacity * parentLayer->accumulatedOpacity() : m_opacity;
}

void EflTiledLayer::releaseResources()
{
    if (!m_renderer)
        return;

    for (size_t i = 0; i < m_tiles.size(); ++i) {
        if (m_tiles[i].htmlContents)
            m_tiles[i].htmlContents->releaseResources(m_renderer->textureManager());
    }

    if (m_contentsLayer)
        m_contentsLayer->releaseResources(m_renderer->textureManager());
}

void EflTiledLayer::renderDebugBorders(const TransformationMatrix& transform)
{
    if (!borderColor().alpha())
        return;

    float glMatrix[16];
    toFloatArray(glMatrix, transform);

    m_renderer->shaderManager()->use(DebugBordersType);
    m_renderer->shaderManager()->setMatrix(glMatrix);
    m_renderer->shaderManager()->setColor(borderColor());

    m_renderer->context()->lineWidth(borderWidth());

    m_renderer->quadManager()->renderLines();
}

void EflTiledLayer::computeDirtyRect()
{
    if (m_dirtyRect.isEmpty())
        return;

    for (size_t i = 0; i < m_tiles.size(); ++i) {
        FloatRect dirtyRect = m_dirtyRect;
        dirtyRect.intersect(m_tiles[i].rect);

        m_tiles[i].dirtyRect.unite(dirtyRect);
    }

    m_dirtyRect = FloatRect();
}

bool EflTiledLayer::isVisible(const Tile& tile)
{
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
    IntRect visibleRect = (isOverflowContentsLayer() && parent()) ? parent()->screenRect() : m_renderer->viewport();
#else
    IntRect visibleRect = m_renderer->viewport();
#endif
    return tile.screenRect.intersects(visibleRect);
}

void toFloatArray(float* flattened, const TransformationMatrix& m)
{
    flattened[0] = m.m11();
    flattened[1] = m.m12();
    flattened[2] = m.m13();
    flattened[3] = m.m14();
    flattened[4] = m.m21();
    flattened[5] = m.m22();
    flattened[6] = m.m23();
    flattened[7] = m.m24();
    flattened[8] = m.m31();
    flattened[9] = m.m32();
    flattened[10] = m.m33();
    flattened[11] = m.m34();
    flattened[12] = m.m41();
    flattened[13] = m.m42();
    flattened[14] = m.m43();
    flattened[15] = m.m44();
}

} // namespace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
