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

#ifndef _SDK_H_
#define _SDK_H_

#include "scl.h"

#define MVK_BackSpace 0xff08
#define MVK_Left 0xff51
#define MVK_Right 0xff53
#define MVK_space 0x020
#define MVK_Shift_L 0xffe1
#define MVK_Caps_Lock 0xffe5
#define MVK_Shift_Lock 0xffe6

#define KEYBD_ISE_UUID_DEFAULT		"d75857a5-4148-4745-89e2-1da7ddaf7999"
#define KEYBD_ISE_UUID_KOREAN		"d75857a5-4148-4745-89e2-1da7ddaf70a9"
#define KEYBD_ISE_UUID_SUNPINYIN	"3240fe82-585a-4f4a-96b3-0cad779c3b51"
#define KEYBD_ISE_UUID_ZHUYIN_BIG   "6137b317-cffc-4e39-80a1-eabb903ed855" // zhuyin Big
#define KEYBD_ISE_UUID_CANGJIE_3    "5da9d4ff-ccdd-45af-b1a5-7bd4ac0aeb5f" // Cangjie 3

#define UTF8_EN_STRING_ENGLISH		"English"
#define UTF8_EN_STRING_QWERTY		"QWERTY"

#define UTF8_FR_STRING_FRENCH		"Fran" "\xC3\xA7" "ais"
#define UTF8_FR_STRING_QWERTY		"Clavier Azerty"

#define UTF8_ES_STRING_SPANISH		"Espa" "\xC3\xB1" "ol"
#define UTF8_ES_STRING_QWERTY		"Teclado Qwerty"

#define UTF8_IT_STRING_ITALIAN		"Italiano"
#define UTF8_IT_STRING_QWERTY		"Tastiera Qwerty"

#define UTF8_PT_STRING_PORTUGUESE	"Portugu" "\xC3\xAA" "s"
#define UTF8_PT_STRING_QWERTY		"Teclado Qwerty"

#define UTF8_DE_STRING_GERMAN		"Deutsch"
#define UTF8_DE_STRING_QWERTY		"QWERTZ-Tastatur"

#define UTF8_KR_STRING_KOREAN		"\xED\x95\x9C\xEA\xB8\x80"
#define UTF8_KR_STRING_QWERTY		"\xEC\xBF\xBC\xED\x8B\xB0"

#define UTF8_AR_STRING_ARABIC		"\xEF\xBB\x89\xEF\xBA\xAE\xEF\xBA\x92\xEF\xBB\xB3"
#define UTF8_AR_STRING_QWERTY		"\xEF\xBB\x9D\xEF\xBB\xAE\xEF\xBA\xA3\xEF\xBA\x93 \xEF\xBB\xA2\xEF\xBB\x93\xEF\xBA\x8E\xEF\xBA\x98\xEF\xBB\xB4\xEF\xBA\xA3 Qwerty"

#define UTF8_FA_STRING_FARSI		"Farsi"
#define UTF8_FA_STRING_QWERTY		"Qwerty"

#define UTF8_UR_STRING_URDU			"Urdu"
#define UTF8_UR_STRING_QWERTY		"Qwerty"

#define UTF8_HE_STRING_HEBREW		"Hebrew"
#define UTF8_HE_STRING_QWERTY		"Qwerty"

#define UTF8_ZH_STRING_CHINESE		"\u4e2d\u6587" "(" "\u7b80\u4f53" ")"
#define UTF8_ZH_STRING_QWERTY		"Qwerty\xE9\x94\xAE\xE7\x9B\x98"

#define UTF8_RU_STRING_RUSSIAN		"\xD0\xA0\xD1\x83\xD1\x81\xD1\x81\xD0\xBA\xD0\xB8\xD0\xB9"
#define UTF8_RU_STRING_QWERTY		"\xD0\x9A\xD0\xBB\xD0\xB0\xD0\xB2\xD0\xB8\xD0\xB0\xD1\x82\xD1\x83\xD1\x80\xD0\xB0 Qwerty"

#define UTF8_TW_STRING_TAIWAN       "繁体中文(TW)"
#define UTF8_TW_STRING_QWERTY       "注音"
#define UTF8_HK_STRING_HONGKONG     "繁体中文(HK)"
#define UTF8_HK_STRING_QWERTY       "仓颉"


#define MAIN_ENTRY_XML_PATH "/usr/share/isf/ise/ise-default-tizen/720x1280/default/sdk/main_entry.xml"


