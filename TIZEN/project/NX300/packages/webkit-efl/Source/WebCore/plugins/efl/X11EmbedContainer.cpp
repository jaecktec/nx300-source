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
#include "X11EmbedContainer.h"

#include "PluginView.h"
#include "X11Window.h"

#include <X11/X.h>
#include <X11/Xlib.h>

#define KeyPress     2
#define KeyRelease   3
#define FocusIn      9
#define FocusOut    10

#define ATOM(name) ecore_x_atom_get(#name)

using namespace std;
using namespace WTF;
using namespace WebCore;

class X11EmbedEventHandler;

static unsigned int xembedVersion = 0;
static unsigned int xembedMapped = (1 << 0);
static void sendXEmbedMessage(WinId , Display* , long , long detail = 0, long data1 = 0, long data2 = 0);

enum X11EmbedMessageType {
    XEMBED_EMBEDDED_NOTIFY = 0,
    XEMBED_WINDOW_ACTIVATE = 1,
    XEMBED_WINDOW_DEACTIVATE = 2,
    XEMBED_REQUEST_FOCUS = 3,
    XEMBED_FOCUS_IN = 4,
    XEMBED_FOCUS_OUT = 5,
    XEMBED_FOCUS_NEXT = 6,
    XEMBED_FOCUS_PREV = 7,
    /* 8-9 were used for XEMBED_GRAB_KEY/XEMBED_UNGRAB_KEY */
    XEMBED_MODALITY_ON = 10,
    XEMBED_MODALITY_OFF = 11,
    XEMBED_REGISTER_ACCELERATOR = 12,
    XEMBED_UNREGISTER_ACCELERATOR = 13,
    XEMBED_ACTIVATE_ACCELERATOR = 14
};

enum X11EmbedFocusInDetail {
    XEMBED_FOCUS_CURRENT = 0,
    XEMBED_FOCUS_FIRST = 1,
    XEMBED_FOCUS_LAST = 2
};

X11EmbedContainer::X11EmbedContainer(Evas* evas, PluginView* view)
    : X11Window(evas)
    , m_active(false)
    , m_client(0)
    , m_pluginView(view)
{
    // implement the focus proxy as in the spec, offscreen
    m_focusProxy = adoptPtr(new X11Window(winId(), IntRect(-1, -1, 1, 1)));
    m_focusProxy->installEventFilter(this);
    m_focusProxy->show();

    ecore_x_window_background_color_set(winId(), 65535, 65535, 65535);

    // Change the event filter for the events we would like to receive
    XSelectInput(x11Info()->display(), winId(),
            KeyPressMask | KeyReleaseMask
            | ButtonPressMask | ButtonReleaseMask | ButtonMotionMask
            | KeymapStateMask
            | PointerMotionMask
            | EnterWindowMask | LeaveWindowMask
            | FocusChangeMask
            | ExposureMask
            | StructureNotifyMask
            | SubstructureNotifyMask);

    XFlush(x11Info()->display());
}

X11EmbedContainer::~X11EmbedContainer()
{
    setVisible(false);

    if (client()) {
        XUnmapWindow(x11Info()->display(), client());
        XReparentWindow(x11Info()->display(), client(), rootWindow(), 0, 0);
    }
}

void X11EmbedContainer::moveInputFocusToProxy()
{
    if (hasFocus())
        return;

    XSetInputFocus(x11Info()->display(), m_focusProxy->winId(), RevertToParent, x11Info()->x11Time());
}

void X11EmbedContainer::accept(WinId client)
{
    setClient(client);
    m_clientWindow->installEventFilter(this);

    XAddToSaveSet(x11Info()->display(), client); // avoid client from crashing along with us

    unsigned int version = 0; // latest version of the spec

    int nitems = 0;
    unsigned char *data = 0;
    unsigned int clientVersion = 0;

    static Atom atom = ATOM(_XEMBED_INFO);

    if (ecore_x_window_prop_property_get(client, atom, atom, 2, &data, &nitems)) {
        unsigned int *prop = (unsigned int *) data;

        if (nitems >= 2)
            clientVersion = prop[0];
        free(data);
    }

    // Ask the client for its minimum size.
    IntSize minSizeHint;
    XSizeHints sizeHint;
    long unused;
    if (XGetWMNormalHints(x11Info()->display(), client, &sizeHint, &unused) && (sizeHint.flags & PMinSize))
        minSizeHint = IntSize(sizeHint.min_width, sizeHint.min_height);
    else
        minSizeHint = IntSize(0, 0);

    unsigned int minVersion = version > clientVersion ? clientVersion : version;

    sendXEmbedMessage(client, x11Info()->display(), XEMBED_EMBEDDED_NOTIFY, 0, winId(), minVersion);

    XMapWindow(x11Info()->display(), client);

    resize(max(size().width(), minSizeHint.width()), max(size().height(), minSizeHint.height()));
}

void X11EmbedContainer::reject(WinId client)
{
    XRemoveFromSaveSet(x11Info()->display(), client);
    XReparentWindow(x11Info()->display(), client, rootWindow(), 0, 0);
}

void X11EmbedContainer::show()
{
    X11Window::show();

    // signal map
    if (client()) {
        unsigned int data[] = {xembedVersion, xembedMapped};
        XChangeProperty(x11Info()->display(), client(), ATOM(_XEMBED_INFO), ATOM(_XEMBED_INFO), 32,
            PropModeReplace, (unsigned char *) data, 2);
    }
}

