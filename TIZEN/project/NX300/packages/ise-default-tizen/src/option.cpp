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

#include <string.h>

#include <sensor.h>
#include <Elementary.h>

#include "xt9.h"
#include "option.h"
#include "languages.h"

#define OPTION_MAX_LANGUAGES 255

static void set_option_values();

enum SETTING_ITEM_ID {
    SETTING_ITEM_ID_LANGUAGE,
    SETTING_ITEM_ID_PREDICTION,

    SETTING_ITEM_ID_KEYBOARD_TYPE,
    SETTING_ITEM_ID_KEYBOARD_TYPE_QTY,
    SETTING_ITEM_ID_KEYBOARD_TYPE_3X4,

    SETTING_ITEM_ID_MAX,
};

enum LANGUAGE_VIEW_MODE {
    LANGUAGE_VIEW_MODE_LANGUAGE,
    LANGUAGE_VIEW_MODE_INPUT_MODE,
};

static ITEMDATA main_itemdata[SETTING_ITEM_ID_MAX] = { 0 };
static ITEMDATA language_itemdata[OPTION_MAX_LANGUAGES] = { 0 };

struct OPTION_ELEMENTS
{
    Evas_Object *option_window;
    Evas_Object *naviframe;
    Ecore_Event_Handler *event_handler;

    Elm_Genlist_Item_Class *itc_main_radio;
    Elm_Genlist_Item_Class *itc_main_onoff;
    Elm_Genlist_Item_Class *itc_main_subitems;
    Elm_Genlist_Item_Class *itc_main_separator;
    Elm_Genlist_Item_Class *itc_main_text_only;

    Elm_Genlist_Item_Class *itc_language_subitems;
    Elm_Genlist_Item_Class *itc_language_radio;

    Elm_Object_Item *languages_item;

    Evas_Object *rdg_keyboard_type;
    Elm_Object_Item *keyboard_type_item;

    Elm_Object_Item *language_item[OPTION_MAX_LANGUAGES];
    Evas_Object *rdg_language[OPTION_MAX_LANGUAGES];

};

static OPTION_ELEMENTS ad;
extern CONFIG_VALUES g_config_values;

static Evas_Object* create_main_window();
static Evas_Object* create_bg(Evas_Object *window);
static Evas_Object* create_option_main_view(Evas_Object *parent, Evas_Object *naviframe);
static Evas_Object* create_option_language_view(Evas_Object *naviframe);
static Evas_Object* create_naviframe(Evas_Object *ly);

//static void update_items_to_the_options_list(Evas_Object *option_list,bool indicator);
static void change_prediction_mode(void *data, Evas_Object *obj, void *event_info);

static void keyboard_type_selected(void *data, Evas_Object *obj, void *event_info);
static void input_mode_selected(void *data, Evas_Object *obj, void *event_info);
static void language_selected(void *data, Evas_Object *obj, void *event_info);

static void set_the_selected_language();

static void navi_back_cb(void *data, Evas_Object *obj, void *event_info);

static int sensor_handle = -1;
static void rotation_callback_func(unsigned int event_type, sensor_event_data_t *event, void *data)
{
    const int MAX_MANIPULATED_ANGLES = 4;
    const int manipulated_angles[MAX_MANIPULATED_ANGLES][2] = {
        {ROTATION_EVENT_0, PORTRAIT_DEGREE_0},
        {ROTATION_EVENT_90, LANDSCAPE_DEGREE_270},
        {ROTATION_EVENT_180, PORTRAIT_DEGREE_180},
        {ROTATION_EVENT_270, LANDSCAPE_DEGREE_90},
    };

    int *my_event_data = NULL;

    if (event_type != ACCELEROMETER_EVENT_ROTATION_CHECK || event == NULL) {
        return;
    }
    my_event_data = (int *)(event->event_data);

    if (my_event_data) {
        LOGD("rotation_callback_func : %d\n", *my_event_data);
        for (int loop = 0;loop < MAX_MANIPULATED_ANGLES;loop++) {
            if (*my_event_data == manipulated_angles[loop][0]) {
                elm_win_rotation_with_resize_set(ad.option_window, manipulated_angles[loop][1]);
            }
        }
    }
}

static Evas_Object*
create_main_window()
{
    Evas_Object *window = elm_win_add(NULL, "Option window", ELM_WIN_BASIC);

    const char *szProfile[] = {"mobile", ""};
    //elm_win_profiles_set(window, szProfile, 1);

#ifndef APPLY_WINDOW_MANAGER_CHANGE
    //ecore_x_icccm_name_class_set(elm_win_xwindow_get(static_cast<Evas_Object*>(window)), "Options", "ISF");
#endif

    elm_win_borderless_set(window, EINA_TRUE);
    evas_object_show(window);

    return window;
}

