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

#ifndef WebErrorPage_h
#define WebErrorPage_h

#if ENABLE(TIZEN_ERROR_PAGE)
#include "PlatformString.h"
#include "WebPageProxy.h"
#include "WKString.h"
#include <WebKit2/WKRetainPtr.h>
#include <WebKit2/WKURL.h>
#include <libintl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wtf/text/CString.h>


typedef enum {
    EFL_ERROR_PAGE_STATUS_CANCELLED = 1,
    EFL_ERROR_PAGE_STATUS_CANT_RESOLVE,
    EFL_ERROR_PAGE_STATUS_CANT_RESOLVE_PROXY,
    EFL_ERROR_PAGE_STATUS_CANT_CONNECT,
    EFL_ERROR_PAGE_STATUS_CANT_CONNECT_PROXY,
    EFL_ERROR_PAGE_STATUS_SSL_FAILED,
    EFL_ERROR_PAGE_STATUS_IO_ERROR,
    EFL_ERROR_PAGE_STATUS_MALFORMED,
    EFL_ERROR_PAGE_STATUS_TRY_AGAIN,
}webErrorPageStatusCode;

namespace WebKit{

#define WEBKITSTR_ERROR_PAGE_TITLE        "Error Page"
#define WEBKITSTR_ERROR_PAGE_SUBFRAME_MESSAGE        "Failed to load frames"
#define WEBKITSTR_ERROR_PAGE_MESSAGE_TITLE        "Web page not available"
#define WEBKITSTR_ERROR_PAGE_MESSAGE_TITLE_TEMP        "Web page temporarily not available"
#define WEBKITSTR_ERROR_PAGE_MESSAGE        "While retrieving Web page %s, the following error occurred."
#define WEBKITSTR_ERROR_PAGE_CAUSE        "Unable to retrieve Web page. (Web page might be temporarily down or have moved to new URL)"
#define WEBKITSTR_ERROR_PAGE_SUGGESTIONS_HEADER        "The most likely cause is given below"
#define WEBKITSTR_ERROR_PAGE_SUGGESTIONS1        "Network connection not established normally"
#define WEBKITSTR_ERROR_PAGE_SUGGESTIONS2        "Check Web page URL"
#define WEBKITSTR_ERROR_PAGE_SUGGESTIONS3        "Reload Web page later"

#define MAX_LOAD_ERROR_BUFFER_SIZE 5120
#define MAX_LOAD_ERROR_BUFFER_FAILING_URL_SIZE 1024
#define MAX_LOAD_ERROR_BUFFER_MESSAGE_SIZE 1280

class WebErrorPageEfl {

public:

    WebErrorPageEfl(const char* errorDomain, int errorCode, const char* failingUrl);
    void webErrorPageLoad(WebPageProxy* page);

private:

    char* webErrorPageEflGetText(const char* messageId);
    const char* webErrorPageEflMakeErrorPageData();

    int m_webErrorPageCode;
    String m_webErrorPageDomain;
    String m_webErrorPageFailingUrl;
    String m_webErrorPageTextDomain;

};

}
#endif // TIZEN_ERROR_PAGE

#endif // WebErrorPage_h
