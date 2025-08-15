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

#ifndef LayerTextureManager_h
#define LayerTextureManager_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "IntRect.h"
#include "IntSize.h"
#include "LayerManager.h"

namespace WebCore {


#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
class VideoBufferClient {
public:
    VideoBufferClient() {};
    virtual ~VideoBufferClient() {};
    virtual void createBufferWithPixmap(int pixmap) = 0;
    virtual void render() = 0;
    virtual void releaseBuffer() = 0;
};
#endif

class LayerTextureManager : public LayerManager {
public:
    LayerTextureManager(GraphicsContext3D*);
    virtual ~LayerTextureManager();

    virtual bool initialize();

    virtual void release() {}

    virtual unsigned createTexture() = 0;
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    virtual unsigned createTextureWithVideoBufferClient(VideoBufferClient*) { return 0; }
#endif
    virtual void deleteTexture(unsigned id, bool deferredDelete = false) = 0;

    virtual void clearDeferredDelete() = 0;

    virtual void updateTexture(unsigned id, const IntSize& textureSize, unsigned pixelFormat, const void* pixels) = 0;
    virtual void updateTexture(unsigned id, const IntRect& updateRect, unsigned pixelFormat, const void* pixels) = 0;

    virtual void useTexture(unsigned id) = 0;
    virtual void useMaskTexture(unsigned) = 0;

    virtual bool hasExtensions() const = 0;

    int maxTextureSize() const { return m_maxTextureSize; }

    bool checkTextureSize(const IntSize& textureSize);

protected:
    int m_maxTextureSize;

    Vector<unsigned> m_deferredDelete;
};

} // namespace WebCore

#endif

#endif // LayerTextureManager_h
