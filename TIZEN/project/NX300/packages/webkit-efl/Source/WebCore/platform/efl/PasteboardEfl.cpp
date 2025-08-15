/*
 *  Copyright (C) 2007 Holger Hans Peter Freyther
 *  Copyright (C) 2007 Alp Toker <alp@atoker.com>
 *  Copyright (C) 2008 INdT - Instituto Nokia de Tecnologia
 *  Copyright (C) 2009-2010 ProFUSION embedded systems
 *  Copyright (C) 2009-2010 Samsung Electronics
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "config.h"
#include "Pasteboard.h"

#include "DocumentFragment.h"
#include "Frame.h"
#include "Image.h"
#include "KURL.h"
#include "NotImplemented.h"
#include "PlatformString.h"
#include "RenderImage.h"
#include "markup.h"
#include <wtf/text/CString.h>

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
#include "EditorClient.h"
#include "HTMLImageElement.h"
#include "InstallContentClient.h"
#endif

namespace WebCore {

Pasteboard* Pasteboard::generalPasteboard()
{
    static Pasteboard* pasteboard = new Pasteboard();
    return pasteboard;
}

Pasteboard::Pasteboard()
#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
    : m_page(0)
    , m_markupData("")
    , m_textData("")
{
}
#else
{
    notImplemented();
}
#endif

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
void Pasteboard::setDataWithType(const String& data, PasteboardDataType dataType)
{
    switch (dataType) {
    case Markup:
        m_markupData = data;
        break;
    case PlainText:
        m_textData = data;
        break;
    default:
        break;
    }
}

void Pasteboard::setPage(Page* page)
{
    m_page = page;
}
#endif

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
void Pasteboard::writePlainText(const String& text)
#else
void Pasteboard::writePlainText(const String&)
#endif
{
#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
    if (m_page && m_page->mainFrame())
        m_page->mainFrame()->editor()->client()->writeDataToClipboardWithType(text, PlainText);
#else
    notImplemented();
#endif
}

void Pasteboard::writeSelection(Range* selectedRange, bool canSmartCopyOrDelete, Frame* frame)
{
#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
    String data = createMarkup(selectedRange, 0, AnnotateForInterchange, false, ResolveNonLocalURLs);
    if (m_page && m_page->mainFrame())
        m_page->mainFrame()->editor()->client()->writeDataToClipboardWithType(data, Markup);
#else
    notImplemented();
#endif
}

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
void Pasteboard::writeURL(const KURL& url, const String&, Frame* frame)
#else
void Pasteboard::writeURL(const KURL&, const String&, Frame*)
#endif
{
#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
    if (url.isEmpty())
        return;

    String data = url.string();
    if (m_page && m_page->mainFrame())
        m_page->mainFrame()->editor()->client()->writeDataToClipboardWithType(data, PlainText);
#else
    notImplemented();
#endif
}

void Pasteboard::writeImage(Node* node, const KURL&, const String&)
{
#if ENABLE(TIZEN_INSTALL_CONTENT) && ENABLE(TIZEN_WEBKIT_PASTEBOARD)
    WebCore::HTMLImageElement *imageElement = static_cast<WebCore::HTMLImageElement *> (node);
    if (!imageElement || !imageElement->cachedImage()
        || imageElement->cachedImage()->image()->isNull()
        || !imageElement->cachedImage()->image()->data()
        || !m_page)
        return;

    String imageName;
    String imageExtension;

    InstallContentClient* installContentClient = m_page->installContentClient();
    installContentClient->getImageNameFromPath(imageElement, imageElement->src().string(), imageName, imageExtension);
    String imagePath = "/opt/media/Images/" + imageName + "." + imageExtension;

    // It creates an image file.
    FILE* imageFp = fopen(imagePath.utf8().data(), "w");
    if (!imageFp) {
        LOG_ERROR("FILE %s CAN NOT BE OPENED TO WRITE.\n", imagePath.utf8().data());
        return;
    }

    // It copies data from the sharedBuffer into an image file.
    WebCore::SharedBuffer *sharedBuffer = imageElement->cachedImage()->image()->data();
    const char *segment = 0;
    unsigned pos = 0;
    while (unsigned int length = sharedBuffer->getSomeData(segment, pos)) {
        if (length != fwrite(segment, sizeof(char), length, imageFp)) {
            LOG_ERROR("WRITING TO FILE %s FAILED.\n", imagePath.utf8().data());
            fclose(imageFp);
            return;
        }
        pos += length;
    }
    fclose(imageFp);

    imagePath.insert("file://", 0);
    if (m_page && m_page->mainFrame())
        m_page->mainFrame()->editor()->client()->writeDataToClipboardWithType(imagePath, ImageURI);
#else
    notImplemented();
#endif // TIZEN_INSTALL_CONTENT
}

void Pasteboard::writeClipboard(Clipboard*)
{
    notImplemented();
}

void Pasteboard::clear()
{
    notImplemented();
}

bool Pasteboard::canSmartReplace()
{
    notImplemented();
    return false;
}

PassRefPtr<DocumentFragment> Pasteboard::documentFragment(Frame* frame, PassRefPtr<Range> context,
                                                          bool allowPlainText, bool& chosePlainText)
{
#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
    chosePlainText = false;

    if (!m_markupData.isEmpty()) {
        RefPtr<DocumentFragment> fragment = createFragmentFromMarkup(frame->document(), m_markupData, "", FragmentScriptingNotAllowed);
        if (fragment)
            return fragment.release();
    }

    if (allowPlainText && !m_textData.isEmpty()) {
        chosePlainText = true;
        RefPtr<DocumentFragment> fragment = createFragmentFromText(context.get(), m_textData);
        if (fragment)
            return fragment.release();
    }
    return 0;
#else
    notImplemented();
    return 0;
#endif
}

String Pasteboard::plainText(Frame*)
{
#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
    return m_textData;
#else
    notImplemented();
    return String();
#endif
}

}
