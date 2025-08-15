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
#if USE(ACCELERATED_COMPOSITING) && ENABLE(WEBGL)

#include "CanvasRenderingContext.h" // Moved here due to build break in WebKit2

#include "GraphicsContext3DOffscreen.h"
#if !USE(TIZEN_TEXTURE_MAPPER)
#include "EflLayer.h"
#endif

#include "BitmapImage.h"
#include "HostWindow.h"
#include "HTMLCanvasElement.h"
#include "ImageBuffer.h"
#include "ImageData.h"
#include "NotImplemented.h"

#if USE(TIZEN_TEXTURE_MAPPER) && !ENABLE(TIZEN_WEBKIT2)
#include "TextureMapperEvasGL.h"
#endif

#include <wtf/text/CString.h>
#ifndef GLchar
#define GLchar char
#endif

namespace WebCore {

PassOwnPtr<GraphicsContext3DOffscreen> GraphicsContext3DOffscreen::create(GraphicsContext3D::Attributes attrs, HostWindow* hostWindow)
{
    OwnPtr<GraphicsContext3DOffscreen> internal = adoptPtr(new GraphicsContext3DOffscreen(attrs));
    if (!internal->initialize(hostWindow))
        return nullptr;
    return internal.release();
}

GraphicsContext3DOffscreen::GraphicsContext3DOffscreen(GraphicsContext3D::Attributes attrs)
    : GraphicsContext3DInternal(attrs, GraphicsContext3D::RenderOffscreen)
    , m_acceleratedCompositingEnabled(0)
    , m_layerComposited(0)
    , m_boundTexture0(0)
    , m_boundFBO(0)
    , m_activeTexture(GraphicsContext3D::TEXTURE0)
    , m_compositorTexture(0)
    , m_depthBuffer(0)
    , m_stencilBuffer(0)
    , m_fbo(0)
    , m_internalColorFormat(0)
    , m_texture(0)
#if ENABLE(TIZEN_WEBKIT2)
    , m_currentPixmap(0)
    , m_maxPixmapSurfaces(3)
#endif
{
}

GraphicsContext3DOffscreen::~GraphicsContext3DOffscreen()
{
    makeContextCurrent();

#if !ENABLE(TIZEN_RENDER_WEBGL_SCENE_TO_COMPOSITING_TEXTURE_DIRECTLY)
    if (m_texture)
        GL_CMD(glDeleteTextures(1, &m_texture));
#endif
    if (m_compositorTexture)
        GL_CMD(glDeleteTextures(1, &m_compositorTexture));
    if (m_stencilBuffer)
        GL_CMD(glDeleteRenderbuffers(1, &m_stencilBuffer));
    if (m_depthBuffer)
        GL_CMD(glDeleteRenderbuffers(1, &m_depthBuffer));
    if (m_fbo)
        GL_CMD(glDeleteFramebuffers(1, &m_fbo));
#if ENABLE(TIZEN_WEBKIT2)
    m_pixmapSurfaces.clear();
#endif
#if USE(ACCELERATED_COMPOSITING) && !USE(TIZEN_TEXTURE_MAPPER)
    m_compositingLayer.clear();
#endif
}

#if USE(ACCELERATED_COMPOSITING)
PlatformLayer* GraphicsContext3DOffscreen::platformLayer() const
{
#if USE(TIZEN_TEXTURE_MAPPER)
    return const_cast<TextureMapperPlatformLayer*>(static_cast<const TextureMapperPlatformLayer*>(this));
#else
    return m_compositingLayer.get();
#endif
}
#endif

bool GraphicsContext3DOffscreen::initialize(HostWindow* hostWindow)
{
    if (!GraphicsContext3DInternal::initialize(hostWindow))
        return false;
#if ENABLE(TIZEN_WEBKIT2)
    RefPtr<PixmapSurfaceInfo> newSurface = new PixmapSurfaceInfo(IntSize(1, 1));
    m_pixmapSurfaces.add(newSurface->m_pixmap->id(), newSurface);
    m_currentPixmap = newSurface->m_pixmap.get();
    m_acceleratedCompositingEnabled = true;
#else
    m_acceleratedCompositingEnabled = ewk_view_setting_accelerated_compositing_enable_get(static_cast<Evas_Object*>(hostWindow->platformPageClient()));
#endif

    validateAttributes();
#if !ENABLE(TIZEN_WEBKIT2)
#if !ENABLE(TIZEN_RENDER_WEBGL_SCENE_TO_COMPOSITING_TEXTURE_DIRECTLY)
    GL_CMD(glGenTextures(1, &m_texture));
    GL_CMD(glBindTexture(GL_TEXTURE_2D, m_texture));
    GL_CMD(glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
    GL_CMD(glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
    GL_CMD(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
    GL_CMD(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
#endif

    GL_CMD(glGenTextures(1, &m_compositorTexture));
    GL_CMD(glBindTexture(GL_TEXTURE_2D, m_compositorTexture));
    GL_CMD(glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
    GL_CMD(glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
    GL_CMD(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
    GL_CMD(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));

    GL_CMD(glBindTexture(GL_TEXTURE_2D, 0));

    // Create buffers for the canvas FBO.
    GL_CMD(glGenFramebuffers(1, &m_fbo));

    GL_CMD(glBindFramebuffer(GL_FRAMEBUFFER, m_fbo));
    m_boundFBO = m_fbo;

    if (!m_attributes.antialias) {
        if (m_attributes.stencil)
            GL_CMD(glGenRenderbuffers(1, &m_stencilBuffer));
        if (m_attributes.depth)
            GL_CMD(glGenRenderbuffers(1, &m_depthBuffer));
    }
#endif
    GL_CMD(glClearColor(0.0, 0.0, 0.0, 0.0));

#if USE(ACCELERATED_COMPOSITING)
#if !USE(TIZEN_TEXTURE_MAPPER)
    m_compositingLayer = EflLayer::create(0);
#endif
#endif

    return true;
}

#if !ENABLE(TIZEN_WEBKIT2)
bool GraphicsContext3DOffscreen::createContext(Evas_Object* view)
{
    Evas_GL_Context* sharedContext = 0;
#if USE(ACCELERATED_COMPOSITING)
    // to share resources with accelerated compositing context
    GraphicsContext3D* compositingContext = ewk_view_accelerated_compositing_context_get(view);

    if (compositingContext)
        sharedContext = static_cast<Evas_GL_Context*>(compositingContext->platformGraphicsContext3D());
#endif
    m_context = evas_gl_context_create(m_evasGL, sharedContext);
    if (!m_context)
        return false;
    return true;
}

bool GraphicsContext3DOffscreen::createSurface(Evas_Object* view)
{
#if ENABLE(TIZEN_EVAS_GL_DIRECT_RENDERING)
    m_config = evas_gl_config_new();
    m_config->options_bits = EVAS_GL_OPTIONS_NONE;
    m_config->color_format = EVAS_GL_RGBA_8888;
    m_config->depth_bits = EVAS_GL_DEPTH_BIT_8;
    m_config->stencil_bits = EVAS_GL_STENCIL_NONE;

    m_surface = evas_gl_surface_create(m_evasGL, m_config, 1, 1);
#else
    Evas_GL_Config config = {
        EVAS_GL_RGBA_8,
        EVAS_GL_DEPTH_BIT_8,
        EVAS_GL_STENCIL_NONE
    };

    m_surface = evas_gl_surface_create(m_evasGL, &config, 1, 1);
#endif
    if (!m_surface)
        return false;
    return true;
}
#endif
#if ENABLE(TIZEN_WEBKIT2)
bool GraphicsContext3DOffscreen::makeContextCurrent() {
    if (!m_currentPixmap)
        return false;

    return m_currentPixmap->makeContextCurrent();
}
#endif

void GraphicsContext3DOffscreen::paintRenderingResultsToCanvas(CanvasRenderingContext* context, int width, int height)
{
    HTMLCanvasElement* canvas = context->canvas();
    ImageBuffer* imageBuffer = canvas->buffer();
    cairo_surface_t* surface = imageBuffer->getSurface();

    unsigned char* pixels = cairo_image_surface_get_data(surface);

    int totalBytes = 4 * width * height;

    readRenderingResults(pixels, totalBytes, width, height);

    cairo_surface_mark_dirty_rectangle(surface, 0, 0, width, height);
}

PassRefPtr<ImageData> GraphicsContext3DOffscreen::paintRenderingResultsToImageData(int width, int height)
{
    // Reading premultiplied alpha would involve unpremultiplying, which is
    // lossy
    if (m_attributes.premultipliedAlpha)
        return 0;

    RefPtr<ImageData> imageData = ImageData::create(IntSize(width, height));
    unsigned char* pixels = imageData->data()->data()->data();
    int totalBytes = 4 * width * height;

    readRenderingResults(pixels, totalBytes, width, height);

    // Convert to RGBA
    for (int i = 0; i < totalBytes; i += 4)
        std::swap(pixels[i], pixels[i + 2]);

    return imageData.release();
}

#if USE(TIZEN_TEXTURE_MAPPER)
#if ENABLE(TIZEN_WEBKIT2)
PassRefPtr<Image> GraphicsContext3DOffscreen::paintToImage()
{
    if (m_attributes.premultipliedAlpha) {
        // return 0;
    }

    int totalBytes = 4 * m_width * m_height;
    unsigned char* pixels = new unsigned char[totalBytes];
    readRenderingResults(pixels, totalBytes, m_width, m_height);

    cairo_surface_t* nativeImagePtr = cairo_image_surface_create_for_data(pixels, CAIRO_FORMAT_ARGB32, m_width, m_height, m_width*4);
    RefPtr<Image> image = BitmapImage::create(nativeImagePtr, 0);
    return image.release();
}

int GraphicsContext3DOffscreen::pixmapID() {
    if (!m_currentPixmap)
        return 0;
    return m_currentPixmap->id();
}

SharedPixmapEfl* GraphicsContext3DOffscreen::getFreePixmap()
{
    SharedPixmapEfl* newPixmap = 0;
    PixmapSurfaceMap::iterator end = m_pixmapSurfaces.end();
    for (PixmapSurfaceMap::iterator iter = m_pixmapSurfaces.begin(); iter != end; ++iter) {
        RefPtr<PixmapSurfaceInfo> surfaceInfo = iter->second;
        if (!surfaceInfo->m_used) {
            surfaceInfo->m_used = true;
            newPixmap = surfaceInfo->m_pixmap.get();
            break;
        }
    }
    if (!newPixmap) {
        if (m_pixmapSurfaces.size() < m_maxPixmapSurfaces) {
            RefPtr<PixmapSurfaceInfo> newSurface = new PixmapSurfaceInfo(IntSize(m_width, m_height));
            m_pixmapSurfaces.add(newSurface->m_pixmap->id(), newSurface);
            newSurface->m_used = true;
            newPixmap = newSurface->m_pixmap.get();
        }
    }

    return newPixmap;
}

bool GraphicsContext3DOffscreen::swapPixmaps()
{
    if (!m_currentPixmap) {
        m_currentPixmap = getFreePixmap();
        if (!m_currentPixmap)
            return false;
        return true;
    }
    if (m_layerComposited)
        return true;

    GL_CMD(glFlush());
    m_layerComposited = true;

    m_currentPixmap = getFreePixmap();
    if (!m_currentPixmap)
        return false;
    return true;
}

void GraphicsContext3DOffscreen::freePixmap(int id)
{
    m_pixmapSurfaces.get(id)->m_used = false;
    if (m_pixmapSurfaces.get(id)->m_size.width() != m_width || m_pixmapSurfaces.get(id)->m_size.height() != m_height)
        m_pixmapSurfaces.remove(id);
}
#endif

void GraphicsContext3DOffscreen::paintToTextureMapper(TextureMapper* textureMapper, const FloatRect& targetRect, const TransformationMatrix& matrix, float opacity, BitmapTexture* mask)
{
#if ENABLE(TIZEN_WEBKIT2)
    notImplemented();
#else
    if (m_attributes.preserveDrawingBuffer) {
        notImplemented();
        return;
    }

    TextureMapperEvasGL* texmapEvasGL = static_cast<TextureMapperEvasGL*>(textureMapper);
    texmapEvasGL->drawTexture(m_compositorTexture, !m_attributes.alpha, FloatSize(1, 1), targetRect, matrix, opacity, mask, true);
#endif
}
#endif

void GraphicsContext3DOffscreen::prepareTexture(int width, int height)
{
    if (m_layerComposited)
        return;
#if !ENABLE(TIZEN_RENDER_WEBGL_SCENE_TO_COMPOSITING_TEXTURE_DIRECTLY)
    // FIXME: See the below comment about preserveDrawingBuffer in GC3DOffscreen::reshape().
    bool needToRestoreFBO = false;
    makeContextCurrent();
    if (m_boundFBO != m_fbo) {
        needToRestoreFBO = true;
        GL_CMD(glBindFramebuffer(GL_FRAMEBUFFER, m_fbo));
    }
    GL_CMD(glActiveTexture(GL_TEXTURE0));
    GL_CMD(glBindTexture(GL_TEXTURE_2D, m_compositorTexture));
    GL_CMD(glCopyTexImage2D(GL_TEXTURE_2D, 0, m_internalColorFormat, 0, 0, width, height, 0));
    GL_CMD(glBindTexture(GL_TEXTURE_2D, m_boundTexture0));
    GL_CMD(glActiveTexture(m_activeTexture));
    if (needToRestoreFBO)
        GL_CMD(glBindFramebuffer(GL_FRAMEBUFFER, m_boundFBO));
    GL_CMD(glFinish());
#endif
    m_layerComposited = true;
}

void GraphicsContext3DOffscreen::readRenderingResults(unsigned char *pixels, int pixelsSize, int width, int height)
{
    int totalBytes = width * height * 4;
    if (pixelsSize < totalBytes)
        return;

    makeContextCurrent();

    bool mustRestoreFBO = false;
    if (m_attributes.antialias)
        notImplemented();
    else {
        if (m_boundFBO != m_fbo) {
            mustRestoreFBO = true;
            GL_CMD(glBindFramebuffer(GL_FRAMEBUFFER, m_fbo));
        }
    }

    GLint packAlignment = 4;
    bool mustRestorePackAlignment = false;
    GL_CMD(glGetIntegerv(GL_PACK_ALIGNMENT, &packAlignment));
    if (packAlignment > 4) {
        GL_CMD(glPixelStorei(GL_PACK_ALIGNMENT, 4));
        mustRestorePackAlignment = true;
    }

    GL_CMD(glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels));
    // Convert to BGRA
    for (int i = 0; i < totalBytes; i += 4)
        std::swap(pixels[i], pixels[i + 2]);

    if (mustRestorePackAlignment)
        GL_CMD(glPixelStorei(GL_PACK_ALIGNMENT, packAlignment));

    if (mustRestoreFBO)
        GL_CMD(glBindFramebuffer(GL_FRAMEBUFFER, m_boundFBO));
}

void GraphicsContext3DOffscreen::reshape(int width, int height)
{
    if (!platformGraphicsContext3D())
        return;

#if ENABLE(TIZEN_WEBKIT2)
    if (m_width == 0 || m_height == 0)
        m_pixmapSurfaces.clear();
    else {
        PixmapSurfaceMap::iterator end = m_pixmapSurfaces.end();
        for (PixmapSurfaceMap::iterator iter = m_pixmapSurfaces.begin(); iter != end; ++iter) {
            RefPtr<PixmapSurfaceInfo> surfaceInfo = iter->second;
            if (!surfaceInfo->m_used)
                m_pixmapSurfaces.remove(iter);
        }
    }

    m_width = width;
    m_height = height;

    RefPtr<PixmapSurfaceInfo> newSurface = new PixmapSurfaceInfo(IntSize(m_width, m_height));
    m_pixmapSurfaces.add(newSurface->m_pixmap->id(), newSurface);
    newSurface->m_used = true;
    m_currentPixmap = newSurface->m_pixmap.get();
#endif
    makeContextCurrent();

    GLuint colorFormat = 0;
    GLuint type = 0;
    if (m_attributes.alpha) {
        m_internalColorFormat = GL_RGBA;
        colorFormat = GL_RGBA;
        type = GL_UNSIGNED_BYTE;
    } else {
        m_internalColorFormat = GL_RGB;
        colorFormat = GL_RGB;
        type = GL_UNSIGNED_SHORT_5_6_5;
    }

    if (m_attributes.antialias)
        notImplemented();

#if !ENABLE(TIZEN_WEBKIT2)
    // resize regular FBO
    bool mustRestoreFBO = false;
    if (m_boundFBO != m_fbo) {
        mustRestoreFBO = true;
        GL_CMD(glBindFramebuffer(GL_FRAMEBUFFER, m_fbo));
    }

    // FIXME: Do we need to care for preserveDrawingBuffer here? I haven't found the case.
    // It seems we don't need to copy from m_texture to m_compositorTexture. It might be enough
    // that using m_compositorTexture only, then we might be able to improve a bit performance
    // since no texture copy is required.
    // But I don't have any confidence & evidence it'll make no problem, so let's keep
    // the legacy codes. If redering directly to compositorTexture causes an any issue,
    // then recover the case seperating preserveDrawingBuffer.
#if !ENABLE(TIZEN_RENDER_WEBGL_SCENE_TO_COMPOSITING_TEXTURE_DIRECTLY)
    GL_CMD(glBindTexture(GL_TEXTURE_2D, m_texture));
    GL_CMD(glTexImage2D(GL_TEXTURE_2D, 0, m_internalColorFormat, width, height, 0, colorFormat, type, 0));
    GL_CMD(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_texture, 0));
#endif
    GL_CMD(glBindTexture(GL_TEXTURE_2D, m_compositorTexture));
    GL_CMD(glTexImage2D(GL_TEXTURE_2D, 0, m_internalColorFormat, width, height, 0, colorFormat, type, 0));
#if ENABLE(TIZEN_RENDER_WEBGL_SCENE_TO_COMPOSITING_TEXTURE_DIRECTLY)
    GL_CMD(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_compositorTexture, 0));
#endif

    GL_CMD(glBindTexture(GL_TEXTURE_2D, 0));

    if (!m_attributes.antialias) {
        if (m_attributes.stencil) {
            GL_CMD(glBindRenderbuffer(GL_RENDERBUFFER, m_stencilBuffer));
            GL_CMD(glRenderbufferStorage(GL_RENDERBUFFER, GL_STENCIL_INDEX8, width, height));
            GL_CMD(glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_stencilBuffer));
        }

        if (m_attributes.depth) {
            GL_CMD(glBindRenderbuffer(GL_RENDERBUFFER, m_depthBuffer));
            GL_CMD(glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, width, height));
            GL_CMD(glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_depthBuffer));
        }

        GL_CMD(glBindRenderbuffer(GL_RENDERBUFFER, 0));
    }
#endif

    // Initialize renderbuffers to 0.
    GLfloat clearColorValue[] = {0, 0, 0, 0}, clearDepthValue = 0;
    GLint clearStencilValue = 0;
    GLboolean colorMaskValue[] = {GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE}, depthMaskValue = GL_TRUE;
    GLuint stencilMask = 0xffffffff;
    GLboolean isScissorEnabled = GL_FALSE;
    GLboolean isDitherEnabled = GL_FALSE;

    GLbitfield clearMask = GL_COLOR_BUFFER_BIT;

    GL_CMD(glGetFloatv(GL_COLOR_CLEAR_VALUE, clearColorValue));
    GL_CMD(glClearColor(0, 0, 0, 0));
    GL_CMD(glGetBooleanv(GL_COLOR_WRITEMASK, colorMaskValue));
    GL_CMD(glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE));

