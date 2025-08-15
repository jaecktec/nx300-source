/*
 * libslp-setting
 *
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: Hakjoo Ko <hakjoo.ko@samsung.com>
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef __VCONF_KEYS_H__
#define __VCONF_KEYS_H__

/**
 * This file defines keys and values.
 *
 * @file        vconf-keys.h
 * @defgroup    vconf_key Definitions of shared Keys
 * @ingroup     VCONF
 * @author      Wonguk Jeong (wonguk.jeong@samsung.com)
 * @author      Sangjung Woo (sangjung.woo@samsung.com)
 * @version     0.2
 * @brief       This file has the definitions of shared keys.
 *
 * add keys(key name) and values(enum) here for shared keys....
 *
 */

/* ========================== Mobex Engine Keys & Values ============================ */
/**
 * @defgroup vconf_key_mobex Mobex Engine Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_mobex
 * @{
 * @brief Maintainer : sunbong.ha@samsung.com, injun.yang@samsung.com
 */
#define VCONFKEY_MOBEX_ENGINE_PREFIX "memory/mobex_engine"
#define VCONFKEY_MOBEX_CONNECTOR_PREFIX "memory/mobex_connector"

/**
 * <!-- reg-control keynum=0, value=nt -->
 * @brief mobex engine status
 */
#define VCONFKEY_MOBEX_ENGINE_STATUS_INT VCONFKEY_MOBEX_ENGINE_PREFIX"/status"
enum {
 VCONFKEY_MOBEX_ENGINE_STATUS_NOT_CONNECT = 0x00,
 VCONFKEY_MOBEX_ENGINE_STATUS_CONNECTED = 0x01,
 VCONFKEY_MOBEX_ENGINE_STATUS_SYNC_START = 0x02,
 VCONFKEY_MOBEX_ENGINE_STATUS_SYNC_END = 0x03
};

/* check memo sync start/end for mobex-engine */
#define VCONFKEY_MOBEX_ENGINE_MEMO_SYNC_STATUS VCONFKEY_MOBEX_ENGINE_PREFIX"/memo_sync_status"

/* connection information */
#define VCONFKEY_MOBEX_ENGINE_CONNECTION_METHOD_INT VCONFKEY_MOBEX_ENGINE_PREFIX"/conn_method"
enum {
 VCONFKEY_MOBEX_ENGIN_NONE = 0,
 VCONFKEY_MOBEX_ENGIN_USB,
 VCONFKEY_MOBEX_ENGIN_WIFI
};

#define VCONFKEY_MOBEX_CONNECTOR_STATUS VCONFKEY_MOBEX_CONNECTOR_PREFIX"/status"
enum {
        VCONFKEY_MOBEX_CONNECTOR_STATUS_DISCONNECTED = 0,
        VCONFKEY_MOBEX_CONNECTOR_STATUS_WAITING,
        VCONFKEY_MOBEX_CONNECTOR_STATUS_CONNECTED
};

/**
 * @}
 */

/* ========================== Telephony Keys & Values ============================ */
/**
 * @defgroup vconf_key_Telephony Telephony Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_Telephony
 * @{
 * @brief Maintainer : kyeongchul.kim@samsung.com, youngman.park@samsung.com
 */
#define VCONFKEY_TELEPHONY_PREFIX "memory/telephony"

/**
 * <!-- reg-control keynum=0, value=string -->
 * @brief current attached network name
 */
#define VCONFKEY_TELEPHONY_NWNAME   VCONFKEY_TELEPHONY_PREFIX"/nw_name"

/**
 * <!-- reg-control keynum=1, value=int -->
 * @brief it stands for current attached network PLMN value
 */
#define VCONFKEY_TELEPHONY_PLMN     VCONFKEY_TELEPHONY_PREFIX"/plmn"

/**
 * <!-- reg-control keynum=2, value=int -->
 * @brief it stands for current attached network LAC value
 */
#define VCONFKEY_TELEPHONY_LAC      VCONFKEY_TELEPHONY_PREFIX"/lac"

/**
 * <!-- reg-control keynum=3, value=int -->
 * @brief it stands for current attached network cell id value
 */
#define VCONFKEY_TELEPHONY_CELLID   VCONFKEY_TELEPHONY_PREFIX"/cell_id"

/**
 * <!-- reg-control keynum=4, value=enum -->
 * @brief it stands for current network type (3G, 2G, EDGE, Searching, Emergency, etc)
 */
#define VCONFKEY_TELEPHONY_SVCTYPE VCONFKEY_TELEPHONY_PREFIX"/svc_type"
enum {
	VCONFKEY_TELEPHONY_SVCTYPE_NONE,	/**< Network unknown */
	VCONFKEY_TELEPHONY_SVCTYPE_NOSVC,	/**< Network no service */
	VCONFKEY_TELEPHONY_SVCTYPE_EMERGENCY,	/**< Network emergency */
	VCONFKEY_TELEPHONY_SVCTYPE_SEARCH,	/**< Network search 1900 */
	VCONFKEY_TELEPHONY_SVCTYPE_2G,			/**< Network 2G */
	VCONFKEY_TELEPHONY_SVCTYPE_2_5G,		/**< Network 2.5G */
	VCONFKEY_TELEPHONY_SVCTYPE_2_5G_EDGE,	/**< Network EDGE */
	VCONFKEY_TELEPHONY_SVCTYPE_3G,			/**< Network UMTS */
	VCONFKEY_TELEPHONY_SVCTYPE_HSDPA	/**< Network HSDPA */
};

/**
 * <!-- reg-control keynum=5, value=enum -->
 * @brief it stands for current network circuit service availability
 */
#define VCONFKEY_TELEPHONY_SVC_CS VCONFKEY_TELEPHONY_PREFIX"/svc_cs"
enum {
	VCONFKEY_TELEPHONY_SVC_CS_UNKNOWN = 0x00,
	VCONFKEY_TELEPHONY_SVC_CS_OFF,
	VCONFKEY_TELEPHONY_SVC_CS_ON
};

/**
 * <!-- reg-control keynum=6, value=enum -->
 * @brief it stands for current network package service availability
 */
#define VCONFKEY_TELEPHONY_SVC_PS VCONFKEY_TELEPHONY_PREFIX"/svc_ps"
enum {
	VCONFKEY_TELEPHONY_SVC_PS_UNKNOWN = 0x00,
	VCONFKEY_TELEPHONY_SVC_PS_OFF,
	VCONFKEY_TELEPHONY_SVC_PS_ON
};

/**
 * <!-- reg-control keynum=7, value=enum -->
 * @brief it stands for current network zone is home zone or roaming zone
 */
#define VCONFKEY_TELEPHONY_SVC_ROAM VCONFKEY_TELEPHONY_PREFIX"/svc_roam"
enum {
	VCONFKEY_TELEPHONY_SVC_ROAM_OFF = 0x00,
	VCONFKEY_TELEPHONY_SVC_ROAM_ON
};

#define VCONFKEY_TELEPHONY_ZONE_TYPE VCONFKEY_TELEPHONY_PREFIX"/zone_type"
enum {
	VCONFKEY_TELEPHONY_ZONE_NONE = 0x00,
	VCONFKEY_TELEPHONY_ZONE_HOME,
	VCONFKEY_TELEPHONY_ZONE_CITY
};

/**
 * <!-- reg-control keynum=8, value=enum -->
 * @brief it stands for sim initialization status
 */
#define VCONFKEY_TELEPHONY_SIM_INIT VCONFKEY_TELEPHONY_PREFIX"/sim_init"
enum {
	VCONFKEY_TELEPHONY_SIM_INIT_NONE = 0x00,
	VCONFKEY_TELEPHONY_SIM_INIT_COMPLETED
};

/**
 * <!-- reg-control keynum=9, value=enum -->
 * @brief it stands for current sim is needed several lock verification or not
 */
#define VCONFKEY_TELEPHONY_SIM_CHV VCONFKEY_TELEPHONY_PREFIX"/sim_chv"
enum {
	VCONFKEY_TELEPHONY_SIM_CHV_NONE = 0x00,
	VCONFKEY_TELEPHONY_SIM_CHV_REQUIRED
};

/**
 * <!-- reg-control keynum=10, value=enum -->
 * @brief it stands for current device has SIM or not
 */
#define VCONFKEY_TELEPHONY_SIM_SLOT VCONFKEY_TELEPHONY_PREFIX"/sim_slot"
enum {
	VCONFKEY_TELEPHONY_SIM_UNKNOWN = 0x00,
	VCONFKEY_TELEPHONY_SIM_INSERTED,
	VCONFKEY_TELEPHONY_SIM_NOT_PRESENT,
	VCONFKEY_TELEPHONY_SIM_CARD_ERROR
};

/**
 * <!-- reg-control keynum=11, value=enum -->
 * @brief it stands for current telephony phonebook is ready to give valid value or not
 */
#define VCONFKEY_TELEPHONY_SIM_PB_INIT VCONFKEY_TELEPHONY_PREFIX"/pb_init"
enum {
	VCONFKEY_TELEPHONY_SIM_PB_INIT_NONE = 0x00,
	VCONFKEY_TELEPHONY_SIM_PB_INIT_COMPLETED
};

/**
 * <!-- reg-control keynum=12, value=enum -->
 * @brief it stands for current call status ( idle, connect, held )
 */
#define VCONFKEY_TELEPHONY_CALL_STATE VCONFKEY_TELEPHONY_PREFIX"/call_state"
enum {
	VCONFKEY_TELEPHONY_CALL_CONNECT_IDLE = 0x00,
	VCONFKEY_TELEPHONY_CALL_CONNECT_ACTIVE,
	VCONFKEY_TELEPHONY_CALL_CONNECT_HELD
};

#define VCONFKEY_TELEPHONY_CALL_FORWARD_STATE VCONFKEY_TELEPHONY_PREFIX"/call_forward_state"
enum {
	VCONFKEY_TELEPHONY_CALL_FORWARD_OFF = 0x00,
	VCONFKEY_TELEPHONY_CALL_FORWARD_ON = 0x01
};

/**
 * <!-- reg-control keynum=13, value=enum -->
 * @brief it stands for current telephony apis is ready to use or not
 */
#define VCONFKEY_TELEPHONY_TAPI_STATE VCONFKEY_TELEPHONY_PREFIX"/tapi_state"
enum {
	VCONFKEY_TELEPHONY_TAPI_STATE_NONE = 0x00,
	VCONFKEY_TELEPHONY_TAPI_STATE_READY
};

/**
 * <!-- reg-control keynum=14, value=enum -->
 * @brief it stands for display priority between SIM SPN and PLMN
 */
#define VCONFKEY_TELEPHONY_SPN_DISP_CONDITION VCONFKEY_TELEPHONY_PREFIX"/spn_disp_condition"
enum {
	VCONFKEY_TELEPHONY_DISP_INVALID = 0x00,
	VCONFKEY_TELEPHONY_DISP_SPN,
	VCONFKEY_TELEPHONY_DISP_PLMN,
	VCONFKEY_TELEPHONY_DISP_SPN_PLMN
};

