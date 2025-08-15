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

#ifndef X11Window_h
#define X11Window_h

#include "IntRect.h"
#include "PluginPackage.h"

#include <Ecore.h>
#include <Ecore_X.h>
#include <Evas.h>

typedef Window WinId;

class X11Info {
public:
    Display* display() { return (Display*) ecore_x_display_get(); }
    Visual* visual() { return (Visual*) m_att.visual; }
    unsigned int depth() { return m_att.depth; }
    Colormap colormap() { return m_att.colormap; }
    unsigned int x11Time() { return ecore_x_current_time_get(); }

private:
    X11Info(WinId owner)
    {
        m_owner = owner;
        ecore_x_window_attributes_get(owner, &m_att);
        m_att.colormap = DefaultColormap(display(), DefaultScreen(display()));
    }
    WinId m_owner;
    Ecore_X_Window_Attributes m_att;
    friend class X11Window;
};

class X11Window {
public:
    X11Window(Evas *evas, WebCore::IntRect geometry = WebCore::IntRect(0, 0, 32, 32));
    X11Window(WinId parent, WebCore::IntRect geometry = WebCore::IntRect(0, 0, 32, 32));
    ~X11Window();

    static X11Window* adopt(WinId id);

    X11Info* x11Info()
    {
        if (!m_x11Info)
            m_x11Info = new X11Info(m_winId);
        return m_x11Info;
    }

    WebCore::IntSize size() { return m_rect.size(); }
    WebCore::IntRect geometry() { return m_rect; }

    void installEventFilter(X11Window* object);
    void processEvent(XEvent* xevent);
    virtual bool x11Event(XEvent* event);

    virtual void setFrameRect(const WebCore::IntRect& rect);

    virtual void move(int x, int y);
    virtual void resize(int width, int height);

    virtual void update(const WebCore::IntRect& rect);

    virtual void show();
    virtual void hide();
    void setVisible(bool on);
    virtual void setFocus();

    WinId winId() { return m_winId; }

protected:
    X11Window();
    void init(WinId parent, WebCore::IntRect& geometry);
    void acceptEventType(int type);

    WinId m_winId;
    X11Info* m_x11Info;
    bool m_visible;
    WebCore::IntRect m_rect;
    X11Window* m_eventFilter;
    Ecore_Event_Handler* m_XEventHandler;
    bool m_adopted;
};


#endif // X11Window_h
