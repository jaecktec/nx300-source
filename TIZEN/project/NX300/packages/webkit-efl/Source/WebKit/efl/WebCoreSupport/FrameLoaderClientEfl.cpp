/*
 * Copyright (C) 2006 Zack Rusin <zack@kde.org>
 * Copyright (C) 2006, 2011 Apple Inc. All rights reserved.
 * Copyright (C) 2008 Nokia Corporation and/or its subsidiary(-ies)
 * Copyright (C) 2008 Collabora Ltd. All rights reserved.
 * Copyright (C) 2008 Holger Hans Peter Freyther
 * Copyright (C) 2008 Kenneth Rohde Christiansen
 * Copyright (C) 2009-2010 ProFUSION embedded systems
 * Copyright (C) 2009-2010 Samsung Electronics
 *
 * All rights reserved.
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
#include "FrameLoaderClientEfl.h"

#include "APICast.h"
#include "DocumentLoader.h"
#include "FormState.h"
#include "FrameLoader.h"
#include "FrameNetworkingContextEfl.h"
#include "FrameTree.h"
#include "FrameView.h"
#include "HTMLFormElement.h"
#include "MIMETypeRegistry.h"
#include "NotImplemented.h"
#include "Page.h"
#include "PluginDatabase.h"
#include "ProgressTracker.h"
#include "RenderPart.h"
#include "ResourceRequest.h"
#include "Settings.h"
#include "WebKitVersion.h"
#include "ewk_logging.h"
#include "ewk_private.h"
#include <Ecore_Evas.h>
#include <wtf/text/CString.h>
#include <wtf/text/StringConcatenate.h>

#if ENABLE(TIZEN_POLICY_DECISION)
#include "Logging.h"
#include "ewk_policy_decision.h"
#endif

#if ENABLE(TIZEN_ON_LOADING_REQUESTED) || ENABLE(TIZEN_ON_WEB_DATA_RECEIVED) || ENABLE(TIZEN_ON_REDIRECTION_REQUESTED)
#include "ewk_navigation.h"
#endif

#if ENABLE(TIZEN_DOWNLOAD)
#if ENABLE(TIZEN_DOWNLOAD_SUPPORT_SSL)
#include "ResourceHandleInternal.h"
#endif    /* TIZEN_DOWNLOAD_SUPPORT_SSL */
#include "FrameLoaderTypes.h"
#endif    /* TIZEN_DOWNLOAD */

#if ENABLE(TIZEN_ON_LOADING_REQUESTED)
ewk_navigation_action_policy_decision_callback g_navigation_action_policy_decision_callback = 0;
#endif

#if ENABLE(TIZEN_ON_WEB_DATA_RECEIVED)
ewk_navigation_response_policy_decision_callback g_navigation_response_policy_decision_callback = 0;
#endif

#if ENABLE(TIZEN_ON_REDIRECTION_REQUESTED)
ewk_navigation_redirection_requested_callback g_navigation_redirection_requested_callback = 0;
#endif

using namespace WebCore;

