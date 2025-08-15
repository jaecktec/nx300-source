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
 * @file    ewk_custom_handlers.h
 * @brief   Custom scheme and content handlers. (http://www.w3.org/TR/html5/timers.html#custom-handlers)
 */

#ifndef ewk_custom_handlers_h
#define ewk_custom_handlers_h

#include <Eina.h>
#include <Evas.h>

#ifdef __cplusplus
extern "C" {
#endif

struct _Ewk_Custom_Handlers_Data {
    const char *target;
    const char *base_url;
    const char *url;
    const char *title;
};

typedef struct _Ewk_Custom_Handlers_Data Ewk_Custom_Handlers_Data;

/**
 * Register a protocol handler.
 *
 * @param o view object
 * @param scheme the protocols that will be handled.
 * @param base_url if the url is relative url, this base_url is used to resolve the relative url.
 * @param url the url of the page which will handle the protocol.
 * @param title a descriptive title of the handler.
 *
 * @return @c EINA_TRUE if success, @c EINA_FALSE if not.
 */
EAPI Eina_Bool ewk_custom_hanlders_register_protocol_handlers(Evas_Object *o, const char *scheme, const char *base_url, const char *url, const char *title);

/**
 * Register a content handler.
 *
 * @param o view object
 * @param mime_type the mime type that will be handled.
 * @param base_url if the url is relative url, this base_url is used to resolve the relative url.
 * @param url the url of the page which will handle the protocol.
 * @param title a descriptive title of the handler.
 *
 * @return @c EINA_TRUE if success, @c EINA_FALSE if not.
 */
EAPI Eina_Bool ewk_custom_hanlders_register_content_handlers(Evas_Object *o, const char *mime_type, const char *base_url, const char *url, const char *title);

#ifdef __cplusplus
}
#endif

#endif // ewk_custom_handlers_h

