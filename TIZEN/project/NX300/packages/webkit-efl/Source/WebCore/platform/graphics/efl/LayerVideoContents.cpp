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

#include "LayerVideoContents.h"

#include "GraphicsContext3D.h"
#include "LayerTextureManager.h"
#include "MediaPlayerPrivateMMFW.h"

#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
#include "GLContextEfl.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

namespace WebCore {

#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
class VideoBufferManager : public RefCounted<VideoBufferManager>, public VideoBufferClient {
private:
    VideoBufferManager();
public:
    static PassRefPtr<VideoBufferManager> create();
    virtual ~VideoBufferManager();
    virtual void createBufferWithPixmap(int pixmap);
    virtual void render();
    virtual void releaseBuffer();
private:
    bool createEGLImage(unsigned long pixmap);
    void EGLImageTargetTexture2D(GC3Denum target, GLeglImageOES image);
    bool destroyEGLImage(EGLImageKHR eglImage);
private:
    EGLDisplay m_display;
    EGLImageKHR m_eglImage;
    bool m_isUploadedToTexture;
    unsigned long m_pixmap;
#ifdef EGL_KHR_image
    PFNEGLCREATEIMAGEKHRPROC eglCreateImageKHR;
    PFNEGLDESTROYIMAGEKHRPROC eglDestroyImageKHR;
#endif
#ifdef GL_OES_EGL_image
    PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES;
#endif
};

PassRefPtr<VideoBufferManager> VideoBufferManager::create()
{
    return adoptRef(new VideoBufferManager());
}

VideoBufferManager::VideoBufferManager()
    : m_display(0)
    , m_eglImage(0)
    , m_isUploadedToTexture(false)
    , m_pixmap(0)
#ifdef EGL_KHR_image
    , eglCreateImageKHR(0)
    , eglDestroyImageKHR(0)
    , glEGLImageTargetTexture2DOES(0)
#endif
{
    m_display = eglGetDisplay((NativeDisplayType)ecore_x_display_get());
}

VideoBufferManager::~VideoBufferManager()
{
    if (m_eglImage)
        destroyEGLImage(m_eglImage);
}

bool VideoBufferManager::createEGLImage(unsigned long pixmap)
{
    EGLImageKHR eglImage = 0;
#ifdef EGL_KHR_image
    eglCreateImageKHR = 0;
    if (!eglCreateImageKHR) {
        eglCreateImageKHR = (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");
        if (!eglCreateImageKHR)
        return false;
    }

    EGLint image_attrib[] = {EGL_IMAGE_PRESERVED_KHR, EGL_TRUE, EGL_NONE};

    eglImage = eglCreateImageKHR(m_display,
            EGL_NO_CONTEXT,
            EGL_NATIVE_PIXMAP_KHR,
            (void *)pixmap,
            image_attrib);
#endif
    m_eglImage = eglImage;
    return true;
}

bool VideoBufferManager::destroyEGLImage(EGLImageKHR eglImage)
{
    bool result = false;
#ifdef EGL_KHR_image
    if (!eglDestroyImageKHR) {
        eglDestroyImageKHR = (PFNEGLDESTROYIMAGEKHRPROC)eglGetProcAddress("eglDestroyImageKHR");
        if (!eglDestroyImageKHR)
        return 0;
    }
    result = eglDestroyImageKHR(m_display, eglImage);
#endif
    return result;
}

void VideoBufferManager::EGLImageTargetTexture2D(GC3Denum target, GLeglImageOES image)
{
#ifdef GL_OES_EGL_image
    if (!glEGLImageTargetTexture2DOES) {
        glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");
        if (!glEGLImageTargetTexture2DOES)
        return;
    }
    glEGLImageTargetTexture2DOES(GL_TEXTURE_2D, image);
#endif
}

void VideoBufferManager::createBufferWithPixmap(int pixmap)
{
    if (m_eglImage)
        destroyEGLImage(m_eglImage);

    m_eglImage = 0;
    m_pixmap = pixmap;

    createEGLImage(m_pixmap);
    m_isUploadedToTexture = false;
}

void VideoBufferManager::render()
{
    if (m_eglImage && !m_isUploadedToTexture) {
        EGLImageTargetTexture2D(GraphicsContext3D::TEXTURE_2D, (GLeglImageOES)m_eglImage);
        m_isUploadedToTexture = true;
    }
}

void VideoBufferManager::releaseBuffer()
{
    if (m_eglImage)
        destroyEGLImage(m_eglImage);
    m_eglImage =0;
}
#endif

PassRefPtr<LayerContents> LayerVideoContents::create(EflLayer* owner)
{
    return adoptRef(new LayerVideoContents(owner));
}

LayerVideoContents::LayerVideoContents(EflLayer* owner)
    : LayerContents(owner)
    , m_mediaPlayer(0)
    , m_needToUpdateTexture(false)
    , m_useSubImageUpdate(false)
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    , m_videoBufferManager(VideoBufferManager::create())
#endif
{
}

LayerVideoContents::~LayerVideoContents()
{
}

void LayerVideoContents::drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor)
{
#if ENABLE(TIZEN_MM_PLAYER)
    if (!m_mediaPlayer->needsUpdate())
        return;

    IntRect updateRect(dirtyRect);
    IntSize videoSize = m_mediaPlayer->getContentSize();
    if (videoSize.isEmpty())
        return;

    m_useSubImageUpdate = true;

    if (videoSize != m_textureSize) {
        updateRect = IntRect(0, 0, videoSize.width(), videoSize.height());
        m_useSubImageUpdate = false;
    } else
        updateRect.intersect(IntRect(0, 0, videoSize.width(), videoSize.height()));

    m_needToUpdateTexture = true;
    m_updateRect = updateRect;
#endif
}

void LayerVideoContents::updateTexture(LayerTextureManager* manager)
{
    if (m_needToUpdateTexture == false)
        return;

    if (!m_useSubImageUpdate) {
        if (!manager->checkTextureSize(m_updateRect.size())) {
            m_readyToRender = false;
            return;
        }
    }

#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    if (!m_textureId)
        m_textureId = manager->createTextureWithVideoBufferClient(m_videoBufferManager.get());

    if (!m_useSubImageUpdate)
        m_textureSize = m_updateRect.size();
#else
    void* pixels = 0;
#if ENABLE(TIZEN_MM_PLAYER)
    pixels = m_mediaPlayer->getEmbedCanvasBuffer();
#endif
    if (!pixels)
        return;

    if (!m_textureId)
        m_textureId = manager->createTexture();

    if (m_useSubImageUpdate)
        manager->updateTexture(m_textureId, m_updateRect, GraphicsContext3D::RGBA, pixels);
    else {
        manager->updateTexture(m_textureId, m_updateRect.size(), GraphicsContext3D::RGBA, pixels);
        m_textureSize = m_updateRect.size();
    }
#endif

    m_readyToRender = true;
    m_needToUpdateTexture = false;
    m_updateRect = IntRect();

#if ENABLE(TIZEN_MM_PLAYER)
    m_mediaPlayer->setNeedsUpdate(false);
#endif
}

void LayerVideoContents::setVideo(MediaPlayerPrivate* mediaPlayer)
{
    if (mediaPlayer == m_mediaPlayer)
        return;

    m_mediaPlayer = mediaPlayer;
#if ENABLE(TIZEN_MM_PLAYER)
    m_owner->setNeedsDisplayInRect(FloatRect(FloatPoint(), m_mediaPlayer->getContentSize()));
#endif
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    m_mediaPlayer->setVideoBufferClient(m_videoBufferManager.get());
#endif
}

} // namespace WebCore

#endif
#endif
