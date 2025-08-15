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

#include "LayerTextureManagerSEC.h"

#include "GraphicsContext3D.h"
#include "Logging.h"

namespace WebCore {

PassOwnPtr<LayerTextureManager> LayerTextureManagerSEC::create(GraphicsContext3D* context)
{
    return adoptPtr(new LayerTextureManagerSEC(context));
}

LayerTextureManagerSEC::LayerTextureManagerSEC(GraphicsContext3D* context)
    : LayerTextureManager(context)
    , m_extensions(0)
{
    m_bInitialized = initialize();
}

LayerTextureManagerSEC::~LayerTextureManagerSEC()
{
    clearDeferredDelete();
}

bool LayerTextureManagerSEC::initialize()
{
    if (!LayerTextureManager::initialize())
        return false;

    m_extensions = static_cast<Extensions3DEfl*>(m_context->getExtensions());
    if (!m_extensions)
        return false;

    if (!m_extensions->supports("EGL_KHR_image")
        || !m_extensions->supports("EGL_SEC_image_map")
        || !m_extensions->supports("GL_OES_EGL_image"))
        return false;

    LOG(AcceleratedCompositing, "LayerTextureManagerSEC::initialize() - extensions are supported!\n");
    return true;
}

unsigned LayerTextureManagerSEC::createTexture()
{
    unsigned textureId = m_context->createTexture();

    m_context->bindTexture(GraphicsContext3D::TEXTURE_2D, textureId);

    m_context->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_MIN_FILTER, GraphicsContext3D::LINEAR);
    m_context->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_MAG_FILTER, GraphicsContext3D::LINEAR);

    m_context->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_WRAP_S, GraphicsContext3D::CLAMP_TO_EDGE);
    m_context->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_WRAP_T, GraphicsContext3D::CLAMP_TO_EDGE);

    m_mappedEGLImages.add(textureId, 0);
    return textureId;
}

void LayerTextureManagerSEC::deleteTexture(unsigned id, bool deferredDelete)
{
    EGLImageMapIterator it = m_mappedEGLImages.find(id);
    if (it == m_mappedEGLImages.end()) {
        LOG(AcceleratedCompositing, "LayerTextureManagerSEC::%s() - cannot find %u texture ID\n", __func__, id);
        return;
    }

    if (deferredDelete)
        m_deferredDelete.append(id);
    else {
        if (it->second)
            m_extensions->destroyEGLImage(it->second);

        m_context->deleteTexture(id);

        m_mappedEGLImages.remove(it);
    }
}

void LayerTextureManagerSEC::clearDeferredDelete()
{
    if (m_deferredDelete.isEmpty())
        return;

    for (size_t i = 0; i < m_deferredDelete.size(); ++i) {
        EGLImageKHR eglImage = findEGLImage(m_deferredDelete[i]);
        if (!eglImage)
            continue;

        m_extensions->destroyEGLImage(eglImage);
        m_context->deleteTexture(m_deferredDelete[i]);
    }

    m_deferredDelete.clear();
}

void LayerTextureManagerSEC::updateTexture(unsigned id, const IntSize& textureSize, unsigned pixelFormat, const void* pixels)
{
    ASSERT(pixels);

    int bytes = bytesPerPixel(pixelFormat);
    if (bytes < 0) {
        LOG(AcceleratedCompositing, "LayerTextureManagerSEC::%s() - pixel format %u error\n", __func__, pixelFormat);
        return;
    }

    EGLImageMapIterator it = m_mappedEGLImages.find(id);
    if (it == m_mappedEGLImages.end()) {
        LOG(AcceleratedCompositing, "LayerTextureManagerSEC::%s() - cannot find %u texture ID\n", __func__, id);
        return;
    }

    if (it->second)
        m_extensions->destroyEGLImage(it->second);

    EGLImageKHR eglImage = m_extensions->createEGLImage(textureSize.width(), textureSize.height());
    it->second = eglImage;

    IntRect updateRect(0, 0, textureSize.width(), textureSize.height());
    updateEGLImage(eglImage, updateRect, bytes, pixels);
}

