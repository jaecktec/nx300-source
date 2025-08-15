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
#include "WebErrorPageEfl.h"
#include "WebPageProxy.h"
#include <locale.h>

using namespace WebCore;

#if ENABLE(TIZEN_ERROR_PAGE)
namespace WebKit{

/**
 * Load Error Page Constructor.
 *
 * @param errorDomain domain of error
 * @param errorCode code of error
 * @param failingUrl error page url
 */
WebErrorPageEfl::WebErrorPageEfl(const char* errorDomain, int errorCode, const char* failingUrl)
{
    m_webErrorPageDomain = String(errorDomain);
    m_webErrorPageCode = errorCode;
    m_webErrorPageFailingUrl = String(failingUrl);
    m_webErrorPageTextDomain = String("WebKit");
}

/**
 * @internal
 * Load Error Page.
 *
 * @param page WebPageProxy for show HTMLString
 */
void WebErrorPageEfl::webErrorPageLoad(WebPageProxy* page)
{

    // if error domain is null, it is not a error.
    if (!m_webErrorPageDomain.latin1().data())
        return;

    // error_code == 0  is ok, error_code == -999 is request cancelled
    if (!m_webErrorPageCode || m_webErrorPageCode == -999)
        return;

    bindtextdomain(m_webErrorPageTextDomain.latin1().data(),WEBKIT_TEXT_DIR);

    WKRetainPtr<WKStringRef> htmlString(AdoptWK, WKStringCreateWithUTF8CString(webErrorPageEflMakeErrorPageData()));
    WKRetainPtr<WKURLRef> baseURL = m_webErrorPageFailingUrl.latin1().data() ? adoptWK(WKURLCreateWithUTF8CString(m_webErrorPageFailingUrl.latin1().data())) : 0;
    WKRetainPtr<WKURLRef> unreachableURL = m_webErrorPageFailingUrl.latin1().data() ? adoptWK(WKURLCreateWithUTF8CString(m_webErrorPageFailingUrl.latin1().data())) : 0;
    WKPageLoadAlternateHTMLString(toAPI(page), htmlString.get(), baseURL.get(), unreachableURL.get());
}

/**
 * @internal
 * Make error page data for EFL WebKit.
 *
 * @param errorDomain domain of error
 * @param errorCode code of error
 * @param failingUrl error page url
 *
 * @return error page HTML string
 */
const char* WebErrorPageEfl::webErrorPageEflMakeErrorPageData()
{
    char szBuffer[MAX_LOAD_ERROR_BUFFER_SIZE] = {0x00, };
    char szFailingURL[MAX_LOAD_ERROR_BUFFER_FAILING_URL_SIZE] = {0x00, };
    char szErrorMessage[MAX_LOAD_ERROR_BUFFER_MESSAGE_SIZE] = {0x00, };

    FILE* errorFile;

    errorFile = fopen(WEBKIT_HTML_DIR"/errorPage.html","r");

    fread(szBuffer,1,MAX_LOAD_ERROR_BUFFER_SIZE,errorFile);

    String errorHtmlString = String(const_cast<char*>(szBuffer), strlen(szBuffer));

    fclose(errorFile);

    errorHtmlString = errorHtmlString.replace("%errorPageTitle%",webErrorPageEflGetText(WEBKITSTR_ERROR_PAGE_TITLE));
    switch (m_webErrorPageCode) {
    case EFL_ERROR_PAGE_STATUS_SSL_FAILED:
    case EFL_ERROR_PAGE_STATUS_CANT_RESOLVE:
    case EFL_ERROR_PAGE_STATUS_CANT_RESOLVE_PROXY:
    case EFL_ERROR_PAGE_STATUS_CANT_CONNECT:
    case EFL_ERROR_PAGE_STATUS_CANT_CONNECT_PROXY:
        errorHtmlString = errorHtmlString.replace("%errorMessageTitle%",webErrorPageEflGetText(WEBKITSTR_ERROR_PAGE_MESSAGE_TITLE));
        break;
    default:
        errorHtmlString = errorHtmlString.replace("%errorMessageTitle%",webErrorPageEflGetText(WEBKITSTR_ERROR_PAGE_MESSAGE_TITLE_TEMP));
        break;
    }

    snprintf(szFailingURL, MAX_LOAD_ERROR_BUFFER_FAILING_URL_SIZE,"<a href=\" + unescape(\"%s\") + \"> \" + unescape(\"%s\") + \"</a>",m_webErrorPageFailingUrl.latin1().data(), m_webErrorPageFailingUrl.latin1().data());
    snprintf(szErrorMessage, MAX_LOAD_ERROR_BUFFER_MESSAGE_SIZE,webErrorPageEflGetText(WEBKITSTR_ERROR_PAGE_MESSAGE),szFailingURL);

    errorHtmlString = errorHtmlString.replace("%errorMessage%",szErrorMessage);
    errorHtmlString = errorHtmlString.replace("%errorCause%",webErrorPageEflGetText(WEBKITSTR_ERROR_PAGE_CAUSE));
    errorHtmlString = errorHtmlString.replace("%errorSuggestionsHeader%",webErrorPageEflGetText(WEBKITSTR_ERROR_PAGE_SUGGESTIONS_HEADER));
    errorHtmlString = errorHtmlString.replace("%errorSuggestions1%",webErrorPageEflGetText(WEBKITSTR_ERROR_PAGE_SUGGESTIONS1));
    errorHtmlString = errorHtmlString.replace("%errorSuggestions2%",webErrorPageEflGetText(WEBKITSTR_ERROR_PAGE_SUGGESTIONS2));
    errorHtmlString = errorHtmlString.replace("%errorSuggestions3%",webErrorPageEflGetText(WEBKITSTR_ERROR_PAGE_SUGGESTIONS3));
    snprintf(szBuffer, MAX_LOAD_ERROR_BUFFER_SIZE,"%s",errorHtmlString.latin1().data());
    return  szBuffer;

}


/**
 * @internal
 * Gets i18n text
 *
 * @param messageId request text message ID
 *
 * @return the i18n text
 */
char* WebErrorPageEfl::webErrorPageEflGetText(const char* messageId)
{
    return dgettext(m_webErrorPageTextDomain.latin1().data(), messageId);
}

}

#endif // TIZEN_ERROR_PAGE