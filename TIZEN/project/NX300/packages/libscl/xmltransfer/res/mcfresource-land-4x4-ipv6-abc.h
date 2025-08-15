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
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},


    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_10, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_UIITEM, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_01},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_UNICODE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_12, FB_VIBE_STYLE_01},

    {NOT_USED,},
}
#endif

#ifdef KEY_PROPERTIES_PHASE
{
    /* fValid, labelCnt, label, labelPropId, imgPath, keyValueCnt, keyValue, keyEvent, longKeyValue, longKeyEvent, userLabel,  userKeyValue,  userKeyEvent, */
    {
        USED, /* 1x1 */
        1,
        _Label_ {{"a"},{"a"},{"a"}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}},
        1,
        _KeyVal_ {{"a"},{"a"},{"a"}},
        _KeyEvt_ {{MVK_a},{MVK_a},{MVK_a}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 1x2 */
        2,
        _Label_{{"b"},{"b"},{"b"}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}},
        1,
        _KeyVal_ {{"b"},{"b"},{"b"}},
        _KeyEvt_ {{MVK_b},{MVK_b},{MVK_b}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 1x3 */
        2,
        _Label_{{"c"},{"c"},{"c"}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}},
        1,
        _KeyVal_ {{"c"},{"c"},{"c"}},
        _KeyEvt_ {{MVK_c},{MVK_c},{MVK_c}},
        "",
        0,
        FALSE,
    },
{
        USED, /* 4x3 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_{{"textinput_land_ip_icon_clear.png","textinput_land_ip_icon_clear.png"}, {"textinput_land_ip_icon_clear.png","textinput_land_ip_icon_clear.png"}, {"textinput_land_ip_icon_clear.png","textinput_land_ip_icon_clear.png"}},
        _BGImg_{{"textinput_land_button_function.png","textinput_land_button_press.png","textinput_land_button_function.png"}, {"textinput_land_button_function.png","textinput_land_button_press.png","textinput_land_button_function.png"}, {"textinput_land_button_function.png","textinput_land_button_press.png","textinput_land_button_function.png"}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{MVK_BackSpace},{MVK_BackSpace},{MVK_BackSpace}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 2x1 */
        2,
        _Label_{{"d"},{"d"},{"d"}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}},
        1,
        _KeyVal_ {{"d"},{"d"},{"d"}},
        _KeyEvt_ {{MVK_d},{MVK_d},{MVK_d}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 2x2 */
        2,
        _Label_{{"e"},{"e"},{"e"}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}},
        1,
        _KeyVal_ {{"e"},{"e"},{"e"}},
        _KeyEvt_ {{MVK_d},{MVK_d},{MVK_d}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 2x3 */
        2,
        _Label_{{"f"},{"f"},{"f"}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}},
        1,
        _KeyVal_ {{"f"},{"f"},{"f"}},
        _KeyEvt_ {{MVK_f},{MVK_f},{MVK_f}},
        "",
        0,
        FALSE,
    },
{		//mode cahnge here
        USED, /* 4x3 */
        1,
        _Label_{{"123"},{"123"},{"123"}},
        LABEL_PROPERTIES_LAND_IP_ABC,
    _LabelImg_{{"",""}, {"",""}},
        _BGImg_{{"textinput_land_button_function.png","textinput_land_button_press.png","textinput_land_button_function.png"}, {"textinput_land_button_function.png","textinput_land_button_press.png","textinput_land_button_function.png"}, {"textinput_land_button_function.png","textinput_land_button_press.png","textinput_land_button_function.png"}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_IPv6},{UD_MVK_IPv6},{UD_MVK_IPv6}},
        "",
        0,
        FALSE,
    },
    
    {
        USED, /* 4x1 */
        1,
        _Label_{{"."},{"."},{"."}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_{{"",""}, {"",""}, {"",""}},
        _BGImg_{{"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}},
        1,
        _KeyVal_{{"."},{"."},{"."}},
        _KeyEvt_{{MVK_period},{MVK_period},{MVK_period}},
        "",
        0,
        FALSE,
    }, {
        USED, /* 4x2 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_{{"",""},{"",""},{"",""}},
        _BGImg_{{"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{0},{0},{0}},
        "",
        0,
        FALSE,
    }, {
        USED, /* 4x2 */
        1,
        _Label_{{":"},{":"},{":"}},
        LABEL_PROPERTIES_LAND_IP_NORMAL,
        _LabelImg_{{"",""},{"",""},{"",""}},
        _BGImg_{{"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}, {"textinput_land_button_nml.png","textinput_land_button_press.png","textinput_land_button_nml.png"}},
        1,
        _KeyVal_{{":"},{":"},{":"}},
        _KeyEvt_{{MVK_colon},{MVK_colon},{MVK_colon}},
        "",
        0,
        FALSE,
    }, 


    {NOT_USED,},
}
#endif


