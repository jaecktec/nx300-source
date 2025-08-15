#ifndef _ISE_MULTILINGUAL_RES_H__
#define _ISE_MULTILINGUAL_RES_H__
///////////////////////////////////////////////////////////
// WE MUST CHECK THE STRING ARE CORRESPONDING WITH THE ENUM
// for below str arrays FOR EACH ISEs
// This FILE according to mcfconfigure.h
///////////////////////////////////////////////////////////
// MCFDisplay
static const char* str_display_type[] = {
    "portrait",
    "landscape"
};

// MCFLayoutStyle
static const char* str_layout_style[] = {
    "base",
    "popup",
    "popup_grab"
};

// MCFButtonType
static const char* str_button_type[] = {
        "normal",
        "grab",
        "selfish"
        "drag",
        "multitap",
        "rotation",
        "direction",
        //"relative_direction",
        "uiitem"
};
// ExtraOption
static const char* str_extra_option[] = {
    "4_directions",
    "8_directions",
    "4_directions_with_long",
    "8_directions_with_long",
    "4_directions_with_return",
    "8_directions_with_return",
    "4_directions_with_return_and_curve"
};

// MCFKeyType
static const char* str_key_type[] = {
    "none",
    "char",
    "control",
    "modechange",
    "unicode",
    "symbol",
    "composition"
};

static const char* str_multitouch_type[] = {
    "exclusive",
    "settle_previous",
    "cooperative",
    "grab_sub_events"
};

static const char* str_event_type[] = {
    "none",
    "press",
    "move",
    "release",
    "longpress",
    "repeat"
};

static const char* str_key_modifier[] = {
    "none",
    "longkey",
    "multitap_start",
    "multitap_repeat",

    "direction_left",
    "direction_right",
    "direction_up",
    "direction_down",

    "direction_up_left",
    "direction_up_right",
    "direction_down_left",
    "direction_down_right",

    "direction_left_long",
    "direction_right_long",
    "direction_up_long",
    "direction_down_long",

    "direction_up_left_long",
    "direction_up_right_long",
    "direction_down_left_long",
    "direction_down_right_long",

    "direction_left_return",
    "direction_right_return",
    "direction_up_return",
    "direction_down_return",

    "direction_up_left_return",
    "direction_up_right_return",
    "direction_down_left_return",
    "direction_down_right_return",

    "direction_curve_up_left",
    "direction_curve_up_right",
    "direction_curve_down_left",
    "direction_curve_down_right",
    "direction_curve_left_up",
    "direction_curve_left_down",
    "direction_curve_right_up",
    "direction_curve_right_down",
};

// MCFPopupType
static const char* str_popup_type[] = {
    "none",
    "btn_release_popup",
    "btn_release_popup_once",
    "btn_press_popup_drag",
    "btn_longpress_popup",
    "btn_longpress_popup_once",
    // add
    "context_popup",
    "auto_popup"
};