/**
 * <!-- reg-control keynum=15, value=string -->
 * @brief it stands for SPN name which is stored in SIM card
 */
#define VCONFKEY_TELEPHONY_SPN_NAME VCONFKEY_TELEPHONY_PREFIX"/spn"

#define VCONFKEY_TELEPHONY_SAT_IDLE_SCREEN_EVENT VCONFKEY_TELEPHONY_PREFIX"/sat_idle"
enum {
	VCONFKEY_TELEPHONY_SAT_EVENT_DISABLED,
	VCONFKEY_TELEPHONY_SAT_EVENT_ENABLED
};

#define VCONFKEY_TELEPHONY_SAT_STATE VCONFKEY_TELEPHONY_PREFIX"/sat_state"
enum {
	VCONFKEY_TELEPHONY_SAT_NONE = 0x00,
	VCONFKEY_TELEPHONY_SAT_READY
};

#define VCONFKEY_TELEPHONY_SAT_SETUP_IDLE_TEXT VCONFKEY_TELEPHONY_PREFIX"/idle_text"

#define VCONFKEY_TELEPHONY_ZONE_ZUHAUSE VCONFKEY_TELEPHONY_PREFIX"/zuhause_zone"

/**
 * <!-- reg-control keynum=16, value=enum -->
 * @brief it stands for current network RSSI strength
 */
#define VCONFKEY_TELEPHONY_RSSI VCONFKEY_TELEPHONY_PREFIX"/rssi"
enum {
	VCONFKEY_TELEPHONY_RSSI_0 = 0x00,
	VCONFKEY_TELEPHONY_RSSI_1,
	VCONFKEY_TELEPHONY_RSSI_2,
	VCONFKEY_TELEPHONY_RSSI_3,
	VCONFKEY_TELEPHONY_RSSI_4,
	VCONFKEY_TELEPHONY_RSSI_5,
	VCONFKEY_TELEPHONY_RSSI_6
};

#define VCONFKEY_TELEPHONY_LOW_BATTERY VCONFKEY_TELEPHONY_PREFIX"/low_battery"
enum {
	VCONFKEY_TELEPHONY_BATT_POWER_OFF_LEVEL = 0x01,
	VCONFKEY_TELEPHONY_BATT_CRIT_LOW_LEVEL,
	VCONFKEY_TELEPHONY_BATT_LOW_LEVEL,
	VCONFKEY_TELEPHONY_BATT_NORMAL_LEVEL
};

#define VCONFKEY_TELEPHONY_IMEI VCONFKEY_TELEPHONY_PREFIX"/imei"

/**
 * <!-- reg-control keynum=17, value=string -->
 * @brief it stands for current inserted SIM number. This value is optional
 */
#define VCONFKEY_TELEPHONY_SUBSCRIBER_NUMBER VCONFKEY_TELEPHONY_PREFIX"/szSubscriberNumber"

/**
 * <!-- reg-control keynum=18, value=string -->
 * @brief it stands for current inserted SIM name. This value is optional
 */
#define VCONFKEY_TELEPHONY_SUBSCRIBER_NAME VCONFKEY_TELEPHONY_PREFIX"/szSubscriberAlpha"

#define VCONFKEY_TELEPHONY_IMEI_FACTORY_REBOOT VCONFKEY_TELEPHONY_PREFIX"/bFactoryProcess"	/* int 0:fail, 1:success */
enum {
	VCONFKEY_TELEPHONY_FACTORYMODE_OFF = 0x00,
	VCONFKEY_TELEPHONY_FACTORYMODE_ON = 0x01
};

#define VCONFKEY_TELEPHONY_SIM_FACTORY_MODE VCONFKEY_TELEPHONY_PREFIX"/bIMSIFactoryProcess"	/* int 0:normal, 1:factory sim */
enum {
	VCONFKEY_TELEPHONY_SIM_FACTORYMODE_OFF = 0x00,
	VCONFKEY_TELEPHONY_SIM_FACTORYMODE_ON = 0x01
};

#define VCONFKEY_TELEPHONY_SWVERSION VCONFKEY_TELEPHONY_PREFIX"/szSWVersion"	/* string */

#define VCONFKEY_TELEPHONY_HWVERSION VCONFKEY_TELEPHONY_PREFIX"/szHWVersion"	/* string */

#define VCONFKEY_TELEPHONY_CALDATE VCONFKEY_TELEPHONY_PREFIX"/szCalDate"	/* string */

#define VCONFKEY_TELEPHONY_PRODUCTCODE VCONFKEY_TELEPHONY_PREFIX"/productCode"	/* string */

/* Factory key string block, by Youngman Park <youngman.park@samsung.com> */
#define VCONFKEY_TELEPHONY_DB_PREFIX "db/telephony"
#define VCONFKEY_TELEPHONY_FACTORY_KSTRINGB VCONFKEY_TELEPHONY_DB_PREFIX"/bKeyStringBlock"
enum {
	VCONFKEY_TELEPHONY_FACTORY_KSTRINGB_OFF = 0x00,
	VCONFKEY_TELEPHONY_FACTORY_KSTRINGB_ON = 0x01
};

/* manage telephony call state */
#define VCONFKEY_TELEPHONY_CALL1_STATE VCONFKEY_TELEPHONY_PREFIX"/call1_state"
#define VCONFKEY_TELEPHONY_CALL2_STATE VCONFKEY_TELEPHONY_PREFIX"/call2_state"
#define VCONFKEY_TELEPHONY_CALL3_STATE VCONFKEY_TELEPHONY_PREFIX"/call3_state"
#define VCONFKEY_TELEPHONY_CALL4_STATE VCONFKEY_TELEPHONY_PREFIX"/call4_state"
#define VCONFKEY_TELEPHONY_CALL5_STATE VCONFKEY_TELEPHONY_PREFIX"/call5_state"
#define VCONFKEY_TELEPHONY_CALL6_STATE VCONFKEY_TELEPHONY_PREFIX"/call6_state"
enum {
        VCONFKEY_TELEPHONY_CALL_STATE_IDLE = 0x00,
        VCONFKEY_TELEPHONY_CALL_STATE_ACTIVE,
        VCONFKEY_TELEPHONY_CALL_STATE_HELD,
        VCONFKEY_TELEPHONY_CALL_STATE_DIALING,
        VCONFKEY_TELEPHONY_CALL_STATE_ALERT,
        VCONFKEY_TELEPHONY_CALL_STATE_INCOMING,
        VCONFKEY_TELEPHONY_CALL_STATE_WAITING
};

/**
 * @}
 */

/* ============================ SAT Keys & Values ============================*/
/**
 * @defgroup vconf_key_sat Sim Application Toolkit Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_sat SAT
 * @{
 * @brief Maintainer : sungjoon.won@samsung.com
 */
#define VCONFKEY_SAT_PREFIX "memory/sat"

 /**
 * <!-- reg-control keynum=0, value=string -->
 * @brief It contains a text string which is provided by SETUP IDLE MODE TEXT command from SATK
 */
#define VCONFKEY_SAT_IDLE_TEXT    VCONFKEY_SAT_PREFIX"/idle_text"

/**
 * @}
 */
/* ============================ Message Keys & Values ============================*/
/**
 * @defgroup vconf_key_Message Message Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_Message
 * @{
 * @brief Maintainer : jyjeong@samsung.com
 */
/* [DO NOT UPDATE THIS] */
#define VCONFKEY_MSG_MEMORY_PREFIX			"memory/msg"
#define VCONFKEY_MSG_DB_PREFIX				"db/msg"
#define VCONFKEY_MSG_SERVER_READY			VCONFKEY_MSG_MEMORY_PREFIX"/ready"

#define VCONFKEY_MESSAGE_RECV_SMS_STATE			VCONFKEY_MSG_DB_PREFIX"/recv_sms"
#define VCONFKEY_MESSAGE_RECV_MMS_STATE			VCONFKEY_MSG_DB_PREFIX"/recv_mms"

#define VCONFKEY_MESSAGE_NETWORK_MODE			VCONFKEY_MSG_DB_PREFIX"/network_mode"

enum {
	VCONFKEY_MESSAGE_NETWORK_PS_ONLY = 0x01,
	VCONFKEY_MESSAGE_NETWORK_CS_ONLY = 0x02,
	VCONFKEY_MESSAGE_NETWORK_PS_PREFER = 0x03,
	VCONFKEY_MESSAGE_NETWORK_CS_PREFER = 0x04
};

/**
 * @}
 */

/* ============================ FileManager Service Keys & Values ============================*/
/**
 * @defgroup vconf_key_FileManagerService FileManager Service Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_FileManagerService
 * @{
 * @brief Maintainer : yy9875.kim@samsung.com
 */

#define VCONFKEY_FILEMANAGER_MMC_STATUS		"memory/filemanager/Mmc"
enum {
	VCONFKEY_FILEMANAGER_MMC_REMOVED = 0,
	VCONFKEY_FILEMANAGER_MMC_LOADING,
	VCONFKEY_FILEMANAGER_MMC_LOADED,
	VCONFKEY_FILEMANAGER_MMC_FULL
};

#define VCONFKEY_FILEMANAGER_DB_STATUS    "db/filemanager/dbupdate"
enum {
	VCONFKEY_FILEMANAGER_DB_UPDATING = 0,
	VCONFKEY_FILEMANAGER_DB_UPDATED
};

/**
 * @}
 */

/* ============================ Instant Message Keys & Values ============================*/
/**
 * @defgroup vconf_key_IM Instant Message Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_IM
 * @{
 * @brief Maintainer : nosweet7958@gmail.com
 */
#define VCONFKEY_IM_RECV_UNREAD    "db/im/recv_unread"

/**
 * @}
 */

/* ============================ Testmode Keys ============================*/
/**
 * @defgroup vconf_key_Testmode Testmode Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_Testmode
 * @{
 * @brief Maintainer : inho48.oh@samsung.com
 */
#define VCONFKEY_TESTMODE_PREFIX    "db/testmode"
enum {
	VCONFKEY_TESTMODE_OFF = 0,
	VCONFKEY_TESTMODE_ON
};

#define VCONFKEY_TESTMODE_AUTO_ANSWER		VCONFKEY_TESTMODE_PREFIX"/auto_answer"

#define VCONFKEY_TESTMODE_VT_CAM_SETTING	VCONFKEY_TESTMODE_PREFIX"/vt_cam_setting"
enum {
	VCONFKEY_TESTMODE_CAM_FRONT = 0,
	VCONFKEY_TESTMODE_CAM_EXTERNAL,
	VCONFKEY_TESTMODE_CAM_MAX
};

/**
 * @}
 */

/* ============================ Admin Keys & Values ============================*/
/**
 * @defgroup vconf_key_Launcher Launcher Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_Launcher
 * @{
 * @brief Maintainer : inho48.oh@samsung.com
 */

#define VCONFKEY_ADMIN_PREFIX				"db/admin"

