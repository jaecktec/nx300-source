/**
 * @file d4c_dpc_type.h
 * @brief DRIMe4 Companion PNR enumeration & structure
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

#ifndef _D4C_DPC_USER_TYPE_DEF_H_
#define _D4C_DPC_USER_TYPE_DEF_H_

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

enum dpc_onoff {
	DPC_OFF = 0,
	DPC_ON = 1
};

enum af_onoff_dpc {
	AF_OFF_DPC = 0,
	AF_ON_DPC  = 1
};

enum dpc_op_mode {
	DPC_OP_DISABLE = 0,
	DPC_OP_STATIC_DPC_ONLY = 1,
	DPC_OP_AF_ONLY = 2,
	DPC_OP_BOTH_DPC_AF = 3
};

enum dpc_lut_path {
	USE_MIPI_GDMA = 0,
	USE_SPI_GDMA = 1,
	USE_SPI_NO_GDMA = 2,
	USE_BYPASS = 3
};

enum manual_reload_onoff {
	MANUAL_RELOAD_OFF = 0,
	MANUAL_RELOAD_ON = 1
};

enum dpc_switch {
	SWITCH_OFF,
	SWITCH_ON
};

enum dpc_ctrl_1_blend {
	BLEND_OFF,
	BLEND_ON
};

enum dpc_ctrl_1_pair {
	PAIR_OFF,
	PAIR_ON
};

enum dpc_daft_sw {
    DAFT_SW_OFF,
    DAFT_SW_ON
};

enum dpc_daft_af_pixel_sw {
    DAFT_AF_PIXEL_SW_OFF,
    DAFT_AF_PIXEL_SW_ON
};

enum dpc_daft_defect_print_sw {
    DAFT_DEFECT_PRINT_SW_OFF,
    DAFT_DEFECT_PRINT_SW_ON
};

enum dpc_daft_img_ptrn_sw {
    DAFT_IMG_PTRN_SW_OFF,
    DAFT_IMG_PTRN_SW_ON
};

enum dpc_lut_udfl_mon {
    LUT_UDFL_MON_OFF,
    LUT_UDFL_MON_ON
};

enum d4c_dpc_lut_test_onoff {
	LUT_TEST_OFF = 0,
	LUT_TEST_ON = 1
};

enum dont_req_more_onoff {
	DONT_REQ_MORE_OFF = 0,
	DONT_REQ_MORE_ON = 1
};

enum  dpc_path {
	MIPI_PATH = 0,
	SPI_PATH  = 1
};

/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/

struct d4c_dpc_lut_info {
	enum dpc_lut_path lut_path;
	unsigned int 	dpc_lut_tbl_addr;
	unsigned int 	defect_byte_num;
};

struct d4c_dpc_ctrl_info {
	unsigned int 	edge_threshold;
	unsigned int 	color_blend_gain;
	enum dpc_ctrl_1_pair absolute_pair;
	enum dpc_ctrl_1_blend min2_blend_on;
	unsigned int	min_hpf_ref;
	unsigned int	wb_permit_num;
	unsigned int	hpf_permit_num;
	unsigned int	wb_threshold_low;
	unsigned int	wb_threshold_high;
};

struct d4c_dpc_ob_info {
	unsigned int 	is_ob_left;
	unsigned int 	is_ob_top;
	unsigned int 	h_ob;
	unsigned int 	v_ob;
};

struct d4c_dpc_af_info {
	enum af_onoff_dpc do_af_on_dpc;
	unsigned int 	dpc_af_pixel_str_h;
	unsigned int	dpc_af_pixel_str_v;
	unsigned int 	dpc_af_pixel_size_h;
	unsigned int	dpc_af_pixel_size_v;
	unsigned int 	dpc_caf_pixel_str_h;
	unsigned int	dpc_caf_pixel_str_v;
	unsigned int 	dpc_caf_pixel_size_h;
	unsigned int	dpc_caf_pixel_size_v;
};

struct d4c_dpc_info {
	struct d4c_dpc_lut_info lut_info;
	struct d4c_dpc_ctrl_info ctrl_info;
	struct d4c_dpc_ob_info ob_info;
	struct d4c_dpc_af_info af_info;
};

#endif /* _D4C_DPC_USER_TYPE_DEF_H_ */

