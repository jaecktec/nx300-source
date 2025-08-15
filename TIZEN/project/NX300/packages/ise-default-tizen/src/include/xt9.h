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

#ifndef __ISE_XT9SETTING_H__
#define __ISE_XT9SETTING_H__


/**
*@brief XT9 context
*/
typedef struct _XT9Context {
    int xt9KeypadMode;
    int xt9InputMode;
    int xt9ShiftMode;
    int xt9OnOff;
    int xt9CompletionMode;
    int xt9Language;
    int xt9SingleCommit;
}XT9Context;

static const int XT9_CMD_KEYPAD    = 0x10; /* 16 */
static const int XT9_CMD_LANGUAGE  = 0x20;  /* 32 */
static const int XT9_CMD_SHIFTMODE = 0x30; /* 48 */
static const int XT9_CMD_STATE   = 0x40;  /* 64 */
static const int XT9_CMD_INPUTMODE = 0x50; /* 80 */
static const int XT9_CMD_COMPLETION  = 0x60; /* 96 */
static const int XT9_CMD_SINGLECOMMIT = 0x70; /* 112 */
#ifdef SUPPORTS_TRACE_INPUT
static const int XT9_CMD_TRACE_DONE = 0x80; /* 128 */
static const int XT9_CMD_ROTATE_DONE = 0x90; /* 144 */
#endif
static const int XT9_CMD_FLUSH = 0x90; /* 144 */   /// needs to be changed as same value is used for XT9_CMD_ROTATE_DONE

static const int XT9_CMD_AUTOPOPUP = 0xF0;
#ifdef SUPPORTS_TRACE_INPUT
typedef struct _Trace_Points {
    mcfu32 x, y;
}Trace_Points;
#endif


typedef enum _XT9KEYPADMODE {
    XT9_KEYPAD_QWRTY_REGIONAL, /* Regional Qwerty */
    XT9_KEYPAD_QWERTY, /* Descrite Qwerty */
    XT9_KEYPAD_3X4, /* 3x4 keypad */
    XT9_KEYPAD_5X4, /* 5x4 keypad */
    MAX_XT9_KEYPAD
}XT9KEYPADMODE;

typedef enum _XT9INPUTMODE {
    XT9_INPUTMODE_AMBIGUOUS,
    XT9_INPUTMODE_MULTITAB,
    MAX_XT9_INPUTMODE
}XT9INPUTMODE;

typedef enum _XT9SHIFTMODE {
    XT9_SHIFTMODE_OFF,
    XT9_SHIFTMODE_ON,
    XT9_SHIFTMODE_LOCK,
    MAX_XT9_SHIFTMODE
}XT9SHIFTMODE;

/**@brief XT9 Keyboard database options */
typedef enum _XT9CompletionMode {
    XT9_COMPLETION_MULTITAB_LOWERCASE_STRING, /* abc */
    XT9_COMPLETION_MULTITAB_CAMELCASE_STRING, /* Abc */
    XT9_COMPLETION_MULTITAB_UPPERCASE_STRING, /* ABC */
    XT9_COMPLETION_AMBIGUOUS_LOWERCASE_STRING, /* abc */
    XT9_COMPLETION_AMBIGUOUS_CAMELCASE_STRING, /* Abc */
    XT9_COMPLETION_AMBIGUOUS_UPPERCASE_STRING, /* ABC */
    XT9_COMPLETION_NUMERIC_STRING,
    XT9_COMPLETION_3x4_STRING,
    XT9_COMPLETION_5x4_STRING,
    XT9_COMPLETION_QWERTY_STRING,
    XT9_COMPLETION_HWR_STRING,
    MAX_XT9_COMPLETION
}XT9CompletionMode;