typedef struct SDK_ISE_LANG_TABLE {
    /* This is the string ID of this language, used in ISE side. For example, ISE developer can use this string to select this language, by passing "Korean" to ISELanguageManager::select_language() function */
    const sclchar *language;
    /* The translated UTF8 string of this language in its own language. */
    const sclchar *language_name;

    /* The QWERTY input mode of this language. This is used for passing as parameter of SCLUI::set_input_mode(), so has to be same with the name in input_mode_configure.xml file's mode name */
    const sclchar *inputmode_QTY;
    /* The translate UTF8 string that will be displayed in the option window's language selection. */
    const sclchar *inputmode_QTY_name;

    /* The keyboard ISE's uuid, since each language might have to use different IMEngines. ise-engine-hangul for korean, ise-engine-sunpinyin for chinese,... */
    const sclchar *keyboard_ise_uuid;
    /* The language parameter of this keyboard ise's language change command */
    sclu32 language_code;
    /* The language change command that this keyboard ise uses */
    sclint language_command;
    /* The flush parameter of this keyboard ise's flush command */
    sclu32 flush_code;
    /* The flush change command that this keyboard ise uses */
    sclint flush_command;

    /* If this language is set as latin language, the language itself will be shown when URL or EMAIL layouts are requested */
    sclboolean is_latin_language;
    /* If this language accepts caps mode, try to handle AutoCapitalization option */
    sclboolean accepts_caps_mode;
};


static const SDK_ISE_LANG_TABLE g_lang_table[] = {
    {   "English",					UTF8_EN_STRING_ENGLISH,
    "ENGLISH_QTY",				UTF8_EN_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		TRUE,		TRUE },
    {   "French",					UTF8_FR_STRING_FRENCH,
    "FRENCH_QTY",				UTF8_FR_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		TRUE,		TRUE },
    {   "Spanish",					UTF8_ES_STRING_SPANISH,
    "SPANISH_QTY",				UTF8_ES_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		TRUE,		TRUE },
    {   "Italian",					UTF8_IT_STRING_ITALIAN,
    "ITALIAN_QTY",				UTF8_IT_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		TRUE,		TRUE },
    {   "Portuguese",				UTF8_PT_STRING_PORTUGUESE,
    "PORTUGUESE_QTY",			UTF8_PT_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		TRUE,		TRUE },
    {   "German",					UTF8_DE_STRING_GERMAN,
    "GERMAN_QTY",				UTF8_DE_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		TRUE,		TRUE },
    {   "Korean",					UTF8_KR_STRING_KOREAN,
    "KOREAN_QTY",				UTF8_KR_STRING_QWERTY,
    KEYBD_ISE_UUID_KOREAN,
    0,		0,		0,		0,		FALSE,		FALSE },
    {   "Arabic",					UTF8_AR_STRING_ARABIC,
    "ARABIC_QTY",				UTF8_AR_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		FALSE,		FALSE },
    {   "Farsi",					UTF8_FA_STRING_FARSI,
    "FARSI_QTY",				UTF8_FA_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		FALSE,		FALSE },
    {   "Urdu",						UTF8_UR_STRING_URDU,
    "URDU_QTY",					UTF8_UR_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		FALSE,		FALSE },
    {   "Hebrew",					UTF8_HE_STRING_HEBREW,
    "HEBREW_QTY",				UTF8_HE_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		FALSE,		FALSE },
    {   "Chinese",					UTF8_ZH_STRING_CHINESE,
    "CHINESE_QTY",				UTF8_ZH_STRING_QWERTY,
    KEYBD_ISE_UUID_SUNPINYIN,
    0,		0,		0,		0,		FALSE,		FALSE },
    {   "Russian",					UTF8_RU_STRING_RUSSIAN,
    "RUSSIAN_QTY",				UTF8_RU_STRING_QWERTY,
    KEYBD_ISE_UUID_DEFAULT,
    0,		0,		0,		0,		FALSE,		TRUE },
    // Taiwan
    {   "Taiwan",                   UTF8_TW_STRING_TAIWAN,
    "ZHUYIN_QTY",               UTF8_TW_STRING_QWERTY,
    KEYBD_ISE_UUID_ZHUYIN_BIG,
    0,      0,      0,      0,      FALSE,      FALSE },
    // Hongkong
    {   "Hongkong",                 UTF8_HK_STRING_HONGKONG,
    "CANGJIE_QTY",              UTF8_HK_STRING_QWERTY,
    KEYBD_ISE_UUID_CANGJIE_3,
    0,      0,      0,      0,      FALSE,      FALSE },
};

static const sclint g_lang_table_size = (sizeof(g_lang_table) / sizeof(SDK_ISE_LANG_TABLE));

#endif
