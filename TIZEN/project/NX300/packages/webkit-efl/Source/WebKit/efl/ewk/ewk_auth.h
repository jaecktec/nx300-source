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
 * @file    ewk_auth.h
 * @brief   Describes the authentication API.
 */

#ifndef ewk_auth_h
#define ewk_auth_h

#include <Eina.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Creates a type name for _Ewk_Auth_Resource_Request .
typedef struct _Ewk_Auth_Resource_Request Ewk_Auth_Resource_Request;
/**
 * @brief  Structure used to send resource for authentication.
 *
 * Details If Authentication requirement is received, AuthenticationChallenge is created,
 * and realm, host url are received from server.
 * These information are sent to notify by evas_object_smart_callback_call.
 */
struct _Ewk_Auth_Resource_Request {
    const char *realm;
    const char *url;
    const void *auth_challenge;
};

/**
 * Callback to be called when authentication is required.
 *
 * @param realm auth's realm
 * @param uri uri
 * @param data points to WebKitAuthData
 */
typedef void (*Ewk_Auth_Show_Dialog_Callback)(const char *realm, const char *uri, void *data);

/**
 * Sets callback to be called when authentication is required.
 *
 * @param callback callback to be called
 */
EAPI void ewk_auth_show_dialog_callback_set(Ewk_Auth_Show_Dialog_Callback);

/**
 * Calls authentication method for setting credentials.
 *
 * @param username username
 * @param password user password
 * @param data soup authentication data
 */
EAPI void ewk_auth_credentials_set(char *username, char *password, void *data);

/* ENABLE(TIZEN_ON_AUTHENTICATION_REQUESTED) */
/**
 * Send authentication response from user input to WebCore.
 *
 * @param ewkView view to receive message from browser.
 * @param data authenticationChallenge data that is made from WebCore.
 * @param user user id from user input.
 * @param passwd user password from user input.
 *
 */
EAPI void ewk_auth_response_ok(void *data, char *user, char *password);

/**
 *  If user select cancel, send authentication cancellation notification to WebCore.
 *
 * @param ewkView view to receive message from browser.
 * @param data authenticationChallenge data that is made from WebCore.
 *
 */
EAPI void ewk_auth_response_cancel(void *data);
/* #endif */

#ifdef __cplusplus
}
#endif
#endif // ewk_auth_h
