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

#include "GLContextEfl.h"
#include "GLIncludeEfl.h"

#include "Logging.h"

#include <Ecore_X.h>
#include <Evas.h>
#include <wtf/OwnPtr.h>
#include <wtf/RefPtr.h>
#include <X11/Xlib.h>

using namespace WebCore;

static PFNEGLCREATECLIENTPIXMAPFROMCLIENTBUFFERSECPROC pfneglCreateClientPixmapFromClientBufferSEC;

void GLContextEfl::HandleEGLError(const char* name)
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

    LOG(AcceleratedCompositing, "'%s' returned egl error '%s' (0x%x)\n",
              name,
              egErrorStrings[errorCode - EGL_SUCCESS],
              errorCode);
}

bool GLContextEfl::InitializeOneOff()
{
    static bool initialized = false;
    if (initialized)
        return true;

    EGLDisplay display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (!display) {
        HandleEGLError("eglGetDisplay");
        return false;
    }

    if (!eglInitialize(display, 0, 0)) {
        HandleEGLError("eglInitialize");
        return false;
    }

    initialized = true;
    return true;
}

class EGLContextEfl : public GLContextEfl {
public:
    EGLContextEfl();
    EGLContextEfl(EGLDisplay, EGLSurface, EGLContext);
    virtual ~EGLContextEfl() {}

    virtual bool Initialize(Evas_Object*, GLContextEfl* sharedContext) = 0;

    virtual void Destroy();
    virtual bool MakeCurrent();
    virtual bool IsCurrent();
    virtual void* GetContext() { return m_context; }
    virtual void* GetDisplay() { return m_display; }
    virtual void* GetSurface() { return m_surface; }
    virtual void SwapBuffers();
    virtual void waitClient();
    virtual bool modifySurface(Evas_Object*);

protected:
    EGLDisplay m_display;
    EGLSurface m_surface;
    EGLContext m_context;
};

EGLContextEfl::EGLContextEfl()
    : m_display(EGL_NO_DISPLAY)
    , m_surface(EGL_NO_SURFACE)
    , m_context(EGL_NO_CONTEXT)
{
}

EGLContextEfl::EGLContextEfl(EGLDisplay display, EGLSurface surface, EGLContext context)
    : m_display(display)
    , m_surface(surface)
    , m_context(context)
{
}

void EGLContextEfl::Destroy()
{
    EGLBoolean eRetStatus = EGL_FALSE;

    if (m_context != EGL_NO_CONTEXT) {
        eRetStatus = eglDestroyContext(m_display, m_context);

        if (eRetStatus != EGL_TRUE)
            HandleEGLError("eglDestroyContext");

        m_context = EGL_NO_CONTEXT;
    }

    if (m_surface != EGL_NO_SURFACE) {
        eRetStatus = eglDestroySurface(m_display, m_surface);

        if (eRetStatus != EGL_TRUE)
            HandleEGLError("eglDestroySurface");

        m_surface = EGL_NO_SURFACE;
    }

    eglMakeCurrent(m_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);

//    eRetStatus = eglTerminate(m_display);
    m_display = EGL_NO_DISPLAY;

//    if (eRetStatus != EGL_TRUE)
//        HandleEGLError("eglTerminate");
}

bool EGLContextEfl::MakeCurrent()
{
    if (IsCurrent())
        return true;

    if (eglMakeCurrent(m_display, m_surface, m_surface, m_context) != EGL_TRUE) {
        HandleEGLError("eglMakeCurrent");
        return false;
    }
    return true;
}

bool EGLContextEfl::IsCurrent()
{
    return eglGetCurrentSurface(EGL_READ) == m_surface && eglGetCurrentContext() == m_context;
}

void EGLContextEfl::SwapBuffers()
{
    eglSwapBuffers(m_display, m_surface);
}

void EGLContextEfl::waitClient()
{
    eglWaitClient();
}

