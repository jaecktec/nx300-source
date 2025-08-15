/*
 * Copyright (C) 2010 ProFUSION embedded systems
 * Copyright (C) 2010 Samsung Electronics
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
 * THIS SOFTWARE IS PROVIDED BY APPLE COMPUTER, INC. ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL APPLE COMPUTER, INC. OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 * OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"

#include "ContextMenuClientEfl.h"

#include "ContextMenu.h"
#include "EWebKit.h"
#include "FocusController.h"
#include "HitTestResult.h"
#include "KURL.h"
#include "NotImplemented.h"
#include "PlatformMenuDescription.h"
#include "ewk_private.h"

#if ENABLE(TIZEN_CONTEXT_MENU)
#include "LocalizedStrings.h"
#endif

#if ENABLE(TIZEN_INSTALL_CONTENT)
#include "HTMLCollection.h"
#include "HTMLImageElement.h"
#include "HTMLParserIdioms.h"
#include "InstallContentClient.h"

#include <sys/stat.h>
#endif

using namespace WebCore;

namespace WebCore {

ContextMenuClientEfl::ContextMenuClientEfl(Evas_Object* view)
    : m_view(view)
{
}

void ContextMenuClientEfl::contextMenuDestroyed()
{
    delete this;
}

PlatformMenuDescription ContextMenuClientEfl::getCustomMenuFromDefaultItems(ContextMenu* menu)
{
#if ENABLE(TIZEN_INSTALL_CONTENT) || ENABLE(TIZEN_EDITABLE_COPY_IMAGE) || ENABLE(TIZEN_CONTEXT_MENU)
    if (m_view) {
        Frame* focusedFrame = ewk_view_core_page_get(m_view)->focusController()->focusedOrMainFrame();

        if (focusedFrame) {
            HitTestResult result = menu->hitTestResult();

            if (!result.isContentEditable()
                    && result.isSelected()
                    && !result.absoluteLinkURL().isEmpty()
                    && result.absoluteImageURL().isEmpty()
                    && focusedFrame->editor()->canCopy()) {
                        ContextMenuItem CopyItem(ActionType, ContextMenuItemTagCopy, contextMenuItemTagCopy());
                        ContextMenuItem SearchWebItem(ActionType, ContextMenuItemTagSearchWeb, contextMenuItemTagSearchWeb());

                        menu->appendItem(SearchWebItem);
                        menu->appendItem(CopyItem);
#if ENABLE(TIZEN_INSTALL_CONTENT) || ENABLE(TIZEN_EDITABLE_COPY_IMAGE)
            } else if (!result.isContentEditable()
                    && !result.isSelected()
                    && !result.absoluteImageURL().isEmpty()) {
#if ENABLE(TIZEN_INSTALL_CONTENT)
                        // Send image via message, Send image via email context menu items only can be shown by specific application.
                        ContextMenuItem SendImageViaMessageItem(ActionType, ContextMenuItemTagSendImageViaMessage, contextMenuItemTagSendImageToMessage());
                        ContextMenuItem SendImageViaEmailItem(ActionType, ContextMenuItemTagSendImageViaEmail, contextMenuItemTagSendImageToEmail());
                        menu->appendItem(SendImageViaMessageItem);
                        menu->appendItem(SendImageViaEmailItem);
#endif // ENABLE(TIZEN_INSTALL_CONTENT)
#if ENABLE(TIZEN_EDITABLE_COPY_IMAGE)
            } else if (result.isContentEditable()
                    && !result.isSelected()
                    && !result.absoluteImageURL().isEmpty()) {
                ContextMenuItem DownloadImageItem(ActionType, ContextMenuItemTagDownloadImageToDisk,
                        contextMenuItemTagDownloadImageToDisk());
                ContextMenuItem CopyImageItem(ActionType, ContextMenuItemTagCopyImageToClipboard,
                        contextMenuItemTagCopyImageToClipboard());
                menu->appendItem(DownloadImageItem);
                if (result.absoluteImageURL().isLocalFile() || result.image())
                    menu->appendItem(CopyImageItem);
                ContextMenuItem SendImageViaMessageItem(ActionType, ContextMenuItemTagSendImageViaMessage,
                        contextMenuItemTagSendImageToMessage());
                ContextMenuItem SendImageViaEmailItem(ActionType, ContextMenuItemTagSendImageViaEmail,
                        contextMenuItemTagSendImageToEmail());
                menu->appendItem(SendImageViaMessageItem);
                menu->appendItem(SendImageViaEmailItem);
            }
#endif // ENABLE(TIZEN_EDITABLE_COPY_IMAGE)
        }
#endif // ENABLE(TIZEN_INSTALL_CONTENT) || ENABLE(TIZEN_COPY_IMAGE_LOCATION)
    }
#endif // ENABLE(TIZEN_INSTALL_CONTENT) || ENABLE(TIZEN_EDITABLE_COPY_IMAGE) || ENABLE(TIZEN_CONTEXT_MENU)

    PlatformMenuDescription newmenu = ewk_context_menu_customize(static_cast<Ewk_Context_Menu*>(menu->releasePlatformDescription()));

    return newmenu;
}

void ContextMenuClientEfl::contextMenuItemSelected(ContextMenuItem*, const ContextMenu*)
{
    notImplemented();
}

void ContextMenuClientEfl::downloadURL(const KURL& url)
{
    if (!m_view)
        return;

#if ENABLE(TIZEN_DOWNLOAD)
    if (url.protocolIs("https")) {
        ResourceRequest request(url);
        FrameLoader* loader = ewk_view_core_page_get(m_view)->mainFrame()->loader();
        loader->download(request);
    } else {
        Ewk_Download download;
        CString downloadUrl = url.string().utf8();
        download.url = downloadUrl.data();
        download.mime_type = 0;
        download.user_param = 0;
        ewk_view_download_request(m_view, &download);
    }
#else
    Ewk_Download download;
    CString downloadUrl = url.string().utf8();
    download.url = downloadUrl.data();
    ewk_view_download_request(m_view, &download);
#endif
}

void ContextMenuClientEfl::searchWithGoogle(const Frame*)
{
    notImplemented();
}

void ContextMenuClientEfl::lookUpInDictionary(Frame*)
{
    notImplemented();
}

bool ContextMenuClientEfl::isSpeaking()
{
    notImplemented();
    return false;
}

void ContextMenuClientEfl::speak(const String&)
{
    notImplemented();
}

void ContextMenuClientEfl::stopSpeaking()
{
    notImplemented();
}

PlatformMenuDescription ContextMenuClientEfl::createPlatformDescription(ContextMenu* menu)
{
    return (PlatformMenuDescription) ewk_context_menu_new(m_view, menu->controller());
}

void ContextMenuClientEfl::freePlatformDescription(PlatformMenuDescription menu)
{
    ewk_context_menu_free(static_cast<Ewk_Context_Menu*>(menu));
}

void ContextMenuClientEfl::appendItem(PlatformMenuDescription menu, ContextMenuItem& item)
{
    ewk_context_menu_item_append(static_cast<Ewk_Context_Menu*>(menu), item);
}

void ContextMenuClientEfl::show(PlatformMenuDescription menu)
{
    ewk_context_menu_show(static_cast<Ewk_Context_Menu*>(menu));
}

#if ENABLE(TIZEN_INSTALL_CONTENT)
const char* ContextMenuClientEfl::findTargetImage(Frame* frame, const KURL& url)
{
    HTMLImageElement* saveImageElement = 0;
    String imageName;
    String imageExtension;
    String targetUrl = stripLeadingAndTrailingHTMLSpaces(url.string());

    RefPtr<WebCore::HTMLCollection> images = frame->document()->images();

    for (unsigned index = 0; index < images->length(); ++index) {
         HTMLImageElement* imageElement = (WebCore::HTMLImageElement *) images->item(index);
         if (!imageElement || imageElement->src().isNull())
             continue;

         String imageUrl = imageElement->src();
         if (!strcmp(imageUrl.utf8().data(), targetUrl.utf8().data())) {
             saveImageElement = imageElement;
             break;
         }
    }

    if (!saveImageElement)
        return 0;
    
    KURL src = saveImageElement->src();
    if (src.isNull())
        return 0;

    Page* page = ewk_view_core_page_get(m_view);
    InstallContentClient* installContentClient = page->installContentClient();
    installContentClient->getImageNameFromPath(saveImageElement, targetUrl, imageName, imageExtension);
    installContentClient->setHTMLImageElement(saveImageElement);
    installContentClient->setSaveImageExtension(imageExtension);

    return eina_stringshare_add(imageName.utf8().data());
}

void ContextMenuClientEfl::saveAsImage(const ContextMenu* menu, Frame* frame, const KURL& url)
{
    const char* imageName = findTargetImage(frame, url);
    if (!imageName)
        return;

    ewk_context_menu_image_save_as_set(static_cast<Ewk_Context_Menu*>(menu->platformDescription()), imageName);
}

void ContextMenuClientEfl::sendImageViaEmail(const ContextMenu* menu, Frame* frame, const KURL& url)
{
    String filePath;

    const char* imageName = findTargetImage(frame, url);
    if (!imageName)
        return;

    Page* page = ewk_view_core_page_get(m_view);
    InstallContentClient* installContentClient = page->installContentClient();
    installContentClient->saveImageToTempDir(String::fromUTF8(imageName), filePath);

    ewk_context_menu_image_send_via_email_set(static_cast<Ewk_Context_Menu*>(menu->platformDescription()), filePath.utf8().data());
}

void ContextMenuClientEfl::sendImageViaMessage(const ContextMenu* menu, Frame* frame, const KURL& url)
{
    String filePath;

    const char* imageName = findTargetImage(frame, url);
    if (!imageName)
        return;

    Page* page = ewk_view_core_page_get(m_view);
    InstallContentClient* installContentClient = page->installContentClient();
    installContentClient->saveImageToTempDir(String::fromUTF8(imageName), filePath);

    ewk_context_menu_image_send_via_message_set(static_cast<Ewk_Context_Menu*>(menu->platformDescription()), filePath.utf8().data());
}
#endif
}
