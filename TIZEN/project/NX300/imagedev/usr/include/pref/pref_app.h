/*
*  prefman

* Copyright (c) 2000 - 2012 Samsung Electronics Co., Ltd. All rights reserved.

* Contact: Hyeog Man Kwon <hman.kwon@samsung.com>

* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at

* http://www.apache.org/licenses/LICENSE-2.0

* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.

*/


#ifndef __PREF_APP_ID_H__
#define __PREF_APP_ID_H__

#include <pref.h>

/**
 * Application-setting preference data structures
 */

typedef struct pref_app_s {
	pref_header_t header;

	s32 fno_index;
	s32 fno_index_other_mode;
	s32 shutter_speed_index;
	s32 shutter_speed_index_other_mode;
	s32 evc;
	s32 display_set;
	s32 smart_art;
	s32 scene_mode;
	s32 photo_size;
	s32 photo_size_3d;
	s32 photo_size_best_face;
	s32 photo_size_wifi_rvf;
	s32 mov_size;
	s32 mov_size_3d;
	s32 mov_ae_mode;
	s32 mov_quality;
	s32 mov_multi_motion;
	s32 mov_multi_motion_mini;
	s32 mov_fader;
	s32 mov_voice;
	s32 mov_wind_cut;
	s32 quality;
	s32 auto_creating_cap;
	s32 iso_pas;
	s32 iso_mov;
	s32 iso_pas_1_3;
	s32 iso_mov_1_3;
	s32 wb_type;
	s32 wb_k_value;
	s32 wb_auto_detail_ba_xy;
	s32 wb_daylight_detail_ba_xy;
	s32 wb_clody_detail_ba_xy;
	s32 wb_fluorescntW_detail_ba_xy;
	s32 wb_fluorescntN_detail_ba_xy;
	s32 wb_fluorescntD_detail_ba_xy;
	s32 wb_tungsten_detail_ba_xy;
	s32 wb_flash_detail_ba_xy;
	s32 wb_custom_detail_ba_xy;
	s32 wb_k_detail_ba_xy;
	s32 cwb_red;
	s32 cwb_green;
	s32 cwb_blue;
	s32 effect_mode;
	s32 effect_smart_filter;
	s32 effect_pw_type;
	s32 effect_standard_color;
	s32 effect_vivid_color;
	s32 effect_portrait_color;
	s32 effect_landscape_color;
	s32 effect_forest_color;
	s32 effect_retro_color;
	s32 effect_cool_color;
	s32 effect_calm_color;
	s32 effect_classic_color;
	s32 effect_custom_1_color;
	s32 effect_custom_2_color;
	s32 effect_custom_3_color;
	s32 effect_standard_saturation;
	s32 effect_vivid_saturation;
	s32 effect_portrait_saturation;
	s32 effect_landscape_saturation;
	s32 effect_forest_saturation;
	s32 effect_retro_saturation;
	s32 effect_cool_saturation;
	s32 effect_calm_saturation;
	s32 effect_classic_saturation;
	s32 effect_custom_1_saturation;
	s32 effect_custom_2_saturation;
	s32 effect_custom_3_saturation;
	s32 effect_standard_sharpness;
	s32 effect_vivid_sharpness;
	s32 effect_portrait_sharpness;
	s32 effect_landscape_sharpness;
	s32 effect_forest_sharpness;
	s32 effect_retro_sharpness;
	s32 effect_cool_sharpness;
	s32 effect_calm_sharpness;
	s32 effect_classic_sharpness;
	s32 effect_custom_1_sharpness;
	s32 effect_custom_2_sharpness;
	s32 effect_custom_3_sharpness;
	s32 effect_standard_contrast;
	s32 effect_vivid_contrast;
	s32 effect_portrait_contrast;
	s32 effect_landscape_contrast;
	s32 effect_forest_contrast;
	s32 effect_retro_contrast;
	s32 effect_cool_contrast;
	s32 effect_calm_contrast;
	s32 effect_classic_contrast;
	s32 effect_custom_1_contrast;
	s32 effect_custom_2_contrast;
	s32 effect_custom_3_contrast;
	s32 af_mode_smart_auto;
	s32 af_mode_mov;
	s32 af_mode_p;
	s32 af_mode_scene1;
	s32 af_mode_scene2;
	s32 af_area_p;
	s32 af_area_scene1;
	s32 af_area_scene2;
	s32 af_area_selection_af_pos_x;
	s32 af_area_selection_af_pos_y;
	s32 af_area_selection_af_width;
	s32 af_area_selection_af_height;
	s32 af_area_selection_af_box_size;
	s32 af_area_selection_af_touch_af;
	s32 mf_assist;
	s32 focus_peaking;
	s32 link_ae_to_af;
	s32 framing_mode;
	s32 ois;
	s32 drive_smart_auto;
	s32 drive_p;
	s32 drive_bulb;
	s32 drive_movie;
	s32 drive_scene1;
	s32 drive_scene2;
	s32 drive_scene3;
	s32 drive_timer;
	s32 drive_burst_frame;
	s32 panorama_type;
	s32 brk_ae_step;
	s32 brk_wb_set;
	s32 brk_pw_type;
	s32 flash_smart_auto;
	s32 flash_common;
	s32 flash_scene1;
	s32 flash_scene2;
	s32 flash_wifi;
	s32 flash_flash_ev;
	s32 metering;
	s32 one_shot_hdr;
	s32 color_space;
	s32 iso_step;
	s32 iso_expansion;
	s32 auto_iso_range;
	s32 auto_iso_range_1_3;
	s32 high_iso_nr;
	s32 long_term_nr;
	s32 af_priority;
	s32 distortion_correct;
	s32 ifn_aperture;
	s32 ifn_shutter_speed;
	s32 ifn_ev;
	s32 ifn_iso;
	s32 ifn_wb;
	s32 ifn_i_zoom;
	s32 ifn_i_effect;
	s32 ifn_i_color;
	s32 custom_menu;
	s32 user_display_icon;
	s32 user_display_date_time;
	s32 user_display_histogram;
	s32 user_display_distance_scale;
	s32 grid_line;
	s32 af_lamp;
	s32 bulb;
	s32 dmf;
	s32 language;
	s32 file_name;
	s32 file_no;
	s32 folder_type;
	s32 q_view;
	s32 disp_adjust;
	s32 disp_bright_level;
	s32 disp_auto_bright;
	s32 disp_color_xy;
	s32 display_save;
	s32 power_save;
	s32 timezone;
	s32 summer_time;
	s32 date_type;
	s32 time_type;
	s32 imprint;
	s32 help_display;
	s32 help_display_ce_show;
	s32 touch_operation;
	s32 sound_volume;
	s32 af_sound;
	s32 button_sound;
	s32 sensor_cleaning_action;
	s32 video_out;
	s32 anynet;
	s32 hdmi_size;
	s32 usb_type;
	s32 fw_update;
	s32 b_Factory_reset;
	s32 i_Off_Temperature;
	s32 b_Disable_Chinese_Language;
	s32 b_Disable_Display_Save;
	s32 b_Disable_Power_Save;
	s32 b_Disable_Movie_Rec_Limit;
	s32 b_Enable_No_Lens_Release;
	s32 b_Enable_Int_Error_Power_Off;
	s32 b_Disable_Watch_Dog;
	s32 ui_Capture_Release_Count;
	s32 b_Disable_Adj_Auto_Start;
	s32 b_Is_Marketing_Sample;
	s32 smart_pro;
	s32 smart_pro_beauty_face_detail_value;
	s32 smart_pro_macro_detail_value;
	s32 smart_pro_rich_tone_hdr;
	s32 smart_pro_action_freeze_detail_value;
	s32 smart_pro_waterfall_trace_detail_value;
	s32 smart_pro_light_trace_detail_value;
	s32 smart_pro_beautiful_sunset_detail_value;
	s32 smart_pro_blue_sky_detail_value;
	s32 smart_pro_natural_green_detail_value;
	s32 smart_pro_backlight_detail_value;
	s32 smart_pro_silhouette_detail_value;
	s32 smart_pro_vivid_fireworks_detail_value;
	u32 dcf_seed;
	s32 auto_3d_mode;
	s32 effect_off_color;
	s32 effect_off_saturation;
	s32 effect_off_sharpness;
	s32 effect_off_contrast;
	s32 smart_link;
	s32 smart_panel_custom_1;
	s32 smart_panel_custom_2;
	s32 smart_panel_custom_3;
	s32 evc_smart_auto;
	s32 fw_upgrade_check;
	s32 rvfapp_downloadflag;
	s32 wifi_privacy_lock;
	s32 stlapp_downloadflag;
	s8 stlapp_client[10][18];
	s32 var_evc;
	s32 leveler_adj_data_roll;
	s32 leveler_adj_data_pitch;
	s32 leveler_adj_data_x;
	s32 leveler_adj_data_y;
	s32 leveler_adj_data_z;
	s32 b_Enable_Adj_PTP_auto;
	s32 pb_volume;
	s32 pb_auto_rotate;
	s32 pb_display_set;
	s32 pb_share;
	s32 af_failed_release_enable;
	s32 e_3d_rec_mode;
	s32 e_3d_hdmi_output;
	s32 b_Is_CES_Version;
	s32 mode_select_expert;
	s32 mode_select_scene;
	s32 mode_select_wifi;
	s32 mov_size_nx2000;
	s32 photo_size_nx2000;
	s32 mode_select_POSITION;
	s32 gps_tagging;
	s32 gps_valid_time;
	s32 gps_location_display;
	s32 mode_style;
	s32 rev0_nx2000;
	s32 rev1_nx2000;
	s32 rev2_nx2000;
	s32 rev3_nx2000;
	s8 user_mode_setting0[256];
	s8 user_mode_setting1[256];
	s8 user_mode_setting2[256];
	s32 wb_type_3d;
	s32 wifi_sub_mode;
	s32 focus_peaking_level;
	s32 i_depth;
	s32 b_reboot_snapshot;
	s32 b_rtc_reset_state;
	s32 dual_band_mobile_ap;
	s8 gold_ver_name[512];
	s32 mic_level;
	s32 modedial_bg_onoff;
	s32 shutter_speed_min_index;
	s32 shutter_speed_min_auto;
	s32 pb_menu_slideshow_play_mode;
	s32 pb_menu_slideshow_interval;
	s32 pb_menu_slideshow_music;
	s32 pb_menu_slideshow_effect;
	s32 lens_button_speed;
	s32 dmf_resp;
	s32 sensor_cleaning_end;
	s8 Facebook_id[64];
	s8 Facebook_website_name[16];
	s8 Facebook_keyspec[64];
	s8 Facebook_sessionKey[64];
	s8 Facebook_persistKey[64];
	s8 Facebook_peopleId[64];
	s8 Picasa_id[64];
	s8 Picasa_website_name[16];
	s8 Picasa_keyspec[64];
	s8 Picasa_sessionKey[64];
	s8 Picasa_persistKey[64];
	s8 Picasa_peopleId[64];
	s8 YouTube_id[64];
	s8 YouTube_website_name[16];
	s8 YouTube_keyspec[64];
	s8 YouTube_sessionKey[64];
	s8 YouTube_persistKey[64];
	s8 YouTube_peopleId[64];
	s8 Photobucket_id[64];
	s8 Photobucket_website_name[16];
	s8 Photobucket_keyspec[64];
	s8 Photobucket_sessionKey[64];
	s8 Photobucket_persistKey[64];
	s8 Photobucket_peopleId[64];
	s8 AllSharePlay_id[64];
	s8 AllSharePlay_website_name[16];
	s8 AllSharePlay_keyspec[64];
	s8 AllSharePlay_sessionKey[64];
	s8 AllSharePlay_persistKey[64];
	s8 AllSharePlay_peopleId[64];
	s8 Me2Day_id[64];
	s8 Me2Day_website_name[16];
	s8 Me2Day_keyspec[64];
	s8 Me2Day_sessionKey[64];
	s8 Me2Day_persistKey[64];
	s8 Me2Day_peopleId[64];
	s8 Weibo_id[64];
	s8 Weibo_website_name[16];
	s8 Weibo_keyspec[64];
	s8 Weibo_sessionKey[64];
	s8 Weibo_persistKey[64];
	s8 Weibo_peopleId[64];
	s8 RenRen_id[64];
	s8 RenRen_website_name[16];
	s8 RenRen_keyspec[64];
	s8 RenRen_sessionKey[64];
	s8 RenRen_persistKey[64];
	s8 RenRen_peopleId[64];
	s8 Poco_id[64];
	s8 Poco_website_name[16];
	s8 Poco_keyspec[64];
	s8 Poco_sessionKey[64];
	s8 Poco_persistKey[64];
	s8 Poco_peopleId[64];
	s8 Vk_id[64];
	s8 Vk_website_name[16];
	s8 Vk_keyspec[64];
	s8 Vk_sessionKey[64];
	s8 Vk_persistKey[64];
	s8 Vk_peopleId[64];
	s8 SkyDrive_website_name[16];
	s8 SkyDrive_keyspec[64];
	s8 SkyDrive_sessionKey[64];
	s8 SkyDrive_persistKey[64];
	s8 Odnokla_id[64];
	s8 Odnokla_website_name[16];
	s8 Odnokla_keyspec[64];
	s8 Odnokla_sessionKey[64];
	s8 Odnokla_persistKey[64];
	s8 Odnokla_peopleId[64];
	s8 Kakao_id[64];
	s8 Kakao_website_name[16];
	s8 Kakao_keyspec[64];
	s8 Kakao_sessionKey[64];
	s8 Kakao_persistKey[64];
	s8 Kakao_peopleId[64];
	s8 Kakao_accessToken[128];
	s8 Kakao_refreshToken[128];
	s8 WebStorage_id[32];
	s8 WebStorage_pw[32];
	s8 WebStorage_userid[64];
	s8 WebStorage_authToken[64];
	s8 WebStorage_authTokenSecret[64];
	s8 WebStorage_AccessToken[64];
	s8 WebStorage_AccessTokenSecret[64];
	s8 Email_SndEmailAddr[64];
	s8 Email_RcvEmailAddr[30][64];
	s8 Email_UserName[192];
	s8 Email_UserEmail[64];
	s32 Email_pw_onoff;
	s32 Email_SavedRcvEmailNum;
	s32 Email_EmailPassword;
	s32 Email_SavedSndListNum;
	s8 Email_LastestSender[5][128];
	s8 FirmNoti_Ok;
	s8 FirmNoti_Notshow;
	s32 SavedIDNum;
	s8 LastestID[5][192];
	s8 AllShareTvLinkNotFirstRun;
	s8 PcBackupNotFirstRun;
	s8 SmartphoneLinkNotFirstRun;
	s8 SmartphoneLinkMobileMacAddr[6];
	s8 FolderName[128];
	s8 WebStorageServerName[64];
	s8 CloudUploadSize;
	s8 DLNAAccessControl;
	s32 signature;
	s32 checksum;
	s8 last_ap[129];
	s8 last_autobackup_ap[129];
	s8 TvLinkAllowedDeviceList_Name[16][128];
	s8 TvLinkAllowedDeviceList_MacAddr[16][18];
	s8 wifi_privacy_lock_passwd[9];

} __ATTRIB_PACK__ pref_app_t;

