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

#include "Extensions3DEfl.h"

#include "GraphicsContext3D.h"

#include <EGL/egl.h>
#include <GLES2/gl2.h>
#if USE(EGL_IMAGE_EXT)
#include <EGL/eglext.h>
#include <GLES2/gl2ext.h>
#endif

#include <Ecore_X.h>
#include <wtf/text/CString.h>

// FIXME: Remove global variables!

#ifdef EGL_KHR_image
PFNEGLCREATEIMAGEKHRPROC eglCreateImageKHRFunc = 0;
PFNEGLDESTROYIMAGEKHRPROC eglDestroyImageKHRFunc = 0;
#endif

#ifdef EGL_SEC_image_map
PFNEGLMAPIMAGESECPROC eglMapImageSECFunc = 0;
PFNEGLUNMAPIMAGESECPROC eglUnmapImageSECFunc = 0;
PFNEGLGETIMAGEATTRIBSECPROC eglGetImageAttribSECFunc = 0;
#endif

#ifdef GL_OES_EGL_image
PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOESFunc = 0;
#endif

namespace WebCore {

Extensions3DEfl::Extensions3DEfl()
    : m_display(EGL_NO_DISPLAY)
{
    initialize();
}

Extensions3DEfl::~Extensions3DEfl()
{
    m_availableExtensions.clear();
}

bool Extensions3DEfl::supports(const String& name)
{
    return m_availableExtensions.contains(name);
}


EGLImageKHR Extensions3DEfl::createEGLImage(int width, int height)
{
    EGLImageKHR eglImage = 0;
#if defined(EGL_KHR_image) && defined(EGL_SEC_image_map)
    EGLint mapAttrib[] =
    {
        EGL_MAP_GL_TEXTURE_WIDTH_SEC,       width,
        EGL_MAP_GL_TEXTURE_HEIGHT_SEC,      height,
        EGL_MAP_GL_TEXTURE_FORMAT_SEC,      EGL_MAP_GL_TEXTURE_RGBA_SEC,
        EGL_MAP_GL_TEXTURE_PIXEL_TYPE_SEC,  EGL_MAP_GL_TEXTURE_UNSIGNED_BYTE_SEC,
        EGL_NONE
    };

    eglImage = eglCreateImageKHRFunc(m_display,
                                 EGL_NO_CONTEXT,
                                 EGL_MAP_GL_TEXTURE_2D_SEC,
                                 0,
                                 mapAttrib);
#endif
    return eglImage;
}

bool Extensions3DEfl::destroyEGLImage(EGLImageKHR eglImage)
{
    bool result = false;
#ifdef EGL_KHR_image
    result = eglDestroyImageKHRFunc(m_display, eglImage);
#endif
    return result;
}

void* Extensions3DEfl::mapEGLImage(EGLImageKHR eglImage)
{
    void* ptr = 0;
#ifdef EGL_SEC_image_map
    ptr = eglMapImageSECFunc(m_display, eglImage);
#endif
    return ptr;
}

bool Extensions3DEfl::unmapEGLImage(EGLImageKHR eglImage)
{
    bool result = false;
#ifdef EGL_SEC_image_map
    return eglUnmapImageSECFunc(m_display, eglImage);
#endif
    return result;
}

int Extensions3DEfl::getEGLImageAttrib(EGLImageKHR eglImage, EGLMapGLTextureAttrib attrib)
{
    int value = 0;
#ifdef EGL_SEC_image_map
    eglGetImageAttribSECFunc(m_display, eglImage, attrib, &value);
#endif
    return value;
}

void Extensions3DEfl::EGLImageTargetTexture2D(GC3Denum target, GLeglImageOES image)
{
#ifdef GL_OES_EGL_image
    glEGLImageTargetTexture2DOESFunc(target, image);
#endif
}

void Extensions3DEfl::initialize()
{
    m_display = eglGetDisplay((NativeDisplayType)ecore_x_display_get());

#ifdef EGL_KHR_image
    if (!eglCreateImageKHRFunc)
        eglCreateImageKHRFunc = (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");

    if (!eglDestroyImageKHRFunc)
        eglDestroyImageKHRFunc = (PFNEGLDESTROYIMAGEKHRPROC)eglGetProcAddress("eglDestroyImageKHR");

    if (eglCreateImageKHRFunc && eglDestroyImageKHRFunc)
        m_availableExtensions.add("EGL_KHR_image");
#endif

#ifdef EGL_SEC_image_map
    if (!eglGetImageAttribSECFunc)
        eglGetImageAttribSECFunc = (PFNEGLGETIMAGEATTRIBSECPROC)eglGetProcAddress("eglGetImageAttribSEC");

    if (!eglMapImageSECFunc)
        eglMapImageSECFunc = (PFNEGLMAPIMAGESECPROC)eglGetProcAddress("eglMapImageSEC");

    if (!eglUnmapImageSECFunc)
        eglUnmapImageSECFunc = (PFNEGLUNMAPIMAGESECPROC)eglGetProcAddress("eglUnmapImageSEC");

    if (eglGetImageAttribSECFunc && eglMapImageSECFunc && eglUnmapImageSECFunc)
        m_availableExtensions.add("EGL_SEC_image_map");
#endif

#ifdef GL_OES_EGL_image
    if (!glEGLImageTargetTexture2DOESFunc)
        glEGLImageTargetTexture2DOESFunc = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");

    if (glEGLImageTargetTexture2DOESFunc)
        m_availableExtensions.add("GL_OES_EGL_image");
#endif
}

int Extensions3DEfl::getGraphicsResetStatusARB()
{
    return GraphicsContext3D::NO_ERROR;
}

bool Extensions3DEfl::isEnabled(const String& name)
{
    return supports(name);
}

} // namespace WebCore

#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
