/*
 * Copyright (C) 2008 Alp Toker <alp@atoker.com>
 * Copyright (C) 2008 Xan Lopez <xan@gnome.org>
 * Copyright (C) 2008, 2010 Collabora Ltd.
 * Copyright (C) 2009 Holger Hans Peter Freyther
 * Copyright (C) 2009 Gustavo Noronha Silva <gns@gnome.org>
 * Copyright (C) 2009 Christian Dywan <christian@imendio.com>
 * Copyright (C) 2009, 2010, 2011 Igalia S.L.
 * Copyright (C) 2009 John Kjellberg <john.kjellberg@power.alstom.com>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#include "config.h"
#include "ResourceHandle.h"

#include "Base64.h"
#include "CachedResourceLoader.h"
#include "ChromeClient.h"
#include "CookieJarSoup.h"
#include "FileSystem.h"
#include "Frame.h"
#include "GOwnPtrSoup.h"
#include "HTTPParsers.h"
#include "Logging.h"
#include "MIMETypeRegistry.h"
#include "NotImplemented.h"
#include "Page.h"
#include "ResourceError.h"
#include "ResourceHandleClient.h"
#include "ResourceHandleInternal.h"
#include "ResourceResponse.h"
#include "SharedBuffer.h"
#include "TextEncoding.h"
#include <errno.h>
#include <fcntl.h>
#include <gio/gio.h>
#include <glib.h>
#define LIBSOUP_USE_UNSTABLE_REQUEST_API
#include <libsoup/soup-request-http.h>
#include <libsoup/soup-requester.h>
#include <libsoup/soup.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <wtf/text/CString.h>

#if ENABLE(TIZEN_HTTP_HEADER_REQUEST_APPEND)
#include <wtf/HashMap.h>
#endif

#if ENABLE(TIZEN_CERTIFICATE_HANDLING)
#if PLATFORM(EFL) && USE(SOUP)
ewk_certificate_confirmation_callback g_certificate_confirmation_callback = 0;
#endif
#endif /* TIZEN_CERTIFICATE_HANDLING */

#if ENABLE(BLOB)
#include "BlobData.h"
#include "BlobRegistryImpl.h"
#include "BlobStorageData.h"
#endif

#if ENABLE(FILE_SYSTEM)
#include "AsyncFileSystem.h"
#include "DOMFileSystemBase.h"
#include "LocalFileSystem.h"
#endif

#if ENABLE(TIZEN_ON_AUTHENTICATION_REQUESTED)
#include "CredentialStorage.h"
#endif

namespace WebCore {

#define READ_BUFFER_SIZE 8192

#if ENABLE(TIZEN_HTTP_HEADER_REQUEST_APPEND)
AdditionalHeaderMap WebCore::ResourceHandle::m_additionalHeaderMap;
#endif

class WebCoreSynchronousLoader : public ResourceHandleClient {
    WTF_MAKE_NONCOPYABLE(WebCoreSynchronousLoader);
public:
    WebCoreSynchronousLoader(ResourceError&, ResourceResponse &, Vector<char>&);
    ~WebCoreSynchronousLoader();

    virtual void didReceiveResponse(ResourceHandle*, const ResourceResponse&);
    virtual void didReceiveData(ResourceHandle*, const char*, int, int encodedDataLength);
    virtual void didFinishLoading(ResourceHandle*, double /*finishTime*/);
    virtual void didFail(ResourceHandle*, const ResourceError&);

    void run();

private:
    ResourceError& m_error;
    ResourceResponse& m_response;
    Vector<char>& m_data;
    bool m_finished;
    GMainLoop* m_mainLoop;
};

WebCoreSynchronousLoader::WebCoreSynchronousLoader(ResourceError& error, ResourceResponse& response, Vector<char>& data)
    : m_error(error)
    , m_response(response)
    , m_data(data)
    , m_finished(false)
{
    m_mainLoop = g_main_loop_new(0, false);
}

WebCoreSynchronousLoader::~WebCoreSynchronousLoader()
{
    g_main_loop_unref(m_mainLoop);
}

void WebCoreSynchronousLoader::didReceiveResponse(ResourceHandle*, const ResourceResponse& response)
{
    m_response = response;
}

void WebCoreSynchronousLoader::didReceiveData(ResourceHandle*, const char* data, int length, int)
{
    m_data.append(data, length);
}

void WebCoreSynchronousLoader::didFinishLoading(ResourceHandle*, double)
{
    g_main_loop_quit(m_mainLoop);
    m_finished = true;
}

void WebCoreSynchronousLoader::didFail(ResourceHandle* handle, const ResourceError& error)
{
    m_error = error;
    didFinishLoading(handle, 0);
}

void WebCoreSynchronousLoader::run()
{
    if (!m_finished)
        g_main_loop_run(m_mainLoop);
}

static void cleanupSoupRequestOperation(ResourceHandle*, bool isDestroying);
static void sendRequestCallback(GObject*, GAsyncResult*, gpointer);
static void readCallback(GObject*, GAsyncResult*, gpointer);
static void closeCallback(GObject*, GAsyncResult*, gpointer);
static bool startNonHTTPRequest(ResourceHandle*, KURL);

ResourceHandleInternal::~ResourceHandleInternal()
{
}

ResourceHandle::~ResourceHandle()
{
    cleanupSoupRequestOperation(this, true);
}

static void ensureSessionIsInitialized(SoupSession* session)
{
#if ENABLE(TIZEN_TIMEOUT_FIX)
    static const int slpTimeout = 30;
#endif

    if (g_object_get_data(G_OBJECT(session), "webkit-init"))
        return;

    SoupCookieJar* jar = SOUP_COOKIE_JAR(soup_session_get_feature(session, SOUP_TYPE_COOKIE_JAR));
    if (!jar)
        soup_session_add_feature(session, SOUP_SESSION_FEATURE(defaultCookieJar()));
    else
        setDefaultCookieJar(jar);

    if (!soup_session_get_feature(session, SOUP_TYPE_LOGGER) && LogNetwork.state == WTFLogChannelOn) {
        SoupLogger* logger = soup_logger_new(static_cast<SoupLoggerLogLevel>(SOUP_LOGGER_LOG_BODY), -1);
        soup_session_add_feature(session, SOUP_SESSION_FEATURE(logger));
        g_object_unref(logger);
    }

    if (!soup_session_get_feature(session, SOUP_TYPE_REQUESTER)) {
        SoupRequester* requester = soup_requester_new();
        soup_session_add_feature(session, SOUP_SESSION_FEATURE(requester));
        g_object_unref(requester);
    }

#if ENABLE(TIZEN_TIMEOUT_FIX)
    g_object_set(session,
                 SOUP_SESSION_TIMEOUT, slpTimeout,
                 NULL);
#endif
    g_object_set_data(G_OBJECT(session), "webkit-init", reinterpret_cast<void*>(0xdeadbeef));
}

void ResourceHandle::prepareForURL(const KURL& url)
{
    GOwnPtr<SoupURI> soupURI(soup_uri_new(url.string().utf8().data()));
    if (!soupURI)
        return;
    soup_session_prepare_for_uri(ResourceHandle::defaultSession(), soupURI.get());
}

// All other kinds of redirections, except for the *304* status code
// (SOUP_STATUS_NOT_MODIFIED) which needs to be fed into WebCore, will be
// handled by soup directly.
static gboolean statusWillBeHandledBySoup(guint statusCode)
{
    if (SOUP_STATUS_IS_TRANSPORT_ERROR(statusCode)
#if ENABLE(TIZEN_SOUP_HANDLE_STATUS_CODE_5XX_AFTER_RECEIVING_HTTP_BODY)
        || SOUP_STATUS_IS_SERVER_ERROR(statusCode)
#endif
        || (SOUP_STATUS_IS_REDIRECTION(statusCode) && (statusCode != SOUP_STATUS_NOT_MODIFIED))
        || (statusCode == SOUP_STATUS_UNAUTHORIZED))
        return true;

    return false;
}

// Called each time the message is going to be sent again except the first time.
// It's used mostly to let webkit know about redirects.
static void restartedCallback(SoupMessage* msg, gpointer data)
{
#if ENABLE(TIZEN_RESTARTED_CALLBACK_BUG_FIX)
    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);
#else
    ResourceHandle* handle = static_cast<ResourceHandle*>(data);
#endif
    if (!handle)
        return;
    ResourceHandleInternal* d = handle->getInternal();
    if (d->m_cancelled)
        return;

#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] restartedCallback: Request Redirected to = %s\n", soup_uri_to_string(soup_message_get_uri(msg), false));
#endif

