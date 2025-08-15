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

#ifndef LayerShaderManager_h
#define LayerShaderManager_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "IntRect.h"
#include "IntSize.h"
#include "LayerContents.h"
#include "LayerManager.h"

#include <wtf/PassOwnPtr.h>

namespace WebCore {

#define DebugBordersType EflLayer::ContentsTypeNum

class LayerShader;
class LayerTexShader;
class LayerMaskShader;
class LayerVideoShader;
class LayerCanvasShader;
class LayerBorderShader;

class LayerShaderManager : public LayerManager {
public:
    static PassOwnPtr<LayerShaderManager> create(GraphicsContext3D*);

    virtual ~LayerShaderManager();

    virtual bool initialize();

    virtual void release();

    void use(int type);
    void useMaskShader();

    void setMatrix(float*);
    void setSampler(int);
    void setAlpha(float);
    void setColor(const Color&);

    void setMaskMatrix(float*);
    void setMaskSampler(int);
    void setMaskAlpha(float);

private:
    LayerShaderManager(GraphicsContext3D*);

    OwnPtr<LayerTexShader> m_texShader;
    OwnPtr<LayerMaskShader> m_maskShader;
    OwnPtr<LayerVideoShader> m_videoShader;
    OwnPtr<LayerCanvasShader> m_canvasShader;
    OwnPtr<LayerBorderShader> m_borderShader;

    LayerShader* m_usedShader;

    int m_currentLayerType;
    bool m_useMaskLayer;
};

} // namespace WebCore

#endif

#endif // LayerShaderManager_h
