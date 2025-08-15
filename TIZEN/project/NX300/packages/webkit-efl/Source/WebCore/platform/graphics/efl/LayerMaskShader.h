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

#ifndef LayerMaskShader_h
#define LayerMaskShader_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "LayerShader.h"

namespace WebCore {
class LayerMaskShader : public LayerShader {
public:
    static PassOwnPtr<LayerMaskShader> create(GraphicsContext3D*);

    virtual void setMatrix(float*);
    virtual void setMaskMatrix(float*);
    virtual void setSampler(int);
    virtual void setMaskSampler(int);
    virtual void setAlpha(float);
    virtual void setMaskAlpha(float);
    virtual void setColor(const Color&);

private:
    LayerMaskShader(GraphicsContext3D*, unsigned program);

    int m_matrixLocation;
    int m_matrixMaskLocation;
    int m_matrixSourceLocation;
    int m_samplerLocation;
    int m_samplerMaskLocation;
    int m_alphaLocation;
    int m_alphaMaskLocation;
};

}

#endif

#endif // LayerMaskShader_h