#define VCONFKEY_ADMIN_INTNL_JAVA_AUTOTEST_URL		VCONFKEY_ADMIN_PREFIX"/autotest_url"
#define VCONFKEY_ADMIN_UAGENT				VCONFKEY_ADMIN_PREFIX"/uagent"
#define VCONFKEY_ADMIN_UAPROF_URL_2G		VCONFKEY_ADMIN_PREFIX"/uaprof_url_2g"
#define VCONFKEY_ADMIN_UAPROF_URL_3G		VCONFKEY_ADMIN_PREFIX"/uaprof_url_3g"
#define VCONFKEY_ADMIN_GCF_TEST				VCONFKEY_ADMIN_PREFIX"/gcf_test"
enum {
	VCONFKEY_ADMIN_GCF_OFF = 0,
	VCONFKEY_ADMIN_GCF_ON
};
/**
 * @}
 */

/* =========================== Menu Screen Keys  ================================*/
/**
 * @defgroup vconf_key_menu_screen
 * @ingroup vconf_key
 * @addtogroup vconf_key_menu_screen
 * @{
 * @brief Maintainer : jinny.yoon@samsung.com
 */
#define VCONFKEY_BGSET                  "db/menu_widget/bgset"
#define VCONFKEY_LANGSET                "db/menu_widget/language"
#define VCONFKEY_REGIONFORMAT           "db/menu_widget/regionformat"
#define VCONFKEY_REGIONFORMAT_TIME1224	"db/menu_widget/regionformat_time1224"
enum {
	VCONFKEY_TIME_FORMAT_12 = 1,
	VCONFKEY_TIME_FORMAT_24
};

/* Maintainer : hyejin0906.kim@samsung.com */
#define VCONFKEY_LAUNCH_EFFECT          "db/menu_widget/launch_effect"

/**
 * @}
 */

/* ============================ Idle screen (currently menu-screen) ============================*/
/**
 * @defgroup vconf_key_idle_screen
 * @ingroup vconf_key
 * @addtogroup vconf_key_idle_screen
 * @{
 * @brief Maintainer : jinny.yoon@samsung.com
 */
#define VCONFKEY_IDLE_SCREEN_TOP "memory/idle_screen/top"
enum {
	VCONFKEY_IDLE_SCREEN_TOP_FALSE = 0x00,
	VCONFKEY_IDLE_SCREEN_TOP_TRUE
};
/**
 * @}
 */


/* ========================== System Manager Notification ============================= */
/**
 * @defgroup vconf_key_SystemManager System Manager Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_SystemManager
 * @{
 * @brief Maintainer : jinkun.jang@samsung.com
 */

/**
 * <!-- reg-control keynum=20, value=int -->
 * @brief Charger status. Value: 1(charging) or 0(not)
 */
#define VCONFKEY_SYSMAN_BATTERY_CHARGE_NOW			"memory/Battery/Charger"

/**
 * <!-- reg-control keynum=21, value=enum -->
 * @brief It indicates current battery low status
 */
#define VCONFKEY_SYSMAN_BATTERY_STATUS_LOW		"memory/Battery/Status/Low"
enum {
	VCONFKEY_SYSMAN_BAT_POWER_OFF = 1,
	VCONFKEY_SYSMAN_BAT_CRITICAL_LOW,
	VCONFKEY_SYSMAN_BAT_WARNING_LOW,
	VCONFKEY_SYSMAN_BAT_NORMAL
};

#define VCONFKEY_SYSMAN_BATTERY_CAPACITY        "memory/Battery/Capacity"

/**
 * <!-- reg-control keynum=22, value=enum -->
 * @brief USB connection status
 */
#define VCONFKEY_SYSMAN_USB_STATUS				"memory/Connectivity/USB"
enum {
	VCONFKEY_SYSMAN_USB_DISCONNECTED = 0,
	VCONFKEY_SYSMAN_USB_CONNECTED,
	VCONFKEY_SYSMAN_USB_AVAILABLE
};

#define VCONFKEY_SYSMAN_USB_CONN_MODE           "memory/Connectivity/USB_mode"
enum {
        VCONFKEY_SYSMAN_USB_MODE_UMS_NONE = 0,
        VCONFKEY_SYSMAN_USB_MODE_UMS_PHONE,
        VCONFKEY_SYSMAN_USB_MODE_UMS_MMC
};

#define VCONFKEY_SYSMAN_USB_HOST_STATUS			"memory/Device/usbhost/status"
enum {
         VCONFKEY_SYSMEN_USB_HOST_DISCONNECTED = 0,
         VCONFKEY_SYSMEN_USB_HOST_CONNECTED,
         VCONFKEY_SYSMEN_USB_HOST_CHANGED
};

/**
 * <!-- reg-control keynum=23, value=enum -->
 * @brief It indicates MMC card
 */
#define VCONFKEY_SYSMAN_MMC_STATUS				"memory/Device/Mmc"
enum {
	VCONFKEY_SYSMAN_MMC_REMOVED = 0,
	VCONFKEY_SYSMAN_MMC_MOUNTED,
	VCONFKEY_SYSMAN_MMC_INSERTED_NOT_MOUNTED
};

#define VCONFKEY_SYSMAN_LCD_TIMEOUT_NORMAL		"db/MainLCD/Backlight/Normal"
#define VCONFKEY_SYSMAN_LCD_TIMEOUT_DIM			"db/MainLCD/Backlight/Dim"

/**
 * <!-- reg-control keynum=24, value=enum -->
 * @brief Earjack connection status
 */
#define VCONFKEY_SYSMAN_EARJACK				"memory/Device/EarJack"
enum {
	VCONFKEY_SYSMAN_EARJACK_REMOVED = 0,
	VCONFKEY_SYSMAN_EARJACK_3WIRE = 0x1,
	VCONFKEY_SYSMAN_EARJACK_4WIRE = 0x3,
	VCONFKEY_SYSMAN_EARJACK_TVOUT = 0x10
};

#define VCONFKEY_SYSMAN_EARJACKKEY				"memory/Device/EarJackKey"

/**
 * <!-- reg-control keynum=25, value=enum -->
 * @brief Current low-memory status
 */
#define VCONFKEY_SYSMAN_LOW_MEMORY				"memory/sysman/low_memory"
enum {
	VCONFKEY_SYSMAN_LOW_MEMORY_NORMAL = 0x01,
	VCONFKEY_SYSMAN_LOW_MEMORY_SOFT_WARNING = 0x02,
	VCONFKEY_SYSMAN_LOW_MEMORY_HARD_WARNING = 0x04
};

#define VCONFKEY_SYSMAN_CRADLE_STATUS                  "memory/Device/Cradle/Status"

#define VCONFKEY_SYSMAN_SLIDING_KEYBOARD		"memory/Device/Sliding_keyboard"
enum {
	VCONFKEY_SYSMAN_SLIDING_KEYBOARD_NOT_SUPPORTED = -1,
	VCONFKEY_SYSMAN_SLIDING_KEYBOARD_NOT_AVAILABE = 0,
        VCONFKEY_SYSMAN_SLIDING_KEYBOAED_AVAILABLE
};

/* requested by dg0402.jang for USB-Host USB Storage Mount. 2011-07-21 */
#define VCONFKEY_SYSMAN_ADDED_USB_STORAGE              "memory/Device/usbhost/added_storage"
#define VCONFKEY_SYSMAN_REMOVED_USB_STORAGE            "memory/Device/usbhost/removed_storage"

/**
 * @}
 */

/* ========================== Power Manager Notification ============================= */
/**
 * @defgroup vconf_key_PowerManager Power Manager Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_PowerManager
 * @{
 * @brief Maintainer : jinkun.jang@samsung.com
 */

/**
 * <!-- reg-control keynum=26, value=enum -->
 * @brief It saves Phone's power managing state
 */
#define VCONFKEY_PM_STATE				"memory/pwrmgr/state"
enum {
	VCONFKEY_PM_STATE_NORMAL = 1,
	VCONFKEY_PM_STATE_LCDDIM,
	VCONFKEY_PM_STATE_LCDOFF,
	VCONFKEY_PM_STATE_SLEEP
};

/**
 * @}
 */

/* ========================== For Setting UI============================= */
/**
 * @defgroup vconf_key_SettingUI Setting application Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_SettingUI
 * @{
 * @brief Maintainer : hyejin0906.kim@samsung.com
 */

#define VCONFKEY_SETAPPL_PREFIX  "db/setting"
#define VCONFKEY_SETAPPL_MEM_PREFIX  "memory/setting"

/* main setting*/
#define VCONFKEY_SETAPPL_FLIGHT_MODE_BOOL VCONFKEY_SETAPPL_PREFIX"/flight_mode"

/* rotate lock */
#define VCONFKEY_SETAPPL_ROTATE_LOCK_BOOL VCONFKEY_SETAPPL_PREFIX"/rotate_lock"

/* setting > sound requested by hyejin0906.kim (20110608) */
#define VCONFKEY_SETAPPL_SOUND_LOCK_BOOL                VCONFKEY_SETAPPL_PREFIX"/sound/sound_lock"

/* setting > sound requested by hyejin0906.kim (20010629) */
#define VCONFKEY_SETAPPL_MEDIA_SOUND_VOLUME_INT         VCONFKEY_SETAPPL_PREFIX"/sound/media/sound_volume"

/* Widget Theme	*/
#define VCONFKEY_SETAPPL_WIDGET_THEME_STR               VCONFKEY_SETAPPL_PREFIX"/widget_theme"

/* Brightness setting requested by mj2004.park */
#define VCONFKEY_SETAPPL_LCD_BRIGHTNESS			VCONFKEY_SETAPPL_PREFIX"/Brightness"

/* device name key requested by mj2004.park */
#define VCONFKEY_SETAPPL_DEVICE_NAME_STR		VCONFKEY_SETAPPL_PREFIX"/device_name"

/*------------------------------------------> New VCONF keys for sound setting.*/
enum {
	SETTING_SOUND_REP_ONCE = 0,
	SETTING_SOUND_REP_EVERY_2_MIN,
	SETTING_SOUND_REP_EVERY_5_MIN,
	SETTING_SOUND_REP_EVERY_10_MIN
};


#define VCONFKEY_SETAPPL_SOUND_STATUS_BOOL				        VCONFKEY_SETAPPL_PREFIX"/sound/sound_on"
#define VCONFKEY_SETAPPL_VIBRATION_STATUS_BOOL				    VCONFKEY_SETAPPL_PREFIX"/sound/vibration_on"

#define VCONFKEY_SETAPPL_CALL_RINGTONE_SOUND_VOLUME_INT			VCONFKEY_SETAPPL_PREFIX"/sound/call/ringtone_sound_volume"
#define VCONFKEY_SETAPPL_CALL_RINGTONE_PATH_STR				    VCONFKEY_SETAPPL_PREFIX"/sound/call/ringtone_path"
#define VCONFKEY_SETAPPL_CALL_VIBRATION_PATTERN_INT			    VCONFKEY_SETAPPL_PREFIX"/sound/call/vibration_type"
#define VCONFKEY_SETAPPL_NOTI_SOUND_VOLUME_INT				    VCONFKEY_SETAPPL_PREFIX"/sound/noti/sound_volume"
#define VCONFKEY_SETAPPL_NOTI_MSG_ALERT_REP_TYPE_INT			VCONFKEY_SETAPPL_PREFIX"/sound/noti/msg_alert_rep_type"
#define VCONFKEY_SETAPPL_NOTI_MSG_RINGTONE_PATH_STR			    VCONFKEY_SETAPPL_PREFIX"/sound/noti/msg_ringtone_path"
#define VCONFKEY_SETAPPL_NOTI_EMAIL_ALERT_REP_TYPE_INT			VCONFKEY_SETAPPL_PREFIX"/sound/noti/email_alert_rep_type"
#define VCONFKEY_SETAPPL_NOTI_EMAIL_RINGTONE_PATH_STR			VCONFKEY_SETAPPL_PREFIX"/sound/noti/email_ringtone_path"


