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
#include "ewk_custom_handlers.h"

#if (ENABLE_TIZEN_REGISTER_PROTOCOL_HANDLER) || (ENABLE_TIZEN_REGISTER_CONTENT_HANDLER)

static Ewk_Custom_Handlers_Data* _ewk_custom_handlers_data_fill(const char* target, const char* base_url, const char* url, const char* title)
{
    Ewk_Custom_Handlers_Data* data = static_cast<Ewk_Custom_Handlers_Data*>(malloc(sizeof(Ewk_Custom_Handlers_Data)));
    data->target = target;
    data->base_url = base_url;
    data->url = url;
    data->title = title;

    return data;
}

#if (ENABLE_TIZEN_REGISTER_PROTOCOL_HANDLER)
Eina_Bool ewk_custom_hanlders_register_protocol_handlers(Evas_Object* ewkView, const char* scheme, const char* base_url, const char* url, const char* title)
{
    if(!ewkView)
        return false;

    Ewk_Custom_Handlers_Data* data = _ewk_custom_handlers_data_fill(scheme, base_url, url, title);
    evas_object_smart_callback_call(ewkView, "protocolhandlers,register", static_cast<void*>(data));

    return true;
}
#endif

#if (ENABLE_TIZEN_REGISTER_CONTENT_HANDLER)
Eina_Bool ewk_custom_hanlders_register_content_handlers(Evas_Object* ewkView, const char* mime_type, const char* base_url, const char* url, const char* title)
{
    if(!ewkView)
        return false;

    Ewk_Custom_Handlers_Data* data = _ewk_custom_handlers_data_fill(mime_type, base_url, url, title);
    evas_object_smart_callback_call(ewkView, "contenthandlers,register", static_cast<void*>(data));

    return true;
}
#endif

#endif
