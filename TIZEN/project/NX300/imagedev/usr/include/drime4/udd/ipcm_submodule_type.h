/**
 * @file ipcm_submodule_type.h
 * @brief DRIMe4 IPCM Interface structure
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

#ifndef __U_IPCM_SUBMODULE_TYPE_H__
#define __U_IPCM_SUBMODULE_TYPE_H__

/**
 * IPCM paramter Error return define
 */
enum ipcm_param_error {
	IPCM_OK, /**< return OK */
	IPCM_NG, /**< unknown error */
	IPCM_INVALID_PARAM, /**< wrong parameter setting */
};

/**
 * IPCM white balance parameter enable select
 */
enum ipcm_wb_enum {
	IPCM_OFST, /**< Optical Black */
	IPCM_GAIN /**< White Balance Gain */
};

/**
 * IPCM white balance parameter
 */
struct ipcm_wb {
	enum ipcm_wb_enum sel; /**< OFST, GAIN select */
	unsigned int rr; /**< White Balance RR */
	unsigned int gr; /**< White Balance GR */
	unsigned int gb; /**< White Balance GB */
	unsigned int bb; /**< White Balance BB */
};

/**
 * IPCM Color Filter Array Interpolation parameter
 */
struct ipcm_cfa {
	unsigned long int_mag_th; /**< R,B 정보를 사용하는 정도  */
	unsigned long dir3_weight; /**< 1차 미분과 2차미분의 비율  */
};

/**
 * IPCM Edge Process parameter enable select
 */
enum ipcm_edge_sel {
    IPCM_EDGE_A, /**< edge A */
    IPCM_EDGE_B  /**< edge B */
};

/**
 * IPCM Edge Extraction parameter
 */
struct ipcm_edge_extraction {
	enum ipcm_edge_sel sel; /**< EDGE_A, EDGE_B select */
	unsigned int a_bpf_indx; /**< edge A BPF */
	unsigned int b_bpf_indx; /**< edge B BPF */
	unsigned int b_lpf_indx; /**< edge B LPF */
	unsigned int b_sft; /**< edge B NR range */
	unsigned int b_clp; /**< edge B NR gain*/
};

/**
 * IPCM Edge Eenhancement parameter
 */
struct ipcm_edge_enhancement {
	unsigned int coring; /**< coring threshold */
	unsigned int limit_hi; /**< Max edge clip level */
	unsigned int limit_lo; /**< min edge clip level */
	unsigned int gain_plus; /**< plus edge gain */
	unsigned int gain_minus; /**< minus edge gain */
	unsigned int shift; /**< edge gain lut range set */
};

/**
 * IPCM Color Correction parameter
 */
struct ipcm_color_correction {
	unsigned int col_mat[9]; /**< MAT[0] ~ MAT[8] */
};

/**
 * IPCM RGB2YCC parameter enable select
 */
enum ipcm_rgb2ycc_eum {
	IPCM_CHM_SUP_BRIGHT, /**< bright chroam suppression */
	IPCM_CHM_MAT, /**<  color, saturation matrix*/
	IPCM_CHM_SUP_DARK, /**< dark chroma suppression */
	IPCM_YCC_MAT /**< RGB to YCC */
};

/**
 * IPCM RGB2YCC parameter
 */
struct ipcm_rgb2ycc {
	enum ipcm_rgb2ycc_eum sel; /**< CHM_SUP_BRIGHT, CHM_MAT, CHM_SUP_DARK, YCC_MAT select */
	unsigned int chm_sup_sub; /**< bright chroma suppression */
	unsigned int chm_sup_gain; /**< bright chroma suppression gain */
	unsigned int chm_sup_th_dark; /**< dark chroma suppression */
	unsigned int chm_sup_gain_dark; /**< dark chroma suppression gain */
	unsigned int chm_sup_gain_dark_sat; /**< dark chroma suppression 채도 보정 gain */
	unsigned int chm_mat[4]; /**< color, saturation 변환  Matrix */
	unsigned int ycc_mat[9]; /**< RGB to YCC Matrix */
};

/**
 * IPCM Chroma Suppless & Edge Addition parameter
 */
struct ipcm_chm_edge {
	unsigned int chm_edge_th; /**< EDGE chroma suppression */
	unsigned int chm_edge_gain; /**< EDGE chroma suppression gain */
};

