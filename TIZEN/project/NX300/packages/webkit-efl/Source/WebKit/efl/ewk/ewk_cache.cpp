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
#include "ewk_cache.h"

#include "FontCache.h"
#include "MemoryCache.h"
#include "PageCache.h"
#include "ewk_private.h"

#if ENABLE(TIZEN_CACHE_CONTROL)
Eina_Bool cacheEnable = true;
#endif

Eina_Bool ewk_cache_component_reset()
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    WebCore::MemoryCache* componentCache = WebCore::memoryCache();
    if (!componentCache)
        return false;

    if (!componentCache->disabled()) {
        componentCache->setDisabled(true);
        componentCache->setDisabled(false);
    } else
        return false;

    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_cache_component_prune()
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    WebCore::MemoryCache* cache = WebCore::memoryCache();
    if (!cache)
        return false;

    cache->prune();
    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_cache_font_invalidate()
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    WebCore::FontCache* fontCache = WebCore::fontCache();
    if (!fontCache)
        return false;

    fontCache->invalidate();

    return true;
#else
    return false;
#endif
}

Eina_Bool ewk_cache_page_release(int val)
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    WebCore::PageCache* pageCache = WebCore::pageCache();
    if (!pageCache)
        return false;

    pageCache->setCapacity(0);
    pageCache->releaseAutoreleasedPagesNow();
    pageCache->setCapacity(val);

    return true;
#else
    return false;
#endif
}

int ewk_cache_page_capacity_get()
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    return WebCore::pageCache()->capacity();
#else
    return 0;
#endif
}

void ewk_cache_page_capacity_set(int capacity)
{
#if ENABLE(TIZEN_MEMORY_CONTROLLER)
    WebCore::pageCache()->setCapacity(capacity);
#endif
}

void ewk_cache_min_dead_bytes_set(unsigned val)
{
#if USE(SOUP)
     ewk_cache_soup_min_dead_bytes_set(val);
#endif
}

unsigned ewk_cache_min_dead_bytes_get()
{
#if USE(SOUP)
    return ewk_cache_soup_min_dead_bytes_get();
#else
    return 0;
#endif
}

void ewk_cache_max_dead_bytes_set(unsigned val)
{
#if USE(SOUP)
    ewk_cache_soup_min_dead_bytes_set(val);
#endif
}

unsigned ewk_cache_max_dead_bytes_get()
{
#if USE(SOUP)
    return ewk_cache_soup_max_dead_bytes_get();
#else
    return 0;
#endif
}

void ewk_cache_max_total_bytes_set(unsigned val)
{
#if USE(SOUP)
    ewk_cache_soup_max_total_bytes_set(val);
#endif
}

unsigned ewk_cache_max_total_bytes_get()
{
#if USE(SOUP)
    ewk_cache_soup_max_total_bytes_get();
#else
    return 0;
#endif
}

void ewk_cache_control_set(Eina_Bool enable)
{
#if ENABLE(TIZEN_CACHE_CONTROL)
    cacheEnable = enable;
    ewk_settings_object_cache_enable_set(enable);
#endif
}

Eina_Bool ewk_cache_control_get()
{
#if ENABLE(TIZEN_CACHE_CONTROL)
    return cacheEnable;
#else
    return true;
#endif
}

Eina_Bool ewk_cache_init(const char* cachePath, Eina_Bool shared)
{
#if ENABLE(TIZEN_CACHE_CONTROL)
    if (!ewk_cache_control_get())
        return false;
#endif
#if USE(SOUP)
    return ewk_cache_soup_init(cachePath, shared);
#else
    return false;
#endif
}

Eina_Bool ewk_cache_load()
{
#if ENABLE(TIZEN_CACHE_CONTROL)
    if (!ewk_cache_control_get())
        return false;
#endif
#if USE(SOUP)
    return ewk_cache_soup_load();
#else
    return false;
#endif
}

Eina_Bool ewk_cache_dump()
{
#if ENABLE(TIZEN_CACHE_CONTROL)
    if (!ewk_cache_control_get())
        return false;
#endif
#if USE(SOUP)
    return ewk_cache_soup_dump();
#else
    return false;
#endif
}

Eina_Bool ewk_cache_flush()
{
#if USE(SOUP)
    return ewk_cache_soup_flush();
#else
    return false;
#endif
}

void ewk_cache_finalize()
{
#if USE(SOUP)
    ewk_cache_soup_finalize();
#else
    return false;
#endif
}

Eina_Bool ewk_cache_clear()
{
#if USE(SOUP)
    return ewk_cache_soup_clear();
#else
    return false;
#endif
}

Eina_Bool ewk_cache_max_size_set(unsigned int size)
{
#if USE(SOUP)
    return ewk_cache_soup_max_size_set(size);
#else
    return false;
#endif
}

unsigned int ewk_cache_max_size_get()
{
#if USE(SOUP)
    return ewk_cache_soup_max_size_get();
#else
    return 0;
#endif
}
