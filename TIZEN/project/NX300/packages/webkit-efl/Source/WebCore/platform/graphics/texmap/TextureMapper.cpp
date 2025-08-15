/*
 Copyright (C) 2010 Nokia Corporation and/or its subsidiary(-ies)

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
#include "TextureMapper.h"

#include "TextureMapperImageBuffer.h"

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
// Needed in PixmapTexture class to create glTexture from pixmapID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#endif

#if USE(ACCELERATED_COMPOSITING) && USE(TEXTURE_MAPPER)

namespace WebCore {

PassRefPtr<BitmapTexture> TextureMapper::acquireTextureFromPool(const IntSize& size)
{
    RefPtr<BitmapTexture> selectedTexture;

    for (size_t i = 0; i < m_texturePool.size(); ++i) {
        RefPtr<BitmapTexture>& texture = m_texturePool[i];

        // If the surface has only one reference (the one in m_texturePool), we can safely reuse it.
        if (texture->refCount() > 1)
            continue;

        // We default to the first available texture.
        if (!selectedTexture) {
            selectedTexture = texture;
            continue;
        }

        IntSize textureSize = texture->size();
        IntSize selectedTextureSize = selectedTexture->size();

        // We prefer to pick a texture that's equal or larger than the requested size.
        if (textureSize.width() < size.width() || textureSize.height() < size.height())
            continue;

        // We select the new texture if the currently selected texture is smaller than the
        // required size, and the new texture has a smaller area.
        int textureArea = textureSize.width() * textureSize.height();
        int selectedTextureArea = selectedTextureSize.width() * selectedTextureSize.height();
        bool selectedTextureFitsSize =
                selectedTextureSize.width() >= size.width()
                && selectedTextureSize.height() >= size.height();

        if (selectedTextureFitsSize && selectedTextureArea <= textureArea)
            continue;

        selectedTexture = texture;
    }

    if (!selectedTexture) {
        selectedTexture = createTexture();
        m_texturePool.append(selectedTexture);
    }

    selectedTexture->reset(size, false);
    return selectedTexture;
}

PassOwnPtr<TextureMapper> TextureMapper::create(AccelerationMode mode)
{
    if (mode == SoftwareMode)
        return TextureMapperImageBuffer::create();
    return platformCreateAccelerated();
}

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
PFNEGLCREATEIMAGEKHRPROC eglCreateImageKHR = 0;
PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES = 0;
PFNEGLDESTROYIMAGEKHRPROC eglDestroyImageKHR = 0;

PassRefPtr<PixmapTexture> TextureMapper::createPixmapTexture(int pixmapID)
{
    PixmapTexture* texture = new PixmapTexture(pixmapID);
    texture->initialize();
    return adoptRef(texture);
}

PixmapTexture::PixmapTexture(int pixmapID)
    : m_flags(0)
    , m_pixmapID(pixmapID)
    , m_id(0)
    , m_eglImage(0)
{
}

PixmapTexture::~PixmapTexture()
{
    glBindTexture(GL_TEXTURE_2D, 0);
    glDeleteTextures(1, &m_id);
    eglDestroyImageKHR(eglGetCurrentDisplay(), (EGLImageKHR)m_eglImage);
    m_id = 0;
}

bool PixmapTexture::initialize()
{
    if (m_pixmapID == 0)
        return 0;

    EGLint image_attrib[] = { EGL_IMAGE_PRESERVED_KHR, EGL_TRUE, EGL_NONE };

    if (!eglCreateImageKHR)
        eglCreateImageKHR = (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");

    if (!glEGLImageTargetTexture2DOES)
        glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");

    if (!eglDestroyImageKHR)
        eglDestroyImageKHR = (PFNEGLDESTROYIMAGEKHRPROC)eglGetProcAddress("eglDestroyImageKHR");

    m_eglImage = eglCreateImageKHR(eglGetCurrentDisplay(), EGL_NO_CONTEXT, EGL_NATIVE_PIXMAP_KHR, (EGLClientBuffer)(m_pixmapID), image_attrib);

    glGenTextures(1, &m_id);
    glBindTexture(GL_TEXTURE_2D, m_id);
    glEGLImageTargetTexture2DOES( GL_TEXTURE_2D, (GLeglImageOES)m_eglImage);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}
#endif
}
#endif
