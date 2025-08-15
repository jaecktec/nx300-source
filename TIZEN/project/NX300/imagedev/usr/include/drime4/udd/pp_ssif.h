/**
 * @file pp_ssif.h
 * @brief DRIMe4 PP SSIF User Level Device Driver Interface Header
 * @author DeokEun Cho <de.cho@samsung.com>, Sunghoon Kim <bluesay.kim@samsung.com>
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

#ifndef PP_SSIF_USER_DD_H_
#define PP_SSIF_USER_DD_H_

#include <pp_ssif_type.h>

#ifdef __cplusplus
extern "C" {
#endif

int pp_ssif_open(void);
void pp_ssif_close(void);

/* PP SSIF Control Functions */

void pp_ssif_init(void);
void pp_ssif_off(void);

void pp_ssif_sw_reset(void);
void pp_ssif_set_cntl_info(struct pp_ssif_cntl_val *ssifcntlval);
void pp_ssif_set_ssg_info(struct pp_ssif_ssg_val *ssifssgval);
void pp_ssif_set_seial_if_info(struct pp_ssif_serial_if_val *ssifseriifval);
void pp_ssif_set_asff_info(struct pp_ssif_asff_val *ssifasffval);
void pp_ssif_set_bayform_info(struct pp_ssif_bayform_val *ssifbayformval);
void pp_ssif_set_vs_info(struct pp_ssif_vs_val *ssifvrval);
void pp_ssif_set_outcntl_info(struct pp_ssif_outcntl_val *outcntlval);

void pp_ssif_set_interrupt_enable(enum ssif_interrupt_selection selection, enum ssif_onoff onoff);
void pp_ssif_set_user_defined_interrupt_info(enum ssif_user_defined_int_selection selection, struct pp_ssif_user_defined_int_info *info);
void pp_ssif_wait_interrupt(enum ssif_interrupt_selection selection);

void pp_ssif_set_sensor_clock(unsigned int clock_set);
void pp_ssif_output_mask_onoff(enum ssif_onoff onoff);
void pp_ssif_pwm_set(struct pp_ssif_pwm_val *set_pwm_val);

void pp_ssif_vd_delay(unsigned int delay_num);
void pp_ssif_set_delay(unsigned int value);

void pp_ssif_reg_update_timing(enum ssif_onoff onoff);

/**< SubLVDS Control Functions */
void sub_lvds_set_info(struct sub_lvds_info *info);
void sub_lvds_onoff(enum ssif_onoff onoff);

/**< MIPI Control Functions*/
void mipi_rx_ctrl0_set(struct mipi_rx_ctrl0_val ctrl0);
void mipi_rx_ctrl1_set(struct mipi_rx_ctrl1_val ctrl1);
void mipi_tx_ctrl0_set(struct mipi_tx_ctrl0_val ctrl0);
void pp_ssif_mipi_set(void);

#ifdef __cplusplus
}
#endif

#endif /* PP_SSIF_USER_DD_H_ */