    GOwnPtr<char> uri(soup_uri_to_string(soup_message_get_uri(msg), false));
    String location = String::fromUTF8(uri.get());
    if (location.isEmpty()) location = String(uri.get());
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] restartedCallback: handle->firstRequest().url() = %s, location =  %s,  length = %d\n", handle->firstRequest().url().string().utf8().data(), location.utf8().data(),  location.length());
#endif
    KURL newURL = KURL(handle->firstRequest().url(), location);
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] restartedCallback: host = %s, newURL =  %s, length = %d\n", (soup_message_get_uri(msg))->host, newURL.string().utf8().data(), newURL.string().length());
#endif

    ResourceRequest request = handle->firstRequest();
    ResourceResponse response;
    request.setURL(newURL);
    request.setHTTPMethod(msg->method);
    response.updateFromSoupMessage(msg);

    // Should not set Referer after a redirect from a secure resource to non-secure one.
    if (!request.url().protocolIs("https") && protocolIs(request.httpReferrer(), "https")) {
        request.clearHTTPReferrer();
        soup_message_headers_remove(msg->request_headers, "Referer");
    }
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] restartedCallback: willSendSequest called with redirected request = %s\n", request.url().string().utf8().data());
#endif

    if (d->client())
#if ENABLE(TIZEN_RESTARTED_CALLBACK_BUG_FIX)
        d->client()->willSendRequest(handle.get(), request, response);
#else
        d->client()->willSendRequest(handle, request, response);
#endif

    if (d->m_cancelled)
        return;

    // Update the first party in case the base URL changed with the redirect
    String firstPartyString = request.firstPartyForCookies().string();
    if (!firstPartyString.isEmpty()) {
        GOwnPtr<SoupURI> firstParty(soup_uri_new(firstPartyString.utf8().data()));
        soup_message_set_first_party(d->m_soupMessage.get(), firstParty.get());
    }
}

static void contentSniffedCallback(SoupMessage*, const char*, GHashTable*, gpointer);

static void gotHeadersCallback(SoupMessage* msg, gpointer data)
{
#if ENABLE(TIZEN_LOG)
    LOG(Network,"[Network] ResourceHandleSoup gotHeadersCallback : msg->method = %s, msg->status_code = %d\n",
                msg->method, msg->status_code);
#endif

    // For 401, we will accumulate the resource body, and only use it
    // in case authentication with the soup feature doesn't happen.
    // For 302 we accumulate the body too because it could be used by
    // some servers to redirect with a clunky http-equiv=REFRESH
    if (statusWillBeHandledBySoup(msg->status_code)) {
        soup_message_body_set_accumulate(msg->response_body, TRUE);
        return;
    }

    // For all the other responses, we handle each chunk ourselves,
    // and we don't need msg->response_body to contain all of the data
    // we got, when we finish downloading.
    soup_message_body_set_accumulate(msg->response_body, FALSE);

    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);

#if ENABLE(TIZEN_CERTIFICATE_HANDLING)
#if PLATFORM(EFL) && USE(SOUP)
    bool isTrusted = false;

    if (handle && g_certificate_confirmation_callback) {
        char* uri = soup_uri_to_string(soup_message_get_uri(msg), false);
        if (WebCore::protocolIs(String(uri), "https")) { // only for https sites
            if (soup_message_get_flags (msg) & SOUP_MESSAGE_CERTIFICATE_TRUSTED)
                isTrusted = true;

            GTlsCertificate* certificate = NULL;
            GTlsCertificateFlags errors = G_TLS_CERTIFICATE_VALIDATE_ALL;
            const gchar* certificate_pem = NULL;
            g_object_get(msg, SOUP_MESSAGE_TLS_CERTIFICATE, &certificate, SOUP_MESSAGE_TLS_ERRORS, &errors, NULL); // get peer Certificate for error case
            if (certificate)
                g_object_get(G_OBJECT (certificate), "certificate-pem", &certificate_pem, NULL); // get Certificate PEM Data

            bool shouldContinue = g_certificate_confirmation_callback(isTrusted, uri, g_strdup(certificate_pem), (int)errors);

            if (!shouldContinue) { // if user decided not to continue
                handle->cancel();  // cancel libsoup message
                if (ResourceHandleClient* client = handle->client()) {
                    ResourceError error(g_quark_to_string(SOUP_HTTP_ERROR),
                            SOUP_STATUS_SSL_FAILED,
                            uri,
                            isTrusted ? "Loading page cancelled."
                                        /* Generally we shouldn't get 'isTrusted == true' here because g_certificate_confirmation_callback
                                           should rather return false only when certificate is untrusted. */
                                      : "Loading page cancelled because of untrusted connection.");
                    client->didFail(handle.get(), error);
                }
                g_free(uri);
                return;
            }
        }
        g_free(uri);
    }
