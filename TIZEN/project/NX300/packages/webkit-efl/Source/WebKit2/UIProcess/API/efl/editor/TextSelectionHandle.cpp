/*
 * Copyright (C) 2012 Samsung Electronics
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

#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
#include "TextSelectionHandle.h"

#include <Edje.h>

using namespace WebCore;

namespace WebKit {

Ecore_Job* TextSelectionHandle::s_job = 0;

TextSelectionHandle::TextSelectionHandle(Evas_Object* object, const String& theme, const String& path, bool isLeft, TextSelection* textSelection)
    : m_isLeft(isLeft),
      m_textSelection(textSelection),
      m_position(IntPoint(0, 0))
{
    Evas* evas = evas_object_evas_get(object);
    m_icon = edje_object_add(evas);
    if (!m_icon)
        return;
    if (!edje_object_file_set(m_icon, theme.utf8().data(), path.utf8().data()))
        return;
    edje_object_signal_emit(m_icon, "elm,action,focus", "elm");
    edje_object_signal_emit(m_icon, "elm,state,bottom", "elm");
    evas_object_smart_member_add(m_icon, object);

    evas_object_propagate_events_set(m_icon, false);
    evas_object_event_callback_add(m_icon, EVAS_CALLBACK_MOUSE_DOWN, mouseDown, this);
    evas_object_event_callback_add(m_icon, EVAS_CALLBACK_MOUSE_MOVE, mouseMove, this);
    evas_object_event_callback_add(m_icon, EVAS_CALLBACK_MOUSE_UP, mouseUp, this);
}

TextSelectionHandle::~TextSelectionHandle()
{
    evas_object_event_callback_del(m_icon, EVAS_CALLBACK_MOUSE_DOWN, mouseDown);
    evas_object_event_callback_del(m_icon, EVAS_CALLBACK_MOUSE_MOVE, mouseMove);
    evas_object_event_callback_del(m_icon, EVAS_CALLBACK_MOUSE_UP, mouseUp);
    evas_object_del(m_icon);
    if (s_job) {
        ecore_job_del(s_job);
        s_job = 0;
    }
}

void TextSelectionHandle::move(const IntPoint& point)
{
    evas_object_move(m_icon, point.x(), point.y());
    m_position = point;
}

void TextSelectionHandle::show()
{
    evas_object_show(m_icon);
}

void TextSelectionHandle::hide()
{
    evas_object_hide(m_icon);
}

// callbacks
void TextSelectionHandle::mouseDown(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    Evas_Event_Mouse_Down* event = static_cast<Evas_Event_Mouse_Down*>(eventInfo);
    TextSelectionHandle* handle = static_cast<TextSelectionHandle*>(data);

    handle->setMousePosition(IntPoint(event->canvas.x, event->canvas.y));
    handle->m_textSelection->handleMouseDown(handle, handle->m_mousePosition);
}

void TextSelectionHandle::mouseMove(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    Evas_Event_Mouse_Move* event = static_cast<Evas_Event_Mouse_Move*>(eventInfo);
    TextSelectionHandle* handle = static_cast<TextSelectionHandle*>(data);

    if (!handle->m_textSelection->isMagnifierVisible())
        return;

    handle->setMousePosition(IntPoint(event->cur.canvas.x, event->cur.canvas.y));

    if (!s_job)
       s_job = ecore_job_add(update, data);
}

void TextSelectionHandle::mouseUp(void* data, Evas*, Evas_Object*, void* eventInfo)
{
    TextSelectionHandle* handle = static_cast<TextSelectionHandle*>(data);
    handle->m_textSelection->handleMouseUp(handle, handle->m_mousePosition);
}

// job
void TextSelectionHandle::update(void* data)
{
    TextSelectionHandle* handle = static_cast<TextSelectionHandle*>(data);
    handle->m_textSelection->handleMouseMove(handle, handle->m_mousePosition);
    TextSelectionHandle::s_job = 0;
}

} // namespace WebKit

#endif // TIZEN_WEBKIT2_TEXT_SELECTION
