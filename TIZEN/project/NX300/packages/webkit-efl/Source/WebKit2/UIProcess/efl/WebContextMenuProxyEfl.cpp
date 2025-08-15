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
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. AND ITS CONTRIBUTORS AS IS''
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
#include "WebContextMenuProxyEfl.h"

#include "WebContextMenuItemData.h"
#include "WebPageProxy.h"
#include "ewk_private.h"

#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
#include "TiledDrawingAreaProxy.h"
#include <Elementary.h>
#include "ewk_util.h"
#endif

#include <WebCore/ContextMenu.h>
#include <WebCore/NotImplemented.h>
#include <wtf/text/CString.h>

#include <stdio.h>

using namespace WebCore;

namespace WebKit {

WebContextMenuProxyEfl::WebContextMenuProxyEfl(Evas_Object* webView, WebPageProxy* page, PageClientImpl* pageClientImpl)
    : m_page(page)
    , m_pageClientImpl(pageClientImpl)
    , m_popupPosition()
#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
    , m_popup(0)
    , m_webView(webView)
    , m_items()
#endif
{
}

WebContextMenuProxyEfl::~WebContextMenuProxyEfl()
{
#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
    if (m_popup)
        evas_object_del(m_popup);
#endif
}

#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
void WebContextMenuProxyEfl::contextMenuItemSelectedCallback(void* data, Evas_Object* obj, void* eventInfo)
{
    WebContextMenuItemData itemData = *(static_cast<WebContextMenuItemData*>(data));
    WebContextMenuProxyEfl* menuProxy = static_cast<WebContextMenuProxyEfl*>(evas_object_data_get(obj, "WebContextMenuProxyEfl"));

    menuProxy->m_page->contextMenuItemSelected(itemData);

    evas_object_del(menuProxy->m_popup);
    menuProxy->m_popup = 0;
}

void WebContextMenuProxyEfl::createEflMenu(const Vector<WebContextMenuItemData>& items)
{
    if (m_popup)
        evas_object_del(m_popup);

    Evas_Object* topWidget = elm_object_top_widget_get(elm_object_parent_widget_get(m_webView));
    if (!topWidget)
        topWidget = m_webView;

    m_popup = elm_ctxpopup_add(topWidget);
    if (!m_popup)
        return;

    m_items = items;
    for (int i = 0; i < m_items.size(); i++) {
        evas_object_data_set(m_popup, "WebContextMenuProxyEfl", this);
        if (!m_items.at(i).title().isEmpty()
            && !(m_items.at(i).action() == ContextMenuItemTagPaste && !ewk_util_number_of_clipboard_items_get(topWidget)))
            elm_ctxpopup_item_append(m_popup, m_items.at(i).title().utf8().data(), 0,
                                     contextMenuItemSelectedCallback, &(m_items.at(i)));
    }
}

static void contextMenuPopupDismissedCallback(void* data, Evas_Object* obj, void* eventInfo)
{
}
#else
void WebContextMenuProxyEfl::createEflMenu()
{
    notImplemented();
}
#endif

void WebContextMenuProxyEfl::showContextMenu(const WebCore::IntPoint& position, const Vector<WebContextMenuItemData>& items)
{
#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
    createEflMenu(items);

    if (m_popup) {
        int webViewX, webViewY;
        evas_object_geometry_get(m_webView, &webViewX, &webViewY, 0, 0);
        IntPoint popupPosition = position;
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
        if (m_pageClientImpl) {
            popupPosition.scale(m_pageClientImpl->scaleFactor(), m_pageClientImpl->scaleFactor());
            IntPoint scrollPosition = m_pageClientImpl->scrollPosition();
            popupPosition.move(-scrollPosition.x(), -scrollPosition.y());
        }
#endif

#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
        if ( m_pageClientImpl->isTextSelectionContextMenu()) {
            elm_object_style_set(m_popup, "extended/entry/pass_event");
            elm_ctxpopup_horizontal_set(m_popup, EINA_TRUE);
            elm_ctxpopup_direction_priority_set(m_popup, ELM_CTXPOPUP_DIRECTION_UP, ELM_CTXPOPUP_DIRECTION_UP, ELM_CTXPOPUP_DIRECTION_UP, ELM_CTXPOPUP_DIRECTION_UP);
            m_pageClientImpl->setIsTextSelectionContextMenu(false);
        }
#endif

        evas_object_move(m_popup, popupPosition.x() + webViewX, popupPosition.y() + webViewY);
        evas_object_show(m_popup);

        evas_object_smart_callback_add(m_popup, "dismissed", contextMenuPopupDismissedCallback, this);
    }
#else
    createEflMenu();
    notImplemented();
#endif
}

void WebContextMenuProxyEfl::hideContextMenu()
{
#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
    if (m_popup)
        evas_object_hide(m_popup);
#else
    notImplemented();
#endif
}

} // namespace WebKit