#endif /* PLATFORM (EFL) && USE(SOUP) */
#endif /* TIZEN_CERTIFICATE_HANDLING */

    // The content-sniffed callback will handle the response if WebCore
    // require us to sniff.
    if (!handle || statusWillBeHandledBySoup(msg->status_code))
        return;

    if (handle->shouldContentSniff()) {
        // Avoid MIME type sniffing if the response comes back as 304 Not Modified.
        if (msg->status_code == SOUP_STATUS_NOT_MODIFIED) {
            soup_message_disable_feature(msg, SOUP_TYPE_CONTENT_SNIFFER);
            g_signal_handlers_disconnect_by_func(msg, reinterpret_cast<gpointer>(contentSniffedCallback), handle.get());
        } else
            return;
    }

    ResourceHandleInternal* d = handle->getInternal();
    if (d->m_cancelled)
        return;
    ResourceHandleClient* client = handle->client();
    if (!client)
        return;

    ASSERT(d->m_response.isNull());

    d->m_response.updateFromSoupMessage(msg);
    client->didReceiveResponse(handle.get(), d->m_response);
}

static void wroteBodyDataCallback(SoupMessage*, SoupBuffer* buffer, gpointer data)
{
    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);
    if (!handle)
        return;

    ASSERT(buffer);
    ResourceHandleInternal* internal = handle->getInternal();
    internal->m_bodyDataSent += buffer->length;

    if (internal->m_cancelled)
        return;
    ResourceHandleClient* client = handle->client();
    if (!client)
        return;

    client->didSendData(handle.get(), internal->m_bodyDataSent, internal->m_bodySize);
}

// This callback will not be called if the content sniffer is disabled in startHTTPRequest.
static void contentSniffedCallback(SoupMessage* msg, const char* sniffedType, GHashTable *params, gpointer data)
{

    if (statusWillBeHandledBySoup(msg->status_code))
        return;

    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);
    if (!handle)
        return;
    ResourceHandleInternal* d = handle->getInternal();
    if (d->m_cancelled)
        return;
    ResourceHandleClient* client = handle->client();
    if (!client)
        return;

    ASSERT(d->m_response.isNull());

    if (sniffedType) {
        const char* officialType = soup_message_headers_get_one(msg->response_headers, "Content-Type");
        if (!officialType || strcmp(officialType, sniffedType)) {
            GString* str = g_string_new(sniffedType);
            if (params) {
                GHashTableIter iter;
                gpointer key, value;
                g_hash_table_iter_init(&iter, params);
                while (g_hash_table_iter_next(&iter, &key, &value)) {
                    g_string_append(str, "; ");
                    soup_header_g_string_append_param(str, static_cast<const char*>(key), static_cast<const char*>(value));
                }
            }
            d->m_response.setSniffedContentType(str->str);
            g_string_free(str, TRUE);
        }
    }

    d->m_response.updateFromSoupMessage(msg);
    client->didReceiveResponse(handle.get(), d->m_response);
}

static void gotChunkCallback(SoupMessage* msg, SoupBuffer* chunk, gpointer data)
{
#if ENABLE(TIZEN_LOG)
    LOG(Network,"[Network] Data receive from libsoup\n");
    LOG(Network,"[Network] ResourceHandleSoup::gotChunkCallback\n");
    LOG(Network,"====================================================================== \n");
    LOG(Network,"- length = %d \n", chunk->length);
    LOG(Network,"- data :\n");
    LOG(Network,"%s\n\n",chunk->data);
    LOG(Network,"====================================================================== \n");
#endif
    if (statusWillBeHandledBySoup(msg->status_code))
        return;

    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);
    if (!handle)
        return;
    ResourceHandleInternal* d = handle->getInternal();
    if (d->m_cancelled)
        return;
    ResourceHandleClient* client = handle->client();
    if (!client)
        return;

    ASSERT(!d->m_response.isNull());

    // FIXME: https://bugs.webkit.org/show_bug.cgi?id=19793
    // -1 means we do not provide any data about transfer size to inspector so it would use
    // Content-Length headers or content size to show transfer size.
    client->didReceiveData(handle.get(), chunk->data, chunk->length, -1);
}

static void finishedCallback(SoupMessage* msg, gpointer data)
{
    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);
    if (!handle)
        return;
    handle->getInternal()->m_finished = true;
}

static void cleanupSoupRequestOperation(ResourceHandle* handle, bool isDestroying = false)
{
    ResourceHandleInternal* d = handle->getInternal();

    if (d->m_soupRequest)
        d->m_soupRequest.clear();

    if (d->m_inputStream)
        d->m_inputStream.clear();

    d->m_cancellable.clear();

    if (d->m_soupMessage) {
        g_signal_handlers_disconnect_matched(d->m_soupMessage.get(), G_SIGNAL_MATCH_DATA,
                                             0, 0, 0, 0, handle);
        d->m_soupMessage.clear();
    }

    if (d->m_buffer) {
        g_slice_free1(READ_BUFFER_SIZE, d->m_buffer);
        d->m_buffer = 0;
    }

    if (!isDestroying)
        handle->deref();
}

static bool soupErrorShouldCauseLoadFailure(GError* error, SoupMessage* message)
{
    // Libsoup treats some non-error conditions as errors, including redirects and 304 Not Modified responses.
    return message && SOUP_STATUS_IS_TRANSPORT_ERROR(message->status_code) || error->domain == G_IO_ERROR;
}

static ResourceError convertSoupErrorToResourceError(GError* error, SoupRequest* request, SoupMessage* message = 0)
{
    ASSERT(error);
    ASSERT(request);

    GOwnPtr<char> uri(soup_uri_to_string(soup_request_get_uri(request), FALSE));
    if (message && SOUP_STATUS_IS_TRANSPORT_ERROR(message->status_code)) {
        return ResourceError(g_quark_to_string(SOUP_HTTP_ERROR),
                             static_cast<gint>(message->status_code),
                             uri.get(),
                             String::fromUTF8(message->reason_phrase));
    }

    // Non-transport errors are handled differently.
    return ResourceError(g_quark_to_string(G_IO_ERROR),
                         error->code,
                         uri.get(),
                         String::fromUTF8(error->message));
}

