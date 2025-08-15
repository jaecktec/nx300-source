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

#ifndef LayerTextureManagerImpl_h
#define LayerTextureManagerImpl_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "LayerTextureManager.h"

#include <wtf/PassOwnPtr.h>

namespace WebCore {

class LayerTextureManagerImpl : public LayerTextureManager {
public:
    static PassOwnPtr<LayerTextureManager> create(GraphicsContext3D*);

    virtual ~LayerTextureManagerImpl();

    virtual unsigned createTexture();
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    virtual unsigned createTextureWithVideoBufferClient(VideoBufferClient*);
#endif
    virtual void deleteTexture(unsigned, bool deferredDelete = false);

    virtual void clearDeferredDelete();

    virtual void updateTexture(unsigned, const IntSize&, const unsigned, const void*);
    virtual void updateTexture(unsigned, const IntRect&, const unsigned, const void*);

    virtual void useTexture(unsigned);
    virtual void useMaskTexture(unsigned);

    virtual bool hasExtensions() const { return false; }
protected:
    LayerTextureManagerImpl(GraphicsContext3D*);
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    typedef HashMap<unsigned, VideoBufferClient*> mappedClients;
    mappedClients m_mappedClients;
#endif
};

} // namespace WebCore

#endif

#endif // LayerTextureManagerImpl_h
