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

#ifndef GraphicsLayerTexture_h
#define GraphicsLayerTexture_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#include "GraphicsLayer.h"

namespace WebCore {

class EflLayer;

class GraphicsLayerTexture : public GraphicsLayer {
public:
    GraphicsLayerTexture(GraphicsLayerClient*);
    ~GraphicsLayerTexture();

    virtual void setName(const String&);

    virtual bool setChildren(const Vector<GraphicsLayer*>&);
    virtual void addChild(GraphicsLayer*);
    virtual void addChildAtIndex(GraphicsLayer*, int index);
    virtual void addChildAbove(GraphicsLayer*, GraphicsLayer* sibling);
    virtual void addChildBelow(GraphicsLayer*, GraphicsLayer* sibling);
    virtual bool replaceChild(GraphicsLayer* oldChild, GraphicsLayer* newChild);
    virtual void removeFromParent();

    virtual void setMaskLayer(GraphicsLayer*);
    virtual void setReplicatedByLayer(GraphicsLayer*);
    virtual void setMasksToBounds(bool);

    virtual void setPosition(const FloatPoint&);
    virtual void setAnchorPoint(const FloatPoint3D&);
    virtual void setSize(const FloatSize&);

    virtual void setTransform(const TransformationMatrix&);
    virtual void setChildrenTransform(const TransformationMatrix&);

    virtual void setPreserves3D(bool);

    virtual void setContentsRect(const IntRect&);
    virtual void setDrawsContent(bool);

    virtual void setContentsToImage(Image*);
    virtual void setContentsToMedia(PlatformLayer*);
    virtual void setContentsToCanvas(PlatformLayer*);
    virtual void setContentsBackgroundColor(const Color&);
    virtual bool hasContentsLayer() const;

    virtual void setContentsOrientation(CompositingCoordinatesOrientation);

    virtual void setBackgroundColor(const Color&);
    virtual void clearBackgroundColor();

    virtual void setDebugBackgroundColor(const Color&);
    virtual void setDebugBorder(const Color&, float borderWidth);

    virtual void setContentsOpaque(bool);
    virtual void setBackfaceVisibility(bool);
    virtual void setOpacity(float);

    virtual void setNeedsDisplay();
    virtual void setNeedsDisplayInRect(const FloatRect&);
    virtual void setContentsNeedsDisplay();

    void notifySyncRequired();

    virtual PlatformLayer* platformLayer() const { return (PlatformLayer*)m_platformLayer.get(); }

private:
    RefPtr<EflLayer> m_platformLayer;
};

}

#endif

#endif // GraphicsLayerTexture_h
