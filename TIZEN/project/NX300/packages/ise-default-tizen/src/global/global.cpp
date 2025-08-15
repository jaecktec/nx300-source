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

#define MVK_BackSpace 0xff08
#define MVK_Left 0xff51
#define MVK_Right 0xff53
#define MVK_space 0x020
#define MVK_Shift_L 0xffe1
#define MVK_Caps_Lock 0xffe5
#define MVK_Shift_Lock 0xffe6

#define KEYBD_ISE_UUID_GLOBAL "d75857a5-4148-4745-89e2-1da7ddaf7999"
#define KEYBD_ISE_UUID_KOREAN "f7636075-b53a-808e-2f89-8164b98fa39d"
#define XT9_LANGUAGE_KOREAN 83

#define MAIN_ENTRY_XML_PATH "/usr/share/isf/ise/ise-default-tizen/720x1280/default/global/main_entry.xml"

typedef struct GLOBAL_ISE_LANG_TABLE {
    /* This is the string ID of this language, used in ISE side. For example, ISE developer can use this string to select this language, by passing "Korean" to ISELanguageManager::select_language() function */
    const sclchar *language;
    /* The translated UTF8 string of this language in its own language. */
    const sclchar *language_name;

    /* The 3x4 input mode of this language. This is used for passing as parameter of SCLUI::set_input_mode(), so has to be same with the name in input_mode_configure.xml file's mode name */
    const sclchar *inputmode_3X4;
    /* The translate UTF8 string that will be displayed in the option window's language selection. */
    const sclchar *inputmode_3X4_name;
    /* The QWERTY input mode of this language. This is used for passing as parameter of SCLUI::set_input_mode(), so has to be same with the name in input_mode_configure.xml file's mode name */
    const sclchar *inputmode_QTY;
    /* The translate UTF8 string that will be displayed in the option window's language selection. */
    const sclchar *inputmode_QTY_name;

    /* The keyboard ISE's uuid, since each language might have to use different IMEngines. ise-engine-hangul for korean, ise-engine-sunpinyin for chinese,... */
    const sclchar *keyboard_ise_uuid;
    /* The language value in XT9 (since global ISE will use XT9 as its imengine, we should have xt9 language value */
    sclu32 language_XT9;
};


#define UTF8_EN_STRING_ENGLISH		"English"
#define UTF8_EN_STRING_3X4			"3 x 4 Keypad"
#define UTF8_EN_STRING_QWERTY		"QWERTY"

#define UTF8_FR_STRING_FRENCH		"Fran" "\xC3\xA7" "ais"
#define UTF8_FR_STRING_3X4			"Clavier 3x4"
#define UTF8_FR_STRING_QWERTY		"Clavier Azerty"

#define UTF8_ES_STRING_SPANISH		"Espa" "\xC3\xB1" "ol"
#define UTF8_ES_STRING_3X4			"Teclado 3 x 4"
#define UTF8_ES_STRING_QWERTY		"Teclado Qwerty"

#define UTF8_IT_STRING_ITALIAN		"Italiano"
#define UTF8_IT_STRING_3X4			"Tastiera 3 x 4"
#define UTF8_IT_STRING_QWERTY		"Tastiera Qwerty"

#define UTF8_PT_STRING_PORTUGUESE	"Portugu" "\xC3\xAA" "s"
#define UTF8_PT_STRING_3X4			"Teclado 3 x 4"
#define UTF8_PT_STRING_QWERTY		"Teclado Qwerty"

#define UTF8_DE_STRING_GERMAN		"Deutsch"
#define UTF8_DE_STRING_3X4			"3 x 4 - Tastatur"
#define UTF8_DE_STRING_QWERTY		"QWERTZ-Tastatur"

#define UTF8_TR_STRING_TURKISH		"T" "\xC3\xBC" "rk" "\xC3\xA7" "e"
#define UTF8_TR_STRING_3X4			"3 x 4 klavye"
#define UTF8_TR_STRING_QWERTY		"Qwerty klavye"

