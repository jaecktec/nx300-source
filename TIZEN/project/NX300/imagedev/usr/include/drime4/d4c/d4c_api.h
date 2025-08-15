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

#ifndef _D4C_API_H_
#define _D4C_API_H_

#include "d4c_top_type.h"
#include "d4c_ssif_type.h"
#include "d4c_dpc_type.h"
#include "d4c_pnr_type.h"
#include "d4c_af_type.h"
#include "d4c_mipi_type.h"
#include "d4c_common_type.h"
#include "d4c_efs_type.h"


/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/
struct d4c_ctrl_info {
	struct d4c_top_info top_param;
	struct d4c_image_info image_param;
	struct d4c_ssif_info ssif_param;
	struct d4c_dpc_info dpc_param;
	struct d4c_af_info af_param;
	struct d4c_pnr_info pnr_param;
	struct d4c_mipi_info mipi_param;
};

struct d4c_ctrl_io_info {
	struct ugpio_data *reset_ctrl_gpio;
	struct ugpio_data *spi_reset_ctrl_gpio;
	struct ugpio_data *dpc_req_gpio;
	struct ugpio_data *intr_gpio;
	struct spi_ch_data *spi_ctrl;
	unsigned int reset_pin;
	unsigned int spi_reset_pin;
	unsigned int dpc_req_pin;
	unsigned int intr_pin;
};

/******************************************************************************/
/*                             D4C API Prototype Define                                */
/******************************************************************************/
/************************************************************
* User Space Device Driver Open/Close
*************************************************************/
int d4c_open(struct d4c_ctrl_io_info *d4c_ctrl_io_param);
void d4c_close(void);

/************************************************************
* Interrupt Control
*************************************************************/
void d4c_intr_enable(enum d4c_intr d4c_block, void (*callback)(void));
void d4c_intr_disable(enum d4c_intr d4c_block);
void d4c_intr_all_disable(void);

/************************************************************
*  SW/HW Reset
*  SSIF RX Reset Assert/Release
*************************************************************/
void d4c_sw_reset(enum top_sw_reset reset);
void d4c_sytem_reset(void);
void d4c_ssif_rx_sw_reset_assert(void);
void d4c_ssif_rx_sw_reset_release(void);

/************************************************************
*  d4c init/deinit
*************************************************************/
void d4c_init(struct d4c_ctrl_info *d4c_param, int af_tunning_param_config_enable);
void d4c_deinit(void);
void d4c_path_config(struct d4c_top_ctrl_info *top_param);

/************************************************************
*  D4C SSIF userspace device driver
*************************************************************/
void d4c_ssif_image_size_config(struct d4c_image_info *image);
void d4c_ssif_rx_int_mask_config(enum ssif_rx_int_src int_src, enum ssif_int_mask int_mask);
void d4c_ssif_tx_int_mask_config(enum ssif_tx_int_src int_src, enum ssif_int_mask int_mask);

/************************************************************
*  D4C MIPI userspace device driver
*************************************************************/
void d4c_mipi_tx_init(struct d4c_mipi_info *mipi_param);
void d4c_mipi_rx_init(struct d4c_mipi_info *mipi_param);
void d4c_mipi_csim_int_mask_config(enum d4c_mipi_csim_int_src int_src, enum d4c_mipi_int_mask int_mask);
void d4c_mipi_csis_int_mask_config(enum d4c_mipi_csis_int_src int_src, enum d4c_mipi_int_mask int_mask);
void d4c_mipi_tx_image_update(struct d4c_mipi_info *mipi_param);
void d4c_mipi_rx_image_update(struct d4c_mipi_info *mipi_param);
void d4c_mipi_disable(void);

/************************************************************
*  D4C DPC userspace device driver
*************************************************************/
void d4c_dpc_ctrl_config(struct d4c_dpc_ctrl_info *ctrl_param);
void d4c_dpc_image_size_config(unsigned int width, unsigned int height);
void d4c_dpc_ob_config(struct d4c_dpc_ob_info *ob_param);
void d4c_dpc_af_config(struct d4c_dpc_af_info *dpc_af_param);
void d4c_dpc_enable_config(enum dpc_op_mode op_mode);
void d4c_dpc_lut_reload_enable_config(enum manual_reload_onoff enable);

/************************************************************
*  D4C AF userspace device driver
*************************************************************/
void d4c_af_single_roi_config(struct d4c_af_roi_info *af_roi);
void d4c_af_filter_config(struct d4c_af_filter_info * filter_param);
void d4c_af_shading_live_config(struct d4c_af_shad_sub_info * shad_param);
void d4c_af_shading_still_config(struct d4c_af_shad_still_info * shad_param);
void d4c_af_shading_live_H1_config(unsigned int *h1_param, unsigned int *h2_param);
void d4c_af_shading_live_V_config(unsigned int *vl1_param, unsigned int *vl2_param, unsigned int *vr1_param, unsigned int *vr2_param);
void d4c_af_shading_live_C_config(unsigned int *c1_param, unsigned int *c2_param);
void d4c_af_shading_live_H2_config(unsigned int *h2_1_param, unsigned int *h2_2_param);
void d4c_af_shading_still_H1_config(unsigned int *h1_param, unsigned int *h2_param);
void d4c_af_shading_still_V_config(unsigned int *vl1_param, unsigned int *vl2_param, unsigned int *vr1_param, unsigned int *vr2_param);
void d4c_af_shading_still_C_config(unsigned int *c1_param, unsigned int *c2_param);
void d4c_af_shading_still_H2_config(unsigned int *h2_1_param, unsigned int *h2_2_param);


/************************************************************
*  D4C EFS userspace device driver
*************************************************************/
void d4c_efs_clock_enable(enum top_clk_gate_ctrl efs_clock_enable);
void d4c_efs_config_init(struct d4c_efs_info *efs_init_param);

void d4c_efs_mode_config(struct d4c_efs_mode *efs_param);
void d4c_hdr_mode_config(struct d4c_hdr_mode *hdr_param);
void d4c_mfs_mode_config(struct d4c_mfs_mode *mfs_param);
void d4c_mfs_shutter_speed_config(unsigned int speed);
void d4c_efs_data_config(struct d4c_efs_data *param);

void d4c_efs_mode_config_get(struct d4c_efs_mode *efs_param);
void d4c_hdr_mode_config_get(struct d4c_hdr_mode *hdr_param);
void d4c_mfs_mode_config_get(struct d4c_mfs_mode *mfs_param);
unsigned int d4c_mfs_shutter_speed_config_get(void);
void d4c_efs_data_config_get(struct d4c_efs_data *param);

/************************************************************
*  d4c register write/read
*************************************************************/
void d4c_write(unsigned int addr, unsigned int val);
unsigned int d4c_read(unsigned int addr);
void d4c_burst_write(unsigned int addr, unsigned int *buf, unsigned int byte_num);
void d4c_pipe_read(unsigned int addr, unsigned int *buf, unsigned int word_num);

#endif /* _D4C_API_H_ */