bool EGLContextEfl::modifySurface(Evas_Object* evas)
{
    EGLBoolean eRetStatus;

    EGLConfig configs[2];
    EGLConfig config = 0;
    EGLint configCount = 0;

    int i = 0;
    EGLint configAttribs[32];

    configAttribs[i++] = EGL_RED_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_GREEN_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_BLUE_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_ALPHA_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_DEPTH_SIZE;
    configAttribs[i++] = 24;
    configAttribs[i++] = EGL_SURFACE_TYPE;
    configAttribs[i++] = EGL_PIXMAP_BIT;
    configAttribs[i++] = EGL_RENDERABLE_TYPE;
    configAttribs[i++] = EGL_OPENGL_ES2_BIT;
    configAttribs[i++] = EGL_NONE;

    if (!MakeCurrent())
        return false;

    eRetStatus = eglMakeCurrent(m_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    if (eRetStatus != EGL_TRUE)    {
        HandleEGLError("eglMakeCurrent");
        return false;
    }

    eRetStatus = eglDestroySurface(m_display, m_surface);
    if (eRetStatus != EGL_TRUE) {
        HandleEGLError("eglDestroySurface");
        return false;
    }

    eRetStatus = eglChooseConfig(m_display, configAttribs, configs, 1, &configCount);
    if (eRetStatus != EGL_TRUE)    {
        HandleEGLError("eglChooseConfig");
        return false;
    }

    config = configs[0];

    int x, y, w, h;
    evas_object_geometry_get(evas, &x, &y, &w, &h);
    if (w < 1 || h < 1) {
        LOG(AcceleratedCompositing, "EGLContextEfl::%s() - The size of Evas_Object is too small\n", __func__);
        return false;
    }

    EGLint surfaceAttbs[] =
    {
        EGL_WIDTH, w,
        EGL_HEIGHT, h,
        EGL_NONE
    };

    pfneglCreateClientPixmapFromClientBufferSEC = (PFNEGLCREATECLIENTPIXMAPFROMCLIENTBUFFERSECPROC)eglGetProcAddress(
                                                  "eglCreateClientPixmapFromClientBufferSEC");

    if (!pfneglCreateClientPixmapFromClientBufferSEC) {
        LOG(AcceleratedCompositing, "EGLContextEfl::%s() - eglCreateClientPixmapFromClientBufferSEC not be found\n", __func__);
        return false;
    }

    m_surface = pfneglCreateClientPixmapFromClientBufferSEC(m_display, EGL_CLINET_MEM_PIXMAP_SEC,
                                (EGLClientBuffer)evas_object_image_data_get(evas, true),
                                config, surfaceAttbs);

    if (m_surface == EGL_NO_SURFACE) {
        HandleEGLError("eglCreateClientPixmapFromClientBufferSEC");
        return false;
    }

    eRetStatus = eglMakeCurrent(m_display, m_surface, m_surface, m_context);
    if (eRetStatus != EGL_TRUE) {
        HandleEGLError("eglMakeCurrent");
        return false;
    }

    return true;
}

class EGLFboContextEfl : public EGLContextEfl {
public:
    static PassOwnPtr<EGLFboContextEfl> create(GLContextEfl*);

    virtual ~EGLFboContextEfl();
    virtual bool Initialize(Evas_Object*, GLContextEfl* sharedContext) { return true; }
protected:
    EGLFboContextEfl() {}
    EGLFboContextEfl(EGLDisplay, EGLSurface, EGLContext);
};

EGLFboContextEfl::EGLFboContextEfl(EGLDisplay display, EGLSurface surface, EGLContext context)
    : EGLContextEfl(display, surface, context)
{
}

EGLFboContextEfl::~EGLFboContextEfl()
{
    Destroy();
}

PassOwnPtr<EGLFboContextEfl> EGLFboContextEfl::create(GLContextEfl* aSharedContext)
{
    EGLDisplay display = eglGetDisplay((NativeDisplayType)ecore_x_display_get());
    if (display == EGL_NO_DISPLAY) {
        HandleEGLError("eglGetDisplay");
        return nullptr;
    }

    if (!eglInitialize(display, 0, 0)) {
        HandleEGLError("eglInitialize");
        return nullptr;
    }

    EGLConfig configs[1];
    EGLint configCount = 0;
    EGLint configAttribs[32];
    
    int i = 0;
    configAttribs[i++] = EGL_RED_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_GREEN_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_BLUE_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_ALPHA_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_DEPTH_SIZE;
    configAttribs[i++] = 24;
    configAttribs[i++] = EGL_SURFACE_TYPE;
    configAttribs[i++] = EGL_PIXMAP_BIT;
    configAttribs[i++] = EGL_RENDERABLE_TYPE;
    configAttribs[i++] = EGL_OPENGL_ES2_BIT;
    configAttribs[i++] = EGL_NONE;

    if (!eglChooseConfig(display, configAttribs, configs, 1, &configCount))    {
        HandleEGLError("eglChooseConfig");
        return nullptr;
    }

    EGLint surfaceAttbs[] = { EGL_WIDTH, 1, EGL_HEIGHT, 1, EGL_NONE };
    EGLSurface surface = eglCreatePbufferSurface(display, configs[0], surfaceAttbs);
    if (surface == EGL_NO_SURFACE) {
        HandleEGLError("eglCreatePbufferSurface");
        return nullptr;
    }

    EGLint contextAttribs[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};
    EGLContext sharedContext = EGL_NO_CONTEXT;
    if (aSharedContext && aSharedContext->GetContext())
        sharedContext = static_cast<EGLContext>(aSharedContext->GetContext());

    EGLContext context = eglCreateContext(display, configs[0], sharedContext, contextAttribs);
    if (context == EGL_NO_CONTEXT) {
        HandleEGLError("eglCreateContext");
        return nullptr;
    }

    return adoptPtr(new EGLFboContextEfl(display, surface, context));
}

class EGLPixmapContextEfl : public EGLContextEfl {
public:
    EGLPixmapContextEfl() {}

    virtual ~EGLPixmapContextEfl();
    virtual bool Initialize(Evas_Object*, GLContextEfl* sharedContext);
};

EGLPixmapContextEfl::~EGLPixmapContextEfl()
{
    Destroy();
}

bool EGLPixmapContextEfl::Initialize(Evas_Object* evas, GLContextEfl* sharedContext)
{
    EGLBoolean eRetStatus;

    EGLConfig configs[2];
    EGLConfig config = 0;
    EGLint configCount = 0;

    EGLint contextAttribs[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};

    int i = 0;
    EGLint configAttribs[32];

    configAttribs[i++] = EGL_RED_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_GREEN_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_BLUE_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_ALPHA_SIZE;
    configAttribs[i++] = 8;
    configAttribs[i++] = EGL_DEPTH_SIZE;
    configAttribs[i++] = 24;
    configAttribs[i++] = EGL_SURFACE_TYPE;
    configAttribs[i++] = EGL_PIXMAP_BIT;
    configAttribs[i++] = EGL_RENDERABLE_TYPE;
    configAttribs[i++] = EGL_OPENGL_ES2_BIT;
    configAttribs[i++] = EGL_NONE;

    m_display = eglGetDisplay((NativeDisplayType)ecore_x_display_get());

    if (m_display == EGL_NO_DISPLAY) {
        HandleEGLError("eglGetDisplay");
        return false;
    }

    eRetStatus = eglInitialize(m_display, 0, 0);

    if (eRetStatus != EGL_TRUE)    {
        HandleEGLError("eglInitialize");
        return false;
    }

    eRetStatus = eglChooseConfig(m_display, configAttribs, configs, 1, &configCount);
    if (eRetStatus != EGL_TRUE)    {
        HandleEGLError("eglChooseConfig");
        return false;
    }
    config = configs[0];

    int x, y, w, h;
    evas_object_geometry_get(evas, &x, &y, &w, &h);
    if (w < 1 || h < 1) {
        LOG(AcceleratedCompositing, "EGLPixmapContextEfl::%s() - The size of Evas_Object is too small\n", __func__);
        return false;
    }

    EGLint surfaceAttbs[] =
    {
        EGL_WIDTH, w,
        EGL_HEIGHT, h,
        EGL_NONE
    };

    pfneglCreateClientPixmapFromClientBufferSEC = (PFNEGLCREATECLIENTPIXMAPFROMCLIENTBUFFERSECPROC)eglGetProcAddress(
                                                  "eglCreateClientPixmapFromClientBufferSEC");
    if (!pfneglCreateClientPixmapFromClientBufferSEC) {
        LOG(AcceleratedCompositing, "EGLPixmapContextEfl::%s() - eglCreateClientPixmapFromClientBufferSEC not be found\n", __func__);
        return false;
    }

    m_surface = pfneglCreateClientPixmapFromClientBufferSEC(m_display, EGL_CLINET_MEM_PIXMAP_SEC,
                                (EGLClientBuffer)evas_object_image_data_get(evas, true),
                                config, surfaceAttbs);

    if (m_surface == EGL_NO_SURFACE) {
        HandleEGLError("eglCreateClientPixmapFromClientBufferSEC");
        return false;
    }

    EGLContext sctx = EGL_NO_CONTEXT;
    if (sharedContext && sharedContext->GetContext())
        sctx = static_cast<EGLContext>(sharedContext->GetContext());

    m_context = eglCreateContext(m_display, config, sctx, contextAttribs);
    if (m_context == EGL_NO_CONTEXT) {
        HandleEGLError("eglCreateContext");
        return false;
    }
    return true;
}

class EGLOffscrrenContextEfl : public GLContextEfl {
public:
    EGLOffscrrenContextEfl();
    virtual ~EGLOffscrrenContextEfl();

    virtual bool Initialize(Evas_Object*, GLContextEfl* sharedContext);

    virtual void Destroy();

private:
    Pixmap m_pixmap;
};

class EGLEvasContextEfl : public GLContextEfl {
public:
    EGLEvasContextEfl();
    virtual ~EGLEvasContextEfl();

    bool GetCurrentContext();

    virtual void Destroy();
    virtual bool MakeCurrent();
    virtual bool IsCurrent();
    virtual void* GetContext();
    virtual void* GetDisplay();
    virtual void* GetSurface();
    virtual void SwapBuffers();
    virtual void waitClient();
    virtual bool modifySurface(Evas_Object*);

private:
    EGLDisplay m_display;
    EGLSurface m_surface;
    EGLContext m_context;
};

EGLEvasContextEfl::EGLEvasContextEfl()
    : m_display(EGL_NO_DISPLAY)
    , m_surface(EGL_NO_SURFACE)
    , m_context(EGL_NO_CONTEXT)
{
}

EGLEvasContextEfl::~EGLEvasContextEfl()
{
    m_display = EGL_NO_DISPLAY;
    m_surface = EGL_NO_SURFACE;
    m_context = EGL_NO_CONTEXT;
}

bool EGLEvasContextEfl::GetCurrentContext()
{
    m_display = eglGetDisplay((NativeDisplayType)ecore_x_display_get());
    if (m_display == EGL_NO_DISPLAY)
        return false;

    m_surface = eglGetCurrentSurface(EGL_READ);
    if (m_surface == EGL_NO_SURFACE)
        return false;

    m_context = eglGetCurrentContext();
    if (m_context == EGL_NO_CONTEXT)
        return false;

    return true;
}

void EGLEvasContextEfl::Destroy()
{
    ASSERT_NOT_REACHED();
}

bool EGLEvasContextEfl::MakeCurrent()
{
    if (IsCurrent())
        return true;

    if (eglMakeCurrent(m_display, m_surface, m_surface, m_context) != EGL_TRUE) {
        HandleEGLError("eglMakeCurrent");
        return false;
    }
    return true;
}

bool EGLEvasContextEfl::IsCurrent()
{
    return eglGetCurrentSurface(EGL_READ) == m_surface && eglGetCurrentContext() == m_context;
}

void* EGLEvasContextEfl::GetContext()
{
    return m_context;
}

void* EGLEvasContextEfl::GetDisplay()
{
    return m_display;
}

void* EGLEvasContextEfl::GetSurface()
{
    return m_surface;
}

void EGLEvasContextEfl::SwapBuffers()
{
    ASSERT_NOT_REACHED();
}

void EGLEvasContextEfl::waitClient()
{
    eglWaitClient();
}

bool EGLEvasContextEfl::modifySurface(Evas_Object*)
{
    return false;
}

PassOwnPtr<GLContextEfl> GLContextEfl::create(GLContextEfl* aSharedContext)
{
    OwnPtr<EGLFboContextEfl> context = EGLFboContextEfl::create(aSharedContext);
    if (!context)
        return nullptr;

    return context.release();
}

PassOwnPtr<GLContextEfl> GLContextEfl::CreateGLContext(Evas_Object* evas, GLContextEfl* sharedContext, bool bRenderDirectlyToEvas)
{
    if (bRenderDirectlyToEvas) {
        OwnPtr<EGLPixmapContextEfl> context = adoptPtr(new EGLPixmapContextEfl);
        if (!context->Initialize(evas, sharedContext))
            return nullptr;
        return context.release();
    }

    return nullptr;
}

PassRefPtr<GLContextEfl> GLContextEfl::GetEvasContext()
{
    RefPtr<EGLEvasContextEfl> context = adoptRef(new EGLEvasContextEfl);
    if (!context->GetCurrentContext())
        return 0;
    return context.release();
}

#endif  // USE(ACCELERATED_COMPOSITING)
#endif  // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