static Evas_Object*
create_bg(Evas_Object *window)
{
    Evas_Object *bg = NULL;

    bg = elm_bg_add(window);
    evas_object_size_hint_weight_set(bg, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    elm_win_resize_object_add(window, bg);

    evas_object_show(bg);

    return bg;
}

static char *_main_gl_text_get(void *data, Evas_Object *obj, const char *part)
{
    ITEMDATA *item_data = (ITEMDATA*)data;
    if (item_data) {
        if (!strcmp(part, "elm.text")) {
            return strdup(item_data->main_text);
        }
        if (!strcmp(part, "elm.text.1")) {
            return strdup(item_data->main_text);
        }
        if (!strcmp(part, "elm.text.2")) {
            return strdup(item_data->sub_text);
        }
    }
}

static Evas_Object *_main_gl_content_get(void *data, Evas_Object *obj, const char *part)
{
    Evas_Object *item = NULL;
    ITEMDATA *item_data = (ITEMDATA*)data;

    if (item_data) {
        if (!strcmp(part, "elm.icon")) {
            if (item_data->mode == SETTING_ITEM_ID_PREDICTION) {
                item = elm_check_add(obj);
                elm_object_style_set (item,"on&off");
                elm_check_state_set(item, g_config_values.prediction_on);
                evas_object_smart_callback_add(item, "changed", change_prediction_mode, (void*)(item_data->mode));
            } else if (item_data->mode == SETTING_ITEM_ID_KEYBOARD_TYPE_QTY) {
                item = elm_radio_add(obj);
                elm_radio_state_value_set(item, KEYPAD_MODE_QTY);
                elm_radio_group_add(item, ad.rdg_keyboard_type);
                ad.rdg_keyboard_type = item;

                evas_object_smart_callback_add(item, "changed", keyboard_type_selected, (void*)(KEYPAD_MODE_QTY));
            } else if (item_data->mode == SETTING_ITEM_ID_KEYBOARD_TYPE_3X4) {
                item = elm_radio_add(obj);
                elm_radio_state_value_set(item, KEYPAD_MODE_3X4);
                elm_radio_group_add(item, ad.rdg_keyboard_type);

                evas_object_smart_callback_add(item, "changed", keyboard_type_selected, (void*)(KEYPAD_MODE_3X4));
            }
        }
    }

    return item;
}

static void _main_gl_sel(void *data, Evas_Object *obj, void *event_info)
{
    Elm_Object_Item *item = (Elm_Object_Item*)event_info;

    int id = (int)(data);

    switch (id) {
        case SETTING_ITEM_ID_LANGUAGE: {
            create_option_language_view(ad.naviframe);
        }
        break;
        case SETTING_ITEM_ID_PREDICTION: {
            change_prediction_mode(NULL, NULL, NULL);
            elm_genlist_item_selected_set(item, EINA_FALSE);
            elm_genlist_item_update(item);
        }
        break;
        case SETTING_ITEM_ID_KEYBOARD_TYPE_QTY: {
            keyboard_type_selected((void*)KEYPAD_MODE_QTY, NULL, NULL);
            elm_radio_value_set(ad.rdg_keyboard_type, g_config_values.keypad_mode);
            strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE].sub_text, KEYPAD_QTY, ITEM_DATA_STRING_LEN - 1);
            elm_genlist_item_update(ad.keyboard_type_item);
        }
        break;
        case SETTING_ITEM_ID_KEYBOARD_TYPE_3X4: {
            keyboard_type_selected((void*)KEYPAD_MODE_3X4, NULL, NULL);
            elm_radio_value_set(ad.rdg_keyboard_type, g_config_values.keypad_mode);
            strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE].sub_text, KEYPAD_3X4, ITEM_DATA_STRING_LEN - 1);
            elm_genlist_item_update(ad.keyboard_type_item);
        }
        break;
    }
}

static void _main_gl_selected(void *data, Evas_Object *obj, void *event_info)
{
    Elm_Object_Item *item = (Elm_Object_Item*)event_info;
    ITEMDATA * item_data = (ITEMDATA*)elm_object_item_data_get(item);
    if (item_data) {
        if (item_data->main_text) {
            if (strcmp(KEYPAD, item_data->main_text) == 0) {
                elm_genlist_item_expanded_set(item, !elm_genlist_item_expanded_get(item));
            }
        }
    }
    elm_genlist_item_selected_set(item, EINA_FALSE);
}

