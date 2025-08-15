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
#include "WKPageTizen.h"

#include "WebImage.h"
#include "WebPageProxy.h"

#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
#include <efl/RssItemEfl.h>
#endif

using namespace WebKit;

void WKPageSetPageTizenClient(WKPageRef pageRef, const WKPageTizenClient* wkClient)
{
    toImpl(pageRef)->initializeTizenClient(wkClient);
}

WKImageRef WKPageCreateSnapshot(WKPageRef pageRef, WKRect viewArea, float scaleFactor)
{
    RefPtr<WebImage> webImage = toImpl(pageRef)->createSnapshot(toIntRect(viewArea), scaleFactor);
    return toAPI(webImage.release().leakRef());
}

void WKPageGetRssItems(WKPageRef page, void* context, WKPageGetRssItemsFunction callback)
{
#if ENABLE(TIZEN_SUPPORT_RSS_LINK_PARSING)
    toImpl(page)->getRssItems(RssCallback::create(context, callback));
#endif
}

void WKPageRecordingSurfaceSetEnable(WKPageRef page, bool enable)
{
#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
    toImpl(page)->recordingSurfaceSetEnableSet(enable);
#endif
}

WKStringRef WKPageContextMenuCopyAbsoluteLinkURLString(WKPageRef page)
{
#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
    return toCopiedAPI(toImpl(page)->contextMenuAbsoluteLinkURLString());
#else
    return toCopiedAPI(String());
#endif
}

WKStringRef WKPageContextMenuCopyAbsoluteImageURLString(WKPageRef page)
{
#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
    return toCopiedAPI(toImpl(page)->contextMenuAbsoluteImageURLString());
#else
    return toCopiedAPI(String());
#endif
}
