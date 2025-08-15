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

#include "LayerVideoShader.h"

#include "GraphicsContext3D.h"

namespace WebCore {

PassOwnPtr<LayerVideoShader> LayerVideoShader::create(GraphicsContext3D* context)
{
    char verLayerVideoShaderString[] =
        "attribute vec4 attr_pos;     \n"
        "attribute vec2 attr_tex;     \n"
        "uniform mat4 matrix;         \n"
        "varying vec2 texCoord;       \n"
        "void main()                  \n"
        "{                            \n"
        "  gl_Position = matrix * attr_pos; \n"
        "  texCoord = attr_tex;       \n"
        "}                            \n";

    char fragmentShaderString[] =
        "precision mediump float;                            \n"
        "varying vec2 texCoord;                              \n"
        "uniform sampler2D texture;                          \n"
        "uniform float alpha;                                \n"
        "void main()                                         \n"
        "{                                                   \n"
        "  vec4 texColor = texture2D(texture, texCoord);     \n"
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
        "  gl_FragColor = vec4(texColor.x, texColor.y, texColor.z, 1.0) * alpha; \n"
#else
        "  gl_FragColor = vec4(texColor.z, texColor.y, texColor.x, 1.0) * alpha; \n"
#endif
        "}                                                   \n";

    unsigned program = loadProgram(context, verLayerVideoShaderString, fragmentShaderString);
    if (!program)
        return nullptr;
    return adoptPtr(new LayerVideoShader(context, program));
}

LayerVideoShader::LayerVideoShader(GraphicsContext3D* context, unsigned program)
    : LayerShader(context, program)
{
    m_matrixLocation = m_context->getUniformLocation(program, "matrix");
    m_samplerLocation = m_context->getUniformLocation(program, "texture");
    m_alphaLocation = m_context->getUniformLocation(program, "alpha");
}

void LayerVideoShader::setMatrix(float* matrix)
{
    m_context->uniformMatrix4fv(m_matrixLocation, false, matrix, 1);
}

void LayerVideoShader::setSampler(int sampler)
{
    m_context->uniform1i(m_samplerLocation, sampler);
}

void LayerVideoShader::setAlpha(float alpha)
{
    m_context->uniform1f(m_alphaLocation, alpha);
}

}

#endif
#endif
