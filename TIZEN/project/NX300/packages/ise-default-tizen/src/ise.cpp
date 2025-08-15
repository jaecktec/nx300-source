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

#include <Ecore_X.h>
#include <Ecore_IMF.h>
#include <Elementary.h>

#include <X11/XF86keysym.h>

#include <vconf.h>
#include <vconf-keys.h>

#include "scl.h"
#include "ise.h"
#include "option.h"
#include "languages.h"

CSCLUI *gSCLUI = NULL;
extern CSCLCore *gSCLCore;
extern CONFIG_VALUES g_config_values;

KEYBOARD_STATE g_keyboard_state = {
    ISE_LAYOUT_STYLE_NORMAL,
    FALSE,
};

#define MVK_Shift_L 0xffe1
#define MVK_Caps_Lock 0xffe5

#define USER_KEYSTRING_OPTION "OPTION"

static char key_event_buff[64] = {0, };

/*
 * This callback class will receive all response events from SCL
 * So you should perform desired tasks in this class.
 */
class CUIEventCallback : public ISCLUIEventCallback
{
public :
    SCLEventReturnType on_event_key_clicked(SclUIEventDesc event_desc);
    SCLEventReturnType on_event_drag_state_changed(SclUIEventDesc event_desc);
    SCLEventReturnType on_event_notification(SCLUINotiType notiType, sclint etcInfo);
};

static CUIEventCallback callback;

/**
 * Send the given string to input framework
 */
void
ise_send_string(sclchar *key_value)
{
    gSCLCore->hide_preedit_string(-1, "");
    gSCLCore->commit_string(-1, "", key_value);
}

/**
* Send the preedit string to input framework
*/
void
ise_update_preedit_string(sclchar *str)
{
    gSCLCore->update_preedit_string(-1, "", str);
}

/**
* Send the given event to input framework
*/
void
ise_send_event(sclulong key_event, sclulong key_mask)
{
    gSCLCore->send_key_event(-1, "", key_event, scim::SCIM_KEY_NullMask);
    gSCLCore->send_key_event(-1, "", key_event, scim::SCIM_KEY_ReleaseMask);
}

/**
* Forward the given event to input framework
*/
void
ise_forward_key_event(sclulong key_event)
{
    gSCLCore->forward_key_event(-1, "", key_event, scim::SCIM_KEY_NullMask);
    gSCLCore->forward_key_event(-1, "", key_event, scim::SCIM_KEY_ReleaseMask);
}

