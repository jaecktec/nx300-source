/*
 * Copyright (C) 2011 Samsung Electronics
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
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. AND ITS CONTRIBUTORS ``AS IS''
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL APPLE INC. OR ITS CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "WebPopupMenuProxyEfl.h"

#include "NativeWebMouseEvent.h"
#include "WebPopupItem.h"
#include "ewk_private.h"

#include <wtf/text/CString.h>

using namespace WebCore;

namespace WebKit {

WebPopupMenuProxyEfl::WebPopupMenuProxyEfl(Evas_Object* webView, WebPopupMenuProxy::Client* client)
    : WebPopupMenuProxy(client)
    , m_webView(webView)
    , m_popup(0)
    , m_popupVisible(false)
    , m_firstItem(0)
{
}

WebPopupMenuProxyEfl::~WebPopupMenuProxyEfl()
{
    if (m_popup)
        evas_object_del(m_popup);
}

void WebPopupMenuProxyEfl::menuItemActivated(void* data, Evas_Object* obj, void* event_info)
{
    WebPopupMenuProxyEfl* self = static_cast<WebPopupMenuProxyEfl*>(data);
    Elm_Object_Item* selected = elm_list_selected_item_get(obj);
    void* it;

    const Eina_List* l;
    const Eina_List* items;
    Elm_Object_Item* currentItem = self->m_firstItem;
    int i = 0;
    items = elm_list_items_get(obj);
    EINA_LIST_FOREACH(items, l, it) {
        if(currentItem == selected)
            break;

        currentItem = elm_list_item_next(currentItem);
        i++;
    }
    self->m_selectedIndex = i;
    self->m_client->valueChangedForPopupMenu(self, i);
}

void WebPopupMenuProxyEfl::listChanged(void* data, Evas_Object* obj, void* event_info)
{
    WebPopupMenuProxyEfl* self = static_cast<WebPopupMenuProxyEfl*>(data);
    self->m_client->valueChangedForPopupMenu(self, self->m_selectedIndex);
    self->hidePopupMenu();
    self->invalidate();
}

void WebPopupMenuProxyEfl::listClosed(void* data, Evas_Object* obj, void* event_info)
{
    WebPopupMenuProxyEfl* self = static_cast<WebPopupMenuProxyEfl*>(data);
    self->m_client->valueChangedForPopupMenu(self, self->m_selectedIndex);
    self->hidePopupMenu();
    ewk_view_picker_content_set(self->m_webView, 0);
    self->invalidate();
}

void WebPopupMenuProxyEfl::showPopupMenu(const IntRect&, TextDirection, double, const Vector<WebPopupItem>& items, const PlatformPopupMenuData&, int32_t selectedIndex)
{
    if (m_popup)
        evas_object_del(m_popup);

    m_selectedIndex = selectedIndex;

    m_popup = elm_list_add(m_webView);
    evas_object_size_hint_weight_set(m_popup, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(m_popup, EVAS_HINT_FILL, EVAS_HINT_FILL);
    for (int index = 0; index < items.size(); index++) {
        Elm_Object_Item* item = elm_list_item_append(m_popup, items[index].m_text.utf8().data(), 0, 0, 0, 0);
        if (index == 0)
            m_firstItem = item;
        if (index == selectedIndex)
            elm_list_item_selected_set(item, EINA_TRUE);
    }
    evas_object_smart_callback_add(m_popup, "selected", menuItemActivated, this);
    evas_object_smart_callback_add(m_popup, "picker,changed", listChanged, this);
    evas_object_smart_callback_add(m_popup, "picker,closed", listClosed, this);
    elm_object_focus_allow_set(m_popup, EINA_FALSE);

    ewk_view_picker_content_set(m_webView, m_popup);
    evas_object_show(m_popup);
    m_popupVisible = true;
}

void WebPopupMenuProxyEfl::hidePopupMenu()
{
    if (!m_popupVisible)
        return;
    m_popupVisible = false;
    evas_object_smart_callback_del(m_popup, "selected", menuItemActivated);
    evas_object_smart_callback_del(m_popup, "picker,changed", listChanged);
    evas_object_smart_callback_del(m_popup, "picker,closed", listClosed);
    evas_object_del(m_popup);
    m_popup = 0;
    m_firstItem = 0;
}

void WebPopupMenuProxyEfl::shutdownRunLoop()
{
}

} // namespace WebKit