namespace WebCore {

FrameLoaderClientEfl::FrameLoaderClientEfl(Evas_Object* view)
    : m_view(view)
    , m_frame(0)
    , m_userAgent("")
    , m_customUserAgent("")
    , m_pluginView(0)
    , m_hasSentResponseToPlugin(false)
    , m_hasRepresentation(false)
#if ENABLE(TIZEN_POLICY_DECISION)
    , m_policyDecision(0)
#endif
#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
    , m_useCurrentFrame(false)
#endif
{
}

static String composeUserAgent()
{
    return String(ewk_settings_default_user_agent_get());
}

#if ENABLE(TIZEN_DOWNLOAD)
// copied from WebKit/Misc/WebKitErrors[Private].h
enum {
    WebKitErrorCannotShowMIMEType =                             100,    
    WebKitErrorCannotShowURL =                                  101,    
    WebKitErrorFrameLoadInterruptedByPolicyChange =             102,    
    WebKitErrorCannotUseRestrictedPort =                        103,    
    WebKitErrorCannotFindPlugIn =                               200,    
    WebKitErrorCannotLoadPlugIn =                               201,    
    WebKitErrorJavaUnavailable =                                202,    
};
#endif

void FrameLoaderClientEfl::setCustomUserAgent(const String& agent)
{
    m_customUserAgent = agent;
}

#if ENABLE(TIZEN_CUSTOM_HEADERS)
void FrameLoaderClientEfl::addCustomHeader(const String& name, const String& value)
{
    m_customHeaders.add(name, value);
}

void FrameLoaderClientEfl::setCustomHeaders(const HTTPHeaderMap& headers)
{
    m_customHeaders = headers;
}
#endif

const String& FrameLoaderClientEfl::customUserAgent() const
{
    return m_customUserAgent;
}

String FrameLoaderClientEfl::userAgent(const KURL&)
{
    if (!m_customUserAgent.isEmpty())
        return m_customUserAgent;

    if (m_userAgent.isEmpty())
        m_userAgent = composeUserAgent();
    return m_userAgent;
}

#if ENABLE(TIZEN_CUSTOM_HEADERS)
HTTPHeaderMap FrameLoaderClientEfl::customHeaders(const KURL&)
{
    return m_customHeaders;
}
#endif

void FrameLoaderClientEfl::callPolicyFunction(FramePolicyFunction function, PolicyAction action)
{
    Frame* f = EWKPrivate::coreFrame(m_frame);
    ASSERT(f);
    (f->loader()->policyChecker()->*function)(action);
}

WTF::PassRefPtr<DocumentLoader> FrameLoaderClientEfl::createDocumentLoader(const ResourceRequest& request, const SubstituteData& substituteData)
{
    RefPtr<DocumentLoader> loader = DocumentLoader::create(request, substituteData);
    if (substituteData.isValid())
        loader->setDeferMainResourceDataLoad(false);
    return loader.release();
}

void FrameLoaderClientEfl::dispatchWillSubmitForm(FramePolicyFunction function, PassRefPtr<FormState>)
{
    // FIXME: This is surely too simple
    ASSERT(function);
    callPolicyFunction(function, PolicyUse);
}

void FrameLoaderClientEfl::committedLoad(DocumentLoader* loader, const char* data, int length)
{
    if (!m_pluginView)
        loader->commitData(data, length);

    // We re-check here as the plugin can have been created
    if (m_pluginView) {
        if (!m_hasSentResponseToPlugin) {
            m_pluginView->didReceiveResponse(loader->response());
            m_hasSentResponseToPlugin = true;
        }
        m_pluginView->didReceiveData(data, length);
    }
}

void FrameLoaderClientEfl::dispatchDidReplaceStateWithinPage()
{
#if ENABLE(TIZEN_ISF_PORT)
    Ecore_IMF_Context* imContext = ewk_view_imf_context_get(m_view);
    if (imContext
        && (ecore_imf_context_input_panel_state_get(imContext) == ECORE_IMF_INPUT_PANEL_STATE_SHOW)) {
        ecore_imf_context_input_panel_hide(imContext);
        ecore_imf_context_focus_out(imContext);
    }
    return;
#endif
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidPushStateWithinPage()
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidPopStateWithinPage()
{
    notImplemented();
}

#if ENABLE(TIZEN_ON_AUTHENTICATION_REQUESTED)
void FrameLoaderClientEfl::dispatchDidReceiveAuthenticationChallenge(DocumentLoader*, unsigned long  identifier, const AuthenticationChallenge& authenticationChallenge)
#else
void FrameLoaderClientEfl::dispatchDidReceiveAuthenticationChallenge(DocumentLoader*, unsigned long  identifier, const AuthenticationChallenge&)
#endif
{
#if ENABLE(TIZEN_ON_AUTHENTICATION_REQUESTED)
    String realm = authenticationChallenge.protectionSpace().realm();
    String host = authenticationChallenge.protectionSpace().host();
    const char* stringRealm = strdup(realm.utf8().data());
    const char* stringUrl = strdup(host.utf8().data());

    Ewk_Auth_Resource_Request request = { stringRealm, stringUrl, &authenticationChallenge };

    evas_object_smart_callback_call(m_view, "authentication,requested", &request);

    free(const_cast<char*>(stringRealm));
    free(const_cast<char*>(stringUrl));
#else
    notImplemented();
#endif
}

void FrameLoaderClientEfl::dispatchDidCancelAuthenticationChallenge(DocumentLoader*, unsigned long  identifier, const AuthenticationChallenge&)
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchWillSendRequest(DocumentLoader* loader, unsigned long identifier, ResourceRequest& coreRequest, const ResourceResponse& coreResponse)
{
    CString url = coreRequest.url().string().utf8();
    DBG("Resource url=%s", url.data());

#if ENABLE(TIZEN_XMLHTTPREQUEST_SECURITY)
    Ewk_Frame_Resource_Request request = { 0, identifier, EINA_FALSE, EINA_FALSE };
#else
    Ewk_Frame_Resource_Request request = { 0, identifier };
#endif
#if ENABLE(TIZEN_XMLHTTPREQUEST_SECURITY)
    if (coreRequest.requesterType() == ResourceRequest::RequesterIsScript)
        request.requester_is_script = EINA_TRUE;
#endif
    Ewk_Frame_Resource_Request orig = request; /* Initialize const fields. */

    orig.url = request.url = url.data();

    ewk_frame_request_will_send(ewk_view_frame_main_get(m_view), &request);

#if ENABLE(TIZEN_XMLHTTPREQUEST_SECURITY)
    if (request.security_error) {
        coreRequest.setSecurityError();
        if (request.url == orig.url)
            request.url = 0;
    }
#endif

    // We want to distinguish between a request for a document to be loaded into
    // the main frame, a sub-frame, or the sub-objects in that document (via Chromium).
    if (loader) {
        const FrameLoader* frameLoader = loader->frameLoader();
        const bool isMainFrameRequest = (loader == frameLoader->provisionalDocumentLoader() && frameLoader->isLoadingMainFrame());
        if (isMainFrameRequest)
            evas_object_smart_callback_call(m_view, "resource,request,willsend", &request);
    }

    if (request.url != orig.url) {
        coreRequest.setURL(KURL(KURL(), request.url));

        // Calling client might have changed our url pointer.
        // Free the new allocated string.
        free(const_cast<char*>(request.url));
    }
}

bool FrameLoaderClientEfl::shouldUseCredentialStorage(DocumentLoader*, unsigned long)
{
    notImplemented();
    return false;
}

void FrameLoaderClientEfl::assignIdentifierToInitialRequest(unsigned long identifier, DocumentLoader*, const ResourceRequest& coreRequest)
{
    CString url = coreRequest.url().string().utf8();
    DBG("Resource url=%s", url.data());

#if ENABLE(TIZEN_XMLHTTPREQUEST_SECURITY)
    Ewk_Frame_Resource_Request request = { 0, identifier, EINA_FALSE, EINA_FALSE };
#else
    Ewk_Frame_Resource_Request request = { 0, identifier };
#endif
    ewk_frame_request_assign_identifier(m_frame, &request);
}

#if ENABLE(TIZEN_PASSWORD_MANAGER)
void FrameLoaderClientEfl::submitClicked(const String &userName, const String &password, const KURL &url)
{
    ewk_frame_submit_clicked(m_frame, userName.latin1().data(), password.latin1().data(), url.string().latin1().data());
}
#endif

void FrameLoaderClientEfl::postProgressStartedNotification()
{
    ewk_frame_load_started(m_frame);
    postProgressEstimateChangedNotification();
}

void FrameLoaderClientEfl::postProgressEstimateChangedNotification()
{
    ewk_frame_load_progress_changed(m_frame);
}

void FrameLoaderClientEfl::postProgressFinishedNotification()
{
#if ENABLE(TIZEN_DOWNLOAD)
    if (m_loadError.isNull() || (!m_loadError.isNull() && m_loadError.errorCode() == WebKitErrorFrameLoadInterruptedByPolicyChange))
#else
    if (m_loadError.isNull())
#endif
        ewk_frame_load_finished(m_frame, 0, 0, 0, 0, 0);
    else {
        ewk_frame_load_finished(m_frame,
                                m_loadError.domain().utf8().data(),
                                m_loadError.errorCode(),
                                m_loadError.isCancellation(),
                                m_loadError.localizedDescription().utf8().data(),
                                m_loadError.failingURL().utf8().data());
    }
}

void FrameLoaderClientEfl::frameLoaderDestroyed()
{
    if (m_frame)
        ewk_frame_core_gone(m_frame);
    m_frame = 0;

    delete this;
}

void FrameLoaderClientEfl::dispatchDidReceiveResponse(DocumentLoader* loader, unsigned long, const ResourceResponse& response)
{
#if USE(SOUP)
    // Update our knowledge of request soup flags - some are only set
    // after the request is done.
    loader->request().setSoupMessageFlags(response.soupMessageFlags());
#else
    UNUSED_PARAM(loader);
#endif

    m_response = response;

    // make HTTP header string to check that current URI means success login
    String headerString("");
    WebCore::HTTPHeaderMap map = response.httpHeaderFields();
    WebCore::HTTPHeaderMap::const_iterator end = map.end();

    headerString.append("Status: HTTP/1.1 ");
    headerString.append(WTF::String::number(response.httpStatusCode()));
    headerString.append(" ");
    headerString.append(response.httpStatusText());
    headerString.append("\x0d\x0a");
    for (WebCore::HTTPHeaderMap::const_iterator it = map.begin(); it != end; ++it) {
        String key = it->first;
        String value = it->second;
        headerString.append(key);
        headerString.append(": ");
        headerString.append(value);
        headerString.append("\x0d\x0a"); 
    }
    headerString.append("\x0d\x0a");

    evas_object_smart_callback_call(m_view, "resource,response,received", (void*)headerString.utf8().data());
}

#if ENABLE(TIZEN_ON_REDIRECTION_REQUESTED)
bool FrameLoaderClientEfl::dispatchDidReceiveRedirectionResponse(const ResourceResponse& response)
{
    String headerString("");
    WebCore::HTTPHeaderMap map = response.httpHeaderFields();
    WebCore::HTTPHeaderMap::const_iterator end = map.end();

    for (WebCore::HTTPHeaderMap::const_iterator it = map.begin(); it != end; ++it) {
        String key = it->first;
        String value = it->second;
        headerString.append(key);
        headerString.append(": ");
        headerString.append(value);
        headerString.append("\x0d\x0a");
    }
    headerString.append("\x0d\x0a");

    if (g_navigation_redirection_requested_callback) {
        bool result = g_navigation_redirection_requested_callback(m_view, response.mimeType().utf8().data(), headerString.utf8().data());
        return result;
    }
    return true;
}
#endif

void FrameLoaderClientEfl::dispatchDecidePolicyForResponse(FramePolicyFunction function, const ResourceResponse& response, const ResourceRequest& resourceRequest)
{
    // we need to call directly here (currently callPolicyFunction does that!)
    ASSERT(function);

    if (resourceRequest.isNull()) {
        callPolicyFunction(function, PolicyIgnore);
        return;
    }

#if ENABLE(TIZEN_ON_WEB_DATA_RECEIVED)
    String headerString("");
    WebCore::HTTPHeaderMap map = response.httpHeaderFields();
    WebCore::HTTPHeaderMap::const_iterator end = map.end();

    for (WebCore::HTTPHeaderMap::const_iterator it = map.begin(); it != end; ++it) {
        String key = it->first;
        String value = it->second;
        headerString.append(key);
        headerString.append(": ");
        headerString.append(value);
        headerString.append("\x0d\x0a");
    }
    headerString.append("\x0d\x0a");

    ASSERT(m_view);

    if (g_navigation_response_policy_decision_callback) {
        bool result = g_navigation_response_policy_decision_callback(m_view, response.mimeType().utf8().data(), headerString.utf8().data(), resourceRequest.url().string().utf8().data());
        if (!result) {
            callPolicyFunction(function, PolicyIgnore);
            return;
        }
    }
#endif

#if ENABLE(TIZEN_DOWNLOAD)
#if ENABLE(TIZEN_LOG)
    LOG(Events, ">>>>>>>>>> : %s : %s", __FUNCTION__, response.mimeType().utf8().data());
    LOG(Events, "HTTP method type : %s", resourceRequest.httpMethod().utf8().data());
#endif
    Frame* frame = ewk_frame_core_get(m_frame);
    if (frame->loader()->loadType() == FrameLoadTypeDownload) {
        callPolicyFunction(function, PolicyDownload);
        return;
    }
#endif

    if (canShowMIMEType(response.mimeType())) {
        callPolicyFunction(function, PolicyUse);
        return;
    }

#if ENABLE(TIZEN_DOWNLOAD)
    // Detect to download a object if the request type is HTTP post and mime type is not registered at MimeTypeRegistery
    if (resourceRequest.httpMethod() == "POST") {
        callPolicyFunction(function, PolicyUse);
        return;
    }
#endif
    callPolicyFunction(function, PolicyDownload);
}

#if ENABLE(TIZEN_POLICY_DECISION)
void FrameLoaderClientEfl::dispatchDecidePolicyForNewWindowAction(FramePolicyFunction policyFunction, const NavigationAction& action, const ResourceRequest& resourceRequest, PassRefPtr<FormState>, const String& frameName)
#else
void FrameLoaderClientEfl::dispatchDecidePolicyForNewWindowAction(FramePolicyFunction function, const NavigationAction& action, const ResourceRequest& resourceRequest, PassRefPtr<FormState>, const String&)
#endif
{
#if !ENABLE(TIZEN_POLICY_DECISION)
    ASSERT(function);
    ASSERT(m_frame);

    if (resourceRequest.isNull()) {
        callPolicyFunction(function, PolicyIgnore);
        return;
    }

    // if not acceptNavigationRequest - look at Qt -> PolicyIgnore;
    // FIXME: do proper check and only reset forms when on PolicyIgnore
    Frame* f = EWKPrivate::coreFrame(m_frame);
    f->loader()->resetMultipleFormSubmissionProtection();
    callPolicyFunction(function, PolicyUse);
#else
    ASSERT(policyFunction);
    ASSERT(m_frame);
    ASSERT(m_view);

    if (resourceRequest.isNull()) {
        callPolicyFunction(policyFunction, PolicyIgnore);
        return;
    }

#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
    m_useCurrentFrame = false;
#endif

    if (!policyFunction)
       return;

    Frame* frame = ewk_frame_core_get(m_frame);
    
    if (resourceRequest.isNull()) {
       (frame->loader()->policyChecker()->*policyFunction)(PolicyIgnore);
       return;
    }


    AtomicString frameNameAtomic(frameName.utf8().data());
#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
    // If we get to this point it means that a link has a target that was not
    // found by the frame tree. Instead of creating a new frame, return the
    // current frame in dispatchCreatePage.
    // FIXME: How to process form submit ?
    if (action.type() == NavigationTypeFormSubmitted || action.type() == NavigationTypeFormResubmitted) {
        if (!frame->tree()->find(frameNameAtomic)) {
            frame->loader()->resetMultipleFormSubmissionProtection();
            m_useCurrentFrame = true;
        }
    }
#endif

    Ewk_Policy_Decision* policyDecision = ewk_policy_decision_new(m_frame, policyFunction);
    if (m_policyDecision)
        free(m_policyDecision);
    m_policyDecision = policyDecision;

    gboolean isHandled = false;

    LOG(Events, "new_winodw_policy,decision,requested will be called from FrameLoaderClientEfl\n");
    evas_object_smart_callback_call(m_view, "new_window_policy,decision,requested", policyDecision);

    if (!isHandled)
        ewk_policy_decision_use(m_policyDecision);
#endif
}

void FrameLoaderClientEfl::dispatchDecidePolicyForNavigationAction(FramePolicyFunction function, const NavigationAction& action, const ResourceRequest& resourceRequest, PassRefPtr<FormState>)
{
    ASSERT(function);
    ASSERT(m_frame);

    if (resourceRequest.isNull()) {
        callPolicyFunction(function, PolicyIgnore);
        return;
    }

    // if not acceptNavigationRequest - look at Qt -> PolicyIgnore;
    // FIXME: do proper check and only reset forms when on PolicyIgnore
    char* url = strdup(resourceRequest.url().string().utf8().data());

#if ENABLE(TIZEN_ON_LOADING_REQUESTED)
    if (g_navigation_action_policy_decision_callback) {
        bool retForNavigationAction = g_navigation_action_policy_decision_callback(m_view, url, static_cast<int>(action.type()));
        if (!retForNavigationAction) {
            callPolicyFunction(function, PolicyIgnore);
            return;
        }
    }
#endif

#if ENABLE(TIZEN_XMLHTTPREQUEST_SECURITY)
    Ewk_Frame_Resource_Request request = { url, 0, EINA_FALSE, EINA_FALSE };
#else
    Ewk_Frame_Resource_Request request = { url, 0 };
#endif
    bool ret = ewk_view_navigation_policy_decision(m_view, &request);
    free(url);

    PolicyAction policy;
    if (!ret)
        policy = PolicyIgnore;
    else {
        if (action.type() == NavigationTypeFormSubmitted || action.type() == NavigationTypeFormResubmitted) {
            Frame* f = EWKPrivate::coreFrame(m_frame);
            f->loader()->resetMultipleFormSubmissionProtection();
        }
        policy = PolicyUse;
    }
    callPolicyFunction(function, policy);

}

PassRefPtr<Widget> FrameLoaderClientEfl::createPlugin(const IntSize& pluginSize, HTMLPlugInElement* element, const KURL& url, const Vector<String>& paramNames, const Vector<String>& paramValues, const String& mimeType, bool loadManually)
{
    ASSERT(m_frame);
    ASSERT(m_view);

    return ewk_view_plugin_create(m_view, m_frame, pluginSize,
                                  element, url, paramNames, paramValues,
                                  mimeType, loadManually);
}

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN_ORDER)
void FrameLoaderClientEfl::reorderPlugin(RenderEmbeddedObject* renderer)
{
    ewk_frame_reorder_plugin(m_frame, renderer);
}
#endif

PassRefPtr<Frame> FrameLoaderClientEfl::createFrame(const KURL& url, const String& name, HTMLFrameOwnerElement* ownerElement, const String& referrer, bool allowsScrolling, int marginWidth, int marginHeight)
{
    ASSERT(m_frame);
    ASSERT(m_view);

    return ewk_view_frame_create(m_view, m_frame, name, ownerElement, url, referrer);
}

void FrameLoaderClientEfl::didTransferChildFrameToNewDocument(Page*)
{
    ASSERT(m_frame);

    Frame* currentFrame = EWKPrivate::coreFrame(m_frame);
    Evas_Object* currentView = ewk_frame_view_get(m_frame);
    Frame* parentFrame = currentFrame->tree()->parent();

    FrameLoaderClientEfl* client = static_cast<FrameLoaderClientEfl*>(parentFrame->loader()->client());
    Evas_Object* clientFrame = client ? client->webFrame() : 0;
    Evas_Object* clientView = ewk_frame_view_get(clientFrame);

    if (currentView != clientView) {
        ewk_frame_view_set(m_frame, clientView);
        m_view = clientView;
    }

    ASSERT(ewk_view_core_page_get(ewk_frame_view_get(m_frame)) == currentFrame->page());
}

void FrameLoaderClientEfl::transferLoadingResourceFromPage(ResourceLoader*, const ResourceRequest&, Page*)
{
}

void FrameLoaderClientEfl::redirectDataToPlugin(Widget* pluginWidget)
{
    ASSERT(!m_pluginView);
    if (!pluginWidget || !pluginWidget->isPluginView())
        return;
    m_pluginView = static_cast<PluginView*>(pluginWidget);
    m_hasSentResponseToPlugin = false;
}

PassRefPtr<Widget> FrameLoaderClientEfl::createJavaAppletWidget(const IntSize&, HTMLAppletElement*, const KURL& baseURL,
                                                                const Vector<String>& paramNames, const Vector<String>& paramValues)
{
    notImplemented();
    return 0;
}

#if ENABLE(TIZEN_PLUGIN_LOADING_FLOW)
ObjectContentType FrameLoaderClientEfl::objectContentType(const KURL& url, const String& mimeType, bool shouldPreferPlugInsForImages, bool isEmbedOrObject)
#else
ObjectContentType FrameLoaderClientEfl::objectContentType(const KURL& url, const String& mimeType, bool shouldPreferPlugInsForImages)
#endif
{
    // FIXME: once plugin support is enabled, this method needs to correctly handle the 'shouldPreferPlugInsForImages' flag. See
    // WebCore::FrameLoader::defaultObjectContentType() for an example.
    UNUSED_PARAM(shouldPreferPlugInsForImages);

    if (url.isEmpty() && mimeType.isEmpty())
        return ObjectContentNone;

    // We don't use MIMETypeRegistry::getMIMETypeForPath() because it returns "application/octet-stream" upon failure
    String type = mimeType;
#if ENABLE(TIZEN_RUN_PLUGINS_WITH_WRONG_OR_EMPTY_TYPE)
    String extension = url.path().substring(url.path().reverseFind('.') + 1);
    if (type.isEmpty())
        type = MIMETypeRegistry::getMIMETypeForExtension(extension);

    if (type.isEmpty())
        type = PluginDatabase::installedPlugins()->MIMETypeForExtension(extension); // get mime for extension using installed plugins DB
#if ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS)
    if (type.isEmpty()) { // if mime type for extension was not found try to refresh database and ask again
        PluginDatabase::installedPlugins()->refresh();
        type = PluginDatabase::installedPlugins()->MIMETypeForExtension(extension);
    }
#endif // ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS)
#else
    if (type.isEmpty())
        type = MIMETypeRegistry::getMIMETypeForExtension(url.path().substring(url.path().reverseFind('.') + 1));
#endif

    if (type.isEmpty())
#if ENABLE(TIZEN_PLUGIN_LOADING_FLOW)
        return isEmbedOrObject ? ObjectContentNone : ObjectContentFrame;
#else
        return ObjectContentFrame;
#endif

    if (MIMETypeRegistry::isSupportedImageMIMEType(type))
        return ObjectContentImage;

#if ENABLE(TIZEN_RUN_PLUGINS_WITH_WRONG_OR_EMPTY_TYPE)
    if (PluginDatabase::installedPlugins()->isMIMETypeRegistered(type))
        return WebCore::ObjectContentNetscapePlugin;

    // here mime type is not empty, but nothing for it was found - this mime type is not registered.
    // It can mean that mime type is wrong by e.g. typo error on webpage. Check for extension.
    type = MIMETypeRegistry::getMIMETypeForExtension(extension);
    if (type.isEmpty())
        type = PluginDatabase::installedPlugins()->MIMETypeForExtension(extension);
    if (type.isEmpty())
#if ENABLE(TIZEN_PLUGIN_LOADING_FLOW)
        return isEmbedOrObject ? ObjectContentNone : ObjectContentFrame;
#else
        return ObjectContentFrame;
#endif
    if (MIMETypeRegistry::isSupportedImageMIMEType(type))
        return ObjectContentImage;
    if (PluginDatabase::installedPlugins()->isMIMETypeRegistered(type))
        return WebCore::ObjectContentNetscapePlugin;
#endif

    if (MIMETypeRegistry::isSupportedNonImageMIMEType(type))
        return ObjectContentFrame;

    if (url.protocol() == "about")
        return ObjectContentFrame;

    return ObjectContentNone;
}

String FrameLoaderClientEfl::overrideMediaType() const
{
    notImplemented();
    return String();
}

void FrameLoaderClientEfl::dispatchDidClearWindowObjectInWorld(DOMWrapperWorld* world)
{
    if (world != mainThreadNormalWorld())
        return;

    Frame* coreFrame = EWKPrivate::coreFrame(m_frame);
    ASSERT(coreFrame);

    Settings* settings = coreFrame->settings();
    if (!settings || !settings->isScriptEnabled())
        return;

    Ewk_Window_Object_Cleared_Event event;
    event.context = toGlobalRef(coreFrame->script()->globalObject(mainThreadNormalWorld())->globalExec());
    event.windowObject = toRef(coreFrame->script()->globalObject(mainThreadNormalWorld()));
    event.frame = m_frame;

    evas_object_smart_callback_call(m_view, "window,object,cleared", &event);

#if ENABLE(NETSCAPE_PLUGIN_API)
    ewk_view_js_window_object_clear(m_view, m_frame);
#endif
}

void FrameLoaderClientEfl::documentElementAvailable()
{
    evas_object_smart_callback_call(m_view, "load,document,element", 0);
    return;
}

void FrameLoaderClientEfl::didPerformFirstNavigation() const
{
    ewk_frame_did_perform_first_navigation(m_frame);
}

void FrameLoaderClientEfl::registerForIconNotification(bool)
{
    notImplemented();
}

void FrameLoaderClientEfl::setMainFrameDocumentReady(bool)
{
    // this is only interesting once we provide an external API for the DOM
}

bool FrameLoaderClientEfl::hasWebView() const
{
    if (!m_view)
        return false;

    return true;
}

bool FrameLoaderClientEfl::hasFrameView() const
{
    notImplemented();
    return true;
}

void FrameLoaderClientEfl::dispatchDidFinishLoad()
{
    m_loadError = ResourceError(); /* clears previous error */
}

void FrameLoaderClientEfl::frameLoadCompleted()
{
    // Note: Can be called multiple times.
}

void FrameLoaderClientEfl::saveViewStateToItem(HistoryItem* item)
{
    ewk_frame_view_state_save(m_frame, item);
}

void FrameLoaderClientEfl::restoreViewState()
{
    ASSERT(m_frame);
    ASSERT(m_view);

    ewk_view_restore_state(m_view, m_frame);
}

void FrameLoaderClientEfl::updateGlobalHistoryRedirectLinks()
{
}

bool FrameLoaderClientEfl::shouldGoToHistoryItem(HistoryItem* item) const
{
    // FIXME: This is a very simple implementation. More sophisticated
    // implementation would delegate the decision to a PolicyDelegate.
    // See mac implementation for example.
    return item;
}

bool FrameLoaderClientEfl::shouldStopLoadingForHistoryItem(HistoryItem* item) const
{
    return true;
}

void FrameLoaderClientEfl::didDisplayInsecureContent()
{
    ewk_frame_mixed_content_displayed_set(m_frame, true);
}

void FrameLoaderClientEfl::didRunInsecureContent(SecurityOrigin*, const KURL&)
{
    ewk_frame_mixed_content_run_set(m_frame, true);
}

void FrameLoaderClientEfl::didDetectXSS(const KURL&, bool)
{
    notImplemented();
}

void FrameLoaderClientEfl::makeRepresentation(DocumentLoader*)
{
    m_hasRepresentation = true;
}

void FrameLoaderClientEfl::forceLayout()
{
    ewk_frame_force_layout(m_frame);
}

void FrameLoaderClientEfl::forceLayoutForNonHTML()
{
}

void FrameLoaderClientEfl::setCopiesOnScroll()
{
    // apparently mac specific (Qt comment)
}

void FrameLoaderClientEfl::detachedFromParent2()
{
}

void FrameLoaderClientEfl::detachedFromParent3()
{
}

void FrameLoaderClientEfl::loadedFromCachedPage()
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidHandleOnloadEvents()
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidReceiveServerRedirectForProvisionalLoad()
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidCancelClientRedirect()
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchWillPerformClientRedirect(const KURL&, double, double)
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidChangeLocationWithinPage()
{
    ewk_frame_uri_changed(m_frame);

    if (ewk_view_frame_main_get(m_view) != m_frame)
        return;
    ewk_view_uri_changed(m_view);
}

void FrameLoaderClientEfl::dispatchWillClose()
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidReceiveIcon()
{
    /* report received favicon only for main frame. */
    if (ewk_view_frame_main_get(m_view) != m_frame)
        return;

    ewk_view_frame_main_icon_received(m_view);
}

void FrameLoaderClientEfl::dispatchDidStartProvisionalLoad()
{
    ewk_frame_load_provisional(m_frame);
    if (ewk_view_frame_main_get(m_view) == m_frame)
        ewk_view_load_provisional(m_view);
}

void FrameLoaderClientEfl::dispatchDidReceiveTitle(const StringWithDirection& title)
{
    // FIXME: use direction of title.
    CString cs = title.string().utf8();
    ewk_frame_title_set(m_frame, cs.data());

    if (ewk_view_frame_main_get(m_view) != m_frame)
        return;
    ewk_view_title_set(m_view, cs.data());
}

void FrameLoaderClientEfl::dispatchDidChangeIcons(WebCore::IconType)
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidCommitLoad()
{
#if ENABLE(TIZEN_EFL_EXT_API)
    ewk_frame_title_set(m_frame, 0);
#endif
    ewk_frame_uri_changed(m_frame);
    if (ewk_view_frame_main_get(m_view) != m_frame)
        return;
    ewk_view_title_set(m_view, 0);
    ewk_view_uri_changed(m_view);
#if ENABLE(TIZEN_PAGE_CACHE)
    ewk_view_cached_page_restore(m_view);
#endif
}

void FrameLoaderClientEfl::dispatchDidFinishDocumentLoad()
{
    ewk_frame_load_document_finished(m_frame);
}

void FrameLoaderClientEfl::dispatchDidFirstLayout()
{
    ewk_frame_load_firstlayout_finished(m_frame);
}

void FrameLoaderClientEfl::dispatchDidFirstVisuallyNonEmptyLayout()
{
#if ENABLE(TIZEN_ADD_VIEW_CLEAR)
    Evas_Object* view = ewk_frame_view_get(m_frame);
    ewk_view_did_first_visually_nonempty_layout(view);
#endif
    ewk_frame_load_firstlayout_nonempty_finished(m_frame);
}

void FrameLoaderClientEfl::dispatchShow()
{
    ewk_view_load_show(m_view);
}

void FrameLoaderClientEfl::cancelPolicyCheck()
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidLoadMainResource(DocumentLoader*)
{
    notImplemented();
}

void FrameLoaderClientEfl::revertToProvisionalState(DocumentLoader*)
{
    m_hasRepresentation = true;
}

void FrameLoaderClientEfl::willChangeTitle(DocumentLoader*)
{
    // no need for, dispatchDidReceiveTitle is the right callback
}

void FrameLoaderClientEfl::didChangeTitle(DocumentLoader*)
{
    // no need for, dispatchDidReceiveTitle is the right callback
}

bool FrameLoaderClientEfl::canHandleRequest(const ResourceRequest& request) const
{
    notImplemented();
    return true;
}

bool FrameLoaderClientEfl::canShowMIMETypeAsHTML(const String& MIMEType) const
{
    notImplemented();
    return false;
}

bool FrameLoaderClientEfl::canShowMIMEType(const String& MIMEType) const
{
    if (MIMETypeRegistry::isSupportedImageMIMEType(MIMEType))
        return true;

    if (MIMETypeRegistry::isSupportedNonImageMIMEType(MIMEType))
        return true;

#if ENABLE(TIZEN_MM_PLAYER)
    if (MIMETypeRegistry::isSupportedMediaMIMEType(MIMEType)) {
        Frame* f = ewk_frame_core_get(m_frame);
        if (f && f->loader()) {
            DocumentLoader* loader = f->loader()->provisionalDocumentLoader();
            if (loader && loader->triggeringAction().type() == NavigationTypeLinkClicked)
                return false;
        }
        return true;
    }
#endif

#if ENABLE(TIZEN_DOWNLOAD)
    if (PluginDatabase::installedPlugins()->isMIMETypeRegistered(MIMEType)) {
        Frame* f = ewk_frame_core_get(m_frame);
        if (f && f->loader()) {
            DocumentLoader* loader = f->loader()->provisionalDocumentLoader();
            if (loader && loader->triggeringAction().type() == NavigationTypeLinkClicked)
                return false;
        }
        return true;
    }
#else
#if 0 // PluginDatabase is disabled until we have Plugin system done.
    if (PluginDatabase::installedPlugins()->isMIMETypeRegistered(MIMEType))
        return true;
#endif
#endif

    return false;
}

bool FrameLoaderClientEfl::representationExistsForURLScheme(const String&) const
{
    return false;
}

String FrameLoaderClientEfl::generatedMIMETypeForURLScheme(const String&) const
{
    notImplemented();
    return String();
}

void FrameLoaderClientEfl::finishedLoading(DocumentLoader* documentLoader)
{
    if (!m_pluginView) {
        if (m_hasRepresentation)
            documentLoader->writer()->setEncoding("", false);
        return;
    }
    m_pluginView->didFinishLoading();
    m_pluginView = 0;
    m_hasSentResponseToPlugin = false;
}


void FrameLoaderClientEfl::provisionalLoadStarted()
{
    notImplemented();
}

void FrameLoaderClientEfl::didFinishLoad()
{
    notImplemented();
}

void FrameLoaderClientEfl::prepareForDataSourceReplacement()
{
    notImplemented();
}

void FrameLoaderClientEfl::setTitle(const StringWithDirection& title, const KURL& url)
{
    // no need for, dispatchDidReceiveTitle is the right callback
}

void FrameLoaderClientEfl::dispatchDidReceiveContentLength(DocumentLoader*, unsigned long identifier, int dataLength)
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidFinishLoading(DocumentLoader*, unsigned long identifier)
{
#if ENABLE(TIZEN_NONEMPTY_LAYOUT)
/*
   Missed code during upversioning:
   commit f5bca62e02ebccb5f7d4e37b2bac0e81ddb3f673
*/
    if (m_frame == ewk_view_frame_main_get(m_view))
        ewk_view_dispatch_did_finish_loading(m_view);
#else
    notImplemented();
#endif
}

void FrameLoaderClientEfl::dispatchDidFailLoading(DocumentLoader* loader, unsigned long identifier, const ResourceError& err)
{
    notImplemented();
}

bool FrameLoaderClientEfl::dispatchDidLoadResourceFromMemoryCache(DocumentLoader*, const ResourceRequest&, const ResourceResponse&, int length)
{
    notImplemented();
    return false;
}

void FrameLoaderClientEfl::dispatchDidLoadResourceByXMLHttpRequest(unsigned long, const String&)
{
    notImplemented();
}

void FrameLoaderClientEfl::dispatchDidFailProvisionalLoad(const ResourceError& err)
{
    dispatchDidFailLoad(err);
}

void FrameLoaderClientEfl::dispatchDidFailLoad(const ResourceError& err)
{
#if ENABLE(TIZEN_DOWNLOAD)
    if (!err.isNull() && err.errorCode() == WebKitErrorFrameLoadInterruptedByPolicyChange)
        return;
#else
    if (!shouldFallBack(err))
        return;
#endif

    m_loadError = err;
    ewk_frame_load_error(m_frame,
                         m_loadError.domain().utf8().data(),
                         m_loadError.errorCode(), m_loadError.isCancellation(),
                         m_loadError.localizedDescription().utf8().data(),
                         m_loadError.failingURL().utf8().data());
}

void FrameLoaderClientEfl::download(ResourceHandle* rHandle, const ResourceRequest& request, const ResourceResponse& response)
{
    if (!m_view)
        return;

#if ENABLE(TIZEN_DOWNLOAD)
    if (!request.url().protocolInHTTPFamily())
        return;

    if (!rHandle)
        return;
#endif

    CString url = request.url().string().utf8();
    Ewk_Download download;

    download.url = url.data();

#if ENABLE(TIZEN_DOWNLOAD)
    CString mimeType = response.mimeType().utf8();
    download.mime_type = mimeType.data();

#if ENABLE(TIZEN_DOWNLOAD_SUPPORT_SSL)
#if USE(SOUP)
    ResourceHandleInternal* d = rHandle->getInternal();
    SoupMessage* soupMsg = 0;
    const char* cookieStr = 0;

    soupMsg = d->m_soupMessage.get();
    if (!soupMsg)
        return;

    cookieStr = soup_message_headers_get_one(soupMsg->request_headers, "Cookie");

    download.user_param = cookieStr;

    rHandle->cancel();
#endif
#endif // TIZEN_DOWNLOAD_SUPPORT_SSL
#endif // TIZEN_DOWNLOAD

    ewk_view_download_request(m_view, &download);
}

#if !ENABLE(TIZEN_DOWNLOAD)
// copied from WebKit/Misc/WebKitErrors[Private].h
enum {
    WebKitErrorCannotShowMIMEType = 100,
    WebKitErrorCannotShowURL = 101,
    WebKitErrorFrameLoadInterruptedByPolicyChange = 102,
    WebKitErrorCannotUseRestrictedPort = 103,
    WebKitErrorCannotFindPlugIn = 200,
    WebKitErrorCannotLoadPlugIn = 201,
    WebKitErrorJavaUnavailable = 202,
};
#endif

ResourceError FrameLoaderClientEfl::cancelledError(const ResourceRequest& request)
{
    ResourceError error("Error", -999, request.url().string(),
                        "Request cancelled");
    error.setIsCancellation(true);
    return error;
}

ResourceError FrameLoaderClientEfl::blockedError(const ResourceRequest& request)
{
    return ResourceError("Error", WebKitErrorCannotUseRestrictedPort, request.url().string(),
                         "Request blocked");
}

ResourceError FrameLoaderClientEfl::cannotShowURLError(const ResourceRequest& request)
{
    return ResourceError("Error", WebKitErrorCannotShowURL, request.url().string(),
                         "Cannot show URL");
}

ResourceError FrameLoaderClientEfl::interruptedForPolicyChangeError(const ResourceRequest& request)
{
    return ResourceError("Error", WebKitErrorFrameLoadInterruptedByPolicyChange,
                         request.url().string(), "Frame load interrupted by policy change");
}

ResourceError FrameLoaderClientEfl::cannotShowMIMETypeError(const ResourceResponse& response)
{
    return ResourceError("Error", WebKitErrorCannotShowMIMEType, response.url().string(),
                         "Cannot show mimetype");
}

ResourceError FrameLoaderClientEfl::fileDoesNotExistError(const ResourceResponse& response)
{
    return ResourceError("Error", -998 /* ### */, response.url().string(),
                         "File does not exist");
}

ResourceError FrameLoaderClientEfl::pluginWillHandleLoadError(const ResourceResponse&)
{
    notImplemented();
    return ResourceError("Error", 0, "", "");
}

bool FrameLoaderClientEfl::shouldFallBack(const ResourceError& error)
{
    return !(error.isCancellation() || (error.errorCode() == WebKitErrorFrameLoadInterruptedByPolicyChange));
}

bool FrameLoaderClientEfl::canCachePage() const
{
#if ENABLE(TIZEN_PAGE_CACHE)
    return true;
#else
    return false;
#endif
}

Frame* FrameLoaderClientEfl::dispatchCreatePage(const NavigationAction& action)
{
#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
    Evas_Object* mainFrame;
    if (m_useCurrentFrame)
        // jw00.jeong: block create new view, do not support multiple view.
        mainFrame = ewk_view_frame_main_get(m_view); //ewk_view_form_window_get(m_view));
    else {
        Evas_Object* newView = ewk_view_window_create(m_view, EINA_FALSE, EINA_FALSE, 0, action, String());
        if (!newView)
            mainFrame = m_frame;
        else
            mainFrame = ewk_view_frame_main_get(newView);
    }
#else
    if (!m_view)
        return 0;

    Evas_Object* newView = ewk_view_window_create(m_view, false, 0);
    Evas_Object* mainFrame;
    if (!newView)
        mainFrame = m_frame;
    else
        mainFrame = ewk_view_frame_main_get(newView);
#endif

    return EWKPrivate::coreFrame(mainFrame);
}

void FrameLoaderClientEfl::dispatchUnableToImplementPolicy(const ResourceError&)
{
    notImplemented();
}

void FrameLoaderClientEfl::setMainDocumentError(DocumentLoader* loader, const ResourceError& error)
{
    if (!m_pluginView)
        return;
    m_pluginView->didFail(error);
    m_pluginView = 0;
    m_hasSentResponseToPlugin = false;
}

void FrameLoaderClientEfl::startDownload(const ResourceRequest& request, const String& /* suggestedName */)
{
    if (!m_view)
        return;

    CString url = request.url().string().utf8();
    Ewk_Download download;

    download.url = url.data();
    ewk_view_download_request(m_view, &download);
}

void FrameLoaderClientEfl::updateGlobalHistory()
{
    notImplemented();
}

void FrameLoaderClientEfl::savePlatformDataToCachedFrame(CachedFrame*)
{
    notImplemented();
}

void FrameLoaderClientEfl::transitionToCommittedFromCachedFrame(CachedFrame*)
{
}

void FrameLoaderClientEfl::transitionToCommittedForNewPage()
{
    ASSERT(m_frame);
    ASSERT(m_view);

    ewk_frame_view_create_for_view(m_frame, m_view);

    if (m_frame == ewk_view_frame_main_get(m_view)) {
        ewk_view_frame_view_creation_notify(m_view);
#if ENABLE(TIZEN_NONEMPTY_LAYOUT)
/*
   Missed code during upversioning:
   commit 69ff5d612b2913e6dbaa4caac11cb5753c29ba74
*/
        ewk_view_transition_to_commited_for_newpage(m_view);
#else
        ewk_view_frame_main_cleared(m_view);
#endif
    }

}

void FrameLoaderClientEfl::didSaveToPageCache()
{
}

void FrameLoaderClientEfl::didRestoreFromPageCache()
{
}

void FrameLoaderClientEfl::dispatchDidBecomeFrameset(bool)
{
}

PassRefPtr<FrameNetworkingContext> FrameLoaderClientEfl::createNetworkingContext()
{
    return FrameNetworkingContextEfl::create(EWKPrivate::coreFrame(m_frame));
}

}
