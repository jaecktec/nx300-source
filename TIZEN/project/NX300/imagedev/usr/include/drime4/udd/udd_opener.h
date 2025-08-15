/**
 * @file    d4_opener.h
 * @brief   DRIMe IV driver open wrapper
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

#ifndef __D4_OPENER_H_
#define __D4_OPENER_H_

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_UDD_OPEN_CNT	50

/**
 * @enum udd_devices
 * @brief   UDD 오프너에서 관리하는 UDD 드라이버 종류
 * @note		내용수정시 udd_opener.c 파일의 udd_open_cnt_mutex 배열의 초기화 부분도 함께 수정해 주어야 함.
 */
enum udd_devices {
	UDD_BE,
	UDD_BMA,
	UDD_BWM,
	UDD_EDID,
	UDD_EP,
	UDD_IPCM,
	UDD_IPCS,
	UDD_JPEG,
	UDD_JXR,
	UDD_MIPI,
	UDD_PP,
	UDD_SRP,
	UDD_DEVICES_MAX
};

enum udd_open_flag {
	UDD_OPEN_ERROR = -1,
	UDD_OPEN_FIRST = 0,
	UDD_OPEN = 1,
	UDD_OPEN_EXCEED_MAXIMUM_OPEN = 2
};

enum udd_close_flag {
	UDD_CLOSE_ERROR = -1,
	UDD_CLOSE_FINAL = 0,
	UDD_CLOSE = 1
};

void d4_udd_opener_init(void);
enum udd_open_flag d4_udd_open(const char *device_name, int flags, enum udd_devices dev, int *fd);
enum udd_close_flag d4_udd_close(enum udd_devices dev);
int d4_get_udd_open_count(enum udd_devices dev);
void d4_reset_udd_open_count(enum udd_devices dev);
void d4_print_udd_open_tid_list(enum udd_devices dev);

#ifdef __cplusplus
}
#endif

#endif /* __D4_OPENER_H_ */
