/*
 * Copyright (C) 2010 Apple Inc. All rights reserved.
 * Portions Copyright (c) 2010 Motorola Mobility, Inc.  All rights reserved.
 * Copyright (C) 2011 Igalia S.L.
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
#include "WebPage.h"

#include "NotImplemented.h"
#include "WebEvent.h"
#include "WindowsKeyboardCodes.h"
#include <WebCore/FocusController.h>
#include <WebCore/Frame.h>
#include <WebCore/KeyboardEvent.h>
#include <WebCore/Page.h>
#include <WebCore/PlatformKeyboardEvent.h>
#include <WebCore/Settings.h>

#if OS(TIZEN)
#include "Arguments.h"
#include "WebCoreArgumentCoders.h"
#include "WebFrame.h"
#include "WebImage.h"
#include "WebPageProxyMessages.h"
#include <WebCore/FrameView.h>

#if ENABLE(TIZEN_INPUT_TAG_EXTENSION)
#include <WebCore/HTMLInputElement.h>
#include <WebCore/HTMLNames.h>
#endif

#if ENABLE(TIZEN_READER)
#include "Reader.h"
#endif

#if ENABLE(TIZEN_SMART_ZOOM)
#include "SmartSelection.h"
#endif

#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
#include "HTMLLinkElement.h"
#include <WebCore/html/HTMLAllCollection.h>
#include <efl/RssItemEfl.h>
#endif

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
#include <WebCore/Pasteboard.h>
#endif
#endif // #if OS(TIZEN)

using namespace WebCore;

namespace WebKit {

void WebPage::platformInitialize()
{
    notImplemented();
}

void WebPage::platformPreferencesDidChange(const WebPreferencesStore&)
{
    notImplemented();
}

static inline void scroll(Page* page, ScrollDirection direction, ScrollGranularity granularity)
{
    page->focusController()->focusedOrMainFrame()->eventHandler()->scrollRecursively(direction, granularity);
}

bool WebPage::performDefaultBehaviorForKeyEvent(const WebKeyboardEvent& keyboardEvent)
{
    notImplemented();
    return false;
}

bool WebPage::platformHasLocalDataForURL(const KURL&)
{
    notImplemented();
    return false;
}

String WebPage::cachedResponseMIMETypeForURL(const KURL&)
{
    notImplemented();
    return String();
}

bool WebPage::platformCanHandleRequest(const ResourceRequest&)
{
    notImplemented();
    return true;
}

String WebPage::cachedSuggestedFilenameForURL(const KURL&)
{
    notImplemented();
    return String();
}

PassRefPtr<SharedBuffer> WebPage::cachedResponseDataForURL(const KURL&)
{
    notImplemented();
    return 0;
}

#if !OS(TIZEN)
const char* WebPage::interpretKeyEvent(const KeyboardEvent* evt)
{
    notImplemented();
    return 0;
}
#else
// XXX: not contributed
static const unsigned CtrlKey = 1 << 0;
static const unsigned AltKey = 1 << 1;
static const unsigned ShiftKey = 1 << 2;

struct KeyDownEntry {
    unsigned virtualKey;
    unsigned modifiers;
    const char* name;
};

struct KeyPressEntry {
    unsigned charCode;
    unsigned modifiers;
    const char* name;
};

static const KeyDownEntry keyDownEntries[] = {
    { VK_LEFT,   0,                  "MoveLeft"                                    },
    { VK_LEFT,   ShiftKey,           "MoveLeftAndModifySelection"                  },
    { VK_LEFT,   CtrlKey,            "MoveWordLeft"                                },
    { VK_LEFT,   CtrlKey | ShiftKey, "MoveWordLeftAndModifySelection"              },
    { VK_RIGHT,  0,                  "MoveRight"                                   },
    { VK_RIGHT,  ShiftKey,           "MoveRightAndModifySelection"                 },
    { VK_RIGHT,  CtrlKey,            "MoveWordRight"                               },
    { VK_RIGHT,  CtrlKey | ShiftKey, "MoveWordRightAndModifySelection"             },
    { VK_UP,     0,                  "MoveUp"                                      },
    { VK_UP,     ShiftKey,           "MoveUpAndModifySelection"                    },
    { VK_PRIOR,  ShiftKey,           "MovePageUpAndModifySelection"                },
    { VK_DOWN,   0,                  "MoveDown"                                    },
    { VK_DOWN,   ShiftKey,           "MoveDownAndModifySelection"                  },
    { VK_NEXT,   ShiftKey,           "MovePageDownAndModifySelection"              },
    { VK_PRIOR,  0,                  "MovePageUp"                                  },
    { VK_NEXT,   0,                  "MovePageDown"                                },
    { VK_HOME,   0,                  "MoveToBeginningOfLine"                       },
    { VK_HOME,   ShiftKey,           "MoveToBeginningOfLineAndModifySelection"     },
    { VK_HOME,   CtrlKey,            "MoveToBeginningOfDocument"                   },
    { VK_HOME,   CtrlKey | ShiftKey, "MoveToBeginningOfDocumentAndModifySelection" },

    { VK_END,    0,                  "MoveToEndOfLine"                             },
    { VK_END,    ShiftKey,           "MoveToEndOfLineAndModifySelection"           },
    { VK_END,    CtrlKey,            "MoveToEndOfDocument"                         },
    { VK_END,    CtrlKey | ShiftKey, "MoveToEndOfDocumentAndModifySelection"       },

    { VK_BACK,   0,                  "DeleteBackward"                              },
    { VK_BACK,   ShiftKey,           "DeleteBackward"                              },
    { VK_DELETE, 0,                  "DeleteForward"                               },
    { VK_BACK,   CtrlKey,            "DeleteWordBackward"                          },
    { VK_DELETE, CtrlKey,            "DeleteWordForward"                           },

    { 'B',       CtrlKey,            "ToggleBold"                                  },
    { 'I',       CtrlKey,            "ToggleItalic"                                },

    { VK_ESCAPE, 0,                  "Cancel"                                      },
    { VK_OEM_PERIOD, CtrlKey,        "Cancel"                                      },
    { VK_TAB,    0,                  "InsertTab"                                   },
    { VK_TAB,    ShiftKey,           "InsertBacktab"                               },
    { VK_RETURN, 0,                  "InsertNewline"                               },
    { VK_RETURN, CtrlKey,            "InsertNewline"                               },
    { VK_RETURN, AltKey,             "InsertNewline"                               },
    { VK_RETURN, AltKey | ShiftKey,  "InsertNewline"                               },
};

static const KeyPressEntry keyPressEntries[] = {
    { '\t',   0,                  "InsertTab"                                   },
    { '\t',   ShiftKey,           "InsertBacktab"                               },
    { '\r',   0,                  "InsertNewline"                               },
    { '\r',   CtrlKey,            "InsertNewline"                               },
    { '\r',   AltKey,             "InsertNewline"                               },
    { '\r',   AltKey | ShiftKey,  "InsertNewline"                               },
};

const char* WebPage::interpretKeyEvent(const KeyboardEvent* event)
{
    ASSERT(event->type() == eventNames().keydownEvent || event->type() == eventNames().keypressEvent);

    static HashMap<int, const char*>* keyDownCommandsMap = 0;
    static HashMap<int, const char*>* keyPressCommandsMap = 0;

    if (!keyDownCommandsMap) {
        keyDownCommandsMap = new HashMap<int, const char*>;
        keyPressCommandsMap = new HashMap<int, const char*>;

        for (size_t i = 0; i < WTF_ARRAY_LENGTH(keyDownEntries); ++i)
            keyDownCommandsMap->set(keyDownEntries[i].modifiers << 16 | keyDownEntries[i].virtualKey, keyDownEntries[i].name);

        for (size_t i = 0; i < WTF_ARRAY_LENGTH(keyPressEntries); ++i)
            keyPressCommandsMap->set(keyPressEntries[i].modifiers << 16 | keyPressEntries[i].charCode, keyPressEntries[i].name);
    }

    unsigned modifiers = 0;
    if (event->shiftKey())
        modifiers |= ShiftKey;
    if (event->altKey())
        modifiers |= AltKey;
    if (event->ctrlKey())
        modifiers |= CtrlKey;

    if (event->type() == eventNames().keydownEvent) {
        int mapKey = modifiers << 16 | event->keyCode();
        return mapKey ? keyDownCommandsMap->get(mapKey) : 0;
    }

    int mapKey = modifiers << 16 | event->charCode();
    return mapKey ? keyPressCommandsMap->get(mapKey) : 0;
}

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
IntSize WebPage::contentsSize() const
{
    FrameView* frameView = m_page->mainFrame()->view();
    if (!frameView)
        return IntSize(0, 0);

    return frameView->contentsSize();
}
#endif

void WebPage::scrollMainFrameBy(const IntSize& scrollOffset)
{
    m_page->mainFrame()->view()->scrollBy(scrollOffset);
}

void WebPage::scrollMainFrameTo(const IntPoint& scrollPosition)
{
    m_page->mainFrame()->view()->setScrollPosition(scrollPosition);
}

void WebPage::createSnapshot(const IntRect rect, float scaleFactor, ShareableBitmap::Handle& snapshotHandle)
{
    FrameView* frameView = m_mainFrame->coreFrame()->view();
    if (!frameView)
        return;

    RefPtr<WebImage> snapshotImage = scaledSnapshotInViewCoordinates(rect, scaleFactor, ImageOptionsShareable);
    if (!snapshotImage || !snapshotImage->bitmap())
        return;

    snapshotImage->bitmap()->createHandle(snapshotHandle);
}

void WebPage::requestUpdateFormNavigation()
{
    Frame* frame = m_page->focusController()->focusedOrMainFrame();
    if (!frame)
        return;

    Document* document = frame->document();
    if (!document)
        return;

    Node* focusedNode = document->focusedNode();

    Vector<RefPtr<Node> > focusableNodes;
    document->getFocusableNodes(focusableNodes);

    int formElementCount = 0;
    int currentNodeIndex = -1;
    const Vector<RefPtr<Node> >::iterator end = focusableNodes.end();
    for (Vector<RefPtr<Node> >::iterator it = focusableNodes.begin(); it != end; ++it) {
        AtomicString nodeName = (*it).get()->nodeName();
        if ((equalIgnoringCase(nodeName, "INPUT") && !equalIgnoringCase((*it).get()->toInputElement()->type(), "CHECKBOX"))
            || equalIgnoringCase(nodeName, "SELECT")) {
            if ((*it).get() == focusedNode) {
                currentNodeIndex = formElementCount;
            }
            formElementCount++;
        }
    }

    send(Messages::WebPageProxy::UpdateFormNavigation(formElementCount, currentNodeIndex));
}

void WebPage::moveFocus(int newIndex)
{
    Frame* frame = m_page->focusController()->focusedOrMainFrame();
    if (!frame)
        return;

    Document* document = frame->document();
    if (!document)
        return;

    Vector<RefPtr<Node> > focusableNodes;
    document->getFocusableNodes(focusableNodes);

    int index = 0;
    const Vector<RefPtr<Node> >::iterator end = focusableNodes.end();
    for (Vector<RefPtr<Node> >::iterator it = focusableNodes.begin(); it != end; ++it) {
        AtomicString nodeName = (*it).get()->nodeName();
        if (equalIgnoringCase(nodeName, "SELECT")) {
            if (index == newIndex) {
                (*it).get()->setFocus();
                LayoutPoint position = LayoutPoint(0, 0);
                PlatformMouseEvent event = PlatformMouseEvent(position, position, LeftButton, PlatformEvent::MouseMoved, 1, false, false, false, false, 0);
                (*it).get()->dispatchMouseEvent(event, "mousedown", 0, 0);
            }
            index++;
        } else if (equalIgnoringCase(nodeName, "INPUT")
            && !equalIgnoringCase((*it).get()->toInputElement()->type(), "CHECKBOX")) {
            if (index == newIndex) {
                HTMLInputElement* elem = (*it).get()->toInputElement();
                elem->focus();
            }
            index++;
        }
    }
}

void WebPage::confirmComposition(const String& compositionString)
{
    Frame* frame = m_page->focusController()->focusedOrMainFrame();
    if (!frame || !frame->editor()->canEdit())
        return;
    frame->editor()->confirmComposition(compositionString);
}

void WebPage::setComposition(const String& compositionString, const Vector<WebCore::CompositionUnderline>& underlines, uint64_t cursorPosition)
{
    Frame* frame = m_page->focusController()->focusedOrMainFrame();
    if (!frame || !frame->editor()->canEdit())
        return;
    frame->editor()->setComposition(compositionString, underlines, cursorPosition, 0);
}

#if ENABLE(TIZEN_TEXT_CARET_HANDLING_WK2)
void WebPage::setCaretPosition(const WebCore::IntPoint& pos)
{
    Frame* frame = m_page->focusController()->focusedOrMainFrame();
    if (!frame)
        return;

    WebCore::FrameSelection* controller = frame->selection();
    if (!controller)
        return;

    WebCore::IntPoint point = pos;

    WebCore::HitTestResult result = frame->eventHandler()->hitTestResultAtPoint
            (point, /*allowShadowContent*/ true, /*ignoreClipping*/ true);

    if (result.scrollbar())
        return;

    WebCore::Node* innerNode = result.innerNode();

    if (!innerNode || !innerNode->renderer())
        return;

    WebCore::VisiblePosition visiblePos;

    const int boundariesWidth = 2;

    // we check if content is richly editable - because those input field behave other than plain text ones
    // sometimes they may consists a node structure and they need special approach
    if (innerNode->rendererIsRichlyEditable()) {
        // point gets inner node local coordinates
        point = result.localPoint();
        WebCore::IntRect rect = innerNode->renderer()->absoluteBoundingBoxRect(true);

        // it is not the best way to do this, but it is not as slow and it works - so maybe in the future someone
        // will have a better idea how to solve it
        // here we are getting innerNode from HitTestResult - unfortunately this is a kind of high level node
        // in the code below I am trying to obtain low level node - #text - to get its coordinates and size

        // all those getting nodes rects are needed to bypass WebCore's methods of positioning caret when user
        // is clicking outside a node - and cheat WebCore telling it that actually we clicked into input field
        // node, not outside of it
        WebCore::Node* deepInnerNode = innerNode->renderer()->positionForPoint(point).deepEquivalent().deprecatedNode();

        if (!deepInnerNode || !deepInnerNode->renderer())
            return;

        // so we get a base node rectange
        WebCore::IntRect deepNodeRect = deepInnerNode->renderer()->absoluteBoundingBoxRect(true);

        // we modify our local point to adjust it to base node local coordinates
        point.move(rect.x() - deepNodeRect.x(), rect.y() - deepNodeRect.y());

        // if we are outside the rect we cheat, that we are just inside of it
        if (point.y() < 0)
            point.setY(0);
        else if (point.y() >= deepNodeRect.height())
            point.setY(deepNodeRect.height() - 1);

        // visible position created - caret ready to set
        visiblePos = deepInnerNode->renderer()->positionForPoint(point);
        if (visiblePos.isNull())
            return;
    } else {
        // for plain text input fields we can get only a caret bounding box
        if (!controller->isCaret() || !controller->caretRenderer())
            return;

        const WebCore::Node* node = controller->start().deprecatedNode();
        if (!node || !node->renderer())
            return;

        WebCore::IntRect rect = controller->caretRenderer()->absoluteBoundingBoxRect(true);

        // here we also cheat input field that we actually are just inside of if
        if (point.x() < rect.x())
            point.setX(rect.x());
        else if (point.x() > rect.maxX())
            point.setX(rect.maxX());
        if (point.y() < rect.y() + boundariesWidth)
            point.setY(rect.y() + boundariesWidth);
        else if (point.y() >= rect.maxY() - boundariesWidth)
            point.setY(rect.maxY() - boundariesWidth - 1);

        // hit test with fake (adjusted) coordinates
        WebCore::HitTestResult newResult = frame->eventHandler()->hitTestResultAtPoint
                (point, /*allowShadowContent*/ true, /*ignoreClipping*/ true);

        if (!newResult.isContentEditable())
            return;

        WebCore::Node* newInnerNode = newResult.innerNode();

        if (!newInnerNode || !newInnerNode->renderer())
            return;

        // visible position created
        visiblePos = newInnerNode->renderer()->positionForPoint(newResult.localPoint());
        if (visiblePos.isNull())
            return;
    }

    // create visible selection from visible position
    WebCore::VisibleSelection newSelection = WebCore::VisibleSelection(visiblePos);
    controller->setSelection(newSelection, WebCore::CharacterGranularity);
    // after setting selection caret blinking is suspended by default so we are unsuspedning it
    controller->setCaretBlinkingSuspended(false);
}

