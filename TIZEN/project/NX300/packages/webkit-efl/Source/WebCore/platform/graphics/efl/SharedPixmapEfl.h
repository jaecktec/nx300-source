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

#ifndef SharedPixmapEfl_h
#define SharedPixmapEfl_h

#if ENABLE(TIZEN_WEBKIT2_TILED_AC) ||  ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)

#include <wtf/PassOwnPtr.h>
#include <wtf/PassRefPtr.h>

namespace WebCore {

class PixmapContextEfl;

class SharedPixmapEfl {
public:
    static PassOwnPtr<SharedPixmapEfl> create(int width=0, int height=0, bool lockable = true);
    virtual ~SharedPixmapEfl();
    bool makeContextCurrent();

    bool lockSurface();
    bool unlockSurface();
    bool querySurface(int*);
    int id() { return m_pixmap; }
    void* context();
private:
    SharedPixmapEfl(int width, int height, bool lockable);

    bool initialize();

    int m_pixmap;
    int m_width;
    int m_height;
    PixmapContextEfl& m_pixmapContext;
    void* m_surface;
};
}
#endif

#endif // GLContextEfl_h
