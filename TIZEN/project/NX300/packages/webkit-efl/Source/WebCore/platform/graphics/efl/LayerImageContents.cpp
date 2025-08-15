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

#include "LayerImageContents.h"

#include "GraphicsContext3D.h"
#include "Image.h"
#include "LayerTextureManager.h"
#include "Logging.h"

namespace WebCore {

PassRefPtr<LayerContents> LayerImageContents::create(EflLayer* owner)
{
    return adoptRef(new LayerImageContents(owner));
}

LayerImageContents::LayerImageContents(EflLayer* owner)
    : LayerContents(owner)
    , m_image(0)
    , m_currentFrame(0)
    , m_texSizeChanged(false)
    , m_needToUpdateTexture(false)
    , m_contentPixels(0)
#if USE(CAIRO)
    , m_cairoSurface(0)
#endif
{
}

LayerImageContents::~LayerImageContents()
{
}

void LayerImageContents::drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p/%p] LayerImageContents::%s()\n", m_owner->owner(), m_owner, this, __func__);
    LOG(AcceleratedCompositing, "---> layerSize: %.1f %.1f / dirtyRect: %.1f %.1f %.1f %.1f / zoomFactor: %.3f\n",
            contentRect.width(), contentRect.height(), dirtyRect.x(), dirtyRect.y(), dirtyRect.width(), dirtyRect.height(), zoomFactor);

    if (m_needToUpdateTexture) {
        LOG(AcceleratedCompositing, "===> ASSERT\n");
        return;
    }

    m_currentFrame = m_image->nativeImageForCurrentFrame();

    int width = 0, height = 0;
#if USE(CAIRO)
    m_cairoSurface = static_cast<cairo_surface_t*>(m_currentFrame);

    cairo_status_t cairoStatus = cairo_surface_status(m_cairoSurface);
    if (cairoStatus != CAIRO_STATUS_SUCCESS) {
        LOG(AcceleratedCompositing, "---> RETURN : failed to get cairo_surface_t\n");
        return;
    }

    width = cairo_image_surface_get_width(m_cairoSurface);
    height = cairo_image_surface_get_height(m_cairoSurface);

    m_contentPixels = cairo_image_surface_get_data(m_cairoSurface);
    if (!m_contentPixels) {
        LOG(AcceleratedCompositing, "---> RETURN : failed to get pixels from cairo_surface_t\n");
        return;
    }
#endif

    IntSize imageSize(width, height);
    calculateTexSize(imageSize);

    m_needToUpdateTexture = true;
}

void LayerImageContents::updateTexture(LayerTextureManager* manager)
{
    if (!m_needToUpdateTexture)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p/%p] LayerImageContents::%s()\n", m_owner->owner(), m_owner, this, __func__);

    if (m_texSizeChanged) {
        if (!manager->checkTextureSize(m_textureSize)) {
            LOG(AcceleratedCompositing, "---> RETURN : texture size error - w: %d h: %d\n", m_textureSize.width(), m_textureSize.height());
            m_needToUpdateTexture = false;
            m_readyToRender = false;
            return;
        }
    }

    if (!m_textureId) {
        m_textureId = manager->createTexture();
        LOG(AcceleratedCompositing, "---> texture ID: %u\n", m_textureId);
    }

    if (m_texSizeChanged)
        manager->updateTexture(m_textureId, m_textureSize, GraphicsContext3D::RGBA, m_contentPixels);
    else {
        IntRect textureRect(0, 0, m_textureSize.width(), m_textureSize.height());
        manager->updateTexture(m_textureId, textureRect, GraphicsContext3D::RGBA, m_contentPixels);
    }

    m_needToUpdateTexture = false;
    m_readyToRender = true;
}

void LayerImageContents::setImage(Image* image)
{
    if (image == m_image)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p/%p] LayerImageContents::%s() - image: %p -> %p\n", m_owner->owner(), m_owner, this, __func__, m_image, image);
    LOG(AcceleratedCompositing, "---> image: %p -> %p / current frame: %p -> %p\n", m_image, image, m_currentFrame, image->nativeImageForCurrentFrame());

    m_image = image;
    m_owner->setNeedsDisplayInRect(FloatRect(FloatPoint(), m_image->size()));
}

void LayerImageContents::calculateTexSize(const IntSize& imageSize)
{
    if (imageSize == m_textureSize)
        m_texSizeChanged = false;
    else {
        m_texSizeChanged = true;
        m_textureSize = imageSize;
    }
}

void LayerImageContents::saveImage(int frame, int tileIndex, const String& dir)
{
#if USE(CAIRO)
    if (m_needToUpdateTexture) {
        IntRect r = m_owner->screenRect();
        String fileName = dir + String::format("/%d_%p_%d_image_%d_%d_%d_%d.png", frame, m_owner, tileIndex, r.x(), r.y(), r.width(), r.height());
        cairo_surface_write_to_png(m_cairoSurface, fileName.utf8().data());
    }
#endif
}

} // namespace WebCore

#endif // USE(ACCELERATED_COMPOSITING)
#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
