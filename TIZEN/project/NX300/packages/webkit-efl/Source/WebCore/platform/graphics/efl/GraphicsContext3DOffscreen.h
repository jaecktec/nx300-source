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

#ifndef GraphicsContext3DOffscreen_h
#define GraphicsContext3DOffscreen_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "GraphicsContext3DInternal.h"
#if ENABLE(TIZEN_WEBKIT2)
#include "SharedPixmapEfl.h"
#endif
#if USE(TIZEN_TEXTURE_MAPPER)
#include "TextureMapperPlatformLayer.h"
#endif

namespace WebCore {

class GraphicsContext3DOffscreen : public GraphicsContext3DInternal
#if USE(TIZEN_TEXTURE_MAPPER)
                                 , public TextureMapperPlatformLayer
#endif
{
public:
    static PassOwnPtr<GraphicsContext3DOffscreen> create(GraphicsContext3D::Attributes, HostWindow*);
    virtual ~GraphicsContext3DOffscreen();

    virtual Platform3DObject platformTexture() const { return m_compositorTexture; }
#if USE(ACCELERATED_COMPOSITING)
    virtual PlatformLayer* platformLayer() const;
#endif


    virtual void paintRenderingResultsToCanvas(CanvasRenderingContext*, int, int);
#if ENABLE(TIZEN_WEBKIT2)
    PlatformGraphicsContext3D platformGraphicsContext3D() const { return m_currentPixmap->context(); }
#endif


    virtual PassRefPtr<ImageData> paintRenderingResultsToImageData(int width, int height);
    virtual bool paintsIntoCanvasBuffer() const { return !m_acceleratedCompositingEnabled; }

#if USE(TIZEN_TEXTURE_MAPPER)
    virtual void paintToTextureMapper(TextureMapper*, const FloatRect& target, const TransformationMatrix&, float opacity, BitmapTexture* mask);
#if ENABLE(TIZEN_WEBKIT2)
    virtual PassRefPtr<Image> paintToImage();
    virtual int pixmapID();
    virtual bool swapPixmaps();
    virtual void freePixmap(int);
#endif
#endif

#if ENABLE(TIZEN_WEBKIT2)
    virtual bool makeContextCurrent();
#endif
    virtual void prepareTexture(int width, int height);

    virtual void reshape(int width, int height);
    virtual void readRenderingResults(unsigned char* pixels, int pixelsSize, int width, int height);
    virtual void markContextChanged() { m_layerComposited = false; }
    virtual void markLayerComposited() { m_layerComposited = true; }
    virtual bool layerComposited() const { return m_layerComposited; }

    virtual void activeTexture(GC3Denum texture);
    virtual void bindFramebuffer(GC3Denum target, Platform3DObject);
    virtual void bindTexture(GC3Denum target, Platform3DObject texture);
    virtual void bufferData(GC3Denum target, GC3Dsizeiptr, const void* data, GC3Denum usage);

    virtual bool getActiveAttrib(Platform3DObject program, GC3Duint index, ActiveInfo&);
    virtual bool getActiveUniform(Platform3DObject program, GC3Duint index, ActiveInfo&);
    virtual void getFloatv(GC3Denum pname, GC3Dfloat* value);
    virtual void getIntegerv(GC3Denum pname, GC3Dint* value);

    virtual bool texImage2D(GC3Denum target, GC3Dint level, GC3Denum internalformat, GC3Dsizei width, GC3Dsizei height, GC3Dint border, GC3Denum format, GC3Denum type, const void* pixels);

private:
    GraphicsContext3DOffscreen(GraphicsContext3D::Attributes attrs);

    virtual bool initialize(HostWindow* hostWindow);
#if !ENABLE(TIZEN_WEBKIT2)
    virtual bool createContext(Evas_Object* view);
    virtual bool createSurface(Evas_Object* view);
// TODO: front/back pixmaps surfaces
#endif

#if USE(ACCELERATED_COMPOSITING)
#if !USE(TIZEN_TEXTURE_MAPPER)
    RefPtr<EflLayer> m_compositingLayer;
#endif
#endif
    bool m_acceleratedCompositingEnabled;
    bool m_layerComposited;

    Platform3DObject m_boundTexture0;
    Platform3DObject m_boundFBO;

    GLuint m_activeTexture;
    GLuint m_compositorTexture;
    GLuint m_depthBuffer;
    GLuint m_stencilBuffer;
    GLuint m_fbo;
    GLuint m_internalColorFormat;
    GLuint m_texture;
#if ENABLE(TIZEN_WEBKIT2)
    class PixmapSurfaceInfo : public RefCounted<PixmapSurfaceInfo> {
    public :
        PixmapSurfaceInfo(const IntSize& size)
            : m_used(false)
            , m_size(size)
        {
            m_pixmap = SharedPixmapEfl::create(size.width(), size.height(), false);
        };

        OwnPtr<SharedPixmapEfl> m_pixmap;
        bool m_used;
        IntSize m_size;
    };
    SharedPixmapEfl* getFreePixmap();
    typedef HashMap<int, RefPtr<PixmapSurfaceInfo> > PixmapSurfaceMap;
    PixmapSurfaceMap m_pixmapSurfaces;
    SharedPixmapEfl* m_currentPixmap;
    int m_maxPixmapSurfaces;
#endif
};

} // namespace WebCore

#endif

#endif // GraphicsContext3DOffscreen_h
