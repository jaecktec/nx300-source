/*
 *  devman
 *
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: DongGi Jang <dg0402.jang@samsung.com>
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


#ifndef __DEVMAN_H__
#define __DEVMAN_H__

#ifndef DEPRECATED
#define DEPRECATED __attribute__((deprecated))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** 
 * @file        devman.h
 * @ingroup     DEVICE_MANAGER
 * @brief       This file contains the API for the status of devices
 * @author      SLP2.0
 * @date        2010-01-24
 * @version     0.1
 */

/**
 * @defgroup DEVICE_MANAGER		Device Manager
 * @ingroup SYSTEM_FRAMEWORK
 * @brief Device Manager library
 *
 * Device manager provides APIs to control devices or to get the status of devices.
 * <br> Use devman.pc and include devman.h and devman_haptic.h files
 *
 * @addtogroup DEVICE_MANAGER
 * @{
 */

/**
 * @par Description:
 * 	device type enum
 */
	typedef enum devtype_list {
		DEVTYPE_POWERSUPPLY,		/**< battery, PMIC, etc about power */
		DEVTYPE_DISPLAY0,		/**< main screen */
		DEVTYPE_DISPLAY1,		/**< sub screen */
		DEVTYPE_HAPTIC,			/**< motor */
		DEVTYPE_LED,			/**< LED */
		DEVTYPE_JACK,			/**< jack - Micro USB, 3.5 pi jack etc */
		DEVTYPE_TOUCHSCREEN,		/**< main touch screen */
		DEVTYPE_TOUCHKEY,		/**< touchkey */
		DEVTYPE_GPS,
		DEVTYPE_UART,
		DEVTYPE_MMC,			/**< MMC card(Micro SD) */
		DEVTYPE_EFFECT_HAPTIC,		/**< extended touchsense */
		DEVTYPE_POWER,
		DEVTYPE_BLINKINGLED,	/**< blinking led for notice by ktk */
		DEVTYPE_BOOT,			/**< boot by ktk */
		DEVTYPE_DP,				/**< dp by ktk */
		DEVTYPE_RTC,			/**< rtc by ktk */
		DEVTYPE_KEYMASK,		/**< key by ktk */
		DEVTYPE_LCD_PANEL,		/**< lcd by jyh */
		
		DEVTYPE_MAX
	} devtype_t;

/**
 * @par Description:
 * 	DEVTYPE_POWER property for generic APIs
 */
	enum {
		POWER_PROP_STATE,
		POWER_PROP_WAKEUP_COUNT,
	};

/** 
 * @par Description:
 * 	DEVTYPE_POWERSUPPLY property for generic APIs
 */
	enum {
		/**< Battery is full-charged.*/
		POWER_SUPPLY_PROP_CHARGE_FULL,
		/**< Battery is being charged now */
		POWER_SUPPLY_PROP_CHARGE_NOW,
		/**< Current remaining battery */
		POWER_SUPPLY_PROP_CAPACITY,
		/**< iBattery status about cahrge */
		POWER_SUPPLY_PROP_BATTERY_HEALTH,
	};

/**
 * @par Description:
 * 	DEVTYPE_DISPLAY0 and DEVTYPE_DISPLAY1 property for generic APIs
 */
	enum {
		DISPLAY_PROP_ONOFF,
		DISPLAY_PROP_BRIGHTNESS,
		DISPLAY_PROP_MAX_BRIGHTNESS,
		DISPLAY_PROP_GAMMA,
		DISPLAY_PROP_DISPLAY_COUNT,
		DISPLAY_PROP_ACL_CONTROL,
		DISPLAY_PROP_IMAGE_ENHANCE_MODE,
		DISPLAY_PROP_IMAGE_ENHANCE_SCENARIO,
		DISPLAY_PROP_IMAGE_ENHANCE_TONE,
		DISPLAY_PROP_IMAGE_ENHANCE_OUTDOOR,
	};

/**
 * @par Description:
 *  DEVTYPE_LED property for generic APIs
 */
	enum {
		LED_PROP_BRIGHTNESS,
		LED_PROP_MAX_BRIGHTNESS,
	};


/**
 * @par Description:
 *  DEVTYPE_BLINKINGLED property for generic APIs by ktk
 */
	enum {
		BLINKING_LED_PROP_AF,
		BLINKING_LED_PROP_CARD,

	};

