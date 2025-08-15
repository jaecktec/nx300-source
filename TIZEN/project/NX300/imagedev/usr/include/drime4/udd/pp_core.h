/**
 * @file pp_core.h
 * @brief DRIMe4 PP Core User Level Device Driver Interface Header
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

#ifndef PP_CORE_USER_DD_H_
#define PP_CORE_USER_DD_H_

#include <pp_core_type.h>

#ifdef __cplusplus
extern "C" {
#endif

int pp_core_open(void);
void pp_core_close(void);

/* PP Core Common Control Function */
void pp_core_init(struct pp_core_ctrl_info *info);
void pp_core_set_pp_clock(unsigned int clock_set);
void pp_core_off(void);

void pp_core_set_mode(enum pp_ctrl_mode mode);
void pp_core_set_ch_num(enum pp_ch_num ch_num);
void pp_core_set_bit_width(enum pp_bit_width bit_width);
void pp_core_set_bayer_type(enum pp_bayer_type type);

void pp_core_enable_ipcm_out(enum pp_onoff on_off);

int pp_core_common_lut_init(enum pp_core_lut_selection lut_sel, struct pp_core_lut_load_info *lut_init_info);
int pp_core_common_lut_update(enum pp_core_lut_selection lut_sel, struct pp_core_lut_load_info *lut_update_info);

int pp_core_start_lut_update(enum pp_core_lut_selection lut_sel, struct pp_core_lut_load_info *lut_update_info);
int pp_core_wait_lut_update(enum pp_core_lut_selection lut_sel, unsigned int timeout);

/* PP DMA Control Function */
int pp_wdma_1frmae_write(struct pp_wdma_info *wdma_info);
int pp_wdma_1frmae_secc_write(struct pp_wdma_secc_info *wdma_info);

void pp_wait_wdma_done(void);
void pp_wait_rdma_done(void);

int pp_wdma_set_info(struct pp_wdma_info *wdma_info);
int pp_wdma_set_secc_info(struct pp_wdma_secc_info *wdma_info);
void pp_wdma_start(void);

int pp_wdma_change_addr(unsigned int even_addr, unsigned int odd_addr);
int pp_wdma_change_secc_addr(struct pp_secc_addr_set *secc_addr);

int pp_rdma_set_info(struct pp_rdma_info *rdma_info);
int pp_rdma_set_secc_info(struct pp_rdma_secc_info *rdma_info);
void pp_rdma_start(void);

void pp_rw_dma_start(void);
void pp_wait_rw_dma_done(void);

int pp_rdma_change_addr(unsigned int even_addr, unsigned int odd_addr);
int pp_rdma_change_secc_addr(struct pp_secc_addr_set *secc_addr);

int pp_rdma_bit_shift_on(enum pp_bit_width bit_width);
void pp_rdma_bit_shift_off(void);

/* PP DMA Switching Matrix control */
int pp_dma_sm_set_priority(enum pp_dma_sm_selection selection, unsigned int priority);
int pp_dma_sm_set_req_threshold(enum pp_dma_sm_selection selection, unsigned int req_threshold);
int pp_dma_sm_set_wait_time(enum pp_dma_sm_selection selection,	unsigned int wait_time);
int pp_dma_sm_set_burst_size(enum pp_dma_sm_selection selection, unsigned int burst_size);
int pp_dma_sm_set_thread_id(enum pp_dma_sm_selection selection, unsigned int thread_id);

/* PP Core Sub-Block Control Function */
int  pp_core_hbr_set_info(struct pp_core_hbr_info *info);
void pp_core_hbr_onoff(enum pp_onoff on_off);

void pp_core_vbr_set_info(struct pp_core_vbr_info *info);
void pp_core_vbr_onoff(enum pp_onoff on_off);

int pp_core_obr_set_info(enum pp_core_obr_selection selection,	struct pp_core_area_set *area_set);
int pp_core_obr_get_info(enum pp_core_obr_selection selection,	struct pp_core_area_set *area_set);
void pp_core_obr_onoff(enum pp_core_obr_selection selection, enum pp_onoff on_off);

