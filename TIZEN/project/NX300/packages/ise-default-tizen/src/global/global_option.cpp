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

#include "global.h"
#include "option.h"

using namespace scl;

/*
 * This class customizes option windows based on languages
 * So you should perform desired tasks in this class.
 */
class CGlobalOption : public ILanguageOption
{
public :
    CGlobalOption() {
        /* Provide language information only if we are builing SetupModule... */
#ifdef SETUP_MODULE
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
            language.callback = NULL;
            language.input_modes.push_back(input_mode_3X4);
            language.input_modes.push_back(input_mode_QTY);
            language.priority = LANGAUGE_PRIORITY_DEFAULT;
            language.resource_file = MAIN_ENTRY_XML_PATH;

            /* These variable should be read from stored setting values */
            language.enabled = TRUE;
            language.selected_input_mode = input_mode_QTY.name;

            //ISELanguageManager::add_language(language);
        }
#endif // SETUP_MODULE

        LanguageOptionManager::add_language_option(this);
    }
    void on_create_option_main_view(Evas_Object *genlist, Evas_Object *naviframe);
    void on_destroy_option_main_view();
};

static CGlobalOption ise_option_instance;

void CGlobalOption::on_create_option_main_view(Evas_Object *genlist, Evas_Object *naviframe)
{

}

void CGlobalOption::on_destroy_option_main_view()
{

}