#define VCONFKEY_SETAPPL_NOTI_VIBRATION_LEVEL_INT			    VCONFKEY_SETAPPL_PREFIX"/sound/noti/vibration_level"
#define VCONFKEY_SETAPPL_TOUCH_FEEDBACK_SOUND_VOLUME_INT		VCONFKEY_SETAPPL_PREFIX"/sound/touch_feedback/sound_volume"
#define VCONFKEY_SETAPPL_TOUCH_FEEDBACK_VIBRATION_LEVEL_INT     VCONFKEY_SETAPPL_PREFIX"/sound/touch_feedback/vibration_level"
/*<------------------------------------------ New VCONF keys for sound setting.*/

/* USB-SETTING - ty317.kim */
#define VCONFKEY_SETAPPL_USB_IN_MODE_CHANGE                     VCONFKEY_SETAPPL_MEM_PREFIX"/usb_in_mode_change"
#define VCONFKEY_SETAPPL_SELECT_POPUP_BTN_INT                   VCONFKEY_SETAPPL_PREFIX"/select_popup_btn"

/* connectivity */
#define VCONFKEY_SETAPPL_USB_MODE_INT                           VCONFKEY_SETAPPL_MEM_PREFIX"/usb_mode"
#define VCONFKEY_SETAPPL_USB_SEL_MODE_INT                       VCONFKEY_SETAPPL_MEM_PREFIX"/usb_sel_mode"

#define VCONFKEY_SETAPPL_SELECT_NETWORK_INT                     VCONFKEY_SETAPPL_PREFIX"/select_network"
#define VCONFKEY_SETAPPL_NETWORK_MODE_INT                       VCONFKEY_SETAPPL_PREFIX"/network_mode"

enum {
	SETTING_USB_NONE_MODE = -1,
	SETTING_USB_SAMSUNG_KIES = 0,
	SETTING_USB_MASS_STORAGE,
	/* SETTING_USB_INTERNET_SHARING, */
	SETTING_USB_KIES_INSTALLER,
	SETTING_USB_DEBUG_MODE,
	SETTING_USB_MOBILE_HOTSPOT
};	/* connectivity - usb connection */


#define VCONFKEY_SETAPPL_STATE_POWER_ON_LOCK_BOOL		        VCONFKEY_SETAPPL_PREFIX"/power_on_lock"

#define VCONFKEY_SETAPPL_STATE_FIXED_DIALING_MODE_BOOL		    VCONFKEY_SETAPPL_PREFIX"/fixed_dialing_mode"
/* For security simple password menu by hyejin0906.kim */
#define VCONFKEY_SETAPPL_STATE_SIMPLE_PASSWORD_BOOL		        VCONFKEY_SETAPPL_PREFIX"/simple_password"

/* Find my mobile by byonguk.lee */
#define VCONFKEY_SETAPPL_FIND_MY_MOBILE_SIM_CHANGE_ALERT_BOOL   VCONFKEY_SETAPPL_PREFIX"/fmm/sim_change_alert"
#define VCONFKEY_SETAPPL_FIND_MY_MOBILE_RECIPIENTS_STR          VCONFKEY_SETAPPL_PREFIX"/fmm/recipients"
#define VCONFKEY_SETAPPL_FIND_MY_MOBILE_SENDER_STR              VCONFKEY_SETAPPL_PREFIX"/fmm/sender"
#define VCONFKEY_SETAPPL_FIND_MY_MOBILE_MESSAGE_STR             VCONFKEY_SETAPPL_PREFIX"/fmm/alert_message"
#define VCONFKEY_SETAPPL_FIND_MY_MOBILE_REMOTE_CONTROL_BOOL     VCONFKEY_SETAPPL_PREFIX"/fmm/remote_control"
#define VCONFKEY_SETAPPL_FIND_MY_MOBILE_LOCATION_CONSENT_BOOL   VCONFKEY_SETAPPL_PREFIX"/fmm/location_consent"

/* mobile tracker */
#define VCONFKEY_SETAPPL_STATE_MOBILE_TRACKER_BOOL              VCONFKEY_SETAPPL_FIND_MY_MOBILE_SIM_CHANGE_ALERT_BOOL
#define VCONFKEY_SETAPPL_MOBILE_TRACKER_RECIPIENTS_STR          VCONFKEY_SETAPPL_FIND_MY_MOBILE_RECIPIENTS_STR
#define VCONFKEY_SETAPPL_MOBILE_TRACKER_SENDER_PHONE_STR        VCONFKEY_SETAPPL_FIND_MY_MOBILE_SENDER_STR
#define VCONFKEY_SETAPPL_MOBILE_TRACKER_MSG_STR                 VCONFKEY_SETAPPL_FIND_MY_MOBILE_MESSAGE_STR

/* display and light */
#define VCONFKEY_SETAPPL_FONT_SIZE_INT                          VCONFKEY_SETAPPL_PREFIX"/font_size"
#define VCONFKEY_SETAPPL_FONT_TYPE_INT                          VCONFKEY_SETAPPL_PREFIX"/font_type"

#define VCONFKEY_SETAPPL_BRIGHTNESS_AUTOMATIC_BOOL              VCONFKEY_SETAPPL_PREFIX"/brightness_automatic"

/* time and date */
#define VCONFKEY_SETAPPL_STATE_AUTOMATIC_TIME_UPDATE_BOOL       VCONFKEY_SETAPPL_PREFIX"/automatic_time_update"

#define VCONFKEY_SETAPPL_DATE_FORMAT_INT                        VCONFKEY_SETAPPL_PREFIX"/date_format"
#define VCONFKEY_SETAPPL_TIMEZONE_ID                            VCONFKEY_SETAPPL_PREFIX"/timezone_id"
#define VCONFKEY_SETAPPL_TIMEZONE_INT                           VCONFKEY_SETAPPL_PREFIX"/timezone"
#define VCONFKEY_SETAPPL_CITYNAME_INDEX_INT                     VCONFKEY_SETAPPL_PREFIX"/cityname_id"
#define VCONFKEY_SETAPPL_WEEKOFDAY_FORMAT_INT                   VCONFKEY_SETAPPL_PREFIX"/weekofday_format"

/* phone */

#define VCONFKEY_SETAPPL_LANG_INT                               VCONFKEY_SETAPPL_PREFIX"/lang"

#define VCONFKEY_SETAPPL_STATE_TICKER_NOTI_IM_BOOL              VCONFKEY_SETAPPL_PREFIX"/ticker_noti/im"
#define VCONFKEY_SETAPPL_STATE_TICKER_NOTI_FACEBOOK_BOOL        VCONFKEY_SETAPPL_PREFIX"/ticker_noti/facebook"

#define VCONFKEY_SETAPPL_STATE_TICKER_NOTI_TWITTER_BOOL         VCONFKEY_SETAPPL_PREFIX"/ticker_noti/twitter"

#define VCONFKEY_SETAPPL_STATE_TICKER_NOTI_MESSAGES_BOOL        VCONFKEY_SETAPPL_PREFIX"/ticker_noti/messages"
#define VCONFKEY_SETAPPL_STATE_TICKER_NOTI_VMAIL_BOOL           VCONFKEY_SETAPPL_PREFIX"/ticker_noti/vmail"
#define VCONFKEY_SETAPPL_STATE_TICKER_NOTI_EMAIL_BOOL           VCONFKEY_SETAPPL_PREFIX"/ticker_noti/email"
#define VCONFKEY_SETAPPL_STATE_TICKER_NOTI_SNS_BOOL             VCONFKEY_SETAPPL_PREFIX"/ticker_noti/sns"
#define VCONFKEY_SETAPPL_STATE_TICKER_NOTI_FILE_TRAN_BOOL       VCONFKEY_SETAPPL_PREFIX"/ticker_noti/file_tran"

#define VCONFKEY_SETAPPL_STATE_DATA_ROAMING_BOOL                VCONFKEY_SETAPPL_PREFIX"/data_roaming"

#define VCONFKEY_SETAPPL_STATE_TRANSACTION_TRACKING_BOOL        VCONFKEY_SETAPPL_PREFIX"/transaction_tracking"
#define VCONFKEY_SETAPPL_STATE_EXPIRY_REMINDER_BOOL             VCONFKEY_SETAPPL_PREFIX"/expiry_reminder"
#define VCONFKEY_SETAPPL_ROAMING_NETWORK_INT                    VCONFKEY_SETAPPL_PREFIX"/roaming_network"

/* memory */
#define VCONFKEY_SETAPPL_DEFAULT_MEM_WAP_INT                    VCONFKEY_SETAPPL_PREFIX"/default_memory/wap"
#define VCONFKEY_SETAPPL_DEFAULT_MEM_BLUETOOTH_INT              VCONFKEY_SETAPPL_PREFIX"/default_memory/bluetooth"
#define VCONFKEY_SETAPPL_DEFAULT_MEM_CAMERA_INT                 VCONFKEY_SETAPPL_PREFIX"/default_memory/camera"
#define VCONFKEY_SETAPPL_DEFAULT_MEM_VOICE_RECORDER_INT         VCONFKEY_SETAPPL_PREFIX"/default_memory/voice_recorder"
#define VCONFKEY_SETAPPL_DEFAULT_MEM_FM_RADIO_INT               VCONFKEY_SETAPPL_PREFIX"/default_memory/fm_radio"
#define VCONFKEY_SETAPPL_DEFAULT_MEM_ALL_SHARE_INT              VCONFKEY_SETAPPL_PREFIX"/default_memory/all_share"
#define VCONFKEY_SETAPPL_DEFAULT_MEM_ADOBE_AIR_INT              VCONFKEY_SETAPPL_PREFIX"/default_memory/adobe_air"

/* TV out */
#define VCONFKEY_SETAPPL_TVOUT_AUTOFULL_SCREEN_BOOL             VCONFKEY_SETAPPL_PREFIX"/tvout/autofull_screen"
#define VCONFKEY_SETAPPL_TVOUT_TVSYSTEM_INT                     VCONFKEY_SETAPPL_PREFIX"/tvout/tvsystem"
#define VCONFKEY_SETAPPL_TVOUT_RESOLUTION_INT                   VCONFKEY_SETAPPL_PREFIX"/tvout/resolution"
#define VCONFKEY_SETAPPL_TVOUT_SCREENSIZE_INT                   VCONFKEY_SETAPPL_PREFIX"/tvout/screensize"
#define VCONFKEY_SETAPPL_TVOUT_ROTATION_INT                     VCONFKEY_SETAPPL_PREFIX"/tvout/rotation"