void WebPage::getCaretPosition(WebCore::IntRect& rect)
{
    Frame* frame = m_page->focusController()->focusedOrMainFrame();
    if (!frame)
        return;

    WebCore::FrameSelection* controller = frame->selection();
    if (!controller)
        return;

    WebCore::Node* node = controller->start().deprecatedNode();
    if (!node || !node->renderer() || !node->isContentEditable())
        return;

    if (controller->isCaret())
        rect = controller->absoluteCaretBounds();
}
#endif

#if ENABLE(TIZEN_INPUT_TAG_EXTENSION)
void WebPage::setFocusedInputElementValue(const String& inputValue)
{
    Frame* frame = m_page->focusController()->focusedOrMainFrame();
    if (frame
        && frame->document()
        && frame->document()->focusedNode()) {
        Node* node = frame->document()->focusedNode();
        if (node->nodeType() == Node::ELEMENT_NODE) {
            if (node->hasTagName(HTMLNames::inputTag)) {
                static_cast<HTMLInputElement*>(node)->setValue(inputValue, true);
            }
        }
    }
}
#endif

#if ENABLE(TIZEN_READER)
void WebPage::checkPageForReader(int x, int y)
{
    Reader* reader = Reader::getInstance();
    Frame* mainFrame = m_page->mainFrame();
    char* readerUrl = NULL;
    char* readerHtml = NULL;

    if (!reader || !mainFrame)
        return;

    IntPoint point = m_page->mainFrame()->view()->windowToContents(IntPoint(x, y));
    bool isArticle = reader->showArticle(mainFrame, &readerUrl, &readerHtml, point.x(), point.y());
    if (isArticle) {
        send(Messages::WebPageProxy::ShowReaderForArticle(WTF::String::fromUTF8(readerUrl), WTF::String::fromUTF8(readerHtml)));
    }

    if (readerUrl)
        free(readerUrl);
    if (readerHtml)
        free(readerHtml);
}
#endif