/**
 * @par Description:
 *  BOOT_CASE_PROP property for generic APIs by ktk
 */
	enum {
		BOOT_PROP_CASE,
		BOOT_PROP_MODE,
		BOOT_PROP_SHUTTER,
		BOOT_PROP_POWER,
		BOOT_PROP_ONESHOT,
		BOOT_PROP_CPUCLK,
	};

/**
 * @par Description:
 *  DP_PROP property for generic APIs by ktk
 */
	enum {
		DP_PROP_VID_WIN0,
		DP_PROP_VID_WIN1,
		DP_PROP_VID_WIN2,
		DP_PROP_VID_WIN3,
		DP_PROP_GRP_WIN0,
		DP_PROP_GRP_WIN1,
		DP_PROP_GRP_WIN2,
		DP_PROP_GRP_WIN3,
		DP_BUS_CLOCK_CONTROL,

		DP_PROP_TV_VID_WIN0,
		DP_PROP_TV_VID_WIN1,
		DP_PROP_TV_VID_WIN2,
		DP_PROP_TV_VID_WIN3,
		DP_PROP_TV_GRP_WIN0,
		DP_PROP_TV_GRP_WIN1,
		DP_PROP_TV_GRP_WIN2,
		DP_PROP_TV_GRP_WIN3,
		DP_PROP_LCD_ON_OFF,
		DP_PROP_WINDOW_SWAP_GRP,
		DP_PROP_WINDOW_SWAP_VID,
	};

/**
 * @par Description:
 *  RTC_PROP property for generic APIs by ktk
 */
	enum {
		RTC_PROP_TIME_UPDATE,
		RTC_PROP_TIME_RESET,
	};

/**
 * @par Description:
 *  KEYMASK_PROP property for generic APIs by ktk
 */
	enum {
		KEYMASK_PROP_MASK_STATUS,
	};

/**
 * @par Description:
 *  LCD_PANEL_PROP property for generic APIs by jyh
 */
	enum {
		LCD_PANEL_PROP_POWER,
		LCD_PANEL_PROP_LIGHT,
		LCD_PANEL_PROP_SET_BRIGHTNESS,	
		LCD_PANEL_PROP_SET_COLORADJUST,
		LCD_PANEL_PROP_SET_TCC_MODE
	};


/**
 * @par Description:
 * 	DEVTYPE_JACK property for generic APIs
 */
	enum {
		JACK_PROP_EARJACK_ONLINE,
					/**< Earjack */
		JACK_PROP_MIC_ONLINE,	/**< Microphone */
		JACK_PROP_TVOUT_ONLINE,	/**< analog tvout */
		JACK_PROP_USB_ONLINE,	/**< USB connection */
		JACK_PROP_TA_ONLINE,	/**< Travel Adapter(Charger) */
		JACK_PROP_HDMI_ONLINE,	/**< Digital tvout */
		JACK_PROP_USB_PATH,		/**< */
		JACK_PROP_EARKEY_PRESS,	/**< */
		JACK_PROP_CRADLE_ONLINE,/**< Cradle connection */
		JACK_PROP_HDMI_DETECTION, /**< for force hdmi connection setting */
		JACK_PROP_CHARGER_ONLINE
	};

/**
 * @par Description:
 * 	DEVTYPE_TOUCHKEY property for generic APIs
 */
	enum {
		TCKEY_PROP_FIRST,
				/**< */
		TCKEY_PROP_SECOND,
				/**< */
		TCKEY_PROP_THIRD,
				/**< */
	};

/**
 * @par Description:
 * 	DEVTYPE_UART property for generic APIs
 */
	enum {
		UART_PROP_SELECT_PATH,
	};

/**
 * @par Description:
 * 	DEVTYPE_MMC property for generic APIs
 */
	enum {
		MMC_PROP_FORMAT,
		MMC_PROP_ONLINE,
	};

/**
 * @fn int device_get_property(devtype_t devtype, int property, int *value)
 * @par Description:
 * 	This generic API is used to get the property values of supported devices.\n
 * 	If the caller process does not have permission, it returns failure.
 * @param[in] devtype device type that you want to get the value 
 * @param[in] property value property that you want to get the value
 * @param[out] *value current value of device property
 * @return 0 on success, -1 if failed
 * @see device_set_property()
 * @par Example:
 * @code
 * 	...
 * 	if( device_get_property(DEVTYPE_POWERSUPPLY, POWER_SUPPLY_PROP_CAPACITY, &val) < 0 )
 * 		printf("Fail to get property\n");
 * 	else 
 * 		printf("Property is %d\n", val);
 * 	...
 * @endcode
 */
	int device_get_property(devtype_t devtype, int property, int *value);

