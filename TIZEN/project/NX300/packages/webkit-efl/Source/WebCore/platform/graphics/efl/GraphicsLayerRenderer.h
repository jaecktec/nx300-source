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

#ifndef GraphicsLayerRenderer_h
#define GraphicsLayerRenderer_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "AcceleratedCompositingInspector.h"
#include "GraphicsLayerTexture.h"

#include <wtf/OwnPtr.h>
#include <wtf/PassOwnPtr.h>
#include <wtf/PassRefPtr.h>
#include <wtf/RefCounted.h>
#include <Evas.h>

namespace WebCore {

class GraphicsContext3D;
class EflLayer;
class LayerTextureManager;
class LayerShaderManager;
class LayerQuadManager;
#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
class Node;
#endif

class GraphicsLayerRenderer : public RefCounted<GraphicsLayerRenderer> {
public:
    static PassRefPtr<GraphicsLayerRenderer> create(PassRefPtr<GraphicsContext3D> context);

    virtual ~GraphicsLayerRenderer();

    bool initialize();

    GraphicsContext3D* context() { return m_context.get(); }
    void update(int width, int height);
    void render();

    void release();
    void clearDeferredDelete();

    void finish();

    void setRootLayer(GraphicsLayer* layer) { m_rootLayer = layer; m_frameCount = 0; }

    void setWeakZoom(float startZoom, float zoom, int x, int y);
    void setZoom(float);

    void resize(Evas_Object* evasObject);

    void makeContextCurrent();

    void readPixelDataFromFrameBuffer(int x, int y, int w, int h, void* evas);

    void disableRenderer() { setRendererEnabled(false); }
    void enableRenderer() { setRendererEnabled(true); }

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
    void addOrUpdateScrollingLayer(PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer, const IntSize& scrollSize);
    void removeScrollingLayer(PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer);
#endif

    LayerTextureManager* textureManager() { return m_textureManager.get(); }
    LayerShaderManager* shaderManager() { return m_shaderManager.get(); }
    LayerQuadManager* quadManager() { return m_quadManager.get(); }
    AcceleratedCompositingInspector* inspector() { return m_inspector.get(); }

    const TransformationMatrix& webViewMatrix() { return m_webViewMatrix; }
    const TransformationMatrix& projectionMatrix() { return m_projectionMatrix; }

    float cairoZoomFactor() { return m_cairoZoomFactor; }

    const IntRect& viewport() { return m_viewport; }

    unsigned int tileDimension() { return m_tileDimension; }

#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
    void setOrientationAngle(int angle);
#endif

private:
    GraphicsLayerRenderer(PassRefPtr<GraphicsContext3D>);

    void updateLayersRecursive(EflLayer*);
    void renderLayersRecursive(EflLayer*, const IntRect& boundRect, const IntPoint& boundPoint);

    void setNeedsRedraw(GraphicsLayer*);

    void initState();
    void initDebugOptions();

    TransformationMatrix orthoMatrix(float left, float right, float bottom, float top, float nearZ, float farZ);

    GraphicsLayer* m_rootLayer;

    RefPtr<GraphicsContext3D> m_context;

    OwnPtr<LayerTextureManager> m_textureManager;
    OwnPtr<LayerShaderManager> m_shaderManager;
    OwnPtr<LayerQuadManager> m_quadManager;
    OwnPtr<AcceleratedCompositingInspector> m_inspector;

    TransformationMatrix m_projectionMatrix;
    TransformationMatrix m_webViewMatrix;
#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
    TransformationMatrix m_rotationMatrix;
    int m_angle;

    void calculateRotationMatrix();
#endif

    IntRect m_viewport;

    bool m_bDepthTest;

    float m_cairoZoomFactor;

    unsigned int m_frameCount;
    bool m_dumpLayerLog;
    bool m_dumpLayerImage;
    String m_dumpDirectories;

    unsigned int m_tileDimension;

private:
    void setRendererEnabled(bool enable) { m_isRendererEnabled = enable; }

    bool m_isRendererEnabled;
    bool m_useExtensions;
    bool m_dumpLayerTreeCurrentFrame;
};

} // namespace WebCore

#endif

#endif // GraphicsLayerRenderer_h
