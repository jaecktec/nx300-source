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

#ifndef TextSelectionHandle_h
#define TextSelectionHandle_h

#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)

#include "TextSelection.h"
#include <Ecore.h>
#include <Evas.h>
#include <WebCore/IntPoint.h>
#include <wtf/text/CString.h>
#include <wtf/text/WTFString.h>

namespace WebKit {

class TextSelection;

class TextSelectionHandle {
public:
    TextSelectionHandle(Evas_Object* object, const String& theme, const String& path, bool isLeft, TextSelection* textSelection);
    ~TextSelectionHandle();

    void move(const WebCore::IntPoint& point);
    void show();
    void hide();
    bool isLeft() const { return m_isLeft; }
    bool isRight() const { return !m_isLeft; }
    const WebCore::IntPoint position() const { return m_position; }

private:
    // callbacks
    static void mouseDown(void*, Evas*, Evas_Object*, void*);
    static void mouseMove(void*, Evas*, Evas_Object*, void*);
    static void mouseUp(void*, Evas*, Evas_Object*, void*);
    static void update(void*);

    void setMousePosition(const WebCore::IntPoint& position) { m_mousePosition = position; }

private:
    Evas_Object* m_icon;
    WebCore::IntPoint m_mousePosition;
    static Ecore_Job* s_job;
    bool m_isLeft;
    TextSelection* m_textSelection;
    WebCore::IntPoint m_position;
};

} // namespace WebKit

#endif // TIZEN_WEBKIT2_TEXT_SELECTION
#endif // TextSelectionHandle_h