    if (m_attributes.depth) {
        GL_CMD(glGetFloatv(GL_DEPTH_CLEAR_VALUE, &clearDepthValue));
        GL_CMD(glClearDepthf(1.0));
        GL_CMD(glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMaskValue));
        GL_CMD(glDepthMask(GL_TRUE));
        clearMask |= GL_DEPTH_BUFFER_BIT;
    }
    if (m_attributes.stencil) {
        GL_CMD(glGetIntegerv(GL_STENCIL_CLEAR_VALUE, &clearStencilValue));
        GL_CMD(glClearStencil(0));
        GL_CMD(glGetIntegerv(GL_STENCIL_WRITEMASK, reinterpret_cast<GLint*>(&stencilMask)));
        GL_CMD(glStencilMaskSeparate(GL_FRONT, 0xffffffff));
        clearMask |= GL_STENCIL_BUFFER_BIT;
    }

    isScissorEnabled = GL_CMD(glIsEnabled(GL_SCISSOR_TEST));
    GL_CMD(glDisable(GL_SCISSOR_TEST));
    isDitherEnabled = GL_CMD(glIsEnabled(GL_DITHER));
    GL_CMD(glDisable(GL_DITHER));

    GL_CMD(glClear(clearMask));

    GL_CMD(glClearColor(clearColorValue[0], clearColorValue[1], clearColorValue[2], clearColorValue[3]));
    GL_CMD(glColorMask(colorMaskValue[0], colorMaskValue[1], colorMaskValue[2], colorMaskValue[3]));

    if (m_attributes.depth) {
        GL_CMD(glClearDepthf(clearDepthValue));
        GL_CMD(glDepthMask(depthMaskValue));
    }
    if (m_attributes.stencil) {
        GL_CMD(glClearStencil(clearStencilValue));
        GL_CMD(glStencilMaskSeparate(GL_FRONT, stencilMask));
    }

    if (isScissorEnabled)
        GL_CMD(glEnable(GL_SCISSOR_TEST));
    else
        GL_CMD(glDisable(GL_SCISSOR_TEST));

    if (isDitherEnabled)
        GL_CMD(glEnable(GL_DITHER));
    else
        GL_CMD(glDisable(GL_DITHER));

