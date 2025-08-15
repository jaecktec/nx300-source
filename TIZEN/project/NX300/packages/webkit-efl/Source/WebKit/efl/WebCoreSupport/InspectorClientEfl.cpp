/*
 *  Copyright (C) 2008 INdT - Instituto Nokia de Tecnologia
 *  Copyright (C) 2009-2010 ProFUSION embedded systems
 *  Copyright (C) 2009-2011 Samsung Electronics
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "config.h"
#include "InspectorClientEfl.h"

#include "NotImplemented.h"
#include "PlatformString.h"
#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
#include "ewk_private.h"
#include "FrameView.h"
#include "InspectorController.h"
#include "InspectorServerEfl.h"
#include <Ecore_Evas.h>
#endif

using namespace WebCore;

namespace WebCore {

#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
InspectorClientEfl::InspectorClientEfl(Evas_Object* WebView)
    : m_inspectedView(WebView)
    , m_remoteFrontend(false)
    , m_controller(0)
{
    InspectorServerEfl::server()->registerClient(this);
}

InspectorClientEfl::~InspectorClientEfl()
{
}

void InspectorClientEfl::attachRemoteFrontend()
{
    m_controller = ewk_view_core_page_get(m_inspectedView)->inspectorController();
    if (m_controller)
        m_controller->connectFrontend();
    m_remoteFrontend = true;
}

void InspectorClientEfl::detachRemoteFrontend()
{
    if (m_controller)
        m_controller->disconnectFrontend();
    m_remoteFrontend = false;
}
#endif

void InspectorClientEfl::inspectorDestroyed()
{
#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    InspectorServerEfl::server()->unregisterClient(this);
#endif

    delete this;
}

void InspectorClientEfl::openInspectorFrontend(InspectorController*)
{
    notImplemented();
}

void InspectorClientEfl::closeInspectorFrontend()
{
    notImplemented();
}

void InspectorClientEfl::bringFrontendToFront()
{
    notImplemented();
}

void InspectorClientEfl::highlight()
{
#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    hideHighlight();
#else
    notImplemented();
#endif
}

void InspectorClientEfl::hideHighlight()
{
#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    Evas_Coord width, height;
    Evas_Object* ewkFrame = ewk_view_frame_main_get(m_inspectedView);

    if (ewkFrame && ewk_frame_contents_size_get(ewkFrame, &width, &height)) {
        WebCore::IntRect rect(0, 0, width, height);

        WebCore::Frame* mainFrame = ewk_view_core_page_get(m_inspectedView)->mainFrame();
        if (mainFrame)
            mainFrame->view()->invalidateRect(rect);
    }
#else
    notImplemented();
#endif
}

void InspectorClientEfl::populateSetting(const String&, String*)
{
    notImplemented();
}

void InspectorClientEfl::storeSetting(const String&, const String&)
{
    notImplemented();
}

#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
bool InspectorClientEfl::sendMessageToFrontend(const String& message)
#else
bool InspectorClientEfl::sendMessageToFrontend(const String&)
#endif
{
#if ENABLE(TIZEN_REMOTE_WEB_INSPECTOR)
    if (m_remoteFrontend)
        return InspectorServerEfl::server()->webSocketSend(message);
    return false;
#else
    notImplemented();
    return false;
#endif
}

}