/**
 * @brief mdm
 * @maintainer hyejin0906.kim
 */
#define VCONFKEY_SETAPPL_MDM_PW_POLICY_APPLIED_BOOL 		    VCONFKEY_SETAPPL_PREFIX"/mdm_pw_policy_applied"

/* setting - on,off status */
enum {
	SETTING_ON_OFF_BTN_OFF = 0,
	SETTING_ON_OFF_BTN_ON,
	SETTING_ON_OFF_BTN_MAX
};

/* profile - call alert type */
enum {
	SETTING_CALL_ALERT_TYPE_MELODY = 0,
	SETTING_CALL_ALERT_TYPE_RAISING_MELODY,
	SETTING_CALL_ALERT_TYPE_VIB,
	SETTING_CALL_ALERT_TYPE_VIB_THEN_MELODY,
	SETTING_CALL_ALERT_TYPE_VIB_AND_MELODY,
	SETTING_CALL_ALERT_TYPE_VIB_AND_RAISING_MELODY,
	SETTING_CALL_ALERT_TYPE_MUTE,
	SETTING_CALL_ALERT_TYPE_MAX
};

/* profile - call alert vib type */
enum {
	SETTING_CALL_ALERT_VIB_TYPE1 = 0,
	SETTING_CALL_ALERT_VIB_TYPE2,
	SETTING_CALL_ALERT_VIB_TYPE3,
	SETTING_CALL_ALERT_VIB_TYPE4,
	SETTING_CALL_ALERT_VIB_TYPE5,
	SETTING_CALL_ALERT_VIB_TYPE6,
	SETTING_CALL_ALERT_VIB_TYPE7,
	SETTING_CALL_ALERT_VIB_TYPE8,
	SETTING_CALL_ALERT_VIB_TYPE9,
	SETTING_CALL_ALERT_VIB_TYPE10,
	SETTING_CALL_ALERT_VIB_MAX
};

/* profile - msg alert type */
enum {
	SETTING_MSG_ALERT_TYPE_MELODY = 0,
	SETTING_MSG_ALERT_TYPE_VIB,
	SETTING_MSG_ALERT_TYPE_RAISING_MELODY,
	SETTING_MSG_ALERT_TYPE_VOICE,
	SETTING_MSG_ALERT_TYPE_VIB_THEN_MELODY,
	SETTING_MSG_ALERT_TYPE_VIB_AND_MELODY,
	SETTING_MSG_ALERT_TYPE_VIB_AND_RAISING_MELODY,
	SETTING_MSG_ALERT_TYPE_MUTE,
	SETTING_MSG_ALERT_TYPE_MAX
};

/* profile - msg alert vib type */
enum {
	SETTING_MSG_ALERT_VIB_TYPE1 = 0,
	SETTING_MSG_ALERT_VIB_TYPE2,
	SETTING_MSG_ALERT_VIB_TYPE3,
	SETTING_MSG_ALERT_VIB_TYPE4,
	SETTING_MSG_ALERT_VIB_TYPE5,
	SETTING_MSG_ALERT_VIB_MAX
};

/* profile - system touch sound */
enum {
	SETTING_SYS_TOUCH_SOUND_XYLOPHONE = 0,
	SETTING_SYS_TOUCH_SOUND_BEEP,
	SETTING_SYS_TOUCH_SOUND_GLOSSY,
	SETTING_SYS_TOUCH_SOUND_MUTE,
	SETTING_SYS_TOUCH_SOUND_MAX
};

/* network - select network */
enum {
	SETTING_SELECT_NETWORK_AUTOMATIC = 0,
	SETTING_SELECT_NETWORK_MANUAL,
	SETTING_SELECT_NETWORK_MAX
};

/* network - network mode */
enum {
	SETTING_NETWORK_MODE_AUTOMATIC = 0,
	SETTING_NETWORK_MODE_GSM_900_1800,
	SETTING_NETWORK_MODE_GSM_850_1900,
	SETTING_NETWORK_MODE_UTMS,
	SETTING_NETWORK_MODE_MAX
};

/* connectivity - tv out - tv system */
enum {
	SETTING_TVOUT_TV_SYSTEM_NTSC = 0,
	SETTING_TVOUT_TV_SYSTEM_PAL,
	SETTING_TVOUT_TV_SYSTEM_MAX
};

/* connectivity - tv out - screen size */
enum {
	SETTING_TVOUT_SCREEN_SIZE_NORMAL = 0,
	SETTING_TVOUT_SCREEN_SIZE_WIDE,
	SETTING_TVOUT_SCREEN_SIZE_MAX
};

/* display - font size */
enum {
	SETTING_FONT_SIZE_SMALL = 0,
	SETTING_FONT_SIZE_MIDDLE,
	SETTING_FONT_SIZE_LARGE,
	SETTING_FONT_SIZE_MAX
};

/* display - brightness */
enum {
	SETTING_BRIGHTNESS_LEVEL1 = 1,
	SETTING_BRIGHTNESS_LEVEL2,
	SETTING_BRIGHTNESS_LEVEL3,
	SETTING_BRIGHTNESS_LEVEL4,
	SETTING_BRIGHTNESS_LEVEL5,
	SETTING_BRIGHTNESS_LEVEL6,
	SETTING_BRIGHTNESS_LEVEL7,
	SETTING_BRIGHTNESS_LEVEL8,
	SETTING_BRIGHTNESS_LEVEL9,
	SETTING_BRIGHTNESS_LEVEL10
};

/* display - backlight time */
enum {
	SETTING_BACKLIGHT_TIME_8SEC = 8,
	SETTING_BACKLIGHT_TIME_15SEC = 15,
	SETTING_BACKLIGHT_TIME_30SEC = 30,
	SETTING_BACKLIGHT_TIME_1MIN = 60,
	SETTING_BACKLIGHT_TIME_3MIN = 180,
	SETTING_BACKLIGHT_TIME_10MIN = 600,
	SETTING_BACKLIGHT_TIME_MAX
};

/* time - time format */
enum {
	SETTING_TIME_FORMAT_12HOUR = 0,
	SETTING_TIME_FORMAT_24HOUR,
	SETTING_TIME_FORMAT_MAX
};

/* time - date format */
enum {
	SETTING_DATE_FORMAT_DD_MM_YYYY = 0,
	SETTING_DATE_FORMAT_MM_DD_YYYY,
	SETTING_DATE_FORMAT_YYYY_MM_DD,
	SETTING_DATE_FORMAT_YYYY_DD_MM,
	SETTING_DATE_FORMAT_MAX
};

/* time - week of day format */
enum {
	SETTING_WEEKOFDAY_FORMAT_SUNDAY = 0,
	SETTING_WEEKOFDAY_FORMAT_MONDAY,
	SETTING_WEEKOFDAY_FORMAT_TUESDAY,
	SETTING_WEEKOFDAY_FORMAT_WEDNESDAY,
	SETTING_WEEKOFDAY_FORMAT_THURSDAY,
	SETTING_WEEKOFDAY_FORMAT_FRIDAY,
	SETTING_WEEKOFDAY_FORMAT_SATURDAY,
	SETTING_WEEKOFDAY_FORMAT_MAX
};

/* phone - lnaguage */
enum {
	SETTING_LANG_AUTOMATIC = 0,
	SETTING_LANG_KOREA = 1,
	SETTING_LANG_ENGLISH,
	SETTING_LANG_CHINA,
	SETTING_LANG_CANTONESE,
	SETTING_LANG_TAIWAN,
	SETTING_LANG_GERMAN,
	SETTING_LANG_DUTCH,
	SETTING_LANG_SPAINISH,
	SETTING_LANG_PORTUGUESE,
	SETTING_LANG_GREEK,
	SETTING_LANG_ITALIAN,
	SETTING_LANG_FRENCH,
	SETTING_LANG_TURKISH,
	SETTING_LANG_JAPAN,
	SETTING_LANG_RUSSIAN,
	SETTING_LANG_MAX
};

/* phone - vibration feedback */
enum {
	SETTING_VIB_FEEDBACK_LEVEL0 = 0,
	SETTING_VIB_FEEDBACK_LEVEL1,
	SETTING_VIB_FEEDBACK_LEVEL2,
	SETTING_VIB_FEEDBACK_LEVEL3,
	SETTING_VIB_FEEDBACK_LEVEL4,
	SETTING_VIB_FEEDBACK_LEVEL5
};

/* memory - default memory */
enum {
	SETTING_DEF_MEMORY_PHONE = 0,
	SETTING_DEF_MEMORY_MMC,
	SETTING_DEF_MEMORY_MAX
};

/* phone - license setting */
enum {
	SETTING_ROAM_NET_AUTO_DOWNLOAD = 0,
	SETTING_ROAM_NET_MANUAL,
	SETTING_ROAM_NET_ALWAYS_REJECT,
	SETTING_ROAM_NET_MAX
};

/* Music player */
/**
 * @brief Maintainer : hm2013.kim@samsung.com
 */
#define VCONFKEY_SETAPPL_MUSIC_MENU_VAL_INT VCONFKEY_SETAPPL_PREFIX"/music-player/menu"
enum {
	SETTING_MUSIC_MENU_ALBUM = 0x0001,
	SETTING_MUSIC_MENU_ARTIST = 0x0002,
	SETTING_MUSIC_MENU_GENRE = 0x0004,
	SETTING_MUSIC_MENU_COMPOSER = 0x0008,
	SETTING_MUSIC_MENU_YEAR = 0x0010,
	SETTING_MUSIC_MENU_FOLDER = 0x0020
};

#define VCONFKEY_SETAPPL_BATTERY_PERCENTAGE_BOOL                VCONFKEY_SETAPPL_PREFIX"/battery_percentage"

/* Accessibility setting */
#define VCONFKEY_SETAPPL_ACCESSIBILITY_ACCESSIBILITY            VCONFKEY_SETAPPL_PREFIX"/accessibility/accessibility"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_HIGH_CONTRAST            VCONFKEY_SETAPPL_PREFIX"/accessibility/high_contrast"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_SCREEN_ZOOM              VCONFKEY_SETAPPL_PREFIX"/accessibility/screen_zoom"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_FONT_SIZE                VCONFKEY_SETAPPL_PREFIX"/accessibility/font_size"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_FONT_STYLE               VCONFKEY_SETAPPL_PREFIX"/accessibility/font_style"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_TORCH_LIGHT              VCONFKEY_SETAPPL_PREFIX"/accessibility/torch_light"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_MONO_AUDIO               VCONFKEY_SETAPPL_PREFIX"/accessibility/mono_audio"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_ACCEPT_CALL              VCONFKEY_SETAPPL_PREFIX"/accessibility/accept_call"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_ENABLE_AUTO_ANSWER       VCONFKEY_SETAPPL_PREFIX"/accessibility/enable_auto_answer"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_AUTO_ANSWER              VCONFKEY_SETAPPL_PREFIX"/accessibility/auto_answer"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_POWERKEY_END_CALLS       VCONFKEY_SETAPPL_PREFIX"/accessibility/powerkey_end_calls"
#define VCONFKEY_SETAPPL_ACCESSIBILITY_POWER_KEY_HOLD           VCONFKEY_SETAPPL_PREFIX"/accessibility/power_key_hold"

