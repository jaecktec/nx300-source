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

    {USED, NOT_USED, BUTTON_TYPE_MULTITAP, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    /* needs to be changed T9 off and 0 */
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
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
        _Label_ {{"\xe3\x85\xa3","1"},{"\xe3\x85\xa3","1"},{"\xe3\x85\xa3","1"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num01.png","keypad_kor_num01.png"}, {"keypad_kor_num01.png","keypad_kor_num01.png"}, {"keypad_kor_num01.png","keypad_kor_num01.png"}},
        _BGImg_ {{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_ {{"\xe3\x85\xa3"},{"\xe3\x85\xa3"},{"\xe3\x85\xa3"}},
        _KeyEvt_ {{UD_MVK_MOEUM_SIPKEY_IDX2},{UD_MVK_MOEUM_SIPKEY_IDX2},{UD_MVK_MOEUM_SIPKEY_IDX2}},
        "1",
        MVK_1,
        FALSE,
        //{{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xc2\xa3","1"},{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xe2\x82\xac","1"}}
    },
    {
        USED, /* 1x2 */
        2,
        _Label_{{"\xe3\x86\x8d","2"},{"\xe3\x86\x8d","2"},{"\xe3\x86\x8d","2"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num02.png","keypad_kor_num02.png"}, {"keypad_kor_num02.png","keypad_kor_num02.png"}, {"keypad_kor_num02.png","keypad_kor_num02.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_{{"\xe3\x86\x8d"},{"\xe3\x86\x8d"},{"\xe3\x86\x8d"}},
        _KeyEvt_{{UD_MVK_MOEUM_SIPKEY_IDX0},{UD_MVK_MOEUM_SIPKEY_IDX0},{UD_MVK_MOEUM_SIPKEY_IDX0}},
        "2",
        MVK_2,
        FALSE,
        //{{"a","b","c","2"},{"A","B","C","2"}}
    },
    {
        USED, /* 1x3 */
        2,
        _Label_{{"\xe3\x85\xa1","3"},{"\xe3\x85\xa1","3"},{"\xe3\x85\xa1","3"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num03.png","keypad_kor_num03.png"}, {"keypad_kor_num03.png","keypad_kor_num03.png"}, {"keypad_kor_num03.png","keypad_kor_num03.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_{{"\xe3\x85\xa1"},{"\xe3\x85\xa1"},{"\xe3\x85\xa1"}},
        _KeyEvt_{{UD_MVK_MOEUM_SIPKEY_IDX1},{UD_MVK_MOEUM_SIPKEY_IDX1},{UD_MVK_MOEUM_SIPKEY_IDX1}},
        "3",
        MVK_3,
        FALSE,
        //{{"d","e","f","3"},{"D","E","F","3"}}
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
        _Label_{{"\xe3\x84\xb1\xe3\x85\x8b","4"},{"\xe3\x84\xb1\xe3\x85\x8b","4"},{"\xe3\x84\xb1\xe3\x85\x8b","4"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num04.png","keypad_kor_num04.png"}, {"keypad_kor_num04.png","keypad_kor_num04.png"}, {"keypad_kor_num04.png","keypad_kor_num04.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        2,
        _KeyVal_{{"\xe3\x84\xb1", "\xe3\x85\x8b"},{"\xe3\x84\xb1", "\xe3\x85\x8b"},{"\xe3\x84\xb1", "\xe3\x85\x8b"}},
        _KeyEvt_{{UD_MVK_3X4_SIPKEY_IDX4, UD_MVK_3X4_SIPKEY_IDX4},{UD_MVK_3X4_SIPKEY_IDX4, UD_MVK_3X4_SIPKEY_IDX4},{UD_MVK_3X4_SIPKEY_IDX4, UD_MVK_3X4_SIPKEY_IDX4}},
        "4",
        MVK_4,
        FALSE,
        //{{"g","h","i","4"},{"G","H","I","4"}}
    },
    {
        USED, /* 2x2 */
        2,
        _Label_{{"\xe3\x84\xb4\xe3\x84\xb9","5"},{"\xe3\x84\xb4\xe3\x84\xb9","5"},{"\xe3\x84\xb4\xe3\x84\xb9","5"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num05.png","keypad_kor_num05.png"}, {"keypad_kor_num05.png","keypad_kor_num05.png"}, {"keypad_kor_num05.png","keypad_kor_num05.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        2,
        _KeyVal_{{"\xe3\x84\xb4","\xe3\x84\xb9"},{"\xe3\x84\xb4", "\xe3\x84\xb9"},{"\xe3\x84\xb4", "\xe3\x84\xb9"}},
        _KeyEvt_{{UD_MVK_3X4_SIPKEY_IDX5, UD_MVK_3X4_SIPKEY_IDX5},{UD_MVK_3X4_SIPKEY_IDX5, UD_MVK_3X4_SIPKEY_IDX5},{UD_MVK_3X4_SIPKEY_IDX5, UD_MVK_3X4_SIPKEY_IDX5}},
        "5",
        MVK_5,
        FALSE,
        //{{"j","k","l","5"},{"J","K","L","5"}}
    },
    {
        USED, /* 2x3 */
        2,
        _Label_{{"\xe3\x84\xb7\xe3\x85\x8c","6"},{"\xe3\x84\xb7\xe3\x85\x8c","6"},{"\xe3\x84\xb7\xe3\x85\x8c","6"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num06.png","keypad_kor_num06.png"}, {"keypad_kor_num06.png","keypad_kor_num06.png"}, {"keypad_kor_num06.png","keypad_kor_num06.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        2,
        _KeyVal_{{"\xe3\x84\xb7","\xe3\x85\x8c"},{"\xe3\x84\xb7", "\xe3\x85\x8c"},{"\xe3\x84\xb7", "\xe3\x85\x8c"}},
        _KeyEvt_{{UD_MVK_3X4_SIPKEY_IDX6, UD_MVK_3X4_SIPKEY_IDX6},{UD_MVK_3X4_SIPKEY_IDX6, UD_MVK_3X4_SIPKEY_IDX6},{UD_MVK_3X4_SIPKEY_IDX6, UD_MVK_3X4_SIPKEY_IDX6}},
        "6",
        MVK_6,
        FALSE,
        //{{"m","n","o","6"},{"M","N","O","\xc3\x96","6"}}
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
        _Label_{{"\xe3\x85\x82\xe3\x85\x8d","7"},{"\xe3\x85\x82\xe3\x85\x8d","7"},{"\xe3\x85\x82\xe3\x85\x8d","7"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num07.png","keypad_kor_num07.png"}, {"keypad_kor_num07.png","keypad_kor_num07.png"}, {"keypad_kor_num07.png","keypad_kor_num07.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        2,
        _KeyVal_{{"\xe3\x85\x82","\xe3\x85\x8d"},{"\xe3\x85\x82", "\xe3\x85\x8d"},{"\xe3\x85\x82", "\xe3\x85\x8d"}},
        _KeyEvt_{{UD_MVK_3X4_SIPKEY_IDX7, UD_MVK_3X4_SIPKEY_IDX7},{UD_MVK_3X4_SIPKEY_IDX7, UD_MVK_3X4_SIPKEY_IDX7},{UD_MVK_3X4_SIPKEY_IDX7, UD_MVK_3X4_SIPKEY_IDX7}},
        "7",
        MVK_7,
        FALSE,
        //{{"p","q","r","s","7"},{"P","Q","R","S","7"}}
    },
    {
        USED, /* 3x2 */
        2,
        _Label_{{"\xe3\x85\x85\xe3\x85\x8e","8"},{"\xe3\x85\x85\xe3\x85\x8e","8"},{"\xe3\x85\x85\xe3\x85\x8e","8"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num08.png","keypad_kor_num08.png"}, {"keypad_kor_num08.png","keypad_kor_num08.png"}, {"keypad_kor_num08.png","keypad_kor_num08.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        2,
        _KeyVal_{{"\xe3\x85\x85","\xe3\x85\x8e"},{"\xe3\x85\x85","\xe3\x85\x8e"},{"\xe3\x85\x85","\xe3\x85\x8e"}},
        _KeyEvt_{{UD_MVK_3X4_SIPKEY_IDX8, UD_MVK_3X4_SIPKEY_IDX8},{UD_MVK_3X4_SIPKEY_IDX8, UD_MVK_3X4_SIPKEY_IDX8},{UD_MVK_3X4_SIPKEY_IDX8, UD_MVK_3X4_SIPKEY_IDX8}},
        "8",
        MVK_8,
        FALSE,
        //{{"t","u","v","8"},{"T","U","V","8"}}
    },
    {
        USED, /* 3x3 */
        2,
        _Label_{{"\xe3\x85\x88\xe3\x85\x8a","9"},{"\xe3\x85\x88\xe3\x85\x8a","9"},{"\xe3\x85\x88\xe3\x85\x8a","9"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num09.png","keypad_kor_num09.png"}, {"keypad_kor_num09.png","keypad_kor_num09.png"}, {"keypad_kor_num09.png","keypad_kor_num09.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        2,
        _KeyVal_{{"\xe3\x85\x88","\xe3\x85\x8a"},{"\xe3\x85\x88","\xe3\x85\x8a"},{"\xe3\x85\x88","\xe3\x85\x8a"}},
        _KeyEvt_{{UD_MVK_3X4_SIPKEY_IDX9, UD_MVK_3X4_SIPKEY_IDX9},{UD_MVK_3X4_SIPKEY_IDX9, UD_MVK_3X4_SIPKEY_IDX9},{UD_MVK_3X4_SIPKEY_IDX9, UD_MVK_3X4_SIPKEY_IDX9}},
        "9",
        MVK_9,
        FALSE,
        //{{"w","x","y","z","9"},{"W","X","Y","Z","9"}}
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
        _Label_ {{".,?!"},{".,?!"},{".,?!"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num10.png","keypad_kor_num10.png"}, {"keypad_kor_num10.png","keypad_kor_num10.png"}, {"keypad_kor_num10.png","keypad_kor_num10.png"}},
        _BGImg_ {{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        3,
        _KeyVal_ {{".",",","?","!"},{".",",","?","!"},{".",",","?","!"}},
        _KeyEvt_ {{MVK_period, MVK_comma, MVK_question, MVK_exclam},{MVK_period, MVK_comma, MVK_question, MVK_exclam},{MVK_period, MVK_comma, MVK_question, MVK_exclam}},
        "",
        0,
        FALSE,
    },

    {
        USED, /* 4x2 */
        2,
        _Label_{{"\xe3\x85\x87\xe3\x85\x81","0"},{"\xe3\x85\x87\xe3\x85\x81","0"},{"\xe3\x85\x87\xe3\x85\x81","0"}},
        //_Label_ {{"",""},{"",""},{"",""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""},{"",""},{"",""}},
        //_LabelImg_ {{"keypad_kor_num00.png","keypad_kor_num00.png"}, {"keypad_kor_num00.png","keypad_kor_num00.png"}, {"keypad_kor_num00.png","keypad_kor_num00.png"}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        2,
        _KeyVal_{{"\xe3\x85\x87", "\xe3\x85\x81"},{"\xe3\x85\x87", "\xe3\x85\x81"},{"\xe3\x85\x87", "\xe3\x85\x81"}},
        _KeyEvt_{{UD_MVK_3X4_SIPKEY_IDX0, UD_MVK_3X4_SIPKEY_IDX0},{UD_MVK_3X4_SIPKEY_IDX0, UD_MVK_3X4_SIPKEY_IDX0},{UD_MVK_3X4_SIPKEY_IDX0, UD_MVK_3X4_SIPKEY_IDX0}},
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


