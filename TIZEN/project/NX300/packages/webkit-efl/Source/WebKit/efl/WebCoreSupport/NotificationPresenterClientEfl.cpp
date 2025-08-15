/*
 *  Copyright (C) 2011 Samsung Electronics
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public License
 *  along with this library; see the file COPYING.LIB.  If not, write to
 *  the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 *  Boston, MA 02110-1301, USA.
 */

#include "config.h"
#include "NotificationPresenterClientEfl.h"

#if ENABLE(NOTIFICATIONS)
#include "NotImplemented.h"
#if ENABLE(TIZEN_NOTIFICATION)
#include "ewk_private.h"
#include "ScriptExecutionContext.h"
#include "SecurityOrigin.h"
#endif

namespace WebCore {

#if ENABLE(TIZEN_NOTIFICATION)
NotificationPresenterClientEfl::NotificationPresenterClientEfl(Evas_Object* view)
    : m_view(view)
{
}
#endif

NotificationPresenterClientEfl::NotificationPresenterClientEfl()
{
}

NotificationPresenterClientEfl::~NotificationPresenterClientEfl()
{
}

bool NotificationPresenterClientEfl::show(Notification* notification)
{
#if ENABLE(TIZEN_NOTIFICATION)
    if (notification->isHTML())
        ewk_view_notification_html_show(m_view, notification);
    else
        ewk_view_notification_show(m_view, notification);

    m_notifications.add(notification);

    return true;
#else
    notImplemented();
    return false;
#endif
}

void NotificationPresenterClientEfl::cancel(Notification* notification)
{
#if ENABLE(TIZEN_NOTIFICATION)
    ewk_view_notification_cancel(m_view, notification);
    m_notifications.remove(notification);

    return;
#else
    notImplemented();
#endif
}

void NotificationPresenterClientEfl::notificationObjectDestroyed(Notification* notification)
{
#if ENABLE(TIZEN_NOTIFICATION)
    m_notifications.remove(notification);
    return;
#else
    notImplemented();
#endif
}

void NotificationPresenterClientEfl::notificationControllerDestroyed()
{
    notImplemented();
}

void NotificationPresenterClientEfl::requestPermission(ScriptExecutionContext* context, PassRefPtr<VoidCallback> callback)
{
#if ENABLE(TIZEN_NOTIFICATION)
    if (m_cachedPermissions.find(context->securityOrigin()->toString()) == m_cachedPermissions.end()) {
        m_callback = callback;
        ewk_view_notification_request_permission(m_view, context->securityOrigin()->toString().utf8().data());
    }

    return;
#else
    notImplemented();
#endif
}

NotificationPresenter::Permission NotificationPresenterClientEfl::checkPermission(ScriptExecutionContext* context)
{
#if ENABLE(TIZEN_NOTIFICATION)
    if (!m_cachedPermissions.size())
        return PermissionDenied;

    if (m_cachedPermissions.find(context->securityOrigin()->toString()) == m_cachedPermissions.end())
        return PermissionDenied;

    return PermissionAllowed;
#else
    notImplemented();
    return PermissionDenied;
#endif
}

void NotificationPresenterClientEfl::cancelRequestsForPermission(ScriptExecutionContext* context)
{
    notImplemented();
}

#if ENABLE(TIZEN_NOTIFICATION)
void NotificationPresenterClientEfl::makePermissionCache(char** domains, int size)
{
    for (int i = 0; i < size; ++i) {
        String domain(domains[i]);
        m_cachedPermissions.add(domain);
    }
}

void NotificationPresenterClientEfl::permittedCallbackCall(const char* domain)
{
    String permittedDomain(domain);

    m_cachedPermissions.add(permittedDomain);
    m_callback.get()->handleEvent();
}

void NotificationPresenterClientEfl::notificationDisplayed(Notification* notification)
{
    sendEvent(notification, eventNames().displayEvent);
}

void NotificationPresenterClientEfl::notificationClicked(Notification* notification)
{
    sendEvent(notification, eventNames().clickEvent);
}

void NotificationPresenterClientEfl::notificationClosed(Notification* notification)
{
    sendEvent(notification, eventNames().closeEvent);
    m_notifications.remove(notification);
}

void NotificationPresenterClientEfl::notificationError(Notification* notification)
{
    sendEvent(notification, eventNames().errorEvent);
    m_notifications.remove(notification);
}

void NotificationPresenterClientEfl::sendEvent(Notification* notification, const AtomicString& eventName)
{
    if (notification->scriptExecutionContext())
        notification->dispatchEvent(Event::create(eventName, false, true));
}
#endif

}
#endif
