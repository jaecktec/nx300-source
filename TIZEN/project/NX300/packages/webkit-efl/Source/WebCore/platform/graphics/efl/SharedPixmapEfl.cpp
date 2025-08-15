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

#if ENABLE(TIZEN_WEBKIT2_TILED_AC) || ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)

#include "SharedPixmapEfl.h"

#include "NotImplemented.h"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <wtf/OwnPtr.h>
#include <wtf/StdLibExtras.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>

#include <stdio.h>

static PFNEGLLOCKSURFACEKHRPROC eglLockSurfaceKHR = 0;
static PFNEGLUNLOCKSURFACEKHRPROC eglUnlockSurfaceKHR = 0;

namespace WebCore {
class PixmapContextEfl {
protected:
    PixmapContextEfl(void);
    virtual ~PixmapContextEfl();
public:
    static inline PixmapContextEfl& getInstance()
    {
        static PixmapContextEfl pixmapContext;
        return pixmapContext;
    }

    bool makeCurrent(EGLSurface);
    void* createSurface(int);
    void destroySurface(EGLSurface);
    bool lockSurface(EGLSurface);
    bool unlockSurface(EGLSurface);
    bool querySurface(EGLSurface, EGLint*);
    int createPixmap(int, int);
    void freePixmap(int);
    void* context() { return m_context; }
    static void HandleEGLError(const char* name);

private:
    virtual void initialize();

protected:
    bool m_initialized;
    EGLConfig m_surfaceConfig;
    EGLDisplay m_display;
    EGLContext m_context;
    Display* m_nativeDisplay;
    int m_nativeWindow;
};

class LockablePixmapContextEfl : public PixmapContextEfl {
private:
    LockablePixmapContextEfl(void);
    virtual ~LockablePixmapContextEfl();
public:
    static inline LockablePixmapContextEfl& getInstance()
    {
        static LockablePixmapContextEfl lockablePixmapContext;
        return lockablePixmapContext;
    }
private:
    virtual void initialize();
/*FIXME : It's a temporary code to defend an opengl error in proxima*/
    void resetConfig();
};

void PixmapContextEfl::HandleEGLError(const char* name)
{
    static const char* const egErrorStrings[] =
    {
        "EGL_SUCCESS",
        "EGL_NOT_INITIALIZED",
        "EGL_BAD_ACCESS",
        "EGL_BAD_ALLOC",
        "EGL_BAD_ATTRIBUTE",
        "EGL_BAD_CONFIG",
        "EGL_BAD_CONTEXT",
        "EGL_BAD_CURRENT_SURFACE",
        "EGL_BAD_DISPLAY",
        "EGL_BAD_MATCH",
        "EGL_BAD_NATIVE_PIXMAP",
        "EGL_BAD_NATIVE_WINDOW",
        "EGL_BAD_PARAMETER",
        "EGL_BAD_SURFACE"
    };

    EGLint errorCode = eglGetError();

    printf("'%s' returned egl error '%s' (0x%x)\n",
              name,
              egErrorStrings[errorCode - EGL_SUCCESS],
              errorCode);
}

PixmapContextEfl::PixmapContextEfl()
    : m_initialized(false)
    , m_display(EGL_NO_DISPLAY)
    , m_context(EGL_NO_CONTEXT)
{
}

PixmapContextEfl::~PixmapContextEfl()
{
    if (m_context)
        eglDestroyContext(EGL_NO_DISPLAY, m_context);
    if (m_nativeWindow)
        XDestroyWindow(m_nativeDisplay, m_nativeWindow);
    if (m_nativeDisplay)
        XCloseDisplay(m_nativeDisplay);
}


void PixmapContextEfl::initialize()
{
    if (!m_nativeDisplay)
        m_nativeDisplay = XOpenDisplay(0);
    if (!m_nativeWindow)
        m_nativeWindow = XCreateSimpleWindow(m_nativeDisplay, XDefaultRootWindow(m_nativeDisplay),
                            0, 0, 1, 1, 0,
                            BlackPixel(m_nativeDisplay, 0), WhitePixel(m_nativeDisplay, 0));

    XFlush(m_nativeDisplay);

    EGLint major, minor;
    EGLint contextAttribs[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };

    m_display = eglGetDisplay(m_nativeDisplay);
    if (m_display == EGL_NO_DISPLAY)
        HandleEGLError("eglGetDisplay");

    if (eglInitialize(m_display, &major, &minor) != EGL_TRUE)
        HandleEGLError("eglInitialize");

    EGLint configCount = 0;
    const EGLint configAttribs[] = {
            EGL_RED_SIZE, 8,
            EGL_GREEN_SIZE, 8,
            EGL_BLUE_SIZE, 8,
            EGL_ALPHA_SIZE, 8,
            EGL_STENCIL_SIZE, 8,
            EGL_DEPTH_SIZE, 24,
            EGL_SURFACE_TYPE, EGL_PIXMAP_BIT,
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
            EGL_NONE
    };

    if (eglChooseConfig(m_display, configAttribs, &m_surfaceConfig, 1, &configCount) != EGL_TRUE)
        HandleEGLError("eglChooseConfig");

    m_context = eglCreateContext(m_display, m_surfaceConfig, EGL_NO_CONTEXT, contextAttribs);
    if( m_context == EGL_NO_CONTEXT)
        HandleEGLError("eglCreateContext");
}

LockablePixmapContextEfl::LockablePixmapContextEfl()
{
}

LockablePixmapContextEfl::~LockablePixmapContextEfl()
{
    if (m_context)
        eglDestroyContext(EGL_NO_DISPLAY, m_context);
    if (m_nativeWindow)
        XDestroyWindow(m_nativeDisplay, m_nativeWindow);
    if (m_nativeDisplay)
        XCloseDisplay(m_nativeDisplay);
}

void LockablePixmapContextEfl::initialize()
{
    if (!m_nativeDisplay)
        m_nativeDisplay = XOpenDisplay(0);
    if (!m_nativeWindow)
        m_nativeWindow = XCreateSimpleWindow(m_nativeDisplay, XDefaultRootWindow(m_nativeDisplay),
                            0, 0, 1, 1, 0,
                            BlackPixel(m_nativeDisplay, 0), WhitePixel(m_nativeDisplay, 0));

    XFlush(m_nativeDisplay);

    EGLint major, minor;
    EGLint contextAttribs[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };

    m_display = eglGetDisplay(m_nativeDisplay);

    if(m_display == EGL_NO_DISPLAY)
        HandleEGLError("eglGetDisplay");

    if (eglInitialize(m_display, &major, &minor) != EGL_TRUE)
        HandleEGLError("eglInitialize");

    EGLint configCount = 0;

    const EGLint configAttribs[] = {
     EGL_LEVEL              ,0,
     EGL_ALPHA_SIZE         ,8,
     EGL_RED_SIZE           ,8,
     EGL_GREEN_SIZE         ,8,
     EGL_BLUE_SIZE          ,8,
     EGL_SURFACE_TYPE       ,EGL_PIXMAP_BIT | EGL_LOCK_SURFACE_BIT_KHR,
     EGL_MATCH_FORMAT_KHR   ,EGL_FORMAT_RGBA_8888_KHR,
     EGL_RENDERABLE_TYPE    ,EGL_OPENGL_ES2_BIT,
     EGL_DEPTH_SIZE         ,0,
     EGL_STENCIL_SIZE       ,0,
     EGL_NONE
    };

    if (eglChooseConfig(m_display, configAttribs, &m_surfaceConfig, 1, &configCount) != EGL_TRUE)
        HandleEGLError("eglChooseConfig");

    m_context = eglCreateContext(m_display, m_surfaceConfig, EGL_NO_CONTEXT, contextAttribs);
    if( m_context == EGL_NO_CONTEXT) {
        HandleEGLError("eglCreateContext");
        /*FIXME : It's a temporary code to defend an opengl error in proxima*/
        resetConfig();
    }
}

void LockablePixmapContextEfl::resetConfig()
{
    /*FIXME : It's a temporary code to defend an opengl error in proxima*/
    EGLint configCount = 0;
    EGLint contextAttribs[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };
    const EGLint configAttribs[] = {
     EGL_LEVEL              ,0,
     EGL_ALPHA_SIZE         ,8,
     EGL_RED_SIZE           ,8,
     EGL_GREEN_SIZE         ,8,
     EGL_BLUE_SIZE          ,8,
     EGL_SURFACE_TYPE       ,EGL_PIXMAP_BIT | EGL_LOCK_SURFACE_BIT_KHR,
     EGL_MATCH_FORMAT_KHR   ,EGL_FORMAT_RGBA_8888_KHR,
     EGL_RENDERABLE_TYPE    ,EGL_OPENGL_ES2_BIT,
     EGL_DEPTH_SIZE         ,0,
     EGL_STENCIL_SIZE       ,0,
     EGL_CONFIG_ID, 34,
     EGL_NONE
    };

    if (eglChooseConfig(m_display, configAttribs, &m_surfaceConfig, 1, &configCount) != EGL_TRUE)
        HandleEGLError("eglChooseConfig");

    m_context = eglCreateContext(m_display, m_surfaceConfig, EGL_NO_CONTEXT, contextAttribs);
    if( m_context == EGL_NO_CONTEXT)
        HandleEGLError("eglCreateContext");

}

bool PixmapContextEfl::makeCurrent(EGLSurface surface)
{
    if (eglMakeCurrent(m_display, surface, surface, m_context) != EGL_TRUE) {
        HandleEGLError("eglMakeCurrent");
        return false;
    }
    return true;
}

void* PixmapContextEfl::createSurface(int pixmapID)
{
    EGLSurface surface = eglCreatePixmapSurface(m_display, m_surfaceConfig, pixmapID, NULL);
    if (surface == EGL_NO_SURFACE)
        HandleEGLError("eglCreatePixmapSurface");

    return surface;
}

void PixmapContextEfl::destroySurface(EGLSurface surface)
{
    if (surface) {
        if (eglMakeCurrent(m_display, surface, surface, m_context) != EGL_TRUE)
            HandleEGLError("eglMakeCurrent");
        eglDestroySurface(m_display, surface);
    }
}

bool PixmapContextEfl::lockSurface(EGLSurface surface)
{
    EGLint lockAttrib[] = { EGL_LOCK_USAGE_HINT_KHR, EGL_WRITE_SURFACE_BIT_KHR, EGL_NONE };
    if (!eglLockSurfaceKHR)
        eglLockSurfaceKHR = (PFNEGLLOCKSURFACEKHRPROC)eglGetProcAddress("eglLockSurfaceKHR");
    if (eglLockSurfaceKHR(m_display, surface, lockAttrib) != EGL_TRUE) {
        HandleEGLError("eglLockSurfaceKHR");
        return false;
    }
    return true;
}

bool PixmapContextEfl::unlockSurface(EGLSurface surface)
{
    if (!eglUnlockSurfaceKHR)
        eglUnlockSurfaceKHR = (PFNEGLUNLOCKSURFACEKHRPROC)eglGetProcAddress("eglUnlockSurfaceKHR");
    if (eglUnlockSurfaceKHR(m_display, surface) != EGL_TRUE) {
        HandleEGLError("eglUnlockSurfaceKHR");
        return false;
    }
    return true;
}

bool PixmapContextEfl::querySurface(EGLSurface surface, EGLint* value)
{
    if (eglQuerySurface(m_display, surface, EGL_BITMAP_POINTER_KHR, value) != EGL_TRUE) {
        HandleEGLError("eglQuerySurface");
        return false;
    }
    return true;
}

int PixmapContextEfl::createPixmap(int width, int height)
{
    if (!m_initialized) {
        initialize();
        m_initialized = true;
    }

    return XCreatePixmap(m_nativeDisplay, m_nativeWindow, width, height, 32);
}

void PixmapContextEfl::freePixmap(int pixmap)
{
    if (pixmap)
        XFreePixmap(m_nativeDisplay, pixmap);
}

PassOwnPtr<SharedPixmapEfl> SharedPixmapEfl::create(int width, int height, bool lockable)
{
    OwnPtr<SharedPixmapEfl> pixmap = adoptPtr(new SharedPixmapEfl(width, height, lockable));
    if (!pixmap->initialize())
        return nullptr;
    return pixmap.release();
}

SharedPixmapEfl::SharedPixmapEfl(int width, int height, bool lockable)
    : m_width(width)
    , m_height(height)
    , m_pixmap(0)
    , m_surface(0)
    , m_pixmapContext(lockable? LockablePixmapContextEfl::getInstance() : PixmapContextEfl::getInstance())
{
}

SharedPixmapEfl::~SharedPixmapEfl()
{
    if (m_surface != EGL_NO_SURFACE) {
        m_pixmapContext.destroySurface(m_surface);
        m_surface = EGL_NO_SURFACE;
    }
    if (m_pixmap) {
        m_pixmapContext.freePixmap(m_pixmap);
        m_pixmap = 0;
    }
}

bool SharedPixmapEfl::initialize()
{
    if (m_width <= 0 || m_height <= 0)
        return false;

    m_pixmap = m_pixmapContext.createPixmap(m_width, m_height);
    if (!m_pixmap)
        return false;
    m_surface = (void*)(m_pixmapContext.createSurface(m_pixmap));
    if (m_surface == EGL_NO_SURFACE)
        return false;
    return true;
}

void* SharedPixmapEfl::context()
{
    return m_pixmapContext.context();
}

bool SharedPixmapEfl::makeContextCurrent()
{
    return m_pixmapContext.makeCurrent(m_surface);
}

bool SharedPixmapEfl::lockSurface()
{
    return m_pixmapContext.lockSurface(m_surface);
}

bool SharedPixmapEfl::unlockSurface()
{
    return m_pixmapContext.unlockSurface(m_surface);
}

bool SharedPixmapEfl::querySurface(int* value)
{
    int* value_local;
    bool ret;

    ret = m_pixmapContext.querySurface(m_surface, (EGLint*)&value_local);
    *value = (int)value_local;

    return ret;
}
}
#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
