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
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DRAG, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DIRECTION, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DRAG, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_DRAG, KEY_TYPE_CHAR, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},

    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_14, FB_VIBE_STYLE_09},
    /* Needs to be changed browser symbol*/
    {USED, NOT_USED, BUTTON_TYPE_NORMAL, KEY_TYPE_MODECHANGE, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {USED, CUSTOMID_ENTER, BUTTON_TYPE_NORMAL, KEY_TYPE_CONTROL, POPUP_TYPE_NONE, TRUE, TRUE, TRUE, {NOT_USED,},FB_SOUND_STYLE_13, FB_VIBE_STYLE_08},
    {NOT_USED,},
}
#endif

#ifdef KEY_PROPERTIES_PHASE
{
    /* fValid, labelCnt, label, labelPropId, imgPath, keyValueCnt, keyValue, keyEvent, longKeyValue, longKeyEvent, userLabel,  userKeyValue,  userKeyEvent, */
    {
        USED, /* 1x1 */
        1,
        _Label_ {{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"ssang_q.png","ssang_q_invert.png"}, {"ssang_q.png","ssang_q_invert.png"}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_ {{UD_MVK_JAEUM_SIPKEY_IDX7},{UD_MVK_JAEUM_SIPKEY_IDX8},{UD_MVK_JAEUM_SIPKEY_IDX8}},
        "",
        0,
        FALSE,
        //{{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xc2\xa3","1",{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xe2\x82\xac","1"}{""},{".",",","-","/","?","!","\xe2\x80\x99","@",":","\xe2\x82\xac","1"}}
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 1x2 */
        1,
        _Label_ {{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"ssang_w.png","ssang_w_invert.png"}, {"ssang_w.png","ssang_w_invert.png"}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX12},{UD_MVK_JAEUM_SIPKEY_IDX13},{UD_MVK_JAEUM_SIPKEY_IDX13}},
        "",
        0,
        FALSE,
        //{{"a","b","c","2",{"A","B","C","2"}{""},{"A","B","C","2"}}
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 1x3 */
        1,
        _Label_ {{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"ssang_e.png","ssang_e_invert.png"}, {"ssang_e.png","ssang_e_invert.png"}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX3},{UD_MVK_JAEUM_SIPKEY_IDX4},{UD_MVK_JAEUM_SIPKEY_IDX4}},
        "",
        0,
        FALSE,
        //{{"d","e","f","3",{"D","E","F","3"}{""},{"D","E","F","3"}}
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 1x4 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"ssang_r.png","ssang_r_invert.png"}, {"ssang_r.png","ssang_r_invert.png"}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX0},{UD_MVK_JAEUM_SIPKEY_IDX1},{UD_MVK_JAEUM_SIPKEY_IDX1}},
        "",
        0,
        FALSE,
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 1x5 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"ssang_t.png","ssang_t_invert.png"}, {"ssang_t.png","ssang_t_invert.png"}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX9},{UD_MVK_JAEUM_SIPKEY_IDX10},{UD_MVK_JAEUM_SIPKEY_IDX10}},
        "",
        0,
        FALSE,
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 1x6 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_SIDE_BUTTON_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{MVK_BackSpace},{MVK_BackSpace},{MVK_BackSpace}},
        "",
        0,
        TRUE,
        {{""},{""},{""}},
        TRUE
    },

    {
        USED, /* 2x1 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX6},{UD_MVK_JAEUM_SIPKEY_IDX6},{UD_MVK_JAEUM_SIPKEY_IDX6}},
        "",
        0,
        FALSE,
        //{{"g","h","i","4"},{"G","H","I","4"}}
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 2x2 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX2},{UD_MVK_JAEUM_SIPKEY_IDX2},{UD_MVK_JAEUM_SIPKEY_IDX2}},
        "",
        0,
        FALSE,
        //{{"j","k","l","5"},{"J","K","L","5"}}
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 2x3 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX11},{UD_MVK_JAEUM_SIPKEY_IDX11},{UD_MVK_JAEUM_SIPKEY_IDX11}},
        "",
        0,
        FALSE,
        //{{"m","n","o","6"},{"M","N","O","\xc3\x96","6"}}
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 2x4 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX5},{UD_MVK_JAEUM_SIPKEY_IDX5},{UD_MVK_JAEUM_SIPKEY_IDX5}},
        "",
        0,
        FALSE,
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 2x5 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX18},{UD_MVK_JAEUM_SIPKEY_IDX18},{UD_MVK_JAEUM_SIPKEY_IDX18}},
        "",
        0,
        FALSE,
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 2x6 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_MOEUM_SIPKEY_IDX2},{UD_MVK_MOEUM_SIPKEY_IDX2},{UD_MVK_MOEUM_SIPKEY_IDX2}},
        "",
        0,
        FALSE,
        //{{"p","q","r","s","7"},{"P","Q","R","S","7"}}
        {{""},{""},{""}},
        FALSE,
    },

    {
        USED, /* 3x1 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX15},{UD_MVK_JAEUM_SIPKEY_IDX15},{UD_MVK_JAEUM_SIPKEY_IDX15}},
        "",
        0,
        FALSE,
        //{{"p","q","r","s","7"},{"P","Q","R","S","7"}}
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 3x2 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX16},{UD_MVK_JAEUM_SIPKEY_IDX16},{UD_MVK_JAEUM_SIPKEY_IDX16}},
        "",
        0,
        FALSE,
        //{{"t","u","v","8"},{"T","U","V","8"}}
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },
    {
        USED, /* 3x3 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX14},{UD_MVK_JAEUM_SIPKEY_IDX14},{UD_MVK_JAEUM_SIPKEY_IDX14}},
        "",
        0,
        FALSE,
        //{{"w","x","y","z","9"},{"W","X","Y","Z","9"}}
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN_AND_CURVE,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },

    {
        USED, /* 3x4 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_JAEUM_SIPKEY_IDX17},{UD_MVK_JAEUM_SIPKEY_IDX17},{UD_MVK_JAEUM_SIPKEY_IDX17}},
        "",
        0,
        FALSE,
        {{""},{""},{""}},
        FALSE,
        DIRECTION_EXTRA_OPTION_4_DIRECTIONS_WITH_RETURN,
        MCF_MULTI_TOUCH_TYPE_GRAB_SUB_EVENTS
    },

    {
        USED, /* 3x5 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_MOEUM_SIPKEY_IDX1},{UD_MVK_MOEUM_SIPKEY_IDX1},{UD_MVK_MOEUM_SIPKEY_IDX1}},
        "",
        0,
        FALSE,
        {{""},{""},{""}},
        FALSE,
    },

    {
        USED, /* 3x6 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_MOEUM_SIPKEY_IDX0},{UD_MVK_MOEUM_SIPKEY_IDX0},{UD_MVK_MOEUM_SIPKEY_IDX0}},
        "",
        0,
        FALSE,
        {{""},{""},{""}},
        FALSE,
    },

    {
        USED, /* 5x1 */
        1,
        _Label_ {{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_SHIFT},{UD_MVK_SHIFT},{UD_MVK_SHIFT}},
        "UD_MVK_CAPSLOCK",
        UD_MVK_CAPSLOCK,
        FALSE,
    },
    {
        USED, /* 5x2 */
        1,
        _Label_ {{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_LANGCONV},{UD_MVK_LANGCONV},{UD_MVK_LANGCONV}},
        "",
        0,
        FALSE,
    },

    {
        USED, /* 5x3 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_DEFAULT_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{MVK_space},{MVK_space},{MVK_space}},
        "",
        0,
        FALSE,
    },
    {
        USED, /* 5x4 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_4X4_SIDE_BUTTON_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{UD_MVK_SYM},{UD_MVK_SYM},{UD_MVK_SYM}},
        "UD_MVK_LANGUAGE",
        UD_MVK_LANGUAGE,
        FALSE,
    },
    {
        USED, /* 5x5 */
        1,
        _Label_{{""},{""},{""}},
        LABEL_PROPERTIES_QTY_BOTTOM_LINE_TYPE,
        _LabelImg_ {{"",""}, {"",""}, {"",""}},
        _BGImg_ {{NULL,""}, {NULL,""}, {NULL,""}},
        1,
        _KeyVal_{{""},{""},{""}},
        _KeyEvt_{{MVK_Return},{MVK_Return},{MVK_Return}},
        "",
        0,
        TRUE,
        {{""},{""},{""}},
        TRUE
    },

    {NOT_USED,},
}
#endif