typedef enum _XT9LDBLanguage {
    XT9_LANGUAGE_ENGLISH = 0,
    XT9_LANGUAGE_FRENCH,
    XT9_LANGUAGE_SPANISH,
    XT9_LANGUAGE_DUTCH,
    XT9_LANGUAGE_GERMAN,
    XT9_LANGUAGE_GREEK,
    XT9_LANGUAGE_ITALIAN,
    XT9_LANGUAGE_PORTUGUESE,
    XT9_LANGUAGE_TURKISH,
    XT9_LANGUAGE_ARABIC,
    XT9_LANGUAGE_RUSSIAN,
    XT9_LANGUAGE_AFRIKAANS,
    //XT9_LANGUAGE_ALBANIAN,
    XT9_LANGUAGE_ASSAMESE,
    XT9_LANGUAGE_AZERBAIJANI,
    XT9_LANGUAGE_BASQUE,
    XT9_LANGUAGE_BENGALI,
    XT9_LANGUAGE_BULGARIAN,
    XT9_LANGUAGE_CATALAN,
    XT9_LANGUAGE_CZECH,
    XT9_LANGUAGE_DANISH,
    XT9_LANGUAGE_ESTONIAN,
    XT9_LANGUAGE_FINNISH,
    XT9_LANGUAGE_GALICIAN,
    XT9_LANGUAGE_GEORGIAN,
    XT9_LANGUAGE_GUJARATI,
    XT9_LANGUAGE_HAUSA,
    XT9_LANGUAGE_HEBREW,
    XT9_LANGUAGE_HINDI,
    XT9_LANGUAGE_HUNGARIAN,
    XT9_LANGUAGE_ICELANDIC,
    XT9_LANGUAGE_IRISH,
    XT9_LANGUAGE_KANNADA,
    XT9_LANGUAGE_KAZAKH,
    XT9_LANGUAGE_LATVIAN,
    XT9_LANGUAGE_LITHUANIAN,
    XT9_LANGUAGE_MACEDONIAN,
    XT9_LANGUAGE_MALAYALAM,
    XT9_LANGUAGE_MALAY,
    XT9_LANGUAGE_MARATHI,
    XT9_LANGUAGE_MONGOLIAN,
    XT9_LANGUAGE_NEPALI,
    XT9_LANGUAGE_NORWEGIAN,
    XT9_LANGUAGE_POLISH,
    XT9_LANGUAGE_PUNJABI,
    XT9_LANGUAGE_ROMANIAN,
    XT9_LANGUAGE_SERBIAN,
    XT9_LANGUAGE_SINHALA,
    XT9_LANGUAGE_SLOVAK,
    XT9_LANGUAGE_SLOVENIAN,
    XT9_LANGUAGE_SWEDISH,
    XT9_LANGUAGE_TAMIL,
    XT9_LANGUAGE_TELUGU,
    XT9_LANGUAGE_THAI,
    XT9_LANGUAGE_UKRAINIAN,
    XT9_LANGUAGE_URDU,
    XT9_LANGUAGE_UZBEK,
    XT9_LANGUAGE_VIETNAMESE,
    XT9_LANGUAGE_WELSH,
    XT9_LANGUAGE_XHOSA,
    XT9_LANGUAGE_YORUBA,
    XT9_LANGUAGE_ZULU,
    MAX_XT9_LANGUAGE
}XT9LDBLanguage;

typedef enum _XT9ONOFF {
    XT9_OFF = 0,
    XT9_ON,
    MAX_XT9_ONOFF
}XT9ONOFF;

typedef enum _XT9Autopopup {
    XT9_AUTOPOPUP_OFF = 0,
    XT9_AUTOPOPUP_ON,
    MAX_XT9_AUTOPOPUP
}XT9Autopopup;

typedef enum _XT9SingleCommitONOFF {
    XT9_SINGLE_COMMIT_OFF = 0,
    XT9_SINGLE_COMMIT_ON,
    MAX_XT9_SINGLE_COMMIT_ONOFF
}XT9SingleCommitONOFF;

void
xt9_change_engine(const char *uuid);

void
xt9_send_flush (void);

void
xt9_reset();

void
xt9_change_completion_option(int kdbMode);

void
xt9_change_ldb_option(int ldbLanguage);

void
xt9_change_onoff(bool fEnable);

void
xt9_change_autopopup(bool fAutopopup);

void
xt9_change_inputmode(int inputMode);

void
xt9_set_shiftmode(int shiftMode);

void
xt9_change_shiftmode(int shiftMode);

void
xt9_change_keypad(int keypad);

void
xt9_set_single_commit(int single);

XT9Context
xt9_get_context();

#ifdef SUPPORTS_TRACE_INPUT
void
xt9_send_trace_data(int cmd, Trace_Points pPoints1[], int number_of_points);

/*void
xt9_change_rotate_mode(uint32 rotateMode);*/
#endif

void
xt9_mode_syncronize();

#endif