static Eina_Bool _main_gl_state_get(void *data, Evas_Object *obj, const char *part)
{
    return EINA_FALSE;
}

static void _main_gl_del(void *data, Evas_Object *obj)
{
    return;
}

static void _main_gl_con(void *data, Evas_Object *obj, void *event_info)
{
    Elm_Object_Item *item = (Elm_Object_Item*)event_info;
    elm_genlist_item_subitems_clear(item);
}

static void _main_gl_exp(void *data, Evas_Object *obj, void *event_info)
{
    Elm_Object_Item *it = (Elm_Object_Item*)event_info;
    Evas_Object *gl =  elm_object_item_widget_get(it);

    if (it == ad.keyboard_type_item) {
        strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_QTY].main_text, KEYPAD_QTY, ITEM_DATA_STRING_LEN - 1);
        strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_QTY].sub_text, "", ITEM_DATA_STRING_LEN - 1);
        main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_QTY].mode = SETTING_ITEM_ID_KEYBOARD_TYPE_QTY;
        elm_genlist_item_append(gl, ad.itc_main_radio, &main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_QTY], it,
            ELM_GENLIST_ITEM_NONE, _main_gl_sel, (void*)(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_QTY].mode));

        strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_3X4].main_text, KEYPAD_3X4, ITEM_DATA_STRING_LEN - 1);
        strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_3X4].sub_text, "", ITEM_DATA_STRING_LEN - 1);
        main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_3X4].mode = SETTING_ITEM_ID_KEYBOARD_TYPE_3X4;
        elm_genlist_item_append(gl, ad.itc_main_radio, &main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_3X4], it,
            ELM_GENLIST_ITEM_NONE, _main_gl_sel, (void*)(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_3X4].mode));

        elm_radio_value_set(ad.rdg_keyboard_type, g_config_values.keypad_mode);
    }
}

static char *_input_mode_gl_text_get(void *data, Evas_Object *obj, const char *part)
{
    if (data) {
        for (unsigned int loop = 0;loop < OPTION_MAX_LANGUAGES && loop < ISELanguageManager::get_languages_num();loop++) {
            LANGUAGE_INFO *info = ISELanguageManager::get_language_info(loop);
            if (info) {
                for (unsigned int inner_loop = 0;inner_loop < info->input_modes.size();inner_loop++) {
                    if (info->input_modes.at(inner_loop).name.compare((const char*)data) == 0) {
                        return strdup(info->input_modes.at(inner_loop).display_name.c_str());
                    }
                }
            }
        }
    }
    return NULL;
}

static Evas_Object *_input_mode_gl_content_get(void *data, Evas_Object *obj, const char *part)
{
    Evas_Object *item = NULL;

    if (data) {
        if (strcmp(part, "elm.icon") == 0) {
            for (unsigned int loop = 0;loop < OPTION_MAX_LANGUAGES && loop < ISELanguageManager::get_languages_num();loop++) {
                LANGUAGE_INFO *info = ISELanguageManager::get_language_info(loop);
                if (info) {
                    for (unsigned int inner_loop = 0;inner_loop < info->input_modes.size();inner_loop++) {
                        if (info->input_modes.at(inner_loop).name.compare((const char*)data) == 0) {
                            item = elm_radio_add(obj);
                            elm_radio_state_value_set(item, inner_loop);
                            elm_radio_group_add(item, ad.rdg_language[loop]);
                            if (inner_loop == 0) {
                                ad.rdg_language[loop] = item;
                            }
                            evas_object_smart_callback_add(item, "changed", input_mode_selected, data);
                        }
                    }
                }
            }
        }
    }

    return item;
}

static void _input_mode_gl_sel(void *data, Evas_Object *obj, void *event_info)
{
    Elm_Object_Item *item = (Elm_Object_Item*)event_info;

    if (data) {
        for (unsigned int loop = 0;loop < OPTION_MAX_LANGUAGES && loop < ISELanguageManager::get_languages_num();loop++) {
            LANGUAGE_INFO *info = ISELanguageManager::get_language_info(loop);
            if (info) {
                for (unsigned int inner_loop = 0;inner_loop < info->input_modes.size();inner_loop++) {
                    if (info->input_modes.at(inner_loop).name.compare((const char*)data) == 0) {
                        input_mode_selected(data, NULL, NULL);
                        elm_radio_value_set(ad.rdg_language[loop], inner_loop);
                        elm_genlist_item_update(ad.language_item[loop]);
                    }
                }
            }
        }
    }
}

