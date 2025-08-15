/**
 * @file ipcs_submodule.h
 * @brief DRIMe4 IPCS Driver Interface header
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

#ifndef __U_IPCS_SUBMODULE_H__
#define __U_IPCS_SUBMODULE_H__

#include "ipcs_submodule_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * IPCS submodule Function define
 */
enum ipcs_param_error ipcs_lcac_param(struct ipcs_lcac *p_info);
enum ipcs_param_error ipcs_deknee_param(struct ipcs_deknee *p_info);
enum ipcs_param_error ipcs_line_crawl_param(struct ipcs_line_crawl *p_info);
enum ipcs_param_error ipcs_wb_param(struct ipcs_wb *p_info);
enum ipcs_param_error ipcs_cfai_param(struct ipcs_cfa *p_info);
enum ipcs_param_error ipcs_color_correction_param(struct ipcs_color_correction *p_info);
enum ipcs_param_error ipcs_rgb2ycc_param(struct ipcs_rgb2ycc *p_info);
enum ipcs_param_error ipcs_edge_extraction_param(struct ipcs_edge_extraction *p_info);
enum ipcs_param_error ipcs_edge_enhancement_param(struct ipcs_edge_enhancement *p_info);
enum ipcs_param_error ipcs_monochrome_param(struct ipcs_monochrome *p_info);
enum ipcs_param_error ipcs_saturation_correction_param(struct ipcs_saturation_correction *p_info);
enum ipcs_param_error ipcs_chm_converter_param(struct ipcs_chm_converter *p_info);
enum ipcs_param_error ipcs_chm_edge_param(struct ipcs_chm_edge *p_info);
enum ipcs_param_error ipcs_ycnr_booster_param(struct ipcs_ycnr_booster *p_info);
enum ipcs_param_error ipcs_ycnr_param(struct ipcs_ycnr *p_info);
enum ipcs_param_error ipcs_ycc2rgb_param(struct ipcs_ycc2rgb *p_info);
enum ipcs_param_error ipcs_pcse_sp_param(struct ipcs_pcse_sp_range *p_info);
enum ipcs_param_error ipcs_pcse_general_gain_param(struct ipcs_pcse_general_gain *p_info);
enum ipcs_param_error ipcs_pcse_gray_th_param(struct ipcs_pcse_gray_th *p_info);
enum ipcs_param_error ipcs_pcse_primary_gain_param(struct ipcs_pcse_primary_gain *p_info);
enum ipcs_param_error ipcs_gamut_mapping_param(struct ipcs_gamut_mapping *p_info);
enum ipcs_param_error ipcs_moire_param(struct ipcs_moire *p_info);
enum ipcs_param_error ipcs_ca_param(struct ipcs_ca *p_info);
enum ipcs_param_error ipcs_bnr_param(struct ipcs_bnr *p_info);
void ipcs_monochrome_set(enum ipcs_mono_sel sel);
//void ipcs_gamut_mapping_set(enum ipcs_gamut_mapping_sel sel);
void ipcs_gamut_mapping_set(enum ipcs_gamut_mapping_sel sel,
		enum ipcs_gamut_mapping_method_sel method);
void ipcs_ylut(unsigned short *p_lut);
void ipcs_chroma_lut(enum ipcs_chm_lut_sel sel, unsigned char *p_lut);
void ipcs_edge_lut(enum ipcs_edge_sel sel, unsigned char *p_lut);
void ipcs_ycnr_lut(unsigned char *p_lut);
void ipcs_tone_lut(unsigned short *p_lut);
void ipcs_3d_lut(enum ipcs_3d_lut_sel sel, unsigned short *p_lut);

enum ipcs_param_error ipcs_deknee_param_set(
		enum ipcs_deknee_bit kneein_bit, enum ipcs_deknee_bit kneeout_bit);
enum ipcs_param_error ipcs_deknee_manual_param_set(struct ipcs_deknee_manual *p_info);


#ifdef __cplusplus
}
#endif

#endif/* __U_IPCS_SUBMODULE_H__ */
