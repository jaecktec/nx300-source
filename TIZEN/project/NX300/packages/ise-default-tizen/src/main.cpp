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

#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <Elementary.h>

#include "ise.h"

using namespace scim;
using namespace scl;

#include <Elementary.h>

#define ISEUUID "2e763a5e-d5c1-46d0-8516-25c6ba671235"
#define ISENAME gettext("Tizen Keyboard")
//#define KEYBD_ISE_UUID "d75857a5-4148-4745-89e2-1da7ddaf7999"

CSCLCore *gSCLCore = NULL;
ConfigPointer _scim_config (0);

class CCoreEventCallback : public ISCLCoreEventCallback
{
    void init();
    void exit(sclint ic, const sclchar *ic_uuid);

    void ise_show(sclint ic, const sclint degree, Ise_Context context);
    void ise_hide(sclint ic, const sclchar *ic_uuid);

    void reset_input_context(sclint ic, const sclchar *uuid);

    void set_display_language(const sclchar *language);
    void set_rotation_degree(sclint degree);

    void set_caps_mode(sclu32 mode);
    void update_cursor_position(sclint ic, const sclchar *ic_uuid, sclint cursor_pos);

    void set_return_key_type (sclu32 type);
    void set_return_key_disable (sclu32 disabled);
};

void CCoreEventCallback::init()
{
    printf("CCoreEventCallback::init()\n");
    ise_create();
}

void CCoreEventCallback::exit(sclint ic, const sclchar *ic_uuid)
{
    ise_destroy();
    ::ise_hide();
}

void CCoreEventCallback::ise_show(sclint ic, const sclint degree, Ise_Context context)
{
    //gSCLCore->set_keyboard_ise_by_uuid(KEYBD_ISE_UUID);

    ise_reset_context(); // reset ISE
    ise_set_screen_rotation(degree);

    /*if (context.language == ECORE_IMF_INPUT_PANEL_LANG_ALPHABET) {
        ise_explictly_set_language(PRIMARY_LATIN_LANGUAGE_INDEX);
    }*/

    ise_set_layout(context.layout);

    ise_set_return_key_type(context.return_key_type);
    ise_set_return_key_disable(context.return_key_disabled);

    ise_set_caps_mode(context.caps_mode);
    //ise_update_cursor_position(context.cursor_pos);

    ::ise_show(ic);
}

void CCoreEventCallback::ise_hide(sclint ic, const sclchar *ic_uuid)
{
    ::ise_hide();
}

void CCoreEventCallback::reset_input_context(sclint ic, const sclchar *uuid)
{
    ise_reset_input_context();
}

void CCoreEventCallback::set_display_language(const sclchar *language)
{
    bool succeeded = FALSE;
    if (language) {
        if (language[0]) {
            setenv("LANG", language, 1);
            setlocale(LC_MESSAGES, language);
        }
    }
    if (!succeeded) {
        setenv("LANG", "en_US.utf8", 1);
        setlocale(LC_MESSAGES, "en_US.utf8");
    }

    if (setlocale(LC_ALL, "") == NULL) return;
    if (bindtextdomain(PACKAGE, LOCALEDIR) == NULL) return;
    if (textdomain(PACKAGE) == NULL) return;
}

void CCoreEventCallback::set_rotation_degree(sclint degree)
{
    ise_set_screen_rotation(degree);
}

void CCoreEventCallback::set_caps_mode(sclu32 mode)
{
    ise_set_caps_mode(mode);
}

void CCoreEventCallback::update_cursor_position(sclint ic, const sclchar *ic_uuid, sclint cursor_pos)
{
    ise_update_cursor_position(cursor_pos);
}

void CCoreEventCallback::set_return_key_type (sclu32 type)
{
    ise_set_return_key_type(type);
}

void CCoreEventCallback::set_return_key_disable (sclu32 disabled)
{
    ise_set_return_key_disable(disabled);
}

CCoreEventCallback g_core_event_callback;

extern "C"
{
    void scim_module_init (void) {
        if (gSCLCore == NULL) {
            gSCLCore = new CSCLCore;
        }
        if  (gSCLCore) {
            gSCLCore->init(ISENAME, ISEUUID, "en_US");
            gSCLCore->set_core_event_callback(&g_core_event_callback);
        }
    }

    void scim_module_exit (void) {
        if (gSCLCore) {
            gSCLCore->exit();

            delete gSCLCore;
            gSCLCore = NULL;
        }
    }

    unsigned int scim_helper_module_number_of_helpers (void) {
        if (gSCLCore) {
            return gSCLCore->get_number_of_helpers();
        }
        return 0;
    }

    bool scim_helper_module_get_helper_info (unsigned int idx, HelperInfo &info) {
        if (gSCLCore) {
            return gSCLCore->get_helper_info(idx, info);
        }
        return false;
    }

    String scim_helper_module_get_helper_language (unsigned int idx) {
        if (gSCLCore) {
            return gSCLCore->get_helper_language(idx);
        }
        return String("");
    }

    void scim_helper_module_run_helper (const String &uuid, const ConfigPointer &config, const String &display) {
        _scim_config = config;
        if (gSCLCore) {
            gSCLCore->run(uuid.c_str(), config, display.c_str());
        }
    }
}
