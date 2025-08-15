/*
    Copyright (C) 2012 Samsung Electronics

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
 * @file    ewk_search_provider.h
 * @brief   Search Provider. (http://www.whatwg.org/specs/web-apps/current-work/#external)
 */

#ifndef ewk_search_provider_h
#define ewk_search_provider_h

#include <Eina.h>
#include <Evas.h>

#ifdef __cplusplus
extern "C" {
#endif

struct _Ewk_Search_Provider_Data {
    const char* base_url;
    const char* engine_url;
    unsigned long result;
};

typedef struct _Ewk_Search_Provider_Data Ewk_Search_Provider_Data;

/**
 * Add search provider
 *
 * @param o view object
 * @param base_url if the url is relative url, this base_url is used to resolve the relative url.
 * @param engine_url the url to add in search provider
 *
 * @return @c EINA_TRUE if success, @c EINA_FALSE if not.
 */
Eina_Bool ewk_search_provider_add_search_provider(Evas_Object* o, const char* base_url, const char* engine_url);

/**
 * Is search provider installed
 *
 * @param o view object
 * @param base_url if the url is relative url, this base_url is used to resolve the relative url.
 * @param engine_url the url to verify in search provider
 *
 * @return @c EINA_TRUE if success, @c EINA_FALSE if not.
 */
unsigned long ewk_search_provider_is_search_provider_installed(Evas_Object* o, const char* base_url, const char* engine_url);

#ifdef __cplusplus
}
#endif
#endif // ewk_search_provider_h
