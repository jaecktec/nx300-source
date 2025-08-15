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

#include "LayerBorderShader.h"

#include "GraphicsContext3D.h"
#include <stdio.h>

namespace WebCore {

PassOwnPtr<LayerBorderShader> LayerBorderShader::create(GraphicsContext3D* context)
{
    char verLayerBorderShaderString[] =
        "attribute vec4 attr_pos;     \n"
        "uniform mat4 matrix;         \n"
        "void main()                  \n"
        "{                            \n"
        "  gl_Position = matrix * attr_pos; \n"
        "}                            \n";

    char fragmentShaderString[] =
        "precision mediump float;   \n"
        "uniform vec4 color;        \n"
        "void main()                \n"
        "{                          \n"
        "  gl_FragColor = color;    \n"
        "}                          \n";

    unsigned program = loadProgram(context, verLayerBorderShaderString, fragmentShaderString);
    if (!program)
        return nullptr;

    return adoptPtr(new LayerBorderShader(context, program));
}

LayerBorderShader::LayerBorderShader(GraphicsContext3D* context, unsigned program)
    : LayerShader(context, program)
{
    m_matrixLocation = m_context->getUniformLocation(program, "matrix");
    m_colorLocation = m_context->getUniformLocation(program, "color");
}

void LayerBorderShader::setMatrix(float* matrix)
{
    m_context->uniformMatrix4fv(m_matrixLocation, false, matrix, 1);
}

void LayerBorderShader::setColor(const Color& color)
{
    m_context->uniform4f(m_colorLocation, color.red() / 255.0, color.green() / 255.0, color.blue() / 255.0, color.alpha() / 255.0);
}

} // WebCore

#endif
#endif