/**
 * IPCM Saturation Correction parameter
 */
struct ipcm_saturation_correction {
	unsigned int chm_mat2[4]; /**< Matrix 0 ~ 3 */
};

/**
 * IPCM CNR Booster parameter
 */
struct ipcm_ycnr_booster {
	unsigned int cbrange; /**< CNR Booster CB */
	unsigned int crrange; /**< CNR Booster CR */
};

/**
 * IPCM YCNR Block parameter enable select
 */
enum ipcm_ycnr_enum {
	IPCM_YNR, /**< YNR function */
	IPCM_CNR /**< CNR function */
};

enum ipcm_liveview_pcse_sel {
	LIVEVIEW_PCSE_TOP_SW,	/**< Turn on/off PCSE Top switch */

	LIVEVIEW_PCSE_GSHC_SW, /**< PCSE Global Saturation & Hue Control(GSHC) Sub Top switch */
	LIVEVIEW_PCSE_GHC_SP_SW, /**< PCSE GHC switch */
	LIVEVIEW_PCSE_GSC_SP_SW, /**< PCSE GSC switch */
	LIVEVIEW_PCSE_PSHC_SW, /**< PCSE Primary Color Saturation & Hue Control(PSHC) Sub Top switch */
	LIVEVIEW_PCSE_PHC_SP_SW, /**< PCSE PHC switch */
	LIVEVIEW_PCSE_PSC_SP_SW, /**< PCSE PSC switch */
	LIVEVIEW_PCSE_SE_SW	/**< PCSE Skin Enahancement(SE) Sub Top switch */
};

/**
 * IPCM YCNR Parameter
 */
struct ipcm_ycnr {
	enum ipcm_ycnr_enum sel; /**< ynr, cnr select */
	unsigned int ynr_center; /**< ynr 성능 조절  */
	unsigned int ynr_power; /**< ynr 성능 조절 */
	unsigned int ynr_ygain; /**< ynr gain */
	unsigned int cnr_power; /**< cnr 성능 조절 */
	unsigned int cntbl[32]; /**< cnr table */
};

/**
 * IPCM Primary Color Saturation Enhancement(PCSE) Skin Protection(SP) parameter enable select
 */
enum ipcm_pcse_enum {
	IPCM_HUE, /**< Hue */
	IPCM_SATURATION /**< Saturation */
};

/**
 * IPCM Primary Color Saturation Enhancement(PCSE) Skin Protection(SP) Range paramter
 */
struct ipcm_pcse_sp_range {
	enum ipcm_pcse_enum sel; /**< HUE, SATURATION select */
	unsigned int min1; /**< Minimum1 Control Range */
	unsigned int min2; /**< Minimum2 Control Range */
	unsigned int max1; /**< Maximum1 Control Range */
	unsigned int max2; /**< Maximum2 Control Range */
};

/**
 * IPCM Global Saturation Hue Control(GSHC), Skin Color Enhancement(SE) parameter enable select
 */
enum ipcm_general_enum {
	IPCM_GSHC, /**< GSHC general gain */
	IPCM_SE /**< skin enhancement gain */
};

/**
 * IPCM Global Saturation Hue Control(GSHC), Skin Color Enhancement(SE) parameter
 */
struct ipcm_pcse_general_gain {
	enum ipcm_general_enum sel; /**< GSHC, SE select */
	unsigned int ghc_hue_gain; /**< GSHC General Hue Gain */
	unsigned int gsh_sat_gain; /**< GSHC General Saturation Gain */
	unsigned int se_hue_gain; /**< Skin color Hue Control Gain */
	unsigned int se_sat_gain; /**< Skin color Saturation Enahancement Gain */
};

/**
 * IPCM Primary Color Saturation Enhancement(PCSE) Gray Protection parameter enable select
 */
enum ipcm_pcse_gray_enum {
	IPCM_PRIMARY, /**< Primay color Saturation & Hue Control */
	IPCM_GENERAL /**< General Saturation & Hue Control */
};

/**
 * IPCM Primary Color Saturation Enhancement(PCSE) Gray Protection Range paramter
 */
