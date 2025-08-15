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

/* fValid, customID, buttonType, keyType, popupType, fUsePreviewZoom, fChangable, fEnable, popupNum, soundStyle, vibeStyle*/
#ifdef KEY_CONFIGURE_PHASE
{
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, CUSTOMID_ENTER, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    /* needs to be changed T9 off and 0 */
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_14, FB_VIBE_STYLE_09},
    /* Needs to be changed browser symbol*/
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, FALSE, FALSE, TRUE, {NOT_USED,}, FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {NOT_USED,},
}
#endif

#ifdef KEY_PROPERTIES_PHASE
{
    /* fValid, labelCnt, label, labelPropId, imgPath, keyValueCnt, keyValue, keyEvent, longKeyValue, longKeyEvent, userLabel,  userKeyValue,  userKeyEvent, */
    {
        USED, /* 1x1 */
        2,
        _Label_ {{".,-","1"},{".,-","1"},{".,-","1"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_ {{".",",","-","1"},{".",",","-","1"},{".",",","-","1"}},
        _KeyEvt_ {{MVK_1,MVK_1,MVK_1,MVK_1},{MVK_1,MVK_1,MVK_1,MVK_1},{MVK_1,MVK_1,MVK_1,MVK_1}},
        "1",
        MVK_1,
        FALSE,
        //{{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xc2\xa3","1",{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xe2\x82\xac","1"},{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xe2\x82\xac","1"}}
    },
    {
        USED, /* 1x2 */
        2,
        _Label_{{"abc","2"},{"ABC","2"},{"ABC","2"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"a", "b", "c", "2"},{"A", "B", "C", "2"},{"A", "B", "C", "2"}},
        _KeyEvt_{{MVK_2, MVK_2, MVK_2, MVK_2},{MVK_2, MVK_2, MVK_2, MVK_2},{MVK_2, MVK_2, MVK_2, MVK_2}},
        "2",
        MVK_2,
        FALSE,
        //{{"a","b","c","2",{"A","B","C","2"},{"A","B","C","2"}}
    },
    {
        USED, /* 1x3 */
        2,
        _Label_{{"def","3"},{"DEF","3"},{"DEF","3"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"d", "e", "f", "3"},{"D", "E", "F", "3"},{"D", "E", "F", "3"}},
        _KeyEvt_{{MVK_3, MVK_3, MVK_3, MVK_3},{MVK_3, MVK_3, MVK_3, MVK_3},{MVK_3, MVK_3, MVK_3, MVK_3}},
        "3",
        MVK_3,
        FALSE,
        //{{"d","e","f","3",{"D","E","F","3"},{"D","E","F","3"}}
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
        _Label_{{"ghi","4"},{"GHI","4"},{"GHI","4"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"g", "h", "i", "4"},{"G", "H", "I", "4"},{"G", "H", "I", "4"}},
        _KeyEvt_{{MVK_4, MVK_4, MVK_4, MVK_4},{MVK_4, MVK_4, MVK_4, MVK_4},{MVK_4, MVK_4, MVK_4, MVK_4}},
        "4",
        MVK_4,
        FALSE,
        //{{"g","h","i","4",{"G","H","I","4"},{"G","H","I","4"}}
    },
    {
        USED, /* 2x2 */
        2,
        _Label_{{"jkl","5"},{"JKL","5"},{"JKL","5"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"j","k","l", "5"},{"J", "K", "L", "5"},{"J", "K", "L", "5"}},
        _KeyEvt_{{MVK_5, MVK_5, MVK_5, MVK_5},{MVK_5, MVK_5, MVK_5, MVK_5},{MVK_5, MVK_5, MVK_5, MVK_5}},
        "5",
        MVK_5,
        FALSE,
        //{{"j","k","l","5",{"J","K","L","5"},{"J","K","L","5"}}
    },
    {
        USED, /* 2x3 */
        2,
        _Label_{{"mno","6"},{"MNO","6"},{"MNO","6"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"m","n","o", "6"},{"M", "N", "O", "6"},{"M", "N", "O", "6"}},
        _KeyEvt_{{MVK_6, MVK_6, MVK_6, MVK_6},{MVK_6, MVK_6, MVK_6, MVK_6},{MVK_6, MVK_6, MVK_6, MVK_6}},
        "6",
        MVK_6,
        FALSE,
        //{{"m","n","o","6",{"M","N","O","\xc3\x96","6"},{"M","N","O","\xc3\x96","6"}}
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
        _Label_{{"pqrs","7"},{"PQRS","7"},{"PQRS","7"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"p","q","r","s", "7"},{"P","Q","R","S", "7"},{"P","Q","R","S", "7"}},
        _KeyEvt_{{MVK_7, MVK_7, MVK_7, MVK_7, MVK_7},{MVK_7, MVK_7, MVK_7, MVK_7, MVK_7},{MVK_7, MVK_7, MVK_7, MVK_7, MVK_7}},
        "7",
        MVK_7,
        FALSE,
        //{{"p","q","r","s","7",{"P","Q","R","S","7"},{"P","Q","R","S","7"}}
    },
    {
        USED, /* 3x2 */
        2,
        _Label_{{"tuv","8"},{"TUV","8"},{"TUV","8"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"t","u","v","8"},{"T","U","V","8"},{"T","U","V","8"}},
        _KeyEvt_{{MVK_8, MVK_8, MVK_8, MVK_8},{MVK_8, MVK_8, MVK_8, MVK_8},{MVK_8, MVK_8, MVK_8, MVK_8}},
        "8",
        MVK_8,
        FALSE,
        //{{"t","u","v","8",{"T","U","V","8"},{"T","U","V","8"}}
    },
    {
        USED, /* 3x3 */
        2,
        _Label_{{"wxyz","9"},{"WXYZ","9"},{"WXYZ","9"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"w","x","y","z", "9"},{"W","X","Y","Z", "9"},{"W","X","Y","Z", "9"}},
        _KeyEvt_{{MVK_9, MVK_9, MVK_9, MVK_9, MVK_9},{MVK_9, MVK_9, MVK_9, MVK_9, MVK_9},{MVK_9, MVK_9, MVK_9, MVK_9, MVK_9}},
        "9",
        MVK_9,
        FALSE,
        //{{"w","x","y","z","9",{"W","X","Y","Z","9"},{"W","X","Y","Z","9"}}
    },

    {
        USED, /* 3x4 */
        1,
        _Label_{{"123"},{"123"},{"123"}},
        LABEL_PROPERTIES_4X4_SIDE_BUTTON_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_ {{UD_MVK_123},{UD_MVK_123},{UD_MVK_123}},
        "",//"Keypad",
        0,///UD_MVK_KEYPAD,
        FALSE,
    },

    {
        USED, /* 4x1 */
        1,
        _Label_ {{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"textinput_qwerty_icon_shift_01.png","textinput_qwerty_icon_shift_02.png","textinput_qwerty_icon_shift_01.png"}, {"textinput_qwerty_icon_shift_02.png","textinput_qwerty_icon_shift_01.png","textinput_qwerty_icon_shift_01.png"}, {"textinput_qwerty_icon_shift_03.png","textinput_qwerty_icon_shift_03.png","textinput_qwerty_icon_shift_01.png"}},
        _BGImg_{{"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}, {"textinput_3x4_button_function.png","textinput_3x4_button_press.png","textinput_3x4_button_function.png"}},
        1,
        _KeyVal_ {{""},{""},{""}},
        _KeyEvt_ {{UD_MVK_SHIFT},{UD_MVK_SHIFT},{UD_MVK_SHIFT}},
        "UD_MVK_CAPSLOCK",
        UD_MVK_CAPSLOCK,
        FALSE,
    },

    {
        USED, /* 4x2 */
        2,
        _Label_{{"  T9","0"},{"  T9","0"},{"  T9","0"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"04_textinput_t9_on.png","04_textinput_t9_on.png"}, {"04_textinput_t9_on.png","04_textinput_t9_on.png"}, {"04_textinput_t9_on.png","04_textinput_t9_on.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_{{"XT9ONOFF"},{"XT9ONOFF"},{"XT9ONOFF"}},
        _KeyEvt_{{UD_MVK_XT9ONOFF},{UD_MVK_XT9ONOFF},{UD_MVK_XT9ONOFF}},
        "0",
        MVK_0,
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
        {{NULL,},},
        {{NULL,},},
        {{NULL,},},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS,
        MCF_MULTI_TOUCH_TYPE_EXCLUSIVE,
        MODIFIER_DECORATION_SPACE_ARROW
    },
    {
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