/**
 * @fn int device_set_property(devtype_t devtype, int property, int value)
 * @par Description:
 * 	This generic API is used to set the property values of supported devices.\n 
 * 	If the caller process does not have permission, it returns failure.
 * @param[in] devtype device type that you want to set the value
 * @param[in] property value property that you want to set the value
 * @param[in] value value that you want to set
 * @return 0 on success, -1 if failed
 * @see device_get_property()
 * @par Example
 * @code
 *	...
 *	if( device_set_property(DEVTYPE_DISPLAY0, DISPLAY_PROP_BRIGHTNESS, val) < 0 )
 *		printf("Fail to set property\n");
 *	else
 *		printf("Property is set %d\n", val);
 *	...
 * @endcode
 */
	int device_set_property(devtype_t devtype, int property, int value);

/* Application level interfaces */

/**
 * @par Description:
 * 	This API is used to get the remaining battery percentage.\n
 * 	It gets the Battery percentage by calling device_get_property() function.\n
 * 	It returns integer value(0~100) that indicate remaining batterty percentage on success.\n
 * 	Or a negative value(-1) is returned on failure.
 * @return On success, integer value(0~100) is returned. 
 *  Or a negative value(-1) is returned on failure.
 * @see device_is_battery_full()
 * @par Example
 * @code
 * 	...
 *	int battery;
 *	battery = device_get_battery_pct();
 *	if( battery < 0 )
 *		printf("Fail to get the remaining battery percentage.\n");
 *	else
 *		printf("remaining battery percentage : %d\n", battery);
 *	...         
 * @endcode
 */
	int device_get_battery_pct(void);

/**
 * @par Description:
 * 	This API is used to get the fully charged status of battery.\n
 *  It gets the fully charged status of Battery by calling device_get_property() function.\n
 * 	If the status of battery is full, it returns 1.\n
 * 	Or a negative value(-1) is returned, if the status of battery is not full.
 * @return 1 with battery full, or 0 on not full-charged, -1 if failed
 * @see device_get_battery_pct()
 * @par Example
 * @code
 *	...
 *	if ( device_is_battery_full() > 0 )
 *		printf("battery fully chared\n");
 *	...         
 * @endcode
 */
	int device_is_battery_full(void);

/**
 * @par Description:
 *  Battery health status
 */
	enum {
		BAT_UNKNOWN = 0,	/**< */
		BAT_GOOD,			/**< */
		BAT_OVERHEAT,		/**< */
		BAT_DEAD,			/**< */
		BAT_OVERVOLTAGE,	/**< */
		BAT_UNSPECIFIED,	/**< */
		BAT_COLD,			/**< */
		BAT_HEALTH_MAX,		/**< */
	};

/**
 * @par Description:
 *  This API is used to get the battery health status.\n
 *  It gets the battery health status by calling device_get_property() function.\n
 * 	It returns integer value(0~6) that indicate battery health status on success.\n
 *  Or a negative value(-1) is returned, if the status of battery is not full.
 * @return interger value, -1 if failed\n
 * (0 BATTERY_UNKNOWN, 1 GOOD, 2 OVERHEAT, 3 DEAD, 4 OVERVOLTAGE, 5 UNSPECIFIED, 6 COLD)
 * @par Example
 * @code
 *  ...
 *  int bat_health;
 *  bat_health =device_get_battery_health();
 *  if(bat_health != BAT_GOOD)
 *      printf("battery health is not good\n");
 *  ...
 * @endcode
 */
	int device_get_battery_health(void);

/**
 * @par Description:
 * 	Display number
 */
	typedef enum {
		DEV_DISPLAY_0,	/**< */
		DEV_DISPLAY_1,	/**< */
		DEV_MAIN_DISPLAY = DEV_DISPLAY_0,	/**< */
	} display_num_t;

/**
 * @par Description:
 * 	This API is used to get the current brightness of the display.\n
 * 	It gets the current brightness of the display by calling device_get_property() function.\n
 * 	It returns integer value which is the current brightness on success.\n
 * 	Or a negative value(-1) is returned on failure.
 * @param[in] num display number that you want to get the brightness value
 * @return current brightness value on success, -1 if failed
 * @see device_set_diplay_brt()
 * @par Example
 * @code
 * 	...
 * 	int cur_brt;
 * 	cur_brt = device_get_display_brt(0);
 * 	if( cur_brt < 0 )
 * 		printf("Fail to get the current brightness of the display.\n");
 * 	else
 * 		printf("Current brightness of the display is %d\n", cur_brt);
 * 	...
 * @endcode
 */
	int device_get_display_brt(display_num_t num);

