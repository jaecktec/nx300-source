/**
 * @file ipcs_submodule_type.h
 * @brief DRIMe4 IPCS Interface structure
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

#ifndef __U_IPCS_SUBMODULE_TYPE_H__
#define __U_IPCS_SUBMODULE_TYPE_H__

/**
 * IPCS paramter Error return define
 */
enum ipcs_param_error {
	IPCS_OK, /**< return OK */
	IPCS_NG, /**< unknown error */
	IPCS_INVALID_PARAM, /**< wrong parameter setting */
};

/**
 * IPCS white balance parameter enable select
 */
enum ipcs_wb_enum {
	IPCS_OFST, /**< Optical Black */
	IPCS_GAIN /**< White Balance Gain */
};

/**
 * IPCS white balance parameter
 */
struct ipcs_wb {
	enum ipcs_wb_enum sel; /**< OFST, GAIN, select */
	unsigned int rr; /**< White Balance RR */
	unsigned int gr; /**< White Balance GR */
	unsigned int gb; /**< White Balance GB */
	unsigned int bb; /**< White Balance BB */
};

/**
 * IPCS Color Filter Array Interpolation parameter
 */
struct ipcs_cfa {
	unsigned long int_mag_th; /**< R,B     */
	unsigned long dir3_weight; /**< 1  2   */
};

/**
 * IPCS Edge Process parameter enable select
 */
enum ipcs_edge_sel {
	IPCS_EDGE_A,	/**< EDGE A */
	IPCS_EDGE_B	/**< EDGE B */
};

/**
 * IPCS Edge Extraction parameter
 */
struct ipcs_edge_extraction {
	enum ipcs_edge_sel sel; /**< EDGE_A, EDGE_B select */
	unsigned int a_bpf_indx; /**< edge A BPF */
	unsigned int b_bpf_indx; /**< edge B BPF */
	unsigned int b_lpf_indx; /**< edge B LPF */
	unsigned int b_sft; /**< edge B NR range */
	unsigned int b_clp; /**< edge B NR gain*/
};

/**
 * IPCS Edge Eenhancement parameter
 */
struct ipcs_edge_enhancement {
	enum ipcs_edge_sel sel; /**< EDGE_A, EDGE_B select */
	unsigned int coring; /**< coring threshold */
	unsigned int limit_hi; /**< Max edge clip level */
	unsigned int limit_lo; /**< min edge clip level */
	unsigned int gain_plus; /**< plus edge gain */
	unsigned int gain_minus; /**< minus edge gain */
	unsigned int shift; /**< edge gain lut range set */
};

/**
 * IPCS Color Correction parameter
 */
struct ipcs_color_correction {
	unsigned int col_mat[9]; /**< MAT[0] ~ MAT[8] */
};

/**
 * IPCS RGB2YCC parameter enable select
 */
enum ipcs_rgb2ycc_enum {
	IPCS_CHM_SUP_BRIGHT, /**< bright chroam suppression */
	IPCS_CHM_MAT, /**<  color, saturation matrix*/
	IPCS_CHM_SUP_DARK, /**< dark chroma suppression */
	IPCS_YCC_MAT /**< RGB to YCC */
};

/**
 * IPCS RGB2YCC parameter
 */
struct ipcs_rgb2ycc {
	enum ipcs_rgb2ycc_enum sel; /**< CHM_SUP_BRIGHT, CHM_MAT, CHM_SUP_DARK, YCC_MAT select */
	unsigned int chm_sup_sub; /**< bright chroma suppression */
	unsigned int chm_sup_gain; /**< bright chroma suppression gain */
	unsigned int chm_sup_th_dark; /**< dark chroma suppression */
	unsigned int chm_sup_gain_dark; /**< dark chroma suppression gain */
	unsigned int chm_sup_gain_dark_sat; /**< dark chroma suppression   gain */
	unsigned int chm_mat[4]; /**< color, saturation   Matrix */
	unsigned int ycc_mat[9]; /**< RGB to YCC Matrix */
};

/**
 * IPCS Chroma Suppless & Edge Addition parameter
 */
struct ipcs_chm_edge {
	unsigned int chm_edge_th; /**< EDGE chroma suppression */
	unsigned int chm_edge_gain; /**< EDGE chroma suppression gain */
};

