/**
 * @file pp_3a.h
 * @brief DRIMe4 PP 3A User Level Device Driver Interface Header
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

#ifndef PP_3A_USER_DD_H_
#define PP_3A_USER_DD_H_

#include <pp_3a_type.h>

#ifdef __cplusplus
extern "C" {
#endif

int pp_3a_open(void);
void pp_3a_close(void);

/* PP 3A Common Control Function */

void pp_3a_init(struct pp_3a_param *p3Aparam);
void pp_3a_off(void);
void pp_3a_reset(enum pp_3a_controller controller);
void pp_3a_enable(enum pp_3a_status enable);
void pp_3a_disable_after_capture(void);
void pp_3a_set_channel(struct pp_3a_control_param *control_info);
void pp_3a_set_ae_control(struct pp_3a_ae_control_param *pControl_info);
void pp_3a_set_awb_control(struct pp_3a_awb_control_param *pControl_info);
void pp_3a_set_af_control(struct pp_3a_af_control_param *pControl_info);


void pp_3a_set_window(struct pp_3a_all_window_param *all_window_info, struct pp_3a_control_param *control_info);
void pp_3a_set_ae_window(struct pp_3a_window_param *pWindow_info, struct pp_3a_control_param *pControl_info);
void pp_3a_set_awb_window(struct pp_3a_window_param *pWindow_info, struct pp_3a_control_param *pControl_info);
void pp_3a_set_af_window_1(struct pp_3a_window_param *pWindow_info, struct pp_3a_control_param *pControl_info);
void pp_3a_set_af_window_2(struct pp_3a_window_param *pWindow_info, struct pp_3a_control_param *pControl_info);
void pp_3a_set_af_window_1_n_2(struct pp_3a_window_param *pWindow1_info, struct pp_3a_window_param *pWindow2_info, struct pp_3a_control_param *pControl_info);
void pp_3a_set_lap_window(struct pp_3a_lap_window_param *pWindow_info);


void pp_3a_set_filter(struct pp_3a_filter_param *filter_info);
unsigned int pp_3a_get_result_address(void);
unsigned int pp_3a_get_result_bank(void);
void pp_3a_wait_dma_intr(void);

void pp_3a_get_all_control(struct pp_3a_control_param *pControl_info);
void pp_3a_get_filter(struct pp_3a_filter_param *pFilter_info);
void pp_3a_get_window(struct pp_3a_all_window_param *pAll_window_info);
void pp_3a_get_ae_window(struct pp_3a_window_param *pWindow_info);
void pp_3a_get_awb_window(struct pp_3a_window_param *pWindow_info);
void pp_3a_get_af_window_1(struct pp_3a_window_param *pWindow_info);
void pp_3a_get_af_window_2(struct pp_3a_window_param *pWindow_info);
void pp_3a_get_lap_window(struct pp_3a_lap_window_param *pWindow_info);
void pp_3a_get_ae_control(struct pp_3a_ae_control_param *pControl_info);
void pp_3a_get_awb_control(struct pp_3a_awb_control_param *pControl_info);
void pp_3a_get_af_control(struct pp_3a_af_control_param *pControl_info);
void pp_3a_debug_read(void);


#ifdef __cplusplus
}
#endif

#endif /* PP_3A_USER_DD_H_ */
