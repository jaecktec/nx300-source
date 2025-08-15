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
#include "WebPageProxy.h"

#include "NotImplemented.h"
#include "PageClientImpl.h"

#include <sys/utsname.h>

#if OS(TIZEN)
#include "WebImage.h"
#include "WebPageMessages.h"
#include "WebProcessProxy.h"
#include <WebCore/IntSize.h>
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
#include "TiledDrawingAreaProxy.h"
#endif
#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
#include "WKPageTizen.h"
#endif
#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
#include "WebContextMenuProxy.h"
#endif

using namespace WebCore;
#endif

namespace WebKit {

Evas_Object* WebPageProxy::viewWidget()
{
    return static_cast<PageClientImpl*>(m_pageClient)->viewWidget();
}

String WebPageProxy::standardUserAgent(const String& applicationNameForUserAgent)
{
    WTF::String platform;
    WTF::String version;
    WTF::String osVersion;

#if PLATFORM(X11)
    platform = "X11";
#else
    platform = "Unknown";
#endif
    version = makeString(String::number(WEBKIT_USER_AGENT_MAJOR_VERSION), '.',
                         String::number(WEBKIT_USER_AGENT_MINOR_VERSION), '+');
    struct utsname name;
    if (uname(&name) != -1)
        osVersion = WTF::String(name.sysname) + " " + WTF::String(name.machine);
    else
        osVersion = "Unknown";

    if (applicationNameForUserAgent.isEmpty())
        return makeString("Mozilla/5.0 (", platform, "; ", osVersion, ") AppleWebKit/", version,
               " (KHTML, like Gecko) Version/5.0 Safari/", version);

    return makeString("Mozilla/5.0 (", platform, "; ", osVersion, ") AppleWebKit/", version,
           " (KHTML, like Gecko) Version/5.0 Safari/", version, applicationNameForUserAgent);
}

void WebPageProxy::getEditorCommandsForKeyEvent(Vector<WTF::String>& commandsList)
{
    notImplemented();
}

void WebPageProxy::saveRecentSearches(const String&, const Vector<String>&)
{
    notImplemented();
}

void WebPageProxy::loadRecentSearches(const String&, Vector<String>&)
{
    notImplemented();
}

#if OS(TIZEN)
void WebPageProxy::scrollMainFrameBy(const IntSize& scrollOffset)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::ScrollMainFrameBy(scrollOffset), m_pageID);
}

void WebPageProxy::scrollMainFrameTo(const IntPoint& scrollPosition)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::ScrollMainFrameTo(scrollPosition), m_pageID);
}

void WebPageProxy::didChangeScrollPositionForMainFrame(const IntPoint& scrollPosition)
{
#if !ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    m_scrollPosition = scrollPosition;
#endif
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
    m_pageClient->updateTextSelection();
#endif
}

void WebPageProxy::didChangeContentsSize(const IntSize& size)
{
    m_contentsSize = size;
    m_pageClient->didChangeContentsSize(size);

#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
    static_cast<PageClientImpl*>(m_pageClient)->updateScrollbar(m_scrollPosition);
#endif
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
    m_pageClient->updateTextSelection();
#endif
}

PassRefPtr<WebImage> WebPageProxy::createSnapshot(const IntRect& rect, float scaleFactor)
{
    if (!isValid())
        return 0;

    ShareableBitmap::Handle snapshotHandle;
    // Do not wait for more than a second (arbitrary) for the WebProcess to get the snapshot so
    // that the UI Process is not permanently stuck waiting on a potentially crashing Web Process.
    static const double createSnapshotSyncMessageTimeout = 1.0;
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    float baseScaleFactor = static_cast<PageClientImpl*>(m_pageClient)->scaleFactor();
    scaleFactor = scaleFactor * baseScaleFactor;
    IntPoint scrollPosition = static_cast<PageClientImpl*>(m_pageClient)->scrollPosition();
    IntRect scaledRect = rect;
    scaledRect.move(scrollPosition.x(), scrollPosition.y());
    scaledRect.scale(1/baseScaleFactor);
    process()->sendSync(Messages::WebPage::CreateSnapshot(scaledRect, scaleFactor), Messages::WebPage::CreateSnapshot::Reply(snapshotHandle), m_pageID, createSnapshotSyncMessageTimeout);
#else
    process()->sendSync(Messages::WebPage::CreateSnapshot(rect, scaleFactor), Messages::WebPage::CreateSnapshot::Reply(snapshotHandle), m_pageID, createSnapshotSyncMessageTimeout);
#endif
    if (snapshotHandle.isNull())
        return 0;
    return WebImage::create(ShareableBitmap::create(snapshotHandle));
}

