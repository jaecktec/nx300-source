/**
 * @file d4c_af_type.h
 * @brief DRIMe4 Companion AF enumeration & structure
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

#ifndef _D4C_AF_USER_TYPE_DEF_H_
#define _D4C_AF_USER_TYPE_DEF_H_

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

enum af_onoff {
	AF_OFF = 0,
	AF_ON   = 1
};

enum af_r_mode {
	AF_STILL = 0,
	AF_LIVE  = 1,
	AF_MOVIE = 2,
	AF_ONLY  = 3,
	AF_RMODE_NONE  = 4,
};

enum af_b_mode {
	AF_BMODE_NONE = 0,
	AF_2BIN = 0,
	AF_4BIN = 2
};

enum af_o_mode {
	AF_PHASE_RESULT = 0,
	AF_PIXEL_OUT = 1,
	AF_FILTER_1 = 2,
	AF_FILTER_2 = 3,
	AF_FILTER_3 = 4,
	AF_FILTER_4 = 5,
};

/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/

struct d4c_af_live_info {
	unsigned int	stlivafvn;  /* AF_LIVE_H_NUM_RNG Parameter */
	unsigned int	endlivafvn; /* AF_LIVE_H_NUM_RNG Parameter */
	unsigned int	stlivafcvn;
	unsigned int	endlivafcvn;
	unsigned int	stlivafhn;
	unsigned int	endlivafhn;
	unsigned int	stlivafchn;
	unsigned int	endlivafchn;
	unsigned int	imglivehnum;
};

struct d4c_af_movie_info {
	unsigned int 	endmovafvn;
	unsigned int	stmovafvn;
	unsigned int	endmovafcvn;
	unsigned int	stmovafcvn;
	unsigned int	endmovafhn;
	unsigned int	stmovafhn;
	unsigned int	endmovafchn;
	unsigned int	stmovafchn;
	unsigned int 	imgmoviehnum;
	unsigned int 	binend;
	unsigned int	binst;
	unsigned int	binendvn;
	unsigned int 	binstvn;
	unsigned int	binendcvn;
	unsigned int 	binstcvn;
	unsigned int	binendhn;
	unsigned int	binsthn;
	unsigned int	binendchn;
	unsigned int 	binstchn;
};

struct d4c_af_still_info {
	unsigned int	endstilafvn;
	unsigned int 	ststilafvn;
	unsigned int 	endstilafcvn;
	unsigned int 	ststilafcvn;
	unsigned int 	endstilafhn;
	unsigned int 	ststilafhn;
	unsigned int 	endsitlafchn;
	unsigned int 	stilafchn;
};

struct d4c_af_only_info {
	unsigned int 	endafonlyafvn;
	unsigned int 	stafonlyafvn;
	unsigned int 	endafonlyafcvn;
	unsigned int 	stafonlyafcvn;
	unsigned int 	endafonlyafhn;
	unsigned int 	stafonlyafhn;
	unsigned int 	endafonlyafchn;
	unsigned int 	stafonlyafchn;
};

struct d4c_af_roi_info {
	unsigned int	SingROI_row_xwidth;
	unsigned int	SingROI_col_xwidth;
	unsigned int	SingROI_y;
	unsigned int	SingROI_x;
};

struct af_pix_pos_inf0_subsamp {
	unsigned int	afp10;
	unsigned int	afp02;
	unsigned int	afp01;
	unsigned int	afp00;
};

struct af_pix_pos_inf1_subsamp {
	unsigned int	afp21;
	unsigned int	afp20;
	unsigned int	afp12;
	unsigned int	afp11;
};

struct af_pix_pos_inf2_subsamp {
	unsigned int	afp41;
	unsigned int	afp40;
	unsigned int	afp31;
	unsigned int	afp30;
};

struct af_pix_pos_inf3_subsamp {
	unsigned int	afp52;
	unsigned int	afp51;
	unsigned int	afp50;
	unsigned int	afp42;
};

