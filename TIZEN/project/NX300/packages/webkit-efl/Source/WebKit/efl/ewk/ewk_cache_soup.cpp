/*
    Copyright (C) 2011 Samsung Electronics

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

#include "CookieJarSoup.h"
#include "EWebKit.h"
#include "MemoryCache.h"
#include "PageCache.h"
#include "ewk_cache.h"
#include "ewk_private.h"

#include <glib-object.h>
#include <glib.h>
#include <libsoup/soup.h>

#define LIBSOUP_USE_UNSTABLE_REQUEST_API
#include <libsoup/soup-cache.h>

SoupCache* g_soup_cache = 0;

unsigned ewk_cache_soup_min_dead_bytes_get()
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    return WebCore::memoryCache()->getMinDeadBytes();
#else
    return 0;
#endif
}

void ewk_cache_soup_min_dead_bytes_set(unsigned val)
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    WebCore::memoryCache()->setCapacities(val, ewk_cache_soup_max_dead_bytes_get(), ewk_cache_soup_max_total_bytes_get());
#endif
}

unsigned ewk_cache_soup_max_dead_bytes_get()
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    return WebCore::memoryCache()->getMaxDeadBytes();
#else
    return 0;
#endif
}

void ewk_cache_soup_max_dead_bytes_set(unsigned val)
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    WebCore::memoryCache()->setCapacities(ewk_cache_soup_min_dead_bytes_get(), val, ewk_cache_soup_max_total_bytes_get());
#endif
}

void ewk_cache_soup_max_total_bytes_set(unsigned val)
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    WebCore::memoryCache()->setCapacities(ewk_cache_soup_min_dead_bytes_get(), ewk_cache_soup_max_dead_bytes_get(), val);
#endif
}

unsigned ewk_cache_soup_max_total_bytes_get()
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    return WebCore::memoryCache()->getMaxTotalBytes();
#else
    return 0;
#endif
}

Eina_Bool ewk_cache_soup_init(const char* cachePath, Eina_Bool shared)
{
#if ENABLE(TIZEN_SOUP_CACHE)
    if (g_soup_cache)
        return false;

    g_soup_cache = soup_cache_new(cachePath, shared?SOUP_CACHE_SHARED:SOUP_CACHE_SINGLE_USER);
    if (!g_soup_cache)
        return false;

    SoupSession* soup_session = WebCore::ResourceHandle::defaultSession();
    if (!soup_session)
        return false;
    soup_session_add_feature(soup_session, SOUP_SESSION_FEATURE(g_soup_cache));

    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_cache_soup_load()
{
#if ENABLE(TIZEN_SOUP_CACHE)
    if (!g_soup_cache)
        return false;

    soup_cache_load(g_soup_cache);
    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_cache_soup_dump()
{
#if ENABLE(TIZEN_SOUP_CACHE)
    if (!g_soup_cache)
        return false;

    soup_cache_dump(g_soup_cache);
    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_cache_soup_flush()
{
#if ENABLE(TIZEN_SOUP_CACHE)
    if (!g_soup_cache)
        return false;

    return true;
#else
    return false;
#endif
}

void ewk_cache_soup_finalize()
{
#if ENABLE(TIZEN_SOUP_CACHE)
    if (g_soup_cache) {
        g_object_unref(g_soup_cache);
        g_soup_cache = 0;
    }
#endif
}

Eina_Bool ewk_cache_soup_clear()
{
#if ENABLE(TIZEN_SOUP_CACHE)
    if (!g_soup_cache)
        return false;

    soup_cache_clear(g_soup_cache);
    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_cache_soup_max_size_set(unsigned int size)
{
#if ENABLE(TIZEN_SOUP_CACHE)
    if (!g_soup_cache)
        return false;

    soup_cache_set_max_size(g_soup_cache, size);
    return true;
#else
    return false;
#endif
}

unsigned int ewk_cache_soup_max_size_get()
{
#if ENABLE(TIZEN_SOUP_CACHE)
    if (!g_soup_cache)
        return 0;

    return soup_cache_get_max_size(g_soup_cache);
#else
    return 0;
#endif
}
