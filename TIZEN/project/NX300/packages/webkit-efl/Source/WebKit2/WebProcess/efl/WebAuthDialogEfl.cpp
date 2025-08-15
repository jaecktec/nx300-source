/*
 * Copyright (C) 2011 Igalia S.L.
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
 */

#include "config.h"
#include "WebAuthDialogEfl.h"

#include <libsoup/soup.h>
#include "WebProcess.h"
#include "WebProcessProxyMessages.h"

using namespace WebCore;
using namespace WebKit;

typedef struct {
    GObject parent;
} WebAuthDialog;

typedef struct {
    GObjectClass parent;
} WebAuthDialogClass;

typedef struct {
    SoupMessage* msg;
    SoupAuth* auth;
    SoupSession* session;
}WebAuthData;

typedef HashMap<uint64_t, WebAuthData*> WebAuthDataMap;

static void webAuthDialogSessionFeatureInit(SoupSessionFeatureInterface*, gpointer);

G_DEFINE_TYPE_WITH_CODE(WebAuthDialog, web_auth_dialog, G_TYPE_OBJECT,
                        G_IMPLEMENT_INTERFACE(SOUP_TYPE_SESSION_FEATURE,
                                              webAuthDialogSessionFeatureInit))

static void web_auth_dialog_class_init(WebAuthDialogClass*)
{
}

static void web_auth_dialog_init(WebAuthDialog*)
{
}

static WebAuthDataMap& webAuthDataMap()
{
    DEFINE_STATIC_LOCAL(WebAuthDataMap, webAuthDataMap, ());
    return webAuthDataMap;
}

static uint64_t generateWebAuthDataID()
{
    static uint64_t uniqueWebAuthDataID = 1;
    return uniqueWebAuthDataID++;
}

uint64_t addWebAuthData(WebAuthData* webAuthData)
{
    uint64_t webAuthDataID = generateWebAuthDataID();
    webAuthDataMap().set(webAuthDataID, webAuthData);
    return webAuthDataID;
}

WebAuthData* getWebAuthData(uint64_t webAuthDataID)
{
    return webAuthDataMap().get(webAuthDataID);
}

void removeWebAuthData(uint64_t webAuthDataID)
{
    WebAuthData* webAuthData = getWebAuthData(webAuthDataID);

    g_object_unref(webAuthData->msg);
    g_object_unref(webAuthData->session);
    g_object_unref(webAuthData->auth);
    free(webAuthData);

    return webAuthDataMap().remove(webAuthDataID);
}

void web_auth_dialog_authenticate(const char* username, const char* password, const bool responseResult, uint64_t webAuthDataID)
{
    WebAuthData* webAuthData = getWebAuthData(webAuthDataID);

    if (responseResult)
        soup_auth_authenticate(webAuthData->auth, username, password);

    soup_session_unpause_message(webAuthData->session, webAuthData->msg);
    removeWebAuthData(webAuthDataID);
}

static void sessionAuthenticate(SoupSession* session, SoupMessage* message, SoupAuth* auth, gboolean, gpointer)
{
    WebAuthData* webAuthData = static_cast<WebAuthData*>(calloc(1, sizeof(WebAuthData)));

    if (!webAuthData) {
        return;
    }

    soup_session_pause_message(session, message);
    // We need to make sure the message sticks around when pausing it.
    g_object_ref(message);
    g_object_ref(session);
    g_object_ref(auth);

    webAuthData->msg= message;
    webAuthData->auth = auth;
    webAuthData->session = session;
    uint64_t webAuthDataID = addWebAuthData(webAuthData);

    const char* realm = soup_auth_get_realm(webAuthData->auth);
    SoupURI* uri = soup_message_get_uri(webAuthData->msg);
    const char* host = soup_uri_get_host(uri);

    WebProcess::shared().connection()->send(Messages::WebProcessProxy::ShowAuthPopup(WTF::String::fromUTF8(realm), WTF::String::fromUTF8(host), webAuthDataID), 0);
}

static void attach(SoupSessionFeature*, SoupSession* session)
{
    g_signal_connect(session, "authenticate", G_CALLBACK(sessionAuthenticate), 0);
}

static void detach(SoupSessionFeature*, SoupSession* session)
{
    g_signal_handlers_disconnect_by_func(session, reinterpret_cast<gpointer>(sessionAuthenticate), 0);
}

static void webAuthDialogSessionFeatureInit(SoupSessionFeatureInterface* feature, gpointer)
{
    feature->attach = attach;
    feature->detach = detach;
}