/**
 * IPCS Saturation Correction parameter
 */
struct ipcs_saturation_correction {
	unsigned int chm_mat2[4]; /**< Matrix 0 ~ 3 */
};

/**
 * IPCS CNR Booster parameter
 */
struct ipcs_ycnr_booster {
	unsigned int cbrange; /**< CNR Booster CB */
	unsigned int crrange; /**< CNR Booster CR */
};

/**
 * IPCS YCNR parameter enable select
 */
enum ipcs_ycnr_enum {
	IPCS_YNR, /**< YNR function */
	IPCS_CNR /**< CNR function */
};

/**
 * IPCS YCNR Parameter
 */
struct ipcs_ycnr {
	enum ipcs_ycnr_enum sel; /**< YNR, CNR select */
	unsigned int ynr_size; /**< ynr base size */
	unsigned int ynr_power; /**< ynr   */
	unsigned int ynr_ygain; /**< ynr gain */
	unsigned int cnr_size; /**< cnr base size */
	unsigned int cnr_chmth; /**< cnr   */
	unsigned int cnr_limit; /**< cnr  limiter */
	unsigned int cnr_ccor; /**< cnr   limiter */
	unsigned int cnr_power; /**< cnr   */
};

/**
 * IPCS Primary Color Saturation Enhancement(PCSE) Skin Protection(SP) parameter enable select
 */
enum ipcs_pcse_enum {
	IPCS_HUE, /**< Hue */
	IPCS_SATURATION /**< Saturation */
};

/**
 * IPCS Primary Color Saturation Enhancement(PCSE) Skin Protection(SP) Range paramter
 */
struct ipcs_pcse_sp_range {
	enum ipcs_pcse_enum sel; /**< HUE, SATURATION select */
	unsigned int min1; /**< Minimum1 Control Range */
	unsigned int min2; /**< Minimum2 Control Range */
	unsigned int max1; /**< Maximum1 Control Range */
	unsigned int max2; /**< Maximum2 Control Range */
};

/**
 * IPCS Global Saturation Hue Control(GSHC), Skin Color Enhancement(SE) parameter enable select
 */
enum ipcs_general_enum {
	IPCS_GSHC, /**< GSHC general gain */
	IPCS_SE /**< skin enhancement gain */
};

/**
 * IPCS Global Saturation Hue Control(GSHC), Skin Color Enhancement(SE) parameter
 */
struct ipcs_pcse_general_gain {
	enum ipcs_general_enum sel; /**< GSHC, SE select */
	unsigned int ghc_hue_gain; /**< GSHC General Hue Gain */
	unsigned int gsh_sat_gain; /**< GSHC General Saturation Gain */
	unsigned int se_hue_gain; /**< Skin color Hue Control Gain */
	unsigned int se_sat_gain; /**< Skin color Saturation Enahancement Gain */
};

/**
 * IPCS Primary Color Saturation Enhancement(PCSE) Gray Protection parameter enable select
 */
enum ipcs_pcse_gray_enum {
	IPCS_PRIMARY, /**< Primay color Saturation & Hue Control */
	IPCS_GENERAL /**< General Saturation & Hue Control */
};

/**
 * IPCS Primary Color Saturation Enhancement(PCSE) Gray Protection Range paramter
 */
struct ipcs_pcse_gray_th {
	enum ipcs_pcse_gray_enum sel; /**< PRIMARY, GENERAL select */
	unsigned int min; /**< Minimum : Threshold Whether input Saturation is in the Gray Region Control Range */
	unsigned int max; /**< Maximum : Threshold Whether input Saturation is in the Gray Region Control Range */
};

/**
 * IPCS Primary Color Saturation Enhancement(PCSE) Primary Gain Saturation Enhance Gain parameter enable select
 */
enum ipcs_pcse_primary_enum {
	IPCS_PHC_PGAIN, /**< Primay color Saturation & Hue Control(PSHC) Module, Skin Protection on Hue Enhancement */
	IPCS_PSC_PGAIN /**< Primay color Saturation & Hue Control(PSHC) Module, Skin Protection on Saturation Enhancement */
};

/**
 * IPCS Primary Color Saturation Enhancement(PCSE) Primary Color Saturation Enhance Gain parameter
 */
