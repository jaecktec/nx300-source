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

#include "LayerCanvasContents.h"

#include "CanvasRenderingContext2D.h"
#include "Image.h"
#include "ImageBuffer.h"
#include "LayerTextureManager.h"
#include "Logging.h"
#include "SharedBuffer.h"

#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
#include <cairo-gl.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

namespace WebCore {

PassRefPtr<LayerContents> LayerCanvasContents::create(EflLayer* owner)
{
    return adoptRef(new LayerCanvasContents(owner));
}

LayerCanvasContents::LayerCanvasContents(EflLayer* owner)
    : LayerContents(owner)
    , m_needToUpdateTexture(false)
    , m_useSubImageUpdate(false)
    , m_renderingContext(0)
    , m_cairoSurface(0)
#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
    , m_pixmapID(0)
#endif
{
}

LayerCanvasContents::~LayerCanvasContents()
{
}

void LayerCanvasContents::drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor)
{
    LOG(AcceleratedCompositing, "Layer[%p/%p/%p] LayerCanvasContents::%s()\n", m_owner->owner(), m_owner, this, __func__);

    if (m_needToUpdateTexture) {
        LOG(AcceleratedCompositing, "---> RETURN : not need to update the texture\n");
        return;
    }

    ImageBuffer* imageBuffer = 0;
    if (m_renderingContext && m_renderingContext->canvas())
        imageBuffer = m_renderingContext->canvas()->buffer();

    if (!imageBuffer) {
        LOG(AcceleratedCompositing, "---> RETURN : the image buffer from canvas[%p] is NULL\n", m_renderingContext->canvas());
        return;
    }

#if USE(CAIRO)
    m_cairoSurface = imageBuffer->getSurface();
    if (!m_cairoSurface) {
        LOG(AcceleratedCompositing, "---> RETURN : the cairo surface from image buffer is NULL\n");
        return;
    }
#endif
    m_updateRect = IntRect(0, 0, imageBuffer->size().width(), imageBuffer->size().height());

    if (m_updateRect.size() != m_textureSize)
        m_useSubImageUpdate = false;
    else
        m_useSubImageUpdate = true;

    m_needToUpdateTexture = true;

    LOG(AcceleratedCompositing, "---> layerSize: %.2f %.2f / dirtyRect: %.2f %.2f %.2f %.2f\n",
            contentRect.width(), contentRect.height(), dirtyRect.x(), dirtyRect.y(), dirtyRect.width(), dirtyRect.height());
}

void LayerCanvasContents::updateTexture(LayerTextureManager* manager)
{
    if (!m_needToUpdateTexture)
        return;

    LOG(AcceleratedCompositing, "Layer[%p/%p/%p] LayerCanvasContents::%s()\n", m_owner->owner(), m_owner, this, __func__);

    if (!m_useSubImageUpdate) {
        if (!manager->checkTextureSize(m_updateRect.size())) {
            failedToUpdateTexture("texture size error");
            return;
        }
    }

#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
    glFlush();
    uint pixmapID = m_renderingContext->canvas()->buffer()->getPixmapID();

    if (pixmapID != m_pixmapID) {
        cairo_surface_flush(m_renderingContext->canvas()->buffer()->getSurface());
        uint texID = manager->createTexture();
        manager->context()->enable(GraphicsContext3D::TEXTURE_2D);

        PFNEGLCREATEIMAGEKHRPROC eglCreateImageKHR = 0;
        PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES = 0;
        PFNEGLDESTROYIMAGEKHRPROC eglDestroyImageKHR = 0;

        EGLint image_attrib[] = { EGL_IMAGE_PRESERVED_KHR, EGL_TRUE, EGL_NONE };

        eglCreateImageKHR = (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");
        glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");
        eglDestroyImageKHR = (PFNEGLDESTROYIMAGEKHRPROC)eglGetProcAddress("eglDestroyImageKHR");

        EGLDisplay display = eglGetCurrentDisplay();

        m_pixmapID = pixmapID;

        EGLImageKHR eglImage = (EGLImageKHR)eglCreateImageKHR(display, EGL_NO_CONTEXT, EGL_NATIVE_PIXMAP_KHR, (EGLClientBuffer)(m_pixmapID), image_attrib);

        m_textureId = texID;
        LOG(AcceleratedCompositing, "---> Texture ID : %u\n", m_textureId);

        manager->context()->bindTexture(GraphicsContext3D::TEXTURE_2D, m_textureId);
        glEGLImageTargetTexture2DOES(GraphicsContext3D::TEXTURE_2D, (GLeglImageOES)eglImage);
        manager->context()->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_MIN_FILTER, GraphicsContext3D::LINEAR);
        manager->context()->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_MAG_FILTER, GraphicsContext3D::LINEAR);
        manager->context()->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_WRAP_S, GraphicsContext3D::CLAMP_TO_EDGE);
        manager->context()->texParameteri(GraphicsContext3D::TEXTURE_2D, GraphicsContext3D::TEXTURE_WRAP_T, GraphicsContext3D::CLAMP_TO_EDGE);
    }

    m_textureSize.setWidth(cairo_gl_surface_get_width(m_cairoSurface));
    m_textureSize.setHeight(cairo_gl_surface_get_height(m_cairoSurface));

    m_updateRect.setWidth(cairo_gl_surface_get_width(m_cairoSurface));
    m_updateRect.setHeight(cairo_gl_surface_get_height(m_cairoSurface));
#else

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
#endif

    LOG(AcceleratedCompositing, "---> textureSize: %d %d / updateRect: %d %d %d %d / sub-update: %s\n",
            m_textureSize.width(), m_textureSize.height(),
            m_updateRect.x(), m_updateRect.y(), m_updateRect.width(), m_updateRect.height(),
            (m_useSubImageUpdate?"true":"false"));

    m_readyToRender = true;
    m_needToUpdateTexture = false;

    m_updateRect = IntRect();
}

void LayerCanvasContents::setContext(const CanvasRenderingContext2D* context)
{
    if (!context)
        return;

    m_renderingContext = context;
}

void LayerCanvasContents::failedToUpdateTexture(const char* log)
{
    if (log)
        LOG(AcceleratedCompositing, "---> %s\n", log);

    m_readyToRender = false;
    m_needToUpdateTexture = false;
    m_updateRect = IntRect();
}

void LayerCanvasContents::saveImage(int frame, int tileIndex, const String& dir)
{
#if USE(CAIRO)
    if (m_needToUpdateTexture) {
        IntRect r = m_owner->screenRect();
        String fileName = dir + String::format("/%d_%p_%d_canvas_%d_%d_%d_%d.png", frame, m_owner, tileIndex, r.x(), r.y(), r.width(), r.height());
        cairo_surface_write_to_png(m_cairoSurface, fileName.utf8().data());
    }
#endif
}

} // namespace WebCore

#endif
#endif