static Eina_Bool _input_mode_gl_state_get(void *data, Evas_Object *obj, const char *part)
{
    return EINA_FALSE;
}

static void _input_mode_gl_del(void *data, Evas_Object *obj)
{
    return;
}

static char *_language_gl_text_get(void *data, Evas_Object *obj, const char *part)
{
    ITEMDATA *item_data = (ITEMDATA*)data;
    if (item_data) {
        if (!strcmp(part, "elm.text")) {
            return strdup(item_data->main_text);
        }
        if (!strcmp(part, "elm.text.1")) {
            return strdup(item_data->main_text);
        }
        if (!strcmp(part, "elm.text.2")) {
            return strdup(item_data->sub_text);
        }
    }
}

static Evas_Object *_language_gl_content_get(void *data, Evas_Object *obj, const char *part)
{
    Evas_Object *item = NULL;
    ITEMDATA *item_data = (ITEMDATA*)data;

    if (item_data) {
        if (strcmp(part, "elm.icon") == 0) {
            LANGUAGE_INFO *info = ISELanguageManager::get_language_info(item_data->mode);
            if (info) {
                Evas_Object *ck = elm_check_add(obj);
                evas_object_propagate_events_set(ck, EINA_FALSE);
                if (info->enabled) {
                    elm_check_state_set(ck, TRUE);
                } else {
                    elm_check_state_set(ck, FALSE);
                }
                evas_object_smart_callback_add(ck, "changed", language_selected, data);
                evas_object_show(ck);
                item = ck;
            }
        }
    }

    return item;
}

static void _language_gl_sel(void *data, Evas_Object *obj, void *event_info)
{
    Elm_Object_Item *item = (Elm_Object_Item*)event_info;

    int id = (int)(data);

}

static void _language_gl_selected(void *data, Evas_Object *obj, void *event_info)
{
    Elm_Object_Item *item = (Elm_Object_Item*)event_info;
    ITEMDATA * item_data = (ITEMDATA*)elm_object_item_data_get(item);
    if (item_data) {
        if (item_data->main_text) {
            elm_genlist_item_expanded_set(item, !elm_genlist_item_expanded_get(item));
        }
    }
    elm_genlist_item_selected_set(item, EINA_FALSE);
}

static Eina_Bool _language_gl_state_get(void *data, Evas_Object *obj, const char *part)
{
    return EINA_FALSE;
}

static void _language_gl_del(void *data, Evas_Object *obj)
{
    return;
}

static void _language_gl_con(void *data, Evas_Object *obj, void *event_info)
{
    Elm_Object_Item *item = (Elm_Object_Item*)event_info;
    elm_genlist_item_subitems_clear(item);
}

static void _language_gl_exp(void *data, Evas_Object *obj, void *event_info)
{
    Elm_Object_Item *it = (Elm_Object_Item*)event_info;
    Evas_Object *gl =  elm_object_item_widget_get(it);

    for (unsigned int loop = 0;loop < OPTION_MAX_LANGUAGES && loop < ISELanguageManager::get_languages_num();loop++) {
        LANGUAGE_INFO *info = ISELanguageManager::get_language_info(loop);
        if (info && it == ad.language_item[loop]) {
            int selected = 0;
            for (unsigned int inner_loop = 0;inner_loop < info->input_modes.size();inner_loop++) {
                if (info->selected_input_mode.compare(info->input_modes.at(inner_loop).name) == 0) {
                    selected = inner_loop;
                }
                elm_genlist_item_append(gl, ad.itc_language_radio, info->input_modes.at(inner_loop).name.c_str(),
                    it, ELM_GENLIST_ITEM_NONE, _input_mode_gl_sel, info->input_modes.at(inner_loop).name.c_str());
            }
            elm_radio_value_set(ad.rdg_language[loop], selected);
        }
    }
}