struct ipcs_pcse_primary_gain {
	enum ipcs_pcse_primary_enum sel; /**< PHC_PGAIN, PSC_PGAIN select */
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
 * IPCS YCC to RGB parameter
 */
struct ipcs_ycc2rgb {
	unsigned int mtrx[9]; /**< ycc to rgb matrix */
};

/**
 * IPCS Gamut Mapping parameter
 */
struct ipcs_gamut_mapping {
	unsigned int gm_method; /**< Gamut mapping method selection */
	unsigned int max_l; /**< Gamut mapping MAX_L */
	unsigned int max_u; /**< Gamut mapping MAX_U */
	unsigned int limit; /**< Gamut mapping LIMIT */
	unsigned int delta[4]; /**< Gamut mapping DELTA */
	unsigned int k[4]; /**< Gamut mapping K */
};

/**
 * IPCS Gamut Mapping parameter enable select
 */
enum ipcs_gamut_mapping_sel {
    IPCS_S_RGB, /**< Target Gammut sRGB */
    IPCS_XV_YCC /**< Target Gammut xvYCC */
};

/**
 * IPCS Gamut Mapping Method select
 */
enum ipcs_gamut_mapping_method_sel {
    IPCS_CLIP = 1,/**< Clip method */
    IPCS_AGM = 2/**< AGM algorithm method */
};

/**
 * IPCS Chroma Space Converter parameter
 */
struct ipcs_chm_converter {
	unsigned int col_sel[4]; /**< YCC color sapce change */
};

/**
 * IPCS Monochrome parameter
 */
struct ipcs_monochrome {
	unsigned int cb; /**< Monochrome Cb */
	unsigned int cr; /**< Monochrome Cr */
	unsigned int r_gain; /**< Monochrome Red Gain */
	unsigned int g_gain; /**< Monochrome Green Gain */
	unsigned int b_gain; /**< Monochrome Blue Gain */
};

/**
 * IPCS Monochrome parameter enable select
 */
enum ipcs_mono_sel {
	IPCS_MONO, /**< Monochrome */
	IPCS_SEPIA /**< Sepia */
};

/**
 * IPCS Lateral Chromatic Aberration Correction parameter enable select
 */
enum ipcs_lcac_sel {
	IPCS_LCAC_R, /**< LCAC CH0 R */
	IPCS_LCAC_B /**< LCAC CH1 B */
};

/**
 * IPCS Lateral Chromatic Aberration Correction parameter
 */
struct ipcs_lcac {
	enum ipcs_lcac_sel sel;
	unsigned int lcac_scaling1; /**< Scaliing Parameter */
	unsigned int lcac_shift1; /**< Shifting Parameter */
	unsigned int lcac_scaling2; /**< Scaliing Parameter */
	unsigned int lcac_shift2; /**< Shifting Parameter */
};

/**
 * IPCS DeKnee parameter enable select
 */
enum ipcs_deknee_sel {
	IPCS_BOUNDARY, /**< The boundaries between knee lines */
	IPCS_INCREASE, /**< The gradients for knee lines */
	IPCS_OFFSET /**< The offsets for knee lines */
};

/**
 * IPCS DeKnee parameter
 */
struct ipcs_deknee {
	enum ipcs_deknee_sel sel; /**< BOUNDARY, INCREASE, OFFSET select */
	unsigned int deknee_boundary[9]; /**< The boundaries between knee lines */
	unsigned int deknee_increase[10]; /**< The gradients for knee lines */
	unsigned int deknee_offset[10]; /**< The offsets for knee lines */
};

/**
  * IPCS DeKnee manual parameter set
  */
struct ipcs_deknee_manual {
	enum ipcs_deknee_bit in_bit;/* Deknee input bit(knee output) */
	enum ipcs_deknee_bit out_bit;/* Deknee output bit(knee input) */