static sclboolean
on_input_mode_changed(sclchar *key_value, sclulong key_event, sclint key_type)
{
    sclboolean ret = FALSE;

    //< customize for nx300 (CUR_LANG, EXTRA_LANG)
    //< exception for predic hide. (latin -> extra -> latin)
	if (gSCLUI)
	{
		//SclRectangle prev_rect;
		//gSCLUI->get_window_rect(&prev_rect);
		if (key_value)
		{
			if (strcmp(key_value, "CUR_LANG") == 0)
			{
				const char *vconf_keyboard_language = vconf_get_str("memory/app/keyboard_current_lang");
				LOG(LOG_DEBUG, "DI_KEY", "on_input_mode_changed  %s", vconf_keyboard_language);
				if (!(ISELanguageManager::select_language(vconf_keyboard_language)))
				{
					ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
				}
			}
			if (strcmp(key_value, "EXTRA_LANG") == 0)
			{
				const char *vconf_keyboard_extra_lang = vconf_get_str("memory/app/keyboard_extra_lang");
				LOG(LOG_DEBUG, "DI_KEY", "vconf_extra_lang %s \n", vconf_keyboard_extra_lang);

				if (strcmp(g_config_values.selected_language.c_str(), "English") == 0)
				{
					LOG(LOG_DEBUG, "DI_KEY", "English -> %s  \n", vconf_keyboard_extra_lang);
					ISELanguageManager::select_language(vconf_keyboard_extra_lang);
					gSCLUI->set_input_mode("SYM_QTY_1");
					ISELanguageManager::select_language(vconf_keyboard_extra_lang);
#if 0
					if (!(ISELanguageManager::select_language(vconf_keyboard_extra_lang)))
					{
						ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
					}
#endif
				}
				else
				{
					LOG(LOG_DEBUG, "DI_KEY", "%s -> English \n", g_config_values.selected_language.c_str());
					if (strcmp(g_config_values.selected_language.c_str(), "Chinese") == 0 || strcmp(g_config_values.selected_language.c_str(), "Taiwan") == 0)
					{
						LOG(LOG_DEBUG, "DI_KEY", "predic hide code T.T \n");
						ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
						ISELanguageManager::select_language(vconf_keyboard_extra_lang);
						ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
						gSCLUI->set_input_mode("SYM_QTY_1");
						ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
					}
					else
					{
						LOG(LOG_DEBUG, "DI_KEY", "auto allow code T.T \n");
						ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
						gSCLUI->set_input_mode("SYM_QTY_1");
						ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
					}
				}
				ret = TRUE;
			}
			if (strcmp(key_value, "SYM_QTY_1") == 0)
			{
				std::string temp_lang;
				temp_lang = g_config_values.selected_language;
				vconf_set_str("memory/app/keyboard_current_lang", g_config_values.selected_language.c_str());

				if (strcmp(temp_lang.c_str(), "French") == 0)
				{
					ISELanguageManager::select_language(temp_lang.c_str());
				}
				else
				{
					if (strcmp(temp_lang.c_str(), "Korean") != 0)
					{
						ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
						ISELanguageManager::select_language(temp_lang.c_str());
					}
					ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
				}
				ret = gSCLUI->set_input_mode("SYM_QTY_1");
				LOG(LOG_DEBUG, "DI_KEY", "sublayout %s \n", gSCLUI->get_cur_sublayout());

				//ret = gSCLUI->set_cur_sublayout("DEFAULT");
			}
		}
	}

    return ret;
}


SCLEventReturnType CUIEventCallback::on_event_notification(SCLUINotiType noti_type, sclint etc_info)
{
    SCLEventReturnType ret = SCL_EVENT_PASS_ON;

    if (noti_type == SCL_UINOTITYPE_GESTURE_FLICK) {
        if (etc_info == DRAG_DOWN) {
            ise_hide();
            ret = SCL_EVENT_DONE;
        }
    }
    if (noti_type == SCL_UINOTITYPE_SHIFT_STATE_CHANGE) {
        if (g_keyboard_state.caps_mode) {
            LANGUAGE_INFO *info = ISELanguageManager::get_language_info(ISELanguageManager::get_current_language());
            if (info) {
                if (info->accepts_caps_mode) {
                    /* Do not change the shift state of OFF, by not calling the default SCL event handler */
                    ret = SCL_EVENT_DONE;
                }
            }
        }
    }

    return ret;
}

SCLEventReturnType CUIEventCallback::on_event_drag_state_changed(SclUIEventDesc event_desc)
{
    return SCL_EVENT_PASS_ON;
}

static Ecore_Timer* mag_timer_ = 0;
static int count = 0;
static Eina_Bool CheckMagnifierTimer(void *data)
{
	LOG(LOG_DEBUG, "DI_KEY", " %s %x %d\n ", __FUNCTION__, mag_timer_, count);

	mag_timer_ = 0;
	count = 0;
	gSCLUI->enable_magnifier(1);
	return EINA_FALSE;
}

