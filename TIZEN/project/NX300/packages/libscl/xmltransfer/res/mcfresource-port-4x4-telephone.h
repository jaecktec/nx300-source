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
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, CUSTOMID_ENTER, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
   {USED, NOT_USED, BUTTON_TYPE_UIITEM, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_14, FB_VIBE_STYLE_09},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_UIITEM, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, FALSE, FALSE, TRUE, {NOT_USED,}, FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {NOT_USED,},
}
#endif

#ifdef KEY_PROPERTIES_PHASE
{
    /* fValid, labelCnt, label, labelPropId, imgPath, keyValueCnt, keyValue, keyEvent, longKeyValue, longKeyEvent, userLabel,  userKeyValue,  userKeyEvent, */
    {
        USED, /* 1x1 */
        2,
        _Label_ {{"1"},{"1"},{"1"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_ {{"1"},{"1"},{"1"}},
        _KeyEvt_ {{MVK_1,MVK_1,MVK_1,MVK_1},{MVK_1,MVK_1,MVK_1,MVK_1},{MVK_1,MVK_1,MVK_1,MVK_1}},
        "",
        0,
        FALSE,
        {{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xc2\xa3","1"},{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xe2\x82\xac","1"},{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xe2\x82\xac","1"}}
    },
    {
        USED, /* 1x2 */
        2,
        _Label_{{"2","abc"},{"2","abc"},{"2","abc"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"a", "b", "c", "2"},{"A", "B", "C", "2"},{"A", "B", "C", "2"}},
        _KeyEvt_{{MVK_2, MVK_2, MVK_2, MVK_2},{MVK_2, MVK_2, MVK_2, MVK_2},{MVK_2, MVK_2, MVK_2, MVK_2}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 1x3 */
        2,
        _Label_{{"3","def"},{"3","def"},{"3","def"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"d", "e", "f", "3"},{"D", "E", "F", "3"},{"D", "E", "F", "3"}},
        _KeyEvt_{{MVK_3, MVK_3, MVK_3, MVK_3},{MVK_3, MVK_3, MVK_3, MVK_3},{MVK_3, MVK_3, MVK_3, MVK_3}},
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
        _Label_{{"4","ghi"},{"4","ghi"},{"4","ghi"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"g", "h", "i", "4"},{"G", "H", "I", "4"},{"G", "H", "I", "4"}},
        _KeyEvt_{{MVK_4, MVK_4, MVK_4, MVK_4},{MVK_4, MVK_4, MVK_4, MVK_4},{MVK_4, MVK_4, MVK_4, MVK_4}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 2x2 */
        2,
        _Label_{{"5","jkl"},{"5","jkl"},{"5","jkl"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"j","k","l", "5"},{"J", "K", "L", "5"},{"J", "K", "L", "5"}},
        _KeyEvt_{{MVK_5, MVK_5, MVK_5, MVK_5},{MVK_5, MVK_5, MVK_5, MVK_5},{MVK_5, MVK_5, MVK_5, MVK_5}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 2x3 */
        2,
        _Label_{{"6","mno"},{"6","mno"},{"6","mno"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"m","n","o", "6"},{"M", "N", "O", "6"},{"M", "N", "O", "6"}},
        _KeyEvt_{{MVK_6, MVK_6, MVK_6, MVK_6},{MVK_6, MVK_6, MVK_6, MVK_6},{MVK_6, MVK_6, MVK_6, MVK_6}},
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
        _Label_{{"7","pqrs"},{"7","pqrs"},{"7","pqrs"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"p","q","r","s", "7"},{"P","Q","R","S", "7"},{"P","Q","R","S", "7"}},
        _KeyEvt_{{MVK_7, MVK_7, MVK_7, MVK_7, MVK_7},{MVK_7, MVK_7, MVK_7, MVK_7, MVK_7},{MVK_7, MVK_7, MVK_7, MVK_7, MVK_7}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 3x2 */
        2,
        _Label_{{"8","tuv"},{"8","tuv"},{"8","tuv"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"t","u","v","8"},{"T","U","V","8"},{"T","U","V","8"}},
        _KeyEvt_{{MVK_8, MVK_8, MVK_8, MVK_8},{MVK_8, MVK_8, MVK_8, MVK_8},{MVK_8, MVK_8, MVK_8, MVK_8}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 3x3 */
        2,
        _Label_{{"9","wxyz"},{"9","wxyz"},{"9","wxyz"}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        4,
        _KeyVal_{{"w","x","y","z", "9"},{"W","X","Y","Z", "9"},{"W","X","Y","Z", "9"}},
        _KeyEvt_{{MVK_9, MVK_9, MVK_9, MVK_9, MVK_9},{MVK_9, MVK_9, MVK_9, MVK_9, MVK_9},{MVK_9, MVK_9, MVK_9, MVK_9, MVK_9}},
        "",
        0,
        FALSE,
    },

    {
        USED, /* 3x4 */
        1,
        _Label_{{"123"},{"123"},{"123"}},
        LABEL_PROPERTIES_4X4_SIDE_UIITEM_TYPE,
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
        USED, /* 4x2 */
        1,
        _Label_{{"* p"},{"* p"},{"* p"}},
        LABEL_PROPERTIES_4X4_ASTERISK_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_{{"*"},{"*"},{"*"}},
        _KeyEvt_{{MVK_asterisk},{MVK_asterisk},{MVK_asterisk}},
        "P",
        MVK_P,
        FALSE,
    }, {
        USED, /* 4x3 */
        2,
        _Label_{{"0 +"},{"0 +"},{"0 +"}},
        LABEL_PROPERTIES_4X4_ASTERISK_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_{{"0"},{"0"},{"0"}},
        _KeyEvt_{{MVK_0},{MVK_0},{MVK_0}},
        "+",
        MVK_plus,
        FALSE,
    }, {
        USED, /* 4x4 */
        1,
        _Label_{{"#"},{"#"},{"#"}},
        LABEL_PROPERTIES_4X4_ASTERISK_TYPE,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}, {"textinput_3x4_button_nml.png","textinput_3x4_button_press.png","textinput_3x4_button_nml.png"}},
        1,
        _KeyVal_{{"#"},{"#"},{"#"}},
        _KeyEvt_{{MVK_numbersign},{MVK_numbersign},{MVK_numbersign}},
        "",
        0,
        FALSE,
    }, 
    {
        USED, /* 4x4 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_SIDE_BUTTON_TYPE,
        _LabelImg_{{"language_icon_port_disable.png","language_icon_port_disable.png","language_icon_port_disable.png"}, {"language_icon_port_disable.png","language_icon_port_disable.png","language_icon_port_disable.png"}, {"language_icon_port_disable.png","language_icon_port_disable.png","language_icon_port_disable.png"}},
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






