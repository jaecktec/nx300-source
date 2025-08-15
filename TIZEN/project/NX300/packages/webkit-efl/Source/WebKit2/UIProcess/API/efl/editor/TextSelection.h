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

#ifndef TextSelection_h
#define TextSelection_h

#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)

#include "PageClientImpl.h"
#include "TextSelectionHandle.h"
#include "TextSelectionMagnifier.h"
#include "WebPageProxy.h"
#include <Evas.h>
#include <WebCore/IntPoint.h>
#include <wtf/PassOwnPtr.h>
#include <wtf/text/CString.h>
#include <wtf/text/WTFString.h>

namespace WebKit {

class TextSelectionHandle;
class TextSelectionMagnifier;
class PageClientImpl;

class TextSelection {
public:
    static PassOwnPtr<TextSelection> create(Evas_Object* evas, WebPageProxy* page, PageClientImpl* pageClient)
    {
        return adoptPtr(new TextSelection(evas, page, pageClient));
    }
    ~TextSelection();

    void update();
    bool isLongTap() { return m_isLongTap; }
    void setIsLongTap(bool isLongTap) { m_isLongTap = isLongTap; }
    bool isContextMenu() { return m_isContextMenu; }
    void setIsContextMenu(bool isContextMenu) { m_isContextMenu = isContextMenu; }
    bool isMagnifierVisible();

    void longTapStart(const WebCore::IntPoint& point);
    void longTapMove(const WebCore::IntPoint& point);
    void longTapEnd(const WebCore::IntPoint& point);

    // handle callback
    void handleMouseDown(TextSelectionHandle* handle, const WebCore::IntPoint& position);
    void handleMouseMove(TextSelectionHandle* handle, const WebCore::IntPoint& position);
    void handleMouseUp(TextSelectionHandle* handle, const WebCore::IntPoint& position);

    friend class PageClientImpl; // to allow hideHandlers() call while zooming
private:
    TextSelection(Evas_Object*, WebPageProxy*, PageClientImpl*);
    WebCore::IntPoint viewPointToEvasPoint(const WebCore::IntPoint& viewPoint);
    WebCore::IntPoint evasPointToViewPoint(const WebCore::IntPoint& evasPoint);
    void clear();
    void hide();
    void updateHandlers();
    void hideHandlers();
    void reloadMagnifier();
    void showMagnifier();
    void hideMagnifier();
    void updateMagnifier(const WebCore::IntPoint& position);
    void showContextMenu();
    void hideContextMenu();
    void setLeftSelectionToEvasPoint(const WebCore::IntPoint& evasPoint);
    void setRightSelectionToEvasPoint(const WebCore::IntPoint& evasPoint);

private:
    Evas_Object* m_object;
    TextSelectionHandle* m_leftHandle;
    TextSelectionHandle* m_rightHandle;
    TextSelectionMagnifier* m_magnifier;
    WebPageProxy* m_page;
    PageClientImpl* m_pageClient;
    bool m_isLongTap;
    bool m_isContextMenu;
};

} // namespace WebKit

#endif // TIZEN_WEBKIT2_TEXT_SELECTION
#endif // TextSelection_h
