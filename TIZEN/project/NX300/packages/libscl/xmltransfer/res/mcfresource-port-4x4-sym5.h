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

#ifdef KEY_CONFIGURE_PHASE
{
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, CUSTOMID_ENTER, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_10, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_10, FB_VIBE_STYLE_01},
    /*1/4 label*/ {USED, NOT_USED, BUTTON_TYPE_UIITEM, KEY_TYPE_SYMBOL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_12, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, FALSE, FALSE, TRUE, {NOT_USED,}, FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {NOT_USED,},
}
#endif

#ifdef KEY_PROPERTIES_PHASE
{
    /* fValid, labelCnt, label, labelPropId, imgPath, keyValueCnt, keyValue, keyEvent, longKeyValue, longKeyEvent, userLabel,  userKeyValue,  userKeyEvent, */
    {
        USED, /* 1x1 */
        1,
        _Label_ {{"\xc2\xbf"},{"\xc2\xbf"},{"\xc2\xbf"}},
        LABEL_PROPERTIES_4X4_NUM_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xc2\xbf"},{"\xc2\xbf"},{"\xc2\xbf"}},
        _KeyEvt_ {{MVK_equal},{MVK_equal},{MVK_equal}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 1x2 */
        2,
        _Label_ {{"\xc2\xa1"},{"\xc2\xa1"},{"\xc2\xa1"}},
        LABEL_PROPERTIES_4X4_NUM_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xc2\xa1"},{"\xc2\xa1"},{"\xc2\xa1"}},
        _KeyEvt_ {{MVK_less},{MVK_less},{MVK_less}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 1x3 */
        2,
        _Label_ {{"\xc2\xa4"},{"\xc2\xa4"},{"\xc2\xa4"}},
        LABEL_PROPERTIES_4X4_NUM_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xc2\xa4"},{"\xc2\xa4"},{"\xc2\xa4"}},
        _KeyEvt_ {{MVK_greater},{MVK_greater},{MVK_greater}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 1x4 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_SIDE_BUTTON_TYPE,
        _LabelImg_{{"textinput_3x4_icon_clear2.png","textinput_3x4_icon_clear2.png"}, {"textinput_3x4_icon_clear2.png","textinput_3x4_icon_clear2.png"}, {"textinput_3x4_icon_clear2.png","textinput_3x4_icon_clear2.png"}},
        _BGImg_{{"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{MVK_BackSpace},{MVK_BackSpace},{MVK_BackSpace}},
        "",
        0,
        TRUE,
    },
    {
        USED, /* 2x1 */
        2,
        _Label_ {{"\xc2\xa2"},{"\xc2\xa2"},{"\xc2\xa2"}},
        LABEL_PROPERTIES_4X4_NUM_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xc2\xa2"},{"\xc2\xa2"},{"\xc2\xa2"}},
        _KeyEvt_ {{MVK_EuroSign},{MVK_EuroSign},{MVK_EuroSign}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 2x2 */
        2,
        _Label_ {{"\xc2\xab"},{"\xc2\xab"},{"\xc2\xab"}},
        LABEL_PROPERTIES_4X4_NUM_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xc2\xab"},{"\xc2\xab"},{"\xc2\xab"}},
        _KeyEvt_ {{MVK_sterling},{MVK_sterling},{MVK_sterling}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 2x3 */
        2,
        _Label_{{"\xc2\xbb"},{"\xc2\xbb"},{"\xc2\xbb"}},
        LABEL_PROPERTIES_4X4_NUM_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xc2\xbb"},{"\xc2\xbb"},{"\xc2\xbb"}},
        _KeyEvt_ {{MVK_percent},{MVK_percent},{MVK_percent}},
        "",
        0,
        FALSE,
    },

    {
        USED, /* 2x4 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_SIDE_BUTTON_TYPE,
        _LabelImg_{{"textinput_3x4_icon_enter.png","textinput_3x4_icon_enter.png"}, {"textinput_3x4_icon_enter.png","textinput_3x4_icon_enter.png"}, {"textinput_3x4_icon_enter.png","textinput_3x4_icon_enter.png"}},
        _BGImg_{{"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{MVK_Return},{MVK_Return},{MVK_Return}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 3x1 */
        2,
        _Label_ {{"\xc2\xae"},{"\xc2\xae"},{"\xc2\xae"}},
        LABEL_PROPERTIES_4X4_NUM_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xc2\xae"},{"\xc2\xae"},{"\xc2\xae"}},
        _KeyEvt_ {{MVK_bar},{MVK_bar},{MVK_bar}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 3x2 */
        2,
        _Label_ {{"\xc2\xa9"},{"\xc2\xa9"},{"\xc2\xa9"}},
        LABEL_PROPERTIES_4X4_NUM_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xc2\xa9"},{"\xc2\xa9"},{"\xc2\xa9"}},
        _KeyEvt_ {{MVK_section},{MVK_section},{MVK_section}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 3x3 */
        2,
        _Label_ {{"\xc2\xb0"},{"\xc2\xb0"},{"\xc2\xb0"}},
        LABEL_PROPERTIES_4X4_NUM_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xc2\xb0"},{"\xc2\xb0"},{"\xc2\xb0"}},
        _KeyEvt_ {{MVK_yen},{MVK_yen},{MVK_yen}},
        "",
        0,
        FALSE,
    },

    {
        USED, /* 3x4 */
        1,
        _Label_{{"abc"},{"abc"},{"abc"}},
        LABEL_PROPERTIES_4X4_SIDE_BUTTON_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_ {{UD_MVK_ABC},{UD_MVK_ABC},{UD_MVK_ABC}},
        "",//"Keypad",
        0,///UD_MVK_KEYPAD,
        FALSE,
    },

    {
        USED, /* 4x1 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"04_textinput_symbol_arrow_left.png","04_textinput_symbol_arrow_left.png"}, {"04_textinput_symbol_arrow_left.png","04_textinput_symbol_arrow_left.png"}, {"04_textinput_symbol_arrow_left.png","04_textinput_symbol_arrow_left.png"}},
        _BGImg_{{"textinput_button_symbol_left.png","textinput_button_symbol_left_press.png"}, {"textinput_button_symbol_left.png","textinput_button_symbol_left_press.png"}, {"textinput_button_symbol_left.png","textinput_button_symbol_left_press.png"}},
        1,
        _KeyVal_ {{"PREVSYM"},{"PREVSYM"},{"PREVSYM"}},
        _KeyEvt_{{UD_MVK_PREVSYM},{UD_MVK_PREVSYM},{UD_MVK_PREVSYM}},
        "",
        0,
        FALSE,
    }, {
        USED, /* 4x2 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"04_textinput_symbol_arrow_right.png","04_textinput_symbol_arrow_right.png"}, {"04_textinput_symbol_arrow_right.png","04_textinput_symbol_arrow_right.png"}, {"04_textinput_symbol_arrow_right.png","04_textinput_symbol_arrow_right.png"}},
        _BGImg_{{"textinput_button_symbol_right.png","textinput_button_symbol_right_press.png"}, {"textinput_button_symbol_right.png","textinput_button_symbol_right_press.png"}, {"textinput_button_symbol_right.png","textinput_button_symbol_right_press.png"}},
        1,
        _KeyVal_ {{"NEXTSYM"},{"NEXTSYM"},{"NEXTSYM"}},
        _KeyEvt_{{UD_MVK_NEXTSYM},{UD_MVK_NEXTSYM},{UD_MVK_NEXTSYM}},
        "",
        0,
        FALSE,
    },{
        USED,
        1,
        _Label_{{"5    5"},{"5    5"},{"5    5"}},
        LABEL_PROPERTIES_4X4_SYM_PAGELABEL,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_{{NULL},{NULL},{NULL}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{0},{0},{0}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 4x3 */
        3,
        //_Label_{{"","\xe2\x86\x90","\xe2\x86\x92"},{"","\xe2\x86\x90","\xe2\x86\x92"},{"","\xe2\x86\x90","\xe2\x86\x92"}},
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_QTY_SPACE_KEY_TYPE,
        _LabelImg_ {{"textinput_icon_space.png","textinput_icon_space_press.png"}, {"textinput_icon_space.png","textinput_icon_space_press.png"}, {"textinput_icon_space.png","textinput_icon_space_press.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{MVK_space},{MVK_space},{MVK_space}},
        "",
        0,
        FALSE,
    }, {
        USED, /* 4x4 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_SIDE_BUTTON_TYPE,
        _LabelImg_{{"textinput_3x4_icon_k_eng_k.png","textinput_3x4_icon_k_eng_k.png","textinput_3x4_icon_k_eng_k.png"}, {"textinput_3x4_icon_k_eng_k.png","textinput_3x4_icon_k_eng_k.png","textinput_3x4_icon_k_eng_k.png"}, {"textinput_3x4_icon_k_eng_k.png","textinput_3x4_icon_k_eng_k.png","textinput_3x4_icon_k_eng_k.png"}},
        _BGImg_{{"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_ {{UD_MVK_LANGCONV},{UD_MVK_LANGCONV},{UD_MVK_LANGCONV}},
        "UD_MVK_LANGUAGE",
        UD_MVK_LANGUAGE,
        FALSE,
    },

    {NOT_USED,},
}
#endif