static void sendRequestCallback(GObject* source, GAsyncResult* res, gpointer data)
{
#if ENABLE(TIZEN_LOG)
    LOG(Network,"[REDIRECTION FLOW WEBCORE] ResourceHandleSoup sendRequestCallback called\n");
#endif
    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);

    ResourceHandleInternal* d = handle->getInternal();
    ResourceHandleClient* client = handle->client();

    if (d->m_gotChunkHandler) {
        // No need to call gotChunkHandler anymore. Received data will
        // be reported by readCallback
        if (g_signal_handler_is_connected(d->m_soupMessage.get(), d->m_gotChunkHandler))
            g_signal_handler_disconnect(d->m_soupMessage.get(), d->m_gotChunkHandler);
    }

    if (d->m_cancelled || !client) {
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] ResourceHandleSoup sendRequestCallback, if (d->m_cancelled || !client)\n");
#endif
        cleanupSoupRequestOperation(handle.get());
        return;
    }

    GOwnPtr<GError> error;
    GInputStream* in = soup_request_send_finish(d->m_soupRequest.get(), res, &error.outPtr());
    if (error) {
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] ResourceHandleSoup sendRequestCallback, if (error)\n");
#endif
        SoupMessage* soupMessage = d->m_soupMessage.get();

        if (soupErrorShouldCauseLoadFailure(error.get(), soupMessage)) {
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] ResourceHandleSoup sendRequestCallback, if (soupErrorShouldCauseLoadFailure(error.get(), soupMessage))\n");
#endif
            client->didFail(handle.get(), convertSoupErrorToResourceError(error.get(), d->m_soupRequest.get(), soupMessage));
            cleanupSoupRequestOperation(handle.get());
            return;
        }
        
#if ENABLE(TIZEN_SOUP_HANDLE_STATUS_CODE_5XX_AFTER_RECEIVING_HTTP_BODY)
        if (d->m_soupMessage && SOUP_STATUS_IS_SERVER_ERROR(soupMessage->status_code)) {
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] ResourceHandleSoup sendRequestCallback, if (d->m_soupMessage && SOUP_STATUS_IS_SERVER_ERROR(soupMessage->status_code))\n");
#endif
                if (!(soupMessage->response_body) || (soupMessage->response_body->length == 0)) {
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] ResourceHandleSoup sendRequestCallback, if (soupErrorShouldCauseLoadFailure(error.get(), soupMessage))\n");
#endif
                        SoupURI* uri = soup_request_get_uri(d->m_soupRequest.get());
                        GOwnPtr<char> uriStr(soup_uri_to_string(uri, false));
                        gint errorCode = static_cast<gint>(soupMessage->status_code);
                        const gchar* errorMsg = soupMessage->reason_phrase;
                        const gchar* quarkStr = g_quark_to_string(SOUP_HTTP_ERROR);
                        ResourceError resourceError(quarkStr, errorCode, uriStr.get(), String::fromUTF8(errorMsg));

                        cleanupSoupRequestOperation(handle.get());
                        client->didFail(handle.get(), resourceError);
                        return;
                }
        }
#endif

        if (soupMessage && statusWillBeHandledBySoup(soupMessage->status_code)) {
            ASSERT(d->m_response.isNull());

            d->m_response.updateFromSoupMessage(soupMessage);
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] sendRequestcallback: willSendRequest api, on error, client->didReceiveResponse called\n");
#endif
            client->didReceiveResponse(handle.get(), d->m_response);

            // WebCore might have cancelled the job in the while. We
            // must check for response_body->length and not
            // response_body->data as libsoup always creates the
            // SoupBuffer for the body even if the length is 0
            if (!d->m_cancelled && soupMessage->response_body->length)
                client->didReceiveData(handle.get(), soupMessage->response_body->data,
                                       soupMessage->response_body->length, soupMessage->response_body->length);
        }

        // didReceiveData above might have canceled this operation. If not, inform the client we've finished loading.
        if (!d->m_cancelled && client)
            client->didFinishLoading(handle.get(), 0);

        cleanupSoupRequestOperation(handle.get());
        return;
    }

#if ENABLE(TIZEN_SOUP_NOT_ALLOW_BROWSE_LOCAL_DIRECTORY)
    KURL url = handle->firstRequest().url();
    if (url.isLocalFile() && g_file_test(url.path().utf8().data(), G_FILE_TEST_IS_DIR)) {
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] sendRequestcallback: if (url.isLocalFile() && g_file_test(url.path().utf8().data(), G_FILE_TEST_IS_DIR))\n");
#endif
        gint errorCode = SOUP_STATUS_IO_ERROR;
        const gchar* quarkStr = g_quark_to_string(G_IO_ERROR);
        ResourceError resourceError(quarkStr, errorCode, url.string(), String::fromUTF8("Is a directory"));
        cleanupSoupRequestOperation(handle.get());
        client->didFail(handle.get(), resourceError);
        return;
    }
#endif

    if (d->m_cancelled) {
#if ENABLE(TIZEN_LOG)
    LOG(Network, "[REDIRECTION FLOW WEBCORE] sendRequestcallback: if (d->m_cancelled)\n");
#endif
        cleanupSoupRequestOperation(handle.get());
        return;
    }

    d->m_inputStream = adoptGRef(in);
    d->m_buffer = static_cast<char*>(g_slice_alloc(READ_BUFFER_SIZE));

    // If not using SoupMessage we need to call didReceiveResponse now.
    // (This will change later when SoupRequest supports content sniffing.)
    if (!d->m_soupMessage) {
        d->m_response.setURL(handle->firstRequest().url());
        const gchar* contentType = soup_request_get_content_type(d->m_soupRequest.get());
        d->m_response.setMimeType(extractMIMETypeFromMediaType(contentType));
        d->m_response.setTextEncodingName(extractCharsetFromMediaType(contentType));
        d->m_response.setExpectedContentLength(soup_request_get_content_length(d->m_soupRequest.get()));
#if ENABLE(TIZEN_LOG)
        LOG(Network, "[REDIRECTION FLOW WEBCORE] sendRequestcallback: willSendRequest api, non error, client->didReceiveResponse called\n");
#endif
        client->didReceiveResponse(handle.get(), d->m_response);

        if (d->m_cancelled) {
            cleanupSoupRequestOperation(handle.get());
            return;
        }
    }

#if ENABLE(TIZEN_LOG)
    LOG(Network,"[Network] ResourceHandleSoup sendRequestCallback : Read data via g_input_stream_read_async\n");
