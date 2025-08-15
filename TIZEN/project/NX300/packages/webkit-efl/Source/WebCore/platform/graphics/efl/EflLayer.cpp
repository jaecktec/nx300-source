/*
    Copyright (C) 2011-2012 Samsung Electronics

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

#include "EflLayer.h"

#include "EflNontiledLayer.h"
#include "EflTiledLayer.h"
#include "GraphicsLayerRenderer.h"
#include "GraphicsLayerTexture.h"
#include "Logging.h"
#include "RenderLayer.h"
#include "TextStream.h"
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
#include "Node.h"
#endif

#define WTF_USE_TIZEN_TILED_LAYER 1

namespace WebCore {

PassRefPtr<EflLayer> EflLayer::create(GraphicsLayerTexture* owner)
{
#if USE(TIZEN_TILED_LAYER)
    return adoptRef(new EflTiledLayer(owner));
#else
    return adoptRef(new EflNontiledLayer(owner));
#endif
}

EflLayer::EflLayer(GraphicsLayerTexture* owner, bool usingTiledLayer)
    : m_owner(owner)
    , m_contentsType(NoneContents)
    , m_backgroundColor(0, 0, 0, 0)
    , m_borderColor(0, 0, 0, 0)
    , m_borderWidth(0)
    , m_opacity(1.0)
    , m_accumulatedOpacity(1.0)
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
    , m_hasScrollingLayer(false)
#endif
    , m_usingTiledLayer(usingTiledLayer)
    , m_masksToBounds(false)
{
    m_layerTransformation = LayerTransformation::create(this);
}

EflLayer::~EflLayer()
{
}

void EflLayer::setOwner(GraphicsLayerTexture* owner)
{
    if (m_owner == owner)
        return;

    if (owner) {
        m_layerTransformation->setPosition(owner->position());
        m_layerTransformation->setAnchorPoint(owner->anchorPoint());
        m_layerTransformation->setSize(owner->size());
        m_layerTransformation->setTransform(owner->transform());
        m_layerTransformation->setChildrenTransform(owner->childrenTransform());
        m_layerTransformation->setContentsPosition(owner->contentsRect().location());
        m_layerTransformation->setContentsSize(owner->contentsRect().size());

        owner->updateDebugIndicators();
    }

    m_owner = owner;
}

void EflLayer::setRenderer(GraphicsLayerRenderer* renderer)
{
    if (renderer == m_renderer.get())
        return;

    if (maskLayer())
        maskLayer()->setRenderer(renderer);

    m_renderer = renderer;
}

EflLayer* EflLayer::parent()
{
    if (!m_owner || !m_owner->parent())
        return 0;

    return static_cast<EflLayer*>(m_owner->parent()->platformLayer());
}

void EflLayer::setPosition(const FloatPoint& position)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s()\n", m_owner, this, __func__);
    LOG(AcceleratedCompositing, "---> position: %.2f %.2f\n", position.x(), position.y());

    m_layerTransformation->setPosition(position);
    notifyChange();
}

void EflLayer::setAnchorPoint(const FloatPoint3D& anchorPoint)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s()\n", m_owner, this, __func__);
    LOG(AcceleratedCompositing, "---> anchorPoint: %.2f %.2f %.2f\n", anchorPoint.x(), anchorPoint.y(), anchorPoint.z());

    m_layerTransformation->setAnchorPoint(anchorPoint);
    notifyChange();
}

EflLayer* EflLayer::maskLayer()
{
    if (m_owner && m_owner->maskLayer()) {
        GraphicsLayer* masklayer = m_owner->maskLayer();
        return  static_cast<GraphicsLayerTexture*>(masklayer)->platformLayer();
    }
    return 0;
}

void EflLayer::setMaskLayer(GraphicsLayer* value)
{
    if (!m_owner)
        return;

    if (value == m_owner->maskLayer())
        return;

    m_owner->setMaskLayer(value);
    notifyChange();
}

void EflLayer::setSize(const FloatSize& size)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s()\n", m_owner, this, __func__);
    LOG(AcceleratedCompositing, "---> size: %.2f %.2f\n", size.width(), size.height());

    m_layerTransformation->setSize(size);
    setNeedsDisplay();
}

void EflLayer::setTransform(const TransformationMatrix& transform)
{
    m_layerTransformation->setTransform(transform);
    notifyChange();
}

void EflLayer::setChildrenTransform(const TransformationMatrix& transform)
{
    m_layerTransformation->setChildrenTransform(transform);
    notifyChange();
}

void EflLayer::setContentsRect(const IntRect& rect)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s()\n", m_owner, this, __func__);
    LOG(AcceleratedCompositing, "---> contentsRect: %d %d %d %d\n", rect.x(), rect.y(), rect.width(), rect.height());

    m_layerTransformation->setContentsPosition(rect.location());
    m_layerTransformation->setContentsSize(rect.size());
    setContentsNeedsDisplay();
}
void EflLayer::setBackgroundColor(const Color& color)
{
    if (m_backgroundColor == color)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - color: %d %d %d %d\n", m_owner, this, __func__, color.red(), color.green(), color.blue(), color.alpha());
    m_backgroundColor = color;
    notifyChange();
}

void EflLayer::setBorderColor(const Color& color)
{
    if (m_borderColor == color)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - color: %d %d %d %d\n", m_owner, this, __func__, color.red(), color.green(), color.blue(), color.alpha());
    m_borderColor = color;
    notifyChange();
}

void EflLayer::setBorderWidth(float borderWidth)
{
    if (m_borderWidth == borderWidth)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - border width: %.2f\n", m_owner, this, __func__, borderWidth);
    m_borderWidth= borderWidth;
    notifyChange();
}

void EflLayer::setOpacity(float opacity)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - opacity: %.2f\n", m_owner, this, __func__, opacity);

    m_opacity = opacity;
    notifyChange();
}

void EflLayer::dumpLayer()
{
    TextStream ts;

    AcceleratedCompositingInspector* inspector = m_renderer->inspector();
    if (inspector && inspector->dumpFullLayersEnabled())
        for (int i = 0; i < m_renderer->inspector()->depth(); ++i)
            ts << "  ";

    if (m_renderer->inspector()->depth() > 0)
        ts << m_renderer->inspector()->depth() << ":";

    if (m_contentsType != NoneContents) {
        switch (m_contentsType) {
        case EflLayer::HTMLContentsType:
            ts << "(HTML)";
            break;
        case EflLayer::ImageContentsType:
            ts << "(Image)";
            break;
        case EflLayer::VideoContentsType:
            ts << "(Video)";
            break;
        case EflLayer::CanvasContentsType:
            ts << "(Canvas)";
            break;
        case EflLayer::WebGLContentsType:
            ts << "(WebGL)";
            break;
        }
        ts << " x:" << m_screenRect.x() << " y:" << m_screenRect.y() << " w:" << m_screenRect.width() << " h:" << m_screenRect.height() << " ptr:" << this;
    } else {
        if (!m_renderer->inspector()->depth())
            ts << "(Root Layer)";
        else
            ts << "(None)";

        if (m_owner->masksToBounds()) {
            IntRect scissorRect; // bound rect of this layer

            TransformationMatrix contentWebViewMatrix = contentsTransform();
            TransformationMatrix layerWebViewMatrix = layerTransform();
            TransformationMatrix webViewMatrix = m_renderer->webViewMatrix();

            scissorRect.setLocation(IntPoint(layerWebViewMatrix.m41() * webViewMatrix.m11() + webViewMatrix.m41(), layerWebViewMatrix.m42() * webViewMatrix.m22()+ webViewMatrix.m42()));
            scissorRect.setSize(IntSize(contentWebViewMatrix.m11()* webViewMatrix.m11(), contentWebViewMatrix.m22()* webViewMatrix.m22()));

            ts << "[Mask:" << scissorRect.x() << " " << scissorRect.y() << " ";
            ts << scissorRect.width()<< " " << scissorRect.height() << "]";
        }
    }

    if (m_owner && m_owner->client()
        && m_owner->client()->renderer()) {
        RenderObject* renderer = m_owner->client()->renderer();
        Node* node = renderer->node();
        if (node->isElementNode()) {
            Element* element = static_cast<Element*>(node);
            ts << " <renderer tag:" << element->tagName().utf8().data();

            if (element->getIdAttribute().string().length() > 0)
                ts << " id:" << element->getIdAttribute().string().utf8().data();

            String className = element->getAttribute(HTMLNames::classAttr);
            if (className.length() > 0)
                ts << " class:" << className.utf8().data();

            RenderStyle* style = element->computedStyle();
            if (style)
                ts << " zIndex:" << style->zIndex();

            ts << ">";
        }
    }

    printf("%s\n", ts.release().utf8().data());
}

void EflLayer::setNeedsDisplay()
{
    m_dirtyRect.setLocation(FloatPoint::zero());
    m_dirtyRect.setSize(m_layerTransformation->size());

    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - m_dirtyRect: %.2f %.2f %.2f %.2f\n",
            m_owner, this, __func__, m_dirtyRect.x(), m_dirtyRect.y(), m_dirtyRect.width(), m_dirtyRect.height());

    notifyChange();
}

void EflLayer::setNeedsDisplayInRect(const FloatRect& rect)
{
    if (m_dirtyRect.contains(rect))
        return;

    m_dirtyRect.unite(rect);

    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s() - rect: %.2f %.2f %.2f %.2f\n", m_owner, this, __func__, rect.x(), rect.y(), rect.width(), rect.height());
    LOG(AcceleratedCompositing, "---> m_dirtyRect: %.2f %.2f %.2f %.2f\n", m_dirtyRect.x(), m_dirtyRect.y(), m_dirtyRect.width(), m_dirtyRect.height());

    if (!m_dirtyRect.isEmpty())
        notifyChange();
}

void EflLayer::setContentsNeedsDisplay()
{
    FloatRect rect(FloatPoint(), m_layerTransformation->contentsSize());
    setNeedsDisplayInRect(rect);

    LOG(AcceleratedCompositing, "Layer[%p/%p] EflLayer::%s()\n", m_owner, this, __func__);
    LOG(AcceleratedCompositing, "---> m_dirtyRect: %.2f %.2f %.2f %.2f\n", m_dirtyRect.x(), m_dirtyRect.y(), m_dirtyRect.width(), m_dirtyRect.height());
}

bool EflLayer::IsVisible(const IntRect& viewport)
{
    return viewport.intersects(m_screenRect);
}

void EflLayer::paintGraphicsLayerContents(GraphicsContext& context, const IntRect& clip)
{
    if (m_owner)
        m_owner->paintGraphicsLayerContents(context, clip);
}

void EflLayer::notifyChange()
{
    if (m_owner)
        m_owner->notifySyncRequired();
}

void EflLayer::computeScreenRect()
{
    TransformationMatrix screenMatrix = m_renderer->webViewMatrix();
    screenMatrix.multiply(contentsTransform());

    if (isScaleOrTranslation(contentsTransform())) {
        m_screenRect.setX(screenMatrix.m41() - (screenMatrix.m11()/2));
        m_screenRect.setY(screenMatrix.m42() - (screenMatrix.m22()/2));
        m_screenRect.setWidth(screenMatrix.m11());
        m_screenRect.setHeight(screenMatrix.m22());
    } else {
        FloatRect quad(-0.5, -0.5, 1.0, 1.0);
        FloatRect transformedQuad = screenMatrix.mapRect(quad);

        m_screenRect.setX(transformedQuad.x());
        m_screenRect.setY(transformedQuad.y());
        m_screenRect.setWidth(transformedQuad.width());
        m_screenRect.setHeight(transformedQuad.height());
    }
}

bool isScaleOrTranslation(const TransformationMatrix& m)
{
    return !m.m12() && !m.m13() && !m.m14()
           && !m.m21() && !m.m23() && !m.m24()
           && !m.m31() && !m.m32() && !m.m43()
           && m.m44();
}

} // namespace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