#if !ENABLE(TIZEN_WEBKIT2)
    if (mustRestoreFBO)
        GL_CMD(glBindFramebuffer(GL_FRAMEBUFFER, m_boundFBO));
#endif

    GL_CMD(glFlush());
}

void GraphicsContext3DOffscreen::activeTexture(GC3Denum texture)
{
    m_activeTexture = texture;
    GraphicsContext3DInternal::activeTexture(texture);
}

void GraphicsContext3DOffscreen::bindFramebuffer(GC3Denum target, Platform3DObject framebuffer)
{
    GLuint fbo = 0;
    if (framebuffer)
        fbo = framebuffer;
    else
        fbo = m_fbo;

    if (fbo != m_boundFBO) {
        m_boundFBO = fbo;
        GraphicsContext3DInternal::bindFramebuffer(target, fbo);
    }
}

void GraphicsContext3DOffscreen::bindTexture(GC3Denum target, Platform3DObject texture)
{
    if (m_activeTexture == GL_TEXTURE0 && target == GL_TEXTURE_2D)
        m_boundTexture0 = texture;
    GraphicsContext3DInternal::bindTexture(target, texture);
}

void GraphicsContext3DOffscreen::bufferData(GC3Denum target, GC3Dsizeiptr size, const void* data, GC3Denum usage)
{
    GraphicsContext3DInternal::bufferData(target, size, data, usage);

    // FIXME : Drive issue!
    // Belowing lines are temporary to avoid webgl conformance test.
    // See draw-arrays-out-of-bounds.html.
    // If a parameter size inputted to glBufferData is zero,
    // GL_OUT_OF_MEMORY error is occurred while running in Mali driver.
    if (!size) {
        GC3Denum error = getError();
        if (error == GL_OUT_OF_MEMORY)
            return; // No error.
        synthesizeGLError(error); // Push the error back again.
    }
}