#endif
    g_input_stream_read_async(d->m_inputStream.get(), d->m_buffer, READ_BUFFER_SIZE,
                              G_PRIORITY_DEFAULT, d->m_cancellable.get(), readCallback, handle.get());
}

#if ENABLE(TIZEN_ON_AUTHENTICATION_REQUESTED)
static void authenticatedCallback(SoupMessage* message, SoupAuth* auth, gboolean, gpointer data)
{
    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);
    if (!handle)
        return;

    ResourceHandleInternal* d = handle->getInternal();
    if (!d)
        return;

    SoupSession* session = handle->defaultSession();

    const char* realm = soup_auth_get_realm(auth);
    SoupURI* uri = soup_message_get_uri(message);
    const char* host = soup_uri_get_host(uri);
    unsigned int port = soup_uri_get_port(uri);
    const char* protocol = soup_uri_get_scheme(uri);
    const char* scheme = soup_auth_get_scheme_name(auth);

    // FIXME : should consider ProtectionSpaceProxy type
    ProtectionSpaceServerType serverType;
    if (equalIgnoringCase(String::fromUTF8(protocol), "http"))
        serverType = ProtectionSpaceServerHTTP;
    else if (equalIgnoringCase(String::fromUTF8(protocol), "https"))
        serverType = ProtectionSpaceServerHTTPS;
    else {
        notImplemented();
        return;
    }

    // FIXME : should consider other authenticationScheme
    ProtectionSpaceAuthenticationScheme authenticationScheme = ProtectionSpaceAuthenticationSchemeDefault;
    if (serverType == ProtectionSpaceServerHTTP) {
        if (equalIgnoringCase(String::fromUTF8(scheme), "basic"))
            authenticationScheme = ProtectionSpaceAuthenticationSchemeHTTPBasic;
        else if (equalIgnoringCase(String::fromUTF8(scheme), "digest"))
            authenticationScheme = ProtectionSpaceAuthenticationSchemeHTTPDigest;
        else {
            notImplemented();
            return;
        }
    } else {
        notImplemented();
        return;
    }

    d->m_soupAuth = auth;
    soup_session_pause_message(session, message);

    ProtectionSpace protectionSpace(WTF::String::fromUTF8(host), port, serverType, WTF::String::fromUTF8(realm), authenticationScheme);
    Credential credential = d->m_initialCredential;
    handle->didReceiveAuthenticationChallenge(AuthenticationChallenge(protectionSpace, credential, 0, d->m_response, ResourceError(), handle));
}
#endif

static bool addFileToSoupMessageBody(SoupMessage* message, const String& fileNameString, size_t offset, size_t lengthToSend, unsigned long& totalBodySize)
{
    GOwnPtr<GError> error;
    CString fileName = fileSystemRepresentation(fileNameString);
    GMappedFile* fileMapping = g_mapped_file_new(fileName.data(), false, &error.outPtr());
    if (error)
        return false;

    gsize bufferLength = lengthToSend;
    if (!lengthToSend)
        bufferLength = g_mapped_file_get_length(fileMapping);
    totalBodySize += bufferLength;

    SoupBuffer* soupBuffer = soup_buffer_new_with_owner(g_mapped_file_get_contents(fileMapping) + offset,
                                                        bufferLength,
                                                        fileMapping,
                                                        reinterpret_cast<GDestroyNotify>(g_mapped_file_unref));
    soup_message_body_append_buffer(message->request_body, soupBuffer);
    soup_buffer_free(soupBuffer);
    return true;
}

#if ENABLE(BLOB)
static bool blobIsOutOfDate(const BlobDataItem& blobItem)
{
    ASSERT(blobItem.type == BlobDataItem::File);
    if (blobItem.expectedModificationTime == BlobDataItem::doNotCheckFileChange)
        return false;

    time_t fileModificationTime;
    if (!getFileModificationTime(blobItem.path, fileModificationTime))
        return true;

    return fileModificationTime != static_cast<time_t>(blobItem.expectedModificationTime);
}

static void addEncodedBlobItemToSoupMessageBody(SoupMessage* message, const BlobDataItem& blobItem, unsigned long& totalBodySize)
{
    if (blobItem.type == BlobDataItem::Data) {
        totalBodySize += blobItem.length;
        soup_message_body_append(message->request_body, SOUP_MEMORY_TEMPORARY,
                                 blobItem.data->data() + blobItem.offset, blobItem.length);
        return;
    }

    ASSERT(blobItem.type == BlobDataItem::File);
    if (blobIsOutOfDate(blobItem))
        return;

    addFileToSoupMessageBody(message,
                             blobItem.path,
                             blobItem.offset,
                             blobItem.length == BlobDataItem::toEndOfFile ? 0 : blobItem.length,
                             totalBodySize);
}

static void addEncodedBlobToSoupMessageBody(SoupMessage* message, const FormDataElement& element, unsigned long& totalBodySize)
{
    RefPtr<BlobStorageData> blobData = static_cast<BlobRegistryImpl&>(blobRegistry()).getBlobDataFromURL(KURL(ParsedURLString, element.m_blobURL));
    if (!blobData)
        return;

    for (size_t i = 0; i < blobData->items().size(); ++i)
        addEncodedBlobItemToSoupMessageBody(message, blobData->items()[i], totalBodySize);
}
#endif // ENABLE(BLOB)

static bool addFormElementsToSoupMessage(SoupMessage* message, const char* contentType, FormData* httpBody, unsigned long& totalBodySize)
{
    soup_message_body_set_accumulate(message->request_body, FALSE);
    size_t numElements = httpBody->elements().size();
    for (size_t i = 0; i < numElements; i++) {
        const FormDataElement& element = httpBody->elements()[i];

        if (element.m_type == FormDataElement::data) {
            totalBodySize += element.m_data.size();
            soup_message_body_append(message->request_body, SOUP_MEMORY_TEMPORARY,
                                     element.m_data.data(), element.m_data.size());
            continue;
        }

        if (element.m_type == FormDataElement::encodedFile) {
            if (!addFileToSoupMessageBody(message ,
                                         element.m_filename,
                                         0 /* offset */,
                                         0 /* lengthToSend */,
                                         totalBodySize))
                return false;
            continue;
        }

#if ENABLE(BLOB)
        ASSERT(element.m_type == FormDataElement::encodedBlob);
        addEncodedBlobToSoupMessageBody(message, element, totalBodySize);
#endif
    }
    return true;
}

