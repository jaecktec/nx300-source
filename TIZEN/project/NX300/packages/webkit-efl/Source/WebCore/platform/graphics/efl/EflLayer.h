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

#ifndef EflLayer_h
#define EflLayer_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "FloatPoint.h"
#include "FloatRect.h"
#include "GraphicsLayerTexture.h"
#include "LayerTransformation.h"

#include <Ecore.h>

#include <wtf/OwnPtr.h>
#include <wtf/PassRefPtr.h>
#include <wtf/RefCounted.h>

namespace WebCore {

class CanvasRenderingContext2D;
class GraphicsContext3D;
class GraphicsLayerRenderer;
class ImageBuffer;
class MediaPlayerPrivate;
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
class Node;
#endif
class PluginView;

class EflLayer : public RefCounted<EflLayer> {
public:
    static PassRefPtr<EflLayer> create(GraphicsLayerTexture* owner);

    virtual ~EflLayer();

    void setOwner(GraphicsLayerTexture* owner);
    GraphicsLayerTexture* owner() { return m_owner; }

    void setRenderer(GraphicsLayerRenderer*);

    EflLayer* parent();

    void setPosition(const FloatPoint&);
    FloatPoint position() const { return m_layerTransformation->position(); }

    void setAnchorPoint(const FloatPoint3D&);
    FloatPoint3D anchorPoint() const { return m_layerTransformation->anchorPoint(); }

    void setMaskLayer(GraphicsLayer* value);
    EflLayer* maskLayer();

    void setMasksToBounds(bool value) { m_masksToBounds = value; }
    bool masksToBounds() { return m_masksToBounds; }

    virtual unsigned contentsId() = 0;

    virtual void setSize(const FloatSize&);
    FloatSize size() const { return m_layerTransformation->size(); }

    void setTransform(const TransformationMatrix&);
    const TransformationMatrix& transform() const;

    void setChildrenTransform(const TransformationMatrix&);
    TransformationMatrix childrenTransform() const;

    void setBackgroundColor(const Color&);
    const Color& backgroundColor() { return m_backgroundColor; }

    void setBorderColor(const Color&);
    const Color& borderColor() { return m_borderColor; }

    void setBorderWidth(float);
    float borderWidth() { return m_borderWidth; }

    void setContentsRect(const IntRect&);

    void setOpacity(float);
    float accumulatedOpacity() { return m_accumulatedOpacity; }

    virtual void setDrawsContent(bool) = 0;

    virtual void setContentsToImage(Image*) = 0;
    virtual void setContentsToVideo(MediaPlayerPrivate*) = 0;
    virtual void setContentsToCanvas(GraphicsContext3D*) = 0;
    virtual void setContentsToCanvas(const CanvasRenderingContext2D*) = 0;
    virtual void setContentsToPlugin(PluginView*) = 0;
    virtual void setContentsToColor(const Color&) = 0;

    virtual void update() = 0;
    virtual void render() = 0;

    virtual void dumpLayer();

    void setNeedsDisplay();
    void setNeedsDisplayInRect(const FloatRect&);
    void setContentsNeedsDisplay();

    virtual void setNeedsRedraw() { setNeedsDisplay(); }

    enum ContentsType {
        NoneContents = 0,
        HTMLContentsType,
        CanvasContentsType,
        ColorContentsType,
        ImageContentsType,
        VideoContentsType,
        WebGLContentsType,
        PluginContentsType,
        ContentsTypeNum
    };

    unsigned int contentsType() { return m_contentsType; }
    bool hasContentsLayer() const { return (m_contentsType > HTMLContentsType); }

    virtual const TransformationMatrix& layerTransform() const { return m_layerTransformation->layerMatrix(); }
    virtual const TransformationMatrix& contentsTransform() const { return m_layerTransformation->contentsMatrix(); }

    void paintGraphicsLayerContents(GraphicsContext&, const IntRect& clip);

    void notifyChange();

    bool IsVisible(const IntRect& viewport);
    const IntRect& screenRect() { return m_screenRect; }

    virtual void saveImage(int frame, const String& dir) = 0;

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
    bool isOverflowContentsLayer() { return owner()->paintingPhase() & GraphicsLayerPaintOverflowContents; }
    bool hasScrollingLayer() { return m_hasScrollingLayer; }
    void setHasScrollingLayer(bool b) { m_hasScrollingLayer = b; }
#endif

    bool usingTiledLayer() const { return m_usingTiledLayer; }

protected:
    EflLayer(GraphicsLayerTexture* owner, bool usingTiledLayer);

    virtual void computeScreenRect();

    virtual void releaseResources() = 0;

    virtual void renderDebugBorders(const TransformationMatrix&) = 0;

protected:
    GraphicsLayerTexture* m_owner;

    RefPtr<GraphicsLayerRenderer> m_renderer;

    OwnPtr<LayerTransformation> m_layerTransformation;

    unsigned int m_contentsType;

    Color m_backgroundColor;
    Color m_borderColor;
    float m_borderWidth;

    float m_opacity;
    float m_accumulatedOpacity;

    FloatRect m_dirtyRect;
    IntRect m_screenRect;

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
    bool m_hasScrollingLayer;
#endif
    bool m_usingTiledLayer;

    bool m_masksToBounds;
};

bool isScaleOrTranslation(const TransformationMatrix& m);

} // namspace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#endif // EflLayer_h
