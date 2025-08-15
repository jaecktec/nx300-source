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

#ifndef EflTiledLayer_h
#define EflTiledLayer_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "EflLayer.h"
#include "LayerContents.h"

namespace WebCore {

class EflTiledLayer : public EflLayer {
public:
    EflTiledLayer(GraphicsLayerTexture* owner);
    virtual ~EflTiledLayer();

    void setSize(const FloatSize&);

    void setNeedsRedraw();

    void setDrawsContent(bool);

    void setContentsToImage(Image*);
    void setContentsToVideo(MediaPlayerPrivate*);
    void setContentsToCanvas(GraphicsContext3D*);
    void setContentsToCanvas(const CanvasRenderingContext2D*);
    void setContentsToPlugin(PluginView*);
    void setContentsToColor(const Color&);

    void update();
    void render();
    unsigned contentsId() { return 0; }
    void dumpLayer();

    virtual const TransformationMatrix& layerTransform() const { return m_layerTransform; }
    virtual const TransformationMatrix& contentsTransform() const { return m_contentsTransform; }

    void saveImage(int frame, const String& dir);

private:
    void releaseResources();

    void renderDebugBorders(const TransformationMatrix&);

    void computeLayerTransform();
    void computeContentsTransform();
    void computeRenderTransform();
    void computeTileTransform(); // and screenrect

    void computeTiles();
    void computeOpacity();
    void computeDirtyRect();

    void drawTiles();
    void drawContents();

    void renderTiles();
    void renderContents();

    struct Tile {
        bool needsReset;
        FloatRect rect;
        FloatRect scaledRect;
        FloatRect dirtyRect;
        IntRect screenRect;
        TransformationMatrix transform;
        RefPtr<LayerContents> htmlContents;
    };

    bool isVisible(const Tile&);

    TransformationMatrix m_layerTransform;
    TransformationMatrix m_contentsTransform;
    TransformationMatrix m_renderTransform;

    Vector<Tile> m_tiles;

    RefPtr<LayerContents> m_contentsLayer;

    bool m_isVisible;
    bool m_resetTiles;
};

void toFloatArray(float* flattened, const TransformationMatrix& m);

} // namspace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#endif // EflTiledLayer_h
