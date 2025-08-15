/**
 * @file    ipcm_submodule.h
 * @brief   DRIMe4 IPCM Driver Interface header
 *
 * @author Hyejin Kim <hyejin0506.kim@samsung.com>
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
 *
 */

#if 1

#ifndef __U_IPCM_SUBMODULE_H__
#define __U_IPCM_SUBMODULE_H__

#include "ipcm_submodule_type.h"


#ifdef __cplusplus
extern "C" {
#endif

/*
 * IPCM submodule Function define
 */
enum ipcm_param_error ipcm_wb_param(struct ipcm_wb *p_info);
enum ipcm_param_error ipcm_cfai_param(struct ipcm_cfa *p_info);
enum ipcm_param_error ipcm_color_correction_param(struct ipcm_color_correction *p_info);
enum ipcm_param_error ipcm_rgb2ycc_param(struct ipcm_rgb2ycc *p_info);
enum ipcm_param_error ipcm_ycc2rgb_param(struct ipcm_ycc2rgb *p_info);
enum ipcm_param_error ipcm_gamut_mapping_param(struct ipcm_gamut_mapping *p_info);
enum ipcm_param_error ipcm_ycnr_booster_param(struct ipcm_ycnr_booster *p_info);
enum ipcm_param_error ipcm_ycnr_param(struct ipcm_ycnr *p_info);
enum ipcm_param_error ipcm_edge_extraction_param(struct ipcm_edge_extraction *p_info);
enum ipcm_param_error ipcm_edge_enhancement_param(struct ipcm_edge_enhancement *p_info);
enum ipcm_param_error ipcm_chm_edge_param(struct ipcm_chm_edge *p_info);
enum ipcm_param_error ipcm_saturation_correction_param(struct ipcm_saturation_correction *p_info);
enum ipcm_param_error ipcm_pcse_sp_param(struct ipcm_pcse_sp_range *p_info);
enum ipcm_param_error ipcm_pcse_general_gain_param(struct ipcm_pcse_general_gain *p_info);
enum ipcm_param_error ipcm_pcse_gray_th_param(struct ipcm_pcse_gray_th *p_info);
enum ipcm_param_error ipcm_pcse_primary_gain_param(struct ipcm_pcse_primary_gain *p_info);
enum ipcm_param_error ipcm_chm_converter_param(struct ipcm_chm_converter *p_info);
enum ipcm_param_error ipcm_monochrome_param(struct ipcm_monochrome *p_info);
void ipcm_ycnr_lut(unsigned char *p_lut);
//void ipcm_gamut_mapping_set(enum ipcm_gamut_mapping_sel sel);
void ipcm_gamut_mapping_set(enum ipcm_gamut_mapping_sel sel,
		enum ipcm_gamut_mapping_method_sel method);
void ipcm_monochrome_set(enum ipcm_mono_sel sel);
void ipcm_edge_lut(unsigned char *p_lut);
void ipcm_ylut(unsigned char *p_lut);
void ipcm_chroma_lut(enum ipcm_chm_lut_sel sel, unsigned char *p_lut);

void ipcm_tone_lut(unsigned char *p_lut);

void ipcm_fade_in_start(struct ipcm_fade_inout *param);
void ipcm_fade_out_start(struct ipcm_fade_inout *param);

void ipcm_liveview_chroma_lut_on(void);
void ipcm_liveview_chroma_lut_off(void);
void ipcm_liveview_edge_nr_on(void);
void ipcm_liveview_edge_nr_off(void);
void ipcm_liveview_gamut_mapping_on(void);
void ipcm_liveview_gamut_mapping_off(void);
void ipcm_liveview_monochrome_on(void);
void ipcm_liveview_monochrome_off(void);
void ipcm_liveview_negaposi_on(void);
void ipcm_liveview_negaposi_off(void);
void ipcm_liveview_pcse_on(enum ipcm_liveview_pcse_sel sel);
void ipcm_liveview_pcse_off(enum ipcm_liveview_pcse_sel sel);
void ipcm_liveview_ycnr_on(void);
void ipcm_liveview_ycnr_off(void);


#ifdef __cplusplus
}
#endif

#endif

#endif   /* __U_IPCM_SUBMODULE_H__ */