/**
 * @par Description:
 * 	This API is used to set the current brightness of the display.\n 
 *  It sets the current brightness of the display by calling device_set_property() function.\n
 * 	MUST use this API very carefully. \n
 * 	you MUST set original brightness by device_release_brt_ctrl(), 
 * 	after you finish your job using this API. 
 * @param[in] num display number that you want to set the brightness value
 * @param[in] val brightness value that you want to set
 * @return 0 on success, -1 if failed
 * @see device_get_diplay_brt(), device_release_brt_ctrl()
 * @par Example
 * @code
 * 	...
 * 	if( device_set_display_brt(0,6) < 0 )
 * 	    printf("Fail to set the current brightness of the display0\n");
 * 	else
 * 	    printf("The current brightness of the display0 is set 6\n");
 * 	...
 * @endcode
 */
	int device_set_display_brt(display_num_t num, int val);

/**
 * @par Description:
 * 	This API is used to release brightness control.\n
 *  It sets the current brightness of the display by calling device_set_property() function.\n
 * 	MUST call this API after you finished the job which need to change the brightness.
 * @param[in] num display number
 * @return 0 on success, -1 if failed
 * @see device_set_display_brt()
 * @par Example
 * @code
 * 	...
 * 	org_val = device_get_display_brt(0);
 * 	device_set_display_brt(0,1);
 * 	...
 * 	ret = device_release_brt_ctrl(0);
 * 	if( ret < 0 )
 * 		printf("Fail to release brightness control\n");
 * 	...
 * @endcode
 */
	int device_release_brt_ctrl(display_num_t num);

/**
 * @par Description:
 *  This API is used to get the max brightness of the display.\n
 *  It gets the current brightness of the display by calling device_get_property() function.\n
 *  It returns integer value which is the max brightness on success.\n
 *  Or a negative value(-1) is returned on failure
 * @param[in] num display number
 * @return max brightness value on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int max_brt;
 *  max_brt = device_get_max_brt(0);
 *  if( max_brt < 0 )
 *      printf("Fail to get the max brightness of the display.\n");
 *  else
 *      printf("Max brightness of the display is %d\n", max_brt);
 *  ...
 * @endcode
 */
	int device_get_max_brt(display_num_t num);

/** 
 * @par Description:
 * 	LCD gamma values
 */
	typedef enum {
		LCD_GAMMA_22 = 1,			/**< 8500K , 2.2 GAMMA*/
		LCD_GAMMA_19 = 2,			/**< 8500K , 1.9 GAMMA*/
		LCD_GAMMA_17 = 3,			/**< 8500K , 1.7 GAMMA*/
		LCD_GAMMA_NORMAL = LCD_GAMMA_22,			/**< Normal screen */
		LCD_GAMMA_PLAY_RECORD = LCD_GAMMA_19,		/**< Playing or recording cam */
		LCD_GAMMA_PREVIEW = LCD_GAMMA_17,			/**< Preview */
		LCD_GAMMA_MOVIE = LCD_GAMMA_19,				/**< Movie */
		LCD_GAMMA_CAMERA = 11,							/**< Camera */
	} display_gamma_t;

/**
 * @par Description:
 * 	This API is used to get the current gamma of the display.\n
 *  It gets the current gamma of the display by calling device_get_property() function.\n
 *  It returns enum value which is the current gamma on success.\n
 *  Or a negative value(-1) is returned on failure.
 * @param[in] num display number that you want to get the gamma value
 * @return current gamma enum value on success, -1 if failed
 * @see device_set_diplay_gamma()
 * @par Example
 * @code
 *  ...
 *  int cur_brt;
 *  cur_brt = device_get_display_gamma(0);
 *  if( cur_brt < 0 )
 *     printf("Fail to get the current gamma of the display.\n");
 *  else
 *     printf("Current gamma of the display is %d\n", cer_brt);
 *  ...
 * @endcode
 */
	int device_get_display_gamma(display_num_t num);