void LayerTextureManagerSEC::updateTexture(unsigned id, const IntRect& updateRect, unsigned pixelFormat, const void* pixels)
{
    ASSERT(pixels);

    int bytes = bytesPerPixel(pixelFormat);
    if (bytes < 0) {
        LOG(AcceleratedCompositing, "LayerTextureManagerSEC::%s() - pixel format %u error\n", __func__, pixelFormat);
        return;
    }

    EGLImageKHR eglImage = findEGLImage(id);;
    if (!eglImage)
        return;

    updateEGLImage(eglImage, updateRect, bytes, pixels);
}

void LayerTextureManagerSEC::useTexture(unsigned id)
{
    EGLImageKHR eglImage = findEGLImage(id);
    if (!eglImage)
        return;

    m_context->activeTexture(GraphicsContext3D::TEXTURE0);
    m_context->bindTexture(GraphicsContext3D::TEXTURE_2D, id);
    m_extensions->EGLImageTargetTexture2D(GraphicsContext3D::TEXTURE_2D, static_cast<GLeglImageOES>(eglImage));
}

void LayerTextureManagerSEC::updateEGLImage(EGLImageKHR eglImage, const IntRect& updateRect, int bytesPerPixel, const void* pixels)
{
    int eglImageStride = m_extensions->getEGLImageAttrib(eglImage, Extensions3DEfl::EGLMapGLTextureStrideInBytesSEC);
    int eglImageWidth = eglImageStride / bytesPerPixel;
    int eglImageHeight = m_extensions->getEGLImageAttrib(eglImage, Extensions3DEfl::EGLMapGLTextureHeightSEC);

    LOG(AcceleratedCompositing, "LayerTextureManagerSEC::%s() - updateRect: %d %d %d %d", __func__, updateRect.x(), updateRect.y(), updateRect.width(), updateRect.height());
    LOG(AcceleratedCompositing, "--> eglImage width: %d height: %d\n", eglImageWidth, eglImageHeight);

    void* ptr = m_extensions->mapEGLImage(eglImage);
    if (!ptr) {
        LOG(AcceleratedCompositing, "LayerTextureManagerSEC::%s() - mapEGLImage failed\n", __func__);
        return;
    }

    copyPixels(ptr, pixels, bytesPerPixel, updateRect.x(), updateRect.y(), updateRect.width(), updateRect.height(), eglImageWidth, eglImageHeight);

    if (!m_extensions->unmapEGLImage(eglImage))
        LOG(AcceleratedCompositing,"LayerTextureManagerSEC::%s() - unmapEGLImage failed\n", __func__);
}

void LayerTextureManagerSEC::copyPixels(void* dst, const void* src, int pixelBytes, int offsetX, int offsetY, int srcWidth, int srcHeight, int dstWidth, int dstHeight)
{
    if (!offsetX && !offsetY && srcWidth == dstWidth && srcHeight == dstHeight) {
        memcpy(dst, src, dstWidth * dstHeight * pixelBytes);
        return;
    }

    int dstStride = dstWidth * pixelBytes;
    int srcStride = srcWidth * pixelBytes;

    unsigned char* ptr = (unsigned char*)dst + (offsetY * dstStride) + (offsetX * pixelBytes);

    for (int i = 0; i < srcHeight; ++i)
        memcpy(ptr + (i * dstStride), (unsigned char*)src + (i * srcStride), srcStride);
}

EGLImageKHR LayerTextureManagerSEC::findEGLImage(unsigned id)
{
    EGLImageMapIterator it = m_mappedEGLImages.find(id);
    if (it == m_mappedEGLImages.end()) {
        LOG(AcceleratedCompositing, "LayerTextureManagerSEC::%s() - cannot find %u texture ID\n", __func__, id);
        return 0;
    }
    return it->second;
}

int LayerTextureManagerSEC::bytesPerPixel(unsigned pixelFormat)
{
    int bytesPerPixel = 0;
    switch (pixelFormat) {
    case GraphicsContext3D::RGBA:
        bytesPerPixel = 4;
        break;
    case GraphicsContext3D::RGB:
        bytesPerPixel = 3;
        break;
    default:
        LOG(AcceleratedCompositing, "LayerTextureManagerSEC::%s() - Unknown Pixel Format %u\n", __func__, pixelFormat);
        bytesPerPixel = -1;
        break;
    }

    return bytesPerPixel;
}

} // namespace WebCore

#endif
