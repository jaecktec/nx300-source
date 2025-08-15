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
#if USE(ACCELERATED_COMPOSITING)

#include "GraphicsLayerTexture.h"

#include "EflLayer.h"
#include "FloatRect.h"
#include "Logging.h"

#include <wtf/text/CString.h>

namespace WebCore {

PassOwnPtr<GraphicsLayer> GraphicsLayer::create(GraphicsLayerClient* client)
{
    return adoptPtr(new GraphicsLayerTexture(client));
}

GraphicsLayerTexture::GraphicsLayerTexture(GraphicsLayerClient* client)
    : GraphicsLayer(client)
{
    LOG(AcceleratedCompositing, "Layer[%p/(nil)] GraphicsLayerTexture::%s() - CONSTRUCTOR\n", this, __func__);
    m_platformLayer = EflLayer::create(this);
    m_usingTiledLayer = m_platformLayer->usingTiledLayer();
    updateDebugIndicators();
}

GraphicsLayerTexture::~GraphicsLayerTexture()
{
    LOG(AcceleratedCompositing, "Layer[%p/(nil)] GraphicsLayerTexture::%s() - DESTRUCTOR\n", this, __func__);
    if (m_platformLayer)
        m_platformLayer->setOwner(0);
}

void GraphicsLayerTexture::setName(const String & name)
{
    String layerName = String::format("GraphicsLayerTexture[%p]", this) + name;
    GraphicsLayer::setName(layerName);
}

bool GraphicsLayerTexture::setChildren(const Vector<GraphicsLayer*> & children)
{
    bool b = GraphicsLayer::setChildren(children);
    m_platformLayer->notifyChange();
    return b;
}

void GraphicsLayerTexture::addChild(GraphicsLayer *child)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] GraphicsLayerTexture::%s()\n", this, m_platformLayer.get(), __func__);
    LOG(AcceleratedCompositing, "---> child: %p\n", child);
    GraphicsLayer::addChild(child);
    m_platformLayer->notifyChange();
}

void GraphicsLayerTexture::addChildAtIndex(GraphicsLayer *child, int index)
{
    GraphicsLayer::addChildAtIndex(child, index);
    m_platformLayer->notifyChange();
}

void GraphicsLayerTexture::addChildAbove(GraphicsLayer *child, GraphicsLayer *sibling)
{
    GraphicsLayer::addChildAbove(child, sibling);
    m_platformLayer->notifyChange();
}

void GraphicsLayerTexture::addChildBelow(GraphicsLayer *child, GraphicsLayer *sibling)
{
    GraphicsLayer::addChildBelow(child, sibling);
    m_platformLayer->notifyChange();
}

bool GraphicsLayerTexture::replaceChild(GraphicsLayer *oldChild, GraphicsLayer *newChild)
{
    bool b = GraphicsLayer::replaceChild(oldChild, newChild);
    m_platformLayer->notifyChange();
    return b;
}

void GraphicsLayerTexture::removeFromParent()
{
    GraphicsLayer::removeFromParent();
}

void GraphicsLayerTexture::setMaskLayer(GraphicsLayer* layer)
{
    if (layer == m_maskLayer)
        return;

    GraphicsLayer::setMaskLayer(layer);
}

void GraphicsLayerTexture::setReplicatedByLayer(GraphicsLayer* layer)
{
    if (layer == m_replicaLayer)
        return;

    GraphicsLayer::setReplicatedByLayer(layer);
}

void GraphicsLayerTexture::setMasksToBounds(bool b)
{
    if (b == m_masksToBounds)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p] GraphicsLayerTexture::%s()\n", this, m_platformLayer.get(), __func__);
    LOG(AcceleratedCompositing, "---> Mask: %s\n", (b?"true":"false"));

    GraphicsLayer::setMasksToBounds(b);
    m_platformLayer->setMasksToBounds(b);
    updateDebugIndicators();
}

void GraphicsLayerTexture::setPosition(const FloatPoint& position)
{
    if (position == m_position)
        return;

    GraphicsLayer::setPosition(position);
    m_platformLayer->setPosition(position);
}

void GraphicsLayerTexture::setAnchorPoint(const FloatPoint3D& anchorPoint)
{
    if (anchorPoint == m_anchorPoint)
        return;

    GraphicsLayer::setAnchorPoint(anchorPoint);
    m_platformLayer->setAnchorPoint(anchorPoint);
}

void GraphicsLayerTexture::setSize(const FloatSize& size)
{
    if (size == m_size)
        return;

    GraphicsLayer::setSize(size);
    m_platformLayer->setSize(size);
}

void GraphicsLayerTexture::setTransform(const TransformationMatrix& transform)
{
    if (transform == m_transform)
        return;

    GraphicsLayer::setTransform(transform);
    m_platformLayer->setTransform(transform);
}

void GraphicsLayerTexture::setChildrenTransform(const TransformationMatrix& transform)
{
    if (transform == m_childrenTransform)
        return;

    GraphicsLayer::setChildrenTransform(transform);
    m_platformLayer->setChildrenTransform(transform);
}

