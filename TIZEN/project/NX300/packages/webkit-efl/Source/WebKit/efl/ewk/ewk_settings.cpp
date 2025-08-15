/*
    Copyright (C) 2009-2010 ProFUSION embedded systems
    Copyright (C) 2009-2010 Samsung Electronics

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/

#include "config.h"
#include "ewk_settings.h"

#include "ApplicationCacheStorage.h"
#include "CrossOriginPreflightResultCache.h"
#include "DatabaseTracker.h"
#include "FontCache.h"
#include "FrameView.h"
#include "IconDatabase.h"
#include "Image.h"
#include "IntSize.h"
#include "KURL.h"
#include "MemoryCache.h"
#include "PageCache.h"
#include "Settings.h"
#include "ewk_logging.h"
#include "ewk_private.h"
#include "ewk_util.h"
#include <Eina.h>
#include <eina_safety_checks.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <wtf/text/CString.h>
#include <wtf/text/StringConcatenate.h>

#if OS(UNIX)
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/utsname.h>
#elif OS(WINDOWS)
#include "SystemInfo.h"
#endif


#if USE(SOUP)
#include "ResourceHandle.h"
#include <libsoup/soup.h>
#endif

#if ENABLE(DOM_STORAGE)
#include "StorageTracker.h"

static const char* _ewk_web_storage_path = 0;
#endif

static const char* s_offlineAppCachePath = 0;

static const char* _ewk_icon_database_path = 0;

static const char* s_webDatabasePath = 0;
static uint64_t s_webDatabaseQuota = 1 * 1024 * 1024; // 1MB. 

#if ENABLE(SQL_DATABASE)
static const char* _ewk_default_web_database_path = 0;
static uint64_t _ewk_default_web_database_quota = 10 * 1024 * 1024;
#endif


static WTF::String _ewk_settings_webkit_platform_get()
{
    WTF::String uaPlatform;
#if PLATFORM(X11)
    uaPlatform = "X11";
#else
    uaPlatform = "Unknown";
#endif
    return uaPlatform;
}

static WTF::String _ewk_settings_webkit_os_version_get()
{
    WTF::String uaOsVersion;
#if OS(DARWIN)
#if CPU(X86)
    uaOsVersion = "Intel Mac OS X";
#else
    uaOsVersion = "PPC Mac OS X";
#endif
#elif OS(UNIX)
    struct utsname name;

    if (uname(&name) != -1)
        uaOsVersion = makeString(name.sysname, ' ', name.machine);
    else
        uaOsVersion = "Unknown";
#elif OS(WINDOWS)
    uaOsVersion = windowsVersionFroUAString();
#else
    uaOsVersion = "Unknown";
#endif
    return uaOsVersion;
}

#if ENABLE(TIZEN_ORIGIN_DEL_FOR_APPCACHE)
static Ewk_Origin* _ewk_settings_origin_new(WTF::PassRefPtr<WebCore::SecurityOrigin> securityOrigin)
{
    Ewk_Origin* origin = static_cast<Ewk_Origin*>(malloc(sizeof(Ewk_Origin)));
    if (!origin)
        return 0;

    if (!securityOrigin->protocol().isEmpty())
        origin->protocol = strdup(securityOrigin->protocol().utf8().data());
    else
        origin->protocol = 0;

    if (!securityOrigin->host().isEmpty())
        origin->host = strdup(securityOrigin->host().utf8().data());
    else
        origin->host = 0;

    origin->port = securityOrigin->port();

    return origin;
}
#endif

#if ENABLE(TIZEN_ORIGIN_DEL_FOR_APPCACHE)
static void _ewk_settings_origin_free(Ewk_Origin *origin)
{
    if (origin->protocol)
        free(const_cast<char*>(origin->protocol));
    if (origin->host)
        free(const_cast<char*>(origin->host));
    free(origin);
}
#endif

uint64_t ewk_settings_web_database_default_quota_get()
{
#if ENABLE(TIZEN_DAILY_UPVERSIONING)
#if ENABLE(SQL_DATABASE)
    return _ewk_default_web_database_quota;
#else
    return 0;
#endif
#else
    return s_webDatabasePath;
#endif
}

void ewk_settings_web_database_default_quota_set(uint64_t maximumSize)
{
    s_webDatabaseQuota = maximumSize;
}

void ewk_settings_web_database_clear()
{
#if ENABLE(SQL_DATABASE)
    WebCore::DatabaseTracker::tracker().deleteAllDatabases();
#endif
}

void ewk_settings_web_database_path_set(const char* path)
{
#if ENABLE(TIZEN_DAILY_UPVERSIONING)
#if ENABLE(SQL_DATABASE)
    WTF::String corePath = WTF::String::fromUTF8(path);
    WebCore::DatabaseTracker::tracker().setDatabaseDirectoryPath(corePath);
    if (!_ewk_default_web_database_path)
        _ewk_default_web_database_path = eina_stringshare_add(corePath.utf8().data());
    else
        eina_stringshare_replace(&_ewk_default_web_database_path, corePath.utf8().data());

#endif
#else
#if ENABLE(SQL_DATABASE)
    WebCore::DatabaseTracker::tracker().setDatabaseDirectoryPath(WTF::String::fromUTF8(path));
    eina_stringshare_replace(&s_webDatabasePath, path);
#endif
#endif
}

const char* ewk_settings_web_database_path_get(void)
{
#if ENABLE(TIZEN_DAILY_UPVERSIONING)
#if ENABLE(SQL_DATABASE)
    return _ewk_default_web_database_path;
#else
    return 0;
#endif
#else
    return s_webDatabasePath;
#endif
}

Eina_Bool ewk_settings_icon_database_path_set(const char* directory)
{
    WebCore::IconDatabase::delayDatabaseCleanup();

    if (directory) {
        if (WebCore::iconDatabase().isEnabled()) {
            ERR("IconDatabase is already open: %s", _ewk_icon_database_path);
            return false;
        }

        struct stat st;

        if (stat(directory, &st)) {
            ERR("could not stat(%s): %s", directory, strerror(errno));
            return false;
        }

        if (!S_ISDIR(st.st_mode)) {
            ERR("not a directory: %s", directory);
            return false;
        }

        if (access(directory, R_OK | W_OK)) {
            ERR("could not access directory '%s' for read and write: %s",
                directory, strerror(errno));
            return false;
        }

        WebCore::iconDatabase().setEnabled(true);
        WebCore::iconDatabase().open(WTF::String::fromUTF8(directory), WebCore::IconDatabase::defaultDatabaseFilename());

        eina_stringshare_replace(&_ewk_icon_database_path, directory);
    } else {
        WebCore::iconDatabase().setEnabled(false);
        WebCore::iconDatabase().close();

        eina_stringshare_del(_ewk_icon_database_path);
        _ewk_icon_database_path = 0;
    }
    return true;
}

const char* ewk_settings_icon_database_path_get(void)
{
    if (!WebCore::iconDatabase().isEnabled())
        return 0;
    if (!WebCore::iconDatabase().isOpen())
        return 0;

    return _ewk_icon_database_path;
}

Eina_Bool ewk_settings_icon_database_clear(void)
{
    if (!WebCore::iconDatabase().isEnabled())
        return false;
    if (!WebCore::iconDatabase().isOpen())
        return false;

    WebCore::iconDatabase().removeAllIcons();
    return true;
}

#if USE(CAIRO)
cairo_surface_t* ewk_settings_icon_database_icon_surface_get(const char* url)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(url, 0);

    WebCore::KURL kurl(WebCore::KURL(), WTF::String::fromUTF8(url));
    WebCore::Image* icon = WebCore::iconDatabase().synchronousIconForPageURL(kurl.string(), WebCore::IntSize(16, 16));

    if (!icon) {
        ERR("no icon for url %s", url);
        return 0;
    }

    return icon->nativeImageForCurrentFrame();
}
#endif

Evas_Object* ewk_settings_icon_database_icon_object_add(const char* url, Evas* canvas)
{
    EINA_SAFETY_ON_NULL_RETURN_VAL(url, 0);
    EINA_SAFETY_ON_NULL_RETURN_VAL(canvas, 0);

    WebCore::KURL kurl(WebCore::KURL(), WTF::String::fromUTF8(url));
    WebCore::Image* icon = WebCore::iconDatabase().synchronousIconForPageURL(kurl.string(), WebCore::IntSize(16, 16));
#if USE(CAIRO)
    cairo_surface_t* surface;
#endif

    if (!icon) {
        ERR("no icon for url %s", url);
        return 0;
    }

#if USE(CAIRO)
    surface = icon->nativeImageForCurrentFrame();
    return ewk_util_image_from_cairo_surface_add(canvas, surface);
#else
    return 0;
#endif
}

void ewk_settings_object_cache_capacity_set(unsigned minDeadCapacity, unsigned maxDeadCapacity, unsigned totalCapacity)
{
    WebCore::memoryCache()->setCapacities(minDeadCapacity, maxDeadCapacity, totalCapacity);
}

Eina_Bool ewk_settings_object_cache_enable_get()
{
    return !WebCore::memoryCache()->disabled();
}

void ewk_settings_object_cache_enable_set(Eina_Bool enable)
{
    WebCore::memoryCache()->setDisabled(!enable);
}

void ewk_settings_memory_cache_clear()
{
    // Turn the cache on and off. Disabling the object cache will remove all
    // resources from the cache. They may still live on if they are referenced
    // by some Web page though.
    if (!WebCore::memoryCache()->disabled()) {
        WebCore::memoryCache()->setDisabled(true);
        WebCore::memoryCache()->setDisabled(false);
    }

    int pageCapacity = WebCore::pageCache()->capacity();
    // Setting size to 0, makes all pages be released.
    WebCore::pageCache()->setCapacity(0);
    WebCore::pageCache()->releaseAutoreleasedPagesNow();
    WebCore::pageCache()->setCapacity(pageCapacity);

    // Invalidating the font cache and freeing all inactive font data.
    WebCore::fontCache()->invalidate();

    // Empty the Cross-Origin Preflight cache
    WebCore::CrossOriginPreflightResultCache::shared().empty();
}

void ewk_settings_repaint_throttling_set(double deferredRepaintDelay, double initialDeferredRepaintDelayDuringLoading, double maxDeferredRepaintDelayDuringLoading, double deferredRepaintDelayIncrementDuringLoading)
{
    WebCore::FrameView::setRepaintThrottlingDeferredRepaintDelay(deferredRepaintDelay);
    WebCore::FrameView::setRepaintThrottlingnInitialDeferredRepaintDelayDuringLoading(initialDeferredRepaintDelayDuringLoading);
    WebCore::FrameView::setRepaintThrottlingMaxDeferredRepaintDelayDuringLoading(maxDeferredRepaintDelayDuringLoading);
    WebCore::FrameView::setRepaintThrottlingDeferredRepaintDelayIncrementDuringLoading(deferredRepaintDelayIncrementDuringLoading);
}

/**
 * @internal
 *
 * Gets the default user agent string.
 *
 * @return a pointer to an eina_stringshare containing the user agent string
 */