#if ENABLE(TIZEN_SMART_ZOOM)
void WebPage::getSmartSelectionRect(int x, int y, int viewWidth, float minZoomRatio, float maxZoomRatio, float currentZoomRatio, IntRect& smartSelectionRect)
{
    SmartSelection* smartSelection = SmartSelection::getInstance();
    smartSelectionRect = smartSelection->getSmartSelectionRect(this, m_page->mainFrame(), IntPoint(x, y), viewWidth, minZoomRatio, maxZoomRatio, currentZoomRatio);
}
#endif

#if ENABLE(TIZEN_GESTURE)
void WebPage::setFocusToNodeAtPoint(const IntPoint& point)
{
    Frame* frame = m_page->focusController()->focusedOrMainFrame();
    FrameView* frameView = frame->view();
    if (!frameView || (point.x() < 0 && point.y() < 0)) {
        frame->document()->setFocusedNode(0);
        return;
    }

    HitTestResult result = frame->eventHandler()->hitTestResultAtPoint(frameView->windowToContents(point), false);
    Node* node = result.innerNode();
    while (node) {
        if (node->isMouseFocusable()) {
            frame->document()->setFocusedNode(node);
            break;
        }
        node = node->parentOrHostNode();
    }
}
#endif

void WebPage::hitTestResultAtPoint(const IntPoint& point, WebHitTestResult::Data& hitTestResultData)
{
    Frame* frame = m_page->focusController()->focusedOrMainFrame();
    FrameView* frameView = frame->view();
    if (!frameView)
        return;

    HitTestResult hitTestResult = frame->eventHandler()->hitTestResultAtPoint(frameView->windowToContents(point), false);
    hitTestResultData.absoluteImageURL = hitTestResult.absoluteImageURL().string();
    hitTestResultData.absoluteLinkURL = hitTestResult.absoluteLinkURL().string();
    hitTestResultData.absoluteMediaURL = hitTestResult.absoluteMediaURL().string();
    hitTestResultData.linkLabel = hitTestResult.textContent();
    hitTestResultData.linkTitle = hitTestResult.titleDisplayString();
}