#if ENABLE(TIZEN_INPUT_TAG_EXTENSION)
void WebPageProxy::setInputMethodState(bool active, const AtomicString& inputType, const String& inputValue)
{
    static_cast<PageClientImpl*>(m_pageClient)->setInputMethodState(active, inputType, inputValue);
}
#else
void WebPageProxy::setInputMethodState(bool active)
{
    //FIXME : it should be contributable
    static_cast<PageClientImpl*>(m_pageClient)->setInputMethodState(active);
}
#endif

void WebPageProxy::requestUpdateFormNavigation()
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::RequestUpdateFormNavigation(), m_pageID);
}

void WebPageProxy::moveFocus(int newIndex)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::MoveFocus(newIndex), m_pageID);
}

void WebPageProxy::updateFormNavigation(int length, int offset)
{
    static_cast<PageClientImpl*>(m_pageClient)->updateFormNavigation(length, offset);
}

void WebPageProxy::handleInputMethodKeydown()
{
    static_cast<PageClientImpl*>(m_pageClient)->handleInputMethodKeydown();
}

void WebPageProxy::confirmComposition(const String& compositionString)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::ConfirmComposition(compositionString), m_pageID);
}

void WebPageProxy::setComposition(const String& compositionString, Vector<CompositionUnderline>& underlines, int cursorPosition)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::SetComposition(compositionString, underlines, cursorPosition), m_pageID);
}
#if ENABLE(TIZEN_TEXT_CARET_HANDLING_WK2)
void WebPageProxy::setCaretPosition(const WebCore::IntPoint& pos)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::SetCaretPosition(pos), m_pageID);
}

void WebPageProxy::getCaretPosition(WebCore::IntRect& rect)
{
    if (!isValid())
        return;

    process()->sendSync(Messages::WebPage::GetCaretPosition(), Messages::WebPage::GetCaretPosition::Reply(rect), m_pageID);
}
#endif
#if ENABLE(TIZEN_MM_PLAYER)
void WebPageProxy::processHTML5Video(const String& url, const String& cookie)
{
    m_html5VideoUrl = url;
    m_html5VideoCookie = cookie;

    m_tizenClient.processHTML5Video(this, url, cookie);
}
#endif

#if ENABLE(TIZEN_INPUT_TAG_EXTENSION)
void WebPageProxy::setFocusedInputElementValue(const String& inputValue)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::SetFocusedInputElementValue(inputValue), m_pageID);
}
#endif

void WebPageProxy::focusedNodeChanged(const IntRect& focusedNodeRect)
{
    static_cast<PageClientImpl*>(m_pageClient)->setFocusedNodeRect(focusedNodeRect);
}

#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
void WebPageProxy::updateScrollbar(const IntPoint& scrollPosition)
{
    static_cast<PageClientImpl*>(m_pageClient)->updateScrollbar(scrollPosition);
}
#endif

#if ENABLE(TIZEN_READER)
void WebPageProxy::checkPageForReader(int x, int y)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::CheckPageForReader(x, y), m_pageID);
}

void WebPageProxy::showReaderForArticle(const String& readerUrl, const String& readerHtml)
{
    m_tizenClient.showReaderForArticle(this, readerUrl, readerHtml);
}
#endif

#if ENABLE(TIZEN_SMART_ZOOM)
const IntRect WebPageProxy::getSmartSelectionRect(const IntPoint& point)
{
    if (!isValid())
        return IntRect(0, 0, 0, 0);

    PageClientImpl* pageClientImpl = static_cast<PageClientImpl*>(m_pageClient);
    float currentScaleFactor = pageClientImpl->scaleFactor();
    IntRect smartSelectionRect;
    PageClientImpl::ViewportConstraints constraints = pageClientImpl->viewportConstraints();
    process()->sendSync(Messages::WebPage::GetSmartSelectionRect(point.x(), point.y(), drawingArea()->size().width(),
                        constraints.minimumScale, constraints.maximumScale, currentScaleFactor),
                        Messages::WebPage::GetSmartSelectionRect::Reply(smartSelectionRect), m_pageID);
    return smartSelectionRect;
}
#endif

void WebPageProxy::initializeTizenClient(const WKPageTizenClient* client)
{
    if (!isValid())
        return;

    m_tizenClient.initialize(client);
}