struct ipcm_pcse_gray_th {
	enum ipcm_pcse_gray_enum sel; /**< PRIMARY, GENERAL select */
	unsigned int min; /**< Minimum : Threshold Whether input Saturation is in the Gray Region Control Range */
	unsigned int max; /**< Maximum : Threshold Whether input Saturation is in the Gray Region Control Range */
};

/**
 * IPCM Primary Color Saturation Enhancement(PCSE) Primary saturation Enhance Gain parameter enable select
 */
enum ipcm_pcse_primary_enum {
	IPCM_PHC_PGAIN, /**< Primay color Saturation & Hue Control(PSHC) Module, Skin Protection on Hue Enhancement */
	IPCM_PSC_PGAIN /**< Primay color Saturation & Hue Control(PSHC) Module, Skin Protection on Saturation Enhancement */
};

/**
 * IPCM Primary Color Saturation Enhancement(PCSE) Primary Color saturation Enhance Gain parameter
 */
struct ipcm_pcse_primary_gain {
	enum ipcm_pcse_primary_enum sel; /**< PHC_PGAIN, PSC_PGAIN select */
	unsigned int r; /**< Red */
	unsigned int g; /**< Green */
	unsigned int b; /**< Blue */
	unsigned int c; /**< Cyan */
	unsigned int m; /**< Magenta */
	unsigned int y; /**< Yellow */
	unsigned int o; /**< Orange */
	unsigned int cg; /**< Cyan-Green */
	unsigned int v; /**< Violet */
	unsigned int yg; /**< Yellow-Green */
	unsigned int cb; /**< Cyan-Blue */
	unsigned int p; /**< Purple */
};

/**
 * IPCM YCC to RGB parameter
 */
struct ipcm_ycc2rgb {
	unsigned int mtrx[9]; /**< ycc to rgb matrix */
};

/**
 * IPCM Gamut Mapping parameter
 */
struct ipcm_gamut_mapping {
	unsigned int gm_method; /**< Gamut mapping method selection */
	unsigned int max_l; /**< Gamut mapping MAX_L */
	unsigned int max_u; /**< Gamut mapping MAX_U */
	unsigned int limit; /**< Gamut mapping LIMIT */
	unsigned int delta[4]; /**< Gamut mapping DELTA */
	unsigned int k[4]; /**< Gamut mapping K */
};

/**
 * IPCM Gamut Mapping parameter enable select
 */
enum ipcm_gamut_mapping_sel {
    IPCM_S_RGB, /**< Target Gammut sRGB */
    IPCM_XV_YCC /**< Target Gammut xvYCC */
};

/**
 * IPCM Gamut Mapping Method select
 */
enum ipcm_gamut_mapping_method_sel {
    IPCM_CLIP = 1, /**< Clip method */
    IPCM_AGM = 2/**< AGM algorithm method */
};

/**
 * IPCM Chroma Space Converter parameter
 */
struct ipcm_chm_converter {
	unsigned int col_sel[3]; /**< YCC Chroma sapce change */
};

/**
 * IPCM Monochrome Block parameter
 */
struct ipcm_monochrome {
	unsigned int cb; /**< Monochrome Cb */
	unsigned int cr; /**< Monochrome Cr */
	unsigned int r_gain; /**< Monochrome Red Gain */
	unsigned int g_gain; /**< Monochrome Green Gain */
	unsigned int b_gain; /**< Monochrome Blue Gain */
};

/**
 * IPCM Monochrome parameter enable select
 */
enum ipcm_mono_sel {
	IPCM_MONO, /**< Monochrome */
	IPCM_SEPIA /**< Sepia */
};

/**
 * IPCM Chroma Lut table enable select
 */
enum ipcm_chm_lut_sel {
	IPCM_ORANGE_TBL, /**< Orange chroma gain lut */
	IPCM_CYAN_TBL, /**< Cyan chroma gain lut */
};


/**
 * IPCM Fade in / out color
 */
enum ipcm_fade_color {
	IPCM_FADE_BLACK, /**< black */
	IPCM_FADE_WHITE /**< white */
};


/**
 * IPCM Fade in / out parameter
 */
struct ipcm_fade_inout {
	enum ipcm_fade_color WorB; /**< White or Black 1:White, 0:Black */
	unsigned int fade_step; /**< fade in/out step(speed) */
};


#endif   /* __U_IPCM_SUBMODULE_TYPE_H__ */

