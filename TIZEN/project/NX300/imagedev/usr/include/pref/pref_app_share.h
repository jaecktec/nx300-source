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


#ifndef __PREF_APP_SHARE_H__
#define __PREF_APP_SHARE_H__

/**
 * VCONF Keys
 */
#define VCONFKEY_BROWSER_SKYDRIVE "memory/browser/sky_drive"
enum {
    SKYDRIVE_LOGIN_NONE = 0,
    SKYDRIVE_LOGIN_FAIL,
    SKYDRIVE_LOGIN_OK
};

#define VCONFKEY_BROWSER_LANDING_PAGE "memory/browser/landing_page"
enum {
    LANDING_PAGE_NONE = 0,
    LANDING_PAGE_LOG_IN_FAIL,
    LANDING_PAGE_LOG_IN_OK
};

#define VCONFKEY_BROWSER_POWER_OFF "memory/browser/browser_power_off"
enum {
    BROWSER_POWER_OFF_NONE = 0,
    BROWSER_POWER_OFF_NEED
};

#define VCONFKEY_BROWSER_EXIT_KEY "memory/browser/browser_exit_key"
enum {
    BROWSER_EXIT_KEY_NONE = 0,
    BROWSER_EXIT_KEY_MODEDIAL,
    BROWSER_EXIT_KEY_POWER_KEY,
    BROWSER_EXIT_KEY_WIFI_KEY,
    BROWSER_EXIT_KEY_HOME_KEY,
    BROWSER_EXIT_KEY_HOME_KEY_LONG
};

#define VCONFKEY_WIFIAPP_STATE "memory/app/wifi_app_state"
enum {
    WIFI_APP_STATE_NONE = 0,
    WIFI_APP_RUNING = 1,
    WIFI_APP_EXIT_NORMAL = 100,
    WIFI_APP_EXIT_PBSHARE_SUCCESS,
    WIFI_APP_EXIT_PBSHARE_FAIL,
    WIFI_APP_EXIT_PBSHARE_CANCEL,
    WIFI_APP_EXIT_WIFI_KEY,
    WIFI_APP_EXIT_USB_IN,
    WIFI_APP_EXIT_HDMI_IN,
    WIFI_APP_EXIT_AUTO,
    WIFI_APP_EXIT_SMART,
    WIFI_APP_EXIT_EXPERT,
    WIFI_APP_EXIT_AUTO_SHARE,
    WIFI_APP_EXIT_RVF,
    WIFI_APP_EXIT_HOME_KEY,
    WIFI_APP_EXIT_2D3D_MODE,
    WIFI_APP_EXIT_POWER_KEY = 1000, /** power off */
    WIFI_APP_EXIT_NO_CARD, /** power off */
    WIFI_APP_EXIT_LOW_BATTERY, /** power off */
    WIFI_APP_EXIT_PCBACKUP_POWEROFF, /** power off */
    WIFI_APP_STATE_MAX
};

#define VCONFKEY_FIRMWARENOTIFICATION_STATE "memory/app/wifi_firmwarenoti_state"
enum {
    WIFI_FIRMWARE_NOTI_NONE = 0,
    WIFI_FIRMWARE_NOTI_SETTING,	
};

#define VCONFKEY_BROWSER_DEFAULT_KEYBOARD "memory/browser/default_keyboard"	//str
#define VCONFKEY_BROWSER_DEFAULT_LANG "memory/browser/default_lang"	//int
#define VCONFKEY_BROWSER_IS_GLOBAL "memory/browser/is_global"	//int
enum {
    BROWSER_LANG_NATIONAL = 0,
    BROWSER_LANG_GLOBAL
};

#define VCONFKEY_BROWSER_MOVIE_POPUP "memory/browser/movie_popup"
enum {
    BROWSER_LANG_MOVIE_POPUP_NONE = 0,
    BROWSER_LANG_MOVIE_POPUP_OFF,
    BROWSER_LANG_MOVIE_POPUP_ON
};

#define VCONFKEY_BROWSER_POPUP_EXIT_KEY "memory/browser/browser_popup_exit_key"
enum {
    BROWSER_POPUP_EXIT_KEY_NONE = 0,
    BROWSER_POPUP_EXIT_KEY_MODEDIAL,
    BROWSER_POPUP_EXIT_KEY_POWER_KEY,
    BROWSER_POPUP_EXIT_KEY_WIFI_KEY,
    BROWSER_POPUP_EXIT_KEY_HOME_KEY,
    BROWSER_POPUP_EXIT_KEY_HOME_LONG
};

#define VCONFKEY_LENS_3D_MODE  "memory/app/eUI_3D_SHOT"   /** eUI_3D_SHOT_OFF=0, eUI_3D_SHOT_ON=1 */
#define VCONFKEY_CARD_LOCK     "memory/app/card_lock"     /** eUI_UNLOCK_CARD=0, eUI_LOCK_CARD=1 */
#define VCONFKEY_CAPTURE_STATE "memory/app/capture_state"
enum {
    CAPTURE_MEMORY_FULL = 0x1,
    CAPTURE_LENS_DETTACHED = 0x2,
    CAPTURE_LENS_LOCKED = 0x4,
    CAPTURE_LENS_KMOUNT = 0x8,
};

#endif /** __PREF_APP_SHARE_H__ */

