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
#ifndef __SCL_COREIMPL_H__
#define __SCL_COREIMPL_H__

#define Uses_SCIM_UTILITY
#define Uses_SCIM_OBJECT
#define Uses_SCIM_POINTER
#define Uses_SCIM_EVENT
#define Uses_SCIM_HELPER
#define Uses_SCIM_CONFIG_BASE

#include <scim.h>
#include <Evas.h>

#include "scltypes.h"
#include "sclstructs.h"
#include "scleventcallback.h"

//SCL_BEGIN_DECLS

namespace scl
{
/**
 * @brief The implementation class to work as a soft-based keyboard
 *
 * This class implements all functions for working as a soft-based keyboard
 */
class CSCLCoreImpl
{
    private:
        static CSCLCoreImpl* m_instance; /* For singleton */
        CSCLCoreImpl();

    public:
        ~CSCLCoreImpl();

        static CSCLCoreImpl* get_instance();

        virtual scim::HelperAgent* get_helper_agent();

        virtual void init(const sclchar *name, const sclchar *uuid, const sclchar *language);
        virtual void exit();
        virtual void run(const sclchar *uuid, const scim::ConfigPointer &config, const sclchar *display);

        virtual scluint get_number_of_helpers(void);
        virtual sclboolean get_helper_info(scluint idx, scim::HelperInfo &info);
        virtual scim::String get_helper_language(scluint idx);

        virtual void set_core_event_callback(ISCLCoreEventCallback *callback);
        virtual ISCLCoreEventCallback* get_core_event_callback();

        virtual Evas_Object* get_main_window();
        virtual void update_keyboard_geometry(SclRectangle rect);

        virtual scim::String get_keyboard_ise_uuid();

        virtual void reload_config();

        virtual void send_imengine_event(sclint ic, const sclchar *ic_uuid, const sclint command, const sclu32 value);
        virtual void reset_keyboard_ise();
        virtual void send_key_event(sclint ic, const sclchar *ic_uuid, sclu32 keycode, sclu16 keymask);
        virtual void forward_key_event(sclint ic, const sclchar *ic_uuid, sclu32 keycode, sclu16 keymask);

        virtual void commit_string(sclint ic, const sclchar *ic_uuid, const sclchar *str);
        virtual void show_preedit_string(sclint ic, const sclchar *ic_uuid);
        virtual void show_aux_string(void);
        virtual void show_candidate_string(void);
        virtual void show_associate_string(void);
        virtual void hide_preedit_string(sclint ic, const sclchar *ic_uuid);
        virtual void hide_aux_string(void);
        virtual void hide_candidate_string(void);
        virtual void hide_associate_string(void);
        virtual void update_preedit_string(sclint ic, const sclchar *ic_uuid, const sclchar *str);
        virtual void update_aux_string(const sclchar *str);
        //void update_candidate_string(const LookupTable &table) const;
        //void update_associate_string(const LookupTable &table) const;

        virtual void update_input_context(sclu32 type, sclu32 value);

        //void get_surrounding_text     (const String                &uuid,
        //                               int                          maxlen_before,
        //                               int                          maxlen_after) const;
        //void delete_surrounding_text  (int                          offset,
        //                               int                          len) const;

        virtual void set_candidate_position(sclint left, sclint top);
        virtual void candidate_hide(void);
        //void get_candidate_window_geometry (const String           &uuid) const;

        virtual void set_keyboard_ise_by_uuid(const sclchar *uuid);
        virtual void get_keyboard_ise(const sclchar *uuid);
        //void get_keyboard_ise_list    (const String                &uuid) const;

    private:
        virtual void register_slot_functions();

    private:
        scim::HelperInfo m_helper_info;
        scim::HelperAgent m_helper_agent;

        ISCLCoreEventCallback *m_event_callback;

        scim::ConfigPointer m_config;
        scim::String m_uuid_keyboard_ise;

        scim::String m_supported_language;

        Evas_Object *m_main_window;
};

}

//SCL_END_DECLS

#endif //__SCL_COREIMPL_H__
