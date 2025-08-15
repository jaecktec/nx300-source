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

#ifndef LayerTextureManagerSEC_h
#define LayerTextureManagerSEC_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "Extensions3DEfl.h"
#include "LayerTextureManager.h"

#include <wtf/HashMap.h>
#include <wtf/PassOwnPtr.h>

namespace WebCore {

class GraphicsContext3D;

class LayerTextureManagerSEC : public LayerTextureManager {
public:
    static PassOwnPtr<LayerTextureManager> create(GraphicsContext3D*);

    virtual ~LayerTextureManagerSEC();

    virtual bool initialize();

    virtual unsigned createTexture();
    virtual void deleteTexture(unsigned, bool deferredDelete = false);

    virtual void clearDeferredDelete();

    virtual void updateTexture(unsigned, const IntSize&, unsigned, const void*);
    virtual void updateTexture(unsigned, const IntRect&, unsigned, const void*);

    virtual void useTexture(unsigned);
    virtual void useMaskTexture(unsigned) {};

    virtual bool hasExtensions() const { return m_extensions; }

protected:
    Extensions3DEfl* m_extensions;

    typedef HashMap<unsigned, EGLImageKHR> EGLImageMap;
    typedef EGLImageMap::iterator EGLImageMapIterator;
    EGLImageMap m_mappedEGLImages;

    LayerTextureManagerSEC(GraphicsContext3D*);

    void updateEGLImage(EGLImageKHR eglImage, const IntRect& updateRect, int bytesPerPixel, const void* pixels);
    void copyPixels(void* dst, const void* src, int pixelBytes, int offsetX, int offsetY, int srcWidth, int srcHeight, int dstWidth, int dstHeight);

    EGLImageKHR findEGLImage(unsigned id);

    int bytesPerPixel(unsigned pixelFormat);
};

} // namespace WebCore

#endif

#endif // LayerTextureManagerSEC_h
