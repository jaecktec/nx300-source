/**
 * @file    ipcm.h
 * @brief   ipcm device driver header file
 * @author  TaeWook Nam <tw.nam@samsung.com>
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

#ifndef __U_IPCM_H__
#define __U_IPCM_H__

#include "ipcm_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Module Open & Close */
enum ipcm_op_error ipcm_open(void);
enum ipcm_op_error ipcm_close(void);
void ipcm_reset_open_count(void);
void ipcm_print_open_tid_list(void);
int ipcm_get_open_count(void);

enum ipcm_op_error ipcm_init(void);

enum ipcm_op_error ipcm_clk_set_rate(unsigned int clk_rate);

enum ipcm_op_error ipcm_start_liveview(
	struct ipcm_liveview_info *liveview_info);
enum ipcm_op_error ipcm_stop_liveview(void);

enum ipcm_op_error ipcm_start_quickview(
	struct ipcm_liveview_info *quickview_info);
enum ipcm_op_error ipcm_stop_quickview(void);

enum ipcm_op_error ipcm_normal_resize(
	struct ipcm_normal_rsz_info *rsz_info);
enum ipcm_op_error ipcm_combi_resize(
	struct ipcm_combi_rsz_info *rsz_info);

enum ipcm_op_error ipcm_change_in_addr(
	struct ipcm_ycc_addr_info *info, unsigned int physical_use);
enum ipcm_op_error ipcm_change_out_addr(
	struct ipcm_ycc_addr_info *info, unsigned int physical_use);

enum ipcm_op_error ipcm_change_nlc_in_addr(
	struct ipcm_nlc_addr_info *info, unsigned int physical_use);
enum ipcm_op_error ipcm_change_nlc_out_addr(
	struct ipcm_nlc_addr_info *info, unsigned int physical_use);

enum ipcm_op_error ipcm_change_liveview_input_channel(enum ipcm_input_ch ch);

enum ipcm_op_error ipcm_setup_ldcm(struct ldcm_config *ldc_config);
enum ipcm_op_error ipcm_start_ldcm_frame(void);
enum ipcm_op_error ipcm_start_ldcm_tile(int tile_idx);
enum ipcm_op_error ipcm_stop_ldcm(void);

enum ipcm_op_error ipcm_start_md(struct ipcm_md_op_param *info);
enum ipcm_op_error ipcm_stop_md(void);
void ipcm_md_sw_reset();
void ipcm_md_internal_osd_on(void);
void ipcm_md_internal_osd_off(void);
enum ipcm_op_error ipcm_md_wait_result(struct ipcm_md_info *md_info);
void ipcm_md_get_osd_draw_info(struct ipcm_md_op_param *op_info,
	struct ipcm_md_info *md_info, struct ipcm_md_osd_draw_info *osd_info);

int ipcm_get_ipcm_fd();

enum ipcm_op_error ipcm_set_dma_waittime(enum ipcm_dma_idx dma_idx,
				unsigned int wait_time);
enum ipcm_op_error ipcm_set_dma_thread_id(enum ipcm_dma_idx dma_idx,
				unsigned char thread_id);
enum ipcm_op_error ipcm_enable_dma_moa(enum ipcm_dma_idx dma_idx,
				unsigned char moa_length);
enum ipcm_op_error ipcm_disable_dma_moa(enum ipcm_dma_idx dma_idx);


#ifdef __cplusplus
}
#endif

#endif /* __U_IPCM_H__ */
