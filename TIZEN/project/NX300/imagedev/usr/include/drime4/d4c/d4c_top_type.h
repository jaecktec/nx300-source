/**
 * @file d4c_top_type.h
 * @brief DRIMe4 Companion Top enumeration & structure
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


#ifndef _D4C_TOP_USER_TYPE_DEF_H_
#define _D4C_TOP_USER_TYPE_DEF_H_

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

enum d4c_clk_src {
	D4C_SYSCLK = 0,
	D4C_XTAL   = 1
};

enum d4c_pll_clk {
	D4C_PLL300M = 0,
	D4C_PLL290M = 1,
	D4C_PLL280M = 2,
	D4C_PLL270M = 3,
	D4C_PLL260M = 4,
	D4C_PLL250M = 5,
	D4C_PLL240M = 6
};

enum top_path_selection {
	D4C_TOP_PATH_ON,
	D4C_TOP_PATH_OFF
};

enum top_path_opmode {
	TOP_AF_ONLY = 0,
	TOP_LIVEVIEW = 1,
	TOP_STILL = 2,
	TOP_OPMODE_OFF = 3
};

enum top_clk_gate_ctrl {
	D4C_TOP_CLK_DISABLE,
	D4C_TOP_CLK_ENABLE
};

enum top_sw_reset {
	D4C_TOP_SW_RESET_ASSERT,
	D4C_TOP_SW_RESET_RELEASE
};

enum d4c_intr {
	D4C_INTR_DPC	 = 0,
	D4C_INTR_AF		 = 1,
	D4C_INTR_SSIF_TX = 2,
	D4C_INTR_SSIF_RX = 3,
	D4C_INTR_CSIS	 = 4,
	D4C_INTR_CSIM	 = 5,
	D4C_INTR_SPI	 = 6,
	D4C_MAX_INTR	 = 7
};

enum d4c_sw_onoff {
	D4C_OFF	= 0,
	D4C_ON		= 1
};

enum top_intr_dpc_onoff {
	INTR_DPC_OFF = 0,
	INTR_DPC_ON  = 1
};

enum top_intr_af_onoff {
	INTR_AF_OFF = 0,
	INTR_AF_ON  = 1
};

enum top_intr_ssif_tx_onoff {
	INTR_SSIF_TX_OFF = 0,
	INTR_SSIF_TX_ON  = 1
};

enum top_intr_ssif_rx_onoff {
	INTR_SSIF_RX_OFF = 0,
	INTR_SSIF_RX_ON  = 1
};

enum top_intr_mipi_rx_onoff {
	INTR_MIPI_RX_OFF = 0,
	INTR_MIPI_RX_ON  = 1
};

enum top_intr_mipi_tx_onoff {
	INTR_MIPI_TX_OFF = 0,
	INTR_MIPI_TX_ON  = 1
};

enum top_intr_spi_onoff {
	INTR_SPI_OFF = 0,
	INTR_SPI_ON  = 1
};

/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/

struct d4c_top_ctrl_info {
	enum d4c_pll_clk system_pll_clk;
	enum top_path_opmode op_mode;
	enum d4c_sw_onoff dpc_on;
	enum d4c_sw_onoff pnr_on;
	enum d4c_sw_onoff af_on;
};

struct d4c_top_intr_info {
	enum top_intr_dpc_onoff intr_dpc;
	enum top_intr_af_onoff intr_af;
	enum top_intr_ssif_tx_onoff intr_ssif_tx;
	enum top_intr_ssif_rx_onoff intr_ssif_rx;
	enum top_intr_mipi_rx_onoff intr_mipi_rx;
	enum top_intr_mipi_tx_onoff intr_mipi_tx;
	enum top_intr_spi_onoff intr_spi;
};

struct d4c_top_info {
	struct d4c_top_ctrl_info top_ctrl_param;
	struct d4c_top_intr_info top_intr_param;
};


#endif /* _D4C_TOP_USER_TYPE_DEF_H_ */

