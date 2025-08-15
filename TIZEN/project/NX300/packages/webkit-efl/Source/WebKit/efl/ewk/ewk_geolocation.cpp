/*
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
#include "ewk_geolocation.h"

#include "Geolocation.h"

#include <Evas.h>
#include <stdio.h>

extern ewk_geolocation_permission_dialog_show_callback g_geolocation_permission_dialog_show_callback;

void ewk_geolocation_permission_dialog_show_set_callback(ewk_geolocation_permission_dialog_show_callback callback)
{
#if ENABLE(GEOLOCATION)
    g_geolocation_permission_dialog_show_callback = callback;
#endif
}

void ewk_geolocation_sharing_allowed_set(void *geolocationObject, Eina_Bool result)
{
#if ENABLE(GEOLOCATION)
    if (geolocationObject) {
        WebCore::Geolocation *geolocation = reinterpret_cast<WebCore::Geolocation*>(geolocationObject);
        geolocation->setIsAllowed(result);
    }
#endif
}