static void
destroy_genlist_item_classes() {
    if (ad.itc_main_radio) {
        elm_genlist_item_class_free(ad.itc_main_radio);
        ad.itc_main_radio = NULL;
    }
    if (ad.itc_main_onoff) {
        elm_genlist_item_class_free(ad.itc_main_onoff);
        ad.itc_main_onoff = NULL;
    }
    if (ad.itc_main_subitems) {
        elm_genlist_item_class_free(ad.itc_main_subitems);
        ad.itc_main_subitems = NULL;
    }
    if (ad.itc_main_separator) {
        elm_genlist_item_class_free(ad.itc_main_separator);
        ad.itc_main_separator = NULL;
    }
    if (ad.itc_main_text_only) {
        elm_genlist_item_class_free(ad.itc_main_text_only);
        ad.itc_main_text_only = NULL;
    }
    if (ad.itc_language_subitems) {
        elm_genlist_item_class_free(ad.itc_language_subitems);
        ad.itc_language_subitems = NULL;
    }
    if (ad.itc_language_radio) {
        elm_genlist_item_class_free(ad.itc_language_radio);
        ad.itc_language_radio = NULL;
    }
}

static void
create_genlist_item_classes() {
    ad.itc_main_radio = elm_genlist_item_class_new();
    if (ad.itc_main_radio) {
        ad.itc_main_radio->item_style = "dialogue/1text.1icon/expandable2";
        ad.itc_main_radio->func.text_get = _main_gl_text_get;
        ad.itc_main_radio->func.content_get = _main_gl_content_get;
        ad.itc_main_radio->func.state_get = _main_gl_state_get;
        ad.itc_main_radio->func.del = _main_gl_del;
    }

    ad.itc_main_onoff = elm_genlist_item_class_new();
    if (ad.itc_main_onoff) {
        ad.itc_main_onoff->item_style = "dialogue/1text.1icon";
        ad.itc_main_onoff->func.text_get = _main_gl_text_get;
        ad.itc_main_onoff->func.content_get = _main_gl_content_get;
        ad.itc_main_onoff->func.state_get = _main_gl_state_get;
        ad.itc_main_onoff->func.del = _main_gl_del;
    }

    ad.itc_main_subitems = elm_genlist_item_class_new();
    if (ad.itc_main_subitems) {
        ad.itc_main_subitems->item_style = "dialogue/2text.3/expandable";
        ad.itc_main_subitems->func.text_get = _main_gl_text_get;
        ad.itc_main_subitems->func.content_get = NULL;
        ad.itc_main_subitems->func.state_get = _main_gl_state_get;
        ad.itc_main_subitems->func.del = _main_gl_del;
    }

    ad.itc_main_separator = elm_genlist_item_class_new();
    if (ad.itc_main_separator) {
        ad.itc_main_separator->item_style = "dialogue/separator/21/with_line";
        ad.itc_main_separator->func.text_get = NULL;
        ad.itc_main_separator->func.content_get = NULL;
        ad.itc_main_separator->func.state_get = NULL;
        ad.itc_main_separator->func.del = NULL;
    }

    ad.itc_main_text_only = elm_genlist_item_class_new();
    if (ad.itc_main_text_only) {
        ad.itc_main_text_only->item_style = "dialogue/2text.3";
        ad.itc_main_text_only->func.text_get = _main_gl_text_get;
        ad.itc_main_text_only->func.content_get = _main_gl_content_get;
        ad.itc_main_text_only->func.state_get = _main_gl_state_get;
        ad.itc_main_text_only->func.del = _main_gl_del;
    }

    ad.itc_language_subitems = elm_genlist_item_class_new();
    if (ad.itc_language_subitems) {
        ad.itc_language_subitems->item_style = "dialogue/2text.1icon/expandable";
        ad.itc_language_subitems->func.text_get = _language_gl_text_get;
        ad.itc_language_subitems->func.content_get = _language_gl_content_get;
        ad.itc_language_subitems->func.state_get = _language_gl_state_get;
        ad.itc_language_subitems->func.del = _language_gl_del;
    }

    ad.itc_language_radio = elm_genlist_item_class_new();
    if (ad.itc_language_radio) {
        ad.itc_language_radio->item_style = "dialogue/1text.1icon/expandable2";
        ad.itc_language_radio->func.text_get = _input_mode_gl_text_get;
        ad.itc_language_radio->func.content_get = _input_mode_gl_content_get;
        ad.itc_language_radio->func.state_get = _input_mode_gl_state_get;
        ad.itc_language_radio->func.del = _input_mode_gl_del;
    }
}