/** Default system preference */
extern const pref_app_t pref_app_default;

/**
 * Application preference offsets
 */
#define APPPREF_FNO_INDEX PREF_OFFSET(pref_app_t, fno_index)
#define APPPREF_FNO_INDEX_OTHER_MODE PREF_OFFSET(pref_app_t, fno_index_other_mode)
#define APPPREF_SHUTTER_SPEED_INDEX PREF_OFFSET(pref_app_t, shutter_speed_index)
#define APPPREF_SHUTTER_SPEED_INDEX_OTHER_MODE PREF_OFFSET(pref_app_t, shutter_speed_index_other_mode)
#define APPPREF_EVC PREF_OFFSET(pref_app_t, evc)
#define APPPREF_DISPLAY_SET PREF_OFFSET(pref_app_t, display_set)
#define APPPREF_SMART_ART PREF_OFFSET(pref_app_t, smart_art)
#define APPPREF_SCENE_MODE PREF_OFFSET(pref_app_t, scene_mode)
#define APPPREF_PHOTO_SIZE PREF_OFFSET(pref_app_t, photo_size)
#define APPPREF_PHOTO_SIZE_3D PREF_OFFSET(pref_app_t, photo_size_3d)
#define APPPREF_PHOTO_SIZE_BEST_FACE PREF_OFFSET(pref_app_t, photo_size_best_face)
#define APPPREF_PHOTO_SIZE_WIFI_RVF PREF_OFFSET(pref_app_t, photo_size_wifi_rvf)
#define APPPREF_MOV_SIZE PREF_OFFSET(pref_app_t, mov_size)
#define APPPREF_MOV_SIZE_3D PREF_OFFSET(pref_app_t, mov_size_3d)
#define APPPREF_MOV_AE_MODE PREF_OFFSET(pref_app_t, mov_ae_mode)
#define APPPREF_MOV_QUALITY PREF_OFFSET(pref_app_t, mov_quality)
#define APPPREF_MOV_MULTI_MOTION PREF_OFFSET(pref_app_t, mov_multi_motion)
#define APPPREF_MOV_MULTI_MOTION_MINI PREF_OFFSET(pref_app_t, mov_multi_motion_mini)
#define APPPREF_MOV_FADER PREF_OFFSET(pref_app_t, mov_fader)
#define APPPREF_MOV_VOICE PREF_OFFSET(pref_app_t, mov_voice)
#define APPPREF_MOV_WIND_CUT PREF_OFFSET(pref_app_t, mov_wind_cut)
#define APPPREF_QUALITY PREF_OFFSET(pref_app_t, quality)
#define APPPREF_AUTO_CREATING_CAP PREF_OFFSET(pref_app_t, auto_creating_cap)
#define APPPREF_ISO_PAS PREF_OFFSET(pref_app_t, iso_pas)
#define APPPREF_ISO_MOV PREF_OFFSET(pref_app_t, iso_mov)
#define APPPREF_ISO_PAS_1_3 PREF_OFFSET(pref_app_t, iso_pas_1_3)
#define APPPREF_ISO_MOV_1_3 PREF_OFFSET(pref_app_t, iso_mov_1_3)
#define APPPREF_WB_TYPE PREF_OFFSET(pref_app_t, wb_type)
#define APPPREF_WB_K_VALUE PREF_OFFSET(pref_app_t, wb_k_value)
#define APPPREF_WB_AUTO_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_auto_detail_ba_xy)
#define APPPREF_WB_DAYLIGHT_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_daylight_detail_ba_xy)
#define APPPREF_WB_CLODY_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_clody_detail_ba_xy)
#define APPPREF_WB_FLUORESCNTW_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_fluorescntW_detail_ba_xy)
#define APPPREF_WB_FLUORESCNTN_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_fluorescntN_detail_ba_xy)
#define APPPREF_WB_FLUORESCNTD_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_fluorescntD_detail_ba_xy)
#define APPPREF_WB_TUNGSTEN_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_tungsten_detail_ba_xy)
#define APPPREF_WB_FLASH_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_flash_detail_ba_xy)
#define APPPREF_WB_CUSTOM_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_custom_detail_ba_xy)
#define APPPREF_WB_K_DETAIL_BA_XY PREF_OFFSET(pref_app_t, wb_k_detail_ba_xy)
#define APPPREF_CWB_RED PREF_OFFSET(pref_app_t, cwb_red)
#define APPPREF_CWB_GREEN PREF_OFFSET(pref_app_t, cwb_green)
#define APPPREF_CWB_BLUE PREF_OFFSET(pref_app_t, cwb_blue)
#define APPPREF_EFFECT_MODE PREF_OFFSET(pref_app_t, effect_mode)
#define APPPREF_EFFECT_SMART_FILTER PREF_OFFSET(pref_app_t, effect_smart_filter)
#define APPPREF_EFFECT_PW_TYPE PREF_OFFSET(pref_app_t, effect_pw_type)
#define APPPREF_EFFECT_STANDARD_COLOR PREF_OFFSET(pref_app_t, effect_standard_color)
#define APPPREF_EFFECT_VIVID_COLOR PREF_OFFSET(pref_app_t, effect_vivid_color)
#define APPPREF_EFFECT_PORTRAIT_COLOR PREF_OFFSET(pref_app_t, effect_portrait_color)
#define APPPREF_EFFECT_LANDSCAPE_COLOR PREF_OFFSET(pref_app_t, effect_landscape_color)
#define APPPREF_EFFECT_FOREST_COLOR PREF_OFFSET(pref_app_t, effect_forest_color)
#define APPPREF_EFFECT_RETRO_COLOR PREF_OFFSET(pref_app_t, effect_retro_color)
#define APPPREF_EFFECT_COOL_COLOR PREF_OFFSET(pref_app_t, effect_cool_color)
#define APPPREF_EFFECT_CALM_COLOR PREF_OFFSET(pref_app_t, effect_calm_color)
#define APPPREF_EFFECT_CLASSIC_COLOR PREF_OFFSET(pref_app_t, effect_classic_color)
#define APPPREF_EFFECT_CUSTOM_1_COLOR PREF_OFFSET(pref_app_t, effect_custom_1_color)
#define APPPREF_EFFECT_CUSTOM_2_COLOR PREF_OFFSET(pref_app_t, effect_custom_2_color)
#define APPPREF_EFFECT_CUSTOM_3_COLOR PREF_OFFSET(pref_app_t, effect_custom_3_color)
#define APPPREF_EFFECT_STANDARD_SATURATION PREF_OFFSET(pref_app_t, effect_standard_saturation)
#define APPPREF_EFFECT_VIVID_SATURATION PREF_OFFSET(pref_app_t, effect_vivid_saturation)
#define APPPREF_EFFECT_PORTRAIT_SATURATION PREF_OFFSET(pref_app_t, effect_portrait_saturation)
#define APPPREF_EFFECT_LANDSCAPE_SATURATION PREF_OFFSET(pref_app_t, effect_landscape_saturation)
#define APPPREF_EFFECT_FOREST_SATURATION PREF_OFFSET(pref_app_t, effect_forest_saturation)
#define APPPREF_EFFECT_RETRO_SATURATION PREF_OFFSET(pref_app_t, effect_retro_saturation)
#define APPPREF_EFFECT_COOL_SATURATION PREF_OFFSET(pref_app_t, effect_cool_saturation)
#define APPPREF_EFFECT_CALM_SATURATION PREF_OFFSET(pref_app_t, effect_calm_saturation)
#define APPPREF_EFFECT_CLASSIC_SATURATION PREF_OFFSET(pref_app_t, effect_classic_saturation)
#define APPPREF_EFFECT_CUSTOM_1_SATURATION PREF_OFFSET(pref_app_t, effect_custom_1_saturation)
#define APPPREF_EFFECT_CUSTOM_2_SATURATION PREF_OFFSET(pref_app_t, effect_custom_2_saturation)
#define APPPREF_EFFECT_CUSTOM_3_SATURATION PREF_OFFSET(pref_app_t, effect_custom_3_saturation)
#define APPPREF_EFFECT_STANDARD_SHARPNESS PREF_OFFSET(pref_app_t, effect_standard_sharpness)
#define APPPREF_EFFECT_VIVID_SHARPNESS PREF_OFFSET(pref_app_t, effect_vivid_sharpness)
#define APPPREF_EFFECT_PORTRAIT_SHARPNESS PREF_OFFSET(pref_app_t, effect_portrait_sharpness)
#define APPPREF_EFFECT_LANDSCAPE_SHARPNESS PREF_OFFSET(pref_app_t, effect_landscape_sharpness)
#define APPPREF_EFFECT_FOREST_SHARPNESS PREF_OFFSET(pref_app_t, effect_forest_sharpness)
#define APPPREF_EFFECT_RETRO_SHARPNESS PREF_OFFSET(pref_app_t, effect_retro_sharpness)
#define APPPREF_EFFECT_COOL_SHARPNESS PREF_OFFSET(pref_app_t, effect_cool_sharpness)
#define APPPREF_EFFECT_CALM_SHARPNESS PREF_OFFSET(pref_app_t, effect_calm_sharpness)
#define APPPREF_EFFECT_CLASSIC_SHARPNESS PREF_OFFSET(pref_app_t, effect_classic_sharpness)
#define APPPREF_EFFECT_CUSTOM_1_SHARPNESS PREF_OFFSET(pref_app_t, effect_custom_1_sharpness)
#define APPPREF_EFFECT_CUSTOM_2_SHARPNESS PREF_OFFSET(pref_app_t, effect_custom_2_sharpness)
#define APPPREF_EFFECT_CUSTOM_3_SHARPNESS PREF_OFFSET(pref_app_t, effect_custom_3_sharpness)
#define APPPREF_EFFECT_STANDARD_CONTRAST PREF_OFFSET(pref_app_t, effect_standard_contrast)
#define APPPREF_EFFECT_VIVID_CONTRAST PREF_OFFSET(pref_app_t, effect_vivid_contrast)
#define APPPREF_EFFECT_PORTRAIT_CONTRAST PREF_OFFSET(pref_app_t, effect_portrait_contrast)
#define APPPREF_EFFECT_LANDSCAPE_CONTRAST PREF_OFFSET(pref_app_t, effect_landscape_contrast)
#define APPPREF_EFFECT_FOREST_CONTRAST PREF_OFFSET(pref_app_t, effect_forest_contrast)
#define APPPREF_EFFECT_RETRO_CONTRAST PREF_OFFSET(pref_app_t, effect_retro_contrast)
#define APPPREF_EFFECT_COOL_CONTRAST PREF_OFFSET(pref_app_t, effect_cool_contrast)
#define APPPREF_EFFECT_CALM_CONTRAST PREF_OFFSET(pref_app_t, effect_calm_contrast)
#define APPPREF_EFFECT_CLASSIC_CONTRAST PREF_OFFSET(pref_app_t, effect_classic_contrast)
#define APPPREF_EFFECT_CUSTOM_1_CONTRAST PREF_OFFSET(pref_app_t, effect_custom_1_contrast)
#define APPPREF_EFFECT_CUSTOM_2_CONTRAST PREF_OFFSET(pref_app_t, effect_custom_2_contrast)
#define APPPREF_EFFECT_CUSTOM_3_CONTRAST PREF_OFFSET(pref_app_t, effect_custom_3_contrast)
#define APPPREF_AF_MODE_SMART_AUTO PREF_OFFSET(pref_app_t, af_mode_smart_auto)
#define APPPREF_AF_MODE_MOV PREF_OFFSET(pref_app_t, af_mode_mov)
#define APPPREF_AF_MODE_P PREF_OFFSET(pref_app_t, af_mode_p)
#define APPPREF_AF_MODE_SCENE1 PREF_OFFSET(pref_app_t, af_mode_scene1)
#define APPPREF_AF_MODE_SCENE2 PREF_OFFSET(pref_app_t, af_mode_scene2)
#define APPPREF_AF_AREA_P PREF_OFFSET(pref_app_t, af_area_p)
#define APPPREF_AF_AREA_SCENE1 PREF_OFFSET(pref_app_t, af_area_scene1)
#define APPPREF_AF_AREA_SCENE2 PREF_OFFSET(pref_app_t, af_area_scene2)
#define APPPREF_AF_AREA_SELECTION_AF_POS_X PREF_OFFSET(pref_app_t, af_area_selection_af_pos_x)
#define APPPREF_AF_AREA_SELECTION_AF_POS_Y PREF_OFFSET(pref_app_t, af_area_selection_af_pos_y)
#define APPPREF_AF_AREA_SELECTION_AF_WIDTH PREF_OFFSET(pref_app_t, af_area_selection_af_width)
#define APPPREF_AF_AREA_SELECTION_AF_HEIGHT PREF_OFFSET(pref_app_t, af_area_selection_af_height)
#define APPPREF_AF_AREA_SELECTION_AF_BOX_SIZE PREF_OFFSET(pref_app_t, af_area_selection_af_box_size)
#define APPPREF_AF_AREA_SELECTION_AF_TOUCH_AF PREF_OFFSET(pref_app_t, af_area_selection_af_touch_af)
#define APPPREF_MF_ASSIST PREF_OFFSET(pref_app_t, mf_assist)
#define APPPREF_FOCUS_PEAKING PREF_OFFSET(pref_app_t, focus_peaking)
#define APPPREF_LINK_AE_TO_AF PREF_OFFSET(pref_app_t, link_ae_to_af)
#define APPPREF_FRAMING_MODE PREF_OFFSET(pref_app_t, framing_mode)
#define APPPREF_OIS PREF_OFFSET(pref_app_t, ois)
#define APPPREF_DRIVE_SMART_AUTO PREF_OFFSET(pref_app_t, drive_smart_auto)
#define APPPREF_DRIVE_P PREF_OFFSET(pref_app_t, drive_p)
#define APPPREF_DRIVE_BULB PREF_OFFSET(pref_app_t, drive_bulb)
#define APPPREF_DRIVE_MOVIE PREF_OFFSET(pref_app_t, drive_movie)
#define APPPREF_DRIVE_SCENE1 PREF_OFFSET(pref_app_t, drive_scene1)
#define APPPREF_DRIVE_SCENE2 PREF_OFFSET(pref_app_t, drive_scene2)
#define APPPREF_DRIVE_SCENE3 PREF_OFFSET(pref_app_t, drive_scene3)
#define APPPREF_DRIVE_TIMER PREF_OFFSET(pref_app_t, drive_timer)
#define APPPREF_DRIVE_BURST_FRAME PREF_OFFSET(pref_app_t, drive_burst_frame)
#define APPPREF_PANORAMA_TYPE PREF_OFFSET(pref_app_t, panorama_type)
#define APPPREF_BRK_AE_STEP PREF_OFFSET(pref_app_t, brk_ae_step)
#define APPPREF_BRK_WB_SET PREF_OFFSET(pref_app_t, brk_wb_set)
#define APPPREF_BRK_PW_TYPE PREF_OFFSET(pref_app_t, brk_pw_type)
#define APPPREF_FLASH_SMART_AUTO PREF_OFFSET(pref_app_t, flash_smart_auto)
#define APPPREF_FLASH_COMMON PREF_OFFSET(pref_app_t, flash_common)
#define APPPREF_FLASH_SCENE1 PREF_OFFSET(pref_app_t, flash_scene1)
#define APPPREF_FLASH_SCENE2 PREF_OFFSET(pref_app_t, flash_scene2)
#define APPPREF_FLASH_WIFI PREF_OFFSET(pref_app_t, flash_wifi)
#define APPPREF_FLASH_FLASH_EV PREF_OFFSET(pref_app_t, flash_flash_ev)
#define APPPREF_METERING PREF_OFFSET(pref_app_t, metering)
#define APPPREF_ONE_SHOT_HDR PREF_OFFSET(pref_app_t, one_shot_hdr)
#define APPPREF_COLOR_SPACE PREF_OFFSET(pref_app_t, color_space)
#define APPPREF_ISO_STEP PREF_OFFSET(pref_app_t, iso_step)
#define APPPREF_ISO_EXPANSION PREF_OFFSET(pref_app_t, iso_expansion)
#define APPPREF_AUTO_ISO_RANGE PREF_OFFSET(pref_app_t, auto_iso_range)
#define APPPREF_AUTO_ISO_RANGE_1_3 PREF_OFFSET(pref_app_t, auto_iso_range_1_3)
#define APPPREF_HIGH_ISO_NR PREF_OFFSET(pref_app_t, high_iso_nr)
#define APPPREF_LONG_TERM_NR PREF_OFFSET(pref_app_t, long_term_nr)
#define APPPREF_AF_PRIORITY PREF_OFFSET(pref_app_t, af_priority)
#define APPPREF_DISTORTION_CORRECT PREF_OFFSET(pref_app_t, distortion_correct)
#define APPPREF_IFN_APERTURE PREF_OFFSET(pref_app_t, ifn_aperture)
#define APPPREF_IFN_SHUTTER_SPEED PREF_OFFSET(pref_app_t, ifn_shutter_speed)
#define APPPREF_IFN_EV PREF_OFFSET(pref_app_t, ifn_ev)
#define APPPREF_IFN_ISO PREF_OFFSET(pref_app_t, ifn_iso)
#define APPPREF_IFN_WB PREF_OFFSET(pref_app_t, ifn_wb)
#define APPPREF_IFN_I_ZOOM PREF_OFFSET(pref_app_t, ifn_i_zoom)
#define APPPREF_IFN_I_EFFECT PREF_OFFSET(pref_app_t, ifn_i_effect)
#define APPPREF_IFN_I_COLOR PREF_OFFSET(pref_app_t, ifn_i_color)
#define APPPREF_CUSTOM_MENU PREF_OFFSET(pref_app_t, custom_menu)
#define APPPREF_USER_DISPLAY_ICON PREF_OFFSET(pref_app_t, user_display_icon)
#define APPPREF_USER_DISPLAY_DATE_TIME PREF_OFFSET(pref_app_t, user_display_date_time)
#define APPPREF_USER_DISPLAY_HISTOGRAM PREF_OFFSET(pref_app_t, user_display_histogram)
#define APPPREF_USER_DISPLAY_DISTANCE_SCALE PREF_OFFSET(pref_app_t, user_display_distance_scale)
#define APPPREF_GRID_LINE PREF_OFFSET(pref_app_t, grid_line)
#define APPPREF_AF_LAMP PREF_OFFSET(pref_app_t, af_lamp)
#define APPPREF_BULB PREF_OFFSET(pref_app_t, bulb)
#define APPPREF_DMF PREF_OFFSET(pref_app_t, dmf)
#define APPPREF_LANGUAGE PREF_OFFSET(pref_app_t, language)
#define APPPREF_FILE_NAME PREF_OFFSET(pref_app_t, file_name)
#define APPPREF_FILE_NO PREF_OFFSET(pref_app_t, file_no)
#define APPPREF_FOLDER_TYPE PREF_OFFSET(pref_app_t, folder_type)
#define APPPREF_Q_VIEW PREF_OFFSET(pref_app_t, q_view)
#define APPPREF_DISP_ADJUST PREF_OFFSET(pref_app_t, disp_adjust)
#define APPPREF_DISP_BRIGHT_LEVEL PREF_OFFSET(pref_app_t, disp_bright_level)
#define APPPREF_DISP_AUTO_BRIGHT PREF_OFFSET(pref_app_t, disp_auto_bright)
#define APPPREF_DISP_COLOR_XY PREF_OFFSET(pref_app_t, disp_color_xy)
#define APPPREF_DISPLAY_SAVE PREF_OFFSET(pref_app_t, display_save)
#define APPPREF_POWER_SAVE PREF_OFFSET(pref_app_t, power_save)
#define APPPREF_TIMEZONE PREF_OFFSET(pref_app_t, timezone)
#define APPPREF_SUMMER_TIME PREF_OFFSET(pref_app_t, summer_time)
#define APPPREF_DATE_TYPE PREF_OFFSET(pref_app_t, date_type)
#define APPPREF_TIME_TYPE PREF_OFFSET(pref_app_t, time_type)
#define APPPREF_IMPRINT PREF_OFFSET(pref_app_t, imprint)
#define APPPREF_HELP_DISPLAY PREF_OFFSET(pref_app_t, help_display)
#define APPPREF_HELP_DISPLAY_CE_SHOW PREF_OFFSET(pref_app_t, help_display_ce_show)
#define APPPREF_TOUCH_OPERATION PREF_OFFSET(pref_app_t, touch_operation)
#define APPPREF_SOUND_VOLUME PREF_OFFSET(pref_app_t, sound_volume)
#define APPPREF_AF_SOUND PREF_OFFSET(pref_app_t, af_sound)
#define APPPREF_BUTTON_SOUND PREF_OFFSET(pref_app_t, button_sound)
#define APPPREF_SENSOR_CLEANING_ACTION PREF_OFFSET(pref_app_t, sensor_cleaning_action)
#define APPPREF_VIDEO_OUT PREF_OFFSET(pref_app_t, video_out)
#define APPPREF_ANYNET PREF_OFFSET(pref_app_t, anynet)
#define APPPREF_HDMI_SIZE PREF_OFFSET(pref_app_t, hdmi_size)
#define APPPREF_USB_TYPE PREF_OFFSET(pref_app_t, usb_type)
#define APPPREF_FW_UPDATE PREF_OFFSET(pref_app_t, fw_update)
#define APPPREF_B_FACTORY_RESET PREF_OFFSET(pref_app_t, b_Factory_reset)
#define APPPREF_I_OFF_TEMPERATURE PREF_OFFSET(pref_app_t, i_Off_Temperature)
#define APPPREF_B_DISABLE_CHINESE_LANGUAGE PREF_OFFSET(pref_app_t, b_Disable_Chinese_Language)
#define APPPREF_B_DISABLE_DISPLAY_SAVE PREF_OFFSET(pref_app_t, b_Disable_Display_Save)
#define APPPREF_B_DISABLE_POWER_SAVE PREF_OFFSET(pref_app_t, b_Disable_Power_Save)
#define APPPREF_B_DISABLE_MOVIE_REC_LIMIT PREF_OFFSET(pref_app_t, b_Disable_Movie_Rec_Limit)
#define APPPREF_B_ENABLE_NO_LENS_RELEASE PREF_OFFSET(pref_app_t, b_Enable_No_Lens_Release)
#define APPPREF_B_ENABLE_INT_ERROR_POWER_OFF PREF_OFFSET(pref_app_t, b_Enable_Int_Error_Power_Off)
#define APPPREF_B_DISABLE_WATCH_DOG PREF_OFFSET(pref_app_t, b_Disable_Watch_Dog)
#define APPPREF_UI_CAPTURE_RELEASE_COUNT PREF_OFFSET(pref_app_t, ui_Capture_Release_Count)
#define APPPREF_B_DISABLE_ADJ_AUTO_START PREF_OFFSET(pref_app_t, b_Disable_Adj_Auto_Start)
#define APPPREF_B_IS_MARKETING_SAMPLE PREF_OFFSET(pref_app_t, b_Is_Marketing_Sample)
#define APPPREF_SMART_PRO PREF_OFFSET(pref_app_t, smart_pro)
#define APPPREF_SMART_PRO_BEAUTY_FACE_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_beauty_face_detail_value)
#define APPPREF_SMART_PRO_MACRO_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_macro_detail_value)
#define APPPREF_SMART_PRO_RICH_TONE_HDR PREF_OFFSET(pref_app_t, smart_pro_rich_tone_hdr)
#define APPPREF_SMART_PRO_ACTION_FREEZE_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_action_freeze_detail_value)
#define APPPREF_SMART_PRO_WATERFALL_TRACE_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_waterfall_trace_detail_value)
#define APPPREF_SMART_PRO_LIGHT_TRACE_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_light_trace_detail_value)
#define APPPREF_SMART_PRO_BEAUTIFUL_SUNSET_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_beautiful_sunset_detail_value)
#define APPPREF_SMART_PRO_BLUE_SKY_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_blue_sky_detail_value)
#define APPPREF_SMART_PRO_NATURAL_GREEN_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_natural_green_detail_value)
#define APPPREF_SMART_PRO_BACKLIGHT_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_backlight_detail_value)
#define APPPREF_SMART_PRO_SILHOUETTE_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_silhouette_detail_value)
#define APPPREF_SMART_PRO_VIVID_FIREWORKS_DETAIL_VALUE PREF_OFFSET(pref_app_t, smart_pro_vivid_fireworks_detail_value)
#define APPPREF_DCF_SEED PREF_OFFSET(pref_app_t, dcf_seed)
#define APPPREF_AUTO_3D_MODE PREF_OFFSET(pref_app_t, auto_3d_mode)
#define APPPREF_EFFECT_OFF_COLOR PREF_OFFSET(pref_app_t, effect_off_color)
#define APPPREF_EFFECT_OFF_SATURATION PREF_OFFSET(pref_app_t, effect_off_saturation)
#define APPPREF_EFFECT_OFF_SHARPNESS PREF_OFFSET(pref_app_t, effect_off_sharpness)
#define APPPREF_EFFECT_OFF_CONTRAST PREF_OFFSET(pref_app_t, effect_off_contrast)
#define APPPREF_SMART_LINK PREF_OFFSET(pref_app_t, smart_link)
#define APPPREF_SMART_PANEL_CUSTOM_1 PREF_OFFSET(pref_app_t, smart_panel_custom_1)
#define APPPREF_SMART_PANEL_CUSTOM_2 PREF_OFFSET(pref_app_t, smart_panel_custom_2)
#define APPPREF_SMART_PANEL_CUSTOM_3 PREF_OFFSET(pref_app_t, smart_panel_custom_3)
#define APPPREF_EVC_SMART_AUTO PREF_OFFSET(pref_app_t, evc_smart_auto)
#define APPPREF_FW_UPGRADE_CHECK PREF_OFFSET(pref_app_t, fw_upgrade_check)
#define APPPREF_RVFAPP_DOWNLOADFLAG PREF_OFFSET(pref_app_t, rvfapp_downloadflag)
#define APPPREF_WIFI_PRIVACY_LOCK PREF_OFFSET(pref_app_t, wifi_privacy_lock)
#define APPPREF_STLAPP_DOWNLOADFLAG PREF_OFFSET(pref_app_t, stlapp_downloadflag)
#define APPPREF_STLAPP_CLIENT PREF_OFFSET(pref_app_t, stlapp_client)
#define APPPREF_VAR_EVC PREF_OFFSET(pref_app_t, var_evc)
#define APPPREF_LEVELER_ADJ_DATA_ROLL PREF_OFFSET(pref_app_t, leveler_adj_data_roll)
#define APPPREF_LEVELER_ADJ_DATA_PITCH PREF_OFFSET(pref_app_t, leveler_adj_data_pitch)
#define APPPREF_LEVELER_ADJ_DATA_X PREF_OFFSET(pref_app_t, leveler_adj_data_x)
#define APPPREF_LEVELER_ADJ_DATA_Y PREF_OFFSET(pref_app_t, leveler_adj_data_y)
#define APPPREF_LEVELER_ADJ_DATA_Z PREF_OFFSET(pref_app_t, leveler_adj_data_z)
#define APPPREF_B_ENABLE_ADJ_PTP_AUTO PREF_OFFSET(pref_app_t, b_Enable_Adj_PTP_auto)
#define APPPREF_PB_VOLUME PREF_OFFSET(pref_app_t, pb_volume)
#define APPPREF_PB_AUTO_ROTATE PREF_OFFSET(pref_app_t, pb_auto_rotate)
#define APPPREF_PB_DISPLAY_SET PREF_OFFSET(pref_app_t, pb_display_set)
#define APPPREF_PB_SHARE PREF_OFFSET(pref_app_t, pb_share)
#define APPPREF_AF_FAILED_RELEASE_ENABLE PREF_OFFSET(pref_app_t, af_failed_release_enable)
#define APPPREF_E_3D_REC_MODE PREF_OFFSET(pref_app_t, e_3d_rec_mode)
#define APPPREF_E_3D_HDMI_OUTPUT PREF_OFFSET(pref_app_t, e_3d_hdmi_output)
#define APPPREF_B_IS_CES_VERSION PREF_OFFSET(pref_app_t, b_Is_CES_Version)
#define APPPREF_MODE_SELECT_EXPERT PREF_OFFSET(pref_app_t, mode_select_expert)
#define APPPREF_MODE_SELECT_SCENE PREF_OFFSET(pref_app_t, mode_select_scene)
#define APPPREF_MODE_SELECT_WIFI PREF_OFFSET(pref_app_t, mode_select_wifi)
#define APPPREF_MOV_SIZE_NX2000 PREF_OFFSET(pref_app_t, mov_size_nx2000)
#define APPPREF_PHOTO_SIZE_NX2000 PREF_OFFSET(pref_app_t, photo_size_nx2000)
#define APPPREF_MODE_SELECT_POSITION PREF_OFFSET(pref_app_t, mode_select_POSITION)
#define APPPREF_GPS_TAGGING PREF_OFFSET(pref_app_t, gps_tagging)
#define APPPREF_GPS_VALID_TIME PREF_OFFSET(pref_app_t, gps_valid_time)
#define APPPREF_GPS_LOCATION_DISPLAY PREF_OFFSET(pref_app_t, gps_location_display)
#define APPPREF_MODE_STYLE PREF_OFFSET(pref_app_t, mode_style)
#define APPPREF_REV0_NX2000 PREF_OFFSET(pref_app_t, rev0_nx2000)
#define APPPREF_REV1_NX2000 PREF_OFFSET(pref_app_t, rev1_nx2000)
#define APPPREF_REV2_NX2000 PREF_OFFSET(pref_app_t, rev2_nx2000)
#define APPPREF_REV3_NX2000 PREF_OFFSET(pref_app_t, rev3_nx2000)
#define APPPREF_USER_MODE_SETTING0 PREF_OFFSET(pref_app_t, user_mode_setting0)
#define APPPREF_USER_MODE_SETTING1 PREF_OFFSET(pref_app_t, user_mode_setting1)
#define APPPREF_USER_MODE_SETTING2 PREF_OFFSET(pref_app_t, user_mode_setting2)
#define APPPREF_WB_TYPE_3D PREF_OFFSET(pref_app_t, wb_type_3d)
#define APPPREF_WIFI_SUB_MODE PREF_OFFSET(pref_app_t, wifi_sub_mode)
#define APPPREF_FOCUS_PEAKING_LEVEL PREF_OFFSET(pref_app_t, focus_peaking_level)
#define APPPREF_I_DEPTH PREF_OFFSET(pref_app_t, i_depth)
#define APPPREF_B_REBOOT_SNAPSHOT PREF_OFFSET(pref_app_t, b_reboot_snapshot)
#define APPPREF_B_RTC_RESET_STATE PREF_OFFSET(pref_app_t, b_rtc_reset_state)
#define APPPREF_DUAL_BAND_MOBILE_AP PREF_OFFSET(pref_app_t, dual_band_mobile_ap)
#define APPPREF_GOLD_VER_NAME PREF_OFFSET(pref_app_t, gold_ver_name)
#define APPPREF_MIC_LEVEL PREF_OFFSET(pref_app_t, mic_level)
#define APPPREF_MODEDIAL_BG_ONOFF PREF_OFFSET(pref_app_t, modedial_bg_onoff)
#define APPPREF_SHUTTER_SPEED_MIN_INDEX PREF_OFFSET(pref_app_t, shutter_speed_min_index)
#define APPPREF_SHUTTER_SPEED_MIN_AUTO PREF_OFFSET(pref_app_t, shutter_speed_min_auto)
#define APPPREF_PB_MENU_SLIDESHOW_PLAY_MODE PREF_OFFSET(pref_app_t, pb_menu_slideshow_play_mode)
#define APPPREF_PB_MENU_SLIDESHOW_INTERVAL PREF_OFFSET(pref_app_t, pb_menu_slideshow_interval)
#define APPPREF_PB_MENU_SLIDESHOW_MUSIC PREF_OFFSET(pref_app_t, pb_menu_slideshow_music)
#define APPPREF_PB_MENU_SLIDESHOW_EFFECT PREF_OFFSET(pref_app_t, pb_menu_slideshow_effect)
#define APPPREF_LENS_BUTTON_SPEED PREF_OFFSET(pref_app_t, lens_button_speed)
#define APPPREF_DMF_RESP PREF_OFFSET(pref_app_t, dmf_resp)
#define APPPREF_SENSOR_CLEANING_END PREF_OFFSET(pref_app_t, sensor_cleaning_end)
#define APPPREF_FACEBOOK_ID PREF_OFFSET(pref_app_t, Facebook_id)
#define APPPREF_FACEBOOK_WEBSITE_NAME PREF_OFFSET(pref_app_t, Facebook_website_name)
#define APPPREF_FACEBOOK_KEYSPEC PREF_OFFSET(pref_app_t, Facebook_keyspec)
#define APPPREF_FACEBOOK_SESSIONKEY PREF_OFFSET(pref_app_t, Facebook_sessionKey)
#define APPPREF_FACEBOOK_PERSISTKEY PREF_OFFSET(pref_app_t, Facebook_persistKey)
#define APPPREF_FACEBOOK_PEOPLEID PREF_OFFSET(pref_app_t, Facebook_peopleId)
#define APPPREF_PICASA_ID PREF_OFFSET(pref_app_t, Picasa_id)
#define APPPREF_PICASA_WEBSITE_NAME PREF_OFFSET(pref_app_t, Picasa_website_name)
#define APPPREF_PICASA_KEYSPEC PREF_OFFSET(pref_app_t, Picasa_keyspec)
#define APPPREF_PICASA_SESSIONKEY PREF_OFFSET(pref_app_t, Picasa_sessionKey)
#define APPPREF_PICASA_PERSISTKEY PREF_OFFSET(pref_app_t, Picasa_persistKey)
#define APPPREF_PICASA_PEOPLEID PREF_OFFSET(pref_app_t, Picasa_peopleId)
#define APPPREF_YOUTUBE_ID PREF_OFFSET(pref_app_t, YouTube_id)
#define APPPREF_YOUTUBE_WEBSITE_NAME PREF_OFFSET(pref_app_t, YouTube_website_name)
#define APPPREF_YOUTUBE_KEYSPEC PREF_OFFSET(pref_app_t, YouTube_keyspec)
#define APPPREF_YOUTUBE_SESSIONKEY PREF_OFFSET(pref_app_t, YouTube_sessionKey)
#define APPPREF_YOUTUBE_PERSISTKEY PREF_OFFSET(pref_app_t, YouTube_persistKey)
#define APPPREF_YOUTUBE_PEOPLEID PREF_OFFSET(pref_app_t, YouTube_peopleId)
#define APPPREF_PHOTOBUCKET_ID PREF_OFFSET(pref_app_t, Photobucket_id)
#define APPPREF_PHOTOBUCKET_WEBSITE_NAME PREF_OFFSET(pref_app_t, Photobucket_website_name)
#define APPPREF_PHOTOBUCKET_KEYSPEC PREF_OFFSET(pref_app_t, Photobucket_keyspec)
#define APPPREF_PHOTOBUCKET_SESSIONKEY PREF_OFFSET(pref_app_t, Photobucket_sessionKey)
#define APPPREF_PHOTOBUCKET_PERSISTKEY PREF_OFFSET(pref_app_t, Photobucket_persistKey)
#define APPPREF_PHOTOBUCKET_PEOPLEID PREF_OFFSET(pref_app_t, Photobucket_peopleId)
#define APPPREF_ALLSHAREPLAY_ID PREF_OFFSET(pref_app_t, AllSharePlay_id)
#define APPPREF_ALLSHAREPLAY_WEBSITE_NAME PREF_OFFSET(pref_app_t, AllSharePlay_website_name)
#define APPPREF_ALLSHAREPLAY_KEYSPEC PREF_OFFSET(pref_app_t, AllSharePlay_keyspec)
#define APPPREF_ALLSHAREPLAY_SESSIONKEY PREF_OFFSET(pref_app_t, AllSharePlay_sessionKey)
#define APPPREF_ALLSHAREPLAY_PERSISTKEY PREF_OFFSET(pref_app_t, AllSharePlay_persistKey)
#define APPPREF_ALLSHAREPLAY_PEOPLEID PREF_OFFSET(pref_app_t, AllSharePlay_peopleId)
#define APPPREF_ME2DAY_ID PREF_OFFSET(pref_app_t, Me2Day_id)
#define APPPREF_ME2DAY_WEBSITE_NAME PREF_OFFSET(pref_app_t, Me2Day_website_name)
#define APPPREF_ME2DAY_KEYSPEC PREF_OFFSET(pref_app_t, Me2Day_keyspec)
#define APPPREF_ME2DAY_SESSIONKEY PREF_OFFSET(pref_app_t, Me2Day_sessionKey)
#define APPPREF_ME2DAY_PERSISTKEY PREF_OFFSET(pref_app_t, Me2Day_persistKey)
#define APPPREF_ME2DAY_PEOPLEID PREF_OFFSET(pref_app_t, Me2Day_peopleId)
#define APPPREF_WEIBO_ID PREF_OFFSET(pref_app_t, Weibo_id)
#define APPPREF_WEIBO_WEBSITE_NAME PREF_OFFSET(pref_app_t, Weibo_website_name)
#define APPPREF_WEIBO_KEYSPEC PREF_OFFSET(pref_app_t, Weibo_keyspec)
#define APPPREF_WEIBO_SESSIONKEY PREF_OFFSET(pref_app_t, Weibo_sessionKey)
#define APPPREF_WEIBO_PERSISTKEY PREF_OFFSET(pref_app_t, Weibo_persistKey)
#define APPPREF_WEIBO_PEOPLEID PREF_OFFSET(pref_app_t, Weibo_peopleId)
#define APPPREF_RENREN_ID PREF_OFFSET(pref_app_t, RenRen_id)
#define APPPREF_RENREN_WEBSITE_NAME PREF_OFFSET(pref_app_t, RenRen_website_name)
#define APPPREF_RENREN_KEYSPEC PREF_OFFSET(pref_app_t, RenRen_keyspec)
#define APPPREF_RENREN_SESSIONKEY PREF_OFFSET(pref_app_t, RenRen_sessionKey)
#define APPPREF_RENREN_PERSISTKEY PREF_OFFSET(pref_app_t, RenRen_persistKey)
#define APPPREF_RENREN_PEOPLEID PREF_OFFSET(pref_app_t, RenRen_peopleId)
#define APPPREF_POCO_ID PREF_OFFSET(pref_app_t, Poco_id)
#define APPPREF_POCO_WEBSITE_NAME PREF_OFFSET(pref_app_t, Poco_website_name)
#define APPPREF_POCO_KEYSPEC PREF_OFFSET(pref_app_t, Poco_keyspec)
#define APPPREF_POCO_SESSIONKEY PREF_OFFSET(pref_app_t, Poco_sessionKey)
#define APPPREF_POCO_PERSISTKEY PREF_OFFSET(pref_app_t, Poco_persistKey)
#define APPPREF_POCO_PEOPLEID PREF_OFFSET(pref_app_t, Poco_peopleId)
#define APPPREF_VK_ID PREF_OFFSET(pref_app_t, Vk_id)
#define APPPREF_VK_WEBSITE_NAME PREF_OFFSET(pref_app_t, Vk_website_name)
#define APPPREF_VK_KEYSPEC PREF_OFFSET(pref_app_t, Vk_keyspec)
#define APPPREF_VK_SESSIONKEY PREF_OFFSET(pref_app_t, Vk_sessionKey)
#define APPPREF_VK_PERSISTKEY PREF_OFFSET(pref_app_t, Vk_persistKey)
#define APPPREF_VK_PEOPLEID PREF_OFFSET(pref_app_t, Vk_peopleId)
#define APPPREF_SKYDRIVE_WEBSITE_NAME PREF_OFFSET(pref_app_t, SkyDrive_website_name)
#define APPPREF_SKYDRIVE_KEYSPEC PREF_OFFSET(pref_app_t, SkyDrive_keyspec)
#define APPPREF_SKYDRIVE_SESSIONKEY PREF_OFFSET(pref_app_t, SkyDrive_sessionKey)
#define APPPREF_SKYDRIVE_PERSISTKEY PREF_OFFSET(pref_app_t, SkyDrive_persistKey)
#define APPPREF_ODNOKLA_ID PREF_OFFSET(pref_app_t, Odnokla_id)
#define APPPREF_ODNOKLA_WEBSITE_NAME PREF_OFFSET(pref_app_t, Odnokla_website_name)
#define APPPREF_ODNOKLA_KEYSPEC PREF_OFFSET(pref_app_t, Odnokla_keyspec)
#define APPPREF_ODNOKLA_SESSIONKEY PREF_OFFSET(pref_app_t, Odnokla_sessionKey)
#define APPPREF_ODNOKLA_PERSISTKEY PREF_OFFSET(pref_app_t, Odnokla_persistKey)
#define APPPREF_ODNOKLA_PEOPLEID PREF_OFFSET(pref_app_t, Odnokla_peopleId)
#define APPPREF_KAKAO_ID PREF_OFFSET(pref_app_t, Kakao_id)
#define APPPREF_KAKAO_WEBSITE_NAME PREF_OFFSET(pref_app_t, Kakao_website_name)
#define APPPREF_KAKAO_KEYSPEC PREF_OFFSET(pref_app_t, Kakao_keyspec)
#define APPPREF_KAKAO_SESSIONKEY PREF_OFFSET(pref_app_t, Kakao_sessionKey)
#define APPPREF_KAKAO_PERSISTKEY PREF_OFFSET(pref_app_t, Kakao_persistKey)
#define APPPREF_KAKAO_PEOPLEID PREF_OFFSET(pref_app_t, Kakao_peopleId)
#define APPPREF_KAKAO_ACCESSTOKEN PREF_OFFSET(pref_app_t, Kakao_accessToken)
#define APPPREF_KAKAO_REFRESHTOKEN PREF_OFFSET(pref_app_t, Kakao_refreshToken)
#define APPPREF_WEBSTORAGE_ID PREF_OFFSET(pref_app_t, WebStorage_id)
#define APPPREF_WEBSTORAGE_PW PREF_OFFSET(pref_app_t, WebStorage_pw)
#define APPPREF_WEBSTORAGE_USERID PREF_OFFSET(pref_app_t, WebStorage_userid)
#define APPPREF_WEBSTORAGE_AUTHTOKEN PREF_OFFSET(pref_app_t, WebStorage_authToken)
#define APPPREF_WEBSTORAGE_AUTHTOKENSECRET PREF_OFFSET(pref_app_t, WebStorage_authTokenSecret)
#define APPPREF_WEBSTORAGE_ACCESSTOKEN PREF_OFFSET(pref_app_t, WebStorage_AccessToken)
#define APPPREF_WEBSTORAGE_ACCESSTOKENSECRET PREF_OFFSET(pref_app_t, WebStorage_AccessTokenSecret)
#define APPPREF_EMAIL_SNDEMAILADDR PREF_OFFSET(pref_app_t, Email_SndEmailAddr)
#define APPPREF_EMAIL_RCVEMAILADDR PREF_OFFSET(pref_app_t, Email_RcvEmailAddr)
#define APPPREF_EMAIL_USERNAME PREF_OFFSET(pref_app_t, Email_UserName)
#define APPPREF_EMAIL_USEREMAIL PREF_OFFSET(pref_app_t, Email_UserEmail)
#define APPPREF_EMAIL_PW_ONOFF PREF_OFFSET(pref_app_t, Email_pw_onoff)
#define APPPREF_EMAIL_SAVEDRCVEMAILNUM PREF_OFFSET(pref_app_t, Email_SavedRcvEmailNum)
#define APPPREF_EMAIL_EMAILPASSWORD PREF_OFFSET(pref_app_t, Email_EmailPassword)
#define APPPREF_EMAIL_SAVEDSNDLISTNUM PREF_OFFSET(pref_app_t, Email_SavedSndListNum)
#define APPPREF_EMAIL_LASTESTSENDER PREF_OFFSET(pref_app_t, Email_LastestSender)
#define APPPREF_FIRMNOTI_OK PREF_OFFSET(pref_app_t, FirmNoti_Ok)
#define APPPREF_FIRMNOTI_NOTSHOW PREF_OFFSET(pref_app_t, FirmNoti_Notshow)
#define APPPREF_SAVEDIDNUM PREF_OFFSET(pref_app_t, SavedIDNum)
#define APPPREF_LASTESTID PREF_OFFSET(pref_app_t, LastestID)
#define APPPREF_ALLSHARETVLINKNOTFIRSTRUN PREF_OFFSET(pref_app_t, AllShareTvLinkNotFirstRun)
#define APPPREF_PCBACKUPNOTFIRSTRUN PREF_OFFSET(pref_app_t, PcBackupNotFirstRun)
#define APPPREF_SMARTPHONELINKNOTFIRSTRUN PREF_OFFSET(pref_app_t, SmartphoneLinkNotFirstRun)
#define APPPREF_SMARTPHONELINKMOBILEMACADDR PREF_OFFSET(pref_app_t, SmartphoneLinkMobileMacAddr)
#define APPPREF_FOLDERNAME PREF_OFFSET(pref_app_t, FolderName)
#define APPPREF_WEBSTORAGESERVERNAME PREF_OFFSET(pref_app_t, WebStorageServerName)
#define APPPREF_CLOUDUPLOADSIZE PREF_OFFSET(pref_app_t, CloudUploadSize)
#define APPPREF_DLNAACCESSCONTROL PREF_OFFSET(pref_app_t, DLNAAccessControl)
#define APPPREF_SIGNATURE PREF_OFFSET(pref_app_t, signature)
#define APPPREF_CHECKSUM PREF_OFFSET(pref_app_t, checksum)
#define APPPREF_LAST_AP PREF_OFFSET(pref_app_t, last_ap)
#define APPPREF_LAST_AUTOBACKUP_AP PREF_OFFSET(pref_app_t, last_autobackup_ap)
#define APPPREF_TVLINKALLOWEDDEVICELIST_NAME PREF_OFFSET(pref_app_t, TvLinkAllowedDeviceList_Name)
#define APPPREF_TVLINKALLOWEDDEVICELIST_MACADDR PREF_OFFSET(pref_app_t, TvLinkAllowedDeviceList_MacAddr)
#define APPPREF_WIFI_PRIVACY_LOCK_PASSWD PREF_OFFSET(pref_app_t, wifi_privacy_lock_passwd)

