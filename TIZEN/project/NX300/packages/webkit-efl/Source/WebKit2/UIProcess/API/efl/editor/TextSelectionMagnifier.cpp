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
#include "TextSelectionMagnifier.h"

#include "WebImage.h"
#include "ewk_util.h"
#include <Elementary.h>
#include <WebCore/IntRect.h>
#include <cairo.h>

using namespace WebCore;

namespace WebKit {

TextSelectionMagnifier::TextSelectionMagnifier(Evas_Object* object, WebPageProxy* page, PageClientImpl* pageClient)
    : m_object(object),
      m_image(0),
      m_width(300),
      m_height(100),
      m_page(page),
      m_pageClient(pageClient)
{
    m_popup = elm_ctxpopup_add(m_object);
    elm_object_style_set(m_popup, "pass_event");
    elm_ctxpopup_direction_priority_set(m_popup, ELM_CTXPOPUP_DIRECTION_UP, ELM_CTXPOPUP_DIRECTION_UP,
         ELM_CTXPOPUP_DIRECTION_UP, ELM_CTXPOPUP_DIRECTION_UP);
    elm_ctxpopup_content_set(m_popup, m_image);
}

TextSelectionMagnifier::~TextSelectionMagnifier()
{
    if (m_image)
        evas_object_del(m_image);
    evas_object_del(m_popup);
}

void TextSelectionMagnifier::update(const IntPoint& point)
{
    IntPoint scrollPosition = m_pageClient->scrollPosition();
    IntRect rect(scrollPosition.x() + point.x(), scrollPosition.y() + point.y(), m_width, m_height);

    // FIXME: It looks like createSnapshot() is buggy. Adjust below line when it's fixed.
    RefPtr<WebImage> webImage = m_page->createSnapshot(rect, m_pageClient->scaleFactor());
    RefPtr<cairo_surface_t> cairoSurface = webImage->bitmap()->createCairoSurface();

    if (m_image)
        evas_object_del(m_image);
    m_image = ewk_util_image_from_cairo_surface_add(evas_object_evas_get(m_object), cairoSurface.get());
    evas_object_size_hint_min_set(m_image, m_width, m_height);
    evas_object_resize(m_image, m_width, m_height);

    evas_object_image_fill_set(m_image, 0, 0, m_width, m_height);
    evas_object_image_filled_set(m_image, true);

    elm_ctxpopup_content_unset(m_popup);
    elm_ctxpopup_content_set(m_popup, m_image);
}

void TextSelectionMagnifier::show()
{
    evas_object_show(m_image);
    evas_object_show(m_popup);
}

void TextSelectionMagnifier::hide()
{
    evas_object_hide(m_image);
    evas_object_hide(m_popup);
}

void TextSelectionMagnifier::move(const IntPoint& point)
{
    evas_object_move(m_popup, point.x(), point.y());
}

bool TextSelectionMagnifier::isVisible()
{
    return evas_object_visible_get(m_popup);
}

} // namespace WebKit

#endif // TIZEN_WEBKIT2_TEXT_SELECTION