// add
// drag direction
static const char* str_drag_type[] = {
    "none",
    "left",
    "right",
    "up",
    "down",
    "left_top",
    "right_top",
    "left_bottom",
    "right_bottom"
};
// MCFButtonState
static const char* str_button_state[] = {
    "normal",
    "pressed",
    "disabled",
    // add
    "popup_on"
};
static const char* inputmode_name_list[] = {
    /* base input mode */
    "INPUT_MODE_4X4_NUM",
    "INPUT_MODE_4X4_SYM_1",
    "INPUT_MODE_4X4_SYM_2",
    "INPUT_MODE_4X4_SYM_3",
    "INPUT_MODE_4X4_SYM_4",
    "INPUT_MODE_4X4_TELEPHONE",
    "INPUT_MODE_4X4_URL",
    "INPUT_MODE_4X4_EMAIL",
    "INPUT_MODE_4X4_PASSWD",
    "INPUT_MODE_4X4_IPv6_123",
    "INPUT_MODE_4X4_IPv6_ABC",
    "INPUT_MODE_4X4_NUMONLY",
    "INPUT_MODE_4X4_MONTH",
    "INPUT_MODE_QTY_URL",
    "INPUT_MODE_QTY_EMAIL",
    "INPUT_MODE_QTY_SYM_1",
    "INPUT_MODE_QTY_SYM_2",
    "INPUT_MODE_QTY_SYM_3",
    "INPUT_MODE_QTY_SYM_4",

    "INPUT_MODE_4X4_ENGLISH",
    "INPUT_MODE_4X4_FRENCH",
    "INPUT_MODE_4X4_SPANISH",
    "INPUT_MODE_4X4_ITALIAN",
    "INPUT_MODE_4X4_PORTUGUESE",
    "INPUT_MODE_4X4_GERMAN",
#ifdef INCLUDE_LANGUAGE_RUSSIAN
    "INPUT_MODE_4X4_RUSSIAN",
#endif
#ifdef INCLUDE_LANGUAGE_ARABIC
    "INPUT_MODE_4X4_ARABIC",
#endif

    "INPUT_MODE_QTY_ENGLISH",
    "INPUT_MODE_QTY_FRENCH",
    /* Below 5 modes are equivalent to english mode */
    "INPUT_MODE_QTY_SPANISH",
    "INPUT_MODE_QTY_ITALIAN",
    "INPUT_MODE_QTY_PORTUGUESE",
    "INPUT_MODE_QTY_GERMAN",
#ifdef INCLUDE_LANGUAGE_RUSSIAN
    "INPUT_MODE_QTY_RUSSIAN",
#endif
#ifdef INCLUDE_LANGUAGE_ARABIC
    "INPUT_MODE_QTY_ARABIC",
#endif
#ifdef INCLUDE_LANGUAGE_BULGARIAN
    "INPUT_MODE_4X4_BULGARIAN",
#endif
#ifdef INCLUDE_LANGUAGE_CATALAN
    "INPUT_MODE_4X4_CATALAN",
#endif
#ifdef INCLUDE_LANGUAGE_CZECH
    "INPUT_MODE_4X4_CZECH",
#endif
#ifdef INCLUDE_LANGUAGE_DANISH
    "INPUT_MODE_4X4_DANISH",
#endif
#ifdef INCLUDE_LANGUAGE_ESTONIAN
    "INPUT_MODE_4X4_ESTONIAN",
#endif
#ifdef INCLUDE_LANGUAGE_FINNISH
    "INPUT_MODE_4X4_FINNISH",
#endif
#ifdef INCLUDE_LANGUAGE_GALICIAN
    "INPUT_MODE_4X4_GALICIAN",
#endif
#ifdef INCLUDE_LANGUAGE_GEORGIAN
    "INPUT_MODE_4X4_GEORGIAN",
#endif
#ifdef INCLUDE_LANGUAGE_HUNGARIAN
    "INPUT_MODE_4X4_HUNGARIAN",
#endif
#ifdef INCLUDE_LANGUAGE_LATVIAN
    "INPUT_MODE_4X4_LATVIAN",
#endif
#ifdef INCLUDE_LANGUAGE_LITHUANIAN
    "INPUT_MODE_4X4_LITHUANIAN",
#endif
#ifdef INCLUDE_LANGUAGE_MALAY
    "INPUT_MODE_4X4_MALAY",
#endif
#ifdef INCLUDE_LANGUAGE_NORWEGIAN
    "INPUT_MODE_4X4_NORWEGIAN",
#endif
#ifdef INCLUDE_LANGUAGE_POLISH
    "INPUT_MODE_4X4_POLISH",
#endif
#ifdef INCLUDE_LANGUAGE_ROMANIAN
    "INPUT_MODE_4X4_ROMANIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SERBIAN
    "INPUT_MODE_4X4_SERBIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SLOVAK
    "INPUT_MODE_4X4_SLOVAK",
#endif
#ifdef INCLUDE_LANGUAGE_SLOVENIAN
    "INPUT_MODE_4X4_SLOVENIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SWEDISH
    "INPUT_MODE_4X4_SWEDISH",
#endif
#ifdef INCLUDE_LANGUAGE_UKRAINIAN
    "INPUT_MODE_4X4_UKRAINIAN",
#endif
#ifdef INCLUDE_LANGUAGE_BULGARIAN
    "INPUT_MODE_QTY_BULGARIAN",
#endif
#ifdef INCLUDE_LANGUAGE_CATALAN
    "INPUT_MODE_QTY_CATALAN",
#endif
#ifdef INCLUDE_LANGUAGE_CZECH
    "INPUT_MODE_QTY_CZECH",
#endif
#ifdef INCLUDE_LANGUAGE_DANISH
    "INPUT_MODE_QTY_DANISH",
#endif
#ifdef INCLUDE_LANGUAGE_ESTONIAN
    "INPUT_MODE_QTY_ESTONIAN",
#endif
#ifdef INCLUDE_LANGUAGE_FINNISH
    "INPUT_MODE_QTY_FINNISH",
#endif
#ifdef INCLUDE_LANGUAGE_GALICIAN
    "INPUT_MODE_QTY_GALICIAN",
#endif
#ifdef INCLUDE_LANGUAGE_GEORGIAN
    "INPUT_MODE_QTY_GEORGIAN",
#endif
#ifdef INCLUDE_LANGUAGE_HUNGARIAN
    "INPUT_MODE_QTY_HUNGARIAN",
#endif
#ifdef INCLUDE_LANGUAGE_LATVIAN
    "INPUT_MODE_QTY_LATVIAN",
#endif
#ifdef INCLUDE_LANGUAGE_LITHUANIAN
    "INPUT_MODE_QTY_LITHUANIAN",
#endif
#ifdef INCLUDE_LANGUAGE_MALAY
    "INPUT_MODE_QTY_MALAY",
#endif
#ifdef INCLUDE_LANGUAGE_NORWEGIAN
    "INPUT_MODE_QTY_NORWEGIAN",
#endif
#ifdef INCLUDE_LANGUAGE_POLISH
    "INPUT_MODE_QTY_POLISH",
#endif
#ifdef INCLUDE_LANGUAGE_ROMANIAN
    "INPUT_MODE_QTY_ROMANIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SERBIAN
    "INPUT_MODE_QTY_SERBIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SLOVAK
    "INPUT_MODE_QTY_SLOVAK",
#endif
#ifdef INCLUDE_LANGUAGE_SLOVENIAN
    "INPUT_MODE_QTY_SLOVENIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SWEDISH
    "INPUT_MODE_QTY_SWEDISH",
#endif
#ifdef INCLUDE_LANGUAGE_UKRAINIAN
    "INPUT_MODE_QTY_UKRAINIAN",
#endif
#ifdef INCLUDE_LANGUAGE_HEBREW
    "INPUT_MODE_4X4_HEBREW",
    "INPUT_MODE_QTY_HEBREW",
#endif
#ifdef INCLUDE_LANGUAGE_URDU
    "INPUT_MODE_4X4_URDU",
    "INPUT_MODE_QTY_URDU",
#endif
#ifdef INCLUDE_LANGUAGE_VIETNAMESE
    "INPUT_MODE_4X4_VIETNAMESE",
    "INPUT_MODE_QTY_VIETNAMESE",
#endif
};

