/*
    Copyright (C) 2009 INdT - Instituto Nokia de Tecnologia
    Copyright (C) 2009-2010 ProFUSION embedded systems
    Copyright (C) 2009-2010 Samsung Electronics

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
#include "X11Window.h"

#include <Ecore_Evas.h>

using namespace WebCore;

Eina_Bool onEcoreXEvent(void* object, int type, void* eventData);

void X11Window::init(WinId parent, IntRect& geometry)
{
    m_winId = ecore_x_window_new(parent, geometry.x(), geometry.y(),
            geometry.width(), geometry.height());
    m_XEventHandler = ecore_event_handler_add(ECORE_X_EVENT_ANY, onEcoreXEvent, this);
}

X11Window* X11Window::adopt(WinId id)
{
    X11Window* win = new X11Window();
    win->m_winId = id;
    win->m_XEventHandler = ecore_event_handler_add(ECORE_X_EVENT_ANY, onEcoreXEvent, win);

    return win;
}

X11Window::X11Window()
    : m_x11Info(0)
    , m_visible(false)
    , m_rect(IntRect())
    , m_eventFilter(0)
    , m_adopted(true)
{
}

X11Window::X11Window(Evas *evas, IntRect geometry)
    : m_x11Info(0)
    , m_visible(false)
    , m_rect(geometry)
    , m_eventFilter(0)
    , m_adopted(false)
{
    Ecore_Evas* ee = ecore_evas_ecore_evas_get(evas);
    WinId parent = ecore_evas_window_get(ee);
    init(parent, geometry);
}

X11Window::X11Window(WinId parent, IntRect geometry)
    : m_x11Info(0)
    , m_visible(false)
    , m_rect(geometry)
    , m_eventFilter(0)
    , m_adopted(false)
{
    init(parent, geometry);
}

X11Window::~X11Window()
{
    ecore_event_handler_del(m_XEventHandler);

    delete m_x11Info;
    if (!m_adopted)
        ecore_x_window_free(m_winId);
}

void X11Window::show()
{
    if (m_visible)
        return;
    ecore_x_window_show(m_winId);
    m_visible = true;
}

void X11Window::hide()
{
    if (m_visible)
        return;
    ecore_x_window_hide(m_winId);
    m_visible = false;
}

void X11Window::setVisible(bool on)
{
    if (on)
        show();
    else
        hide();
}

void X11Window::move(int x, int y)
{
    IntPoint newPos = IntPoint(x, y);
    if (geometry().location() == newPos)
        return;

    ecore_x_window_move(winId(), x, y);
    m_rect.setLocation(newPos);
}

void X11Window::resize(int width, int height)
{
    IntSize newSize = IntSize(width, height);

    if (size() == newSize)
        return;
    ecore_x_window_resize(winId(), width, height);
    m_rect.setSize(newSize);
}

void X11Window::setFrameRect(const IntRect& rect)
{
    if (geometry() == rect)
        return;
    ecore_x_window_move_resize(winId(), rect.x(), rect.y(), rect.width(), rect.height());
    m_rect = rect;
}

void X11Window::update(const IntRect& rect)
{
    ecore_x_window_area_expose(winId(), rect.x(), rect.y(), rect.width(), rect.height());
}

void X11Window::setFocus()
{
    ecore_x_window_focus(winId());
}

void X11Window::installEventFilter(X11Window* object)
{
    m_eventFilter = object;
}

void X11Window::processEvent(XEvent* xevent)
{
    bool handled = false;

    if (m_eventFilter)
        handled = m_eventFilter->x11Event(xevent);

    if (handled)
        return;

    x11Event(xevent);
}

bool X11Window::x11Event(XEvent* xevent)
{
    return false;
}

Eina_Bool onEcoreXEvent(void* object, int type, void* eventData)
{
    X11Window* win = static_cast<X11Window*>(object);

    XEvent* xevent = (XEvent*) eventData;

    if (xevent->type > 1 && xevent->xany.window == win->winId())
        win->processEvent(xevent);

    return ECORE_CALLBACK_RENEW;
}