/* Motion setting */
#define VCONFKEY_SETAPPL_MOTION_ACTIVATION                      VCONFKEY_SETAPPL_PREFIX"/motion_active"
#define VCONFKEY_SETAPPL_USE_TILT                               VCONFKEY_SETAPPL_PREFIX"/use_tilt"
#define VCONFKEY_SETAPPL_TILT_SENSITIVITY                       VCONFKEY_SETAPPL_PREFIX"/tilt_sensitivity"

#define VCONFKEY_SETAPPL_USE_PANNING                            VCONFKEY_SETAPPL_PREFIX"/use_panning"
#define VCONFKEY_SETAPPL_PANNING_SENSITIVITY                    VCONFKEY_SETAPPL_PREFIX"/panning_sensitivity"

#define VCONFKEY_SETAPPL_USE_DOUBLE_TAP                         VCONFKEY_SETAPPL_PREFIX"/use_double_tap"
#define VCONFKEY_SETAPPL_USE_TURN_OVER                          VCONFKEY_SETAPPL_PREFIX"/use_turn_over"

#define VCONFKEY_SETAPPL_USE_PICK_UP                            VCONFKEY_SETAPPL_PREFIX"/use_pick_up"
#define VCONFKEY_SETAPPL_USE_SHAKE                              VCONFKEY_SETAPPL_PREFIX"/use_shake"

#define VCONFKEY_SETAPPL_APP_MOTION_INTERNET                    VCONFKEY_SETAPPL_PREFIX"/motion/app/internet"
#define VCONFKEY_SETAPPL_APP_MOTION_GALLERY                     VCONFKEY_SETAPPL_PREFIX"/motion/app/gallery"

#define VCONFKEY_SETAPPL_PWRSV_SYSMODE_STATUS                   VCONFKEY_SETAPPL_PREFIX"/pwrsv/system_mode/status"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_STATUS                  VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/status"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_WIFI                    VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/wifi"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_BT                      VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/bt"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_GPS                     VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/gps"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_DATASYNC                VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/data_sync"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_HOTSPOT                 VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/hotspot"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_BRT_STATUS              VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/brt/status"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_BRT_AUTO_STATUS         VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/brt/auto/status"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_BRT_VALUE               VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/brt/value"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_BLTIME                  VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/backlight/time"


/**
 * @brief Maintainer : kairong78.yin@samsung.com
 */
/* Motions */
#define VCONFKEY_SETAPPL_PALM_SWIP_CAPTURE                      VCONFKEY_SETAPPL_PREFIX"/motion/palm_swipe_capture"
#define VCONFKEY_SETAPPL_PALM_TOUCH_MUTE                        VCONFKEY_SETAPPL_PREFIX"/motion/palm_touch_mute"
#define VCONFKEY_SETAPPL_USE_SHAKE                              VCONFKEY_SETAPPL_PREFIX"/use_shake"

/* powersaving */
#define VCONFKEY_SETAPPL_PWRSV_SYSMODE_STATUS_REMINDER          VCONFKEY_SETAPPL_PREFIX"/pwrsv/system_mode/reminder"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_AT                      VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/at"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_CPU                     VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/cpu"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_DISPLAY                 VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/display"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_BG_COLOR                VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/bg_color"
#define VCONFKEY_SETAPPL_PWRSV_CUSTMODE_SCREEN_VIB              VCONFKEY_SETAPPL_PREFIX"/pwrsv/custom_mode/screen_vib"


/* setting ticker noti requested by mj2004.park */
#define VCONFKEY_TICKER_NOTI_DISPLAY_CONTENT_MESSASGES          VCONFKEY_SETAPPL_PREFIX"/ticker_noti/display_content/messages"
#define VCONFKEY_TICKER_NOTI_DISPLAY_CONTENT_VMAIL              VCONFKEY_SETAPPL_PREFIX"/ticker_noti/display_content/vmail"
#define VCONFKEY_TICKER_NOTI_DISPLAY_CONTENT_EMAIL              VCONFKEY_SETAPPL_PREFIX"/ticker_noti/display_content/email"
#define VCONFKEY_TICKER_NOTI_DISPLAY_CONTENT_SNS                VCONFKEY_SETAPPL_PREFIX"/ticker_noti/display_content/sns"
#define VCONFKEY_TICKER_NOTI_DISPLAY_CONTENT_FILE_TRANSER       VCONFKEY_SETAPPL_PREFIX"/ticker_noti/display_content/file_tran"
#define VCONFKEY_TICKER_NOTI_DISPLAY_CONTENT_IM                 VCONFKEY_SETAPPL_PREFIX"/ticker_noti/display_content/im"
#define VCONFKEY_TICKER_NOTI_DISPLAY_CONTENT_TWITTER            VCONFKEY_SETAPPL_PREFIX"/ticker_noti/display_content/twitter"
#define VCONFKEY_TICKER_NOTI_DISPLAY_CONTENT_FACEBOOK           VCONFKEY_SETAPPL_PREFIX"/ticker_noti/display_content/facebook"


/**
 * @}
 */

/* ========================== For CISS UI============================= */
/**
 * @defgroup vconf_key_CISS CISS Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_CISS
 * @{
 * @brief Maintainer : js49.lee@samsung.com
 */
#define VCONFKEY_CISSAPPL_PREFIX  "db/ciss/"

#define VCONFKEY_CISSAPPL_SHOW_MY_NUMBER_INT             VCONFKEY_CISSAPPL_PREFIX"/show_my_number"
#define VCONFKEY_CISSAPPL_AUTO_REJECT_BOOL               VCONFKEY_CISSAPPL_PREFIX"/auto_reject"
#define VCONFKEY_CISSAPPL_AUTO_REJECT_UNKNOWN_BOOL       VCONFKEY_CISSAPPL_PREFIX"/auto_reject_unknown"
#define VCONFKEY_CISSAPPL_PREFIX_DIAL_BOOL               VCONFKEY_CISSAPPL_PREFIX"/prefix_dial"
#define VCONFKEY_CISSAPPL_PREFIX_DIAL_INT                VCONFKEY_CISSAPPL_PREFIX"/prefix_dial_cnt"
#define VCONFKEY_CISSAPPL_PREFIX_DIAL_NUM1_STR           VCONFKEY_CISSAPPL_PREFIX"/prefix_dial_num1"
#define VCONFKEY_CISSAPPL_PREFIX_DIAL_NUM2_STR           VCONFKEY_CISSAPPL_PREFIX"/prefix_dial_num2"
#define VCONFKEY_CISSAPPL_PREFIX_DIAL_NUM3_STR           VCONFKEY_CISSAPPL_PREFIX"/prefix_dial_num3"
#define VCONFKEY_CISSAPPL_PREFIX_DIAL_NUM4_STR           VCONFKEY_CISSAPPL_PREFIX"/prefix_dial_num4"
#define VCONFKEY_CISSAPPL_PREFIX_DIAL_NUM5_STR           VCONFKEY_CISSAPPL_PREFIX"/prefix_dial_num5"

#define VCONFKEY_CISSAPPL_REJECT_CALL_MSG_INT            VCONFKEY_CISSAPPL_PREFIX"/reject_call_message_cnt"
#define VCONFKEY_CISSAPPL_USER_CREATE_MSG1_STR           VCONFKEY_CISSAPPL_PREFIX"/user_create_message1"
#define VCONFKEY_CISSAPPL_USER_CREATE_MSG2_STR           VCONFKEY_CISSAPPL_PREFIX"/user_create_message2"
#define VCONFKEY_CISSAPPL_USER_CREATE_MSG3_STR           VCONFKEY_CISSAPPL_PREFIX"/user_create_message3"
#define VCONFKEY_CISSAPPL_USER_CREATE_MSG4_STR           VCONFKEY_CISSAPPL_PREFIX"/user_create_message4"
#define VCONFKEY_CISSAPPL_USER_CREATE_MSG5_STR           VCONFKEY_CISSAPPL_PREFIX"/user_create_message5"
#define VCONFKEY_CISSAPPL_ANSWERING_MODE_INT             VCONFKEY_CISSAPPL_PREFIX"/answering_mode"
#define VCONFKEY_CISSAPPL_ANSWERING_MODE_TIME_INT        VCONFKEY_CISSAPPL_PREFIX"/answering_mode_time"
#define VCONFKEY_CISSAPPL_CALL_CONNECT_TONE_BOOL         VCONFKEY_CISSAPPL_PREFIX"/call_connect_tone"
#define VCONFKEY_CISSAPPL_MINUTE_MINDER_BOOL             VCONFKEY_CISSAPPL_PREFIX"/minute_minder"
#define VCONFKEY_CISSAPPL_CALL_END_TONE_BOOL             VCONFKEY_CISSAPPL_PREFIX"/call_end_tone"
#define VCONFKEY_CISSAPPL_ALERT_ON_CALL_INT              VCONFKEY_CISSAPPL_PREFIX"/alert_on_call"
#define VCONFKEY_CISSAPPL_VIDEO_IMAGE_PATH_STR           VCONFKEY_CISSAPPL_PREFIX"/video_image_path"
#define VCONFKEY_CISSAPPL_OWN_VIDEO_BOOL                 VCONFKEY_CISSAPPL_PREFIX"/own_video"



#define VCONFKEY_CISSAPPL_PREFIX_DIAL_VALUE_INT          VCONFKEY_CISSAPPL_PREFIX"/prefix_dial_value"


#define VCONFKEY_CISSAPPL_ANSWERING_KEY_BOOL             VCONFKEY_CISSAPPL_PREFIX"/call_answering_key"
#define VCONFKEY_CISSAPPL_POWER_KEY_ENDS_CALL_BOOL       VCONFKEY_CISSAPPL_PREFIX"/call_power_key_ends_call"
#define VCONFKEY_CISSAPPL_PROXIMITY_SENSOR_BOOL          VCONFKEY_CISSAPPL_PREFIX"/proximity_sensor"
/**
 * @}
 */

/* =========================== Call app =================================== */
/**
 * @defgroup vconf_key_CallApp Call Application Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_CallApp
 * @{
 * @brief Maintainer : sungjoon.won@samsung.com
 */
#define VCONFKEY_CALL_STATE "memory/call/state"
enum {
	VCONFKEY_CALL_OFF = 0x00,
	VCONFKEY_CALL_VOICE_CONNECTING,
	VCONFKEY_CALL_VOICE_ACTIVE,
	VCONFKEY_CALL_VIDEO_CONNECTING,
	VCONFKEY_CALL_VIDEO_ACTIVE,
	VCONFKEY_CALL_STATE_MAX
};

/**
 * @}
 */

/* =============================== Wifi ====================================== */
/**
 * @defgroup vconf_key_Wifi Wifi Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_Wifi
 * @{
 * @brief Maintainer : s.seo@samsung.com, dwmax.lee@samsung.com
 */