const char* ewk_settings_default_user_agent_get()
{
    WTF::String uaVersion = makeString(String::number(WEBKIT_USER_AGENT_MAJOR_VERSION), '.', String::number(WEBKIT_USER_AGENT_MINOR_VERSION), '+');
    WTF::String staticUa = makeString("Mozilla/5.0 (", _ewk_settings_webkit_platform_get(), "; ", _ewk_settings_webkit_os_version_get(), ") AppleWebKit/", uaVersion) + makeString(" (KHTML, like Gecko) Version/5.0 Safari/", uaVersion);

    return eina_stringshare_add(staticUa.utf8().data());
}

void ewk_settings_http_request_append(const char* name, const char* value)
{
#if ENABLE(TIZEN_HTTP_HEADER_REQUEST_APPEND)
#if USE(SOUP)
    WebCore::ResourceHandle::appendHttpRequestHeader(name, value);
#elif USE(CURL)
    EINA_SAFETY_ON_TRUE_RETURN(1);
#endif
#endif    
}

void ewk_settings_application_cache_path_set(const char* path)
{
    WebCore::cacheStorage().setCacheDirectory(WTF::String::fromUTF8(path));
    eina_stringshare_replace(&s_offlineAppCachePath, path);
}

const char* ewk_settings_application_cache_path_get()
{
    return s_offlineAppCachePath;
}