static bool startHTTPRequest(ResourceHandle* handle)
{
    ASSERT(handle);
#if ENABLE(TIZEN_LOG)
    LOG(Network,"[Network] ResourceHandleSoup startHTTPRequest\n");
#endif

    SoupSession* session = handle->defaultSession();
    ensureSessionIsInitialized(session);
    SoupRequester* requester = SOUP_REQUESTER(soup_session_get_feature(session, SOUP_TYPE_REQUESTER));

    ResourceHandleInternal* d = handle->getInternal();

    ResourceRequest request(handle->firstRequest());
    KURL url(request.url());
    url.removeFragmentIdentifier();
    request.setURL(url);

    d->m_finished = false;

    GOwnPtr<GError> error;
    d->m_soupRequest = adoptGRef(soup_requester_request(requester, url.string().utf8().data(), &error.outPtr()));
    if (error) {
        d->m_soupRequest = 0;
        return false;
    }

    d->m_soupMessage = adoptGRef(soup_request_http_get_message(SOUP_REQUEST_HTTP(d->m_soupRequest.get())));
    if (!d->m_soupMessage)
        return false;

    SoupMessage* soupMessage = d->m_soupMessage.get();
    request.updateSoupMessage(soupMessage);

#if USE(TIZEN_LOG)
    LOG(Network,"[Network] ResourceHandleSoup startHttp : Register callbacks\n");
#endif
    if (!handle->shouldContentSniff())
        soup_message_disable_feature(soupMessage, SOUP_TYPE_CONTENT_SNIFFER);
    else
        g_signal_connect(soupMessage, "content-sniffed", G_CALLBACK(contentSniffedCallback), handle);

    g_signal_connect(soupMessage, "restarted", G_CALLBACK(restartedCallback), handle);
    g_signal_connect(soupMessage, "got-headers", G_CALLBACK(gotHeadersCallback), handle);
    g_signal_connect(soupMessage, "wrote-body-data", G_CALLBACK(wroteBodyDataCallback), handle);
#if ENABLE(TIZEN_ON_AUTHENTICATION_REQUESTED)
    g_signal_connect(soupMessage, "authenticate", G_CALLBACK(authenticatedCallback), handle);
#endif
    d->m_gotChunkHandler = g_signal_connect(soupMessage, "got-chunk", G_CALLBACK(gotChunkCallback), handle);
    d->m_finishedHandler = g_signal_connect(soupMessage, "finished", G_CALLBACK(finishedCallback), handle);

    String firstPartyString = request.firstPartyForCookies().string();
    if (!firstPartyString.isEmpty()) {
        GOwnPtr<SoupURI> firstParty(soup_uri_new(firstPartyString.utf8().data()));
        soup_message_set_first_party(soupMessage, firstParty.get());
    }

    FormData* httpBody = d->m_firstRequest.httpBody();
    CString contentType = d->m_firstRequest.httpContentType().utf8().data();
    if (httpBody && !httpBody->isEmpty()
        && !addFormElementsToSoupMessage(soupMessage, contentType.data(), httpBody, d->m_bodySize)) {
        // We failed to prepare the body data, so just fail this load.
        g_signal_handlers_disconnect_matched(soupMessage, G_SIGNAL_MATCH_DATA, 0, 0, 0, 0, handle);
        d->m_soupMessage.clear();
        return false;
    }

    // balanced by a deref() in cleanupSoupRequestOperation, which should always run
    handle->ref();

    // Make sure we have an Accept header for subresources; some sites
    // want this to serve some of their subresources
    if (!soup_message_headers_get_one(soupMessage->request_headers, "Accept"))
        soup_message_headers_append(soupMessage->request_headers, "Accept", "*/*");

#if ENABLE(TIZEN_HTTP_HEADER_REQUEST_APPEND)
    //FIXME : Should be removed below header settings after application sets these headers
//    if (!soup_message_headers_get_one(soupMessage->request_headers, "Accept-Language"))
//        soup_message_headers_append(soupMessage->request_headers, "Accept-Language", "ko-kr,ko;q=0.8,en-us;q=0.5,en;q=0.3");

    if (!soup_message_headers_get_one(soupMessage->request_headers, "Accept-Charset"))
        soup_message_headers_append(soupMessage->request_headers, "Accept-Charset", "iso-8859-1, utf-8, utf16, *;q=0.1");

    if (!soup_message_headers_get_one(soupMessage->request_headers, "x-Wap-Proxy-Cookie"))
        soup_message_headers_append(soupMessage->request_headers, "x-Wap-Proxy-Cookie", "none");
#if 0 // Urgent fix. Browser comes to crash.
    AdditionalHeaderMap::iterator it = WebCore::ResourceHandle::getAdditionalHeaderMap().begin();
    AdditionalHeaderMap::iterator end = WebCore::ResourceHandle::getAdditionalHeaderMap().end();

    for (; it != end; ++it) {
         if (soup_message_headers_get_one(soupMessage->request_headers, (*it).first))
             soup_message_headers_replace(soupMessage->request_headers, (*it).first, (*it).second);
         else
             soup_message_headers_append(soupMessage->request_headers, (*it).first, (*it).second);
    }
#endif
#endif

#if ENABLE(TIZEN_LOG)
    LOG(Network,"[Network] ResourceHandleSoup startHttp : Invoke webkit_soup_request_send_async\n");
#endif

    // Send the request only if it's not been explicitly deferred.
    if (!d->m_defersLoading) {
        d->m_cancellable = adoptGRef(g_cancellable_new());
        soup_request_send_async(d->m_soupRequest.get(), d->m_cancellable.get(), sendRequestCallback, handle);
    }

    return true;
}

