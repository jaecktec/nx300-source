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
#include "Download.h"

#if ENABLE(TIZEN_DOWNLOAD)
#include "FileDownloaderEfl.h"
#endif // ENABLE(TIZEN_DOWNLOAD)
#include <WebCore/NotImplemented.h>

using namespace WebCore;

namespace WebKit {

void Download::start(WebPage* initiatingWebPage)
{
#if ENABLE(TIZEN_DOWNLOAD)
    m_fileDownloader = FileDownloaderEfl::create(this);
    m_fileDownloader->start(initiatingWebPage, m_request);
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::startWithHandle(WebPage* initiatingPage, ResourceHandle* handle, const ResourceResponse& response)
{
#if ENABLE(TIZEN_DOWNLOAD)
    m_fileDownloader = FileDownloaderEfl::create(this);
    m_fileDownloader->startWithHandle(initiatingPage, handle, response);
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::cancel()
{
#if ENABLE(TIZEN_DOWNLOAD)
    ASSERT(m_fileDownloader);
    m_fileDownloader->cancel();
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::platformInvalidate()
{
#if ENABLE(TIZEN_DOWNLOAD)
    ASSERT(m_fileDownloader);
    m_fileDownloader->platformInvalidate();
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::didDecideDestination(const String& destination, bool allowOverwrite)
{
#if ENABLE(TIZEN_DOWNLOAD)
    ASSERT(m_fileDownloader);
    m_fileDownloader->didDecideDestination(destination, allowOverwrite);
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::platformDidFinish()
{
    notImplemented();
}

void Download::receivedCredential(const AuthenticationChallenge& authenticationChallenge, const Credential& credential)
{
#if ENABLE(TIZEN_DOWNLOAD)
    authenticationChallenge.authenticationClient()->receivedCredential(authenticationChallenge, credential);
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::receivedRequestToContinueWithoutCredential(const AuthenticationChallenge& authenticationChallenge)
{
#if ENABLE(TIZEN_DOWNLOAD)
    authenticationChallenge.authenticationClient()->receivedRequestToContinueWithoutCredential(authenticationChallenge);
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::receivedCancellation(const AuthenticationChallenge& authenticationChallenge)
{
#if ENABLE(TIZEN_DOWNLOAD)
    authenticationChallenge.authenticationClient()->receivedCancellation(authenticationChallenge);
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::useCredential(const WebCore::AuthenticationChallenge& authenticationChallenge, const WebCore::Credential& credential)
{
#if ENABLE(TIZEN_DOWNLOAD)
    ASSERT(m_fileDownloader);
    m_fileDownloader->useCredential(authenticationChallenge, credential);
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::continueWithoutCredential(const WebCore::AuthenticationChallenge& authenticationChallenge)
{
#if ENABLE(TIZEN_DOWNLOAD)
    ASSERT(m_fileDownloader);
    m_fileDownloader->continueWithoutCredential(authenticationChallenge);
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

void Download::cancelAuthenticationChallenge(const WebCore::AuthenticationChallenge& authenticationChallenge)
{
#if ENABLE(TIZEN_DOWNLOAD)
    ASSERT(m_fileDownloader);
    m_fileDownloader->cancelAuthenticationChallenge(authenticationChallenge);
#else
    notImplemented();
#endif // ENABLE(TIZEN_DOWNLOAD)
}

} // namespace WebKit