Eina_List* ewk_settings_appcache_origins_get(void)
{
#if ENABLE(OFFLINE_WEB_APPLICATIONS) && ENABLE(TIZEN_ORIGIN_DEL_FOR_APPCACHE)
    HashSet<RefPtr<WebCore::SecurityOrigin>, WebCore::SecurityOriginHash> origins;

    WebCore::cacheStorage().getOriginsWithCache(origins);

    HashSet<RefPtr<WebCore::SecurityOrigin>, WebCore::SecurityOriginHash>::iterator end = origins.end();
    HashSet<RefPtr<WebCore::SecurityOrigin>, WebCore::SecurityOriginHash>::iterator i = origins.begin();

    Eina_List* ret = 0;
    for (; i != end; ++i) {
        Ewk_Origin* origin = _ewk_settings_origin_new(*i);
        ret = eina_list_append(ret, origin);
    }

    return ret;
#else
    return 0;
#endif
}

void ewk_settings_appcache_origin_delete(Ewk_Origin *origin)
{
#if ENABLE(OFFLINE_WEB_APPLICATIONS) && ENABLE(TIZEN_ORIGIN_DEL_FOR_APPCACHE)
    if (!origin)
        return;

    RefPtr<WebCore::SecurityOrigin> securityOrigin = WebCore::SecurityOrigin::create(WTF::String::fromUTF8(origin->protocol), WTF::String::fromUTF8(origin->host), origin->port);
    if (securityOrigin)
        WebCore::ApplicationCache::deleteCacheForOrigin(securityOrigin.get());
#endif
}