/**
 * @par Description:
 * 	This API is used to set the specific gamma value of the display .\n 
 *  It sets the specific gamma value of the display by calling device_set_property() function.\n
 *  MUST use this API very carefully. \n
 *  you MUST set original gamma by device_release_gamma_ctrl(),
 *  after you finish your job using this API.
 * @param[in] num display number that you want to set the gamma value
 * @param[in] new_val lcd gamma enum value that you want to set
 * @return 0 on success, -1 if failed
 * @see device_get_diplay_gammat(), device_release_gamma_ctrl()
 * @par Example
 * @code
 *  ...
 *  if( device_set_display_gamma(0,1) < 0 )
 *      printf("Fail to set the specific gamma of the display0\n");
 *  else
 *      printf("The gamma of the display0 is set 1(LCD_GAMMA_22)\n");
 *  ...
 * @endcode
 */
	int device_set_display_gamma(display_num_t num,
			display_gamma_t new_val);

/**
 * @par Description:
 * 	This API is used to release gamma control.\n
 *  It sets the gamma of the display by calling device_set_property() function.\n
 *  MUST call this API after you finished the job which need to change the gamma.
 * @param[in] num display number
 * @param[in] org_val original gamma enums value before you control the gamma
 * @return 0 on success, -1 if failed
 * @see device_set_display_gamma()
 * @par Example
 * @code
 *  ...
 *  org_val = device_get_display_gamma(0);
 *  device_set_display_gamma(0,2);
 *  ...
 *  ret = device_release_gamma_ctrl(0, org_val);
 *  if( ret < 0 )
 *      printf("Fail to release gamma control\n");
 *  ...
 * @endcode
 */
	int device_release_gamma_ctrl(display_num_t num,
			display_gamma_t org_val);

/**
 * @par Description:
 * 	This API is used to get number of displays on the phone.\n
 *  It gets the current number of displays by calling device_get_display_count() function.\n
 *  It returns enum value which is the current number on success.\n
 *  Or a negative value(-1) is returned on failure.
 * @return 0 on success, -1 if failed
 * @par Example
 * @code
 * 	...
 * 	ret = device_get_display_count();
 * 	if( ret < 0 )
 *      printf("Fail to get number of displays\n");
 *  ...
 * @endcode
 */
	int device_get_display_count(void);

/**
 * @par Description:
 * mode - dynamic, standard, natural, movie
 */
	enum image_enhance_mode {
		MODE_DYNAMIC = 0,
		MODE_STANDARD,
		MODE_NATURAL,
		MODE_MOVIE,
	};

/**
 * @par Description:
 *  This API is used to get image enhance mode.\n
 *  It returns enum value which is the current mode on success.\n
 *  Or a negative value(-1) is returned on failure.
 * @return enum value for current mode on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  ret = device_get_image_enhance_mode();
 *  if( ret < 0 )
 *      printf("Fail to get current image enhance mode\n");
 *  ...
 * @endcode
 */
	int device_get_image_enhance_mode(void);

/**
 * @par Description:
 *  This API is used to set image enhance mode.\n
 * @param[in] val mode enum vlaue
 * @return 0 on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  if( device_set_image_enhance_mode(MODE_DYNAMIC) < 0 )
 *      printf("Fail to set the image enhance mode\n");
 *  ...
 * @endcode
 */
	int device_set_image_enhance_mode(int val);

/**
 * @par Description:
 * scenario - ui, gallery, video, vtcall, camera, browser, negative, bypass
 */
	enum image_enhance_scenario {
		SCENARIO_UI = 0,
		SCENARIO_GALLERY,
		SCENARIO_VIDEO,
		SCENARIO_VTCALL,
		SCENARIO_CAMERA,
		SCENARIO_BROWSER,
		SCENARIO_NEGATIVE,
		SCENARIO_BYPASS,
	};

/**
 * @par Description:
 *  This API is used to get image enhance scenario.\n
 *  It returns enum value which is the current scenario on success.\n
 *  Or a negative value(-1) is returned on failure.
 * @return enum value for current wcenario on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  ret = device_get_image_enhance_scenario();
 *  if( ret < 0 )
 *      printf("Fail to get current image enhance scenarioe\n");
 *  ...
 * @endcode
 */
	int device_get_image_enhance_scenario(void);

/**
 * @par Description:
 *  This API is used to set image enhance scenario.\n
 * @param[in] val scenario enum vlaue
 * @return 0 on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  if( device_set_image_enhance_scenario(SCENARIO_UI) < 0 )
 *      printf("Fail to set the image enhance scenario\n");
 *  ...
 * @endcode
 */
	int device_set_image_enhance_scenario(int val);