struct af_pix_pos_inf4_subsamp {
	unsigned int	afp70;
	unsigned int	afp62;
	unsigned int	afp61;
	unsigned int	afp60;
};

struct af_pix_pos_inf5_subsamp {
	unsigned int	afp81;
	unsigned int	afp80;
	unsigned int	afp72;
	unsigned int	afp71;
};

struct af_pix_pos_inf6_subsamp {
	unsigned int	afp101;
	unsigned int	afp100;
	unsigned int	afp91;
	unsigned int	afp90;
};

struct af_pix_pos_inf7_subsamp {
	unsigned int	afp112;
	unsigned int	afp111;
	unsigned int	afp110;
	unsigned int	afp102;
};

struct af_pix_pos_inf8_subsamp {
	unsigned int	afp130;
	unsigned int	afp122;
	unsigned int	afp121;
	unsigned int	afp120;
};

struct af_pix_pos_inf9_subsamp {
	unsigned int	afp141;
	unsigned int	afp140;
	unsigned int	afp132;
	unsigned int	afp131;
};

struct af_pix_pos_inf10_subsamp {
	unsigned int	afp161;
	unsigned int	afp160;
	unsigned int	afp151;
	unsigned int	afp150;
};

struct af_pix_pos_inf11_subsamp {
	unsigned int	afp172;
	unsigned int	afp171;
	unsigned int	afp170;
	unsigned int	afp162;
};

struct af_pix_pos_inf12_subsamp {
	unsigned int	afp190;
	unsigned int	afp182;
	unsigned int	afp181;
	unsigned int	afp180;
};

struct af_pix_pos_inf13_subsamp {
	unsigned int	afp201;
	unsigned int	afp200;
	unsigned int	afp192;
	unsigned int	afp191;
};

struct af_pix_pos_inf14_subsamp {
	unsigned int	afp210;
	unsigned int	afp211;
	unsigned int	afp220;
	unsigned int	afp221;
};

struct af_pix_pos_inf15_subsamp {
	unsigned int	afp232;
	unsigned int	afp231;
	unsigned int	afp230;
	unsigned int	afp222;
};

struct af_pix_pos_inf16_subsamp {
	unsigned int	cafp10;
	unsigned int	cafp02;
	unsigned int	cafp01;
	unsigned int	cafp00;
};

struct af_pix_pos_inf17_subsamp {
	unsigned int	cafp21;
	unsigned int	cafp20;
	unsigned int	cafp12;
	unsigned int	cafp11;
};

struct af_pix_pos_inf18_subsamp {
	unsigned int	cafp41;
	unsigned int	cafp40;
	unsigned int	cafp31;
	unsigned int	cafp30;
};

struct af_pix_pos_inf19_subsamp {
	unsigned int	cafp52;
	unsigned int	cafp51;
	unsigned int	cafp50;
	unsigned int	cafp42;
};

struct af_pix_pos_inf20_subsamp {
	unsigned int	cafp70;
	unsigned int	cafp62;
	unsigned int	cafp61;
	unsigned int	cafp60;
};

struct af_pix_pos_inf21_subsamp {
	unsigned int	cafp81;
	unsigned int	cafp80;
	unsigned int	cafp72;
	unsigned int	cafp71;
};

struct af_pix_pos_inf22_subsamp {
	unsigned int	cafp101;
	unsigned int	cafp100;
	unsigned int	cafp91;
	unsigned int	cafp90;
};

struct af_pix_pos_inf23_subsamp {
	unsigned int	cafp112;
	unsigned int	cafp111;
	unsigned int	cafp110;
	unsigned int	cafp102;
};

struct af_pix_pos_inf24_subsamp {
	unsigned int	cafp130;
	unsigned int	cafp122;
	unsigned int	cafp121;
	unsigned int	cafp120;
};

