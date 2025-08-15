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
 */

#ifndef WebPopupMenuProxyEfl_h
#define WebPopupMenuProxyEfl_h

#include "WebPopupMenuProxy.h"

#include <Elementary.h>
#include <WebCore/IntRect.h>

typedef struct _Evas Evas;
typedef struct _Evas_Object Evas_Object;

namespace WebKit {

class WebPageProxy;

class WebPopupMenuProxyEfl : public WebPopupMenuProxy {
public:
    static PassRefPtr<WebPopupMenuProxyEfl> create(Evas_Object* webView, WebPopupMenuProxy::Client* client)
    {
        return adoptRef(new WebPopupMenuProxyEfl(webView, client));
    }
    ~WebPopupMenuProxyEfl();

    virtual void showPopupMenu(const WebCore::IntRect&, WebCore::TextDirection, double pageScaleFactor, const Vector<WebPopupItem>&, const PlatformPopupMenuData&, int32_t selectedIndex);
    virtual void hidePopupMenu();

private:
    WebPopupMenuProxyEfl(Evas_Object*, WebPopupMenuProxy::Client*);
    void shutdownRunLoop();

    static void menuItemActivated(void*, Evas_Object*, void*);
    static void listChanged(void*, Evas_Object*, void*);
    static void listClosed(void*, Evas_Object*, void*);

    Evas_Object* m_webView;
    Evas_Object* m_popup;
    bool m_popupVisible;
    int m_selectedIndex;
    Elm_Object_Item* m_firstItem;
};

} // namespace WebKit


#endif // WebPopupMenuProxyEfl_h
