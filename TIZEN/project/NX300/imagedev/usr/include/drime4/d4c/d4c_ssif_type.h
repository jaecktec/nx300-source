/**
 * @file d4c_ssif_type.h
 * @brief DRIMe4 Companion SSIF enumeration & structure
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


#ifndef _D4C_SSIF_USER_TYPE_DEF_H_
#define _D4C_SSIF_USER_TYPE_DEF_H_

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

enum ssif_singleshot {
	CONTINUOUS = 0,
	SINGLESHOT = 1
};

enum ssif_hclip_onoff {
	HCLIP_OFF = 0,
	HCLIP_ON = 1
};

enum ssif_rx_swrest {
	SSIF_SWRESET_RELEASE = 0,
	SSIF_SWRESET_ASSERT = 1,
	SSIF_REG_IMME_OFF = 0,
	SSIF_REG_IMME_ON = 1,
	SSIF_REGSET_SIG_OFF = 0,
	SSIF_REGSET_SIG_ON = 1
};

enum ssif_rx_control_1 {
	SSIF_DISABLE = 0,
	SSIF_ENABLE  = 1
};

enum ssif_rx_control_3 {
	SSIF_PARA_OFF = 0,
	SSIF_PARA_ON  = 1,
	SSIF_SSG_OFF  = 0,
	SSIF_SSG_ON   = 1
};

enum ssif_rx_control_4 {
	SSIF_SYNC_OUTSEL_OFF = 0,
	SSIF_SYNC_OUTSEL_ON = 1,
	SSIF_SYNC_IO_SEL_OFF = 0,
	SSIF_SYNC_IO_SEL_ON = 1,
	SSIF_HSYNC_NORMAL = 0,
	SSIF_HSYNC_INV = 1,
	SSIF_VSYNC_NORMAL = 0,
	SSIF_VSYNC_INV = 1,
	SSIF_SYNC_LOW = 0,
	SSIF_SYNC_HIGH = 1
};

enum ssif_rx_int_src {
	SSIF_RX_INT_VSYNC_FALLING_EDGE = 0,
	SSIF_RX_INT_INTR_0 = 1,
	SSIF_RX_INT_INTR_1 = 2,
	SSIF_RX_INT_INTR_2 = 3,
	SSIF_RX_INT_INTR_3 = 4,
	SSIF_RX_INT_INTR_4 = 5,
	SSIF_RX_INT_INTR_5 = 6,
	SSIF_RX_INT_INTR_6 = 7,
	SSIF_RX_INT_SYNC_DECODE_COMPLETE = 10,
	SSIF_RX_INT_MAX = 11,
};

enum ssif_tx_int_src {
	SSIF_TX_INT_ERR_CH00 = 0,
	SSIF_TX_INT_ERR_CH01 = 1,
	SSIF_TX_INT_ERR_CH02 = 2,
	SSIF_TX_INT_ERR_CH03 = 3,
	SSIF_TX_INT_ERR_CH04 = 4,
	SSIF_TX_INT_ERR_CH05 = 5,
	SSIF_TX_INT_ERR_CH06 = 6,
	SSIF_TX_INT_ERR_CH07 = 7,
	SSIF_TX_INT_VSYNC_CH00 = 8,
	SSIF_TX_INT_VSYNC_CH01 = 9,
	SSIF_TX_INT_VSYNC_CH02 = 10,
	SSIF_TX_INT_VSYNC_CH03 = 11,
	SSIF_TX_INT_VSYNC_CH04 = 12,
	SSIF_TX_INT_VSYNC_CH05 = 13,
	SSIF_TX_INT_VSYNC_CH06 = 14,
	SSIF_TX_INT_VSYNC_CH07 = 15,
	SSIF_TX_INT_HSYNC_CH00 = 16,
	SSIF_TX_INT_HSYNC_CH01 = 17,
	SSIF_TX_INT_HSYNC_CH02 = 18,
	SSIF_TX_INT_HSYNC_CH03 = 19,
	SSIF_TX_INT_HSYNC_CH04 = 20,
	SSIF_TX_INT_HSYNC_CH05 = 21,
	SSIF_TX_INT_HSYNC_CH06 = 22,
	SSIF_TX_INT_HSYNC_CH07 = 23,
	SSIF_TX_INT_MAX = 24,
};

enum ssif_int_mask {
	SSIF_INT_UNMASK = 0,
	SSIF_INT_MASK   = 1
};

enum ssif_seri_control_0 {
	SERI_OFF = 0,
	SERI_ON  = 1,
	SERI_DES_BW_12 = 2,
	SERI_DES_BW_10 = 3,
	SERI_MSB_FIRST = 0,
	SERI_LSB_FIRST = 1
};

enum ssif_seri_control_1 {
	SYNC_MASK_12BIT = 0xFFF0,
	SYNC_MASK_10BIT = 0xFFC0,
	DATA_MASK_12BIT = 0xFFF0,
	DATA_MASK_10BIT = 0xFFC0
};

enum ssif_seri_control_2 {
	SERI_1_CNTL_CODE = 0,
	SERI_4_CNTL_CODE = 3,
	SERI_3_SYNC_CODE = 2,
	SERI_4_SYNC_CODE = 3
};

enum ssif_seri_control_3 {
	SERI_IN_SHIFT_16 = 0,
	SERI_IN_SHIFT_14 = 1,
	SERI_IN_SHIFT_12 = 2,
	SERI_IN_SHIFT_10 = 3,
	SERI_IN_SHIFT_8 = 4,
	SERI_OUT_SHIFT_15_2 = 0,
	SERI_OUT_SHIFT_13_0 = 1,
	SERI_OUT_SHIFT_11_0 = 2,
	SERI_OUT_SHIFT_9_0 = 3,
	SERI_OUT_SHIFT_7_0 = 4,
	SERI_OUT_SHIFT_15_4 = 5,
	SERI_OUT_SHIFT_15_6 = 6,
	SERI_OUT_SHIFT_15_6_8 = 7,
	SERI_CH_CNTL_NORMAL = 0,
	SERI_CH_CNTL_EACH_CHANNEL = 1
};

enum ssif_seri_control_4 {
	SERI_CNT_START_FALLING_EDGE = 0,
	SERI_CNT_START_RIZING_EDGE = 1,
	SERI_SWRESET_OFF = 0,
	SERI_SWRESET_ON = 1,
	SERI_SW_OFF = 0,
	SERI_SW_ON = 1
};

enum ssif_asff_in_sel {
	ASFF_STILL_2_NORMAL = 0,
	ASFF_SERIIN_DESEL = 0,
	ASFF_SERIIN_SEL = 1,
	ASFF_SPARA_SW = 0
};

enum slvds_rx_control_0 {
	SLVDS_RX_MIRRORING_OFF = 0,
	SLVDS_RX_MIRRORING_ON = 1,
	SLVDS_RX_BDAT_0 = 0,
	SLVDS_RX_BDAT_1 = 1,
	SLVDS_RX_BCLK_SEL_0 = 0,
	SLVDS_RX_BCLK_SEL_1 = 1,
	SLVDS_RX_LSB_OUT_OFF = 0,
	SLVDS_RX_LSB_OUT_ON = 1,
	SLVDS_RX_BCLK_NORMAL = 0,
	SLVDS_RX_BCLK_INV = 1,
	SLVDS_RX_BW_SEL_10BIT = 1,
	SLVDS_RX_BW_SEL_12BIT = 2,
	SLVDS_RX_RESETB_ASSERT = 0,
	SLVDS_RX_RESETB_RELEASE = 1,
	SLVDS_RX_PWDNB_PWDN = 0,
	SLVDS_RX_PWDNB_NORMAL = 1,
};

enum ssif_tx_control_0 {
	TX_DISABLE = 0,
	TX_ENABLE  = 1,
	TX_REG_NO_IMME = 0,
	TX_REG_IMME    = 1,
	TX_CH_SEL_4 = 0,
	TX_CH_SEL_8 = 1,
	TX_SCODE_SEL_COMMON_SYNC_CODE = 0,
	TX_SCODE_SEL_EACH_SYNC_CODE = 1,
	TX_LSB_SEL_LSB_FIST_OUT = 0,
	TX_LSB_SEL_MSB_FIST_OUT = 1,
	TX_BW_SEL_10BIT = 0,
	TX_BW_SEL_12BIT = 1,
	TX_BUF_NO_DELAY = 0,
	TX_BUF_1CLK_DELAY = 1,
	TX_MSB_IN_SEL_UPPER_10BIT = 0,
	TX_MSB_IN_SEL_LOWER_10BIT = 1,
	TX_OUT_MIRROR_DUMMY_ZERO = 0,
	TX_OUT_MIRROR_DUMMY_LAST_DATA = 1
};

enum ssif_tx_control_1 {
	TX_CLK_NORMAL = 0,
	TX_CLK_INV    = 1
};

enum ssif_tx_scode_1st {
	SCODE_1ST_10BIT = 0x3FF,
	SCODE_1ST_12BIT = 0xFFF
};

enum ssif_tx_scode_sof {
	SCODE_SOF_10BIT = 0x240,
	SCODE_SOF_12BIT = 0x900
};

enum ssif_tx_scode_eof {
	SCODE_EOF_10BIT = 0x280,
	SCODE_EOF_12BIT = 0xa00
};

enum ssif_tx_scode_sol {
	SCODE_SOL_10BIT = 0x2c0,
	SCODE_SOL_12BIT = 0xb00
};

enum ssif_tx_scode_eol {
	SCODE_EOL_10BIT = 0x300,
	SCODE_EOL_12BIT = 0xc00
};

enum ssif_tx_resetb {
	SLVDS_NO_ACTIVE = 0,
	SLVDS_ACTIVE = 1
};

enum ssif_tx_pll_cntl {
	PLL_RESETB_OFF = 0,
	PLL_RESETB_ON = 1,
	PLL_BYPASS_OFF = 0,
	PLL_BYPASS_ON = 1
};

enum ssif_tx_slvds_cntl {
	SLVDS_T_PWNDNB_OFF = 0,
	SLVDS_T_PWNDNB_ON = 1,
	SLVDS_TBW_10BIT = 1,
	SLVDS_TBW_12BIT = 2,
	SLVDS_PI_EXT_RESISTER = 0,
	SLVDS_PI_INT_RESISTER = 1
};

/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/


enum ssif_seri_bw {
	SERI_12BIT = 2,
	SERI_10BIT = 3
};

struct ssif_tx_pll_pms {
	unsigned int ssif_tx_pll_p;
	unsigned int ssif_tx_pll_m;
	unsigned int ssif_tx_pll_s;
};

struct d4c_ssif_info {
	enum ssif_seri_bw bitwidth;
	struct ssif_tx_pll_pms pll_pms;
	unsigned int ssif_rx_asff_outsel_0;
};


#endif /* _D4C_SSIF_USER_TYPE_DEF_H_ */