void X11EmbedContainer::hide()
{
    X11Window::hide();

    // signal unmap
    if (client()) {
        unsigned int data[] = {xembedVersion, xembedMapped};
        XChangeProperty(x11Info()->display(), client(), ATOM(_XEMBED_INFO), ATOM(_XEMBED_INFO), 32,
            PropModeReplace, (unsigned char *) data, 2);
    }
    m_active = false;
}

void X11EmbedContainer::resize(int width, int height)
{
    X11Window::resize(width, height);
    if (client())
        XResizeWindow(x11Info()->display(), client(), width, height);
}

void X11EmbedContainer::setFrameRect(const IntRect& rect)
{
    X11Window::setFrameRect(rect);
    if (client())
        XMoveResizeWindow(x11Info()->display(), client(), 0, 0, rect.width(), rect.height());
}

void X11EmbedContainer::setFocus()
{
    moveInputFocusToProxy();
    m_active = true;
}

bool X11EmbedContainer::hasFocus()
{
    WinId focused;
    int revertTo;
    XGetInputFocus(x11Info()->display(), &focused, &revertTo);

    return focused == m_focusProxy->winId();
}

bool X11EmbedContainer::isActive()
{
    return m_active;
}

WinId X11EmbedContainer::rootWindow()
{
    return DefaultRootWindow(x11Info()->display());
}

bool X11EmbedContainer::x11Event(XEvent* event)
{
    // we subscribe to events directly from the client as well
    // in order to pick up wheel events.
    if (event->xany.window == client()) {
        switch (event->type) {
        case ButtonPress:
#if !ENABLE(TIZEN_NPAPI) && ENABLE(NETSCAPE_PLUGIN_API)
            m_pluginView->dispatchWheelEvent(event);
#endif
            break;
        case ButtonRelease:
            break;
        }
        return true;
    }

    switch (event->type) {
    case FocusIn:
        break;
    case FocusOut:
        // when our proxy gain focus, the container actually
        // looses it, so only deactivate when the proxy looses
        // focus.
        if (event->xany.window != m_focusProxy->winId())
            break;

        sendXEmbedMessage(client(), x11Info()->display(), XEMBED_FOCUS_OUT);
        m_active = false;
        break;
    case LeaveNotify:
        sendXEmbedMessage(client(), x11Info()->display(), XEMBED_WINDOW_DEACTIVATE);
        if (!m_active)
            ecore_x_window_focus(ecore_x_window_parent_get(winId()));

        XUngrabButton(x11Info()->display(), 4, AnyModifier, client());
        XUngrabButton(x11Info()->display(), 5, AnyModifier, client());
        break;
    case EnterNotify:
        sendXEmbedMessage(client(), x11Info()->display(), XEMBED_WINDOW_ACTIVATE);
        moveInputFocusToProxy();

        XGrabButton(x11Info()->display(), 4, AnyModifier, client(), false,
                ButtonPressMask, GrabModeAsync, GrabModeAsync, 0L, 0L);
        XGrabButton(x11Info()->display(), 5, AnyModifier, client(), false,
                ButtonPressMask, GrabModeAsync, GrabModeAsync, 0L, 0L);
        break;
    case KeyPress:
    case KeyRelease:
        if (client() && isActive())
            event->xkey.window = client();
        else
            event->xkey.window = ecore_x_window_parent_get(winId());

        XSendEvent(x11Info()->display(), event->xkey.window, false, NoEventMask, event);
        XSync(x11Info()->display(), false);
        break;
    case CreateNotify:
        if (client())
            reject(event->xcreatewindow.window);
        else
            accept(event->xcreatewindow.window);
        break;
    case DestroyNotify:
        // client goes away
        if (event->xdestroywindow.window == client()) {
            setClient(0);
            setFrameRect(IntRect(-1, -1, 1, 1));
        }
        break;
    case ReparentNotify:
        // the client reparents itself out of us, wants to leave us
        if (event->xreparent.window == client() && event->xreparent.parent != winId()) {
            setClient(0);
            setFrameRect(IntRect(-1, -1, 1, 1));
        } else if (event->xreparent.parent == winId()) { // the client reparents itself into us
            if (client())
                reject(event->xreparent.window);
            else
                accept(event->xreparent.window);
        }
        break;
    case ClientMessage:
        if (event->xclient.message_type != ATOM(_XEMBED))
            break;

        // not for us, ignore
        if (event->xclient.window != winId())
            break;

        switch (event->xclient.data.l[1]) {
        case XEMBED_REQUEST_FOCUS:
            m_pluginView->setFocus(true);
            sendXEmbedMessage(client(), x11Info()->display(), XEMBED_FOCUS_IN, XEMBED_FOCUS_CURRENT);
            break;
        case XEMBED_FOCUS_NEXT:
            // Client sends this event when it received a tab
            // forward and was at the end of its focus chain. If
            // we are the only widget in the focus chain, we send
            // ourselves a FocusOut event.
            break;
        case XEMBED_FOCUS_PREV:
            // Client sends this event when it received a backtab
            // and was at the start of its focus chain. If we are
            // the only widget in the focus chain, we send
            // ourselves a FocusOut event.
            break;
        }
        break;
    }
    return false;
}

void sendXEmbedMessage(WinId window, Display* display, long message, long detail, long data1, long data2)
{
    XEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.xclient.type = ClientMessage;
    ev.xclient.window = window;
    ev.xclient.message_type = ATOM(_XEMBED_INFO);
    ev.xclient.format = 32;
    ev.xclient.data.l[0] = ecore_x_current_time_get();
    ev.xclient.data.l[1] = message;
    ev.xclient.data.l[2] = detail;
    ev.xclient.data.l[3] = data1;
    ev.xclient.data.l[4] = data2;
    XSendEvent(display, window, false, NoEventMask, &ev);
    XSync(display, false);
}