#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
void WebPage::getRssItems(uint64_t callbackID)
{
    if (!m_page->mainFrame())
        return;
    Document* document = m_page->mainFrame()->document();
    if (!document)
        return;
    RefPtr<HTMLAllCollection>collection = document->all();

    WTF::String Rss("application/rss+xml");
    WTF::String Atom("application/atom+xml");
    WTF::String Alternate("alternate");

    Vector<RssItemEfl> rssItems;

    for (Node* node = collection->firstItem(); node; node = collection->nextItem()) {
        HTMLLinkElement* linkElement = static_cast<HTMLLinkElement*>(node);
        if (linkElement->rel() == Alternate) {
            RssItemEfl::LinkTypeEfl type;
            if (linkElement->type() == Rss)
                type = RssItemEfl::LINK_TYPE_EFL_RSS;
            else if (linkElement->type() == Atom)
                type = RssItemEfl::LINK_TYPE_EFL_ATOM;
            else
                continue;

            RssItemEfl rssItem(linkElement->href(), linkElement->title(), type);
            rssItems.append(rssItem);
        }
    }
    send(Messages::WebPageProxy::GetRssItemsCallback(rssItems, callbackID));

    return;
}
#endif // #if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)

#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
void WebPage::recordingSurfaceSetEnableSet(bool enable)
{
    m_recordingSurfaceSetEnable = enable;
    m_page->m_recordingSurfaceSetEnable = enable;
}
#endif

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
void WebPage::setDataToPasteboardWithType(const String& data, uint64_t type)
{
    Pasteboard::generalPasteboard()->setDataWithType(data, static_cast<Pasteboard::PasteboardDataType>(type));
}
#endif
#endif // #if !OS(TIZEN)

} // namespace WebKit
