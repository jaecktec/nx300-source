/*
   Copyright (C) 2011 Samsung Electronics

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
#include "MainFrameScrollbarEfl.h"

#include <Evas.h>
#include <Edje.h>
#include <wtf/text/CString.h>

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)

using namespace WebCore;

namespace WebKit {

PassRefPtr<MainFrameScrollbarEfl> MainFrameScrollbarEfl::createNativeScrollbar(Evas_Object* ewkView, ScrollbarOrientation orientation)
{
    return adoptRef(new MainFrameScrollbarEfl(ewkView, orientation));
}

MainFrameScrollbarEfl::MainFrameScrollbarEfl(Evas_Object* view, ScrollbarOrientation orientation)
    : m_view(view)
#if ENABLE(TIZEN_WEBKIT2_THEME_WORKAROUND)
    , m_theme("/usr/share/edje/webkit.edj")
#endif
{
    ASSERT(m_view);

    m_object = edje_object_add(evas_object_evas_get(m_view));
    if (!m_object)
        return;

    const char* group = (orientation == HorizontalScrollbar)
        ? "scrollbar.horizontal" : "scrollbar.vertical";
    if (!edje_object_file_set(m_object, m_theme.utf8().data(), group)) {
        printf("edje_object_file_set is error\n");
        return;
    }
    evas_object_smart_member_add(m_object, m_view);
    evas_object_show(m_object);
}

MainFrameScrollbarEfl::~MainFrameScrollbarEfl()
{
    if (!m_object)
        evas_object_del(m_object);
}

void MainFrameScrollbarEfl::updateThumbPositionAndProportion()
{
    Edje_Message_Float_Set* message = static_cast<Edje_Message_Float_Set*>(alloca(sizeof(Edje_Message_Float) + sizeof(float)));
    message->count = 2;

    if (m_totalSize - m_visibleSize > 0)
        message->val[0] = m_position / static_cast<float>(m_totalSize - m_visibleSize);
    else
        message->val[0] = 0;
    if (m_totalSize > 0)
        message->val[1] = m_visibleSize / static_cast<float>(m_totalSize);
    else
        message->val[1] = 0;

    edje_object_message_send(m_object, EDJE_MESSAGE_FLOAT_SET, 0, message);
}

void MainFrameScrollbarEfl::setFrameRect(const WebCore::IntRect& rect)
{
    m_frameRect = rect;
    frameRectChanged();
}

void MainFrameScrollbarEfl::setPosition(int position)
{
    if (m_position != position) {
        m_position = position;
        updateThumbPositionAndProportion();
    }
}

void MainFrameScrollbarEfl::setProportion(int visibleSize, int totalSize)
{
    if (m_visibleSize != visibleSize || m_totalSize != totalSize) {
        m_visibleSize = visibleSize;
        m_totalSize = totalSize;
        updateThumbPositionAndProportion();
    }
}

void MainFrameScrollbarEfl::frameRectChanged()
{
    int x, y;
    evas_object_geometry_get(m_view, &x, &y, 0, 0);
    evas_object_move(m_object, x + m_frameRect.x(), y + m_frameRect.y());
    evas_object_resize(m_object, m_frameRect.width(), m_frameRect.height());
}

} // namespace WebKit
#endif
#endif
