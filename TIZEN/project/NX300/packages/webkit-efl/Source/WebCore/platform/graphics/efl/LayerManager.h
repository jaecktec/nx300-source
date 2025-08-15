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

#ifndef LayerManager_h
#define LayerManager_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "GraphicsContext3D.h"

#include <wtf/RefPtr.h>

namespace WebCore {

class LayerManager {
public:
    LayerManager(GraphicsContext3D* context)
    : m_context(context)
    , m_bInitialized(false)
    {}

    virtual ~LayerManager() {}

    virtual bool initialize() = 0;

    virtual void release() = 0;

    bool initialized() const { return m_bInitialized; }

    GraphicsContext3D* context() { return m_context.get(); }

    static const unsigned s_positionAttribLocation;
    static const unsigned s_texCoordAttribLocation;

protected:
    RefPtr<GraphicsContext3D> m_context;

    bool m_bInitialized;
};

} // namespace WebCore

#endif

#endif // LayerManager_h