	unsigned int boundary[9]; /**< The boundaries between knee lines */
	unsigned int increase[10]; /**< The gradients for knee lines */
	unsigned int offset[10]; /**< The offsets for knee lines */
};

/**
 * IPCS Line Crawling parameter enable select
 */
enum ipcs_line_crawl_sel {
	IPCS_LCA_GAIN, /**< The Gain for lines */
	IPCS_LCA_OFST, /**< Optical Black value */
	IPCS_LCA_ADJ /**< Offset for color adjustment, Gradient for color adjustment, Threshold for adjustment limitation on bright part */
};

/**
 * IPCS Line Crawling parameter
 */
struct ipcs_line_crawl {
	enum ipcs_line_crawl_sel sel; /**< LCA_GAIN, LCA_OFST, LCA_ADJ select */
	unsigned int gr_gain; /**< Gain for R-G lines */
	unsigned int gb_gain; /**< Gain for B-G lines */
	unsigned int ofst_rr; /**< Optical Black value for Red pixels */
	unsigned int ofst_gr; /**< Optical Black value for Green pixels on R-G lines */
	unsigned int ofst_gb; /**< Optical Black value for Green pixels on B-G lines */
	unsigned int ofst_bb; /**< Optical Black value for Blue pixels */
	unsigned int r_offset; /**< Offset for Red adjustment */
	unsigned int b_offset; /**< Offset for Blue adjustment */
	unsigned int r_grad; /**< Gradient for Red adjustment */
	unsigned int b_grad; /**< Gradient for Blue adjustment */
	unsigned int th; /**< Threshold for adjustment limitation on bright part */
};

/**
 * IPCS BNR parameter enable select
 */
enum ipcs_bnr_sel {
    IPCS_RATE,	/**<      */
    IPCS_TABLE,	/**< Noise table */
    IPCS_GAIN_G,	/**< G gain */
    IPCS_GAIN_RB	/**< RB gain */
};

/**
 * IPCS BNR parameter
 */
struct ipcs_bnr {
    enum ipcs_bnr_sel sel;	/**< RATE, TABLE, GAIN_G, GAIN_BR select */
    unsigned int mix_rate_g;	/**< G ,   */
    unsigned int mix_rate_rb;	/**< RB ,   */
    unsigned int coeff_tbl[17];	/**< noise table */
    unsigned int delta_gain_h0;	/**<   gain0 */
    unsigned int delta_gain_h1;	/**<   gain1 */
    unsigned int delta_gain_h2;	/**<  gain2 */
    unsigned int delta_gain_l;	/**<  gain */
};

/**
* IPCS Moire parameter
*/
struct ipcs_moire {
    unsigned int moireth; /**< Moire Detiction Threshold */
    unsigned int median;  /**< Moire Median Reduction Gain */
    unsigned int divide;  /**< Moire Divide Reduction Gain */
};

/**
* IPCS Chromatic Aberration Correction parameter enable select
*/
enum ipcs_ca_sel {
    IPCS_BLOCK_MATCHING,  /**< Block Matching Offset */
    IPCS_MIN_MAX_TH,     /**< Minimum-Maximum Searching Stop Threshold */
    IPCS_LUMINANCE,      /**< Luminance Correction Offset */
    IPCS_CA_GAIN,        /**< Chromatic Aberration Gain of value */
    IPCS_CA_OFFSET       /**< Chromatic Aberration Offset of value */
};

/**
* IPCS Chromatic Aberration Correction parameter
*/
struct ipcs_ca {
    enum ipcs_ca_sel sel; /**< BlockMatching, Min_Max_TH, Luminance, FILTER, CA_Gain, CA_Offset select */
    unsigned int block_matching1; /**< Block Matching Offset(sumKb) */
    unsigned int block_matching2; /**< Block Matching Offset(sumKb2) */
    unsigned int min_max_th;      /**< Minimum-Maximum Searching Stop Threshold */
    unsigned int luminance;       /**< Luminance Correction Offset */
    unsigned int gain_dd;         /**< Gain of dd value */
    unsigned int gain_cc;         /**< Gain of cc value */
    unsigned int offset_dd;       /**< Offset of dd value */
};

/**
 * IPCS Chroma Lut table enable select
 */
enum ipcs_chm_lut_sel {
	IPCS_ORANGE_TBL, /**< Orange chroma gain lut */
	IPCS_CYAN_TBL, /**< Cyan chroma gain lut */
};

/**
 * IPCS 3D Lut table enable select
 */
enum ipcs_3d_lut_sel {
    IPCS_LUT_R,	/**< 3D lut R */
    IPCS_LUT_G,	/**< 3D lut G */
    IPCS_LUT_B	/**< 3D lut B */
};

#endif/* __U_IPCS_SUBMODULE_TYPE_H__ */