void GraphicsLayerTexture::setPreserves3D(bool b)
{
    if (b == m_preserves3D)
        return;

    GraphicsLayer::setPreserves3D(b);
}

void GraphicsLayerTexture::setContentsRect(const IntRect& rect)
{
    if (rect == m_contentsRect)
        return;

    GraphicsLayer::setContentsRect(rect);
    m_platformLayer->setContentsRect(rect);
}

void GraphicsLayerTexture::setDrawsContent(bool b)
{
    if (m_platformLayer->contentsType() == EflLayer::WebGLContentsType
        || m_platformLayer->contentsType() == EflLayer::CanvasContentsType)
        b = true;
    if (b == m_drawsContent)
        return;

    GraphicsLayer::setDrawsContent(b);
    m_platformLayer->setDrawsContent(b);
    updateDebugIndicators();
}

void GraphicsLayerTexture::setContentsToImage(Image* image)
{
    m_platformLayer->setContentsToImage(image);

    updateDebugIndicators();
}

void GraphicsLayerTexture::setContentsToMedia(PlatformLayer* layer)
{
    if (m_platformLayer == layer)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p] GraphicsLayerTexture::%s()\n", this, m_platformLayer.get(), __func__);
    LOG(AcceleratedCompositing, "---> EflLayer: %p\n", layer);

    if (layer) {
        m_platformLayer = layer;
        m_platformLayer->setOwner(this);
        m_platformLayer->setNeedsDisplay();
    } else
        m_platformLayer = EflLayer::create(this);

    updateDebugIndicators();
}

void GraphicsLayerTexture::setContentsToCanvas(PlatformLayer* layer)
{
    if (m_platformLayer == layer)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p] GraphicsLayerTexture::%s()\n", this, m_platformLayer.get(), __func__);
    LOG(AcceleratedCompositing, "---> EflLayer: %p\n", layer);

    if (layer) {
        m_platformLayer = layer;
        m_platformLayer->setOwner(this);
        m_platformLayer->setNeedsDisplay();
    } else
        m_platformLayer = EflLayer::create(this);

    updateDebugIndicators();
}

void GraphicsLayerTexture::setContentsBackgroundColor(const Color& color)
{
    m_platformLayer->setContentsToColor(color);
}

bool GraphicsLayerTexture::hasContentsLayer() const
{
    return m_platformLayer->hasContentsLayer();
}

void GraphicsLayerTexture::setContentsOrientation(CompositingCoordinatesOrientation orientation)
{
    if (orientation == m_contentsOrientation)
        return;

    GraphicsLayer::setContentsOrientation(orientation);
}

void GraphicsLayerTexture::setBackgroundColor(const Color& color)
{
    if (color == m_backgroundColor)
        return;

    GraphicsLayer::setBackgroundColor(color);
}

void GraphicsLayerTexture::clearBackgroundColor()
{
    GraphicsLayer::clearBackgroundColor();
}

void GraphicsLayerTexture::setDebugBackgroundColor(const Color& color)
{
    if (color.isValid())
        m_platformLayer->setBackgroundColor(color);
    else
        m_platformLayer->setBackgroundColor(static_cast<RGBA32>(0));
}

void GraphicsLayerTexture::setDebugBorder(const Color& color, float borderWidth)
{
    if (color.isValid())
        m_platformLayer->setBorderColor(color);
    else
        m_platformLayer->setBorderColor(static_cast<RGBA32>(0));

    m_platformLayer->setBorderWidth(borderWidth);
}

void GraphicsLayerTexture::setContentsOpaque(bool b)
{
    if (b == m_contentsOpaque)
        return;

    GraphicsLayer::setContentsOpaque(b);
}

void GraphicsLayerTexture::setBackfaceVisibility(bool b)
{
    if (b == m_backfaceVisibility)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p] GraphicsLayerTexture::%s()\n", this, m_platformLayer.get(), __func__);
    LOG(AcceleratedCompositing, "---> Backface Visibility: %s\n", (b?"true":"false"));
    GraphicsLayer::setBackfaceVisibility(b);
}

void GraphicsLayerTexture::setOpacity(float opacity)
{
    if (opacity == m_opacity)
        return;

    GraphicsLayer::setOpacity(opacity);
    m_platformLayer->setOpacity(opacity);
}

void GraphicsLayerTexture::setNeedsDisplay()
{
    if (drawsContent())
        m_platformLayer->setNeedsDisplay();
}

void GraphicsLayerTexture::setNeedsDisplayInRect(const FloatRect& r)
{
    if (!drawsContent())
        return;

    FloatRect rect(r);
    FloatRect layerBounds(FloatPoint(), m_size);
    rect.intersect(layerBounds);
    if (rect.isEmpty())
        return;

    m_platformLayer->setNeedsDisplayInRect(rect);
}

void GraphicsLayerTexture::setContentsNeedsDisplay()
{
    if (m_platformLayer->hasContentsLayer())
        m_platformLayer->setContentsNeedsDisplay();
}

void GraphicsLayerTexture::notifySyncRequired()
{
    if (m_client)
        m_client->notifySyncRequired(this);
}

}

#endif
#endif
