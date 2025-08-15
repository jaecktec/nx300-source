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

#include "LayerShaderManager.h"

#include "GraphicsContext3D.h"
#include "LayerBorderShader.h"
#include "LayerCanvasShader.h"
#include "LayerTexShader.h"
#include "LayerMaskShader.h"
#include "LayerVideoShader.h"

namespace WebCore {

PassOwnPtr<LayerShaderManager> LayerShaderManager::create(GraphicsContext3D* context)
{
    return adoptPtr(new LayerShaderManager(context));
}

LayerShaderManager::LayerShaderManager(GraphicsContext3D* context)
    : LayerManager(context)
    , m_usedShader(0)
    , m_useMaskLayer(0)
{
    m_bInitialized = initialize();
}

LayerShaderManager::~LayerShaderManager()
{
    release();
}

bool LayerShaderManager::initialize()
{
    m_texShader = LayerTexShader::create(m_context.get());
    m_maskShader = LayerMaskShader::create(m_context.get());
    m_videoShader = LayerVideoShader::create(m_context.get());
    m_canvasShader = LayerCanvasShader::create(m_context.get());
    m_borderShader = LayerBorderShader::create(m_context.get());

    if (!m_texShader || !m_maskShader || !m_videoShader || !m_canvasShader || !m_borderShader)
        return false;

    return true;
}

void LayerShaderManager::release()
{
    m_usedShader = 0;
    m_texShader.clear();
    m_videoShader.clear();
    m_canvasShader.clear();
    m_borderShader.clear();
}

void LayerShaderManager::use(int type)
{
    m_currentLayerType = type;
    m_useMaskLayer = 0;

    LayerShader* requiredShader = m_usedShader;
    switch (type) {
    case EflLayer::HTMLContentsType:
    case EflLayer::ImageContentsType:
    case EflLayer::PluginContentsType:
        requiredShader = m_texShader.get();
        break;
    case EflLayer::VideoContentsType:
        requiredShader = m_videoShader.get();
        break;
    case EflLayer::WebGLContentsType:
        requiredShader = m_canvasShader.get();
        break;
    case EflLayer::CanvasContentsType:
#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
        requiredShader = m_canvasShader.get();
#else
        requiredShader = m_texShader.get();
#endif
        break;
    case DebugBordersType:
        requiredShader = m_borderShader.get();
        break;
    default:
        return;
    }

    if (requiredShader == m_usedShader)
        return;

    requiredShader->use();
    m_usedShader = requiredShader;
}

void LayerShaderManager::useMaskShader()
{
    if (m_maskShader) {
        m_maskShader->use();
        m_useMaskLayer = 1;
        m_usedShader = 0;
    }
}

void LayerShaderManager::setMatrix(float* matrix)
{
    if (m_maskShader && m_useMaskLayer) {
        m_maskShader->setMatrix(matrix);
        return;
    }

    if (m_usedShader)
        m_usedShader->setMatrix(matrix);
}

void LayerShaderManager::setSampler(int sampler)
{
    if (m_maskShader && m_useMaskLayer) {
        m_maskShader->setSampler(sampler);
        return;
    }

    if (m_usedShader)
        m_usedShader->setSampler(sampler);
}

void LayerShaderManager::setAlpha(float alpha)
{
    if (m_maskShader && m_useMaskLayer) {
        m_maskShader->setAlpha(alpha);
        return;
    }

    if (m_usedShader)
        m_usedShader->setAlpha(alpha);
}

void LayerShaderManager::setMaskMatrix(float* matrix)
{
    if (m_maskShader) {
        // Reverse image vertically.
        // We get WebGL reverse texture image. The reason is not found yet.
        if (m_currentLayerType == EflLayer::WebGLContentsType)
            matrix[5] *= -1;

        m_maskShader->setMaskMatrix(matrix);
    }
}

void LayerShaderManager::setMaskSampler(int sampler)
{
    if (m_maskShader)
        m_maskShader->setMaskSampler(sampler);
}

void LayerShaderManager::setMaskAlpha(float alpha)
{
    if (m_maskShader)
        m_maskShader->setAlpha(alpha);
}

void LayerShaderManager::setColor(const Color& color)
{
    if (m_maskShader && m_useMaskLayer) {
        m_maskShader->setColor(color);
        return;
    }

    if (m_usedShader)
        m_usedShader->setColor(color);
}

} // namespace WebCore

#endif
#endif
