/**
 * @file bwm_type.h
 * @brief DRIMe4 BWM(BandWidth Manager) enumeration & structure
 * @author Sunghoon Kim <bluesay.kim@samsung.com>
 *
 * <B><I>
 * Copyright 2012 by Samsung Electronics, Co., LTD.,
 * 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyeonggi-Do, Korea 443-742
 * All rights reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Electronics Co., LTD. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung.</I></B>
 */

#ifndef _BWM_USER_TYPE_DEF_H_
#define _BWM_USER_TYPE_DEF_H_

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

/**
 * @enum bwm_onoff
 * @brief ON/OFF및 동작 설정을 위한 Enumeration
 *
 * @author Kim Sung Hoon
 */
enum bwm_onoff {
	BWM_OFF,	/**< 동작  중지 및 설정 OFF */
	BWM_ON		/**< 동작  중지 및 설정 ON*/
};

/**
 * @enum bwm_sonics_bus_selection
 * @brief Sonics Bus control 대상 선택을 위한 Enumeration
  *
 * @author Kim Sung Hoon
  */
enum bwm_sonics_bus_selection {
	SONICS_BUS_ARM0,
	SONICS_BUS_ARM1,
	SONICS_BUS_GPU,
	SONICS_BUS_MDMA,
	SONICS_BUS_PERI,
	SONICS_BUS_PP,
	SONICS_BUS_IPCM,
	SONICS_BUS_IPCS,
	SONICS_BUS_EP,
	SONICS_BUS_BAY,
	SONICS_BUS_COD0,
	SONICS_BUS_COD1,
	SONICS_BUS_JPEG,
	SONICS_BUS_DP
};

/**
 * @enum enum bwm_drex_qos_selection
 * @brief DREX QoS Register 선택하기 위한 Enumeration
  *
 * @author Kim Sung Hoon
  */
enum bwm_drex_qos_selection {
	DREX_QOS_0,
	DREX_QOS_1,
	DREX_QOS_2,
	DREX_QOS_3,
	DREX_QOS_4,
	DREX_QOS_5,
	DREX_QOS_6,
	DREX_QOS_7,
	DREX_QOS_8,
	DREX_QOS_9,
	DREX_QOS_10,
	DREX_QOS_11,
	DREX_QOS_12,
	DREX_QOS_13,
	DREX_QOS_14,
	DREX_QOS_15,
};

/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/

/**
 * @struct struct bwm_drex_qos_ctrl_info
 * @brief BWM DREX Qos control 정보설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct bwm_drex_qos_ctrl_info {
	unsigned int thread_id;
	unsigned int timeout_cnt;
};

#endif /* _BWM_USER_TYPE_DEF_H_ */
