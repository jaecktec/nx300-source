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
#include "TextSelection.h"

#include "EditorState.h"
#include <WebCore/NotImplemented.h>

#include "NativeWebMouseEvent.h"

using namespace WebCore;

namespace WebKit {

TextSelection::TextSelection(Evas_Object* viewWidget, WebPageProxy* page, PageClientImpl* pageClient)
      : m_object(viewWidget),
        m_page(page),
        m_pageClient(pageClient),
        m_isLongTap(false),
        m_isContextMenu(false)
{
    ASSERT(viewWidget);
    static const String themePath = "/usr/share/elementary/themes/blue-hd.edj";
    m_leftHandle = new TextSelectionHandle(m_object, themePath, "elm/entry/selection/block_handle_left", true, this);
    m_rightHandle = new TextSelectionHandle(m_object, themePath, "elm/entry/selection/block_handle_right", false, this);
    m_magnifier = new TextSelectionMagnifier(m_object, page, pageClient);
}

TextSelection::~TextSelection()
{
    delete m_leftHandle;
    delete m_rightHandle;
    delete m_magnifier;
}

void TextSelection::update()
{
    EditorState editorState = m_page->editorState();
    if (editorState.selectionIsRange || editorState.isContentEditable) {
        if (isLongTap())
            showMagnifier();
        else {
            if (editorState.selectionIsRange) {
                updateHandlers();
                showMagnifier();
            }
        }
    } else
        hide();
}

void TextSelection::clear()
{
    m_page->executeEditCommand("Unselect");
}

void TextSelection::hide()
{
    hideHandlers();
    hideMagnifier();
}

void TextSelection::updateHandlers()
{
    WebCore::IntRect leftRect, rightRect;
    if (!m_page->focusedFrame()->getSelectionHandlers(leftRect, rightRect)) {
        clear();
        return;
    }

    WebCore::IntPoint leftPoint(leftRect.x(), leftRect.y() + leftRect.height());
    WebCore::IntPoint rightPoint(rightRect.x() + rightRect.width(), rightRect.y() + rightRect.height());

    m_leftHandle->move(viewPointToEvasPoint(leftPoint));
    m_leftHandle->show();

    m_rightHandle->move(viewPointToEvasPoint(rightPoint));
    m_rightHandle->show();
}

void TextSelection::hideHandlers()
{
    m_leftHandle->hide();
    m_rightHandle->hide();
}

void TextSelection::showMagnifier()
{
    m_magnifier->show();
}

void TextSelection::hideMagnifier()
{
    m_magnifier->hide();
}

void TextSelection::updateMagnifier(const IntPoint& position)
{
    m_magnifier->update(position);
    m_magnifier->move(position);
}

void TextSelection::showContextMenu()
{
    WebCore::IntPoint point;
    EditorState editorState = m_page->editorState();

    if (editorState.selectionIsRange) {
        WebCore::IntRect leftRect, rightRect;
        if (!m_page->focusedFrame()->getSelectionHandlers(leftRect, rightRect)) {
            clear();
            return;
        }

        point.setX(leftRect.x() + (leftRect.width()/2) );
        point.setY(leftRect.y() + (leftRect.height()/2));
    } else if (editorState.isContentEditable) {
        WebCore::IntRect caretRect;
        m_page->getCaretPosition(caretRect);

        point.setX(caretRect.x() + (caretRect.width()/2));
        point.setY(caretRect.y() + (caretRect.height()/2));
    }

    Evas_Point viewPosition = {0, 0};
    evas_object_geometry_get(m_object, &viewPosition.x, &viewPosition.y, 0, 0);
    point.move(viewPosition.x, viewPosition.y);

    setIsContextMenu(true);

    Evas* evas = evas_object_evas_get(m_object);
    // send mouse down.
    Evas_Event_Mouse_Down mouseDown;
    mouseDown.button = 3;
    mouseDown.output.x = mouseDown.canvas.x = point.x();
    mouseDown.output.y = mouseDown.canvas.y = point.y();
    mouseDown.data = 0;
    mouseDown.modifiers = const_cast<Evas_Modifier*>(evas_key_modifier_get(evas));
    mouseDown.locks = const_cast<Evas_Lock*>(evas_key_lock_get(evas));
    mouseDown.flags = EVAS_BUTTON_NONE;
    mouseDown.timestamp = ecore_loop_time_get();
    mouseDown.event_flags = EVAS_EVENT_FLAG_NONE;
    mouseDown.dev = 0;
    m_pageClient->page()->handleMouseEvent(NativeWebMouseEvent(&mouseDown, &viewPosition));

    // send mouse up.
    Evas_Event_Mouse_Up mouseUp;
    mouseUp.button = 3;
    mouseUp.output.x = mouseUp.canvas.x = point.x();
    mouseUp.output.y = mouseUp.canvas.y = point.y();
    mouseUp.data = 0;
    mouseUp.modifiers = const_cast<Evas_Modifier*>(evas_key_modifier_get(evas));
    mouseUp.locks = const_cast<Evas_Lock*>(evas_key_lock_get(evas));
    mouseUp.flags = EVAS_BUTTON_NONE;
    mouseUp.timestamp = ecore_loop_time_get();
    mouseUp.event_flags = EVAS_EVENT_FLAG_NONE;
    mouseUp.dev = 0;
    m_pageClient->page()->handleMouseEvent(NativeWebMouseEvent(&mouseUp, &viewPosition));
}

void TextSelection::hideContextMenu()
{
    m_page->hideContextMenu();
}

void TextSelection::setLeftSelectionToEvasPoint(const IntPoint& evasPoint)
{
    WebCore::IntPoint viewPoint = evasPointToViewPoint(evasPoint);
    m_page->focusedFrame()->setLeftSelection(viewPoint);
    updateHandlers();
}

void TextSelection::setRightSelectionToEvasPoint(const IntPoint& evasPoint)
{
    WebCore::IntPoint viewPoint = evasPointToViewPoint(evasPoint);
    m_page->focusedFrame()->setRightSelection(viewPoint);
    updateHandlers();
}

// handle callbacks
void TextSelection::handleMouseDown(TextSelectionHandle* /* handle */, const IntPoint& position)
{
    hideContextMenu();
    updateMagnifier(position);
    showMagnifier();
}

void TextSelection::handleMouseMove(TextSelectionHandle* handle, const IntPoint& position)
{
    if (handle->isLeft())
        setLeftSelectionToEvasPoint(position);
    else
        setRightSelectionToEvasPoint(position);

    updateMagnifier(handle->position());
}

void TextSelection::handleMouseUp(TextSelectionHandle* /* handle */, const IntPoint& /* position */)
{
    hideMagnifier();
    showContextMenu();
}

// temporary (?)
WebCore::IntPoint TextSelection::viewPointToEvasPoint(const IntPoint& viewPoint)
{
    int webViewX, webViewY;
    evas_object_geometry_get(m_object, &webViewX, &webViewY, 0, 0);
    WebCore::IntPoint evasPoint = viewPoint;
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    evasPoint.scale(m_pageClient->scaleFactor(), m_pageClient->scaleFactor());
    IntPoint scrollPosition = m_pageClient->scrollPosition();
    evasPoint.move(-scrollPosition.x(), -scrollPosition.y());
#endif
    evasPoint.move(webViewX, webViewY);
    return evasPoint;
}

WebCore::IntPoint TextSelection::evasPointToViewPoint(const IntPoint& evasPoint)
{
    int webViewX, webViewY;
    evas_object_geometry_get(m_object, &webViewX, &webViewY, 0, 0);
    WebCore::IntPoint viewPoint = evasPoint;
    viewPoint.move(-webViewX, -webViewY);
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    IntPoint scrollPosition = m_pageClient->scrollPosition();
    viewPoint.move(scrollPosition.x(), scrollPosition.y());
    viewPoint.scale(1 / m_pageClient->scaleFactor(), 1 / m_pageClient->scaleFactor());
#endif
    return viewPoint;
}

bool TextSelection::isMagnifierVisible()
{
    return m_magnifier->isVisible();
}

void TextSelection::longTapStart(const IntPoint& point)
{
    setIsLongTap(true);

    WebCore::IntPoint evasPoint = viewPointToEvasPoint(point);
    updateMagnifier(evasPoint);

    m_pageClient->page()->focusedFrame()->selectClosestWord(point);
}

void TextSelection::longTapMove(const IntPoint& point)
{
    updateMagnifier(point);

    WebCore::IntPoint viewPoint = evasPointToViewPoint(point);
    m_pageClient->page()->focusedFrame()->selectClosestWord(viewPoint);
}

void TextSelection::longTapEnd(const IntPoint& point)
{
    setIsLongTap(false);
    hideMagnifier();

    EditorState editorState = m_page->editorState();
    if (editorState.selectionIsRange)
        updateHandlers();

    showContextMenu();
}

} // namespace WebKit

#endif // TIZEN_WEBKIT2_TEXT_SELECTION
