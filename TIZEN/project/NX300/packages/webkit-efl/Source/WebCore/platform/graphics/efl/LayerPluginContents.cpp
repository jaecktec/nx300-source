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

#include "LayerPluginContents.h"

#include "PluginView.h"
#include "Image.h"
#include "ImageBuffer.h"
#include "LayerTextureManager.h"
#include "Logging.h"
#include "SharedBuffer.h"

#include "GraphicsContext.h"
#include "GraphicsContext3D.h"

namespace WebCore {

PassRefPtr<LayerContents> LayerPluginContents::create(EflLayer* owner)
{
    return adoptRef(new LayerPluginContents(owner));
}

LayerPluginContents::LayerPluginContents(EflLayer* owner)
    : LayerContents(owner)
    , m_needToUpdateTexture(false)
    , m_useSubImageUpdate(false)
    , m_pluginView(0)
    , m_cairoSurface(0)
{
}

LayerPluginContents::~LayerPluginContents()
{
}

void LayerPluginContents::drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p/%p] LayerPluginContents::%s()\n", m_owner->owner(), m_owner, this, __func__);

    if (m_needToUpdateTexture) {
        LOG(AcceleratedCompositing, "---> RETURN : not need to update the texture\n");
        return;
    }

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING_PLUGIN_LAYER_EFL)
    ImageBuffer* imageBuffer = 0;
    if (m_pluginView)
        imageBuffer = m_pluginView->buffer();

    if (!imageBuffer) {
        LOG(AcceleratedCompositing, "---> RETURN : the image buffer from plugin[%p] is NULL\n", m_pluginView);
        return;
    }

#if USE(CAIRO)
    m_cairoSurface = imageBuffer->getSurface();
    if (!m_cairoSurface) {
        LOG(AcceleratedCompositing, "---> RETURN : the cairo surface from image buffer is NULL\n");
        return;
    }

    m_updateRect = IntRect(0, 0, imageBuffer->size().width(), imageBuffer->size().height());

    cairo_t *cairoContext = imageBuffer->context()->platformContext()->cr();
    GraphicsContext graphicsContext(cairoContext);

    m_owner->paintGraphicsLayerContents(graphicsContext, m_updateRect);
#endif
#endif

    if (m_updateRect.size() != m_textureSize)
        m_useSubImageUpdate = false;
    else
        m_useSubImageUpdate = true;

    m_needToUpdateTexture = true;

    LOG(AcceleratedCompositing, "---> layerSize: %.2f %.2f / dirtyRect: %.2f %.2f %.2f %.2f\n",
            contentRect.width(), contentRect.height(), dirtyRect.x(), dirtyRect.y(), dirtyRect.width(), dirtyRect.height());
}

void LayerPluginContents::updateTexture(LayerTextureManager* manager)
{
    if (!m_needToUpdateTexture)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p/%p] LayerPluginContents::%s()\n", m_owner->owner(), m_owner, this, __func__);

    if (!m_useSubImageUpdate) {
        if (!manager->checkTextureSize(m_updateRect.size())) {
            failedToUpdateTexture("texture size error");
            return;
        }
    }

    const void* pixels = 0;
#if USE(CAIRO)
    pixels = cairo_image_surface_get_data(m_cairoSurface);
#else
#error "Need to implement for your platform."
#endif

    if (!pixels) {
        failedToUpdateTexture("pixels from cairo_surface is NULL");
        return;
    }

    if (!m_textureId){
        m_textureId = manager->createTexture();
        LOG(AcceleratedCompositing, "---> Texture ID: %u\n", m_textureId);
        m_useSubImageUpdate = false;
    }

    if (m_useSubImageUpdate)
        manager->updateTexture(m_textureId, m_updateRect, GraphicsContext3D::RGBA, pixels);
    else {
        manager->updateTexture(m_textureId, m_updateRect.size(), GraphicsContext3D::RGBA, pixels);
        m_textureSize = m_updateRect.size();
    }

    LOG(AcceleratedCompositing, "---> textureSize: %d %d / updateRect: %d %d %d %d / sub-update: %s\n",
            m_textureSize.width(), m_textureSize.height(),
            m_updateRect.x(), m_updateRect.y(), m_updateRect.width(), m_updateRect.height(),
            (m_useSubImageUpdate?"true":"false"));

    m_readyToRender = true;
    m_needToUpdateTexture = false;

    m_updateRect = IntRect();
}

void LayerPluginContents::setPluginView(PluginView* PluginView)
{
    if (!PluginView)
        return;

    m_pluginView = PluginView;
}

void LayerPluginContents::failedToUpdateTexture(const char* log)
{
    if (log)
        LOG(AcceleratedCompositing, "---> %s\n", log);

    m_readyToRender = false;
    m_needToUpdateTexture = false;
    m_updateRect = IntRect();
}

void LayerPluginContents::saveImage(int frame, int tileIndex, const String& dir)
{
#if USE(CAIRO)
    if (m_needToUpdateTexture) {
        IntRect r = m_owner->screenRect();
        String fileName = dir + String::format("/%d_%p_%d_plugin_%d_%d_%d_%d.png", frame, m_owner, tileIndex, r.x(), r.y(), r.width(), r.height());
        cairo_surface_write_to_png(m_cairoSurface, fileName.utf8().data());
    }
#endif
}

} // namespace WebCore

#endif
#endif
