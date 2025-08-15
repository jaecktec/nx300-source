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

#include "korean.h"
#include "option.h"

using namespace scl;

/*
 * This class customizes option windows based on languages
 * So you should perform desired tasks in this class.
 */
class CKoreanOption : public ILanguageOption
{
public :
    CKoreanOption() {
        /* Provide language information only if we are builing SetupModule... */
#ifdef SETUP_MODULE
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
        language.callback = NULL;
        language.input_modes.push_back(input_mode_moa);
        language.input_modes.push_back(input_mode_cji);
        language.input_modes.push_back(input_mode_qty);
        language.priority = LANGUAGE_PRIORITY_SPECIALIZED;
        language.resource_file = MAIN_ENTRY_XML_PATH_KOREAN;

        /* These variable should be read from stored setting values */
        language.enabled = TRUE;
        language.selected_input_mode = MODE_STRING_MOAKEY;

        //ISELanguageManager::add_language(language);
#endif // SETUP_MODULE

        LanguageOptionManager::add_language_option(this);
    }
    void on_create_option_main_view(Evas_Object *genlist, Evas_Object *naviframe);
    void on_destroy_option_main_view();
};

static CKoreanOption ise_option_instance;

void CKoreanOption::on_create_option_main_view(Evas_Object *genlist, Evas_Object *naviframe)
{

}

void CKoreanOption::on_destroy_option_main_view()
{

}