bool ResourceHandle::start(NetworkingContext* context)
{
    ASSERT(!d->m_soupMessage);

    // The frame could be null if the ResourceHandle is not associated to any
    // Frame, e.g. if we are downloading a file.
    // If the frame is not null but the page is null this must be an attempted
    // load from an unload handler, so let's just block it.
    // If both the frame and the page are not null the context is valid.
    if (context && !context->isValid())
        return false;

#if ENABLE(TIZEN_ON_AUTHENTICATION_REQUESTED)
    if ((!d->m_user.isEmpty() || !d->m_pass.isEmpty()) && !firstRequest().url().protocolInHTTPFamily()) {
        // Credentials for ftp can only be passed in URL, the didReceiveAuthenticationChallenge delegate call won't be made.
        KURL urlWithCredentials(firstRequest().url());
        urlWithCredentials.setUser(d->m_user);
        urlWithCredentials.setPass(d->m_pass);
        firstRequest().setURL(urlWithCredentials);
    }

    // <rdar://problem/7174050> - For URLs that match the paths of those previously challenged for HTTP Basic authentication,
    // try and reuse the credential preemptively, as allowed by RFC 2617.
    //if (shouldUseCredentialStorage && firstRequest().url().protocolInHTTPFamily()) {
    bool shouldUseCredentialStorage = client()->shouldUseCredentialStorage(this);

    if (!shouldUseCredentialStorage && firstRequest().url().protocolInHTTPFamily()) {
        if (d->m_user.isEmpty() && d->m_pass.isEmpty()) {
            // <rdar://problem/7174050> - For URLs that match the paths of those previously challenged for HTTP Basic authentication,
            // try and reuse the credential preemptively, as allowed by RFC 2617.
            d->m_initialCredential = CredentialStorage::get(firstRequest().url());
        } else {
            // If there is already a protection space known for the URL, update stored credentials before sending a request.
            // This makes it possible to implement logout by sending an XMLHttpRequest with known incorrect credentials, and aborting it immediately
            // (so that an authentication dialog doesn't pop up).
            CredentialStorage::set(Credential(d->m_user, d->m_pass, CredentialPersistenceNone), firstRequest().url());
        }
    }
#else
    if (!(d->m_user.isEmpty() || d->m_pass.isEmpty())) {
        // If credentials were specified for this request, add them to the url,
        // so that they will be passed to NetworkRequest.
        KURL urlWithCredentials(firstRequest().url());
        urlWithCredentials.setUser(d->m_user);
        urlWithCredentials.setPass(d->m_pass);
        d->m_firstRequest.setURL(urlWithCredentials);
    }
#endif

    KURL url = firstRequest().url();
    String urlString = url.string();
    String protocol = url.protocol();

    // Used to set the authentication dialog toplevel; may be NULL
    d->m_context = context;

    if (equalIgnoringCase(protocol, "http") || equalIgnoringCase(protocol, "https")) {
        if (startHTTPRequest(this))
            return true;
    }

    if (startNonHTTPRequest(this, url))
        return true;

    // Error must not be reported immediately
    this->scheduleFailure(InvalidURLFailure);

    return true;
}

void ResourceHandle::cancel()
{
    d->m_cancelled = true;
    if (d->m_soupMessage)
        soup_session_cancel_message(defaultSession(), d->m_soupMessage.get(), SOUP_STATUS_CANCELLED);
    else if (d->m_cancellable)
        g_cancellable_cancel(d->m_cancellable.get());
}

static bool hasBeenSent(ResourceHandle* handle)
{
    ResourceHandleInternal* d = handle->getInternal();

    return d->m_cancellable;
}

void ResourceHandle::platformSetDefersLoading(bool defersLoading)
{
    if (d->m_cancelled)
        return;

    // We only need to take action here to UN-defer loading.
    if (defersLoading)
        return;

    // We need to check for d->m_soupRequest because the request may
    // have raised a failure (for example invalid URLs). We cannot
    // simply check for d->m_scheduledFailure because it's cleared as
    // soon as the failure event is fired.
    if (!hasBeenSent(this) && d->m_soupRequest) {
        d->m_cancellable = adoptGRef(g_cancellable_new());
        soup_request_send_async(d->m_soupRequest.get(), d->m_cancellable.get(), sendRequestCallback, this);
        return;
    }

    if (d->m_deferredResult) {
        GRefPtr<GAsyncResult> asyncResult = adoptGRef(d->m_deferredResult.leakRef());
        readCallback(G_OBJECT(d->m_inputStream.get()), asyncResult.get(), this);
    }
}

bool ResourceHandle::loadsBlocked()
{
    return false;
}

bool ResourceHandle::willLoadFromCache(ResourceRequest&, Frame*)
{
    // Not having this function means that we'll ask the user about re-posting a form
    // even when we go back to a page that's still in the cache.
    notImplemented();
    return false;
}

void ResourceHandle::loadResourceSynchronously(NetworkingContext* context, const ResourceRequest& request, StoredCredentials /*storedCredentials*/, ResourceError& error, ResourceResponse& response, Vector<char>& data)
{
#if ENABLE(BLOB)
    if (request.url().protocolIs("blob")) {
        blobRegistry().loadResourceSynchronously(request, error, response, data);
        return;
    }
#endif

    WebCoreSynchronousLoader syncLoader(error, response, data);
    RefPtr<ResourceHandle> handle = create(context, request, &syncLoader, false /*defersLoading*/, false /*shouldContentSniff*/);
    if (!handle)
        return;

    // If the request has already failed, do not run the main loop, or else we'll block indefinitely.
    if (handle->d->m_scheduledFailureType != NoFailure)
        return;

    syncLoader.run();
}

static void closeCallback(GObject* source, GAsyncResult* res, gpointer data)
{
    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);

    ResourceHandleInternal* d = handle->getInternal();
    g_input_stream_close_finish(d->m_inputStream.get(), res, 0);
    cleanupSoupRequestOperation(handle.get());
}

static void readCallback(GObject* source, GAsyncResult* asyncResult, gpointer data)
{
#if ENABLE(TIZEN_LOG)
    LOG(Network,"[Network] ResourceHandleSoup readCallback\n");
#endif
    RefPtr<ResourceHandle> handle = static_cast<ResourceHandle*>(data);

    ResourceHandleInternal* d = handle->getInternal();
    ResourceHandleClient* client = handle->client();

    if (d->m_cancelled || !client) {
        cleanupSoupRequestOperation(handle.get());
        return;
    }

    if (d->m_defersLoading) {
        d->m_deferredResult = asyncResult;
        return;
    }

    GOwnPtr<GError> error;
    gssize bytesRead = g_input_stream_read_finish(d->m_inputStream.get(), asyncResult, &error.outPtr());
    if (error) {
        client->didFail(handle.get(), convertSoupErrorToResourceError(error.get(), d->m_soupRequest.get()));
        cleanupSoupRequestOperation(handle.get());
        return;
    }

    if (!bytesRead) {
        // We inform WebCore of load completion now instead of waiting for the input
        // stream to close because the input stream is closed asynchronously.
        client->didFinishLoading(handle.get(), 0);
        g_input_stream_close_async(d->m_inputStream.get(), G_PRIORITY_DEFAULT, 0, closeCallback, handle.get());
        return;
    }

    // It's mandatory to have sent a response before sending data
    ASSERT(!d->m_response.isNull());

    client->didReceiveData(handle.get(), d->m_buffer, bytesRead, bytesRead);

    // didReceiveData may cancel the load, which may release the last reference.
    if (d->m_cancelled || !client) {
        cleanupSoupRequestOperation(handle.get());
        return;
    }

#if ENABLE(TIZEN_LOG)
    LOG(Network,"[Network] ResourceHandleSoup readCallback\n");
#endif
    g_input_stream_read_async(d->m_inputStream.get(), d->m_buffer, READ_BUFFER_SIZE, G_PRIORITY_DEFAULT,
                              d->m_cancellable.get(), readCallback, handle.get());
}