static const char* inputmode_popup_name_list[] = {
    /* add popup input mode */
    "INPUT_MODE_4X4_TEXTMODE_POPUP",
    "INPUT_MODE_PUNCTUATION_POPUP",
    "INPUT_MODE_EMOTICON_POPUP",
    "INPUT_MODE_MM_POPUP_6",
    "INPUT_MODE_MM_POPUP_5",
    "INPUT_MODE_MM_POPUP_4",
    "INPUT_MODE_MM_POPUP_3",
    "INPUT_MODE_MM_POPUP_2",
    "INPUT_MODE_MM_POPUP_1",
    "INPUT_MODE_URL_POPUP"
};
static const char* keyset_name_list[] = {
    /* BASE */
"LYT_PORTRAIT_4X4_ENGLISH",
"LYT_PORTRAIT_4X4_NUM",
"LYT_PORTRAIT_4X4_SYM_1",
"LYT_PORTRAIT_4X4_SYM_2",
"LYT_PORTRAIT_4X4_SYM_3",
"LYT_PORTRAIT_4X4_SYM_4",
"LYT_PORTRAIT_4x4_TELEPHONE",
"LYT_PORTRAIT_4X4_URL",
"LYT_PORTRAIT_4X4_EMAIL",
"LYT_PORTRAIT_4X4_PASSWD",
"LYT_PORTRAIT_4X4_IPv6_123",
"LYT_PORTRAIT_4X4_IPv6_ABC",
"LYT_PORTRAIT_4X4_NUMONLY",
"LYT_PORTRAIT_4X4_MONTH",

"LYT_PORTRAIT_4X4_FRENCH",
"LYT_PORTRAIT_4X4_SPANISH",
"LYT_PORTRAIT_4X4_ITALIAN",
"LYT_PORTRAIT_4X4_PORTUGUESE",
"LYT_PORTRAIT_4X4_GERMAN",
#ifdef INCLUDE_LANGUAGE_RUSSIAN
"LYT_PORTRAIT_4X4_RUSSIAN",
#endif
"LYT_PORTRAIT_QTY_ENGLISH",
"LYT_PORTRAIT_QTY_URL",
"LYT_PORTRAIT_QTY_EMAIL",
"LYT_PORTRAIT_QTY_SYM_1",
"LYT_PORTRAIT_QTY_SYM_2",
"LYT_PORTRAIT_QTY_SYM_3",
"LYT_PORTRAIT_QTY_SYM_4",

"LYT_PORTRAIT_QTY_FRENCH",
"LYT_PORTRAIT_QTY_SPANISH",
"LYT_PORTRAIT_QTY_ITALIAN",
"LYT_PORTRAIT_QTY_PORTUGUESE",
"LYT_PORTRAIT_QTY_GERMAN",
#ifdef INCLUDE_LANGUAGE_RUSSIAN
"LYT_PORTRAIT_QTY_RUSSIAN",
#endif
"LYT_LANDSCAPE_QTY_ENGLISH",
"LYT_LANDSCAPE_QTY_URL",
"LYT_LANDSCAPE_QTY_EMAIL",

"LYT_LANDSCAPE_QTY_FRENCH",
"LYT_LANDSCAPE_QTY_SPANISH",
"LYT_LANDSCAPE_QTY_ITALIAN",
"LYT_LANDSCAPE_QTY_PORTUGUESE",
"LYT_LANDSCAPE_QTY_GERMAN",
#ifdef INCLUDE_LANGUAGE_RUSSIAN
"LYT_LANDSCAPE_QTY_RUSSIAN",
#endif
#ifdef INCLUDE_LANGUAGE_CATALAN
"LYT_PORTRAIT_4X4_CATALAN",
#endif
#ifdef INCLUDE_LANGUAGE_BULGARIAN
"LYT_PORTRAIT_4X4_BULGARIAN",
#endif
#ifdef INCLUDE_LANGUAGE_GALICIAN
"LYT_PORTRAIT_4X4_GALICIAN",
#endif
#ifdef INCLUDE_LANGUAGE_GEORGIAN
"LYT_PORTRAIT_4X4_GEORGIAN",
#endif
#ifdef INCLUDE_LANGUAGE_UKRAINIAN
"LYT_PORTRAIT_4X4_UKRAINIAN",
#endif
#ifdef INCLUDE_LANGUAGE_BULGARIAN
"LYT_LANDSCAPE_QTY_BULGARIAN",
#endif
#ifdef INCLUDE_LANGUAGE_CATALAN
"LYT_LANDSCAPE_QTY_CATALAN",
#endif
#ifdef INCLUDE_LANGUAGE_CZECH
"LYT_LANDSCAPE_QTY_CZECH",
#endif
#ifdef INCLUDE_LANGUAGE_DANISH
"LYT_LANDSCAPE_QTY_DANISH",
#endif
#ifdef INCLUDE_LANGUAGE_ESTONIAN
"LYT_LANDSCAPE_QTY_ESTONIAN",
#endif
#ifdef INCLUDE_LANGUAGE_FINNISH
"LYT_LANDSCAPE_QTY_FINNISH",
#endif
#ifdef INCLUDE_LANGUAGE_GALICIAN
"LYT_LANDSCAPE_QTY_GALICIAN",
#endif
#ifdef INCLUDE_LANGUAGE_GEORGIAN
"LYT_LANDSCAPE_QTY_GEORGIAN",
#endif
#ifdef INCLUDE_LANGUAGE_HUNGARIAN
"LYT_LANDSCAPE_QTY_HUNGARIAN",
#endif
#ifdef INCLUDE_LANGUAGE_LATVIAN
"LYT_LANDSCAPE_QTY_LATVIAN",
#endif
#ifdef INCLUDE_LANGUAGE_LITHUANIAN
"LYT_LANDSCAPE_QTY_LITHUANIAN",
#endif
#ifdef INCLUDE_LANGUAGE_MALAY
"LYT_LANDSCAPE_QTY_MALAY",
#endif
#ifdef INCLUDE_LANGUAGE_NORWEGIAN
"LYT_LANDSCAPE_QTY_NORWEGIAN",
#endif
#ifdef INCLUDE_LANGUAGE_POLISH
"LYT_LANDSCAPE_QTY_POLISH",
#endif
#ifdef INCLUDE_LANGUAGE_ROMANIAN
"LYT_LANDSCAPE_QTY_ROMANIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SERBIAN
"LYT_LANDSCAPE_QTY_SERBIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SLOVAK
"LYT_LANDSCAPE_QTY_SLOVAK",
#endif
#ifdef INCLUDE_LANGUAGE_SLOVENIAN
"LYT_LANDSCAPE_QTY_SLOVENIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SWEDISH
"LYT_LANDSCAPE_QTY_SWEDISH",
#endif
#ifdef INCLUDE_LANGUAGE_UKRAINIAN
"LYT_LANDSCAPE_QTY_UKRAINIAN",
#endif
#ifdef INCLUDE_LANGUAGE_BULGARIAN
"LYT_PORTRAIT_QTY_BULGARIAN",
#endif
#ifdef INCLUDE_LANGUAGE_CATALAN
"LYT_PORTRAIT_QTY_CATALAN",
#endif
#ifdef INCLUDE_LANGUAGE_CZECH
"LYT_PORTRAIT_QTY_CZECH",
#endif
#ifdef INCLUDE_LANGUAGE_DANISH
"LYT_PORTRAIT_QTY_DANISH",
#endif
#ifdef INCLUDE_LANGUAGE_ESTONIAN
"LYT_PORTRAIT_QTY_ESTONIAN",
#endif
#ifdef INCLUDE_LANGUAGE_FINNISH
"LYT_PORTRAIT_QTY_FINNISH",
#endif
#ifdef INCLUDE_LANGUAGE_GALICIAN
"LYT_PORTRAIT_QTY_GALICIAN",
#endif
#ifdef INCLUDE_LANGUAGE_GEORGIAN
"LYT_PORTRAIT_QTY_GEORGIAN",
#endif
#ifdef INCLUDE_LANGUAGE_HUNGARIAN
"LYT_PORTRAIT_QTY_HUNGARIAN",
#endif
#ifdef INCLUDE_LANGUAGE_LATVIAN
"LYT_PORTRAIT_QTY_LATVIAN",
#endif
#ifdef INCLUDE_LANGUAGE_LITHUANIAN
"LYT_PORTRAIT_QTY_LITHUANIAN",
#endif
#ifdef INCLUDE_LANGUAGE_MALAY
"LYT_PORTRAIT_QTY_MALAY",
#endif
#ifdef INCLUDE_LANGUAGE_NORWEGIAN
"LYT_PORTRAIT_QTY_NORWEGIAN",
#endif
#ifdef INCLUDE_LANGUAGE_POLISH
"LYT_PORTRAIT_QTY_POLISH",
#endif
#ifdef INCLUDE_LANGUAGE_ROMANIAN
"LYT_PORTRAIT_QTY_ROMANIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SERBIAN
"LYT_PORTRAIT_QTY_SERBIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SLOVAK
"LYT_PORTRAIT_QTY_SLOVAK",
#endif
#ifdef INCLUDE_LANGUAGE_SLOVENIAN
"LYT_PORTRAIT_QTY_SLOVENIAN",
#endif
#ifdef INCLUDE_LANGUAGE_SWEDISH
"LYT_PORTRAIT_QTY_SWEDISH",
#endif
#ifdef INCLUDE_LANGUAGE_UKRAINIAN
"LYT_PORTRAIT_QTY_UKRAINIAN",
#endif
#ifdef INCLUDE_LANGUAGE_ARABIC
"LYT_PORTRAIT_4X4_ARABIC",
"LYT_PORTRAIT_QTY_ARABIC",
"LYT_LANDSCAPE_QTY_ARABIC",
#endif
#ifdef INCLUDE_LANGUAGE_HEBREW
"LYT_PORTRAIT_4X4_HEBREW",
"LYT_PORTRAIT_QTY_HEBREW",
"LYT_LANDSCAPE_QTY_HEBREW",
#endif
#ifdef INCLUDE_LANGUAGE_URDU
"LYT_PORTRAIT_4X4_URDU",
"LYT_PORTRAIT_QTY_URDU",
"LYT_LANDSCAPE_QTY_URDU",
#endif
#ifdef INCLUDE_LANGUAGE_VIETNAMESE
"LYT_PORTRAIT_4X4_VIETNAMESE",
"LYT_LANDSCAPE_QTY_VIETNAMESE",
"LYT_PORTRAIT_QTY_VIETNAMESE",
#endif
"LYT_LANDSCAPE_4X4_NUM",
"LYT_LANDSCAPE_4X4_PASSWD",
"LYT_LANDSCAPE_4X4_IPv6_123",
"LYT_LANDSCAPE_4X4_IPv6_ABC",
"LYT_LANDSCAPE_4X4_NUMONLY",
"LYT_EMOTICON_POPUP",
"LYT_MM_POPUP_6",
"LYT_MM_POPUP_5",
"LYT_MM_POPUP_4",
"LYT_MM_POPUP_3",
"LYT_MM_POPUP_2",
"LYT_MM_POPUP_1",
"LYT_LANDSCAPE_4X4_MONTH",

"LYT_PUNCTUATION_POPUP",
"LYT_URL_POPUP",
"LYT_PORTRAIT_TEXTMODEPOPUP_4X4"
};
// MCFCandidatePosition
// not use

