/*
 * Copyright 2012-2013 Samsung Electronics Co., Ltd.
 *
 * Licensed under the Flora License, Version 1.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://floralicense.org/license/
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef __SCL_EVENTCALLBACK_H__
#define __SCL_EVENTCALLBACK_H__

//SCL_BEGIN_DECLS
/* FIXME : Need to check the dependancy cause by the next include statement */
#include <ise_context.h>

#include "scltypes.h"
#include "sclconfig.h"
#include "sclstructs.h"

namespace scl
{

typedef struct {
    sclchar *key_value;
    sclulong key_event;
    SCLKeyType key_type;
    SCLKeyModifier key_modifier;

    /* Extra information for advanced event processing */
    scltouchdevice touch_id;
    sclint touch_event_order;

    SclPoint mouse_pressed_point;
    SclPoint mouse_current_point;
    SclPoint mouse_farthest_point;

    SCLEventType event_type;
} SclUIEventDesc;

/**
* @brief The callback interface to handle SCL events
*
* ISE developers can inherit this interface and register it to the SCLCore class
* to handle SCL events as they want.
*/
struct ISCLUIEventCallback {
    virtual SCLEventReturnType on_event_key_clicked(SclUIEventDesc ui_event_desc) { return SCL_EVENT_PASS_ON; }
    virtual SCLEventReturnType on_event_drag_state_changed(SclUIEventDesc ui_event_desc) { return SCL_EVENT_PASS_ON; }
    virtual SCLEventReturnType on_event_notification(SCLUINotiType noti_type, sclint etc_info) { return SCL_EVENT_PASS_ON; }
};

struct ISCLCoreEventCallback {
    virtual void init () {}
    virtual void exit (sclint ic, const sclchar *ic_uuid) {}
    virtual void reload_config (sclint ic, const sclchar *ic_uuid) {}
    virtual void update_spot_location (sclint ic, const sclchar *ic_uuid, sclint x, sclint y) {}
    virtual void update_cursor_position (sclint ic, const sclchar *ic_uuid, sclint cursor_pos) {}
    virtual void update_surrounding_text (sclint ic, const sclchar *text, sclint cursor) {}
    virtual void focus_out (sclint ic, const sclchar *ic_uuid) {}
    virtual void focus_in (sclint ic, const sclchar *ic_uuid) {}
    virtual void ise_show (sclint ic, const int degree, Ise_Context context) {}
    virtual void ise_hide (sclint ic, const sclchar *ic_uuid) {}
    virtual void get_geometry (sclu32 *pos_x, sclu32 *pos_y, sclu32 *width, sclu32 *height) {}
    virtual void set_mode (sclu32 mode) {}
    virtual void set_language (sclu32 language) {}
    virtual void set_imdata (sclchar *buf, sclu32 len) {}
    virtual void get_imdata (sclchar **buf, sclu32 *len) {}
    virtual void get_language_locale (sclint ic, sclchar **locale) {}
    virtual void set_return_key_type (sclu32 type) {}
    virtual void get_return_key_type (sclu32 *type) {}
    virtual void set_return_key_disable (sclu32 disabled) {}
    virtual void get_return_key_disable (sclu32 *disabled) {}
    virtual void set_layout (sclu32 layout) {}
    virtual void get_layout (sclu32 *layout) {}
    virtual void set_caps_mode (sclu32 mode) {}
    virtual void reset_input_context (sclint ic, const sclchar *uuid) {}
    virtual void update_candidate_geometry (sclint ic, const sclchar *uuid, sclu32 pos_x, sclu32 pos_y, sclu32 width, sclu32 height) {}
    virtual void update_keyboard_ise (sclint ic, const sclchar *uuid, const sclchar *ise_name, const sclchar *ise_uuid) {}
    virtual void candidate_more_window_show (sclint ic, const sclchar *uuid) {}
    virtual void candidate_more_window_hide (sclint ic, const sclchar *uuid) {}
    virtual void select_aux (sclint ic, const sclchar *uuid, sclint index) {}
    virtual void select_candidate (sclint ic, const sclchar *uuid, sclint index) {}
    virtual void candidate_table_page_up (sclint ic, const sclchar *uuid) {}
    virtual void candidate_table_page_down (sclint ic, const sclchar *uuid) {}
    virtual void update_candidate_table_page_size (sclint ic, const sclchar *uuid, sclint page_size) {}
    virtual void select_associate (sclint ic, const sclchar *uuid, sclint index) {}
    virtual void associate_table_page_up (sclint ic, const sclchar *uuid) {}
    virtual void associate_table_page_down (sclint ic, const sclchar *uuid) {}
    virtual void update_associate_table_page_size (sclint ic, const sclchar *uuid, sclint page_size) {}
    virtual void turn_on_log (sclu32 on) {}

    virtual void set_display_language(const sclchar *language) {}
    virtual void set_theme_name(const sclchar *name) {}
    virtual void set_rotation_degree(sclint degree) {}
};

}

//SCL_END_DECLS

#endif //__SCL_EVENTCALLBACK_H__
