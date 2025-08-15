/*
    Copyright (C) 2011-2012 Samsung Electronics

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

#include "LayerHTMLContents.h"

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
#include "CairoUtilities.h"
#endif
#include "GraphicsContext.h"
#include "GraphicsContext3D.h"
#include "LayerTextureManager.h"
#include "Logging.h"
#include "RefPtrCairo.h"

namespace WebCore {

PassRefPtr<LayerContents> LayerHTMLContents::create(EflLayer* owner)
{
    return adoptRef(new LayerHTMLContents(owner));
}

LayerHTMLContents::LayerHTMLContents(EflLayer* owner)
    : LayerContents(owner)
    , m_cairoSurface(0)
    , m_texSizeChanged(false)
    , m_needToUpdateTexture(false)
    , m_contentPixels(0)
{
}

LayerHTMLContents::~LayerHTMLContents()
{
}

void LayerHTMLContents::drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor)
{
    if (m_needToUpdateTexture)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p] LayerHTMLContents::%s()\n", m_owner->owner(), m_owner, __func__);
    LOG(AcceleratedCompositing, "---> content rect: %.2f %.2f %.2f %.2f | dirty rect: %.2f %.2f %.2f %.2f\n",
            contentRect.x(), contentRect.y(), contentRect.width(), contentRect.height(),
            dirtyRect.x(), dirtyRect.y(), dirtyRect.width(), dirtyRect.height());


    FloatRect scaledContentRect = contentRect;
    scaledContentRect.scale(zoomFactor);

    calculateTextureSize(scaledContentRect);

    calculateDrawRect(dirtyRect, zoomFactor);

    m_texRect = m_scaledDrawRect;
    m_texRect.move(-clampToInteger(floorf(scaledContentRect.x()+0.5)), -clampToInteger(floorf(scaledContentRect.y()+0.5)));

    LOG(AcceleratedCompositing, "---> texture size: %d %d | texture update rect: %d %d %d %d\n",
            m_textureSize.width(), m_textureSize.height(),
            m_texRect.x(), m_texRect.y(), m_texRect.width(), m_texRect.height());

    if (!createCairoSurface())
        return;

    RefPtr<cairo_t> cairoContext = adoptRef(createCairoContext());
    if (!cairoContext) {
        destroyCairoSurface();
        return;
    }

    GraphicsContext gc(cairoContext.get());
    gc.translate(-m_scaledDrawRect.x(), -m_scaledDrawRect.y());
    gc.scale(FloatSize(zoomFactor, zoomFactor));

    gc.save();
    m_owner->paintGraphicsLayerContents(gc, enclosingIntRect(dirtyRect));
    gc.restore();

    m_contentPixels = cairo_image_surface_get_data(m_cairoSurface);
    if (!m_contentPixels) {
        LOG(AcceleratedCompositing, "---> RETURN : failed to get pixels from cairo_surface_t\n");
        destroyCairoSurface();
        return;
    }

    m_needToUpdateTexture = true;
}

void LayerHTMLContents::updateTexture(LayerTextureManager* manager)
{
    if (!m_needToUpdateTexture)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p/%p] LayerHTMLContents::%s() m_texSizeChanged = %d \n", m_owner->owner(), m_owner, this, __func__, m_texSizeChanged);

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
        LOG(AcceleratedCompositing, "createTexture ---> texture ID: %u\n", m_textureId);
    }

    if (m_texSizeChanged)
        manager->updateTexture(m_textureId, m_textureSize, GraphicsContext3D::RGBA, m_contentPixels);
    else
        manager->updateTexture(m_textureId, m_texRect, GraphicsContext3D::RGBA, m_contentPixels);

    m_needToUpdateTexture = false;
    m_readyToRender = true;

    destroyCairoSurface();
}

void LayerHTMLContents::calculateTextureSize(const FloatRect& scaledContentRect)
{
    IntSize requiredTexSize;
    requiredTexSize.setWidth(clampToInteger(floorf(scaledContentRect.width()+0.5)));
    requiredTexSize.setHeight(clampToInteger(floorf(scaledContentRect.height()+0.5)));

    if (requiredTexSize == m_textureSize)
        m_texSizeChanged = false;
    else {
        m_texSizeChanged = true;
        m_textureSize = requiredTexSize;
    }
}

void LayerHTMLContents::calculateDrawRect(const FloatRect& dirtyRect, float zoomFactor)
{
    FloatRect scaledDrawRect = dirtyRect;
    scaledDrawRect.scale(zoomFactor);

    m_scaledDrawRect.setX(clampToInteger(floorf(scaledDrawRect.x()+0.5)));
    m_scaledDrawRect.setY(clampToInteger(floorf(scaledDrawRect.y()+0.5)));
    m_scaledDrawRect.setWidth(clampToInteger(floorf(scaledDrawRect.width()+0.5)));
    m_scaledDrawRect.setHeight(clampToInteger(floorf(scaledDrawRect.height()+0.5)));
}

bool LayerHTMLContents::createCairoSurface()
{
    m_cairoSurface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, m_scaledDrawRect.width(), m_scaledDrawRect.height());
    cairo_status_t cairoStatus = cairo_surface_status(m_cairoSurface);

    if (cairoStatus != CAIRO_STATUS_SUCCESS) {
        LOG(AcceleratedCompositing, "---> RETURN : failed to create cairo_surface_t\n");
        m_cairoSurface = 0;
        return false;
    }
    return true;
}

void LayerHTMLContents::destroyCairoSurface()
{
    if (m_cairoSurface) {
        cairo_surface_destroy(m_cairoSurface);
        m_cairoSurface = 0;
    }
}

cairo_t* LayerHTMLContents::createCairoContext()
{
    cairo_t* cairoContext = cairo_create(m_cairoSurface);
    cairo_status_t cairoStatus = cairo_status(cairoContext);

    if (cairoStatus != CAIRO_STATUS_SUCCESS) {
        LOG(AcceleratedCompositing, "---> RETURN : failed to create cairo_t\n");
        return 0;
    }
    return cairoContext;
}

void LayerHTMLContents::saveImage(int frame, int tileIndex, const String& dir)
{
    if (m_needToUpdateTexture) {
        IntRect r = m_owner->screenRect();
        String fileName = dir + String::format("/%d_%p_%d_html_%d_%d_%d_%d.png", frame, m_owner, tileIndex, r.x(), r.y(), r.width(), r.height());
        cairo_surface_write_to_png(m_cairoSurface, fileName.utf8().data());
    }
}

} // namespace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