void pp_core_damp_set_info(struct pp_bayer_data_set *offset_set, struct pp_bayer_data_set *gain_set);
void pp_core_damp_onoff(enum pp_onoff on_off);

void pp_core_obd_set_info(enum pp_core_obd_selection selection,	struct pp_core_obd_info *info);
void pp_core_obd_onoff(enum pp_core_obd_selection selection, enum pp_onoff on_off);
void pp_core_obd_get_ob_data(enum pp_core_obd_selection selection, struct pp_bayer_data_set *ob_result);

void pp_core_ooc_set_info(enum pp_core_ooc_selection selection,	struct pp_core_ooc_info *info);
void pp_core_ooc_onoff(enum pp_core_ooc_selection selection, enum pp_onoff on_off);

void pp_core_knee_set_info(enum pp_core_knee_selection param_selection);
int pp_core_knee_set_manual_info(struct pp_core_knee_info *info);
void pp_core_knee_onoff(enum pp_onoff on_off);

int pp_core_dpc_lut_gen(struct pp_core_dpc_lut_gen_info *info);
void pp_core_dpc_set_info(struct pp_core_dpc_info *info);
void pp_core_dpc_onoff(enum pp_onoff on_off);
void pp_core_dpc_dynamic_set_info(struct pp_core_dpc_dynamic_info *info);
void pp_core_dpc_dynamic_onoff(enum pp_onoff on_off);

int pp_core_hrn_set_info(struct pp_core_hrn_info *info);
void pp_core_hrn_onoff(enum pp_onoff on_off);

void pp_core_cs_interpolation_lut_update(struct pp_core_cs_interpolation_lut_info *ctrl_info);
void pp_core_cs_set_info(struct pp_core_cs_info *info);
void pp_core_cs_onoff(enum pp_onoff on_off);

int pp_core_xys_lut_part_update(enum pp_core_xys_lut_selection lut_sel, struct pp_core_lut_load_info *lut_update_info);
void pp_core_xys_set_info(struct pp_core_xys_info *info);
void pp_core_xys_onoff(enum pp_onoff on_off);

void pp_core_smear_set_info(struct pp_core_smear_info *info);
void pp_core_smear_onoff(enum pp_onoff on_off);

void pp_core_bg_set_info(struct pp_core_bg_info *info);
void pp_core_bg_onoff(enum pp_onoff on_off);

void pp_core_vfpn_write_data(struct pp_core_vfpn_info *info);
void pp_core_vs_onoff(enum pp_onoff on_off);

/* MIPI DMA Block Function */
void mipi_dma_init(void);
void mipi_rdma_init(void);
void mipi_wdma_init(void);

int mipi_wdma_set_info(struct pp_wdma_info *wdma_info);
unsigned int mipi_wdma_start(enum pp_onoff wdma_en, enum pp_onoff sema_en);
int mipi_wdma_change_addr(unsigned int even_addr, unsigned int odd_addr);
void mipi_wdma_enable(enum pp_onoff onoff);

int mipi_rdma_set_info(struct pp_rdma_info *rdma_info);
void mipi_rdma_start(enum pp_onoff rdma_en, enum pp_onoff sema_en);
int mipi_rdma_change_addr(unsigned int even_addr, unsigned int odd_addr);
void mipi_rdma_enable(enum pp_onoff onoff);

void mipi_rw_dma_start(void);

void mipi_dma_hblank_set(unsigned int hb);

unsigned int mipi_wait_wdma_done(void);
void mipi_wait_rdma_done(void);
void mipi_wait_wdma_callback(void);
void mipi_wait_wdma_callback_clear(void);
void mipi_wait_rdma_callback(void);

#ifdef __cplusplus
}
#endif

#endif /* PP_CORE_USER_DD_H_ */