struct af_pix_pos_inf25_subsamp {
	unsigned int	cafp141;
	unsigned int	cafp140;
	unsigned int	cafp132;
	unsigned int	cafp131;
};

struct af_pix_pos_inf26_subsamp {
	unsigned int	cafp161;
	unsigned int	cafp160;
	unsigned int	cafp151;
	unsigned int	cafp150;
};

struct af_pix_pos_inf27_subsamp {
	unsigned int	cafp172;
	unsigned int	cafp171;
	unsigned int	cafp170;
	unsigned int	cafp162;
};

struct af_pix_pos_inf28_subsamp {
	unsigned int	cafp190;
	unsigned int	cafp182;
	unsigned int	cafp181;
	unsigned int	cafp180;
};

struct af_pix_pos_inf29_subsamp {
	unsigned int	cafp201;
	unsigned int	cafp200;
	unsigned int	cafp192;
	unsigned int	cafp191;
};

struct af_pix_pos_inf30_subsamp {
	unsigned int	cafp210;
	unsigned int	cafp211;
	unsigned int	cafp220;
	unsigned int	cafp221;
};

struct af_pix_pos_inf31_subsamp {
	unsigned int	cafp232;
	unsigned int	cafp231;
	unsigned int	cafp230;
	unsigned int	cafp222;
};

struct d4c_af_pos_subsamp {
	struct af_pix_pos_inf0_subsamp af_pos_inf0_subsamp;
	struct af_pix_pos_inf1_subsamp af_pos_inf1_subsamp;
	struct af_pix_pos_inf2_subsamp af_pos_inf2_subsamp;
	struct af_pix_pos_inf3_subsamp af_pos_inf3_subsamp;
	struct af_pix_pos_inf4_subsamp af_pos_inf4_subsamp;
	struct af_pix_pos_inf5_subsamp af_pos_inf5_subsamp;
	struct af_pix_pos_inf6_subsamp af_pos_inf6_subsamp;
	struct af_pix_pos_inf7_subsamp af_pos_inf7_subsamp;
	struct af_pix_pos_inf8_subsamp af_pos_inf8_subsamp;
	struct af_pix_pos_inf9_subsamp af_pos_inf9_subsamp;
	struct af_pix_pos_inf10_subsamp af_pos_inf10_subsamp;
	struct af_pix_pos_inf11_subsamp af_pos_inf11_subsamp;
	struct af_pix_pos_inf12_subsamp af_pos_inf12_subsamp;
	struct af_pix_pos_inf13_subsamp af_pos_inf13_subsamp;
	struct af_pix_pos_inf14_subsamp af_pos_inf14_subsamp;
	struct af_pix_pos_inf15_subsamp af_pos_inf15_subsamp;
	struct af_pix_pos_inf16_subsamp af_pos_inf16_subsamp;
	struct af_pix_pos_inf17_subsamp af_pos_inf17_subsamp;
	struct af_pix_pos_inf18_subsamp af_pos_inf18_subsamp;
	struct af_pix_pos_inf19_subsamp af_pos_inf19_subsamp;
	struct af_pix_pos_inf20_subsamp af_pos_inf20_subsamp;
	struct af_pix_pos_inf21_subsamp af_pos_inf21_subsamp;
	struct af_pix_pos_inf22_subsamp af_pos_inf22_subsamp;
	struct af_pix_pos_inf23_subsamp af_pos_inf23_subsamp;
	struct af_pix_pos_inf24_subsamp af_pos_inf24_subsamp;
	struct af_pix_pos_inf25_subsamp af_pos_inf25_subsamp;
	struct af_pix_pos_inf26_subsamp af_pos_inf26_subsamp;
	struct af_pix_pos_inf27_subsamp af_pos_inf27_subsamp;
	struct af_pix_pos_inf28_subsamp af_pos_inf28_subsamp;
	struct af_pix_pos_inf29_subsamp af_pos_inf29_subsamp;
	struct af_pix_pos_inf30_subsamp af_pos_inf30_subsamp;
	struct af_pix_pos_inf31_subsamp af_pos_inf31_subsamp;
};

