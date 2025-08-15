/**
 * @file d4c_api.h
 * @brief DRIMe4 Companion User Level Device Driver Interface Header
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

#ifndef _D4C_COMMON_TYPE_H_
#define _D4C_COMMON_TYPE_H_

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

enum iso_list {
	ISO_NONE = 0,
	ISO200 = 1,
	ISO400 = 2,
	ISO800 = 3,
	ISO1600 = 4,
	ISO3200 = 5,
	ISO6400 = 6,
	ISO12800 = 7,
	ISO25600 = 8,
	MAX_ISO_LIST = 9
};


/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/

struct d4c_image_info {
	unsigned int		hsize;
	unsigned int		vsize;
	enum	iso_list iso_type;
};

#endif /* _D4C_COMMON_TYPE_H_ */