static std::string compose_selected_languages_string()
{
    const int NUM_DISPLAY_LANGUAGE = 2;

    const int TEMP_STRING_LEN = 255;
    char szTemp[TEMP_STRING_LEN];

    std::string languages;
    int num_languages = 0;

    for (scluint loop = 0;loop < ISELanguageManager::get_languages_num();loop++) {
        LANGUAGE_INFO *info = ISELanguageManager::get_language_info(loop);
        if (info) {
            if (info->enabled) {
                num_languages++;
                if (num_languages <= NUM_DISPLAY_LANGUAGE) {
                    if (num_languages > 1) {
                        languages += ", ";
                    }
                    languages += info->display_name;
                }
            }
        }
    }
    if (num_languages > NUM_DISPLAY_LANGUAGE) {
        snprintf(szTemp, TEMP_STRING_LEN, "%d (%s, ...)", num_languages, languages.c_str());
    } else {
        snprintf(szTemp, TEMP_STRING_LEN, "%d (%s)", num_languages, languages.c_str());
    }

    return std::string(szTemp);
}

static Evas_Object* create_option_main_view(Evas_Object *parent, Evas_Object *naviframe)
{
    create_genlist_item_classes();

    Evas_Object *genlist = elm_genlist_add(naviframe);
    elm_object_style_set(genlist, "dialogue");

    Elm_Object_Item *separator = elm_genlist_item_append(genlist, ad.itc_main_separator, NULL, NULL,
        ELM_GENLIST_ITEM_NONE, NULL, NULL);
    elm_genlist_item_select_mode_set(separator, ELM_OBJECT_SELECT_MODE_DISPLAY_ONLY);

    if (ISELanguageManager::get_languages_num() > 1) {
        std::string languages = compose_selected_languages_string();

        strncpy(main_itemdata[SETTING_ITEM_ID_LANGUAGE].main_text, LANGUAGE, ITEM_DATA_STRING_LEN - 1);
        strncpy(main_itemdata[SETTING_ITEM_ID_LANGUAGE].sub_text, languages.c_str(), ITEM_DATA_STRING_LEN - 1);
        main_itemdata[SETTING_ITEM_ID_LANGUAGE].mode = SETTING_ITEM_ID_LANGUAGE;
        ad.languages_item = elm_genlist_item_append(genlist, ad.itc_main_text_only, &main_itemdata[SETTING_ITEM_ID_LANGUAGE],
            NULL, ELM_GENLIST_ITEM_NONE, _main_gl_sel, (void*)(main_itemdata[SETTING_ITEM_ID_LANGUAGE].mode));
    }

    /* Prediction item */
    strncpy(main_itemdata[SETTING_ITEM_ID_PREDICTION].main_text, PREDICTION, ITEM_DATA_STRING_LEN - 1);
    strncpy(main_itemdata[SETTING_ITEM_ID_PREDICTION].sub_text, "", ITEM_DATA_STRING_LEN - 1);
    main_itemdata[SETTING_ITEM_ID_PREDICTION].mode = SETTING_ITEM_ID_PREDICTION;
    elm_genlist_item_append(genlist, ad.itc_main_onoff, &main_itemdata[SETTING_ITEM_ID_PREDICTION], NULL,
        ELM_GENLIST_ITEM_NONE, _main_gl_sel, (void*)(main_itemdata[SETTING_ITEM_ID_PREDICTION].mode));

    /* Keyboard type item */
    strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE].main_text, KEYPAD, ITEM_DATA_STRING_LEN - 1);
    switch (g_config_values.keypad_mode) {
        case KEYPAD_MODE_QTY:
            strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_QTY].sub_text, KEYPAD_QTY, ITEM_DATA_STRING_LEN - 1);
            break;
        case KEYPAD_MODE_3X4:
            strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE_3X4].sub_text, KEYPAD_3X4, ITEM_DATA_STRING_LEN - 1);
            break;
    }
    main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE].mode = SETTING_ITEM_ID_KEYBOARD_TYPE;
    ad.keyboard_type_item = elm_genlist_item_append(genlist, ad.itc_main_subitems,
        &main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE], NULL, ELM_GENLIST_ITEM_TREE,
        _main_gl_sel, (void*)(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE].mode));

    evas_object_smart_callback_add(genlist, "selected", _main_gl_selected, genlist);
    evas_object_smart_callback_add(genlist, "expanded", _main_gl_exp, genlist);
    evas_object_smart_callback_add(genlist, "contracted", _main_gl_con, genlist);

    return genlist;
}

