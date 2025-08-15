/*
 * Copyright (C) 2011 Samsung Electronics
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 *
 */
#ifndef InspectorServerEfl_h
#define InspectorServerEfl_h

#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)

#include "PlatformString.h"
#if USE(SOUP)
#include <libsoup/soup.h>
#endif
#include <wtf/HashMap.h>

#define INSPECTOR_SERVER_PORT 9222

namespace WebCore {
class InspectorClientEfl;

class InspectorServerEfl {
public:
    // Singleton pattern
    static InspectorServerEfl* server();
    bool startServer(unsigned int);
    bool stopServer();
    unsigned int getServerPort();

    void registerClient(InspectorClientEfl*);
    void unregisterClient(InspectorClientEfl*);
    InspectorClientEfl* inspectorClientForPage(int);

    void webSocketConnected();
    void webSocketDisconnected();
    bool webSocketSend(const String& message);
#if ENABLE(GLIB_SUPPORT)
    static gboolean onHttpRequest(GIOChannel *source, GIOCondition condition, gpointer data);
    static gboolean onWebSocketRequest(GIOChannel *source, GIOCondition condition, gpointer data);
#endif
protected:
    InspectorServerEfl();
    ~InspectorServerEfl();

private:
    HashMap<int, InspectorClientEfl*> m_inspectorClients;
    int m_pageNumber;
    InspectorClientEfl* m_inspectorClient;
    char* m_buffer;
    int m_bufferSize;
    bool m_useHybi10Protocol;
#if ENABLE(GLIB_SUPPORT)
    GSocket *m_serverSocket;
    GIOChannel *m_serverChannel;
    guint m_serverSource;
    // FIXME : Not support multi-connection
    GSocket *m_clientSocket;
    GIOChannel *m_clientChannel;
    guint m_clientSource;
 #endif
};

}
#endif
#endif // InspectorServerEfl_h

