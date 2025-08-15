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

#include "scleventcallback.h"

#include "ise.h"
#include "xt9.h"
#include "option.h"

using namespace scl;

#define MVK_Left 0xff51
#define MVK_Right 0xff53
#define MVK_space 0x020

#define USER_KEYSTRING_OPTION "OPTION"

#define KEYBD_ISE_UUID_KOREAN "f7636075-b53a-808e-2f89-8164b98fa39d"
#define XT9_LANGUAGE_KOREAN 83

#define MAIN_ENTRY_XML_PATH_KOREAN "/usr/share/isf/ise/ise-default-tizen/720x1280/default/korean/main_entry.xml"

#define UTF8_KR_STRING_MOAKEY "\xEB\xAA\xA8\xEC\x95\x84\xED\x82\xA4" // 모아키
#define UTF8_KR_STRING_CHUNJIYIN "\xEC\xB2\x9C\xEC\xA7\x80\xEC\x9D\xB8" // 천지인
#define UTF8_KR_STRING_QWERTY "\xEC\xBF\xBC\xED\x8B\xB0" // 쿼티
#define UTF8_KR_STRING_HANGUL "\xED\x95\x9C\xEA\xB8\x80" // 한글

#define MODE_STRING_MOAKEY "KOREAN_MOA"
#define MODE_STRING_CHUNJIYIN "KOREAN_3X4"
#define MODE_STRING_QWERTY "KOREAN_QTY"

#define LANGUAGE_STRING_KOREAN "Korean"


typedef struct KOREAN_ISE_OPTION {
    sclboolean moakey_mode;
};

KOREAN_ISE_OPTION g_korean_ise_option = {
    FALSE
};

/*
 * This callback class will receive all response events from SCL
 * So you should perform desired tasks in this class.
 */
class CKoreanISE : public ISCLUIEventCallback, public ILanguageCallback
{
public :
    CKoreanISE() {
        /* Our CKoreanISE instance will handle the following input modes... */
        INPUT_MODE_INFO input_mode_moa;
        input_mode_moa.name = MODE_STRING_MOAKEY;
        input_mode_moa.display_name = UTF8_KR_STRING_MOAKEY;

        INPUT_MODE_INFO input_mode_cji;
        input_mode_cji.name = MODE_STRING_CHUNJIYIN;
        input_mode_cji.display_name = UTF8_KR_STRING_CHUNJIYIN;

        INPUT_MODE_INFO input_mode_qty;
        input_mode_qty.name = MODE_STRING_QWERTY;
        input_mode_qty.display_name = UTF8_KR_STRING_QWERTY;

        LANGUAGE_INFO language;
        language.name = LANGUAGE_STRING_KOREAN;
        language.display_name = UTF8_KR_STRING_HANGUL;
        language.callback = this;
        language.input_modes.push_back(input_mode_moa);
        language.input_modes.push_back(input_mode_cji);
        language.input_modes.push_back(input_mode_qty);
        language.priority = LANGUAGE_PRIORITY_SPECIALIZED;
        language.resource_file = MAIN_ENTRY_XML_PATH_KOREAN;

        /* These variable should be read from stored setting values */
        language.enabled = TRUE;
        language.selected_input_mode = MODE_STRING_MOAKEY;

        //ISELanguageManager::add_language(language);
    }
    SCLEventReturnType on_event_key_clicked(SclUIEventDesc event_desc);
    SCLEventReturnType on_event_drag_state_changed(SclUIEventDesc event_desc);

    sclboolean on_language_selected(const sclchar *language, const sclchar *input_mode);
    sclboolean on_language_unselected(const sclchar *language, const sclchar *input_mode);
};

static CKoreanISE ise_instance;

extern CSCLUI *gSCLUI;
extern CSCLCore *gSCLCore;
extern CONFIG_VALUES g_config_values;
extern KEYBOARD_STATE g_keyboard_state;

extern sclboolean process_hangul_automata(SclUIEventDesc event_desc);
extern sclboolean process_hangul_drag_state_changed(SclUIEventDesc event_desc);