bool GraphicsContext3DOffscreen::getActiveAttrib(Platform3DObject program, GC3Duint index, ActiveInfo& info)
{
    if (!program) {
        synthesizeGLError(GraphicsContext3D::INVALID_VALUE);
        return false;
    }

    makeContextCurrent();
    GLint maxAttributeSize = 0;
    GL_CMD(glGetProgramiv(program, GL_ACTIVE_ATTRIBUTE_MAX_LENGTH, &maxAttributeSize));

    GLchar name[maxAttributeSize]; // GL_ACTIVE_ATTRIBUTE_MAX_LENGTH includes null termination
    GLsizei nameLength = 0;
    GLint size = 0;
    GLenum type = 0;
    GL_CMD(glGetActiveAttrib(program, index, maxAttributeSize, &nameLength, &size, &type, name));
    if (!nameLength)
        return false;

    info.name = String(name, nameLength);
    info.type = type;
    info.size = size;
    return true;
}


bool GraphicsContext3DOffscreen::getActiveUniform(Platform3DObject program, GC3Duint index, ActiveInfo& info)
{
    if (!program) {
        synthesizeGLError(GL_INVALID_VALUE);
        return false;
    }

    makeContextCurrent();
    GC3Dint maxUniformSize = 0;
    GL_CMD(glGetProgramiv(program, GL_ACTIVE_UNIFORM_MAX_LENGTH, &maxUniformSize));

    GLchar name[maxUniformSize]; // GL_ACTIVE_UNIFORM_MAX_LENGTH includes null termination
    GC3Dsizei nameLength = 0;
    GC3Dint size = 0;
    GC3Denum type = 0;
    GL_CMD(glGetActiveUniform(program, index, maxUniformSize, &nameLength, &size, &type, name));
    if (!nameLength)
        return false;

    info.name = String(name, nameLength);
    info.type = type;
    info.size = size;

    // FIXME : "[0]" is added at end of name in WebGLRenderingContext::getActiveUniform()
    // when isGLES2Compliant is only false. I can't understand the reason.
    // I add "[0]" here to avoid faling webgl conformance test(get-active-test.html), 
    // but if it makes something wrong later, remove following lines
    if (isGLES2Compliant() && info.size > 1 && !info.name.endsWith("[0]"))
        info.name.append("[0]");

    return true;
}

