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

#ifndef WKPageTizen_h
#define WKPageTizen_h

#include <Eina.h>
#include <WebKit2/WKBase.h>
#include <WebKit2/WKGeometry.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*WKPageShowReaderForArticleCallback)(WKPageRef page, WKStringRef readerUrl, WKStringRef readerHtml, const void* clientInfo);
// html5 external video callback
typedef void (*WKPageHTML5VideoCallback)(WKPageRef page, WKStringRef url, WKStringRef cookie, const void* clientInfo);

struct WKPageTizenClient {
    int                                                                 version;
    const void *                                                        clientInfo;

    // Version 0
    WKPageShowReaderForArticleCallback                                  showReaderForArticle;
    // html5 video external player
    WKPageHTML5VideoCallback                                            processHTML5Video;
};
typedef struct WKPageTizenClient WKPageTizenClient;

enum { kWKPageTizenClientCurrentVersion = 0 };

WK_EXPORT void WKPageSetPageTizenClient(WKPageRef page, const WKPageTizenClient* client);

/* Tizen Experimental feature */
WK_EXPORT WKImageRef WKPageCreateSnapshot(WKPageRef page, WKRect viewArea, float scaleFactor);

/* RSS Related */

typedef enum {
    LINK_TYPE_EFL_NONE,
    LINK_TYPE_EFL_RSS,
    LINK_TYPE_EFL_ATOM
} LinkTypeEfl;

struct WKRssItemEfl {
    const char* href;
    const char* title;
    LinkTypeEfl type;
};

typedef void (*WKPageGetRssItemsFunction)(const Eina_List*, WKErrorRef, void*);
WK_EXPORT void WKPageGetRssItems(WKPageRef page, void* context, WKPageGetRssItemsFunction function);

/* WK2 Recording Surface features */
WK_EXPORT void WKPageRecordingSurfaceSetEnable(WKPageRef page, bool enable);

/* WK2 ContextMenu Additional API */
WK_EXPORT WKStringRef WKPageContextMenuCopyAbsoluteLinkURLString(WKPageRef page);
WK_EXPORT WKStringRef WKPageContextMenuCopyAbsoluteImageURLString(WKPageRef page);

#ifdef __cplusplus
}
#endif

#endif /* WKPageTizen_h */
