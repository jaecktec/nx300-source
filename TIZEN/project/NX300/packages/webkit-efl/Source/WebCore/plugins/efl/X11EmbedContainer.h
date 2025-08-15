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

#ifndef X11EmbedContainer_h
#define X11EmbedContainer_h

#include "PluginView.h"
#include "X11Window.h"

#include <wtf/OwnPtr.h>
#include <wtf/Vector.h>

class X11EmbedContainer;
class X11Window;

class X11EmbedContainer : public X11Window {
public:
    X11EmbedContainer(Evas* evas, WebCore::PluginView* view);
    virtual ~X11EmbedContainer();

    WinId rootWindow();

    WinId client() { return m_client; }
    void setClient(WinId client)
    {
        m_client = client;
        if (client)
            m_clientWindow = adoptPtr(X11Window::adopt(client));
    }

    void accept(WinId client);
    void reject(WinId client);

    void moveInputFocusToProxy();
    bool x11Event(XEvent* event);

    void setFrameRect(const WebCore::IntRect& rect);

    void resize(int width, int height);

    void show();
    void hide();

    void setFocus();
    bool hasFocus();
    bool isActive();

private:
    bool m_active;
    WinId m_client;

    WebCore::PluginView* m_pluginView;
    OwnPtr<X11Window> m_focusProxy;
    OwnPtr<X11Window> m_clientWindow;
};

#endif // X11EmbedContainer_h