// MCFCandidateStyle
// not use

// MCFMagnifierStyle
static const char* str_magnifier_style[] = {
    "label_only",
    "sel_area_capture"
};

// MCFActionState
// not use

// MCFDragType --> not MCFDragState
static const char* str_type[] = {
    "none",
    "left",
    "right",
    "top",
    "down",
    "left_top",
    "right_top",
    "left_bottom",
    "right_bottom"
};

// MCFLabelAlignment
static const char* str_label_alignment[] = {
    "left_top",
    "center_top",
    "right_top",
    "left_middle",
    "center_middle",
    "right_middle",
    "left_bottom",
    "center_bottom",
    "right_bottom",
};

// MCFShadowDirection
static const char* str_shadow_direction[] = {
    "none",
    "left_top",
    "center_top",
    "right_middle",
    "left_middle",
    "center_middle",
    "right_bottom",
    "left_bottom",
    "center_bottom"
};

// MCFTimer
// not use

// MCFFeedbackStyle
// not use

// MCFFeedbackSoundStyle
static const char* str_feedback_sound_style[] = {
    "fb_sound_style_none",
    "fb_sound_style_01",
    "fb_sound_style_02",
    "fb_sound_style_03",
    "fb_sound_style_04",
    "fb_sound_style_05",
    "fb_sound_style_06",
    "fb_sound_style_07",
    "fb_sound_style_08",
    "fb_sound_style_09",
    "fb_sound_style_10",
    "fb_sound_style_11",
    "fb_sound_style_12",
    "fb_sound_style_13",
    "fb_sound_style_14",
    "fb_sound_style_15",
    "fb_sound_style_16",
    "fb_sound_style_17",
    "fb_sound_style_18",
    "fb_sound_style_19",
    "fb_sound_style_20",
};
// MCFFeedbackVibeStyle
static const char* str_feedback_vibe_style[] = {
    "fb_vibe_style_none",
    "fb_vibe_style_01",
    "fb_vibe_style_02",
    "fb_vibe_style_03",
    "fb_vibe_style_04",
    "fb_vibe_style_05",
    "fb_vibe_style_06",
    "fb_vibe_style_07",
    "fb_vibe_style_08",
    "fb_vibe_style_09",
    "fb_vibe_style_10",
    "fb_vibe_style_11",
    "fb_vibe_style_12",
    "fb_vibe_style_13",
    "fb_vibe_style_14",
    "fb_vibe_style_15",
    "fb_vibe_style_16",
    "fb_vibe_style_17",
    "fb_vibe_style_18",
    "fb_vibe_style_19",
    "fb_vibe_style_20",
};

