/*
 * Copyright (C) 2006, 2007 Apple Inc.  All rights reserved.
 * Copyright (C) 2008 Collabora Ltd. All rights reserved.
 * Copyright (C) 2008 INdT - Instituto Nokia de Tecnologia
 * Copyright (C) 2009-2010 ProFUSION embedded systems
 * Copyright (C) 2009-2011 Samsung Electronics
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE COMPUTER, INC. ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL APPLE COMPUTER, INC. OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 * OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "PluginView.h"

#if ENABLE(TIZEN_SUPPORT_PLUGINS)
#include "Document.h"
#include "DocumentLoader.h"
#include "Element.h"
#endif
#include "Frame.h"
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
#include "FrameLoadRequest.h"
#include "FrameLoader.h"
#include "FrameTree.h"
#endif
#include "FrameView.h"
#include "GraphicsContext.h"
#include "HTMLNames.h"
#include "HTMLPlugInElement.h"
#include "HostWindow.h"
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
#include "Image.h"
#include "IntRect.h"
#include "JSDOMBinding.h"
#include "KeyboardEvent.h"
#endif
#include "MouseEvent.h"
#include "NotImplemented.h"
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
#include "Page.h"
#include "PlatformMouseEvent.h"
#include "PlatformWheelEvent.h"
#include "PluginDebug.h"
#endif
#include "PluginPackage.h"
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
#include "RenderLayer.h"
#include "ScriptController.h"
#include "Settings.h"
#include "X11EmbedContainer.h"
#include "X11Window.h"
#endif
#include "npruntime_impl.h"
#include "runtime/JSLock.h"
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
#include "runtime/JSValue.h"
#include "runtime_root.h"
#endif

#include <Ecore_Evas.h>
#include <Ecore_X.h>
#include <Evas.h>

#if ENABLE(TIZEN_SUPPORT_PLUGINS)
#include <wtf/RefCounted.h>
#include <wtf/RefPtr.h>
#endif

#if ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
#include "Chrome.h"
#include "ChromeClient.h"
#endif

#if USE(CAIRO)
#include "PlatformContextCairo.h"
#endif

#if defined(XP_UNIX)
#include <cairo/cairo-xlib.h>
#endif

#if ENABLE(TIZEN_SUPPORT_PLUGINS)
using JSC::ExecState;
using JSC::Interpreter;
using JSC::JSLock;
using JSC::JSObject;
using JSC::UString;

using namespace std;
using namespace WTF;
using namespace WebCore;
#endif

namespace WebCore {

using namespace HTMLNames;

#if ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)
bool PluginView::s_isHandlingEvents = false;
PluginView* PluginView::s_currentPluginHandlingEvents = 0;
#if ENABLE(TIZEN_MARK_PLUGIN_HANDLING_EVENTS)
#define ACTIVE_PLUGIN_HANDLING_EVENTS_RING_COLOR 255, 128, 0, 127
#define ACTIVE_PLUGIN_HANDLING_EVENTS_RING_WIDTH 20.0
#endif // ENABLE(TIZEN_MARK_PLUGIN_HANDLING_EVENTS)
#endif // ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)

#if ENABLE(TIZEN_SUPPORT_XEMBED)
static int s_plugin_window_angle = 0;
Eina_Bool onFilterEcoreXEvent(void* object, int type, void* event)
{
    PluginView* plugin = static_cast<PluginView*>(object);
    if (plugin && plugin->platformPluginWidget()) {
        Evas_Object* widget = plugin->parentFrame()->view()->hostWindow()->platformPageClient();
        Evas* evas = evas_object_evas_get(widget);
        Ecore_Evas* ee = ecore_evas_ecore_evas_get(evas);
        Ecore_Window browserWindow = ecore_evas_window_get(ee);
        if (type == ECORE_X_EVENT_WINDOW_PROPERTY) {
            Ecore_X_Event_Window_Property *ev = static_cast<Ecore_X_Event_Window_Property *> (event);
            if (ev->win == browserWindow && ev->atom == ECORE_X_ATOM_E_ILLUME_ROTATE_WINDOW_ANGLE) {
                unsigned char *prop_data = NULL;
                int count = 0;

                int ret = ecore_x_window_prop_property_get (ev->win, ev->atom, ECORE_X_ATOM_CARDINAL, 32, &prop_data, &count);

                if (ret && prop_data) {
                    memcpy (&s_plugin_window_angle, prop_data, sizeof (int));
                    ecore_x_window_prop_property_set (plugin->platformPluginWidget()->winId(), ev->atom, ECORE_X_ATOM_CARDINAL, 32, prop_data, 1);
                }
                if (prop_data)
                    free (prop_data);
            }
        } else if (type == ECORE_X_EVENT_WINDOW_VISIBILITY_CHANGE) {
            Ecore_X_Event_Window_Visibility_Change *ev = static_cast<Ecore_X_Event_Window_Visibility_Change *> (event);
            if (ev->win == browserWindow ) {
                if (!ev->fully_obscured) { // show
                     ecore_x_window_raise(plugin->platformPluginWidget()->winId());
                }
            }
        }
    }
    return ECORE_CALLBACK_PASS_ON;
}
#endif

bool PluginView::dispatchNPEvent(NPEvent& event)
{
    if (!m_plugin->pluginFuncs()->event)
        return false;

    PluginView::setCurrentPluginView(this);

#if ENABLE(TIZEN_SUPPORT_PLUGINS)
    JSC::JSLock::DropAllLocks dropAllLocks(JSC::SilenceAssertionsOnly);
#else
    JSC::JSLock::DropAllLocks dropAllLocks(false);
#endif

    setCallingPlugin(true);

    bool accepted = m_plugin->pluginFuncs()->event(m_instance, &event);

    setCallingPlugin(false);
    PluginView::setCurrentPluginView(0);
    return accepted;
}

#if ENABLE(TIZEN_NPAPI)
bool PluginView::dispatchTNPEvent(TNPEvent* tnpevent)
{
    if (!m_plugin->pluginFuncs()->event)
           return false;

    PluginView::setCurrentPluginView(this);
    JSC::JSLock::DropAllLocks dropAllLocks(JSC::SilenceAssertionsOnly);
    setCallingPlugin(true);

    bool accepted = m_plugin->pluginFuncs()->event(m_instance, tnpevent);

    setCallingPlugin(false);
    PluginView::setCurrentPluginView(0);
    return accepted;
}
#endif

#if defined(XP_UNIX)
void PluginView::handleFocusInEvent()
{
    notImplemented();
}

void PluginView::handleFocusOutEvent()
{
    notImplemented();
}
#endif

void PluginView::handleKeyboardEvent(KeyboardEvent*)
{
    notImplemented();
}

#if ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)
void PluginView::setPluginHandlingEvents(bool isHandling)
{
    s_isHandlingEvents = isHandling;
#if ENABLE(TIZEN_MARK_PLUGIN_HANDLING_EVENTS)
    if (s_currentPluginHandlingEvents) {
        s_currentPluginHandlingEvents->invalidate();
#endif // ENABLE(TIZEN_MARK_PLUGIN_HANDLING_EVENTS)
#if ENABLE(TIZEN_NPAPI) // if tizen npapi is used touch events are sent through webkit
        if (!isHandling)
            s_currentPluginHandlingEvents = 0;
#else
        if (isHandling) {
            evas_object_pass_events_set(s_currentPluginHandlingEvents->getPluginCanvas(), EINA_FALSE);
            s_currentPluginHandlingEvents->m_parentFrame->page()->chrome()->client()->repeatEventsToPlugin(true);
        } else {
            evas_object_pass_events_set(s_currentPluginHandlingEvents->getPluginCanvas(), EINA_TRUE);
            s_currentPluginHandlingEvents->m_parentFrame->page()->chrome()->client()->repeatEventsToPlugin(false);
            s_currentPluginHandlingEvents = 0;
        }
#endif
#if ENABLE(TIZEN_MARK_PLUGIN_HANDLING_EVENTS)
    }
#endif // ENABLE(TIZEN_MARK_PLUGIN_HANDLING_EVENTS)
}
#endif

#if ENABLE(TIZEN_SUPPORT_PLUGINS)
void PluginView::handleMouseEvent(MouseEvent* event)
{
    NPEvent npevent;
    IntRect p;

    if (m_isWindowed)
        p = static_cast<FrameView*>(parent())->contentsToScreen(IntRect(0, 0, event->offsetX(), event->offsetY()));

    npevent.xbutton.time = static_cast<Time>(event->timeStamp());

    if (event->type() == eventNames().mousemoveEvent
            || event->type() == eventNames().mouseoutEvent
            || event->type() == eventNames().mouseoverEvent) {
        npevent.type = MotionNotify;
        if (m_isWindowed) {
            npevent.xmotion.x = p.width();
            npevent.xmotion.y = p.height();
        } else {
            npevent.xmotion.x = event->offsetX();
            npevent.xmotion.y = event->offsetY();
        }

#if ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)
        if (!isPluginHandlingEvents())
            return;
#endif
    } else if (event->type() == eventNames().mousedownEvent) {
        npevent.type = ButtonPress;
        if (m_isWindowed) {
            npevent.xbutton.x = p.width();
            npevent.xbutton.y = p.height();
        } else {
            npevent.xbutton.x = event->offsetX();
            npevent.xbutton.y = event->offsetY();
        }
        npevent.xbutton.button = event->button() + 1; // DOM MouseEvent counts from 0, and XButtonEvent from 1
    } else if (event->type() == eventNames().mouseupEvent) {
        npevent.type = ButtonRelease;
        if (m_isWindowed) {
            npevent.xbutton.x = p.width();
            npevent.xbutton.y = p.height();
        } else {
            npevent.xbutton.x = event->offsetX();
            npevent.xbutton.y = event->offsetY();
        }
        npevent.xbutton.button = event->button() + 1;
#if ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)
        s_currentPluginHandlingEvents = this;
        setPluginHandlingEvents(true);
#endif
    } else
        return;

    bool eventDispatched = dispatchNPEvent(npevent);
    if (eventDispatched)
        event->setDefaultHandled();
#if ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
    if (npevent.type == ButtonPress || eventDispatched != m_lastEventWasHandled)
        m_parentFrame->page()->chrome()->client()->eventsHandledByPluginChanged(eventDispatched);
    m_lastEventWasHandled = eventDispatched;
#endif // ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
}

#else

void PluginView::handleMouseEvent(MouseEvent*)
{
    NPEvent xEvent;

#if defined(XP_UNIX)
    const IntRect rect = parent()->contentsToScreen(IntRect(0, 0, event->offsetX(), event->offsetY()));
    const int eventX = rect.width();
    const int eventY = rect.height();
    if (event->type() == eventNames().mousemoveEvent
            || event->type() == eventNames().mouseoutEvent
            || event->type() == eventNames().mouseoverEvent) {
        xEvent.type = MotionNotify;
        xEvent.xmotion.x = eventX;
        xEvent.xmotion.y = eventY;
    } else if (event->type() == eventNames().mousedownEvent) {
        xEvent.type = ButtonPress;
        xEvent.xbutton.x = eventX;
        xEvent.xbutton.y = eventY;
        xEvent.xbutton.button = event->button() + 1; // DOM MouseEvent counts from 0, and XButtonEvent from 1.
    } else if (event->type() == eventNames().mouseupEvent) {
        xEvent.type = ButtonRelease;
        xEvent.xbutton.x = eventX;
        xEvent.xbutton.y = eventY;
        xEvent.xbutton.button = event->button() + 1;
    } else
        return;
#endif

    if (dispatchNPEvent(xEvent))
        event->setDefaultHandled();
}

#endif

#if ENABLE(TOUCH_EVENTS) && ENABLE(TIZEN_NPAPI)
void PluginView::handleTouchEvent(TouchEvent* event)
{
    if (!isPluginHandlingEvents() || s_currentPluginHandlingEvents != this) // don't pass touch events to unactive plugins
        return;

    TNPEvent tnpevent;
    if (event->type() == eventNames().touchstartEvent)
        tnpevent.type = TNPMultiDown;
    else if (event->type() == eventNames().touchmoveEvent)
        tnpevent.type = TNPMultiMove;
    else if (event->type() == eventNames().touchendEvent)
        tnpevent.type = TNPMultiUp;
    else
        return;

    bool eventPrevented = false;

    if (event->changedTouches()) {
        TouchList* touchList = event->changedTouches();
        for (int i = 0; i < touchList->length(); ++i) {
            Touch* touch = touchList->item(i);
            tnpevent.multiMouse.position.x = touch->pageX();
            tnpevent.multiMouse.position.y = touch->pageY();
            tnpevent.multiMouse.id = touch->identifier();
            eventPrevented |= dispatchTNPEvent(&tnpevent);
        }
    }
    event->setDefaultPrevented(eventPrevented);
}
#endif

#if ENABLE(NETSCAPE_PLUGIN_API)
bool PluginView::dispatchWheelEvent(NPEvent* event)
{
#if ENABLE(TIZEN_NPAPI)
    notImplemented();
#else
    XEvent* xevent = (XEvent*) event;
    Evas_Event_Mouse_Wheel ev;

    ev.timestamp = xevent->xbutton.time;
    ev.modifiers = 0;

    switch (xevent->xbutton.button) {
    case 4: ev.direction = 0; ev.z = -1; break;
    case 5: ev.direction = 0; ev.z = 1; break;
    case 6: ev.direction = 1; ev.z = -1; break;
    case 7: ev.direction = 1; ev.z = 1; break;
    }

    ev.canvas.x = ev.output.x = xevent->xbutton.x;
    ev.canvas.y = ev.output.y = xevent->xbutton.y;

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    PlatformWheelEvent wheel(&ev, IntPoint());
#else
    PlatformWheelEvent wheel(&ev);
#endif

    return m_parentFrame->eventHandler()->handleWheelEvent(wheel);
#endif // ENABLE(TIZEN_NPAPI)
}
#endif

void PluginView::updatePluginWidget()
{
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
    if (!parent())
        return;

    ASSERT(parent()->isFrameView());
    FrameView* frameView = static_cast<FrameView*>(parent());

    IntRect oldWindowRect = m_windowRect;

    if (m_isWindowed)
        m_windowRect = IntRect(frameView->contentsToScreen(IntRect(frameRect().location(), frameRect().size())));
    else
        m_windowRect = IntRect(frameView->contentsToWindow(frameRect().location()), frameRect().size());

    m_clipRect = windowClipRect();
    m_clipRect.move(-m_windowRect.x(), -m_windowRect.y());

    if (m_isWindowed && root() && root()->evasObject()) {
        Evas_Coord x, y;
        evas_object_geometry_get(root()->evasObject(), &x, &y, 0, 0);
        m_windowRect.move(x, y);
    }

    if (m_status != PluginStatusLoadedSuccessfully)
        return;

#if defined(XP_UNIX)
    if (!m_isWindowed && !m_windowRect.isEmpty() && (oldWindowRect.size() != m_windowRect.size())) {
        Display* display = static_cast<Display*> (ecore_x_display_get());
        if (m_drawable)
            XFreePixmap(display, m_drawable);

        m_drawable = XCreatePixmap(display, (Drawable)DefaultRootWindow(display),
                                   m_windowRect.width(), m_windowRect.height(),
                                   ((NPSetWindowCallbackStruct*)m_npWindow.ws_info)->depth);
        XSync(display, false); // make sure that the server knows about the Drawable
    }
#endif

    setNPWindowIfNeeded();
#else
    notImplemented();
#endif
}

void PluginView::setFocus(bool focused)
{
    if (focused)
        m_element->document()->setFocusedNode(m_element);

    Widget::setFocus(focused);
}

void PluginView::show()
{
    setSelfVisible(true);

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
    if (isParentVisible()) {
        if (platformPluginWidget())
            platformPluginWidget()->setVisible(true);
        else if (m_isWindowed && m_pluginEvasObject && m_pluginEvasObjectClipper) {
            evas_object_show(m_pluginEvasObject);
            evas_object_show(m_pluginEvasObjectClipper);
        }
    }
#endif

    Widget::show();
}

void PluginView::hide()
{
    setSelfVisible(false);

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
    if (isParentVisible()) {
        if (platformPluginWidget())
            platformPluginWidget()->setVisible(true);
        else if (m_isWindowed && m_pluginEvasObject && m_pluginEvasObjectClipper) {
            evas_object_hide(m_pluginEvasObject);
            evas_object_hide(m_pluginEvasObjectClipper);
        }
    }
#endif

    Widget::hide();
}

void PluginView::paint(GraphicsContext* context, const IntRect& rect)
{
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
    IntRect frRect = frameRect();

    if (!m_isStarted || m_status != PluginStatusLoadedSuccessfully) {
        paintMissingPluginIcon(context, rect);
        return;
    }

    if (context->paintingDisabled())
        return;

    if (m_isWindowed)
        return;

#if defined(XP_UNIX)
    if (!m_drawable)
        return;

    setNPWindowIfNeeded();

    Display* display = static_cast<Display*> (ecore_x_display_get());
    const bool syncX = m_pluginDisplay && m_pluginDisplay != display;

    IntRect exposedRect(rect);
    exposedRect.intersect(frameRect());
    exposedRect.move(-frameRect().x(), -frameRect().y());

    RefPtr<cairo_surface_t> drawableSurface = adoptRef(cairo_xlib_surface_create(display,
                                                       m_drawable,
                                                       m_visual,
                                                       m_windowRect.width(),
                                                       m_windowRect.height()));

    if (m_isTransparent) {
        RefPtr<cairo_t> cr = adoptRef(cairo_create(drawableSurface.get()));
        cairo_set_operator(cr.get(), CAIRO_OPERATOR_CLEAR);
        cairo_rectangle(cr.get(), exposedRect.x(), exposedRect.y(),
                                exposedRect.width(), exposedRect.height());
        cairo_fill(cr.get());
    }

    XEvent xevent;
    memset(&xevent, 0, sizeof(XEvent));
    XGraphicsExposeEvent& exposeEvent = xevent.xgraphicsexpose;
    xevent.type = GraphicsExpose;
    exposeEvent.type = GraphicsExpose;
    exposeEvent.display = display;
    exposeEvent.drawable = m_drawable;
    exposeEvent.x = exposedRect.x();
    exposeEvent.y = exposedRect.y();
    exposeEvent.width = exposedRect.width();
    exposeEvent.height = exposedRect.height();
    dispatchNPEvent(xevent);

    if (syncX)
        XSync(m_pluginDisplay, false); // sync changes by plugin

    cairo_surface_mark_dirty_rectangle(drawableSurface.get(),
                                                    exposedRect.x(), exposedRect.y(),
                                                    exposedRect.width(), exposedRect.height());

    cairo_t* cr = context->platformContext()->cr();
    cairo_save(cr);

    cairo_set_source_surface(cr, drawableSurface.get(), frameRect().x(), frameRect().y());

    cairo_rectangle(cr,
                    frameRect().x() + exposedRect.x(), frameRect().y() + exposedRect.y(),
                    exposedRect.width(), exposedRect.height());

    cairo_clip(cr);

    if (m_isTransparent)
        cairo_set_operator(cr, CAIRO_OPERATOR_OVER);
    else
        cairo_set_operator(cr, CAIRO_OPERATOR_SOURCE);

    cairo_paint(cr);

    cairo_restore(cr);
#endif // defined(XP_UNIX)

#else
    if (!m_isStarted)
        paintMissingPluginIcon(context, rect);
#endif
}

void PluginView::setParent(ScrollView* parent)
{
    Widget::setParent(parent);

    if (parent)
        init();
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
    else {
        if (!platformPluginWidget())
            return;
    }
#endif
}

void PluginView::setNPWindowRect(const IntRect& rect)
{
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
    if (!m_isWindowed)
        setNPWindowIfNeeded();
#else
    notImplemented();
#endif
}

void PluginView::setNPWindowIfNeeded()
{
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
    if (!m_isStarted || !parent() || !m_plugin->pluginFuncs()->setwindow)
        return;

    // If the plugin didn't load sucessfully, no point in calling setwindow
    if (m_status != PluginStatusLoadedSuccessfully)
        return;

    m_npWindow.x = m_windowRect.x();
    m_npWindow.y = m_windowRect.y();

    // If width or height are null, set the clipRect to null, indicating that
    // the plugin is not visible/scrolled out.
    if (m_clipRect.isEmpty()) {
        m_npWindow.clipRect.left = 0;
        m_npWindow.clipRect.right = 0;
        m_npWindow.clipRect.top = 0;
        m_npWindow.clipRect.bottom = 0;
    } else {
        // Clipping rectangle of the plug-in; the origin is the top left corner of the drawable or window.
        m_npWindow.clipRect.left = max(0, m_npWindow.x + m_clipRect.x());
        m_npWindow.clipRect.top = max(0, m_npWindow.y + m_clipRect.y());
        m_npWindow.clipRect.right = max(0, m_npWindow.x + m_clipRect.x() + m_clipRect.width());
        m_npWindow.clipRect.bottom = max(0, m_npWindow.y + m_clipRect.y() + m_clipRect.height());
    }

    if (m_plugin->quirks().contains(PluginQuirkDontCallSetWindowMoreThanOnce)) {
        // FLASH WORKAROUND: Only set initially. Multiple calls to
        // setNPWindow() cause the plugin to crash in windowed mode.
        if (!m_isWindowed || m_npWindow.width == -1 || m_npWindow.height == -1) {
            m_npWindow.width = m_windowRect.width();
            m_npWindow.height = m_windowRect.height();
        }
    } else {
        m_npWindow.width = m_windowRect.width();
        m_npWindow.height = m_windowRect.height();
    }

#if ENABLE(TIZEN_SUPPORT_XEMBED)
    if (m_isWindowed && m_needsXEmbed && platformPluginWidget()
    #if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
        && (!m_pluginEvasObject && !m_pluginEvasObjectClipper)
    #endif
        ) {
        IntRect windowRect = m_windowRect;
        int w, h;
        ecore_x_window_size_get (ecore_x_window_root_first_get(), &w, &h);
        if (s_plugin_window_angle == 270) {
            windowRect.setX(w - m_windowRect.y() - m_windowRect.height());
            windowRect.setY(m_windowRect.x());
            windowRect.setWidth(m_windowRect.height());
            windowRect.setHeight(m_windowRect.width());
        } else if (s_plugin_window_angle == 90) {
            windowRect.setX(m_windowRect.y());
            windowRect.setY(h - m_windowRect.x() - m_windowRect.width());
            windowRect.setWidth(m_windowRect.height());
            windowRect.setHeight(m_windowRect.width());
        } else if (s_plugin_window_angle == 180) {
            windowRect.setX(w - m_windowRect.x() - m_windowRect.width());
            windowRect.setY(h - m_windowRect.y() - m_windowRect.height());
            windowRect.setWidth(m_windowRect.width());
            windowRect.setHeight(m_windowRect.height());
        }

        platformPluginWidget()->setFrameRect(windowRect);
    }
#endif

    PluginView::setCurrentPluginView(this);
    JSC::JSLock::DropAllLocks dropAllLocks(JSC::SilenceAssertionsOnly);
    setCallingPlugin(true);
    m_plugin->pluginFuncs()->setwindow(m_instance, &m_npWindow);
    setCallingPlugin(false);
    PluginView::setCurrentPluginView(0);
#endif
}

void PluginView::setParentVisible(bool visible)
{
    Widget::setParentVisible(visible);

#if ENABLE(TIZEN_SUPPORT_PLUGINS)
#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
    if (isSelfVisible()) {
        if (platformPluginWidget())
            platformPluginWidget()->setVisible(true);
        else if (m_isWindowed && m_pluginEvasObject && m_pluginEvasObjectClipper) {
            if (visible) {
                evas_object_show(m_pluginEvasObject);
                evas_object_show(m_pluginEvasObjectClipper);
            } else {
                evas_object_hide(m_pluginEvasObject);
                evas_object_hide(m_pluginEvasObjectClipper);
            }
        }
    }
#else
    if (isSelfVisible() && platformPluginWidget())
        platformPluginWidget()->setVisible(visible);
#endif
#endif
}

NPError PluginView::handlePostReadFile(Vector<char>& buffer, uint32_t len, const char* buf)
{
    String filename(buf, len);

    if (filename.startsWith("file:///"))
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
        filename = filename.substring(8);
#else
#if defined(XP_UNIX)
        filename = filename.substring(7);
#else
        filename = filename.substring(8);
#endif
#endif

    long long size;
    if (!getFileSize(filename, size))
        return NPERR_FILE_NOT_FOUND;

    FILE* fileHandle = fopen(filename.utf8().data(), "r");
    if (!fileHandle)
        return NPERR_FILE_NOT_FOUND;

    buffer.resize(size);
    int bytesRead = fread(buffer.data(), 1, 0, fileHandle);

    fclose(fileHandle);

    if (bytesRead <= 0)
        return NPERR_FILE_NOT_FOUND;

    return NPERR_NO_ERROR;
}

bool PluginView::platformGetValueStatic(NPNVariable variable, void* value, NPError* result)
{
    switch (variable) {
    case NPNVToolkit:
        *static_cast<uint32_t*>(value) = 0;
        *result = NPERR_NO_ERROR;
        return true;

    case NPNVSupportsXEmbedBool:
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
        *static_cast<NPBool*>(value) = true;
#else
        *static_cast<NPBool*>(value) = false;
#endif
        *result = NPERR_NO_ERROR;
        return true;

    case NPNVjavascriptEnabledBool:
        *static_cast<NPBool*>(value) = true;
        *result = NPERR_NO_ERROR;
        return true;

    case NPNVSupportsWindowless:

        *static_cast<NPBool*>(value) = true;
        *result = NPERR_NO_ERROR;
        return true;

    default:
        return false;
    }
}

bool PluginView::platformGetValue(NPNVariable variable, void* value, NPError* result)
{
    if (!value || !result)
        return false;

    switch (variable) {
    case NPNVxDisplay:
        *static_cast<void**>(value) = static_cast<Display*>(ecore_x_display_get());
        *result = NPERR_NO_ERROR;
        return true;

    case NPNVxtAppContext:
        *result = NPERR_GENERIC_ERROR;
        return true;

    case NPNVWindowNPObject: {
        if (m_isJavaScriptPaused) {
            *result = NPERR_GENERIC_ERROR;
            return true;
        }

        NPObject* windowScriptObject = m_parentFrame->script()->windowScriptNPObject();

        // Return value is expected to be retained, as described here: <http://www.mozilla.org/projects/plugin/npruntime.html>
        if (windowScriptObject)
            _NPN_RetainObject(windowScriptObject);

        *static_cast<void**>(value) = windowScriptObject;

        *result = NPERR_NO_ERROR;
        return true;
    }

    case NPNVPluginElementNPObject: {
        if (m_isJavaScriptPaused) {
            *result = NPERR_GENERIC_ERROR;
            return true;
        }

        NPObject* pluginScriptObject = 0;

        if (m_element->hasTagName(appletTag) || m_element->hasTagName(embedTag) || m_element->hasTagName(objectTag))
            pluginScriptObject = static_cast<HTMLPlugInElement*>(m_element)->getNPObject();

        // Return value is expected to be retained, as described here: <http://www.mozilla.org/projects/plugin/npruntime.html>
        if (pluginScriptObject)
            _NPN_RetainObject(pluginScriptObject);

        *static_cast<void**>(value) = pluginScriptObject;

        *result = NPERR_NO_ERROR;
        return true;
    }

    case NPNVnetscapeWindow: {
        Evas_Object* widget = m_parentFrame->view()->hostWindow()->platformPageClient();
        Evas* evas = evas_object_evas_get(widget);
        Ecore_Evas* ecoreEvas = ecore_evas_ecore_evas_get(evas);
        *static_cast<XID*>(value) = static_cast<Window>(ecore_evas_window_get(ecoreEvas));
        *result = NPERR_NO_ERROR;
        return true;
    }

    case NPNVToolkit:
        if (m_plugin->quirks().contains(PluginQuirkRequiresGtkToolKit)) {
            *static_cast<uint32_t*>(value) = 2;
            *result = NPERR_NO_ERROR;
            return true;
        }
        return false;
#if ENABLE(TIZEN_NPAPI) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
    case NPNPluginStorage: {
        PluginStorage* w = reinterpret_cast<PluginStorage*>(value);

        if (m_pluginEvasObject && m_pluginEvasObjectClipper) {
            w->pluginCanvas = m_pluginEvasObject;
            w->pluginClipper = m_pluginEvasObjectClipper;
            w->parentWindow = m_pluginParentWindow;
            w->webview = m_pluginWebview;
        } else {
            ASSERT(!(m_pluginEvasObject || m_pluginEvasObjectClipper));
            if (m_pluginEvasObject) {
                LOG_ERROR("Canvas for plugins should be NULL here");
                evas_object_smart_member_del(m_pluginEvasObject);
                evas_object_del(m_pluginEvasObject);
                m_pluginEvasObject = 0;
            }
            if (m_pluginEvasObjectClipper) {
                LOG_ERROR("Clipper for plugins should be NULL here");
                evas_object_smart_member_del(m_pluginEvasObjectClipper);
                evas_object_del(m_pluginEvasObjectClipper);
                m_pluginEvasObjectClipper = 0;
            }
            m_parentFrame->page()->chrome()->client()->getPluginStorage(w);
            m_pluginEvasObject = w->pluginCanvas;
            m_pluginEvasObjectClipper = w->pluginClipper;
            m_pluginParentWindow = w->parentWindow;
            m_pluginWebview = w->webview;
        }

        *result = NPERR_NO_ERROR;
        return true;
    }
#endif
#if ENABLE(TIZEN_NPAPI)
    case NPNPluginSize: {
        NPSize* originSize = static_cast<NPSize *>(value);
        originSize->width = frameRect().width();
        originSize->height = frameRect().height();
        *result = NPERR_NO_ERROR;
        return true;
    }
#endif
        // fall through
    default:
        return false;
    }
}

void PluginView::invalidateRect(const IntRect& rect)
{
    invalidateWindowlessPluginRect(rect);
}

void PluginView::invalidateRect(NPRect* rect)
{
    if (!rect) {
        invalidate();
        return;
    }

    invalidateRect(IntRect(rect->left, rect->top, rect->right - rect->left, rect->bottom - rect->top));
}

void PluginView::invalidateRegion(NPRegion region)
{
    notImplemented();
}

void PluginView::forceRedraw()
{
    notImplemented();
}

bool PluginView::platformStart()
{
    ASSERT(m_isStarted);
    ASSERT(m_status == PluginStatusLoadedSuccessfully);

#if ENABLE(TIZEN_SUPPORT_PLUGINS)
    if (m_plugin->pluginFuncs()->getvalue) {
        PluginView::setCurrentPluginView(this);
        JSC::JSLock::DropAllLocks dropAllLocks(JSC::SilenceAssertionsOnly);
        setCallingPlugin(true);
        m_plugin->pluginFuncs()->getvalue(m_instance, NPPVpluginNeedsXEmbed, &m_needsXEmbed);
        setCallingPlugin(false);
        PluginView::setCurrentPluginView(0);
    }

    show();
    NPSetWindowCallbackStruct* wsi = new NPSetWindowCallbackStruct();
    wsi->type = 0;

    if (m_isWindowed) {
        if (m_needsXEmbed) {
#if ENABLE(TIZEN_SUPPORT_XEMBED)

        #if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
        if (m_pluginEvasObject || m_pluginEvasObjectClipper)
            return true;
        #endif

            setPlatformPluginWidget(new X11EmbedContainer(NULL, this));
            ecore_x_netwm_window_type_set(platformPluginWidget()->winId(), ECORE_X_WINDOW_TYPE_UTILITY);
            ecore_event_handler_add(ECORE_X_EVENT_WINDOW_PROPERTY, onFilterEcoreXEvent, this);
            ecore_event_handler_add(ECORE_X_EVENT_WINDOW_VISIBILITY_CHANGE, onFilterEcoreXEvent, this);
#else
            Evas_Object* o = m_parentFrame->view()->hostWindow()->platformPageClient();
            Evas* evas = evas_object_evas_get(o);
            setPlatformPluginWidget(new X11EmbedContainer(evas, this));
#endif

            m_npWindow.type = NPWindowTypeWindow;
            m_npWindow.window = (void*) platformPluginWidget()->winId();
            X11Info* info = platformPluginWidget()->x11Info();

            wsi->display = info->display();
            wsi->visual = info->visual();
            wsi->depth = info->depth();
            wsi->colormap = info->colormap();
            XFlush (wsi->display);
        } else
            return true;
    } else {

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING_PLUGIN_LAYER_EFL)
        if (!m_platformLayer)
            m_platformLayer = EflLayer::create(NULL);

        m_platformLayer->setContentsToPlugin(this);
        m_element->setNeedsStyleRecalc(SyntheticStyleChange);

        return true;
#endif

        m_npWindow.type = NPWindowTypeDrawable;
        m_npWindow.window = 0; // Not used?

#if defined(XP_UNIX)
        m_pluginDisplay = static_cast<Display*>(ecore_x_display_get());
        Screen* screen = static_cast<Screen*>(ecore_x_default_screen_get());

        wsi->depth = ecore_x_default_depth_get(m_pluginDisplay, screen);

        int depthlistcount =0;
        int* depthList = XListDepths(m_pluginDisplay, ecore_x_screen_index_get(ecore_x_default_screen_get()), &depthlistcount);
        if (depthlistcount) {
            for (int i= depthlistcount-1; i>=0; --i) {
                if( wsi->depth < depthList[i])
                    wsi->depth = depthList[i];
                else
                    break;
            }
            if (depthList)
                XFree(depthList);
        }

        XVisualInfo visualTemplate;
        visualTemplate.screen = ecore_x_screen_index_get(ecore_x_default_screen_get());
        visualTemplate.depth = wsi->depth;
        visualTemplate.c_class = TrueColor;
        int numMatching;
        XVisualInfo* visualInfo = XGetVisualInfo(m_pluginDisplay, VisualScreenMask | VisualDepthMask | VisualClassMask,
                                                                  &visualTemplate, &numMatching);
        m_visual = visualInfo[0].visual;
        XFree(visualInfo);
        m_colormap = XCreateColormap(m_pluginDisplay, DefaultRootWindow(m_pluginDisplay), m_visual, AllocNone);

        wsi->display = m_pluginDisplay;
        wsi->visual = m_visual;
        wsi->colormap = m_colormap;
#endif

    }

    m_npWindow.ws_info = wsi;

    m_npWindow.x = 0;
    m_npWindow.y = 0;
    m_npWindow.width = -1;
    m_npWindow.height = -1;

    if (!(m_plugin->quirks().contains(PluginQuirkDeferFirstSetWindowCall)))
#if ENABLE(TIZEN_SUPPORT_PLUGINS)
        updatePluginWidget();
#else
        setNPWindowRect(frameRect());
#endif
#else
    notImplemented();
#endif
    return true;
}

void PluginView::platformDestroy()
{

#if ENABLE(TIZEN_SUPPORT_XEMBED)
    if (platformPluginWidget()) {
        ecore_x_window_free(platformPluginWidget()->winId());
        delete platformPluginWidget();
    }
#endif

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
    if (m_pluginEvasObject) {
        evas_object_smart_member_del(m_pluginEvasObject);
        evas_object_del(m_pluginEvasObject);
        m_pluginEvasObject = 0;
    }
    if (m_pluginEvasObjectClipper) {
        evas_object_smart_member_del(m_pluginEvasObjectClipper);
        evas_object_del(m_pluginEvasObjectClipper);
        m_pluginEvasObjectClipper = 0;
    }

#endif

#if ENABLE(TIZEN_SUPPORT_PLUGINS)
#if defined(XP_UNIX)
    if (m_drawable) {
        XFreePixmap(static_cast<Display*> (ecore_x_display_get()), m_drawable);
        m_drawable = 0;
    }
#endif
#endif

}

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING_PLUGIN_LAYER_EFL)
PlatformLayer* PluginView::platformLayer() const
{
    return m_platformLayer.get();
}

ImageBuffer* PluginView::buffer() const
{
    if (!m_imageBuffer) {
        IntSize size = frameRect().size();
        if (!size.width() || !size.height())
            return NULL;

        m_imageBuffer = ImageBuffer::create(size, ColorSpaceDeviceRGB, Accelerated);
    }
    if (!m_imageBuffer)
        return NULL;
    return m_imageBuffer.get();
}
#endif

} // namespace WebCore