#if ENABLE(TIZEN_GESTURE)
void WebPageProxy::setFocusToNodeAtPoint(const IntPoint& point)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::SetFocusToNodeAtPoint(point), m_pageID);
}
#endif

WebHitTestResult::Data WebPageProxy::hitTestResultAtPoint(const IntPoint& point)
{
    WebHitTestResult::Data hitTestResultData;
    if (!isValid())
        return hitTestResultData;

    process()->sendSync(Messages::WebPage::HitTestResultAtPoint(point),
                        Messages::WebPage::HitTestResultAtPoint::Reply(hitTestResultData), m_pageID);

    return hitTestResultData;
}

#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
void WebPageProxy::getRssItems(PassRefPtr<RssCallback> prpCallback)
{
    RefPtr<RssCallback> callback = prpCallback;
    if (!isValid()) {
        callback->invalidate();
        return;
    }

    uint64_t callbackID = callback->callbackID();
    m_rssCallbacks.set(callbackID, callback.get());
    process()->send(Messages::WebPage::GetRssItems(callbackID), m_pageID);
}

void WebPageProxy::getRssItemsCallback(const Vector<WebKit::RssItemEfl>& rssItems, uint64_t callbackID)
{
    RefPtr<RssCallback> callback = m_rssCallbacks.take(callbackID);
    if (!callback) {
        // FIXME: Log error or assert.
        return;
    }

    // Convert Vector<WebKit::RssItemEfl> to Eina_List which has WKRssItemEfl.
    Eina_List* retList = 0;
    for (size_t i = 0; i < rssItems.size(); ++i)
    {
        WKRssItemEfl* rssItem = static_cast<WKRssItemEfl*>(malloc(sizeof(WKRssItemEfl)));
        rssItem->type = static_cast<LinkTypeEfl>(rssItems[i].type());
        if (!rssItems[i].href().isEmpty())
            rssItem->href = strdup(rssItems[i].href().utf8().data());
        else
            rssItem->href = 0;
        if (!rssItems[i].title().isEmpty())
            rssItem->title = strdup(rssItems[i].title().utf8().data());
        else
            rssItem->title = 0;
        retList = eina_list_append(retList, rssItem);
    }

    callback->performCallbackWithReturnValue(retList);

    // Free retList.
    void* data;
    EINA_LIST_FREE(retList, data) {
        if (data) {
            WKRssItemEfl* rssItem = static_cast<WKRssItemEfl*>(data);
            if (rssItem->href)
                free(const_cast<char*>(rssItem->href));
            if (rssItem->title)
                free(const_cast<char*>(rssItem->title));
            free(rssItem);
        }
    }
}
#endif // #if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)

#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
void WebPageProxy::recordingSurfaceSetEnableSet(bool enable)
{
    if (!isValid())
        return;

    process()->send(Messages::WebPage::RecordingSurfaceSetEnableSet(enable), m_pageID, 0);
}
#endif

#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
void WebPageProxy::hideContextMenu()
{
    if (m_activeContextMenu)
        m_activeContextMenu->hideContextMenu();
}

String WebPageProxy::contextMenuAbsoluteLinkURLString()
{
    if (m_activeContextMenu)
        return m_activeContextMenuState.absoluteLinkURLString;
}

String WebPageProxy::contextMenuAbsoluteImageURLString()
{
    if (m_activeContextMenu)
        return m_activeContextMenuState.absoluteImageURLString;
}
#endif

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
void WebPageProxy::writeDataToClipboardWithType(const String& data, uint64_t type)
{
    static_cast<PageClientImpl*>(m_pageClient)->writeDataToClipboardWithType(data, static_cast<Pasteboard::PasteboardDataType>(type));
}

void WebPageProxy::pasteWithClipboard()
{
    static_cast<PageClientImpl*>(m_pageClient)->pasteWithClipboard();
}

void WebPageProxy::sendPasteMessageWithData(const String& data, Pasteboard::PasteboardDataType type)
{
#if ENABLE(CONTEXT_MENUS)
    if (!isValid())
        return;

    process()->send(Messages::WebPage::SetDataToPasteboardWithType(data, static_cast<uint64_t>(type)), m_pageID);
    WebContextMenuItemData item(ActionType, ContextMenuItemTagPaste, String("Paste"), true, false);
    process()->send(Messages::WebPage::DidSelectItemFromActiveContextMenu(item), m_pageID);
#endif
}
#endif
#endif // #if OS(TIZEN)

} // namespace WebKit
