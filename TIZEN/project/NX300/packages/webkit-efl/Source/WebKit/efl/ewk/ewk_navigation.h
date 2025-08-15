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

#ifndef ewk_navigation_h
#define ewk_navigation_h

#include <Eina.h>
#include <Evas.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE(TIZEN_ON_LOADING_REQUESTED) */
/**
 * callback function for decide navigation policy of requested loading.
 * @param o the view object.
 * @param uri requested uri.
 * @param navigationType webcore's navigation type.
 */
typedef Eina_Bool (*ewk_navigation_action_policy_decision_callback)(Evas_Object* o, const char* uri, int navigationType);

/**
 * Sets callback to be called when policy decision for navigation action is required.
 *
 * @param callback callback to be called
 */
EAPI void ewk_navigation_action_policy_decision_callback_set(ewk_navigation_action_policy_decision_callback);
/* #endif */

/* ENABLE(TIZEN_ON_WEB_DATA_RECEIVED) */
/**
* callback function for receiving response and to set policy decision.
* @param o the view object to send redirection httpHeader.
* @param mime received mimetype data.
* @param httpHeader received httpHeader data.
*/
typedef Eina_Bool (*ewk_navigation_response_policy_decision_callback)(Evas_Object* o, const char* mime, const char* httpHeader, const char* uri);

/**
 * Sets callback to be called when policy decision for response is required.
 *
 * @param callback callback to be called
 */
EAPI void ewk_navigation_response_policy_decision_callback_set(ewk_navigation_response_policy_decision_callback);
/* #endif */

/* ENABLE(TIZEN_ON_REDIRECTION_REQUESTED) */
/**
 * callback function for receiving response and to set policy decision.
 * @param o the view object to send redirection httpHeader.
 * @param mime received mimetype data.
 * @param httpHeader received httpHeader data.
 */
typedef Eina_Bool (*ewk_navigation_redirection_requested_callback)(Evas_Object* o, const char* mime, const char* httpHeader);

/**
 * Sets callback to be called when redirection is required.
 *
 * @param callback callback to be called
 */
EAPI void ewk_navigation_redirection_requested_callback_set(ewk_navigation_redirection_requested_callback);
/* #endif */

#ifdef __cplusplus
}
#endif
#endif // ewk_navigation_h