#include <stdio.h>
SCLEventReturnType CUIEventCallback::on_event_key_clicked(SclUIEventDesc event_desc)
{
    SCLEventReturnType ret = SCL_EVENT_PASS_ON;

    if (gSCLUI) {
    	LOG(LOG_DEBUG, "DI_KEY", "input string : %s \n ", event_desc.key_value);
#if 0
    	if (strlen(key_event_buff) == 0)
    	{
    		snprintf(key_event_buff, sizeof(key_event_buff), "%s", event_desc.key_value);
    	}
    	else
    	{
    		if (strcmp(key_event_buff, event_desc.key_value) == 0)
    		{
    			if (count >= 2)
    			{
    				gSCLUI->enable_magnifier(1);
    				count = 0;
    			}
    			//else if (count >= 1)
    			else
    			{
    				if (mag_timer_ != 0)
    				{
    					ecore_timer_del(mag_timer_);
    					mag_timer_ = 0;
    				}
    				gSCLUI->enable_magnifier(0);
    				mag_timer_ = ecore_timer_add(0.3, CheckMagnifierTimer, 0);
    			}
    			count++;
    		}
    		else
    		{
    			snprintf(key_event_buff, sizeof(key_event_buff), "%s", event_desc.key_value);
    			gSCLUI->enable_magnifier(1);
    			count = 0;
    		}
    	}
#else
    	gSCLUI->enable_magnifier(0);
		if (count == 0)
		{
			mag_timer_ = ecore_timer_add(0.2, CheckMagnifierTimer, 0);
		}
		count++;
#endif
        switch (event_desc.key_type) {
        case KEY_TYPE_STRING:
            if (event_desc.key_modifier != KEY_MODIFIER_MULTITAP_START &&
                event_desc.key_modifier != KEY_MODIFIER_MULTITAP_REPEAT) {
                    if (event_desc.key_event) {
                        ise_forward_key_event(event_desc.key_event);
                    } else {
                        ise_send_string(event_desc.key_value);
                    }
            }
            break;
        case KEY_TYPE_CHAR: {
                if (event_desc.key_event) {
                    ise_send_event(event_desc.key_event, scim::SCIM_KEY_NullMask);
               }
               break;
           }
        case KEY_TYPE_CONTROL: {
                if (event_desc.key_event) {
                    ise_send_event(event_desc.key_event, scim::SCIM_KEY_NullMask);
               }
               break;
           }
        case KEY_TYPE_MODECHANGE:
            if (on_input_mode_changed(event_desc.key_value, event_desc.key_event, event_desc.key_type)) {
                ret = SCL_EVENT_DONE;
            }
            break;
        case KEY_TYPE_USER:
            if (strcmp(event_desc.key_value, USER_KEYSTRING_OPTION) == 0) {
                LOG(LOG_DEBUG, "DI_KEY", "Remove option key to test \n");
#if 0  //> modified jg1023.kim
                open_option_window(NULL, ROTATION_TO_DEGREE(gSCLUI->get_rotation()));
#endif
                ret = SCL_EVENT_DONE;
            }
            break;
        default:
            break;
        }
    }

    return ret;
}

void
ise_set_layout(sclu32 layout)
{
    /* Check if the layoutIdx is in the valid range */
    if (CHECK_ARRAY_INDEX(layout, ISE_LAYOUT_STYLE_MAX)) {
        g_keyboard_state.layout = layout;
    }
}

void
ise_reset_context()
{
}

void
ise_reset_input_context()
{
}

