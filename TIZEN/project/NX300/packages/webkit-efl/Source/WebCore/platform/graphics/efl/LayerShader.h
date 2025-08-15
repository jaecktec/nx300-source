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

#ifndef LayerShader_h
#define LayerShader_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "Color.h"

#include <wtf/PassOwnPtr.h>

namespace WebCore {

class GraphicsContext3D;

class LayerShader {
public:
    LayerShader(GraphicsContext3D*, unsigned program);
    ~LayerShader();

    virtual void use();

    virtual void setMatrix(float*) = 0;
    virtual void setSampler(int) = 0;
    virtual void setAlpha(float) = 0;
    virtual void setColor(const Color&) = 0;

    static unsigned loadShader(GraphicsContext3D*, unsigned type, const char* shaderSource);
    static unsigned loadProgram(GraphicsContext3D*, const char* vertexShaderSource, const char* fragmentShaderSource);

protected:
    GraphicsContext3D* m_context;
    unsigned m_program;
};

}

#endif

#endif // LayerShader_h
