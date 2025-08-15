/*
 * Copyright (C) 2011 Samsung Electronics. All rights reserved.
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
 * THIS SOFTWARE IS PROVIDED BY MOTOROLA INC. AND ITS CONTRIBUTORS ``AS IS''
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL MOTOROLA INC. OR ITS CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "WebProcess.h"

#include "WebProcessCreationParameters.h"
#include <WebCore/NotImplemented.h>

#if ENABLE(TIZEN_SOUP_COOKIE_CACHE_FOR_WEBKIT2)
#include <WebCore/MemoryCache.h>
#include <WebCore/PageCache.h>
#include <WebCore/ResourceHandle.h>
#if USE(SOUP)
#include <WebCore/CookieJarSoup.h>
#include <WebCore/FileSystem.h>ss
#include <glib-object.h>
#include <libsoup/soup.h>
#if ENABLE(TIZEN_SOUP_CACHE)
#define LIBSOUP_USE_UNSTABLE_REQUEST_API
#include <libsoup/soup-cache.h>
#endif
#if ENABLE(TIZEN_PERSISTENT_COOKIES_SQL)
#include <libsoup/soup-cookie-jar-sqlite.h>
#endif
#include <wtf/gobject/GOwnPtr.h>
#include <wtf/text/CString.h>
#endif
#endif

#if ENABLE(TIZEN_WEBKIT2_HTTP_401_AUTHENTICATION_SUPPORT)
#include "WebAuthDialogEfl.h"
#endif

namespace WebKit {

#if ENABLE(TIZEN_SOUP_COOKIE_CACHE_FOR_WEBKIT2)
#if USE(SOUP)
static uint64_t getCacheDiskFreeSize(SoupCache* cache)
{
    if (!cache)
        return 0;

    GOwnPtr<char> cacheDir;
    g_object_get(G_OBJECT(cache), "cache-dir", &cacheDir.outPtr(), NULL);
    if (!cacheDir)
        return 0;

    return WebCore::getVolumeFreeSizeForPath(cacheDir.get());
}
#endif

static uint64_t getMemorySize()
{
    static uint64_t kDefaultMemorySize = 512;
#if !OS(WINDOWS)
    long pageSize = sysconf(_SC_PAGESIZE);
    if (pageSize == -1)
        return kDefaultMemorySize;

    long physPages = sysconf(_SC_PHYS_PAGES);
    if (physPages == -1)
        return kDefaultMemorySize;

    return ((pageSize / 1024) * physPages) / 1024;
#else
    // Fallback to default for other platforms.
    return kDefaultMemorySize;
#endif
}

void WebProcess::platformSetCacheModel(CacheModel cacheModel)
{
    unsigned cacheTotalCapacity = 0;
    unsigned cacheMinDeadCapacity = 0;
    unsigned cacheMaxDeadCapacity = 0;
    double deadDecodedDataDeletionInterval = 0;
    unsigned pageCacheCapacity = 0;
    uint64_t diskFreeSize = 0;

    unsigned long urlCacheMemoryCapacity = 0;
    unsigned long urlCacheDiskCapacity = 0;

#if USE(SOUP)
    SoupSession* session = WebCore::ResourceHandle::defaultSession();
    SoupCache* cache = reinterpret_cast<SoupCache*>(soup_session_get_feature(session, SOUP_TYPE_CACHE));
    if (cache)
        diskFreeSize = getCacheDiskFreeSize(cache);
#endif

    uint64_t memSize = getMemorySize();
    calculateCacheSizes(cacheModel, memSize, diskFreeSize,
                        cacheTotalCapacity, cacheMinDeadCapacity, cacheMaxDeadCapacity, deadDecodedDataDeletionInterval,
                        pageCacheCapacity, urlCacheMemoryCapacity, urlCacheDiskCapacity);

    WebCore::memoryCache()->setCapacities(cacheMinDeadCapacity, cacheMaxDeadCapacity, cacheTotalCapacity);
    WebCore::memoryCache()->setDeadDecodedDataDeletionInterval(deadDecodedDataDeletionInterval);
    WebCore::pageCache()->setCapacity(pageCacheCapacity);

#if USE(SOUP)
    if (cache) {
        if (urlCacheDiskCapacity > soup_cache_get_max_size(cache))
            soup_cache_set_max_size(cache, urlCacheDiskCapacity);
    }
#endif
}
#else
void WebProcess::platformSetCacheModel(CacheModel)
{
    notImplemented();
}
#endif

void WebProcess::platformClearResourceCaches(ResourceCachesToClear cachesToClear)
{
#if ENABLE(TIZEN_SOUP_COOKIE_CACHE_FOR_WEBKIT2)
#if ENABLE(TIZEN_SOUP_CACHE)
    if (cachesToClear == InMemoryResourceCachesOnly)
        return;

    SoupSession* session = WebCore::ResourceHandle::defaultSession();
    SoupCache* cache = reinterpret_cast<SoupCache*>(soup_session_get_feature(session, SOUP_TYPE_CACHE));
    if (!cache)
        return;

    soup_cache_clear(cache);
#endif
#endif
    notImplemented();
}

void WebProcess::platformInitializeWebProcess(const WebProcessCreationParameters& parameters, CoreIPC::ArgumentDecoder*)
{
#if ENABLE(TIZEN_SOUP_COOKIE_CACHE_FOR_WEBKIT2)
#if USE(SOUP)
    SoupCookieJar* cookieJar = 0;
    String cookieDirectory = parameters.applicationCacheDirectory;
    if (cookieDirectory.length()) {
        String cookieFile = WebCore::pathByAppendingComponent(cookieDirectory, ".cookies");
#if ENABLE(TIZEN_PERSISTENT_COOKIES_SQL)
        cookieJar = soup_cookie_jar_sqlite_new(cookieFile.utf8().data(), FALSE);
#else
        cookieJar = soup_cookie_jar_text_new(cookieFile.utf8().data(), FALSE);
#endif
    } else
        cookieJar = soup_cookie_jar_new();

    soup_cookie_jar_set_accept_policy(cookieJar, SOUP_COOKIE_JAR_ACCEPT_NO_THIRD_PARTY);
    SoupSession* session = WebCore::ResourceHandle::defaultSession();
    SoupSessionFeature* oldjar = soup_session_get_feature(session, SOUP_TYPE_COOKIE_JAR);
    if (oldjar)
        soup_session_remove_feature(session, oldjar);

    WebCore::setDefaultCookieJar(cookieJar);
    soup_session_add_feature(session, SOUP_SESSION_FEATURE(cookieJar));

#if ENABLE(TIZEN_SOUP_CACHE)
    SoupCache* cache = reinterpret_cast<SoupCache*>(soup_session_get_feature(session, SOUP_TYPE_CACHE));
    if (cache)
        return;

    String cacheDirectory = parameters.applicationCacheDirectory;
    if (!cacheDirectory.length())
        return;

    cache = soup_cache_new(cacheDirectory.utf8().data(), SOUP_CACHE_SINGLE_USER);
    if (!cache)
        return;

    SoupSession* soupSession = WebCore::ResourceHandle::defaultSession();
    if (!soupSession)
        return;

    soup_session_add_feature(soupSession, SOUP_SESSION_FEATURE(cache));
    soup_cache_load(cache);
#endif
#endif
#endif
    notImplemented();
}

void WebProcess::platformTerminate()
{
#if ENABLE(TIZEN_SOUP_COOKIE_CACHE_FOR_WEBKIT2)
#if ENABLE(TIZEN_SOUP_CACHE)
    SoupSession* session = WebCore::ResourceHandle::defaultSession();
    if (!session)
        return;

    SoupCache* cache = reinterpret_cast<SoupCache*>(soup_session_get_feature(session, SOUP_TYPE_CACHE));
    if (!cache)
        return;

    soup_cache_dump(cache);

    soup_session_remove_feature(session, SOUP_SESSION_FEATURE(cache));
#endif
#endif
}

#if ENABLE(TIZEN_WEBKIT2_HTTP_401_AUTHENTICATION_SUPPORT)
void WebProcess::authenticationDialogResponse(const WTF::String& username, const String& password, const bool responseResult, uint64_t webAuthDataID)
{
    web_auth_dialog_authenticate(username.utf8().data(), password.utf8().data(), responseResult, webAuthDataID);
}
#endif

#if ENABLE(TIZEN_WEBKIT2_PROXY)
void WebProcess::setProxy(const WTF::String& proxyAddress)
{
    SoupSession* session = WebCore::ResourceHandle::defaultSession();
    if (!proxyAddress) {
        g_object_set(session, SOUP_SESSION_PROXY_URI, 0, 0);
        soup_session_remove_feature_by_type(session, SOUP_TYPE_PROXY_RESOLVER);
        return;
    }

    WTF::String proxyValue = proxyAddress;
    if (!proxyAddress.startsWith("http://", false))
        proxyValue.insert("http://", 0);

    SoupURI* uri = soup_uri_new(proxyAddress.utf8().data());
    if (uri) {
        g_object_set(session, SOUP_SESSION_PROXY_URI, uri, 0);
        soup_uri_free(uri);
    }
}
#endif

} // namespace WebKit