void ise_show(int ic)
{
#ifndef APPLY_WINDOW_MANAGER_CHANGE
    if (gSCLCore->get_main_window()) {
        evas_object_show (gSCLCore->get_main_window());
    }
#endif

    //< jg1023.kim when fast touch, exception
    memset(key_event_buff, 0, sizeof(key_event_buff));
    //>

    if (gSCLUI && gSCLCore) {
        int loop;

        ise_reset_context();

        read_ise_config_values();
        ISELanguageManager::set_enabled_languages(g_config_values.enabled_languages, TRUE);

        gSCLUI->disable_input_events(FALSE);
        if (CHECK_ARRAY_INDEX(g_keyboard_state.layout, ISE_LAYOUT_STYLE_MAX))
        {
            /* If this layout requires specific input mode, set it */
            if (strlen(g_ise_default_values[g_keyboard_state.layout].input_mode) > 0)
            {
                gSCLUI->set_input_mode(g_ise_default_values[g_keyboard_state.layout].input_mode);
            }
            else
            {
                /* If the current layout requires latin language and current our language is not latin, select the primary latin */
                sclboolean force_primary_latin = FALSE;
                LANGUAGE_INFO *info = ISELanguageManager::get_language_info(ISELanguageManager::get_current_language());
                if (info) {
                    if (g_ise_default_values[g_keyboard_state.layout].force_latin && !(info->is_latin_language)) {
                        force_primary_latin = TRUE;
                    }
                }

                if (force_primary_latin) {
                    ISELanguageManager::set_language_enabled(PRIMARY_LATIN_LANGUAGE, TRUE);
#if 0 //< modify jg1023.kim
                    ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE, TRUE);
#else
                    LOG(LOG_DEBUG, "DI_KEY", "force_primary_latin \n");
                    ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
#endif
                }
                else
                {
                    const char *vconf_keyboard_language = vconf_get_str("memory/app/keyboard_lang");
#if 0 //< modify jg1023.kim
                    if (!(ISELanguageManager::select_language(g_config_values.selected_language.c_str()))) {
#else
					LOG(LOG_DEBUG, "DI_KEY", "vconf %s", vconf_keyboard_language);
                    if ( !(ISELanguageManager::select_language(vconf_keyboard_language)) )
                    {
#endif
                        ISELanguageManager::select_language(PRIMARY_LATIN_LANGUAGE);
                    }
                }
            }
            gSCLUI->set_cur_sublayout(g_ise_default_values[g_keyboard_state.layout].sublayout_name);
        }

        gSCLUI->show();

        SclRectangle rect;
        gSCLUI->get_window_rect(&rect);
        gSCLCore->update_keyboard_geometry(rect);

        gSCLCore->update_input_context(ECORE_IMF_INPUT_PANEL_STATE_EVENT, ECORE_IMF_INPUT_PANEL_STATE_SHOW);

        LOG(LOG_DEBUG, "DI_KEY", " ise_show %s \n", g_config_values.selected_language.c_str());
        vconf_set_str("memory/app/keyboard_current_lang", g_config_values.selected_language.c_str());
    }
}

/**
 * Sets screen rotation
 */
void
ise_set_screen_rotation(int degree)
{
    if (gSCLUI) {
        gSCLUI->set_rotation(DEGREE_TO_SCLROTATION(degree));

        SclRectangle rect;
        gSCLUI->get_window_rect(&rect);
        gSCLCore->update_keyboard_geometry(rect);
    }
}

void
ise_hide()
{
    if (gSCLUI && gSCLCore) {
        gSCLUI->disable_input_events(TRUE);
        gSCLUI->hide();

        gSCLCore->update_input_context(ECORE_IMF_INPUT_PANEL_STATE_EVENT, ECORE_IMF_INPUT_PANEL_STATE_HIDE);
    }
}

void
ise_create()
{
    if (!gSCLUI) {
        gSCLUI = new CSCLUI;
    }

    /* Set scl_parser_type*/
    SCLParserType scl_parser_type = SCL_PARSER_TYPE_XML;

    if (gSCLUI && gSCLCore) {
        if (gSCLCore->get_main_window()) {
            sclboolean succeeded = FALSE;

            const sclchar *resource_file_path = ISELanguageManager::get_resource_file_path();

            if (resource_file_path) {
                if (strlen(resource_file_path) > 0) {
                    succeeded = gSCLUI->init((sclwindow)gSCLCore->get_main_window(), scl_parser_type, resource_file_path);
                }
            }
            if (!succeeded) {
                gSCLUI->init((sclwindow)gSCLCore->get_main_window(), scl_parser_type, MAIN_ENTRY_XML_PATH);
            }

#if 1 //< jg1023.kim
            gSCLUI->set_longkey_duration(0.8 * 1000);
#else
            gSCLUI->set_longkey_duration(elm_config_longpress_timeout_get() * 1000);
#endif


            /* Default ISE callback */
            gSCLUI->set_ui_event_callback(&callback);

            /* Accumulated customized ISE callbacks, depending on the input modes */
            for (scluint loop = 0;loop < ISELanguageManager::get_languages_num();loop++) {
                LANGUAGE_INFO *language = ISELanguageManager::get_language_info(loop);
                if (language) {
                    for (scluint inner_loop = 0;inner_loop < language->input_modes.size();inner_loop++) {
                        INPUT_MODE_INFO &info = language->input_modes.at(inner_loop);
                        printf("Registering callback for input mode %s : %p\n", info.name.c_str(), language->callback);
                        gSCLUI->set_ui_event_callback(language->callback, info.name.c_str());
                    }
                }
            }

            read_ise_config_values();
            ISELanguageManager::set_enabled_languages(g_config_values.enabled_languages, TRUE);
            ISELanguageManager::select_language(g_config_values.selected_language.c_str());
        }
    }
}

