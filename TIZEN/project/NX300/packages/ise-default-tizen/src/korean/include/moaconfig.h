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

#ifndef _MOAConfig_
#define _MOAConfig_


/******************************************************************************
 * SIP Mode : [MAX_DISPLAY][MAX_LANGUAGE][MAX_SIP_KEY]
 ******************************************************************************/

/* Display direction definition */
#define MAX_DISPLAY						2  /* maximum count of display mode */

#define DISPLAY_PORTRAIT				0  /* portrait display mode */
#define DISPLAY_LANDSCAPE				1  /* landscape display mode */

/**< Language Definition */
#define MAX_LANGUAGE					2  /* maximum count of language */

#define LANGUAGE_KOREAN				0  /* Korean */
#define LANGUAGE_CHINESE				1  /* Chinese */


/******************************************************************************
 * SIP Key Define
 ******************************************************************************/

/**@brief  Key Type definition */
#define SIP_KEY					0 /**< one key used in SIP */
#define MOA_KEY					1 /**< one key used in MoAKey */


/**@brief SIP Key Type definition */
#define MAX_SIP_TYPE			5 /* maximum number of SIP Key type */

#define SIP_KEY_JOHAB			0 /**< Key to request JOHAB */
#define SIP_KEY_CHAR			1 /**< key that can be displayed independently */
#define SIP_KEY_CONTROL		2 /**< key to use as control */
#define SIP_KEY_MODECHANGE	3 /**< key to change mode*/
#define SIP_KEY_UNICODE		4 /**< key to be displayed as unicode */
#define SIP_KEY_PINYIN			5 /**< Key to request PINYIN */


/**@brief  MoAKey Type definition */
#define MAX_MOAKEY_TYPE			4 /* maximum number of MoAKey type */

#define MOAKEY_NONE				0 /**< doesn't use MoAKey */
#define MOAKEY_UP_POPUP			1 /**< to use MoAKey (It is used in extention character sign. After to be selected, this action is continued until selecting another area) */
#define MOAKEY_UP_POPUP_ONCE		2 /**< to use MoAKey (It is used in extention character sign. After to be selected, this action disappears instantly) */
#define MOAKEY_DOWN_POPUP_DRAG	3 /**< to use MoAKey (it is used in extention character sign. This action disappears at Drag-Up */


/* VK definition to use in SIP */
#define MAX_VK					10050 /* maximum value of VK key type */

/* Drage Direction definition */
#define NONE_DRAG		0	/* doesn't use Drag */
#define LEFT_DRAG		1	/* drag to left side */
#define RIGHT_DRAG		2	/* drag to right side */
#define UP_DRAG			3	/* drag to upper side */
#define DOWN_DRAG		4	/* drage to down side */


/* key definition to be used in MoAKey area */
#define VK_MOA_KOR_JAEUM			10020 /* cell key to present JAEUM in MoAKey */
#define VK_MOA_KOR_EU				10021 /* cell key to present EU in MoAKey */
#define VK_MOA_KOR_I				10022 /* cell key to present I in MoAKey */
#define VK_MOA_KOR_DOT				10023 /* cell key to present DOT in MoAKey */

#define VK_CONVERT_TO_KOR			10001 /* key for changing to Hangeul */
#define VK_CONVERT_TO_CHN			10002 /* key for changing to Chinese */
#define VK_DONE						10003 /* key to end input */
#define VK_ABOUT					10004 /* key to display version window */
#define VK_CONTROLPANEL			10005 /* key to show the control panel */


/* key definition for special key in Chinese */
#define VK_MOA_CHN_A					0
#define VK_MOA_CHN_JAEUM				10020
#define VK_MOA_CHN_U					2
#define VK_MOA_CHN_E					3
#define VK_MOA_CHN_I					4
#define VK_MOA_CHN_O					5

#define VK_MOA_CHN_ER					11023

#define CHN_S_MOEUM_STATE_INIT			0
#define CHN_S_MOEUM_STATE_AFTER_AEIOU	1
#define CHN_S_MOEUM_STATE_AFTER_N		2
#define CHN_S_MOEUM_STATE_AFTER_G		3


#define VK_BACK						11001
#define VK_RETURN					11002

#define SND_OPENING 1
#define SND_KEYDOWN 2
#define SND_SPELLINGERROR 3

#endif //#ifndef _MOAConfig_