struct d4c_af_shad_1_group {
	unsigned int v_h1_param[76];
	unsigned int v_h2_param[76];
	unsigned int v_vl1_param[52];
	unsigned int v_vl2_param[52];
	unsigned int v_vr1_param[52];
	unsigned int v_vr2_param[52];
	unsigned int v_c1_param[28];
	unsigned int v_c2_param[28];
};


struct d4c_af_shad_2_group {
	unsigned int v_h2_1_param[8];
	unsigned int v_h2_2_param[8];
};

struct d4c_af_shad_sub_info {
	struct d4c_af_shad_1_group shad_sub_1group;
	struct d4c_af_shad_2_group shad_sub_2group;
};

struct d4c_af_shad_still_info {
	struct d4c_af_shad_1_group  shad_still_1group;
	struct d4c_af_shad_2_group  shad_still_2group;
};

struct d4c_af_filter_sel {
	unsigned int filtersel1;
	unsigned int filtersel2;
	unsigned int filtersel3;
	unsigned int filtersel4;
};

struct d4c_af_sub_iir_cof {
	unsigned int iirk0;
	unsigned int iirk1;
	unsigned int iirk2;
};

struct d4c_af_iir_cof {
	struct d4c_af_sub_iir_cof iir11_cof;
	struct d4c_af_sub_iir_cof iir12_cof;
	struct d4c_af_sub_iir_cof iir13_cof;
	struct d4c_af_sub_iir_cof iir21_cof;
	struct d4c_af_sub_iir_cof iir22_cof;
	struct d4c_af_sub_iir_cof iir23_cof;
	struct d4c_af_sub_iir_cof iir31_cof;
	struct d4c_af_sub_iir_cof iir32_cof;
	struct d4c_af_sub_iir_cof iir33_cof;
	struct d4c_af_sub_iir_cof iir41_cof;
	struct d4c_af_sub_iir_cof iir42_cof;
	struct d4c_af_sub_iir_cof iir43_cof;
};

struct d4c_af_shift {
	unsigned int shift00;
	unsigned int shift01;
	unsigned int shift10;
	unsigned int shift11;
	unsigned int shift20;
	unsigned int shift21;
};

struct d4c_af_cor_set {
	unsigned int cor1;
	unsigned int cor2;
	unsigned int cor3;
	unsigned int cor4;
};

struct d4c_af_filter_shift {
	struct d4c_af_shift f1shift;
	struct d4c_af_shift f2shift;
	struct d4c_af_shift f3shift;
	struct d4c_af_shift f4shift;
	struct d4c_af_cor_set cor_set;
};

struct d4c_af_filter_info {
	unsigned af_filter_dummy_mode;
	struct d4c_af_filter_sel filter_sel;
	struct d4c_af_iir_cof iir_cof;
	struct d4c_af_filter_shift filter_shift;
};

struct d4c_af_control_info {
	unsigned int 	af_rmode;
	unsigned int 	af_bmode;
	unsigned int	af_omode;
};

struct d4c_af_info {
	struct d4c_af_control_info	af_control_param;
	struct d4c_af_roi_info		af_single_roi_param;
	struct d4c_af_live_info		af_live_param;
	struct d4c_af_movie_info	af_movie_param;
	struct d4c_af_still_info	af_still_param;
	struct d4c_af_only_info		af_only_param;
	struct d4c_af_pos_subsamp 	af_pos_live_subsample_param;
	struct d4c_af_pos_subsamp 	af_pos_still_subsample_param;
	struct d4c_af_shad_sub_info af_shad_sub_param;
	struct d4c_af_shad_still_info af_shad_still_param;
	struct d4c_af_filter_info	af_filter_param;
};

#endif /* _D4C_AF_USER_TYPE_DEF_H_ */