void
ise_destroy()
{
    if (gSCLUI) {
        delete gSCLUI;
        gSCLUI = NULL;
    }
}

void
ise_set_caps_mode(unsigned int mode)
{
    if (mode) {
        g_keyboard_state.caps_mode = TRUE;
    } else {
        g_keyboard_state.caps_mode = FALSE;
    }
    LANGUAGE_INFO *info = ISELanguageManager::get_language_info(ISELanguageManager::get_current_language());
    if (info) {
        if (info->accepts_caps_mode) {
            gSCLUI->set_shift_state(mode ? SCL_SHIFT_STATE_ON : SCL_SHIFT_STATE_OFF);
        }
    }
}

void
ise_update_cursor_position(int position)
{
    if (gSCLUI) {
        if (position > 0) {
            gSCLUI->set_string_substitution("www.", ".com");
        } else {
            gSCLUI->unset_string_substitution("www.");
        }
    }
}

void ise_set_return_key_type(unsigned int type)
{
    const int BUF_LEN = 64;
    char buf[BUF_LEN];

    switch (type)
    {
    case ECORE_IMF_INPUT_PANEL_RETURN_KEY_TYPE_DONE:
        snprintf(buf, BUF_LEN, ISE_RETURN_KEY_LABEL_DONE);
        break;
    case ECORE_IMF_INPUT_PANEL_RETURN_KEY_TYPE_GO:
        snprintf(buf, BUF_LEN, ISE_RETURN_KEY_LABEL_GO);
        break;
    case ECORE_IMF_INPUT_PANEL_RETURN_KEY_TYPE_JOIN:
        snprintf(buf, BUF_LEN, ISE_RETURN_KEY_LABEL_JOIN);
        break;
    case ECORE_IMF_INPUT_PANEL_RETURN_KEY_TYPE_LOGIN:
        snprintf(buf, BUF_LEN, ISE_RETURN_KEY_LABEL_LOGIN);
        break;
    case ECORE_IMF_INPUT_PANEL_RETURN_KEY_TYPE_NEXT:
        snprintf(buf, BUF_LEN, ISE_RETURN_KEY_LABEL_NEXT);
        break;
    case ECORE_IMF_INPUT_PANEL_RETURN_KEY_TYPE_SEARCH:
        snprintf(buf, BUF_LEN, ISE_RETURN_KEY_LABEL_SEARCH);
        break;
    case ECORE_IMF_INPUT_PANEL_RETURN_KEY_TYPE_SEND:
        snprintf(buf, BUF_LEN, ISE_RETURN_KEY_LABEL_SEND);
        break;
    //case ECORE_IMF_INPUT_PANEL_RETURN_KEY_TYPE_SIGNIN:
      //  snprintf(buf, BUF_LEN, ISE_RETURN_KEY_LABEL_SIGNIN);
       // break;
    }

    if (type == ECORE_IMF_INPUT_PANEL_RETURN_KEY_TYPE_DEFAULT) {
        gSCLUI->unset_private_key("Enter");
    } else {
        static sclchar *imagelabel[SCL_BUTTON_STATE_MAX] = {
            "", "", ""
        };
        gSCLUI->set_private_key("Enter", buf, imagelabel, NULL, 0, "Enter", TRUE);
    }
}

void ise_set_return_key_disable(unsigned int disabled)
{
    gSCLUI->enable_button("Enter", !disabled);
}
