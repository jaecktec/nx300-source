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

/**
 * @file    ewk_cache.h
 * @brief   Collection of cache APIs.
 */

#ifndef ewk_cache_h
#define ewk_cache_h

#include <Eina.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initializes soup cache at specified path
 *
 * @param cachePath path for a directory when cached files will be stored
 * @param shared allows to choose between shared and single user cache
 * @return EINA_TRUE if soup_session_add_feature was called, EINA_FALSE otherwise
 */
EAPI Eina_Bool        ewk_cache_init(const char* cachePath, Eina_Bool shared);

/**
 * Loads files cached by soup cache
 *
 * @return EINA_TRUE if webkit_soup_cache was initialized, EINA_FALSE otherwise
 */
EAPI Eina_Bool        ewk_cache_load();

/**
 * Dumps soup cache
 *
 * @return EINA_TRUE if webkit_soup_cache was initialized, EINA_FALSE otherwise
 */
EAPI Eina_Bool        ewk_cache_dump();

/**
 * Forces all pending writes in cache to be committed to disk
 *
 * @return EINA_TRUE if webkit_soup_cache was initialized, EINA_FALSE otherwise
 */
EAPI Eina_Bool        ewk_cache_flush();

/**
 * Finalizes soup cache
 */
EAPI void             ewk_cache_finalize();

/**
 * Clears whole soup cache
 *
 * @return EINA_TRUE if webkit_soup_cache was initialized, EINA_FALSE otherwise
 */
EAPI Eina_Bool        ewk_cache_clear();

/**
* Used for reseting WebKit's component memory.
*
* @return @c EINA_FALSE if succeed, or @c EINA_FALSE otherwise
*/
EAPI Eina_Bool        ewk_cache_component_reset();

/**
* Used for removing WebKit't cache resources (live and dead resources)
*
* @return @c EINA_TRUE if succeed, or @c EINA_FALSE otherwise
*/
EAPI Eina_Bool        ewk_cache_component_prune();

/**
* Used for WebKit's font invalidation
*
* @return @c EINA_TRUE if succeed, or @c EINA_FALSE otherwise
*/
EAPI Eina_Bool        ewk_cache_font_invalidate();

/**
 * Page cache capacity functions
 * Capacity is measured in number of cached pages
 * Returns page cache capacity
 *
 * @return size of a page cache
 */
EAPI int ewk_cache_page_capacity_get();

/**
* Sets page cache capacity
*
* @param capacity size of page cache
*/
EAPI void ewk_cache_page_capacity_set(int capacity);

/**
 * Used for removing WebKit's page cache
 *
 * @param val sets level of capacity
 * @return @c EINA_TRUE if succeed, or @c EINA_FALSE otherwise
 */
EAPI Eina_Bool        ewk_cache_page_release(int val);

/**
 * Sets maximum size of cache in bytes
 *
 * @param size size of cache in bytes
 * @return EINA_TRUE if webkit_soup_cache was initialized, EINA_FALSE otherwise
 */
EAPI Eina_Bool        ewk_cache_max_size_set(unsigned int size);

/**
 * Gets maximum size of cache in bytes
 *
 * @return size of cache in bytes if webkit_soup_cache was initialized, 0 otherwise
 */
EAPI unsigned int     ewk_cache_max_size_get();

/**
 * Sets maximum number of bytes that dead resources consume
 * when the cache is under pressure
 *
 * @param val new value of cache
 */
EAPI void             ewk_cache_min_dead_bytes_set(unsigned val);

/**
 * Returns maximum number of bytes that dead resources consume
 * when the cache is under pressure
 *
 * @return maximum number of bytes when cache is under pressure
 */
EAPI unsigned         ewk_cache_min_dead_bytes_get();

/**
 * Returns maximum number of bytes that dead resources consume
 * when the cache is not under pressure
 *
 * @param val new value of cache
 */
EAPI void             ewk_cache_max_dead_bytes_set(unsigned val);

/**
 * Returns maximum number of bytes that dead resources consume
 * when the cache is under pressure
 *
 * @return maximum number of bytes when cache is under pressure
 */
EAPI unsigned         ewk_cache_max_dead_bytes_get();


/**
 * Sets number of total bytes that deade resources consume.
 * WebCore also prunes dead and live resources
 *
 * @param val new value of total cache
 */
EAPI void             ewk_cache_max_total_bytes_set(unsigned val);

/**
 * Returns number of bytes that cache consumes overall
 *
 * @return total number of bytes
 */
EAPI unsigned         ewk_cache_max_total_bytes_get();

/**
 * Control soup cache and memory cache usage.
 *
 * @param enable set cache enable or disable.
 */
EAPI void ewk_cache_control_set(Eina_Bool enable);

/**
 * Return whether soup cache and memory cache enabled or disabled.
 *
 * @return true if cache is enabled.
 */
EAPI Eina_Bool ewk_cache_control_get();

#ifdef __cplusplus
}
#endif
#endif // ewk_cache_h