/**
 * @par Description:
 * tone - normal, warm, cold
 */
	enum image_enhance_tone {
		TONE_NORMAL = 0,
		TONE_WARM,
		TONE_COLD,
	};

/**
 * @par Description:
 *  This API is used to get image enhance tone.\n
 *  It returns enum value which is the current mode on success.\n
 *  Or a negative value(-1) is returned on failure.
 * @return enum value for current tone on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  ret = device_get_image_enhance_tone();
 *  if( ret < 0 )
 *      printf("Fail to get current image enhance tone\n");
 *  ...
 * @endcode
 */
	int device_get_image_enhance_tone(void);

/**
 * @par Description:
 *  This API is used to set image enhance tone.\n
 * @param[in] val tone vlaue
 * @return 0 on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  if( device_set_image_enhance_tone(TONE_NORMAL) < 0 )
 *      printf("Fail to set the image enhance tone\n");
 *  ...
 * @endcode
 */
	int device_set_image_enhance_tone(int val);

/**
 * @par Description:
 * outdoor - off, on
 */
	enum image_enhance_outdoor {
		OUTDOOR_OFF = 0,
		OUTDOOR_ON,
	};

/**
 * @par Description:
 *  This API is used to get image enhance outdoor.\n
 *  It returns enum value which is the current outdoor on success.\n
 *  Or a negative value(-1) is returned on failure.
 * @return enum value for current outdoor on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  ret = device_get_image_enhance_ourdoor();
 *  if( ret < 0 )
 *      printf("Fail to get current image enhance outdoor\n");
 *  ...
 * @endcode
 */
	int device_get_image_enhance_outdoor(void);

/**
 * @par Description:
 *  This API is used to set image enhance outdoor.\n
 * @param[in] val outdoor vlaue
 * @return 0 on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  if( device_set_image_enhance_outdoor(TONE_NORMAL) < 0 )
 *      printf("Fail to set the image enhance outdoor\n");
 *  ...
 * @endcode
 */
	int device_set_image_enhance_outdoor(int val);

/**
 * @par Description:
 * 	This API is used to make the phone go to a suspend (sleep) state. \n
 * 	The suspend state consumes little battery power. \n
 * 	If the caller process does not have permission, it returns failure.
 * @return 0 on success, -1 if failed
 * @par Example
 * @code
 * 	...
 * 	ret = device_power_suspend();
 * 	if( ret < 0 )
 *      printf("Fail to make the phone go to a suspend (sleep) state\n");
 *  ...
 * @endcode
 */
	int device_power_suspend(void);

/**
 * @par Description:
 *  This API is used to get the current brightness of the led.\n
 *  It gets the current brightness of the led by calling device_get_property() function.\n
 *  It returns integer value which is the current brightness on success.\n
 *  Or a negative value(-1) is returned on failure.
 * @return current brightness value on success, -1 if failed
 * @see device_set_led_brt()
 * @par Example
 * @code
 *  ...
 *  int cur_brt;
 *  cur_brt = device_get_led_brt();
 *  if( cur_brt < 0 )
 *      printf("Fail to get the current brightness of the led.\n");
 *  else
 *      printf("Current brightness of the led is %d\n", cur_brt);
 *  ...
 * @endcode
 */
	int device_get_led_brt(void);

/**
 * @par Description:
 *  This API is used to set the current brightness of the led.\n
 *      It sets the current brightness of the led by calling device_set_property() function.\n
 * @param[in] val brightness value that you want to set
 * @return 0 on success, -1 if failed
 * @see device_get_led_brt()
 * @par Example
 * @code
 *  ...
 *  if( device_set_led_brt(1) < 0 )
 *     printf("Fail to set the brightness of the led\n");
 * @endcode
 */
	int device_set_led_brt(int val);

/**
 * @par Description:
 *  This API is used to get the max brightness of the led.\n
 *  It gets the current brightness of the led by calling device_get_property() function.\n
 *  It returns integer value which is the max brightness on success.\n
 *  Or a negative value(-1) is returned on failure
 * @return max brightness value on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int max_brt;
 *  max_brt = device_get_max_led(0);
 *  if( max_brt < 0 )
 *      printf("Fail to get the max brightness of the led.\n");
 *  ...
 * @endcode
 */
	int device_get_max_led(void);