static const char* str_shift_state[] = {"off", "on", "loc"};

static const char* str_drag_state[] = {
    "none",
    "left",
    "right",
    "up",
    "down",
    "invalid",
    "return"
};

static const char* str_sound_style[] = {
        "FB_SOUND_STYLE_NONE",
        "FB_SOUND_STYLE_01",
        "FB_SOUND_STYLE_02",
        "FB_SOUND_STYLE_03",
        "FB_SOUND_STYLE_04",
        "FB_SOUND_STYLE_05",
        "FB_SOUND_STYLE_06",
        "FB_SOUND_STYLE_07",
        "FB_SOUND_STYLE_08",
        "FB_SOUND_STYLE_09",
        "FB_SOUND_STYLE_10",
        "FB_SOUND_STYLE_11",
        "FB_SOUND_STYLE_12",
        "FB_SOUND_STYLE_13",
        "FB_SOUND_STYLE_14",
        "FB_SOUND_STYLE_15",
        "FB_SOUND_STYLE_16",
        "FB_SOUND_STYLE_17",
        "FB_SOUND_STYLE_18",
        "FB_SOUND_STYLE_19",
        "FB_SOUND_STYLE_20"
};

static const char* str_vibe_style[] = {
        "FB_VIBE_STYLE_NONE",
        "FB_VIBE_STYLE_01",
        "FB_VIBE_STYLE_02",
        "FB_VIBE_STYLE_03",
        "FB_VIBE_STYLE_04",
        "FB_VIBE_STYLE_05",
        "FB_VIBE_STYLE_06",
        "FB_VIBE_STYLE_07",
        "FB_VIBE_STYLE_08",
        "FB_VIBE_STYLE_09",
        "FB_VIBE_STYLE_10",
        "FB_VIBE_STYLE_11",
        "FB_VIBE_STYLE_12",
        "FB_VIBE_STYLE_13",
        "FB_VIBE_STYLE_14",
        "FB_VIBE_STYLE_15",
        "FB_VIBE_STYLE_16",
        "FB_VIBE_STYLE_17",
        "FB_VIBE_STYLE_18",
        "FB_VIBE_STYLE_19",
        "FB_VIBE_STYLE_20"
};