long long ewk_settings_appcache_size_get(Ewk_Origin *origin)
{
#if ENABLE(OFFLINE_WEB_APPLICATIONS) && ENABLE(TIZEN_ORIGIN_DEL_FOR_APPCACHE)
    RefPtr<WebCore::SecurityOrigin> securityOrigin = WebCore::SecurityOrigin::create(WTF::String::fromUTF8(origin->protocol), WTF::String::fromUTF8(origin->host), origin->port);
    if (securityOrigin)
        return WebCore::ApplicationCache::diskUsageForOrigin(securityOrigin.get());
#endif
    return 0;
}

Eina_Bool ewk_settings_web_storage_path_set(const char *path)
{
#if ENABLE(DOM_STORAGE) && ENABLE(TIZEN_ORIGIN_DEL_FOR_WEBSTORAGE)
    if (!path)
        return EINA_FALSE;

    WebCore::StorageTracker::initializeTracker(WTF::String::fromUTF8(path), NULL);
    if (!_ewk_web_storage_path)
        _ewk_web_storage_path = eina_stringshare_add(path);
    else
        eina_stringshare_replace(&_ewk_web_storage_path, path);

    return EINA_TRUE;
#else
    return EINA_FALSE;
#endif
}

const char *ewk_settings_web_storage_path_get(void)
{
#if ENABLE(DOM_STORAGE) && ENABLE(TIZEN_ORIGIN_DEL_FOR_WEBSTORAGE)
    return _ewk_web_storage_path;
#else
    return 0;
#endif
}

Eina_List* ewk_settings_web_storage_origins_get(void)
{
#if ENABLE(DOM_STORAGE) && ENABLE(TIZEN_ORIGIN_DEL_FOR_WEBSTORAGE)
    Vector<RefPtr<WebCore::SecurityOrigin> > origins;

    WebCore::StorageTracker::tracker().syncFileSystemAndTrackerDatabase();
    WebCore::StorageTracker::tracker().origins(origins);

    Vector<RefPtr<WebCore::SecurityOrigin> >::iterator end = origins.end();
    Vector<RefPtr<WebCore::SecurityOrigin> >::iterator i = origins.begin();

    Eina_List* ret = 0;
    for (; i != end; ++i) {
        Ewk_Origin* origin = _ewk_settings_origin_new(*i);
        ret = eina_list_append(ret, origin);
    }

    return ret;
#else
    return 0;
#endif
}

void ewk_settings_web_storage_origin_delete(Ewk_Origin *origin)
{
#if ENABLE(DOM_STORAGE) && ENABLE(TIZEN_ORIGIN_DEL_FOR_WEBSTORAGE)
    if (!origin)
        return;

    RefPtr<WebCore::SecurityOrigin> securityOrigin = WebCore::SecurityOrigin::create(WTF::String::fromUTF8(origin->protocol), WTF::String::fromUTF8(origin->host), origin->port);
    if (securityOrigin)
        WebCore::StorageTracker::tracker().deleteOrigin(securityOrigin.get());
#endif
}

long long ewk_settings_web_storage_size_get(Ewk_Origin *origin)
{
#if ENABLE(DOM_STORAGE) && ENABLE(TIZEN_ORIGIN_DEL_FOR_WEBSTORAGE)
    RefPtr<WebCore::SecurityOrigin> securityOrigin = WebCore::SecurityOrigin::create(WTF::String::fromUTF8(origin->protocol), WTF::String::fromUTF8(origin->host), origin->port);
    if (securityOrigin)
        return WebCore::StorageTracker::tracker().diskUsageForOrigin(securityOrigin.get());
#endif
    return 0;
}

void ewk_settings_web_storage_database_clear()
{
#if ENABLE(DOM_STORAGE) && ENABLE(TIZEN_ORIGIN_DEL_FOR_WEBSTORAGE)
    WebCore::StorageTracker::tracker().deleteAllOrigins();
#endif
}

void ewk_settings_origins_free(Eina_List *origins)
{
#if ENABLE(TIZEN_ORIGIN_DEL_FOR_APPCACHE) || ENABLE(TIZEN_ORIGIN_DEL_FOR_WEBSTORAGE)
    if (!origins)
        return;

    void* p;
    EINA_LIST_FREE(origins, p) {
        Ewk_Origin * origin = static_cast<Ewk_Origin*>(p);
        _ewk_settings_origin_free(origin);
    }
#endif
}
int64_t ewk_settings_application_cache_max_quota_get()
{
    return WebCore::cacheStorage().maximumSize();
}

void ewk_settings_application_cache_max_quota_set(int64_t maximumSize)
{
    ewk_settings_application_cache_clear();

    WebCore::cacheStorage().setMaximumSize(maximumSize);
}

void ewk_settings_application_cache_clear()
{
    WebCore::cacheStorage().deleteAllEntries();
}

double ewk_settings_default_timer_interval_get(void)
{
    return WebCore::Settings::defaultMinDOMTimerInterval();
}
