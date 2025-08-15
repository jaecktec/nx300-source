/*
 * Copyright (C) 2011 Igalia S.L.
 * Copyright (C) 2011 Samsung Electronics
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
 * You should have received a copy of the GNU Library General Public License
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#ifndef WebAuthDialogEfl_h
#define WebAuthDialogEfl_h

#include <glib-object.h>

#define WEB_TYPE_AUTH_DIALOG (web_auth_dialog_get_type())
#define WEB_AUTH_DIALOG(object)         (G_TYPE_CHECK_INSTANCE_CAST((object), WEB_TYPE_AUTH_DIALOG, WebAuthDialog))
#define WEB_AUTH_DIALOG_CLASS(klass)    (G_TYPE_CHECK_CLASS_CAST((klass), WEB_TYPE_AUTH_DIALOG, WebAuthDialog))
#define WEB_IS_AUTH_DIALOG(object)      (G_TYPE_CHECK_INSTANCE_TYPE((object), WEB_TYPE_AUTH_DIALOG))
#define WEB_IS_AUTH_DIALOG_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE((klass), WEB_TYPE_AUTH_DIALOG))
#define WEB_AUTH_DIALOG_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS((obj), WEB_TYPE_AUTH_DIALOG, WebAuthDialog))

GType web_auth_dialog_get_type();

void web_auth_dialog_authenticate(const char* username, const char* password, const bool responseResult, uint64_t webAuthDataID);

#endif // WebAuthDialog_h