#define VCONFKEY_WIFI_STATE "memory/wifi/state"
enum {
	VCONFKEY_WIFI_OFF = 0x00,
	VCONFKEY_WIFI_UNCONNECTED,
	VCONFKEY_WIFI_CONNECTED,
	VCONFKEY_WIFI_TRANSFER,
	VCONFKEY_WIFI_STATE_MAX
};

#define VCONFKEY_WIFI_STRENGTH "memory/wifi/strength"
enum {
	VCONFKEY_WIFI_STRENGTH_MIN = 0,
	VCONFKEY_WIFI_STRENGTH_MAX = 4
};

#define VCONFKEY_WIFI_QS_EXIT "memory/wifi/wifi_qs_exit"
enum {
	VCONFKEY_WIFI_QS_CANCEL = 0x00,
	VCONFKEY_WIFI_QS_WIFI_CONNECTED,
	VCONFKEY_WIFI_QS_3G
};

#define VCONFKEY_WIFI_ENABLE_QS "db/wifi/enable_quick_start"
enum {
	VCONFKEY_WIFI_QS_DISABLE = 0x00,
	VCONFKEY_WIFI_QS_ENABLE = 0x01
};

/* Current connected ap's name : string
 * Added by Misun Kim <ms0123.kim@samsung.com>
 */
#define VCONFKEY_WIFI_CONNECTED_AP_NAME "memory/wifi/connected_ap_name"

/* Current state of wifi UG */
#define VCONFKEY_WIFI_UG_RUN_STATE "memory/wifi/ug_run_state"
enum {
	VCONFKEY_WIFI_UG_RUN_STATE_NULL = 0x00,
	VCONFKEY_WIFI_UG_RUN_STATE_ON_FOREGROUND,
	VCONFKEY_WIFI_UG_RUN_STATE_ON_BACKGROUND,
	VCONFKEY_WIFI_UG_RUN_STATE_OFF,
	VCONFKEY_WIFI_UG_RUN_STATE_MAX
};

/* 
 * Added by Sungsik Jang <sungsik.jang@samsung.com>
 */

#define VCONFKEY_WIFI_DIRECT_STATE    "memory/wifi_direct/state"

enum {
 VCONFKEY_WIFI_DIRECT_DEACTIVATED  = 0,
 VCONFKEY_WIFI_DIRECT_ACTIVATED,
 VCONFKEY_WIFI_DIRECT_DISCOVERING,
 VCONFKEY_WIFI_DIRECT_CONNECTED,
 VCONFKEY_WIFI_DIRECT_GROUP_OWNER
};

/* 
 * WIFI DIRECT DATA TRANSFER STATE VALUE FOR DISPLAYING INDICATOR ICON
 * Maintainer : dwmax.lee, taeksu.shin, sungsik.jang 
*/
#define VCONFKEY_WIFI_DIRECT_TRANSFER_STATE    "memory/wifi_direct/transfer_state"

enum {
 VCONFKEY_WIFI_DIRECT_TRANSFER_START = 0,
 VCONFKEY_WIFI_DIRECT_TRANSFER_FAIL,
 VCONFKEY_WIFI_DIRECT_TRANSFER_FINISH
};

/*
 * SLP BADA REQUIREMENT - Wi-Fi MAC address
 * Maintainer : s.seo
*/
#define VCONFKEY_WIFI_BSSID_ADDRESS   "db/wifi/bssid_address"

/**
 * @}
 */

/* ================================= BT =====================================*/
/**
 * @defgroup vconf_key_BT BT Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_BT
 * @{
 * @brief Maintainer : chanyeol.park@samsung.com
 */

/* Bluetooth Status : int (bit masking value) */
#define VCONFKEY_BT_STATUS "db/bluetooth/status"
enum {
	VCONFKEY_BT_STATUS_OFF = 0x0000,
	VCONFKEY_BT_STATUS_ON = 0x0001,
	VCONFKEY_BT_STATUS_BT_VISIBLE = 0x0002,
	VCONFKEY_BT_STATUS_TRANSFER = 0x0004
};

/* Bluetooth Connected Device : int (bit masking value) */
#define VCONFKEY_BT_DEVICE "memory/bluetooth/device"
enum {
	VCONFKEY_BT_DEVICE_NONE = 0x0000,
	VCONFKEY_BT_DEVICE_HEADSET_CONNECTED = 0x0004,
	VCONFKEY_BT_DEVICE_A2DP_HEADSET_CONNECTED = 0x0010,
	VCONFKEY_BT_DEVICE_SAP_CONNECTED = 0x0020,
	VCONFKEY_BT_DEVICE_PBAP_CONNECTED = 0x0040
};

/* Media sound path for BT */
enum {
	VCONFKEY_BT_PLAYER_SELECT_SPEAKER = 0x00,	/* Media Player Select Speaker */
	VCONFKEY_BT_PLAYER_SELECT_BLUETOOTH = 0x01,	/* Media Player Select Bluetooth */
	VCONFKEY_BT_APP_SELECT_SPEAKER = 0x02,	/* BT application Select Speaker */
	VCONFKEY_BT_APP_SELECT_BLUETOOTH = 0x04	/* BT application Select Bluetooth */
};

/* Bluetooth SCO Connection state : boolean */
#define VCONFKEY_BT_HEADSET_SCO "memory/bluetooth/btsco"
/* SCO connection state */
enum {
	VCONFKEY_BT_SCO_DISCONNECT = 0x00,	/* SCO Disconnected */
	VCONFKEY_BT_SCO_CONNECT = 0x01	/* SCO Connected */
};

/**
 * @}
 */

/* =========================== Alarm ================================*/
/**
 * @defgroup vconf_key_Alarm Alarm Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_Alarm
 * @{
 * @brief Maintainer : changyu.lu@samsung.com, x536.gong@samsung.com
 */
#define VCONFKEY_ALARM_STATE	"db/alarm/state"
/**
 * @}
 */

/* =========================== Music app ================================*/
/**
 * @defgroup vconf_key_MusicApp Music Application Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_MusicApp
 * @{
 * @brief Maintainer : hm2007.kim@samsung.com
 */
#define VCONFKEY_MUSIC_STATE "memory/music/state"
enum {
	VCONFKEY_MUSIC_OFF = 0x00,
	VCONFKEY_MUSIC_PLAY,
	VCONFKEY_MUSIC_PAUSE,
	VCONFKEY_MUSIC_STOP,
	VCONFKEY_MUSIC_STATE_MAX
};

#define VCONFKEY_MUSIC_PROCESS_STATE "memory/music/process_state"
enum {
	VCONFKEY_MUSIC_PROCESS_OFF = 0x00,
	VCONFKEY_MUSIC_PROCESS_FOREGROUND,
	VCONFKEY_MUSIC_PROCESS_BACKGROUND,
	VCONFKEY_MUSIC_PROCESS_STATE_MAX
};

/**
 * @}
 */

/* ========================== Radio app ===============================*/
/**
 * @defgroup vconf_key_RadioApp Radio Application Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_RadioApp
 * @{
 * @brief Maintainer : hw4444.kim@samsung.com
 */
#define VCONFKEY_RADIO_STATE "memory/radio/state"
enum {
	VCONFKEY_RADIO_OFF = 0x00,
	VCONFKEY_RADIO_PLAY,
	VCONFKEY_RADIO_STOP,
	VCONFKEY_RADIO_STATE_MAX
};

/**
 * @}
 */

/* ========================== Sync ===============================*/
/**
 * @defgroup vconf_key_Sync Sync Application Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_Sync
 * @{
 * @brief Maintainer : sw6508@samsung.com, jinmin21.kim@samsung.com
 */
#define VCONFKEY_SYNC_STATE "db/sync/state"
/**
 * @}
 */

/* ========================== Data Router Keys & Values ============================ */
/**
 * @defgroup vconf_key_DataRouter Data Router Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_DataRouter
 * @{
 * @brief Maintainer : injun.yang@samsung.com
 */
#define VCONF_DATAROUTER_PREFIX "memory/data_router"

/**
 * <!-- reg-control keynum=0, value=int -->
 * @brief data router connection method
 */
#define VCONFKEY_DR_CONNECTION_METHOD_INT	VCONF_DATAROUTER_PREFIX"/conn_method"
enum {
	VCONFKEY_DR_NONE = 0,
	VCONFKEY_DR_USB,
	VCONFKEY_DR_BLUETOOTH,
	VCONFKEY_DR_WIFI
};


/* FOR CHECKING AUTH STATUS UNDER KIES CONNECTION / REQUESTED BY sunbong.ha / 2011-07-26 */
#define VCONFKEY_DR_AUTH_STATUS_CHECK_INT	VCONF_DATAROUTER_PREFIX"/auth_status"
/**
 * @}
 */

/* ========================== Dnet ===============================*/
/**
 * @defgroup vconf_key_dnet Data Network Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_dnet
 * @{
 * @brief Maintainer : donghoo.park@samsung.com, s.seo@samsung.com
 */
#define VCONFKEY_3G_ENABLE "db/setting/3gEnabled"

#define VCONFKEY_DORMANT_SET "db/dnet/DormantSupport"

#define VCONFKEY_NETWORK_STATUS "memory/dnet/status"
enum {
	VCONFKEY_NETWORK_OFF = 0,
	VCONFKEY_NETWORK_CELLULAR,
	VCONFKEY_NETWORK_WIFI
};

#define VCONFKEY_NETWORK_CONFIGURATION_CHANGE_IND "memory/dnet/network_config"
#define VCONFKEY_NETWORK_IP "memory/dnet/ip"
#define VCONFKEY_NETWORK_PROXY "memory/dnet/proxy"

#define VCONFKEY_NETWORK_WIFI_STATE "memory/dnet/wifi"
enum {
	VCONFKEY_NETWORK_WIFI_OFF,
	VCONFKEY_NETWORK_WIFI_NOT_CONNECTED,
	VCONFKEY_NETWORK_WIFI_CONNECTED
};

#define VCONFKEY_NETWORK_CELLULAR_STATE "memory/dnet/cellular"
enum {
	VCONFKEY_NETWORK_CELLULAR_ON,
	VCONFKEY_NETWORK_CELLULAR_3G_OPTION_OFF,
	VCONFKEY_NETWORK_CELLULAR_ROAMING_OFF,
	VCONFKEY_NETWORK_CELLULAR_FLIGHT_MODE,
	VCONFKEY_NETWORK_CELLULAR_NO_SERVICE
};

#define VCONFKEY_DNET_STATE "memory/dnet/state"
enum {
	VCONFKEY_DNET_OFF = 0x00,
	VCONFKEY_DNET_NORMAL_CONNECTED,
	VCONFKEY_DNET_SECURE_CONNECTED,
	VCONFKEY_DNET_TRANSFER,
	VCONFKEY_DNET_STATE_MAX
};