#define UTF8_KR_STRING_KOREAN		"\xED\x95\x9C\xEA\xB8\x80"
#define UTF8_KR_STRING_3X4			"\xEC\xB2\x9C\xEC\xA7\x80\xEC\x9D\xB8"
#define UTF8_KR_STRING_QWERTY		"\xEC\xBF\xBC\xED\x8B\xB0"

static const GLOBAL_ISE_LANG_TABLE g_lang_table[] = {
    {   "English",					UTF8_EN_STRING_ENGLISH,
        "ENGLISH_3X4",				UTF8_EN_STRING_3X4,
        "ENGLISH_QTY",				UTF8_EN_STRING_QWERTY,
        KEYBD_ISE_UUID_GLOBAL,		XT9_LANGUAGE_ENGLISH },
    {   "French",					UTF8_FR_STRING_FRENCH,
        "FRENCH_3X4",				UTF8_FR_STRING_3X4,
        "FRENCH_QTY",				UTF8_FR_STRING_QWERTY,
        KEYBD_ISE_UUID_GLOBAL,		XT9_LANGUAGE_FRENCH },
    {   "Spanish",					UTF8_ES_STRING_SPANISH,
        "SPANISH_3X4",				UTF8_ES_STRING_3X4,
        "SPANISH_QTY",				UTF8_ES_STRING_QWERTY,
        KEYBD_ISE_UUID_GLOBAL,		XT9_LANGUAGE_SPANISH },
    {   "Italian",					UTF8_IT_STRING_ITALIAN,
        "ITALIAN_3X4",				UTF8_IT_STRING_3X4,
        "ITALIAN_QTY",				UTF8_IT_STRING_QWERTY,
        KEYBD_ISE_UUID_GLOBAL,		XT9_LANGUAGE_ITALIAN },
    {   "Portuguese",				UTF8_PT_STRING_PORTUGUESE,
        "PORTUGUESE_3X4",			UTF8_PT_STRING_3X4,
        "PORTUGUESE_QTY",			UTF8_PT_STRING_QWERTY,
        KEYBD_ISE_UUID_GLOBAL,		XT9_LANGUAGE_PORTUGUESE },
    {   "Turkish",					UTF8_TR_STRING_TURKISH,
        "TURKISH_3X4",				UTF8_TR_STRING_3X4,
        "TURKISH_QTY",				UTF8_TR_STRING_QWERTY,
        KEYBD_ISE_UUID_GLOBAL,		XT9_LANGUAGE_TURKISH },
    {   "German",					UTF8_DE_STRING_GERMAN,
        "GERMAN_3X4",				UTF8_DE_STRING_3X4,
        "GERMAN_QTY",				UTF8_DE_STRING_QWERTY,
        KEYBD_ISE_UUID_GLOBAL,		XT9_LANGUAGE_GERMAN },
    {   "Korean",					UTF8_KR_STRING_KOREAN,
        "KOREAN_3X4",				UTF8_KR_STRING_3X4,
        "KOREAN_QTY",				UTF8_KR_STRING_QWERTY,
        KEYBD_ISE_UUID_KOREAN,		XT9_LANGUAGE_KOREAN },
};

static const sclint g_lang_table_size = (sizeof(g_lang_table) / sizeof(GLOBAL_ISE_LANG_TABLE));

/*
 * This callback class will receive all response events from SCL
 * So you should perform desired tasks in this class.
 */
class CGlobalISE : public ISCLUIEventCallback, public ILanguageCallback
{
public :
    CGlobalISE() {
        /* Our CGlobalISE instance will handle the following input modes... */
        sclint loop;

        for (loop = 0;loop < g_lang_table_size;loop++) {
            INPUT_MODE_INFO input_mode_3X4;
            input_mode_3X4.name = g_lang_table[loop].inputmode_3X4;
            input_mode_3X4.display_name = g_lang_table[loop].inputmode_3X4_name;

            INPUT_MODE_INFO input_mode_QTY;
            input_mode_QTY.name = g_lang_table[loop].inputmode_QTY;
            input_mode_QTY.display_name = g_lang_table[loop].inputmode_QTY_name;

            LANGUAGE_INFO language;
            language.name = g_lang_table[loop].language;
            language.display_name = g_lang_table[loop].language_name;
            language.callback = this;
            language.input_modes.push_back(input_mode_3X4);
            language.input_modes.push_back(input_mode_QTY);
            language.priority = LANGAUGE_PRIORITY_DEFAULT;
            language.resource_file = MAIN_ENTRY_XML_PATH;

            /* These variable should be read from stored setting values */
            language.enabled = TRUE;
            language.selected_input_mode = input_mode_QTY.name;

            //ISELanguageManager::add_language(language);
        }
    }
    SCLEventReturnType on_event_key_clicked(SclUIEventDesc event_desc);

