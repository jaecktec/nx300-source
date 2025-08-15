/**
 * @file d4c_efs_type.h
 * @brief DRIMe4 Companion EFS enumeration & structure
 * @author Kyounghwan Moon <kh.moon@samsung.com>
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

#ifndef _D4C_EFS_USER_TYPE_DEF_H_
#define _D4C_EFS_USER_TYPE_DEF_H_

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

enum d4c_efs_onoff {
	EFS_OFF = 0,
	EFS_ON  = 1
};

enum d4c_hdr_onoff {
	HDR_OFF = 0,
	HDR_ON  = 1
};

enum d4c_mfr_onoff {
	MFS_OFF = 0,
	MFS_ON  = 1
};

/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/

struct d4c_efs_mode {
	enum d4c_efs_onoff efs_onoff;
	unsigned int efs_offset;
	unsigned int efs_v1_coefe;
	unsigned int efs_v2_coefe;
	unsigned int efs_v3_coefe;
};

struct d4c_hdr_mode {
	enum d4c_hdr_onoff hdr_onoff;
	unsigned int hdr_offset;
};

struct d4c_mfs_mode {
	enum d4c_mfr_onoff mfs_onoff;
	unsigned int efs_v1_coefm;
	unsigned int efs_v2_coefm;
	unsigned int efs_v3_coefm;
};

struct d4c_efs_data {
	unsigned int efs_r0_data;
	unsigned int efs_r1_data;
	unsigned int efs_r2_data;
	unsigned int efs_r3_data;
	unsigned int efs_r4_data;
	unsigned int efs_r5_data;
	unsigned int efs_r6_data;
	unsigned int efs_r7_data;
	unsigned int efs_r8_data;
	unsigned int efs_r9_data;
};

struct d4c_efs_info {
	struct d4c_efs_mode efs_mode;
	struct d4c_hdr_mode hdr_mode;
	struct d4c_mfs_mode mfs_mode;
	struct d4c_efs_data efs_data;
	unsigned int app_start_pos;
	unsigned int efs_shutter_speed;
};

#endif /* _D4C_EFS_USER_TYPE_DEF_H_ */

