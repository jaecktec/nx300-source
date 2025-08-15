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

#ifndef GLIncludeEfl_h
#define GLIncludeEfl_h

#include "config.h"

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING) || ENABLE(WEBGL)
    #define WTF_USE_EVAS_GL 0
#else
    #define WTF_USE_EVAS_GL 1
#endif

#if USE(EVAS_GL)
    #include <Evas_GL.h>

    #define GL_CMD(x) m_api->x
#else
    #include <EGL/egl.h>
    #include <EGL/eglext.h>
    #include <GLES2/gl2.h>
    #include <GLES2/gl2ext.h>

    #define GL_CMD(x) x
#endif

#endif // GLIncludeEfl_h

#endif // #if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