    sclboolean on_language_selected(const sclchar *language, const sclchar *input_mode);
    sclboolean on_language_unselected(const sclchar *language, const sclchar *input_mode);
};

static CGlobalISE ise_instance;

extern CSCLUI *gSCLUI;
extern CSCLCore *gSCLCore;
extern CONFIG_VALUES g_config_values;
extern KEYBOARD_STATE g_keyboard_state;

SCLEventReturnType CGlobalISE::on_event_key_clicked(SclUIEventDesc event_desc)
{
    SCLEventReturnType ret = SCL_EVENT_PASS_ON;

    switch (event_desc.key_type) {
    case KEY_TYPE_CHAR:
        /* If longkey symbol was pressed, let's flush the xt9 preedit buffer */
        if (event_desc.key_modifier == KEY_MODIFIER_LONGKEY) {
            xt9_send_flush();
        }
        break;
    case KEY_TYPE_STRING:
        xt9_send_flush();
        break;
    case KEY_TYPE_MODECHANGE:
        xt9_send_flush();
        break;
    case KEY_TYPE_CONTROL:
        /* Do not flush when the entered key is one of : BACKSPACE / SHIFT / CAPSLOCK / SHIFTLOCK */
        if (event_desc.key_event != MVK_BackSpace &&
            event_desc.key_event != MVK_Shift_L &&
            event_desc.key_event != MVK_Caps_Lock &&
            event_desc.key_event != MVK_Shift_Lock) {
            xt9_send_flush();
        }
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
                        ise_send_event(MVK_Left, 0);
                        ret = SCL_EVENT_DONE;
                }
                if (event_desc.key_modifier == KEY_MODIFIER_DIRECTION_RIGHT ||
                    event_desc.key_modifier == KEY_MODIFIER_DIRECTION_RIGHT_RETURN) {
                        /* If flick event upon space key was detected, perform a cursor movement and don't proceed anymore */
                        ise_send_event(MVK_Right, 0);
                        ret = SCL_EVENT_DONE;
                }
            }
        }
        break;
    default:
        break;
    }

    return ret;
}

sclboolean CGlobalISE::on_language_selected(const sclchar *language, const sclchar *input_mode)
{
    sclboolean ret = FALSE;

    if (language) {
        sclint loop;
        for (loop = 0;loop < g_lang_table_size;loop++) {
            if (strcmp(language, g_lang_table[loop].language) == 0) {
                if (strcmp(g_lang_table[loop].inputmode_3X4, input_mode) == 0) {
                    xt9_change_keypad(XT9_KEYPAD_3X4);
                } else if (strcmp(g_lang_table[loop].inputmode_QTY, input_mode) == 0) {
                    xt9_change_keypad(XT9_KEYPAD_QWERTY);
                }

                xt9_change_engine(g_lang_table[loop].keyboard_ise_uuid);
                xt9_change_ldb_option(g_lang_table[loop].language_XT9);
                xt9_change_onoff(g_config_values.prediction_on);

                gSCLUI->set_input_mode(input_mode);

                ret = TRUE;
            }
        }
    }

    return ret;
}

sclboolean CGlobalISE::on_language_unselected(const sclchar *language, const sclchar *input_mode)
{
    sclboolean ret = FALSE;

    if (language) {
        sclint loop;
        for (loop = 0;loop < g_lang_table_size;loop++) {
            if (strcmp(language, g_lang_table[loop].language) == 0) {
                xt9_send_flush();
                ret = TRUE;
            }
        }
    }

    return ret;
}