/*
static const char* layout_name_list[] = {
    "LYT_PORTRAIT_4X4_DEFAULT",
    "LYT_PORTRAIT_4X4_SYM",
    "LYT_PORTRAIT_4X4_NUMONLY",
    "LYT_PORTRAIT_4X4_MONTH",
    "LYT_PORTRAIT_4X4_IPv6_123",
    "LYT_PORTRAIT_4X4_IPv6_ABC",
    "LYT_PORTRAIT_QTY_DEFAULT",
    "LYT_PORTRAIT_QTY_KOREAN",
    "LYT_PORTRAIT_QTY_URL",
    "LYT_PORTRAIT_QTY_EMAIL",
    "LYT_PORTRAIT_MOA_KOREAN",
    "LYT_PORTRAIT_MOA_KOREAN_TIP",
    "LYT_PORTRAIT_MOA_MULTITOUCH",
    "LYT_LANDSCAPE_QTY_DEFAULT",
    "LYT_LANDSCAPE_QTY_KOREAN",
    "LYT_LANDSCAPE_QTY_URL",
    "LYT_LANDSCAPE_QTY_EMAIL",
    "LYT_LANDSCAPE_4X4_NUM",
    "LYT_LANDSCAPE_4X4_TELEPHONE",
    "LYT_LANDSCAPE_4X4_IPv6_123",
    "LYT_LANDSCAPE_4X4_IPv6_ABC",
    "LYT_LANDSCAPE_4X4_NUMONLY",

    "LYT_LANDSCAPE_MOA_KOREAN",

    "LYT_PORTRAIT_MOAKEY_POPUP_SIDE_LEFT",
    "LYT_PORTRAIT_MOAKEY_POPUP_SIDE_RIGHT",
    "LYT_PORTRAIT_MOAKEY_POPUP_CENTER",

    "LYT_LANDSCAPE_MOAKEY_POPUP_SIDE_LEFT",
    "LYT_LANDSCAPE_MOAKEY_POPUP_SIDE_RIGHT",
    "LYT_LANDSCAPE_MOAKEY_POPUP_CENTER",

    "LYT_PUNCTUATION_POPUP",
    "LYT_KOREAN_PUNCTUATION_POPUP",
    "LYT_URL_POPUP",
    "LYT_SCENETEXT_POPUP",
    "LYT_MOEUM_POPUP",

    "LYT_PORTRAIT_MOAKEY_POPUP_Q",
    "LYT_PORTRAIT_MOAKEY_POPUP_W",
    "LYT_PORTRAIT_MOAKEY_POPUP_E",
    "LYT_PORTRAIT_MOAKEY_POPUP_R",
    "LYT_PORTRAIT_MOAKEY_POPUP_T",

    "LYT_PORTRAIT_MOAKEY_POPUP_A",
    "LYT_PORTRAIT_MOAKEY_POPUP_S",
    "LYT_PORTRAIT_MOAKEY_POPUP_D",
    "LYT_PORTRAIT_MOAKEY_POPUP_F",
    "LYT_PORTRAIT_MOAKEY_POPUP_G",

    "LYT_PORTRAIT_MOAKEY_POPUP_Z",
    "LYT_PORTRAIT_MOAKEY_POPUP_X",
    "LYT_PORTRAIT_MOAKEY_POPUP_C",
    "LYT_PORTRAIT_MOAKEY_POPUP_V",

    "LYT_LANDSCAPE_MOAKEY_POPUP_Q",
    "LYT_LANDSCAPE_MOAKEY_POPUP_W",
    "LYT_LANDSCAPE_MOAKEY_POPUP_E",
    "LYT_LANDSCAPE_MOAKEY_POPUP_R",
    "LYT_LANDSCAPE_MOAKEY_POPUP_T",

    "LYT_LANDSCAPE_MOAKEY_POPUP_A",
    "LYT_LANDSCAPE_MOAKEY_POPUP_S",
    "LYT_LANDSCAPE_MOAKEY_POPUP_D",
    "LYT_LANDSCAPE_MOAKEY_POPUP_F",
    "LYT_LANDSCAPE_MOAKEY_POPUP_G",

    "LYT_LANDSCAPE_MOAKEY_POPUP_Z",
    "LYT_LANDSCAPE_MOAKEY_POPUP_X",
    "LYT_LANDSCAPE_MOAKEY_POPUP_C",
    "LYT_LANDSCAPE_MOAKEY_POPUP_V"
};*/