static Evas_Object* create_option_language_view(Evas_Object *naviframe)
{
    Evas_Object *genlist = elm_genlist_add(naviframe);
    elm_object_style_set(genlist, "dialogue");

    Elm_Object_Item *separator = elm_genlist_item_append(genlist, ad.itc_main_separator, NULL, NULL,
        ELM_GENLIST_ITEM_NONE, NULL, NULL);
    elm_genlist_item_select_mode_set(separator, ELM_OBJECT_SELECT_MODE_DISPLAY_ONLY);

    for (unsigned int loop = 0; loop < OPTION_MAX_LANGUAGES && loop < ISELanguageManager::get_languages_num(); loop++)
    {
        LANGUAGE_INFO *info = ISELanguageManager::get_language_info(loop);
        if (info) {
            strncpy(language_itemdata[loop].main_text, info->display_name.c_str(), ITEM_DATA_STRING_LEN - 1);
            strncpy(language_itemdata[loop].sub_text, "", ITEM_DATA_STRING_LEN - 1);

            for (unsigned int inner_loop = 0;inner_loop < info->input_modes.size();inner_loop++) {
                if (info->selected_input_mode.compare(info->input_modes.at(inner_loop).name) == 0) {
                    strncpy(language_itemdata[loop].sub_text,
                        info->input_modes.at(inner_loop).display_name.c_str(), ITEM_DATA_STRING_LEN - 1);
                }
            }
            language_itemdata[loop].mode = loop;
            ad.language_item[loop] = elm_genlist_item_append(genlist, ad.itc_language_subitems, &language_itemdata[loop], NULL,
                ELM_GENLIST_ITEM_TREE, _language_gl_sel, (void*)(language_itemdata[loop].mode));
        } else {
            ad.language_item[loop] = NULL;
        }
    }

    evas_object_show(genlist);

    evas_object_smart_callback_add(genlist, "selected", _language_gl_selected, genlist);
    evas_object_smart_callback_add(genlist, "expanded", _language_gl_exp, genlist);
    evas_object_smart_callback_add(genlist, "contracted", _language_gl_con, genlist);

    Elm_Object_Item *navi_it = elm_naviframe_item_push(ad.naviframe, LANGUAGE, NULL, NULL, genlist,NULL);
    Evas_Object *back_btn = elm_object_item_part_content_get(navi_it, "elm.swallow.prev_btn");
    //evas_object_smart_callback_add(back_btn, "clicked", _lang_set_cb, NULL);
    evas_object_data_set(genlist, "back_button", back_btn);
}

void
close_option_window()
{
    g_config_values.enabled_languages.clear();
    for (unsigned int loop = 0;loop < OPTION_MAX_LANGUAGES && loop < ISELanguageManager::get_languages_num();loop++) {
        LANGUAGE_INFO *info = ISELanguageManager::get_language_info(loop);
        if (info) {
            if (info->enabled) {
                g_config_values.enabled_languages.push_back(info->name);
            }
        }
    }

    write_ise_config_values();

    if (ad.option_window)
    {
        evas_object_del(ad.option_window);
        ad.option_window = NULL;
    }

    if (ad.event_handler) {
        ecore_event_handler_del(ad.event_handler);
        ad.event_handler = NULL;
    }

    if (sensor_handle >= 0) {
        sf_unregister_event(sensor_handle, ACCELEROMETER_EVENT_ROTATION_CHECK);
        if (sensor_handle < 0) {
            LOGD("t sensor_unregister_cb fail\n");
        }
        sf_stop(sensor_handle);
        sf_disconnect(sensor_handle);
        sensor_handle = -1;
    }
    destroy_genlist_item_classes();
}

static void
change_prediction_mode(void *data, Evas_Object *obj, void *event_info)
{
    g_config_values.prediction_on = !(g_config_values.prediction_on);
}

static void keyboard_type_selected(void *data, Evas_Object *obj, void *event_info)
{
    g_config_values.keypad_mode = (KEYPAD_MODE)((int)(data));

    if (ad.rdg_keyboard_type) {
        elm_radio_value_set(ad.rdg_keyboard_type, g_config_values.keypad_mode);
    }
}

static void input_mode_selected(void *data, Evas_Object *obj, void *event_info)
{
    if (data) {
        for (unsigned int loop = 0;loop < OPTION_MAX_LANGUAGES && loop < ISELanguageManager::get_languages_num();loop++) {
            LANGUAGE_INFO *info = ISELanguageManager::get_language_info(loop);
            if (info) {
                for (unsigned int inner_loop = 0;inner_loop < info->input_modes.size();inner_loop++) {
                    if (info->input_modes.at(inner_loop).name.compare((const char*)data) == 0) {
                        info->selected_input_mode = (const char*)data;

                        strncpy(language_itemdata[loop].sub_text,
                            info->input_modes.at(inner_loop).display_name.c_str(), ITEM_DATA_STRING_LEN - 1);
                    }
                }
            }
        }
    }

    std::string languages = compose_selected_languages_string();
    strncpy(main_itemdata[SETTING_ITEM_ID_LANGUAGE].sub_text, languages.c_str(), ITEM_DATA_STRING_LEN - 1);
}