/**
 * Application preference size
 */
#define APPPREF_FNO_INDEX_SZ PREF_SIZE(pref_app_t, fno_index)
#define APPPREF_FNO_INDEX_OTHER_MODE_SZ PREF_SIZE(pref_app_t, fno_index_other_mode)
#define APPPREF_SHUTTER_SPEED_INDEX_SZ PREF_SIZE(pref_app_t, shutter_speed_index)
#define APPPREF_SHUTTER_SPEED_INDEX_OTHER_MODE_SZ PREF_SIZE(pref_app_t, shutter_speed_index_other_mode)
#define APPPREF_EVC_SZ PREF_SIZE(pref_app_t, evc)
#define APPPREF_DISPLAY_SET_SZ PREF_SIZE(pref_app_t, display_set)
#define APPPREF_SMART_ART_SZ PREF_SIZE(pref_app_t, smart_art)
#define APPPREF_SCENE_MODE_SZ PREF_SIZE(pref_app_t, scene_mode)
#define APPPREF_PHOTO_SIZE_SZ PREF_SIZE(pref_app_t, photo_size)
#define APPPREF_PHOTO_SIZE_3D_SZ PREF_SIZE(pref_app_t, photo_size_3d)
#define APPPREF_PHOTO_SIZE_BEST_FACE_SZ PREF_SIZE(pref_app_t, photo_size_best_face)
#define APPPREF_PHOTO_SIZE_WIFI_RVF_SZ PREF_SIZE(pref_app_t, photo_size_wifi_rvf)
#define APPPREF_MOV_SIZE_SZ PREF_SIZE(pref_app_t, mov_size)
#define APPPREF_MOV_SIZE_3D_SZ PREF_SIZE(pref_app_t, mov_size_3d)
#define APPPREF_MOV_AE_MODE_SZ PREF_SIZE(pref_app_t, mov_ae_mode)
#define APPPREF_MOV_QUALITY_SZ PREF_SIZE(pref_app_t, mov_quality)
#define APPPREF_MOV_MULTI_MOTION_SZ PREF_SIZE(pref_app_t, mov_multi_motion)
#define APPPREF_MOV_MULTI_MOTION_MINI_SZ PREF_SIZE(pref_app_t, mov_multi_motion_mini)
#define APPPREF_MOV_FADER_SZ PREF_SIZE(pref_app_t, mov_fader)
#define APPPREF_MOV_VOICE_SZ PREF_SIZE(pref_app_t, mov_voice)
#define APPPREF_MOV_WIND_CUT_SZ PREF_SIZE(pref_app_t, mov_wind_cut)
#define APPPREF_QUALITY_SZ PREF_SIZE(pref_app_t, quality)
#define APPPREF_AUTO_CREATING_CAP_SZ PREF_SIZE(pref_app_t, auto_creating_cap)
#define APPPREF_ISO_PAS_SZ PREF_SIZE(pref_app_t, iso_pas)
#define APPPREF_ISO_MOV_SZ PREF_SIZE(pref_app_t, iso_mov)
#define APPPREF_ISO_PAS_1_3_SZ PREF_SIZE(pref_app_t, iso_pas_1_3)
#define APPPREF_ISO_MOV_1_3_SZ PREF_SIZE(pref_app_t, iso_mov_1_3)
#define APPPREF_WB_TYPE_SZ PREF_SIZE(pref_app_t, wb_type)
#define APPPREF_WB_K_VALUE_SZ PREF_SIZE(pref_app_t, wb_k_value)
#define APPPREF_WB_AUTO_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_auto_detail_ba_xy)
#define APPPREF_WB_DAYLIGHT_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_daylight_detail_ba_xy)
#define APPPREF_WB_CLODY_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_clody_detail_ba_xy)
#define APPPREF_WB_FLUORESCNTW_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_fluorescntW_detail_ba_xy)
#define APPPREF_WB_FLUORESCNTN_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_fluorescntN_detail_ba_xy)
#define APPPREF_WB_FLUORESCNTD_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_fluorescntD_detail_ba_xy)
#define APPPREF_WB_TUNGSTEN_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_tungsten_detail_ba_xy)
#define APPPREF_WB_FLASH_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_flash_detail_ba_xy)
#define APPPREF_WB_CUSTOM_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_custom_detail_ba_xy)
#define APPPREF_WB_K_DETAIL_BA_XY_SZ PREF_SIZE(pref_app_t, wb_k_detail_ba_xy)
#define APPPREF_CWB_RED_SZ PREF_SIZE(pref_app_t, cwb_red)
#define APPPREF_CWB_GREEN_SZ PREF_SIZE(pref_app_t, cwb_green)
#define APPPREF_CWB_BLUE_SZ PREF_SIZE(pref_app_t, cwb_blue)
#define APPPREF_EFFECT_MODE_SZ PREF_SIZE(pref_app_t, effect_mode)
#define APPPREF_EFFECT_SMART_FILTER_SZ PREF_SIZE(pref_app_t, effect_smart_filter)
#define APPPREF_EFFECT_PW_TYPE_SZ PREF_SIZE(pref_app_t, effect_pw_type)
#define APPPREF_EFFECT_STANDARD_COLOR_SZ PREF_SIZE(pref_app_t, effect_standard_color)
#define APPPREF_EFFECT_VIVID_COLOR_SZ PREF_SIZE(pref_app_t, effect_vivid_color)
#define APPPREF_EFFECT_PORTRAIT_COLOR_SZ PREF_SIZE(pref_app_t, effect_portrait_color)
#define APPPREF_EFFECT_LANDSCAPE_COLOR_SZ PREF_SIZE(pref_app_t, effect_landscape_color)
#define APPPREF_EFFECT_FOREST_COLOR_SZ PREF_SIZE(pref_app_t, effect_forest_color)
#define APPPREF_EFFECT_RETRO_COLOR_SZ PREF_SIZE(pref_app_t, effect_retro_color)
#define APPPREF_EFFECT_COOL_COLOR_SZ PREF_SIZE(pref_app_t, effect_cool_color)
#define APPPREF_EFFECT_CALM_COLOR_SZ PREF_SIZE(pref_app_t, effect_calm_color)
#define APPPREF_EFFECT_CLASSIC_COLOR_SZ PREF_SIZE(pref_app_t, effect_classic_color)
#define APPPREF_EFFECT_CUSTOM_1_COLOR_SZ PREF_SIZE(pref_app_t, effect_custom_1_color)
#define APPPREF_EFFECT_CUSTOM_2_COLOR_SZ PREF_SIZE(pref_app_t, effect_custom_2_color)
#define APPPREF_EFFECT_CUSTOM_3_COLOR_SZ PREF_SIZE(pref_app_t, effect_custom_3_color)
#define APPPREF_EFFECT_STANDARD_SATURATION_SZ PREF_SIZE(pref_app_t, effect_standard_saturation)
#define APPPREF_EFFECT_VIVID_SATURATION_SZ PREF_SIZE(pref_app_t, effect_vivid_saturation)
#define APPPREF_EFFECT_PORTRAIT_SATURATION_SZ PREF_SIZE(pref_app_t, effect_portrait_saturation)
#define APPPREF_EFFECT_LANDSCAPE_SATURATION_SZ PREF_SIZE(pref_app_t, effect_landscape_saturation)
#define APPPREF_EFFECT_FOREST_SATURATION_SZ PREF_SIZE(pref_app_t, effect_forest_saturation)
#define APPPREF_EFFECT_RETRO_SATURATION_SZ PREF_SIZE(pref_app_t, effect_retro_saturation)
#define APPPREF_EFFECT_COOL_SATURATION_SZ PREF_SIZE(pref_app_t, effect_cool_saturation)
#define APPPREF_EFFECT_CALM_SATURATION_SZ PREF_SIZE(pref_app_t, effect_calm_saturation)
#define APPPREF_EFFECT_CLASSIC_SATURATION_SZ PREF_SIZE(pref_app_t, effect_classic_saturation)
#define APPPREF_EFFECT_CUSTOM_1_SATURATION_SZ PREF_SIZE(pref_app_t, effect_custom_1_saturation)
#define APPPREF_EFFECT_CUSTOM_2_SATURATION_SZ PREF_SIZE(pref_app_t, effect_custom_2_saturation)
#define APPPREF_EFFECT_CUSTOM_3_SATURATION_SZ PREF_SIZE(pref_app_t, effect_custom_3_saturation)
#define APPPREF_EFFECT_STANDARD_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_standard_sharpness)
#define APPPREF_EFFECT_VIVID_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_vivid_sharpness)
#define APPPREF_EFFECT_PORTRAIT_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_portrait_sharpness)
#define APPPREF_EFFECT_LANDSCAPE_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_landscape_sharpness)
#define APPPREF_EFFECT_FOREST_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_forest_sharpness)
#define APPPREF_EFFECT_RETRO_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_retro_sharpness)
#define APPPREF_EFFECT_COOL_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_cool_sharpness)
#define APPPREF_EFFECT_CALM_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_calm_sharpness)
#define APPPREF_EFFECT_CLASSIC_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_classic_sharpness)
#define APPPREF_EFFECT_CUSTOM_1_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_custom_1_sharpness)
#define APPPREF_EFFECT_CUSTOM_2_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_custom_2_sharpness)
#define APPPREF_EFFECT_CUSTOM_3_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_custom_3_sharpness)
#define APPPREF_EFFECT_STANDARD_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_standard_contrast)
#define APPPREF_EFFECT_VIVID_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_vivid_contrast)
#define APPPREF_EFFECT_PORTRAIT_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_portrait_contrast)
#define APPPREF_EFFECT_LANDSCAPE_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_landscape_contrast)
#define APPPREF_EFFECT_FOREST_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_forest_contrast)
#define APPPREF_EFFECT_RETRO_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_retro_contrast)
#define APPPREF_EFFECT_COOL_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_cool_contrast)
#define APPPREF_EFFECT_CALM_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_calm_contrast)
#define APPPREF_EFFECT_CLASSIC_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_classic_contrast)
#define APPPREF_EFFECT_CUSTOM_1_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_custom_1_contrast)
#define APPPREF_EFFECT_CUSTOM_2_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_custom_2_contrast)
#define APPPREF_EFFECT_CUSTOM_3_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_custom_3_contrast)
#define APPPREF_AF_MODE_SMART_AUTO_SZ PREF_SIZE(pref_app_t, af_mode_smart_auto)
#define APPPREF_AF_MODE_MOV_SZ PREF_SIZE(pref_app_t, af_mode_mov)
#define APPPREF_AF_MODE_P_SZ PREF_SIZE(pref_app_t, af_mode_p)
#define APPPREF_AF_MODE_SCENE1_SZ PREF_SIZE(pref_app_t, af_mode_scene1)
#define APPPREF_AF_MODE_SCENE2_SZ PREF_SIZE(pref_app_t, af_mode_scene2)
#define APPPREF_AF_AREA_P_SZ PREF_SIZE(pref_app_t, af_area_p)
#define APPPREF_AF_AREA_SCENE1_SZ PREF_SIZE(pref_app_t, af_area_scene1)
#define APPPREF_AF_AREA_SCENE2_SZ PREF_SIZE(pref_app_t, af_area_scene2)
#define APPPREF_AF_AREA_SELECTION_AF_POS_X_SZ PREF_SIZE(pref_app_t, af_area_selection_af_pos_x)
#define APPPREF_AF_AREA_SELECTION_AF_POS_Y_SZ PREF_SIZE(pref_app_t, af_area_selection_af_pos_y)
#define APPPREF_AF_AREA_SELECTION_AF_WIDTH_SZ PREF_SIZE(pref_app_t, af_area_selection_af_width)
#define APPPREF_AF_AREA_SELECTION_AF_HEIGHT_SZ PREF_SIZE(pref_app_t, af_area_selection_af_height)
#define APPPREF_AF_AREA_SELECTION_AF_BOX_SIZE_SZ PREF_SIZE(pref_app_t, af_area_selection_af_box_size)
#define APPPREF_AF_AREA_SELECTION_AF_TOUCH_AF_SZ PREF_SIZE(pref_app_t, af_area_selection_af_touch_af)
#define APPPREF_MF_ASSIST_SZ PREF_SIZE(pref_app_t, mf_assist)
#define APPPREF_FOCUS_PEAKING_SZ PREF_SIZE(pref_app_t, focus_peaking)
#define APPPREF_LINK_AE_TO_AF_SZ PREF_SIZE(pref_app_t, link_ae_to_af)
#define APPPREF_FRAMING_MODE_SZ PREF_SIZE(pref_app_t, framing_mode)
#define APPPREF_OIS_SZ PREF_SIZE(pref_app_t, ois)
#define APPPREF_DRIVE_SMART_AUTO_SZ PREF_SIZE(pref_app_t, drive_smart_auto)
#define APPPREF_DRIVE_P_SZ PREF_SIZE(pref_app_t, drive_p)
#define APPPREF_DRIVE_BULB_SZ PREF_SIZE(pref_app_t, drive_bulb)
#define APPPREF_DRIVE_MOVIE_SZ PREF_SIZE(pref_app_t, drive_movie)
#define APPPREF_DRIVE_SCENE1_SZ PREF_SIZE(pref_app_t, drive_scene1)
#define APPPREF_DRIVE_SCENE2_SZ PREF_SIZE(pref_app_t, drive_scene2)
#define APPPREF_DRIVE_SCENE3_SZ PREF_SIZE(pref_app_t, drive_scene3)
#define APPPREF_DRIVE_TIMER_SZ PREF_SIZE(pref_app_t, drive_timer)
#define APPPREF_DRIVE_BURST_FRAME_SZ PREF_SIZE(pref_app_t, drive_burst_frame)
#define APPPREF_PANORAMA_TYPE_SZ PREF_SIZE(pref_app_t, panorama_type)
#define APPPREF_BRK_AE_STEP_SZ PREF_SIZE(pref_app_t, brk_ae_step)
#define APPPREF_BRK_WB_SET_SZ PREF_SIZE(pref_app_t, brk_wb_set)
#define APPPREF_BRK_PW_TYPE_SZ PREF_SIZE(pref_app_t, brk_pw_type)
#define APPPREF_FLASH_SMART_AUTO_SZ PREF_SIZE(pref_app_t, flash_smart_auto)
#define APPPREF_FLASH_COMMON_SZ PREF_SIZE(pref_app_t, flash_common)
#define APPPREF_FLASH_SCENE1_SZ PREF_SIZE(pref_app_t, flash_scene1)
#define APPPREF_FLASH_SCENE2_SZ PREF_SIZE(pref_app_t, flash_scene2)
#define APPPREF_FLASH_WIFI_SZ PREF_SIZE(pref_app_t, flash_wifi)
#define APPPREF_FLASH_FLASH_EV_SZ PREF_SIZE(pref_app_t, flash_flash_ev)
#define APPPREF_METERING_SZ PREF_SIZE(pref_app_t, metering)
#define APPPREF_ONE_SHOT_HDR_SZ PREF_SIZE(pref_app_t, one_shot_hdr)
#define APPPREF_COLOR_SPACE_SZ PREF_SIZE(pref_app_t, color_space)
#define APPPREF_ISO_STEP_SZ PREF_SIZE(pref_app_t, iso_step)
#define APPPREF_ISO_EXPANSION_SZ PREF_SIZE(pref_app_t, iso_expansion)
#define APPPREF_AUTO_ISO_RANGE_SZ PREF_SIZE(pref_app_t, auto_iso_range)
#define APPPREF_AUTO_ISO_RANGE_1_3_SZ PREF_SIZE(pref_app_t, auto_iso_range_1_3)
#define APPPREF_HIGH_ISO_NR_SZ PREF_SIZE(pref_app_t, high_iso_nr)
#define APPPREF_LONG_TERM_NR_SZ PREF_SIZE(pref_app_t, long_term_nr)
#define APPPREF_AF_PRIORITY_SZ PREF_SIZE(pref_app_t, af_priority)
#define APPPREF_DISTORTION_CORRECT_SZ PREF_SIZE(pref_app_t, distortion_correct)
#define APPPREF_IFN_APERTURE_SZ PREF_SIZE(pref_app_t, ifn_aperture)
#define APPPREF_IFN_SHUTTER_SPEED_SZ PREF_SIZE(pref_app_t, ifn_shutter_speed)
#define APPPREF_IFN_EV_SZ PREF_SIZE(pref_app_t, ifn_ev)
#define APPPREF_IFN_ISO_SZ PREF_SIZE(pref_app_t, ifn_iso)
#define APPPREF_IFN_WB_SZ PREF_SIZE(pref_app_t, ifn_wb)
#define APPPREF_IFN_I_ZOOM_SZ PREF_SIZE(pref_app_t, ifn_i_zoom)
#define APPPREF_IFN_I_EFFECT_SZ PREF_SIZE(pref_app_t, ifn_i_effect)
#define APPPREF_IFN_I_COLOR_SZ PREF_SIZE(pref_app_t, ifn_i_color)
#define APPPREF_CUSTOM_MENU_SZ PREF_SIZE(pref_app_t, custom_menu)
#define APPPREF_USER_DISPLAY_ICON_SZ PREF_SIZE(pref_app_t, user_display_icon)
#define APPPREF_USER_DISPLAY_DATE_TIME_SZ PREF_SIZE(pref_app_t, user_display_date_time)
#define APPPREF_USER_DISPLAY_HISTOGRAM_SZ PREF_SIZE(pref_app_t, user_display_histogram)
#define APPPREF_USER_DISPLAY_DISTANCE_SCALE_SZ PREF_SIZE(pref_app_t, user_display_distance_scale)
#define APPPREF_GRID_LINE_SZ PREF_SIZE(pref_app_t, grid_line)
#define APPPREF_AF_LAMP_SZ PREF_SIZE(pref_app_t, af_lamp)
#define APPPREF_BULB_SZ PREF_SIZE(pref_app_t, bulb)
#define APPPREF_DMF_SZ PREF_SIZE(pref_app_t, dmf)
#define APPPREF_LANGUAGE_SZ PREF_SIZE(pref_app_t, language)
#define APPPREF_FILE_NAME_SZ PREF_SIZE(pref_app_t, file_name)
#define APPPREF_FILE_NO_SZ PREF_SIZE(pref_app_t, file_no)
#define APPPREF_FOLDER_TYPE_SZ PREF_SIZE(pref_app_t, folder_type)
#define APPPREF_Q_VIEW_SZ PREF_SIZE(pref_app_t, q_view)
#define APPPREF_DISP_ADJUST_SZ PREF_SIZE(pref_app_t, disp_adjust)
#define APPPREF_DISP_BRIGHT_LEVEL_SZ PREF_SIZE(pref_app_t, disp_bright_level)
#define APPPREF_DISP_AUTO_BRIGHT_SZ PREF_SIZE(pref_app_t, disp_auto_bright)
#define APPPREF_DISP_COLOR_XY_SZ PREF_SIZE(pref_app_t, disp_color_xy)
#define APPPREF_DISPLAY_SAVE_SZ PREF_SIZE(pref_app_t, display_save)
#define APPPREF_POWER_SAVE_SZ PREF_SIZE(pref_app_t, power_save)
#define APPPREF_TIMEZONE_SZ PREF_SIZE(pref_app_t, timezone)
#define APPPREF_SUMMER_TIME_SZ PREF_SIZE(pref_app_t, summer_time)
#define APPPREF_DATE_TYPE_SZ PREF_SIZE(pref_app_t, date_type)
#define APPPREF_TIME_TYPE_SZ PREF_SIZE(pref_app_t, time_type)
#define APPPREF_IMPRINT_SZ PREF_SIZE(pref_app_t, imprint)
#define APPPREF_HELP_DISPLAY_SZ PREF_SIZE(pref_app_t, help_display)
#define APPPREF_HELP_DISPLAY_CE_SHOW_SZ PREF_SIZE(pref_app_t, help_display_ce_show)
#define APPPREF_TOUCH_OPERATION_SZ PREF_SIZE(pref_app_t, touch_operation)
#define APPPREF_SOUND_VOLUME_SZ PREF_SIZE(pref_app_t, sound_volume)
#define APPPREF_AF_SOUND_SZ PREF_SIZE(pref_app_t, af_sound)
#define APPPREF_BUTTON_SOUND_SZ PREF_SIZE(pref_app_t, button_sound)
#define APPPREF_SENSOR_CLEANING_ACTION_SZ PREF_SIZE(pref_app_t, sensor_cleaning_action)
#define APPPREF_VIDEO_OUT_SZ PREF_SIZE(pref_app_t, video_out)
#define APPPREF_ANYNET_SZ PREF_SIZE(pref_app_t, anynet)
#define APPPREF_HDMI_SIZE_SZ PREF_SIZE(pref_app_t, hdmi_size)
#define APPPREF_USB_TYPE_SZ PREF_SIZE(pref_app_t, usb_type)
#define APPPREF_FW_UPDATE_SZ PREF_SIZE(pref_app_t, fw_update)
#define APPPREF_B_FACTORY_RESET_SZ PREF_SIZE(pref_app_t, b_Factory_reset)
#define APPPREF_I_OFF_TEMPERATURE_SZ PREF_SIZE(pref_app_t, i_Off_Temperature)
#define APPPREF_B_DISABLE_CHINESE_LANGUAGE_SZ PREF_SIZE(pref_app_t, b_Disable_Chinese_Language)
#define APPPREF_B_DISABLE_DISPLAY_SAVE_SZ PREF_SIZE(pref_app_t, b_Disable_Display_Save)
#define APPPREF_B_DISABLE_POWER_SAVE_SZ PREF_SIZE(pref_app_t, b_Disable_Power_Save)
#define APPPREF_B_DISABLE_MOVIE_REC_LIMIT_SZ PREF_SIZE(pref_app_t, b_Disable_Movie_Rec_Limit)
#define APPPREF_B_ENABLE_NO_LENS_RELEASE_SZ PREF_SIZE(pref_app_t, b_Enable_No_Lens_Release)
#define APPPREF_B_ENABLE_INT_ERROR_POWER_OFF_SZ PREF_SIZE(pref_app_t, b_Enable_Int_Error_Power_Off)
#define APPPREF_B_DISABLE_WATCH_DOG_SZ PREF_SIZE(pref_app_t, b_Disable_Watch_Dog)
#define APPPREF_UI_CAPTURE_RELEASE_COUNT_SZ PREF_SIZE(pref_app_t, ui_Capture_Release_Count)
#define APPPREF_B_DISABLE_ADJ_AUTO_START_SZ PREF_SIZE(pref_app_t, b_Disable_Adj_Auto_Start)
#define APPPREF_B_IS_MARKETING_SAMPLE_SZ PREF_SIZE(pref_app_t, b_Is_Marketing_Sample)
#define APPPREF_SMART_PRO_SZ PREF_SIZE(pref_app_t, smart_pro)
#define APPPREF_SMART_PRO_BEAUTY_FACE_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_beauty_face_detail_value)
#define APPPREF_SMART_PRO_MACRO_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_macro_detail_value)
#define APPPREF_SMART_PRO_RICH_TONE_HDR_SZ PREF_SIZE(pref_app_t, smart_pro_rich_tone_hdr)
#define APPPREF_SMART_PRO_ACTION_FREEZE_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_action_freeze_detail_value)
#define APPPREF_SMART_PRO_WATERFALL_TRACE_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_waterfall_trace_detail_value)
#define APPPREF_SMART_PRO_LIGHT_TRACE_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_light_trace_detail_value)
#define APPPREF_SMART_PRO_BEAUTIFUL_SUNSET_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_beautiful_sunset_detail_value)
#define APPPREF_SMART_PRO_BLUE_SKY_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_blue_sky_detail_value)
#define APPPREF_SMART_PRO_NATURAL_GREEN_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_natural_green_detail_value)
#define APPPREF_SMART_PRO_BACKLIGHT_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_backlight_detail_value)
#define APPPREF_SMART_PRO_SILHOUETTE_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_silhouette_detail_value)
#define APPPREF_SMART_PRO_VIVID_FIREWORKS_DETAIL_VALUE_SZ PREF_SIZE(pref_app_t, smart_pro_vivid_fireworks_detail_value)
#define APPPREF_DCF_SEED_SZ PREF_SIZE(pref_app_t, dcf_seed)
#define APPPREF_AUTO_3D_MODE_SZ PREF_SIZE(pref_app_t, auto_3d_mode)
#define APPPREF_EFFECT_OFF_COLOR_SZ PREF_SIZE(pref_app_t, effect_off_color)
#define APPPREF_EFFECT_OFF_SATURATION_SZ PREF_SIZE(pref_app_t, effect_off_saturation)
#define APPPREF_EFFECT_OFF_SHARPNESS_SZ PREF_SIZE(pref_app_t, effect_off_sharpness)
#define APPPREF_EFFECT_OFF_CONTRAST_SZ PREF_SIZE(pref_app_t, effect_off_contrast)
#define APPPREF_SMART_LINK_SZ PREF_SIZE(pref_app_t, smart_link)
#define APPPREF_SMART_PANEL_CUSTOM_1_SZ PREF_SIZE(pref_app_t, smart_panel_custom_1)
#define APPPREF_SMART_PANEL_CUSTOM_2_SZ PREF_SIZE(pref_app_t, smart_panel_custom_2)
#define APPPREF_SMART_PANEL_CUSTOM_3_SZ PREF_SIZE(pref_app_t, smart_panel_custom_3)
#define APPPREF_EVC_SMART_AUTO_SZ PREF_SIZE(pref_app_t, evc_smart_auto)
#define APPPREF_FW_UPGRADE_CHECK_SZ PREF_SIZE(pref_app_t, fw_upgrade_check)
#define APPPREF_RVFAPP_DOWNLOADFLAG_SZ PREF_SIZE(pref_app_t, rvfapp_downloadflag)
#define APPPREF_WIFI_PRIVACY_LOCK_SZ PREF_SIZE(pref_app_t, wifi_privacy_lock)
#define APPPREF_STLAPP_DOWNLOADFLAG_SZ PREF_SIZE(pref_app_t, stlapp_downloadflag)
#define APPPREF_STLAPP_CLIENT_SZ PREF_SIZE(pref_app_t, stlapp_client)
#define APPPREF_VAR_EVC_SZ PREF_SIZE(pref_app_t, var_evc)
#define APPPREF_LEVELER_ADJ_DATA_ROLL_SZ PREF_SIZE(pref_app_t, leveler_adj_data_roll)
#define APPPREF_LEVELER_ADJ_DATA_PITCH_SZ PREF_SIZE(pref_app_t, leveler_adj_data_pitch)
#define APPPREF_LEVELER_ADJ_DATA_X_SZ PREF_SIZE(pref_app_t, leveler_adj_data_x)
#define APPPREF_LEVELER_ADJ_DATA_Y_SZ PREF_SIZE(pref_app_t, leveler_adj_data_y)
#define APPPREF_LEVELER_ADJ_DATA_Z_SZ PREF_SIZE(pref_app_t, leveler_adj_data_z)
#define APPPREF_B_ENABLE_ADJ_PTP_AUTO_SZ PREF_SIZE(pref_app_t, b_Enable_Adj_PTP_auto)
#define APPPREF_PB_VOLUME_SZ PREF_SIZE(pref_app_t, pb_volume)
#define APPPREF_PB_AUTO_ROTATE_SZ PREF_SIZE(pref_app_t, pb_auto_rotate)
#define APPPREF_PB_DISPLAY_SET_SZ PREF_SIZE(pref_app_t, pb_display_set)
#define APPPREF_PB_SHARE_SZ PREF_SIZE(pref_app_t, pb_share)
#define APPPREF_AF_FAILED_RELEASE_ENABLE_SZ PREF_SIZE(pref_app_t, af_failed_release_enable)
#define APPPREF_E_3D_REC_MODE_SZ PREF_SIZE(pref_app_t, e_3d_rec_mode)
#define APPPREF_E_3D_HDMI_OUTPUT_SZ PREF_SIZE(pref_app_t, e_3d_hdmi_output)
#define APPPREF_B_IS_CES_VERSION_SZ PREF_SIZE(pref_app_t, b_Is_CES_Version)
#define APPPREF_MODE_SELECT_EXPERT_SZ PREF_SIZE(pref_app_t, mode_select_expert)
#define APPPREF_MODE_SELECT_SCENE_SZ PREF_SIZE(pref_app_t, mode_select_scene)
#define APPPREF_MODE_SELECT_WIFI_SZ PREF_SIZE(pref_app_t, mode_select_wifi)
#define APPPREF_MOV_SIZE_NX2000_SZ PREF_SIZE(pref_app_t, mov_size_nx2000)
#define APPPREF_PHOTO_SIZE_NX2000_SZ PREF_SIZE(pref_app_t, photo_size_nx2000)
#define APPPREF_MODE_SELECT_POSITION_SZ PREF_SIZE(pref_app_t, mode_select_POSITION)
#define APPPREF_GPS_TAGGING_SZ PREF_SIZE(pref_app_t, gps_tagging)
#define APPPREF_GPS_VALID_TIME_SZ PREF_SIZE(pref_app_t, gps_valid_time)
#define APPPREF_GPS_LOCATION_DISPLAY_SZ PREF_SIZE(pref_app_t, gps_location_display)
#define APPPREF_MODE_STYLE_SZ PREF_SIZE(pref_app_t, mode_style)
#define APPPREF_REV0_NX2000_SZ PREF_SIZE(pref_app_t, rev0_nx2000)
#define APPPREF_REV1_NX2000_SZ PREF_SIZE(pref_app_t, rev1_nx2000)
#define APPPREF_REV2_NX2000_SZ PREF_SIZE(pref_app_t, rev2_nx2000)
#define APPPREF_REV3_NX2000_SZ PREF_SIZE(pref_app_t, rev3_nx2000)
#define APPPREF_USER_MODE_SETTING0_SZ PREF_SIZE(pref_app_t, user_mode_setting0)
#define APPPREF_USER_MODE_SETTING1_SZ PREF_SIZE(pref_app_t, user_mode_setting1)
#define APPPREF_USER_MODE_SETTING2_SZ PREF_SIZE(pref_app_t, user_mode_setting2)
#define APPPREF_WB_TYPE_3D_SZ PREF_SIZE(pref_app_t, wb_type_3d)
#define APPPREF_WIFI_SUB_MODE_SZ PREF_SIZE(pref_app_t, wifi_sub_mode)
#define APPPREF_FOCUS_PEAKING_LEVEL_SZ PREF_SIZE(pref_app_t, focus_peaking_level)
#define APPPREF_I_DEPTH_SZ PREF_SIZE(pref_app_t, i_depth)
#define APPPREF_B_REBOOT_SNAPSHOT_SZ PREF_SIZE(pref_app_t, b_reboot_snapshot)
#define APPPREF_B_RTC_RESET_STATE_SZ PREF_SIZE(pref_app_t, b_rtc_reset_state)
#define APPPREF_DUAL_BAND_MOBILE_AP_SZ PREF_SIZE(pref_app_t, dual_band_mobile_ap)
#define APPPREF_GOLD_VER_NAME_SZ PREF_SIZE(pref_app_t, gold_ver_name)
#define APPPREF_MIC_LEVEL_SZ PREF_SIZE(pref_app_t, mic_level)
#define APPPREF_MODEDIAL_BG_ONOFF_SZ PREF_SIZE(pref_app_t, modedial_bg_onoff)
#define APPPREF_SHUTTER_SPEED_MIN_INDEX_SZ PREF_SIZE(pref_app_t, shutter_speed_min_index)
#define APPPREF_SHUTTER_SPEED_MIN_AUTO_SZ PREF_SIZE(pref_app_t, shutter_speed_min_auto)
#define APPPREF_PB_MENU_SLIDESHOW_PLAY_MODE_SZ PREF_SIZE(pref_app_t, pb_menu_slideshow_play_mode)
#define APPPREF_PB_MENU_SLIDESHOW_INTERVAL_SZ PREF_SIZE(pref_app_t, pb_menu_slideshow_interval)
#define APPPREF_PB_MENU_SLIDESHOW_MUSIC_SZ PREF_SIZE(pref_app_t, pb_menu_slideshow_music)
#define APPPREF_PB_MENU_SLIDESHOW_EFFECT_SZ PREF_SIZE(pref_app_t, pb_menu_slideshow_effect)
#define APPPREF_LENS_BUTTON_SPEED_SZ PREF_SIZE(pref_app_t, lens_button_speed)
#define APPPREF_DMF_RESP_SZ PREF_SIZE(pref_app_t, dmf_resp)
#define APPPREF_SENSOR_CLEANING_END_SZ PREF_SIZE(pref_app_t, sensor_cleaning_end)
#define APPPREF_FACEBOOK_ID_SZ PREF_SIZE(pref_app_t, Facebook_id)
#define APPPREF_FACEBOOK_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, Facebook_website_name)
#define APPPREF_FACEBOOK_KEYSPEC_SZ PREF_SIZE(pref_app_t, Facebook_keyspec)
#define APPPREF_FACEBOOK_SESSIONKEY_SZ PREF_SIZE(pref_app_t, Facebook_sessionKey)
#define APPPREF_FACEBOOK_PERSISTKEY_SZ PREF_SIZE(pref_app_t, Facebook_persistKey)
#define APPPREF_FACEBOOK_PEOPLEID_SZ PREF_SIZE(pref_app_t, Facebook_peopleId)
#define APPPREF_PICASA_ID_SZ PREF_SIZE(pref_app_t, Picasa_id)
#define APPPREF_PICASA_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, Picasa_website_name)
#define APPPREF_PICASA_KEYSPEC_SZ PREF_SIZE(pref_app_t, Picasa_keyspec)
#define APPPREF_PICASA_SESSIONKEY_SZ PREF_SIZE(pref_app_t, Picasa_sessionKey)
#define APPPREF_PICASA_PERSISTKEY_SZ PREF_SIZE(pref_app_t, Picasa_persistKey)
#define APPPREF_PICASA_PEOPLEID_SZ PREF_SIZE(pref_app_t, Picasa_peopleId)
#define APPPREF_YOUTUBE_ID_SZ PREF_SIZE(pref_app_t, YouTube_id)
#define APPPREF_YOUTUBE_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, YouTube_website_name)
#define APPPREF_YOUTUBE_KEYSPEC_SZ PREF_SIZE(pref_app_t, YouTube_keyspec)
#define APPPREF_YOUTUBE_SESSIONKEY_SZ PREF_SIZE(pref_app_t, YouTube_sessionKey)
#define APPPREF_YOUTUBE_PERSISTKEY_SZ PREF_SIZE(pref_app_t, YouTube_persistKey)
#define APPPREF_YOUTUBE_PEOPLEID_SZ PREF_SIZE(pref_app_t, YouTube_peopleId)
#define APPPREF_PHOTOBUCKET_ID_SZ PREF_SIZE(pref_app_t, Photobucket_id)
#define APPPREF_PHOTOBUCKET_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, Photobucket_website_name)
#define APPPREF_PHOTOBUCKET_KEYSPEC_SZ PREF_SIZE(pref_app_t, Photobucket_keyspec)
#define APPPREF_PHOTOBUCKET_SESSIONKEY_SZ PREF_SIZE(pref_app_t, Photobucket_sessionKey)
#define APPPREF_PHOTOBUCKET_PERSISTKEY_SZ PREF_SIZE(pref_app_t, Photobucket_persistKey)
#define APPPREF_PHOTOBUCKET_PEOPLEID_SZ PREF_SIZE(pref_app_t, Photobucket_peopleId)
#define APPPREF_ALLSHAREPLAY_ID_SZ PREF_SIZE(pref_app_t, AllSharePlay_id)
#define APPPREF_ALLSHAREPLAY_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, AllSharePlay_website_name)
#define APPPREF_ALLSHAREPLAY_KEYSPEC_SZ PREF_SIZE(pref_app_t, AllSharePlay_keyspec)
#define APPPREF_ALLSHAREPLAY_SESSIONKEY_SZ PREF_SIZE(pref_app_t, AllSharePlay_sessionKey)
#define APPPREF_ALLSHAREPLAY_PERSISTKEY_SZ PREF_SIZE(pref_app_t, AllSharePlay_persistKey)
#define APPPREF_ALLSHAREPLAY_PEOPLEID_SZ PREF_SIZE(pref_app_t, AllSharePlay_peopleId)
#define APPPREF_ME2DAY_ID_SZ PREF_SIZE(pref_app_t, Me2Day_id)
#define APPPREF_ME2DAY_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, Me2Day_website_name)
#define APPPREF_ME2DAY_KEYSPEC_SZ PREF_SIZE(pref_app_t, Me2Day_keyspec)
#define APPPREF_ME2DAY_SESSIONKEY_SZ PREF_SIZE(pref_app_t, Me2Day_sessionKey)
#define APPPREF_ME2DAY_PERSISTKEY_SZ PREF_SIZE(pref_app_t, Me2Day_persistKey)
#define APPPREF_ME2DAY_PEOPLEID_SZ PREF_SIZE(pref_app_t, Me2Day_peopleId)
#define APPPREF_WEIBO_ID_SZ PREF_SIZE(pref_app_t, Weibo_id)
#define APPPREF_WEIBO_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, Weibo_website_name)
#define APPPREF_WEIBO_KEYSPEC_SZ PREF_SIZE(pref_app_t, Weibo_keyspec)
#define APPPREF_WEIBO_SESSIONKEY_SZ PREF_SIZE(pref_app_t, Weibo_sessionKey)
#define APPPREF_WEIBO_PERSISTKEY_SZ PREF_SIZE(pref_app_t, Weibo_persistKey)
#define APPPREF_WEIBO_PEOPLEID_SZ PREF_SIZE(pref_app_t, Weibo_peopleId)
#define APPPREF_RENREN_ID_SZ PREF_SIZE(pref_app_t, RenRen_id)
#define APPPREF_RENREN_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, RenRen_website_name)
#define APPPREF_RENREN_KEYSPEC_SZ PREF_SIZE(pref_app_t, RenRen_keyspec)
#define APPPREF_RENREN_SESSIONKEY_SZ PREF_SIZE(pref_app_t, RenRen_sessionKey)
#define APPPREF_RENREN_PERSISTKEY_SZ PREF_SIZE(pref_app_t, RenRen_persistKey)
#define APPPREF_RENREN_PEOPLEID_SZ PREF_SIZE(pref_app_t, RenRen_peopleId)
#define APPPREF_POCO_ID_SZ PREF_SIZE(pref_app_t, Poco_id)
#define APPPREF_POCO_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, Poco_website_name)
#define APPPREF_POCO_KEYSPEC_SZ PREF_SIZE(pref_app_t, Poco_keyspec)
#define APPPREF_POCO_SESSIONKEY_SZ PREF_SIZE(pref_app_t, Poco_sessionKey)
#define APPPREF_POCO_PERSISTKEY_SZ PREF_SIZE(pref_app_t, Poco_persistKey)
#define APPPREF_POCO_PEOPLEID_SZ PREF_SIZE(pref_app_t, Poco_peopleId)
#define APPPREF_VK_ID_SZ PREF_SIZE(pref_app_t, Vk_id)
#define APPPREF_VK_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, Vk_website_name)
#define APPPREF_VK_KEYSPEC_SZ PREF_SIZE(pref_app_t, Vk_keyspec)
#define APPPREF_VK_SESSIONKEY_SZ PREF_SIZE(pref_app_t, Vk_sessionKey)
#define APPPREF_VK_PERSISTKEY_SZ PREF_SIZE(pref_app_t, Vk_persistKey)
#define APPPREF_VK_PEOPLEID_SZ PREF_SIZE(pref_app_t, Vk_peopleId)
#define APPPREF_SKYDRIVE_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, SkyDrive_website_name)
#define APPPREF_SKYDRIVE_KEYSPEC_SZ PREF_SIZE(pref_app_t, SkyDrive_keyspec)
#define APPPREF_SKYDRIVE_SESSIONKEY_SZ PREF_SIZE(pref_app_t, SkyDrive_sessionKey)
#define APPPREF_SKYDRIVE_PERSISTKEY_SZ PREF_SIZE(pref_app_t, SkyDrive_persistKey)
#define APPPREF_ODNOKLA_ID_SZ PREF_SIZE(pref_app_t, Odnokla_id)
#define APPPREF_ODNOKLA_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, Odnokla_website_name)
#define APPPREF_ODNOKLA_KEYSPEC_SZ PREF_SIZE(pref_app_t, Odnokla_keyspec)
#define APPPREF_ODNOKLA_SESSIONKEY_SZ PREF_SIZE(pref_app_t, Odnokla_sessionKey)
#define APPPREF_ODNOKLA_PERSISTKEY_SZ PREF_SIZE(pref_app_t, Odnokla_persistKey)
#define APPPREF_ODNOKLA_PEOPLEID_SZ PREF_SIZE(pref_app_t, Odnokla_peopleId)
#define APPPREF_KAKAO_ID_SZ PREF_SIZE(pref_app_t, Kakao_id)
#define APPPREF_KAKAO_WEBSITE_NAME_SZ PREF_SIZE(pref_app_t, Kakao_website_name)
#define APPPREF_KAKAO_KEYSPEC_SZ PREF_SIZE(pref_app_t, Kakao_keyspec)
#define APPPREF_KAKAO_SESSIONKEY_SZ PREF_SIZE(pref_app_t, Kakao_sessionKey)
#define APPPREF_KAKAO_PERSISTKEY_SZ PREF_SIZE(pref_app_t, Kakao_persistKey)
#define APPPREF_KAKAO_PEOPLEID_SZ PREF_SIZE(pref_app_t, Kakao_peopleId)
#define APPPREF_KAKAO_ACCESSTOKEN_SZ PREF_SIZE(pref_app_t, Kakao_accessToken)
#define APPPREF_KAKAO_REFRESHTOKEN_SZ PREF_SIZE(pref_app_t, Kakao_refreshToken)
#define APPPREF_WEBSTORAGE_ID_SZ PREF_SIZE(pref_app_t, WebStorage_id)
#define APPPREF_WEBSTORAGE_PW_SZ PREF_SIZE(pref_app_t, WebStorage_pw)
#define APPPREF_WEBSTORAGE_USERID_SZ PREF_SIZE(pref_app_t, WebStorage_userid)
#define APPPREF_WEBSTORAGE_AUTHTOKEN_SZ PREF_SIZE(pref_app_t, WebStorage_authToken)
#define APPPREF_WEBSTORAGE_AUTHTOKENSECRET_SZ PREF_SIZE(pref_app_t, WebStorage_authTokenSecret)
#define APPPREF_WEBSTORAGE_ACCESSTOKEN_SZ PREF_SIZE(pref_app_t, WebStorage_AccessToken)
#define APPPREF_WEBSTORAGE_ACCESSTOKENSECRET_SZ PREF_SIZE(pref_app_t, WebStorage_AccessTokenSecret)
#define APPPREF_EMAIL_SNDEMAILADDR_SZ PREF_SIZE(pref_app_t, Email_SndEmailAddr)
#define APPPREF_EMAIL_RCVEMAILADDR_SZ PREF_SIZE(pref_app_t, Email_RcvEmailAddr)
#define APPPREF_EMAIL_USERNAME_SZ PREF_SIZE(pref_app_t, Email_UserName)
#define APPPREF_EMAIL_USEREMAIL_SZ PREF_SIZE(pref_app_t, Email_UserEmail)
#define APPPREF_EMAIL_PW_ONOFF_SZ PREF_SIZE(pref_app_t, Email_pw_onoff)
#define APPPREF_EMAIL_SAVEDRCVEMAILNUM_SZ PREF_SIZE(pref_app_t, Email_SavedRcvEmailNum)
#define APPPREF_EMAIL_EMAILPASSWORD_SZ PREF_SIZE(pref_app_t, Email_EmailPassword)
#define APPPREF_EMAIL_SAVEDSNDLISTNUM_SZ PREF_SIZE(pref_app_t, Email_SavedSndListNum)
#define APPPREF_EMAIL_LASTESTSENDER_SZ PREF_SIZE(pref_app_t, Email_LastestSender)
#define APPPREF_FIRMNOTI_OK_SZ PREF_SIZE(pref_app_t, FirmNoti_Ok)
#define APPPREF_FIRMNOTI_NOTSHOW_SZ PREF_SIZE(pref_app_t, FirmNoti_Notshow)
#define APPPREF_SAVEDIDNUM_SZ PREF_SIZE(pref_app_t, SavedIDNum)
#define APPPREF_LASTESTID_SZ PREF_SIZE(pref_app_t, LastestID)
#define APPPREF_ALLSHARETVLINKNOTFIRSTRUN_SZ PREF_SIZE(pref_app_t, AllShareTvLinkNotFirstRun)
#define APPPREF_PCBACKUPNOTFIRSTRUN_SZ PREF_SIZE(pref_app_t, PcBackupNotFirstRun)
#define APPPREF_SMARTPHONELINKNOTFIRSTRUN_SZ PREF_SIZE(pref_app_t, SmartphoneLinkNotFirstRun)
#define APPPREF_SMARTPHONELINKMOBILEMACADDR_SZ PREF_SIZE(pref_app_t, SmartphoneLinkMobileMacAddr)
#define APPPREF_FOLDERNAME_SZ PREF_SIZE(pref_app_t, FolderName)
#define APPPREF_WEBSTORAGESERVERNAME_SZ PREF_SIZE(pref_app_t, WebStorageServerName)
#define APPPREF_CLOUDUPLOADSIZE_SZ PREF_SIZE(pref_app_t, CloudUploadSize)
#define APPPREF_DLNAACCESSCONTROL_SZ PREF_SIZE(pref_app_t, DLNAAccessControl)
#define APPPREF_SIGNATURE_SZ PREF_SIZE(pref_app_t, signature)
#define APPPREF_CHECKSUM_SZ PREF_SIZE(pref_app_t, checksum)
#define APPPREF_LAST_AP_SZ PREF_SIZE(pref_app_t, last_ap)
#define APPPREF_LAST_AUTOBACKUP_AP_SZ PREF_SIZE(pref_app_t, last_autobackup_ap)
#define APPPREF_TVLINKALLOWEDDEVICELIST_NAME_SZ PREF_SIZE(pref_app_t, TvLinkAllowedDeviceList_Name)
#define APPPREF_TVLINKALLOWEDDEVICELIST_MACADDR_SZ PREF_SIZE(pref_app_t, TvLinkAllowedDeviceList_MacAddr)
#define APPPREF_WIFI_PRIVACY_LOCK_PASSWD_SZ PREF_SIZE(pref_app_t, wifi_privacy_lock_passwd)

/** Application preference info */
extern const pref_info_t pref_app_info[];

#endif