static bool startNonHTTPRequest(ResourceHandle* handle, KURL url)
{
    ASSERT(handle);

    if (handle->firstRequest().httpMethod() != "GET" && handle->firstRequest().httpMethod() != "POST")
        return false;

    SoupSession* session = handle->defaultSession();
    ensureSessionIsInitialized(session);
    SoupRequester* requester = SOUP_REQUESTER(soup_session_get_feature(session, SOUP_TYPE_REQUESTER));
    ResourceHandleInternal* d = handle->getInternal();

#if ENABLE(FILE_SYSTEM)
    CString urlStr;

    if (url.protocolIs("filesystem")) {
        AsyncFileSystem::Type type;
        String filePath;
        DOMFileSystemBase::crackFileSystemURL(url, type, filePath);
        String filesystemPath =  "file://" + LocalFileSystem::localFileSystem().fileSystemBasePath() + filePath;
        urlStr = filesystemPath.utf8();
    } else
        urlStr = url.string().utf8();
#else
    CString urlStr = url.string().utf8();
#endif

    GOwnPtr<GError> error;
    d->m_soupRequest = adoptGRef(soup_requester_request(requester, urlStr.data(), &error.outPtr()));
    if (error) {
        d->m_soupRequest = 0;
        return false;
    }

    // balanced by a deref() in cleanupSoupRequestOperation, which should always run
    handle->ref();

    // Send the request only if it's not been explicitly deferred.
    if (!d->m_defersLoading) {
        d->m_cancellable = adoptGRef(g_cancellable_new());
        soup_request_send_async(d->m_soupRequest.get(), d->m_cancellable.get(), sendRequestCallback, handle);
    }

    return true;
}

SoupSession* ResourceHandle::defaultSession()
{
    static SoupSession* session = 0;
    // Values taken from http://www.browserscope.org/  following
    // the rule "Do What Every Other Modern Browser Is Doing". They seem
    // to significantly improve page loading time compared to soup's
    // default values.
#if ENABLE(TIZEN_SESSION_CONNECTION_PER_HOST_TUNNING)
    static const int maxConnections = 60;
    static const int maxConnectionsPerHost = 12;
#else
    static const int maxConnections = 35;
    static const int maxConnectionsPerHost = 6;
#endif

    if (!session) {
        session = soup_session_async_new();
        g_object_set(session,
                     SOUP_SESSION_MAX_CONNS, maxConnections,
                     SOUP_SESSION_MAX_CONNS_PER_HOST, maxConnectionsPerHost, 
                     NULL);
    }

    return session;
}

#if ENABLE(TIZEN_PAUSE_NETWORK)
bool ResourceHandle::suspendRequest()
{
    if (d->m_soupMessage.get()) {

/*      FIXME: checking if status-code != 0 is too much!
        There can be situation that connection is initialised (so we can pause message)
        but status code is 0.
        We should instead connect to "request-started" SoupSession callback and allow to
        pause only requests which had request-started called. Another choice is to check
        if SoupMessage's internal io_data is != NULL but there is no API for this.

        gint intval;
        g_object_get (d->m_soupMessage.get(), "status-code", &intval,
                                               NULL);
        g_message("ResourceHandle::suspendRequest status-code is: %d", intval);
        if (intval != 0)
*/
	    soup_session_pause_message(defaultSession(), d->m_soupMessage.get());
    }
    return true;
}

bool ResourceHandle::resumeRequest()
{
    if (d->m_soupMessage.get()) {
/*
        FIXME: checking if status-code != 0 is too much!
        see suspendRequest comment for details
        gint intval;
        g_object_get (d->m_soupMessage.get(), "status-code", &intval,
                                               NULL);
        g_message("ResourceHandle::resumedRequest status-code is: %d", intval);
        if (intval != 0)
*/
        soup_session_unpause_message(defaultSession(), d->m_soupMessage.get());
    }
    return true;
}
#endif

#if ENABLE(TIZEN_ON_AUTHENTICATION_REQUESTED)
void ResourceHandle::didReceiveAuthenticationChallenge(const AuthenticationChallenge& challenge)
{
    ASSERT(d->m_currentWebChallenge.isNull());

    d->m_currentWebChallenge = challenge;

    if (client())
        client()->didReceiveAuthenticationChallenge(this, d->m_currentWebChallenge);
}

void ResourceHandle::receivedCredential(const AuthenticationChallenge& challenge, const Credential& credential)
{
    if (challenge != d->m_currentWebChallenge)
        return;

    // FIXME: Support empty credentials. Currently, an empty credential cannot be stored in WebCore credential storage, as that's empty value for its map.
    if (credential.isEmpty()) {
        receivedRequestToContinueWithoutCredential(challenge);
        return;
    }

    if (credential.persistence() == CredentialPersistenceForSession) {
       Credential webCredential(credential.user(), credential.password(), CredentialPersistenceNone);

        KURL urlToStore;
        if (challenge.failureResponse().httpStatusCode() == 401)
            urlToStore = firstRequest().url();

        CredentialStorage::set(webCredential, challenge.protectionSpace(), urlToStore);

        soup_auth_authenticate(d->m_soupAuth.get(), credential.user().utf8().data(), credential.password().utf8().data());
        soup_session_unpause_message(defaultSession(), d->m_soupMessage.get());
    } else {
        soup_auth_authenticate(d->m_soupAuth.get(), credential.user().utf8().data(), credential.password().utf8().data());
        soup_session_unpause_message(defaultSession(), d->m_soupMessage.get());
    }

    clearAuthentication();
}

void ResourceHandle::receivedRequestToContinueWithoutCredential(const AuthenticationChallenge& challenge)
{
    ASSERT(!challenge.isNull());

    if (challenge != d->m_currentWebChallenge)
        return;

    soup_auth_authenticate(d->m_soupAuth.get(), String("").utf8().data(), String("").utf8().data());
    soup_session_unpause_message(defaultSession(), d->m_soupMessage.get());

    clearAuthentication();
}

void ResourceHandle::receivedCancellation(const AuthenticationChallenge& challenge)
{
    if (challenge != d->m_currentWebChallenge)
        return;

    clearAuthentication();
    soup_session_unpause_message(defaultSession(), d->m_soupMessage.get());
}
#endif

}
