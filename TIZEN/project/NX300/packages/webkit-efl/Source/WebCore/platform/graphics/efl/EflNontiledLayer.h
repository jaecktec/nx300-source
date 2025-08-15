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

#ifndef EflNontiledLayer_h
#define EflNontiledLayer_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "EflLayer.h"
#include "LayerContents.h"

namespace WebCore {

class EflNontiledLayer : public EflLayer {
public:
    EflNontiledLayer(GraphicsLayerTexture* owner);
    virtual ~EflNontiledLayer();

    void setDrawsContent(bool);

    void setContentsToImage(Image*);
    void setContentsToVideo(MediaPlayerPrivate*);
    void setContentsToCanvas(GraphicsContext3D*);
    void setContentsToCanvas(const CanvasRenderingContext2D*);
    void setContentsToPlugin(PluginView*);
    void setContentsToColor(const Color&);

    void update();
    void render();
    unsigned contentsId();
    void dumpLayer();

    void saveImage(int frame, const String& dir);

private:
    void clipHugeLayer();
    void drawContents();

    void updateMatrix();
    void updateRenderMatrix();
    void updateOpacity();

    void releaseResources();

    void renderDebugBorders(const TransformationMatrix&);

private:
    RefPtr<LayerContents> m_layerContents;

    bool m_isHugeLayer;
    FloatRect m_clippedContentRect;
};

} // namspace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#endif // EflNontiledLayer_h
