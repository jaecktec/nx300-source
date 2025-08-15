/**
 * @file bwm.h
 * @brief DRIMe4 BWM(Bandwidth Manager) User Level Device Driver Interface Header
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

#ifndef _BWM_USER_DD_H_
#define _BWM_USER_DD_H_

#include <bwm_type.h>

#ifdef __cplusplus
extern "C" {
#endif

int bwm_open(void);
void bwm_close(void);

/* Bandwidth Manager Control Function */
int bwm_dma_set_bandwidth(enum bwm_sonics_bus_selection selection, unsigned char value);
int bwm_dma_get_bandwidth(enum bwm_sonics_bus_selection selection, unsigned char *value);
int bwm_dma_set_derex_qos_info(enum bwm_drex_qos_selection selection, struct bwm_drex_qos_ctrl_info *info);
int bwm_dma_drex_qos_enable(enum bwm_drex_qos_selection selection, enum bwm_onoff on_off);

#ifdef __cplusplus
}
#endif

#endif /* _BWM_USER_DD_H_ */
