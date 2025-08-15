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

#include "LayerMaskShader.h"

#include "GraphicsContext3D.h"

namespace WebCore {
PassOwnPtr<LayerMaskShader> LayerMaskShader::create(GraphicsContext3D* context)
{
    char LayerMaskShaderString[] =
"               uniform mat4 InMatrix, InSourceMatrix, InMaskMatrix;            \n"
"               attribute vec4 InVertex;                                        \n"
"               attribute vec2 attr_tex;                                        \n"
"               varying highp vec2 OutTexCoordSource, OutTexCoordMask;          \n"
"               void main(void)                                                 \n"
"               {                                                               \n"
"                   OutTexCoordSource = attr_tex;                               \n"
"                   OutTexCoordMask = vec2(InMaskMatrix * InVertex);            \n"
"                   gl_Position = InMatrix * InVertex;                          \n"
"               }                                                               \n";

    char fragmentShaderString[] =
"               precision mediump float;                                          \n"
"               uniform sampler2D SourceTexture, MaskTexture;                     \n"
"               uniform lowp float Opacity;                                       \n"
"               varying highp vec2 OutTexCoordSource, OutTexCoordMask;            \n"
"               void main(void)                                                   \n"
"               {                                                                 \n"
"                   vec4 color = texture2D(SourceTexture, OutTexCoordSource);     \n"
"                   vec4 maskColor = texture2D(MaskTexture, OutTexCoordSource);   \n"
"                   float onew = Opacity * maskColor.a;                           \n"
"                   gl_FragColor = vec4(color.b*onew, color.g*onew, color.r*onew, color.a* onew);      \n"
"               }                                                                 \n";

    unsigned program = loadProgram(context, LayerMaskShaderString, fragmentShaderString);
    if (!program)
        return nullptr;
    return adoptPtr(new LayerMaskShader(context, program));
}

LayerMaskShader::LayerMaskShader(GraphicsContext3D* context, unsigned program)
    : LayerShader(context, program)
{
    m_matrixLocation = m_context->getUniformLocation(program, "InMatrix");
    m_matrixSourceLocation = m_context->getUniformLocation(program, "InSourceMatrix");
    m_matrixMaskLocation = m_context->getUniformLocation(program, "InMaskMatrix");
    m_samplerLocation = m_context->getUniformLocation(program, "SourceTexture");
    m_samplerMaskLocation = m_context->getUniformLocation(program, "MaskTexture");
    m_alphaLocation = m_context->getUniformLocation(program, "Opacity");
}

void LayerMaskShader::setColor(const Color&)
{

}

void LayerMaskShader::setMatrix(float* matrix)
{
    m_context->uniformMatrix4fv(m_matrixLocation, false, matrix, 1);
}

void LayerMaskShader::setMaskMatrix(float* matrix)
{
    m_context->uniformMatrix4fv(m_matrixMaskLocation, false, matrix, 1);
}

void LayerMaskShader::setSampler(int sampler)
{
    m_context->uniform1i(m_samplerLocation, sampler);
}

void LayerMaskShader::setMaskSampler(int sampler)
{
    m_context->uniform1i(m_samplerMaskLocation, sampler);
}

void LayerMaskShader::setAlpha(float alpha)
{
    m_context->uniform1f(m_alphaLocation, alpha);
}

void LayerMaskShader::setMaskAlpha(float alpha)
{
    m_context->uniform1f(m_alphaLocation, alpha);
}

}

#endif
#endif

