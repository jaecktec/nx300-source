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

#include "config.h"
#include "ewk_search_provider.h"

#if (ENABLE_TIZEN_SEARCH_PROVIDER)

Ewk_Search_Provider_Data* ewk_search_provider_data_create(const char* baseUrl, const char* engineUrl)
{
    Ewk_Search_Provider_Data* data = new Ewk_Search_Provider_Data;
    data->base_url = eina_stringshare_add(baseUrl);
    data->engine_url = eina_stringshare_add(engineUrl);
    data->result = 0;

    return data;
}

void ewk_search_provider_data_delete(Ewk_Search_Provider_Data* data)
{
    eina_stringshare_del(data->base_url);
    eina_stringshare_del(data->engine_url);
    delete data;
}

Eina_Bool ewk_search_provider_add_search_provider(Evas_Object* ewkView, const char* baseUrl, const char* engineUrl)
{
    if (!ewkView)
        return false;

    Ewk_Search_Provider_Data* data = ewk_search_provider_data_create(baseUrl, engineUrl);
    evas_object_smart_callback_call(ewkView, "searchprovider,add", static_cast<void*>(data));

    ewk_search_provider_data_delete(data);

    return true;
}

unsigned long ewk_search_provider_is_search_provider_installed(Evas_Object* ewkView, const char* baseUrl, const char* engineUrl)
{
    if (!ewkView)
        return 0;

    Ewk_Search_Provider_Data* data = ewk_search_provider_data_create(baseUrl, engineUrl);
    evas_object_smart_callback_call(ewkView, "searchprovider,installed", static_cast<void*>(data));

    unsigned long result = data->result;

    ewk_search_provider_data_delete(data);

    return result;
}
#endif
