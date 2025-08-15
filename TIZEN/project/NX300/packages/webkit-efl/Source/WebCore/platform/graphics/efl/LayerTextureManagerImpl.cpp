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

#include "LayerTextureManagerImpl.h"

#include "GraphicsContext3D.h"

namespace WebCore {

PassOwnPtr<LayerTextureManager> LayerTextureManagerImpl::create(GraphicsContext3D* context)
{
    return adoptPtr(new LayerTextureManagerImpl(context));
}

LayerTextureManagerImpl::LayerTextureManagerImpl(GraphicsContext3D* context)
    : LayerTextureManager(context)
{
    m_bInitialized = LayerTextureManager::initialize();
}

LayerTextureManagerImpl::~LayerTextureManagerImpl()
{
    clearDeferredDelete();
}

unsigned LayerTextureManagerImpl::createTexture()
{
    unsigned textureId = m_context->createTexture();

    m_context->bindTexture(GraphicsContext3D::TEXTURE_2D, textureId);

    m_context->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_MIN_FILTER, GraphicsContext3D::LINEAR);
    m_context->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_MAG_FILTER, GraphicsContext3D::LINEAR);

    m_context->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_WRAP_S, GraphicsContext3D::CLAMP_TO_EDGE);
    m_context->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_WRAP_T, GraphicsContext3D::CLAMP_TO_EDGE);

    return textureId;
}

#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
unsigned LayerTextureManagerImpl::createTextureWithVideoBufferClient(VideoBufferClient* videoBufferClient)
{
    unsigned textureId = createTexture();
    m_mappedClients.add(textureId, videoBufferClient);
    return textureId;
}
#endif

void LayerTextureManagerImpl::deleteTexture(unsigned id, bool deferredDelete)
{
    if (!id)
        return;

    if (deferredDelete)
        m_deferredDelete.append(id);
    else {
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
        mappedClients::iterator it = m_mappedClients.find(id);
        if (it != m_mappedClients.end() && it->second) {
            (it->second)->releaseBuffer();
            m_mappedClients.remove(it);
        }
#endif
        m_context->deleteTexture(id);
    }
}

void LayerTextureManagerImpl::clearDeferredDelete()
{
    if (m_deferredDelete.isEmpty())
        return;

    for (size_t i = 0; i < m_deferredDelete.size(); ++i) {
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
        mappedClients::iterator it = m_mappedClients.find(i);
        if (it != m_mappedClients.end() && it->second) {
            (it->second)->releaseBuffer();
            m_mappedClients.remove(it);
        }
#endif
        m_context->deleteTexture(m_deferredDelete[i]);
    }

    m_deferredDelete.clear();
}

void LayerTextureManagerImpl::updateTexture(unsigned id, const IntSize& textureSize, unsigned pixelFormat, const void* pixels)
{
    ASSERT(checkTextureSize(textureSize));

    m_context->bindTexture(GraphicsContext3D::TEXTURE_2D, id);

    m_context->texImage2D(GraphicsContext3D::TEXTURE_2D, 0,
                          pixelFormat,
                          textureSize.width(), textureSize.height(), 0,
                          pixelFormat,
                          GraphicsContext3D::UNSIGNED_BYTE,
                          pixels);
}

void LayerTextureManagerImpl::updateTexture(unsigned id, const IntRect& updateRect, unsigned pixelFormat, const void* pixels)
{
    m_context->bindTexture(GraphicsContext3D::TEXTURE_2D, id);

    m_context->texSubImage2D(GraphicsContext3D::TEXTURE_2D, 0,
                             updateRect.x(), updateRect.y(),
                             updateRect.width(), updateRect.height(),
                             pixelFormat,
                             GraphicsContext3D::UNSIGNED_BYTE,
                             pixels);
}

void LayerTextureManagerImpl::useTexture(unsigned id)
{
    if (id) {
        m_context->activeTexture(GraphicsContext3D::TEXTURE0);
        m_context->bindTexture(GraphicsContext3D::TEXTURE_2D, id);
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
        mappedClients::iterator it = m_mappedClients.find(id);
        if (it == m_mappedClients.end())
            return;
        if (!it->second)
            return;
        (it->second)->render();
#endif
    }
}

void LayerTextureManagerImpl::useMaskTexture(unsigned id)
{
    if (id) {
        m_context->activeTexture(GraphicsContext3D::TEXTURE1);
        m_context->bindTexture(GraphicsContext3D::TEXTURE_2D, id);
    }
}
} // namespace WebCore

#endif
#endif