void GraphicsContext3DOffscreen::getFloatv(GC3Denum pname, GC3Dfloat* value)
{
    GraphicsContext3DInternal::getFloatv(pname, value);

    // FIXME : Fllowing lines are for fixing SGX & Mali driver issue.
    switch (pname) {
    case GL_ALIASED_POINT_SIZE_RANGE:
    case GL_ALIASED_LINE_WIDTH_RANGE:
        if (value[0] == value[1]) {
            if (!value[0])
                value[1] = 1.0;
            else {
                if (value[0] < 1.0)
                    value[1] = 1.0;
                else
                    value[0] = 1.0;
            }
        } else {
            if (value[0] < value[1]) {
                if (value[1] < 1.0) {
                    value[0] = value[1];
                    value[1] = 1.0;
                } else
                    value[0] = 1.0;
            } else {
                if (value[0] < 1.0) {
                    value[0] = value[0];
                    value[1] = 1.0;
                } else {
                    value[1] = value[0];
                    value[0] = 1.0;
                }
            }
        }
        break;
    }
}

void GraphicsContext3DOffscreen::getIntegerv(GC3Denum pname, GC3Dint* value)
{
    makeContextCurrent();
    GL_CMD(glGetIntegerv(pname, value));
}

bool GraphicsContext3DOffscreen::texImage2D(GC3Denum target, GC3Dint level, GC3Denum internalformat, GC3Dsizei width, GC3Dsizei height, GC3Dint border, GC3Denum format, GC3Denum type, const void* pixels)
{
    if (width && height && !pixels) {
        synthesizeGLError(GraphicsContext3D::INVALID_VALUE);
        return false;
    }

    GraphicsContext3DInternal::texImage2D(target, level, internalformat, width, height, border, format, type, pixels);
    return true;
}

} // namespace WebCore

#endif
#endif