SCLEventReturnType CKoreanISE::on_event_drag_state_changed(SclUIEventDesc event_desc)
{
    SCLEventReturnType ret = SCL_EVENT_PASS_ON;
    if (process_hangul_drag_state_changed(event_desc)) {
        ret = SCL_EVENT_DONE;
    }
    return ret;
}

SCLEventReturnType CKoreanISE::on_event_key_clicked(SclUIEventDesc event_desc)
{
    SCLEventReturnType ret = SCL_EVENT_PASS_ON;
    if (event_desc.key_event == MVK_space) {
        if (event_desc.key_event == MVK_space) {
            if (ISELanguageManager::get_enabled_languages_num() > 1) {
                if (event_desc.key_modifier == KEY_MODIFIER_DIRECTION_LEFT) {
                    /* If flick event upon space key was detected, perform a language change and don't proceed anymore */
                    ISELanguageManager::select_previous_language();
                    ret = SCL_EVENT_DONE;
                }
                if (event_desc.key_modifier == KEY_MODIFIER_DIRECTION_RIGHT) {
                    /* If flick event upon space key was detected, perform a language change and don't proceed anymore */
                    ISELanguageManager::select_next_language();
                    ret = SCL_EVENT_DONE;
                }
            } else {
                if (event_desc.key_modifier == KEY_MODIFIER_DIRECTION_LEFT ||
                    event_desc.key_modifier == KEY_MODIFIER_DIRECTION_LEFT_RETURN) {
                        /* If flick event upon space key was detected, perform a cursor movement and don't proceed anymore */
                        event_desc.key_type = KEY_TYPE_NONE;
                        process_hangul_automata(event_desc);
                        ise_send_event(MVK_Left, 0);
                        ret = SCL_EVENT_DONE;
                }
                if (event_desc.key_modifier == KEY_MODIFIER_DIRECTION_RIGHT ||
                    event_desc.key_modifier == KEY_MODIFIER_DIRECTION_RIGHT_RETURN) {
                        /* If flick event upon space key was detected, perform a cursor movement and don't proceed anymore */
                        event_desc.key_type = KEY_TYPE_NONE;
                        process_hangul_automata(event_desc);
                        ise_send_event(MVK_Right, 0);
                        ret = SCL_EVENT_DONE;
                }
            }
        }
    }
    if (ret == SCL_EVENT_PASS_ON) {
        if (process_hangul_automata(event_desc)) {
            ret = SCL_EVENT_DONE;
        }
    }

    return ret;
}

sclboolean CKoreanISE::on_language_selected(const sclchar *language, const sclchar *input_mode)
{
    sclboolean ret = FALSE;

    if (language) {
        if (strcmp(language, LANGUAGE_STRING_KOREAN) == 0) {
            if (strcmp(input_mode, MODE_STRING_MOAKEY) == 0) {
                /* Do nothing if MOAKEY is selected */
            } else {
                if (strcmp(input_mode, MODE_STRING_CHUNJIYIN) == 0) {
                    xt9_change_keypad(XT9_KEYPAD_3X4);
                } else if (strcmp(input_mode, MODE_STRING_QWERTY) == 0) {
                    xt9_change_keypad(XT9_KEYPAD_QWERTY);
                }

                xt9_change_engine(KEYBD_ISE_UUID_KOREAN);
                xt9_change_ldb_option(XT9_LANGUAGE_KOREAN);
                xt9_change_onoff(g_config_values.prediction_on);
            }

            gSCLUI->set_input_mode(input_mode);

            ret = TRUE;
        }
    }

    return ret;
}

sclboolean CKoreanISE::on_language_unselected(const sclchar *language, const sclchar *input_mode)
{
    sclboolean ret = FALSE;

    if (language) {
        if (strcmp(language, LANGUAGE_STRING_KOREAN) == 0) {
            if (strcmp(input_mode, MODE_STRING_MOAKEY) == 0) {
                SclUIEventDesc event_desc;
                event_desc.key_type = KEY_TYPE_NONE;
                process_hangul_automata(event_desc);
            } else {
                xt9_send_flush();
            }

            gSCLUI->set_input_mode(input_mode);

            ret = TRUE;
        }
    }

    return ret;
}