/**
 * @par Description:
 *  This API is used to get the current state for acl.\n
 *  It gets the current state for acl by calling device_get_property() function.\n
 * @param[in] num display number that you want to set the gamma value
 * @return current status for acl(1 on, 0 off) on success, -1 if failed
 * @see device_set_acl_control_status()
 * @par Example
 * @code
 *  ...
 *  int acl_stat;
 *  acl_stat = device_get_acl_control_status(0);
 *  if( acl_stat < 0 )
 *      printf("Fail to get the current status for acl.\n");
 *  else
 *      printf("Current status for acl is %d\n", cur_brt);
 *  ...
 * @endcode
 */
	int device_get_acl_control_status(display_num_t num);

/**
 * @par Description:
 *  This API is used to set the current status for acl.\n
 *  It sets the current status for acl by calling device_set_property() function.\n
 * @param[in] num display number that you want to set the brightness value
 * @param[in] val status for acl(1 on, 0 off) that you want to set
 * @return 0 on success, -1 if failed
 * @see device_get_acl_control_status()
 * @par Example
 * @code
 *  ...
 *  if( device_set_acl_control_status(0, 1) < 0 )
 *      printf("Fail to set the current status for acl\n");
 *  else
 *      printf("The current status for acl is set 6\n");
 *  ...
 * @endcode
 */
	int device_set_acl_control_status(display_num_t num, int val);


/**
 * @par Description:
 *  This API is used to get the type when boot up.\n
 *  It gets the type by calling device_get_property() function.\n
 *  It returns integer value which is the mode on success.\n
 *  Or a negative value(-1) is returned on failure
 * @return each mode on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int type;
 *  type = device_get_boottype(0);
 *  if( type < 0 )
 *      printf("Fail to get the type when boot up.\n");
 *  ...
 * @endcode
 */
	int device_get_boottype(void);

	enum boottype{
		type_powerkey = 0,
		type_shutter,
		type_sd,
		type_battery,
		type_interval,
	};

/**
 * @par Description:
 *  This API is used to get the mode when boot up.\n
 *  It gets the mode by calling device_get_property() function.\n
 *  It returns integer value which is the mode on success.\n
 *  Or a negative value(-1) is returned on failure
 * @return each mode on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int mode;
 *  mode = device_get_bootmode(0);
 *  if( mode < 0 )
 *      printf("Fail to get the mode when boot up.\n");
 *  ...
 * @endcode
 */
	int device_get_bootmode(void);

	enum bootmode{
		mode_i = 0,
		mode_magic,
		mode_wifi,
		mode_scene,
		mode_movie,
		mode_smart,
		mode_p,
		mode_a,
		mode_s,
		mode_m,
	};
	
/**
 * @} // end of internal APIs
 */

/**
 * @par Description:
 *  This API is used to get shutter key.\n
 *  It gets the mode by calling device_get_property() function.\n
 *  It returns integer value which is the mode on success.\n
 *  Or a negative value(-1) is returned on failure
 * @return each mode on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int mode;
 *  mode = device_get_shutter();
 *  if( mode < 0 )
 *      printf("Fail to get the mode when boot up.\n");
 *  ...
 * @endcode
 */
	int device_get_shutter(void);
/**
 * @} // end of internal APIs
 */
 
/**
 * @par Description:
 *  This API is used to get the power key.\n
 *  It gets the mode by calling device_get_property() function.\n
 *  It returns integer value which is the mode on success.\n
 *  Or a negative value(-1) is returned on failure
 * @return each mode on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int mode;
 *  mode = device_get_power();
 *  if( mode < 0 )
 *      printf("Fail to get the mode when boot up.\n");
 *  ...
 * @endcode
 */
	int device_get_power(void);
/**
 * @} // end of internal APIs
 */


/**
 * @par Description:
 *  This API is used to set the oneshot when off.\n
 *  It gets the mode by calling device_get_property() function.\n
 *  It returns integer value which is the mode on success.\n
 *  Or a negative value(-1) is returned on failure
 * @return each mode on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int mode;
 *  mode = device_set_oneshot(0);
 *  if( mode < 0 )
 *      printf("Fail to get the mode when boot up.\n");
 *  ...
 * @endcode
 */
	int device_set_oneshot(int value);
/**
 * @} // end of internal APIs
 */