#define VCONFKEY_NETWORK_CELLULAR_PKT_TOTAL_RCV  "db/dnet/statistics/cellular/totalrcv"
#define VCONFKEY_NETWORK_CELLULAR_PKT_TOTAL_SNT  "db/dnet/statistics/cellular/totalsnt"
#define VCONFKEY_NETWORK_CELLULAR_PKT_LAST_RCV  "db/dnet/statistics/cellular/lastrcv"
#define VCONFKEY_NETWORK_CELLULAR_PKT_LAST_SNT  "db/dnet/statistics/cellular/lastsnt"
#define VCONFKEY_NETWORK_WIFI_PKT_TOTAL_RCV  "db/dnet/statistics/wifi/totalrcv"
#define VCONFKEY_NETWORK_WIFI_PKT_TOTAL_SNT  "db/dnet/statistics/wifi/totalsnt"
#define VCONFKEY_NETWORK_WIFI_PKT_LAST_RCV  "db/dnet/statistics/wifi/lastrcv"
#define VCONFKEY_NETWORK_WIFI_PKT_LAST_SNT  "db/dnet/statistics/wifi/lastsnt"

/**
 * @}
 */

/* ========================== GPS ===============================*/
/**
 * @defgroup vconf_key_GPS GPS Application Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_GPS
 * @{
 * @brief Maintainer : daejins.kim@samsung.com
 */
#define VCONFKEY_GPS_STATE "memory/gps/state"
enum {
	VCONFKEY_GPS_OFF = 0x00,
	VCONFKEY_GPS_SEARCHING,
	VCONFKEY_GPS_CONNECTED,
	VCONFKEY_GPS_STATE_MAX
};
/* setting location on/off value */
#define VCONFKEY_LOCATION_ENABLED "db/location/setting/GpsEnabled"


/* =========================== IDLE lock =======================================*/
/**
 * @defgroup vconf_key_idleLock idleLock Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_idleLock
 * @{
 * @brief Maintainer : wonil22.choi@samsung.com hyoyoung.chang@samsung.com angelkim@samsung.com
 */

#define VCONFKEY_IDLE_LOCK_STATE "memory/idle_lock/state"
enum {
	VCONFKEY_IDLE_UNLOCK = 0x00,
	VCONFKEY_IDLE_LOCK
};

#define VCONFKEY_IDLE_LOCK_BGSET "db/idle_lock/bgset"

/**
 * @}
 */

/* =========================== pwlock =======================================*/
/**
 * @defgroup vconf_key_pwlock Lock application for password verification: phone, pin, sum, network, etc.
 * @ingroup vconf_key
 * @addtogroup vconf_key_pwlock
 * @{
 * @brief Maintainer : seungtaek.chung@samsung.com miju52.lee@samsung.com
 *        Used module : pwlock
 *
 */

#define VCONFKEY_PWLOCK_STATE "memory/pwlock/state"
enum {
	VCONFKEY_PWLOCK_BOOTING_UNLOCK = 0x00,
	VCONFKEY_PWLOCK_BOOTING_LOCK,
	VCONFKEY_PWLOCK_RUNNING_UNLOCK,
	VCONFKEY_PWLOCK_RUNNING_LOCK
};
/**
 * @}
 */

/* =========================== mobile hotspot =======================================*/
/**
 * @defgroup vconf_key_mobile_hotspot Mobile hotspot's vconf keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_mobile_hotspot
 * @{
 * @brief Maintainer : bh.shim@samsung.com, sy39.ju@samsung.com, injun.yang@samsung.com
 *        Used module : wifi-efl-ug, wifi-quick-app, setting, ug-kies-via-wifi, usb-setting-app, data-router, libmtp-0
 *
 */
#define VCONFKEY_MOBILE_HOTSPOT_MODE "memory/mobile_hotspot/mode"
enum {
	VCONFKEY_MOBILE_HOTSPOT_MODE_NONE = 0x00,
	VCONFKEY_MOBILE_HOTSPOT_MODE_WIFI = 0x01,
	VCONFKEY_MOBILE_HOTSPOT_MODE_USB = 0x02,
	VCONFKEY_MOBILE_HOTSPOT_MODE_BT = 0x04
};

#define VCONFKEY_MOBILE_HOTSPOT_WIFI_KEY "db/mobile_hotspot/wifi_key"
/* This vconf key's value means the number of connected device to hotspot */
#define VCONFKEY_MOBILE_HOTSPOT_CONNECTED_DEVICE "memory/mobile_hotspot/connected_device"

#define VCONFKEY_MOBILE_HOTSPOT_SECURITY "db/mobile_hotspot/security"
enum {
 VCONFKEY_MOBILE_AP_SECURITY_OFF = 0x00,
 VCONFKEY_MOBILE_AP_SECURITY_ON
};
/**
 * @}
 */

/* =========================== CAMERA apps =======================================*/
/**
 * @defgroup vconf_key_CameraApps camera Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_CameraApps
 * @{
 * @brief Maintainer :  hyunil46.park@samsung.com
 */

#define VCONFKEY_CAMERA_STATE "memory/camera/state"

enum {
	VCONFKEY_CAMERA_OFF = 0x00,
	VCONFKEY_CAMERA_ON,
	VCONFKEY_CAMERA_PREVIEW,
	VCONFKEY_CAMERA_PREVIEW_LOCK,
	VCONFKEY_CAMERA_CAPTURING,
	VCONFKEY_CAMERA_RECORDING,
	VCONFKEY_CAMERA_RECORDING_LOCK,
	VCONFKEY_CAMERA_REVIEW,
	VCONFKEY_CAMERA_STATE_MAX
};

/**
 * @}
 */

/* =========================== VoiceRecorder app =======================================*/
/**
 * @defgroup vconf_key_VoicerecorderApp Voice recorder app keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_VoicerecorderApp
 * @{
 * @brief Maintainer : quddls.oh@samsung.com
 */
#define VCONFKEY_VOICERECORDER_STATE "memory/voicerecorder/state"
enum {
	VCONFKEY_VOICERECORDER_OFF = 0x00,
	VCONFKEY_VOICERECORDER_READY,
	VCONFKEY_VOICERECORDER_RECORDING,
	VCONFKEY_VOICERECORDER_PAUSED,
	VCONFKEY_VOICERECORDER_STATE_MAX
};
/**
 * @}
 */

/* ========================== USB setting ====================================== */
/**
 * @defgroup vconf_key_usb_setting
 * @ingroup vconf_key
 * @addtogroup vconf_key_usb_setting
 * @{
 * @brief Maintainer : ty317.kim
 */
#define VCONFKEY_USB_STORAGE_STATUS "memory/usb/mass_storage_status"
enum {
	VCONFKEY_USB_STORAGE_STATUS_OFF = 0x00,
	VCONFKEY_USB_STORAGE_STATUS_UMS_ON,
	VCONFKEY_USB_STORAGE_STATUS_UMS_MMC_ON
};
/**
 * @}
 */

/* ========================== System Keys & Values ============================ */
/* Maintainer :  */
/**
 * @defgroup vconf_key_system
 * @ingroup vconf_key
 * @addtogroup vconf_key_system
 * @{
 * @brief Maintainer : Jaeho Lee <jaeho81.lee@samsung.com>
 */
#define VCONFKEY_SYSTEM_TIMECHANGE "db/system/timechange"
/**
 * @}
 */

/* ========================== For Myfiles ============================= */
/**
 * @defgroup vconf_key_myfile myfiles application Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_myfile
 * @{
 * @brief Maintainer : Aram Kim <aramie.kim>
 */
#define VCONFKEY_MYFILE_LIST_BY "db/myfile/list_by"
/**
 * @}
 */

/* ============================ NFC ============================*/
/**
 * @defgroup vconf_key_NFC 
 * @ingroup vconf_key
 * @addtogroup vconf_key_NFC
 * @{
 * @brief Maintainer : wonkyu.kwon@samsung.com, sc.sohn@samsung.com
 */
#define  VCONFKEY_NFC_STATE "db/nfc/enable"  /* status of NFC On/Off */
enum
{
    VCONFKEY_NFC_STATE_OFF = 0x00,
    VCONFKEY_NFC_STATE_ON,
    VCONFKEY_NFC_STATE_MAX
};

/* NFC Feature On/Off status used by setting & app using share via*/
#define  VCONFKEY_NFC_FEATURE "db/nfc/feature"
enum
{
    VCONFKEY_NFC_FEATURE_OFF = 0x00,
    VCONFKEY_NFC_FEATURE_ON,
    VCONFKEY_NFC_FEATURE_MAX
};

/**
 * @}
 */

/* ========================== Call ============================= */
/**
 * @defgroup vconf_key_call call application Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_call
 * @{
 * @brief Maintainer : Sungjoon won <sungjoon.won@samsung.com>, js49.lee <jsj49.lee@samsung.com>
 */
#define VCONFKEY_CALL_VOLUME_LEVEL "db/call/vol_level"
/**
 * @}
 */

/* ========================== FLASH PLAYER ============================= */
/**
 * @defgroup vconf_key_call call application Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_call
 * @{
 * @brief Maintainer : Jeongsu Kim <jst.kim@samsung.com>
 */
#define VCONFKEY_FLASHPLAYER_FULLSCREEN "memory/flashplayer/fullscreen"
enum {
 VCONFKEY_FLASHPLAYER_FULLSCREEN_OFF = 0x00,
 VCONFKEY_FLASHPLAYER_FULLSCREEN_ON
};

/**
 * @}
 */

/* ========================== FACTORY ============================= */
/**
 * @defgroup vconf_key_factory
 * @ingroup vconf_key
 * @addtogroup vconf_key_factory
 * @{
 * @brief Maintainer : Jisung Ahn <jcastle.ahn@samsung.com>
 */
#define VCONFKEY_FACTORY_PREFIX "memory/factory"

/* when call connected at factory mode this flag set, write:call read:fta */
#define VCONFKEY_FACTORY_CALL_CONNECT_STATE VCONFKEY_FACTORY_PREFIX"/call_connected"
enum
{
 VCONFKEY_FACTORY_CALL_DISCONNECTED = 0x00,
 VCONFKEY_FACTORY_CALL_CONNECTED
};


/**
 * @}
 */
/* ============================ Debug Level ============================*/
/**
 * @defgroup vconf_key_DebugLevel Debug Level Keys
 * @ingroup vconf_key
 * @addtogroup vconf_key_DebugLevel
 * @{
 * @brief Maintainer : inho48.oh@samsung.com
 */
#define VCONFKEY_DEBUG_LEVEL     "db/debug/level"
enum {
 VCONFKEY_DEBUG_LEVEL_LOW = 0,
 VCONFKEY_DEBUG_LEVEL_MIDDLE,
 VCONFKEY_DEBUG_LEVEL_HIGH
};

/**
 * @}
 */
/* ============================ Accounts ============================*/
/**
 * @defgroup vconf_key_accounts
 * @ingroup vconf_key
 * @addtogroup vconf_key_accounts
 * @{
 * @brief Maintainer : wy1115.lee@samsung.com
 */
#define VCONFKEY_ACCOUNT_SYNC_ALL_STATUS_INT     "db/account/sync_all"
#define VCONFKEY_ACCOUNT_AUTO_SYNC_STATUS_INT    "db/account/auto_sync"

/**
 * @}
 */

#endif				/* __VCONF_KEYS_H__ */

