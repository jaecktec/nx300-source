/**
 * @file    be.h
 * @brief   DRIMe4 User Level BayerEngine Device Driver Interfaces
 * @author  Yunmi Lee <ym4404.lee@samsung.com>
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

#ifndef __USER_DD_BE_H__
#define __USER_DD_BE_H__

#include "be_type.h"


#ifdef __cplusplus
extern "C" {
#endif


/*=========================================================
 * 			BAYER TOP PROGRAMMING INTERFACES
 ==========================================================*/
int be_open(void);
void be_close(void);
enum d4_be_error_code be_udd_sram_dma_set(struct bayer_sram_dma_setter info);
void be_udd_reset(void);
void be_udd_top_ip_reset(enum be_module bemodule);
void be_udd_top_base_reset(void);
void be_udd_top_clock_ctrl(enum be_clock_switch clk);
void be_udd_set_clock_frequency(unsigned int frequency);
/*===========================================================
 * 		BAYER TOP ISR REGISTRATION INTF (CALLBACK) LLS & AMHDR
 ===========================================================*/
int be_top_interrupt_callback_registration(enum be_interrupt_level ctrl_blk);
int be_top_interrupt_callback_deregistration(enum be_interrupt_level ctrl_blk);
int be_top_dmainterrupt_callback_deregistration(enum be_dma_intr_block ctrl_blk);
int be_wait_for_event_completion(struct be_hdrlls_completion_event ctrl);
/*=============================================================*/
void be_register_ip_interrupt(enum be_interrupt_level int_num);
void be_udd_top_isr_deregister_clbk(enum be_interrupt_level int_num);
/*===========================================================
 * 			BAYER TOP SG BLOCK PROGRAMMING INTF
 ===========================================================*/
enum d4_be_error_code be_udd_top_configure_sg_rdma(struct be_sg_dma_info *info);
enum d4_be_error_code be_udd_top_configure_sg_wdma(struct be_sg_dma_info *info);
void be_udd_sgdma_rgb_slope_set(int rgb, int slope);
void be_udd_sgdma_rgb_lowhit_set(int rgb, int lowth, int highth);
void be_udd_sgdma_rgb_lutoffset_set(int rgb, int lut, int offset);
void be_udd_sgdma_mlinear_set(unsigned int linear);
void be_udd_sgtop_lut_shift(enum be_ip_data_bit byr_bits);
/*=======================================================================
 VDMA REGISTER SETTING METHODS
 =======================================================================*/
void be_udd_vdma_set_write_port(int ch, int port, unsigned int addr, int stride,
		int bit_format);
void be_udd_vdma_set_write(int ch, unsigned int *addr, int stride,
		int bit_format);
void be_udd_vdma_set_read_port(int ch, int port, unsigned int addr, int stride,
		int bit_format);
void be_udd_vdma_set_read(int ch, unsigned int *addr, int stride,
				int bit_format);
void be_udd_reset_3dme_rdma(void);
/*======================================================================
 * STILL WAVELET NOISE REDCUTION UDD INTERFACE
 *======================================================================*/
enum d4_be_error_code bayer_reduce_still_noise(struct be_snr_info snr_info);
enum d4_be_error_code bayer_reduce_wavelet_noise(struct be_wavelet_info wavelt_info);
enum d4_be_error_code bayer_resize_wavelet(struct be_wavelet_info wavelt_info);
enum d4_be_error_code bayer_snr_morph(struct be_snr_morph morph_info);
enum d4_be_error_code bayer_snr_img_summation(struct be_lls_info lls_info);
enum d4_be_error_code bayer_snr_bilateral_filter(struct be_lls_info lls_info);
void be_udd_snr_set_sait_param(const unsigned int *param);
enum d4_be_error_code be_udd_wavelet_oneshot(struct be_wavelet_info *wletinfo);
/*======================================================================
 * SG UDD INTERFACES
 *======================================================================*/
enum d4_be_error_code bayer_sg_get_hdr_set_lmc(struct sg_hdr_cmd_info *sgcmdinfo);
enum d4_be_error_code bayer_sg_lls(struct sg_lls_cmd_info sgcmdinfo);
/* ====================================================================
 * Ghost Detection, Fail-Check & Feathering Weight Detection
 * ====================================================================*/
enum d4_be_error_code bayer_udd_detect_ghost(struct be_ghost_info ghostcmdinfo);
enum d4_be_error_code bayer_udd_ghost_failcheck(struct be_ghost_info ghostcmdinfo);
enum d4_be_error_code bayer_udd_feathering_weight_detect(struct be_ghost_info ghostcmdinfo);
enum d4_be_error_code bayer_udd_deghost_bayer_blend(struct be_ghost_info ghostcmdinfo);
/* ======================================================================
 * YCC BLENDING INTERFACE
 * ======================================================================*/
enum d4_be_error_code bayer_ycc_blend(struct be_ycc_blend_info yccblendinfo);
/* ======================================================================
 * LLS  (USED ONLY IN LLS PROGRAMMING)
 * =====================================================================*/
enum d4_be_error_code bayer_snr_bilateral_filtering(struct be_lls_info lls_info);
enum d4_be_error_code bayer_lls_bla(struct be_lls_info lls_info);
/*======================================================================*/
/*  		FME  		*/
/*======================================================================*/
void be_fme_window_config(struct be_fme_window_info *win_cfg);
void be_fme_end(void);
int be_fme_do(struct be_fme_data_info *data);
void be_fme_get_result(struct be_motion_vector *out, unsigned int debug);
int be_fme_initiate(unsigned int image_horizontal, unsigned int image_vertical);
void be_fme_searching_config(enum fme_search_config sch_cfg);
/*======================================================================*/
/*  		3DME		  */
/*======================================================================*/
int be_3dme_initiate( unsigned int image_horizontal, unsigned int image_vertical);
void be_3dme_end(void);
void be_3dme_window_config(struct be_3dme_window_info *cfg);
void be_3dme_searching_config(unsigned int win_num, unsigned int range_x, unsigned int range_y);
int be_3dme_do(struct be_3dme_data_info *data);
int be_3dme_get_result(struct be_3dme_result_info *out);
void be_3dme_kernel_test(void);

// add for manual LUT set
void SetManualLut( int manual, int deltaEv );

#ifdef __cplusplus
}
#endif


#endif /* __USER_DD_BE_H__ */