/**
 * @par Description:
 *  This API is used to set the cpuclk when off.\n
 *  It gets the mode by calling device_set_property() function.\n
 *  It returns integer value which is the mode on success.\n
 *  Or a negative value(-1) is returned on failure
 * @return each mode on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int mode;
 *  mode = device_set_cpuclk(0);
 *  if( mode < 0 )
 *      printf("Fail to get the mode when boot up.\n");
 *  ...
 * @endcode
 */
	enum CPUCLK_TYPE{
		CPUCLK_MOVIE,
		CPUCLK_LIVE,
	};
	int device_set_cpuclk(enum CPUCLK_TYPE value);
/**
 * @} // end of internal APIs
 */



/**
 * @par Description:
 *  This API is used to get the key mask status.\n
 *  It gets the mask by calling device_get_property() function.\n
 *  It returns integer value which is the mask status on success.\n
 *  Or a negative value(-1) is returned on failure
 * @return each mask on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int mask;
 *  maks = device_get_maskstatus(0);
 *  if( mask < 0 )
 *      printf("Fail to get the mask.\n");
 *  ...
 * @endcode
 */
	int device_get_maskstatus(void);

/**
 * @} // end of internal APIs
 */


/**
 * @par Description:
 *  This API is used to set the key mask status.\n
 *  It sets the key mask by calling device_set_property() function.\n
 *  It returns integer value which is the result of mask status on success.\n
 *  Or a negative value(-1) is returned on failure
 * @return each mask on success, -1 if failed
 * @par Example
 * @code
 *  ...
 *  int mask;
 *  maks = device_set_mask(enum KEYMASK_TYPE type, int mask);
 *  if( mask < 0 )
 *      printf("Fail to set the mask.\n");
 *  ...
 * @endcode
 */

	enum KEYMASK_TYPE{
		MASK,
		UNMASK,
	};

	enum KEYMASK_ID{
		MASK_INVALID 	= 0x00000000,

		MASK_UP 		= 0x00000001,
		MASK_DOWN 	= 0x00000002,
		MASK_RIGHT 	= 0x00000004,
		MASK_LEFT 		= 0x00000008,

		MASK_OK 		= 0x00000010,
		MASK_EV 		= 0x00000020,
		MASK_FN 		= 0x00000040,
		MASK_MENU 		= 0x00000080,

		MASK_DELET 	= 0x00000100,
		MASK_PB 		= 0x00000200,
		MASK_REC 		= 0x00000400,
		MASK_SH1 		= 0x00000800,

		MASK_SH2 		= 0x00001000,
		MASK_JOG 		= 0x00002000,
		MASK_WIFI 		= 0x00004000,
		MASK_TOUCH	= 0x00008000,

		MASK_POWER	= 0x00010000,
		MASK_JOGPUSH 	= 0x00020000,
		MASK_MODE	 	= 0x00040000,

		MASK_ALL 		= 0x000FFFFF,
	};
	
	int device_set_mask(enum KEYMASK_TYPE type, int mask, int exceptmask);

	enum LCD_PANEL {
		LCD_POWER = 0,
		LCD_LIGHT,
	};

	enum LCD_PANEL_ONOFF {
		LCD_PANEL_OFF = 0,
		LCD_PANEL_ON,
	};

	enum LCD_PANEL_BRIGHTNESS {
		LCD_PANEL_BLACK = 0,
		LCD_PANEL_DARK,
		LCD_PANEL_NORMAL_DARK,
		LCD_PANEL_NORMAL,
		LCD_PANEL_NORMAL_BRIGHT,
		LCD_PANEL_BRIGHT,
	};

	enum LCD_PANEL_TCC_MODE {
		LCD_PANEL_TCC_NORMAL,
		LCD_PANEL_TCC_MOVIE,
	};

	enum DISPLAY_FLIP_INFO {
		FLIP_NORMAL,
		FLIP_H,
		FLIP_V,
		FLIP_H_V,
	};

	int device_set_lcd_panel(enum LCD_PANEL panel, enum LCD_PANEL_ONOFF onoff);

	int device_set_lcd_panel_birhgtness (enum LCD_PANEL_BRIGHTNESS brightness);

    int	device_set_lcd_panel_coloradjust (short x_axis, short y_axis);

	int device_set_lcd_panel_tcc_mode (enum LCD_PANEL_TCC_MODE mode);

	int device_set_dp_vid_flip_mode(enum DISPLAY_FLIP_INFO info);

	int device_set_dp_grp_flip_mode(enum DISPLAY_FLIP_INFO info);
/**
 * @} // end of internal APIs
 */


#ifdef __cplusplus
}
#endif
#endif
