/*
 * Copyright (C) 2012 Samsung Electronics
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
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin St, Fifth Floor,
 * Boston, MA  02110-1301, USA.
 */

#include "config.h"
#include "FileDownloaderEfl.h"

#include <WebCore/NotImplemented.h>

#if ENABLE(TIZEN_DOWNLOAD)
#include "Base64.h"
#include "DataReference.h"
#include "Download.h"
#include "WebFrame.h"
#include "WebPage.h"
#include <WebCore/Frame.h>
#include <WebCore/FrameLoader.h>
#include <WebCore/NetworkingContext.h>
#endif //TIZEN_DOWNLOAD

using namespace WebCore;

namespace WebKit {

PassOwnPtr<FileDownloaderEfl> FileDownloaderEfl::create(Download* download)
{
    return adoptPtr(new FileDownloaderEfl(download));
}

FileDownloaderEfl::FileDownloaderEfl(Download* download)
    : m_download(download)
#if ENABLE(TIZEN_DOWNLOAD)
    , m_receivedDataLength(0)
    , m_bufferCapacity(64*1024) // FIXME: find proper value or give a chance to adjust it for client
    , m_fileHandle(invalidPlatformFileHandle)
#endif //TIZEN_DOWNLOAD
{
    ASSERT(download);
}

FileDownloaderEfl::~FileDownloaderEfl()
{
}

#if ENABLE(TIZEN_DOWNLOAD)
void FileDownloaderEfl::start(WebPage* initiatingPage, ResourceRequest& request)
#else
void FileDownloaderEfl::start(WebPage*, ResourceRequest&)
#endif //TIZEN_DOWNLOAD
{
#if ENABLE(TIZEN_DOWNLOAD)
    m_initiatingPage = initiatingPage;
    m_initialResourceRequest = request;

    if (m_initialResourceRequest.httpUserAgent().isEmpty()) {
        String userAgent;
        if (m_initiatingPage)
            userAgent = m_initiatingPage->userAgent();

        // FIXME: should get real User Agent
        if (userAgent.isEmpty())
            userAgent = "Mozilla/5.0 (Unknown; Linux armv7l) AppleWebKit/534.16+ (KHTML, like Gecko) Version/5.0 Safari/534.16+";

        m_initialResourceRequest.setHTTPUserAgent(userAgent);
    }

    NetworkingContext* context = m_initiatingPage?m_initiatingPage->mainWebFrame()->coreFrame()->loader()->networkingContext():NULL;
    m_resourceHandle = ResourceHandle::create(context, m_initialResourceRequest, this, false, true);

    m_download->didStart();
#else
    notImplemented();
#endif //TIZEN_DOWNLOAD
}

#if ENABLE(TIZEN_DOWNLOAD)
void FileDownloaderEfl::startWithHandle(WebPage* initiatingPage, ResourceHandle* handle, const ResourceResponse& response)
{
    ASSERT(m_download);
    ASSERT(handle);

    m_initiatingPage = initiatingPage;
    m_download->didStart();

    // reference count for handle is increased here
    m_resourceHandle = handle;

    m_resourceHandle->setClient(this);

    // FIXME : This line should be review by Keunsoon Lee.
    m_initialResourceRequest = m_resourceHandle->firstRequest();
    didReceiveResponse(m_resourceHandle.get(), response);
}

void FileDownloaderEfl::cancel()
{
    ASSERT(m_download);
    ASSERT(m_resourceHandle);

    m_resourceHandle->cancel();
    m_download->didCancel(CoreIPC::DataReference());
}

void FileDownloaderEfl::platformInvalidate()
{
}

void FileDownloaderEfl::didDecideDestination(const String& destination, bool allowOverwrite)
{
    if (destination.isEmpty() ||
            !destination.contains(PlatformFilePathSeparator)) {
        m_resourceHandle->cancel();
        sendFailWithError(kWKErrorCodeDownloadCannotOpenFile);
        return;
    }

    String directory = destination.left(destination.reverseFind(PlatformFilePathSeparator));
    if (!directory.isEmpty() && !fileExists(directory))  {
        m_resourceHandle->cancel();
        sendFailWithError(kWKErrorCodeDownloadCannotOpenFile);
        return;
    }

    if (!allowOverwrite && fileExists(destination)) {
        m_resourceHandle->cancel();
        sendFailWithError(kWKErrorCodeDownloadFileAlreadyExists);
        return;
    }

    m_filePath = destination;
    m_download->didCreateDestination(m_filePath);
}

void FileDownloaderEfl::sendFailWithError(int errorCode)
{
    String localizedDescription;

    switch (errorCode) {
    case kWKErrorCodeDownloadCannotOpenFile:
        localizedDescription = "Cannot open file";
        break;

    case kWKErrorCodeDownloadFileAlreadyExists:
        localizedDescription = " File already exists";
        break;

    default:
        break;
    }

    ResourceError resourceError("Download", errorCode, m_initialResourceRequest.url().string(), localizedDescription);
    didFail(m_resourceHandle.get(), resourceError);
}

void FileDownloaderEfl::decideFilePath()
{
    String suggestedFileName = m_resourceResponse.suggestedFilename();

    if (suggestedFileName.isEmpty())
        suggestedFileName = decodeURLEscapeSequences(m_initialResourceRequest.url().lastPathComponent());

    if (suggestedFileName.isEmpty())
        suggestedFileName = m_initialResourceRequest.url().host();

    bool allowOverwrite;
    m_download->decideDestinationWithSuggestedFilename(suggestedFileName, allowOverwrite);
}
#endif //TIZEN_DOWNLOAD

#if ENABLE(TIZEN_DOWNLOAD)
void FileDownloaderEfl::didReceiveResponse(ResourceHandle* h, const ResourceResponse& response)
{
    m_resourceResponse = response;
    m_download->didReceiveResponse(response);

    if (m_filePath.isEmpty())
        decideFilePath();
}
#else
void FileDownloaderEfl::didReceiveResponse(ResourceHandle*, const ResourceResponse&)
{
    notImplemented();
}
#endif //TIZEN_DOWNLOAD

#if ENABLE(TIZEN_DOWNLOAD)
void FileDownloaderEfl::didReceiveData(ResourceHandle*, const char* data, int size, int encodedDataLength)
{
    if (m_fileHandle == invalidPlatformFileHandle)
        openDownloadFile();

    int writtenLength = writeToDownloadFile(data, size);
    if (writtenLength) {
        m_receivedDataLength += writtenLength;
        m_download->didReceiveData(m_receivedDataLength);
    }
}
#else
void FileDownloaderEfl::didReceiveData(ResourceHandle*, const char*, int, int)
{
    notImplemented();
}
#endif //TIZEN_DOWNLOAD

void FileDownloaderEfl::didFinishLoading(ResourceHandle*, double)
{
#if ENABLE(TIZEN_DOWNLOAD)
    ASSERT(m_download);

    closeDownloadFile();
    m_download->didFinish();
#else
    notImplemented();
#endif //TIZEN_DOWNLOAD
}

#if ENABLE(TIZEN_DOWNLOAD)
void FileDownloaderEfl::didFail(ResourceHandle*, const ResourceError& error)
{
    ASSERT(m_download);

    closeDownloadFile();
    m_download->didFail(error, CoreIPC::DataReference());
}
#else
void FileDownloaderEfl::didFail(ResourceHandle*, const ResourceError&)
{
    notImplemented();
}
#endif //TIZEN_DOWNLOAD

bool FileDownloaderEfl::shouldUseCredentialStorage(ResourceHandle*)
{
    return false;
}

#if ENABLE(TIZEN_DOWNLOAD)
void FileDownloaderEfl::didReceiveAuthenticationChallenge(ResourceHandle*, const AuthenticationChallenge& authenticationChallenge)
{
    ASSERT(m_download);

    AuthenticationChallenge authChallenge = authenticationChallenge;

    if (!authChallenge.authenticationClient())
        authChallenge.m_authenticationClient = DownloadAuthenticationClient::create(m_download);

    m_download->didReceiveAuthenticationChallenge(authChallenge);
}
#else
void FileDownloaderEfl::didReceiveAuthenticationChallenge(ResourceHandle*, const AuthenticationChallenge&)
{
    notImplemented();
}
#endif //TIZEN_DOWNLOAD

void FileDownloaderEfl::didCancelAuthenticationChallenge(ResourceHandle*, const AuthenticationChallenge&)
{
    notImplemented();
}

void FileDownloaderEfl::receivedCancellation(ResourceHandle*, const AuthenticationChallenge&)
{
    notImplemented();
}

#if ENABLE(TIZEN_DOWNLOAD)
void FileDownloaderEfl::useCredential(const AuthenticationChallenge&, const Credential& credential)
{
    // FIXME: support another scheme
    String authenticationHeader = "Basic " + base64Encode(String(credential.user() + ":" + credential.password()).utf8());
    m_initialResourceRequest.clearHTTPAuthorization();
    m_initialResourceRequest.addHTTPHeaderField("Authorization", authenticationHeader);

    start(m_initiatingPage, m_initialResourceRequest);
}

void FileDownloaderEfl::continueWithoutCredential(const AuthenticationChallenge&)
{
    start(m_initiatingPage, m_initialResourceRequest);
}

void FileDownloaderEfl::cancelAuthenticationChallenge(const AuthenticationChallenge&)
{
}

void FileDownloaderEfl::openDownloadFile()
{
    if (m_filePath.isEmpty())
        return;

    m_fileHandle = openFile(m_filePath, OpenForWrite);
    if (!isHandleValid(m_fileHandle)) {
        m_resourceHandle->cancel();
        sendFailWithError(kWKErrorCodeDownloadCannotOpenFile);
    }
}

int FileDownloaderEfl::writeToDownloadFile(const char* data, int size)
{
    if (!isHandleValid(m_fileHandle))
        return 0;

    if (!m_buffer)
        m_buffer = SharedBuffer::create();

    m_buffer->append(data, size);

    if (m_buffer->size() >= m_bufferCapacity) {
        int writtenLength = writeToFile(m_fileHandle, m_buffer->data(), m_buffer->size());
        m_buffer->clear();
        return writtenLength;
    }

    return 0;
}

void FileDownloaderEfl::closeDownloadFile()
{
    if (!isHandleValid(m_fileHandle))
        return;

    if (m_buffer && m_buffer->size()) {
        writeToFile(m_fileHandle, m_buffer->data(), m_buffer->size());
        m_buffer->clear();
    }

    closeFile(m_fileHandle);
    m_fileHandle = invalidPlatformFileHandle;
}
#endif //TIZEN_DOWNLOAD

} // namespace WebKit