static void language_selected(void *data, Evas_Object *obj, void *event_info)
{
    ITEMDATA *item_data = (ITEMDATA*)data;
    if (item_data) {
        LANGUAGE_INFO *info = ISELanguageManager::get_language_info(item_data->mode);
        if (info) {
            info->enabled = elm_check_state_get(obj);
        }
    }

    std::string languages = compose_selected_languages_string();
    strncpy(main_itemdata[SETTING_ITEM_ID_LANGUAGE].sub_text, languages.c_str(), ITEM_DATA_STRING_LEN - 1);
}

static Eina_Bool focus_out_cb(void *data, int type, void *event)
{
    close_option_window();
    return ECORE_CALLBACK_CANCEL;
}

static void
navi_back_cb(void *data, Evas_Object *obj, void *event_info)
{
    close_option_window();
}

void set_option_values()
{
    switch (g_config_values.keypad_mode) {
        case KEYPAD_MODE_QTY:
            strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE].sub_text, KEYPAD_QTY, ITEM_DATA_STRING_LEN - 1);
            break;
        case KEYPAD_MODE_3X4:
            strncpy(main_itemdata[SETTING_ITEM_ID_KEYBOARD_TYPE].sub_text, KEYPAD_3X4, ITEM_DATA_STRING_LEN - 1);
            break;
    }
}

void
open_option_window(Evas_Object *parent, sclint degree)
{
    /* FIXME : The resolution below for recusively calling ISE inside option window need to be handled differently */
    ///* Do not open option window if our ISE was called by option window itself (XT9 dictionary) */
    //Ecore_X_Window xAppWindow = get_isf_active_window();
    //if (ad.option_window && elm_win_xwindow_get(ad.option_window) == xAppWindow) return;

    sensor_handle = sf_connect(ACCELEROMETER_SENSOR);
    if (sensor_handle < 0) {
        LOGD("sensor attach fail\n");

    }
    int state = sf_register_event(sensor_handle, ACCELEROMETER_EVENT_ROTATION_CHECK, NULL , rotation_callback_func, NULL);
    if (state < 0) {
        LOGD("sensor_register_cb fail\n");
    }

    state = sf_start(sensor_handle, 0);
    if (state < 0) {
        LOGD("SLP_sensor_start fail\n");
    }

    read_ise_config_values();

    /* To make sure there is no temporary language in the enabled language list */
    ISELanguageManager::set_enabled_languages(g_config_values.enabled_languages, TRUE);

    set_option_values();

    if (ad.option_window)
    {
        elm_win_raise(ad.option_window);
    }
    else
    {
        memset(&ad, 0x0, sizeof(OPTION_ELEMENTS));

        /* create option window */
        Evas_Object *window = create_main_window();

        elm_win_rotation_with_resize_set(window, degree);

        Evas_Object *bg = elm_bg_add(window);
        evas_object_size_hint_weight_set(bg, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
        elm_win_resize_object_add(window, bg);
        evas_object_show(bg);

        Evas_Object *layout = elm_layout_add(window);
        elm_layout_theme_set (layout, "layout", "application", "default");
        evas_object_size_hint_weight_set(layout, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
        elm_win_resize_object_add(window, layout);
        evas_object_show(layout);

        Evas_Object *naviframe = elm_naviframe_add(layout);
        evas_object_show(naviframe);
        elm_object_part_content_set(layout, "elm.swallow.content", naviframe);

        Evas_Object *list = create_option_main_view(layout, naviframe);

        /* add a back buttonn to naviframe */
        Evas_Object *back_btn = elm_button_add(naviframe);
        elm_object_style_set(back_btn, "naviframe/end_btn/default");
        evas_object_smart_callback_add (back_btn, "clicked", navi_back_cb, NULL);
        elm_naviframe_item_push(naviframe, OPTIONS, back_btn, NULL, list, NULL);

        /* FIXME : Do we nned to set transient_for to the application window? */
        //set_transient_for_app_window(window);
        if (window) elm_win_raise (window);

        ad.option_window = window;
        ad.naviframe = naviframe;

       // ad.event_handler = ecore_event_handler_add(ECORE_X_EVENT_WINDOW_FOCUS_OUT, focus_out_cb, NULL);

    }
}