static const char* str_label_properties[] = {
    "label_properties_4X4_default_type",
    "label_properties_4X4_side_button_type",
    "label_properties_4X4_side_uiitem_type",
    "label_properties_4X4_softkeybar_type",
    "label_properties_4X4_num_type",
    "label_properties_4X4_sym_pagelabel_type",

    "label_properties_qty_default_type",
    "label_properties_qty_bottom_line_type",
    "label_properties_textmode_popup_type",
    "label_properties_4X4_asterisk_type",
    "label_properties_qty_www_type",
    "label_properties_4X4_www_type",
    "label_properties_langname",

    "label_properties_land_default_type",
    "label_properties_land_bottom_line_type",
    "label_properties_land_mode_change_label_type",
    "label_properties_land_symbol_label_type",
    "label_properties_land_www_type",

    "label_properties_4X4_korean_side_button_type",
    "label_properties_puntuation_button_type",
    "label_properties_qty_space_key_type",

    "label_properties_4X4_month_type",
    "label_properties_land_ip_normal",
    "label_properties_land_ip_abc",
    "label_properties_land_month",
};


static const char* str_modifier_decoration[] = {
    "none",
    "base",
    "popup",
    "space_arrow",
};

/*Please check the str_key with your custom_id enum defined in ise.cpp*/
static const char* str_key[] = {
        "KEY_KP1",
        "KEY_KP2",
        "KEY_KP3",
        "KEY_KP4",
        "KEY_KP5",
        "KEY_KP6",
        "KEY_KP7",
        "KEY_KP8",
        "KEY_KP9",
        "KEY_KP0",
       //
        "KEY_A",
        "KEY_B",
        "KEY_C",
        "KEY_D",
        "KEY_E",
        "KEY_F",
        "KEY_G",
        "KEY_H",
        "KEY_I",
        "KEY_J",
        "KEY_K",
        "KEY_L",
        "KEY_M",
        "KEY_N",
        "KEY_O",
        "KEY_P",
        "KEY_Q",
        "KEY_R",
        "KEY_S",
        "KEY_T",
        "KEY_U",
        "KEY_V",
        "KEY_W",
        "KEY_X",
        "KEY_Y",
        "KEY_Z",
        //
        "KEY_MODECHANGE",
        "KEY_SETTING",
        "KEY_ENTER",
        "KEY_LEFT",
        "KEY_RIGHT",
        "KEY_KPASTERISK",
        "KEY_DOT",
        "KEY_KPDOT",
        "CUSTOMID_WWWCOM",
        "CUSTOMID_OK",
        "CUSTOMID_HIDE",
        //"CUSTOMID_LANG_LABEL",
        "KEY_SHARP",
        "KEY_SLASH",
        "KEY_AT",
        "KEY_BACKSPACE",
        "KEY_KPMINUS",
        "KEY_KPPLUS",
        "KEY_LEFTSHIFT",
        "KEY_SPACE",

        "NOT_USED"

};
#endif
