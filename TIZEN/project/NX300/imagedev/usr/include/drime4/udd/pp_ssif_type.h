/**
 * @file pp_ssif_type.h
 * @brief DRIMe4 PP SSIF enumeration & structure
 * @author DeokEun Cho <de.cho@samsung.com>, Sunghoon Kim <bluesay.kim@samsung.com>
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

#ifndef PP_SSIF_USER_TYPE_DEF_H_
#define PP_SSIF_USER_TYPE_DEF_H_

#define SSIF_FAIL    -1
#define SSIF_SUCCESS 0

/************************************************************
 *
 *				Sensor Dependance Parameter
 *
 ************************************************************/

/*
  *		ENUM
  */

/**
 * @enum ssif_interrupt_selection
 * @brief SSIF Interrupt 선택을 위한 Enumeration
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
enum ssif_interrupt_selection {
	SSIF_INT_VSYNC,			/**< SSIF VSYNC */
	SSIF_INT_USER_DEFINE_0, /**< SSIF User Defined Interrupt 0 */
	SSIF_INT_USER_DEFINE_1, /**< SSIF User Defined Interrupt 1 */
	SSIF_INT_USER_DEFINE_2, /**< SSIF User Defined Interrupt 2 */
	SSIF_INT_USER_DEFINE_3, /**< SSIF User Defined Interrupt 3 */
	SSIF_INT_USER_DEFINE_4, /**< SSIF User Defined Interrupt 4 */
	SSIF_INT_USER_DEFINE_5, /**< SSIF User Defined Interrupt 5 */
	SSIF_INT_USER_DEFINE_6, /**< SSIF User Defined Interrupt 6 */
	SSIF_INT_BT656_RX_DONE, /**< BT656 RX Done */
	SSIF_INT_BT656_RX_ERROR,/**< BT656 RX Error */
	SSIF_INT_SUB_LVDS_DONE, /**< Sub-LVDS Done */
	SSIF_INT_MIPI_RX_DONE,  /**< MIPI RX Done */
	SSIF_INT_MIPI_TX_DONE,  /**< MIPI TX Done */
	NUM_OF_SSIF_INT			/**< Interrupt Total Number */
};

/**
 * @enum pp_ssif_bit_set
 * @brief 1bit Register값 설정을 위한 enumeration
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
enum pp_ssif_bit_set{
	SSIF_LOW,	/**< 1bit를 0으로 설정 */
	SSIF_HIGH	/**< 1bit를 1로 설정 */
};

/**
 * @enum pp_ssif_all_set
 * @brief 32bit Register값 설정을 위한 enumeration
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
enum pp_ssif_all_set{
	SSIF_ALL_LOW,								/**< 32bit 모두 0으로 설정 */
	SSIF_ALL_HIGH = 0xFFFFFFFF	/**< 32bit 모두 1로 설정 */
};

/**
 * @enum pp_ssif_mode_set
 * @brief Sensor의 Mode를 선택하기 위한 enumeration
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
enum pp_ssif_mode_set {
	SSIF_MODE0,	/**< Sensor Mode 0 */
	SSIF_MODE1,	/**< Sensor Mode 1 */
	SSIF_MODE2,	/**< Sensor Mode 2 */
	SSIF_MODE3,	/**< Sensor Mode 3 */
	SSIF_MODE4,	/**< Sensor Mode 4 */
	SSIF_MODE5,	/**< Sensor Mode 5 */
	SSIF_MODE6,	/**< Sensor Mode 6 */
	SSIF_MODE7,	/**< Sensor Mode 7 */
	SSIF_MODE8,	/**< Sensor Mode 8 */
	SSIF_MODE9,	/**< Sensor Mode 9 */
	SSIF_MODE_NONE	/**< Sensor Mode None (앞의 다른 모드가 아닌경우 선택) */
};

/**
 * @enum pp_ssif_sensor_ch_num
 * @brief DSP의 SubLVDS입력 채널을 선택하기 위한 enumeration
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
enum pp_ssif_sensor_ch_num {
	DSP_CH_0,	/**< SubLVDS Channel 0 */
	DSP_CH_1,	/**< SubLVDS Channel 1 */
	DSP_CH_2,	/**< SubLVDS Channel 2 */
	DSP_CH_3,	/**< SubLVDS Channel 3 */
	DSP_CH_4,	/**< SubLVDS Channel 4 */
	DSP_CH_5,	/**< SubLVDS Channel 5 */
	DSP_CH_6,	/**< SubLVDS Channel 6 */
	DSP_CH_7,	/**< SubLVDS Channel 7 */
	DSP_CH_8,	/**< SubLVDS Channel 8 */
	DSP_CH_9,	/**< SubLVDS Channel 9 */
	DSP_CH_10,	/**< SubLVDS Channel 10 */
	DSP_CH_11,	/**< SubLVDS Channel 11 */
	DSP_CH_12,	/**< SubLVDS Channel 12 */
	DSP_CH_13,	/**< SubLVDS Channel 13 */
	DSP_CH_14,	/**< SubLVDS Channel 14 */
	DSP_CH_15	/**< SubLVDS Channel 15 */
};

/**
 * @enum ssif_user_defined_int_selection
 * @brief SSIF user defined interrupt 선택을 위한 Enumeration
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
enum ssif_user_defined_int_selection {
	SSIF_USER_DEFINED_INT_0, /**< SSIF User Defined Interrupt 0 Selection */
	SSIF_USER_DEFINED_INT_1, /**< SSIF User Defined Interrupt 1 Selection */
	SSIF_USER_DEFINED_INT_2, /**< SSIF User Defined Interrupt 2 Selection */
	SSIF_USER_DEFINED_INT_3, /**< SSIF User Defined Interrupt 3 Selection */
	SSIF_USER_DEFINED_INT_4, /**< SSIF User Defined Interrupt 4 Selection */
	SSIF_USER_DEFINED_INT_5, /**< SSIF User Defined Interrupt 5 Selection */
	SSIF_USER_DEFINED_INT_6, /**< SSIF User Defined Interrupt 6 Selection */
};


/**
 * @enum ssif_onoff
 * @brief SSIF On/ Off 선택을 위한 Enumeration
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
enum ssif_onoff {
	SSIF_OFF,	/**< 동작 및 선택 OFF 를 위한 인자 */
	SSIF_ON		/**< 동작 및 선택 ON 을 위한 인자 */
};

/**
 * @enum sub_lvds_mode
 * @brief SubLVDS 모드 선택을 위한 Enumeration
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
enum sub_lvds_mode {
	SLVDS_CLK1_8_DATA,	/**< 1번 Clock 사용,  8 Data(D4~D11) 사용 */
	SLVDS_CLK1_10_DATA,	/**< 1번 Clock 사용, 10 Data(D3~D12) 사용 */
	SLVDS_CLK1_12_DATA,	/**< 1번 Clock 사용, 12 Data(D2~D13) 사용 */
	SLVDS_CLK1_16_DATA,	/**< 1번 Clock 사용, 16 Data(D0~D15) 사용 */
	SLVDS_CLK0_4_DATA,	/**< 0번 Clock 사용, 4 Data(D0~D3) 사용 */
	SLVDS_CLK1_4_DATA,	/**< 1번 Clock 사용, 4 Data(D4~D7) 사용 */
	SLVDS_CLK2_4_DATA,	/**< 2번 Clock 사용, 4 Data(D8~D11) 사용 */
	SLVDS_CLK3_4_DATA,	/**< 3번 Clock 사용, 4 Data(D12~D15) 사용 */
	SLVDS_CLK0_CLK1_8_DATA,				/**< 0, 1번 Clock 사용, 		 8 Data(D0~D7)  사용 */
	SLVDS_CLK0_CLK1_CLK2_12_DATA,		/**< 0, 1, 2번 Clock 사용, 	12 Data(D0~D11) 사용 */
	SLVDS_CLK0_CLK1_CLK2_CLK3_16_DATA,	/**< 0, 1, 2, 3번 Clock 사용,16 Data(D0~D15) 사용 */
	SLVDS_CLK0_CLK2_4_DATA,		/**< 0, 2번 Clock 사용, 4 Data(D2~D3, D10~D11) 사용 */
	SLVDS_CLK0_CLK2_8_DATA,		/**< 0, 2번 Clock 사용, 4 Data(D0~D3,  D8~D11) 사용 */
	SLVDS_CLK0_CLK2_10_DATA,	/**< 0, 2번 Clock 사용, 4 Data(D0~D4,  D8~D12) 사용 */
	SLVDS_CLK0_CLK2_12_DATA,	/**< 0, 2번 Clock 사용, 4 Data(D0~D5,  D8~D13) 사용 */
	SLVDS_CLK0_CLK2_16_DATA		/**< 0, 2번 Clock 사용, 4 Data(D0~D7,  D8~D15) 사용 */
};

/**
 * @enum sub_lvds_bit_width
 * @brief Bit width 설정을 위한 Enumeration
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
enum sub_lvds_bit_width {
	SLVDS_BIT_8,	/**< bitwidth  8 bit */
	SLVDS_BIT_10,	/**< bitwidth 10 bit */
	SLVDS_BIT_12,	/**< bitwidth 12 bit */
	SLVDS_BIT_14,	/**< bitwidth 14 bit */
	SLVDS_BIT_16	/**< bitwidth 16 bit */
};


/*
  *		Struct
  */

/**
 * @struct pp_ssif_user_defined_int_info
 * @brief PP SSIF user defined 설정 을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_ssif_user_defined_int_info {
	unsigned short hsync_conut; /**< HSYNC count 설정 */
	unsigned short clock_conut; /**< Clock count 설정 */
};

/**
 * @struct pp_ssif_cntl_val
 * @brief SubLVDS 설정 을 위한 Structure
 *
 * @author Kim Sung Hoon, Cho Deok Eun
 */
struct pp_ssif_cntl_val {
	unsigned int		ssif_cntl_ssg_on;				/**< Sync Signal Generator On 설정 */
	unsigned int		ssif_cntl_para_on;			/**< Parallel Interface On 설정 */
	unsigned int		ssif_cntl_sync_high;		/**< Sync Signal을 강제로 'High'가 되도록 설정 */
	unsigned int		ssif_cntl_vsync_inv;		/**< Vsync Signal을 Inverse 시키도록 설정 */
	unsigned int		ssif_cntl_hsync_inv;		/**< Hsync Signal을 Inverse 시키도록 설정 */
	unsigned int		ssif_cntl_sync_io_sel;	/**< Sync의 I/O 선택 */
	unsigned int		ssif_cntl_sync_outsel;	/**< Sync 출력 Reference Signal을 설정 */
	unsigned int		ssif_cntl_intr_sel;			/**< Interrupt의 Reference Signal을 설정 */
	unsigned int		ssif_cntl_refsig_mask;	/**< Reference Signal의 Mask */
	unsigned int		ssif_cntl_refsig_sel;		/**< Reference Signal의 선택을 설정 */
	unsigned int		ssif_cntl_refsig_on;		/**< Reference Signal의 동작 On 설정 */
};

/**
 * @struct sub_lvds_info
 * @brief SubLVDS 설정 을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct sub_lvds_info {
	enum sub_lvds_mode mode; 			/**< SubLVDS Mode 설정 */
	enum sub_lvds_bit_width bit_width;  /**< SubLVDS bit width 설정 */
};

/**
 * @struct pp_ssif_pwm_val
 * @brief PWM Reference Signal의 Rising/Falling Timing 설정을 위한 Structure
 *
 * @author Cho Deok Eun
 */
struct pp_ssif_pwm_val {
	unsigned int		ssif_pwm_hsync;
	unsigned int		ssif_pwm_clk;
};

/**
 * @struct pp_ssif_ssg_val
 * @brief Sensor 동작을 위한 VD/HD Signal을 생성하는 SSG(Sync Signal Generator)	<br>
 *				설정을 위한 Structure
 *
 * @author Cho Deok Eun
 */
struct pp_ssif_ssg_val {
	unsigned int		vsync_hrise;	/**< VSync의 Rising Timing 설정 (HSync Count값 참조) */
	unsigned int		vsync_hfall;	/**< VSync의 Falling Timing 설정 (HSync Count값 참조) */
	unsigned int		vsync_crise;	/**< VSync의 Rising Timing 설정 (Clock Count값 참조) */
	unsigned int		vsync_cfall;	/**< VSync의 Falling Timing 설정 (Clock Count값 참조) */
	unsigned int		hsync_crise;	/**< HSync의 Rising Timing 설정 (Clock Count값 참조) */
	unsigned int		hsync_cfall;	/**< HSync의 Falling Timing 설정 (Clock Count값 참조) */
	unsigned int		except_hsync0;	/**< 주기가 다른 HSync 0번 선택 (HSync Count값 참조) */
	unsigned int		except_crise0;	/**< 주기가 다른 0번 HSync의 Rising Timing 설정 (Clock Count값 참조) */
	unsigned int		except_cfall0;  /**< 주기가 다른 0번 HSync의 Falling Timing 설정 (Clock Count값 참조) */
	unsigned int		except_hsync1;	/**< 주기가 다른 HSync 1번 선택 (HSync Count값 참조) */
	unsigned int		except_crise1;	/**< 주기가 다른 0번 HSync의 Rising Timing 설정 (Clock Count값 참조) */
	unsigned int		except_cfall1;  /**< 주기가 다른 0번 HSync의 Falling Timing 설정 (Clock Count값 참조) */
	unsigned int		regset_hsync;  /**< Register를 Setting하는 Timing 설정 (HSync Count값 참조) */
	unsigned int		regset_clk;  /**< Register를 Setting하는 Timing 설정 (Clock Count값 참조) */
};

/**
 * @struct pp_ssif_serial_if_ctrl_val
 * @brief Serial Interface Control
 *
 * @author Cho Deok Eun
 */
struct pp_ssif_serial_if_ctrl_val {
	unsigned int		seri_des_bw;	/**< Bitwidth Select */
	unsigned int		seri_sync_mask;	/**< Sync Bit Mask */
	unsigned int		seri_data_mask;	/**< Data Bit Mask */
	unsigned int		seri_sync_length;	/**< Sync Code Length */
	unsigned int		seri_data_length;	/**< Control Code Length */
	unsigned int		seri_in_shift;	/**< Input Data Shift */
	unsigned int		seri_out_shift;	/**< Output Data Shift */
	unsigned int		seri_vsize;	/**< Image Vertical Size */
	unsigned int		seri_hsize;	/**< Image Horizontal Size */
	unsigned int		seri_regset_hsync;	/**< Register Setting Timing HSync */
	unsigned int		seri_regset_clk;	/**< Register Setting Timing Clock */
	unsigned int		seri_on;	/**< Serial Interface On */
	unsigned int		seri_sw;	/**< Serial Interface Switch */

	unsigned int		seri_msblsb_sel;	/**< MSB/LSB Select */
	unsigned int		seri_hispi_strs;	/**< HISPI Sream-S Type Select */
	unsigned int		seri_ch_cntl_on;	/**< Channel Conltrol On */
	unsigned int		seri_hsync_sel;	/**< Hsync Select Conltrol */
	unsigned int		seri_main_sync_sel;	/**< Main Sync Select */
	unsigned int		seri_cnt_start_sel;	/**< Serial Count Start Select */

};

/**
 * @struct pp_ssif_serial_if_scode_val
 * @brief Special Case : Sync Code Control
 *
 * @author Cho Deok Eun
 */
struct pp_ssif_serial_if_scode_val {
	unsigned int		scode_1st;	/**< 1st Sync Code */
	unsigned int		scode_2nd;	/**< 2nd Sync Code */
	unsigned int		scode_3rd;	/**< 3rd Sync Code */
	unsigned int		scode_4th;	/**< 4th Sync Code : Test Register */
	unsigned int		scode_sof;	/**< Control Code : Start of Frame */
	unsigned int		scode_eof;	/**< Control Code : End of Frame */
	unsigned int		scode_sol;	/**< Control Code : Start of Line */
	unsigned int		scode_eol;	/**< Control Code : End of Line */
};

/**
 * @struct pp_ssif_serial_if_val
 * @brief Serial Interface Control
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct pp_ssif_serial_if_val {
	struct pp_ssif_serial_if_ctrl_val   serial_if_cntl_val;	/**< Serial Interface Control */
	struct pp_ssif_serial_if_scode_val  serial_if_scode_val;	/**< Sync/Control Code Control */
};

/**
 * @struct pp_ssif_asff_val
 * @brief Async FIFO Control
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct pp_ssif_asff_val {
	unsigned int		asff_seriin_sel;	/**< Serial Interface Select */
	unsigned int		asff_chsw;	/**< Channel Switch */
	unsigned int		asff_outsel_odd_0;	/**< Channel Input Select for Bayer Formatter Channel #0 in ODD Number HSync */
	unsigned int		asff_outsel_odd_1;	/**< Channel Input Select for Bayer Formatter Channel #1 in ODD Number HSync */
	unsigned int		asff_outsel_odd_2;	/**< Channel Input Select for Bayer Formatter Channel #2 in ODD Number HSync */
	unsigned int		asff_outsel_odd_3;	/**< Channel Input Select for Bayer Formatter Channel #3 in ODD Number HSync */
	unsigned int		asff_outsel_odd_4;	/**< Channel Input Select for Bayer Formatter Channel #4 in ODD Number HSync */
	unsigned int		asff_outsel_odd_5;	/**< Channel Input Select for Bayer Formatter Channel #5 in ODD Number HSync */
	unsigned int		asff_outsel_odd_6;	/**< Channel Input Select for Bayer Formatter Channel #6 in ODD Number HSync */
	unsigned int		asff_outsel_odd_7;	/**< Channel Input Select for Bayer Formatter Channel #7 in ODD Number HSync */
	unsigned int		asff_outsel_odd_8;	/**< Channel Input Select for Bayer Formatter Channel #8 in ODD Number HSync */
	unsigned int		asff_outsel_odd_9;	/**< Channel Input Select for Bayer Formatter Channel #9 in ODD Number HSync */
	unsigned int		asff_outsel_odd_10;	/**< Channel Input Select for Bayer Formatter Channel #10 in ODD Number HSync */
	unsigned int		asff_outsel_odd_11;	/**< Channel Input Select for Bayer Formatter Channel #11 in ODD Number HSync */
	unsigned int		asff_outsel_odd_12;	/**< Channel Input Select for Bayer Formatter Channel #12 in ODD Number HSync */
	unsigned int		asff_outsel_odd_13;	/**< Channel Input Select for Bayer Formatter Channel #13 in ODD Number HSync */
	unsigned int		asff_outsel_odd_14;	/**< Channel Input Select for Bayer Formatter Channel #14 in ODD Number HSync */
	unsigned int		asff_outsel_odd_15;	/**< Channel Input Select for Bayer Formatter Channel #15 in ODD Number HSync */
	unsigned int		asff_outsel_even_0;	/**< Channel Input Select for Bayer Formatter Channel #0 in EVEN Number HSync */
	unsigned int		asff_outsel_even_1;	/**< Channel Input Select for Bayer Formatter Channel #1 in EVEN Number HSync */
	unsigned int		asff_outsel_even_2;	/**< Channel Input Select for Bayer Formatter Channel #2 in EVEN Number HSync */
	unsigned int		asff_outsel_even_3;	/**< Channel Input Select for Bayer Formatter Channel #3 in EVEN Number HSync */
	unsigned int		asff_outsel_even_4;	/**< Channel Input Select for Bayer Formatter Channel #4 in EVEN Number HSync */
	unsigned int		asff_outsel_even_5;	/**< Channel Input Select for Bayer Formatter Channel #5 in EVEN Number HSync */
	unsigned int		asff_outsel_even_6;	/**< Channel Input Select for Bayer Formatter Channel #6 in EVEN Number HSync */
	unsigned int		asff_outsel_even_7;	/**< Channel Input Select for Bayer Formatter Channel #7 in EVEN Number HSync */
	unsigned int		asff_outsel_even_8;	/**< Channel Input Select for Bayer Formatter Channel #8 in EVEN Number HSync */
	unsigned int		asff_outsel_even_9;	/**< Channel Input Select for Bayer Formatter Channel #9 in EVEN Number HSync */
	unsigned int		asff_outsel_even_10;	/**< Channel Input Select for Bayer Formatter Channel #10 in EVEN Number HSync */
	unsigned int		asff_outsel_even_11;	/**< Channel Input Select for Bayer Formatter Channel #11 in EVEN Number HSync */
	unsigned int		asff_outsel_even_12;	/**< Channel Input Select for Bayer Formatter Channel #12 in EVEN Number HSync */
	unsigned int		asff_outsel_even_13;	/**< Channel Input Select for Bayer Formatter Channel #13 in EVEN Number HSync */
	unsigned int		asff_outsel_even_14;	/**< Channel Input Select for Bayer Formatter Channel #14 in EVEN Number HSync */
	unsigned int		asff_outsel_even_15;	/**< Channel Input Select for Bayer Formatter Channel #15 in EVEN Number HSync */
	unsigned int		asff_outsel_mipi_sel;	/**< MIPI Output Select : Test Register */
	unsigned int		asff_still_2;	/**< Still 2 Path Select */
	unsigned int		asff_spara_sw;	/**< Serial Parallel Interface Switch */
};

/**
 * @struct pp_ssif_bayform_wr_val
 * @brief Bayer Formatter Write Control
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct pp_ssif_bayform_wr_val {
	unsigned short		bayform_wr_dptr_0;	/**< Write Pointer for 2nd Hsync */
	unsigned short		bayform_wr_dptr_1;	/**< Write Pointer for 3rd Hsync */
	unsigned short		bayform_wr_dptr_2;	/**< Write Pointer for 4th Hsync */
	unsigned short		bayform_wr_dptr_3;	/**< Write Pointer for 5th Hsync */
	unsigned short		bayform_wr_dptr_4;	/**< Write Pointer for 6th Hsync */
	unsigned short		bayform_wr_dptr_5;	/**< Write Pointer for 7th Hsync */
	unsigned short		bayform_wr_dptr_6;	/**< Write Pointer for 8th Hsync */
	unsigned short		bayform_wr_strt_0;	/**< Write Start Address for 1st Hsync */
	unsigned short		bayform_wr_strt_1;	/**< Write Start Address for 2nd Hsync */
	unsigned short		bayform_wr_strt_2;	/**< Write Start Address for 3rd Hsync */
	unsigned short		bayform_wr_strt_3;	/**< Write Start Address for 4th Hsync */
	unsigned short		bayform_wr_strt_4;	/**< Write Start Address for 5th Hsync */
	unsigned short		bayform_wr_strt_5;	/**< Write Start Address for 6th Hsync */
	unsigned short		bayform_wr_strt_6;	/**< Write Start Address for 7th Hsync */
	unsigned short		bayform_wr_strt_7;	/**< Write Start Address for 8th Hsync */
	unsigned short		bayform_wr_intvl_00;	/**< Write Address interval for 1st Hsync 0 */
	unsigned short		bayform_wr_intvl_01;	/**< Write Address interval for 1st Hsync 1 */
	unsigned short		bayform_wr_intvl_02;	/**< Write Address interval for 1st Hsync 2 */
	unsigned short		bayform_wr_intvl_03;	/**< Write Address interval for 1st Hsync 3 */
	unsigned short		bayform_wr_intvl_10;	/**< Write Address interval for 2nd Hsync 0 */
	unsigned short		bayform_wr_intvl_11;	/**< Write Address interval for 2nd Hsync 1 */
	unsigned short		bayform_wr_intvl_12;	/**< Write Address interval for 2nd Hsync 2 */
	unsigned short		bayform_wr_intvl_13;	/**< Write Address interval for 2nd Hsync 3 */
	unsigned short		bayform_wr_intvl_20;	/**< Write Address interval for 3rd Hsync 0 */
	unsigned short		bayform_wr_intvl_21;	/**< Write Address interval for 3rd Hsync 1 */
	unsigned short		bayform_wr_intvl_22;	/**< Write Address interval for 3rd Hsync 2 */
	unsigned short		bayform_wr_intvl_23;	/**< Write Address interval for 3rd Hsync 3 */
	unsigned short		bayform_wr_intvl_30;	/**< Write Address interval for 4th Hsync 0 */
	unsigned short		bayform_wr_intvl_31;	/**< Write Address interval for 4th Hsync 1 */
	unsigned short		bayform_wr_intvl_32;	/**< Write Address interval for 4th Hsync 2 */
	unsigned short		bayform_wr_intvl_33;	/**< Write Address interval for 4th Hsync 3 */
	unsigned short		bayform_wr_intvl_40;	/**< Write Address interval for 5th Hsync 0 */
	unsigned short		bayform_wr_intvl_41;	/**< Write Address interval for 5th Hsync 1 */
	unsigned short		bayform_wr_intvl_42;	/**< Write Address interval for 5th Hsync 2 */
	unsigned short		bayform_wr_intvl_43;	/**< Write Address interval for 5th Hsync 3 */
	unsigned short		bayform_wr_intvl_50;	/**< Write Address interval for 6th Hsync 0 */
	unsigned short		bayform_wr_intvl_51;	/**< Write Address interval for 6th Hsync 1 */
	unsigned short		bayform_wr_intvl_52;	/**< Write Address interval for 6th Hsync 2 */
	unsigned short		bayform_wr_intvl_53;	/**< Write Address interval for 6th Hsync 3 */
	unsigned short		bayform_wr_intvl_60;	/**< Write Address interval for 7th Hsync 0 */
	unsigned short		bayform_wr_intvl_61;	/**< Write Address interval for 7th Hsync 1 */
	unsigned short		bayform_wr_intvl_62;	/**< Write Address interval for 7th Hsync 2 */
	unsigned short		bayform_wr_intvl_63;	/**< Write Address interval for 7th Hsync 3 */
	unsigned short		bayform_wr_intvl_70;	/**< Write Address interval for 8th Hsync 0 */
	unsigned short		bayform_wr_intvl_71;	/**< Write Address interval for 8th Hsync 1 */
	unsigned short		bayform_wr_intvl_72;	/**< Write Address interval for 8th Hsync 2 */
	unsigned short		bayform_wr_intvl_73;	/**< Write Address interval for 8th Hsync 3 */
	unsigned short		bayform_wr_effect;	/**< Write Effect Size */
	unsigned short		bayform_wr_1hd_div;	/**< Write 1 HD Divide : Test Register */
	unsigned short		bayform_wr_intvl;	/**< Write Interval Number */
	unsigned short		bayform_wr_comb;	/**< Write Combine Number */
};

/**
 * @struct pp_ssif_bayform_ctrl_val
 * @brief Bayer Formatter Main Control
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct pp_ssif_bayform_ctrl_val {
	unsigned short		bayform_rd_hsync_blank;	/**< Read Hsync Blank Size */
	unsigned short		bayform_rd_hsync_effect;	/**< Read Hsync Effect Size */
	unsigned short		bayform_rd_hs_vob_start;	/**< Read OB Vertical Start Number */
	unsigned short		bayform_rd_hs_vob_size;	/**< Read OB Vertical Size Number */
	unsigned short		bayform_rd_hs_veff_start;	/**< Read Effect Vertical Start Number */
	unsigned short		bayform_rd_hs_veff_size;	/**< Read Effect Vertical Size Number */
	unsigned short		bayform_rd_hs_sub_start_0;	/**< Sub HSync for New AF/FE Start Number 0 */
	unsigned short		bayform_rd_hs_sub_vsize_0;	/**< Sub HSync for New AF/FE Vertical Size 0 */
	unsigned short		bayform_rd_hs_sub_blank_0;	/**< Sub HSync for New AF/FE Read Hsync Blank Size 0 */
	unsigned short		bayform_rd_hs_sub_effect_0;	/**< Sub HSync for New AF/FE Read Hsync Effect Size 0 */
	unsigned short		bayform_rd_hs_sub_start_1;	/**< Sub HSync for New AF/FE Start Number 1 */
	unsigned short		bayform_rd_hs_sub_vsize_1;	/**< Sub HSync for New AF/FE Vertical Size 2 */
	unsigned short		bayform_rd_hs_sub_blank_1;	/**< Sub HSync for New AF/FE Read Hsync Blank Size 1 */
	unsigned short		bayform_rd_hs_sub_effect_1;	/**< Sub HSync for New AF/FE Read Hsync Effect Size 1 */
	unsigned short		bayform_rd_hs_left_ob;	/**< Left/Right OB Select */
	unsigned short		bayform_rd_hs_ob_hsize;	/**< OB Image Size Value */
	unsigned short		bayform_wr_ch;	/**< Bayer Formatter Write Channel Select */
	unsigned short		bayform_rd_ch;	/**< Bayer Formatter Read Channel Select */
	unsigned short		bayform_rd_divide; /**< Bayer Formatter Read Divider Select */
};

/**
 * @struct pp_ssif_bayform_rd_val
 * @brief Bayer Formatter Read Each Channel
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct pp_ssif_bayform_rd_val {
	unsigned short		bayform_rd_startsram_0;	/**< Start SRAM Select 0 */
	unsigned short		bayform_rd_startsram_1;	/**< Start SRAM Select 1 */
	unsigned short		bayform_rd_startsram_2;	/**< Start SRAM Select 2 */
	unsigned short		bayform_rd_startsram_3;	/**< Start SRAM Select 3 */
	unsigned short		bayform_rd_startaddr_0;	/**< Start Address Select 0 */
	unsigned short		bayform_rd_startaddr_1;	/**< Start Address Select 0 */
	unsigned short		bayform_rd_startaddr_2;	/**< Start Address Select 0 */
	unsigned short		bayform_rd_startaddr_3;	/**< Start Address Select 0 */
	unsigned short		bayform_rd_mem_intvl_00;	/**< Memory Interval Select Select for 1st Hsync 0 */
	unsigned short		bayform_rd_mem_intvl_01;	/**< Memory Interval Select Select for 1st Hsync 1 */
	unsigned short		bayform_rd_mem_intvl_02;	/**< Memory Interval Select Select for 1st Hsync 2 */
	unsigned short		bayform_rd_mem_intvl_03;	/**< Memory Interval Select Select for 1st Hsync 3 */
	unsigned short		bayform_rd_mem_intvl_04;	/**< Memory Interval Select Select for 1st Hsync 4 */
	unsigned short		bayform_rd_mem_intvl_05;	/**< Memory Interval Select Select for 1st Hsync 5 */
	unsigned short		bayform_rd_mem_intvl_10;	/**< Memory Interval Select Select for 2nd Hsync 0 */
	unsigned short		bayform_rd_mem_intvl_11;	/**< Memory Interval Select Select for 2nd Hsync 1 */
	unsigned short		bayform_rd_mem_intvl_12;	/**< Memory Interval Select Select for 2nd Hsync 2 */
	unsigned short		bayform_rd_mem_intvl_13;	/**< Memory Interval Select Select for 2nd Hsync 3 */
	unsigned short		bayform_rd_mem_intvl_14;	/**< Memory Interval Select Select for 2nd Hsync 4 */
	unsigned short		bayform_rd_mem_intvl_15;	/**< Memory Interval Select Select for 2nd Hsync 5 */
	unsigned short		bayform_rd_mem_intvl_20;	/**< Memory Interval Select Select for 3rd Hsync 0 */
	unsigned short		bayform_rd_mem_intvl_21;	/**< Memory Interval Select Select for 3rd Hsync 1 */
	unsigned short		bayform_rd_mem_intvl_22;	/**< Memory Interval Select Select for 3rd Hsync 2 */
	unsigned short		bayform_rd_mem_intvl_23;	/**< Memory Interval Select Select for 3rd Hsync 3 */
	unsigned short		bayform_rd_mem_intvl_24;	/**< Memory Interval Select Select for 3rd Hsync 4 */
	unsigned short		bayform_rd_mem_intvl_25;	/**< Memory Interval Select Select for 3rd Hsync 5 */
	unsigned short		bayform_rd_mem_intvl_30;	/**< Memory Interval Select Select for 4th Hsync 0 */
	unsigned short		bayform_rd_mem_intvl_31;	/**< Memory Interval Select Select for 4th Hsync 1 */
	unsigned short		bayform_rd_mem_intvl_32;	/**< Memory Interval Select Select for 4th Hsync 2 */
	unsigned short		bayform_rd_mem_intvl_33;	/**< Memory Interval Select Select for 4th Hsync 3 */
	unsigned short		bayform_rd_mem_intvl_34;	/**< Memory Interval Select Select for 4th Hsync 4 */
	unsigned short		bayform_rd_mem_intvl_35;	/**< Memory Interval Select Select for 4th Hsync 5 */
	unsigned short		bayform_rd_mem_intvl;	/**< Memory Interval Number Select Select */
	unsigned short		bayform_rd_intvl_00;	/**< Address Interval Select Select for 1st Hsync 0 */
	unsigned short		bayform_rd_intvl_01;	/**< Address Interval Select Select for 1st Hsync 1 */
	unsigned short		bayform_rd_intvl_02;	/**< Address Interval Select Select for 1st Hsync 2 */
	unsigned short		bayform_rd_intvl_03;	/**< Address Interval Select Select for 1st Hsync 3 */
	unsigned short		bayform_rd_intvl_10;	/**< Address Interval Select Select for 2nd Hsync 0 */
	unsigned short		bayform_rd_intvl_11;	/**< Address Interval Select Select for 2nd Hsync 1 */
	unsigned short		bayform_rd_intvl_12;	/**< Address Interval Select Select for 2nd Hsync 2 */
	unsigned short		bayform_rd_intvl_13;	/**< Address Interval Select Select for 2nd Hsync 3 */
	unsigned short		bayform_rd_intvl_20;	/**< Address Interval Select Select for 3rd Hsync 0 */
	unsigned short		bayform_rd_intvl_21;	/**< Address Interval Select Select for 3rd Hsync 1 */
	unsigned short		bayform_rd_intvl_22;	/**< Address Interval Select Select for 3rd Hsync 2 */
	unsigned short		bayform_rd_intvl_23;	/**< Address Interval Select Select for 3rd Hsync 3 */
	unsigned short		bayform_rd_intvl_30;	/**< Address Interval Select Select for 4th Hsync 0 */
	unsigned short		bayform_rd_intvl_31;	/**< Address Interval Select Select for 4th Hsync 1 */
	unsigned short		bayform_rd_intvl_32;	/**< Address Interval Select Select for 4th Hsync 2 */
	unsigned short		bayform_rd_intvl_33;	/**< Address Interval Select Select for 4th Hsync 3 */
	unsigned short		bayform_rd_intvl;	/**< Address Interval Number Select Select */
	unsigned short		bayform_rd_hs_ob_hstartofst;	/**< Horizontally OB Start Address Offset */
	unsigned short		bayform_rd_hs_ob_sramofst;	/**< Horizontally OB Start SRAM Offset */
};

/**
 * @struct pp_ssif_bayform_val
 * @brief Bayer Formatter Control Structure
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct pp_ssif_bayform_val {
	struct pp_ssif_bayform_wr_val	bayform_wr_val_ch_0;	/**< Bayer Formatter Write Channel Control 0 */
	struct pp_ssif_bayform_wr_val	bayform_wr_val_ch_1;	/**< Bayer Formatter Write Channel Control 1 */
	struct pp_ssif_bayform_wr_val	bayform_wr_val_ch_2;	/**< Bayer Formatter Write Channel Control 2 */
	struct pp_ssif_bayform_wr_val	bayform_wr_val_ch_3;	/**< Bayer Formatter Write Channel Control 3 */
	struct pp_ssif_bayform_ctrl_val	bayform_cntl_val;	/**< Bayer Formatter Control */
	struct pp_ssif_bayform_rd_val	bayform_rd_val_ch_0;	/**< Bayer Formatter Read Channel 0 Control */
	struct pp_ssif_bayform_rd_val	bayform_rd_val_ch_1;	/**< Bayer Formatter Read Channel 1 Control */
	struct pp_ssif_bayform_rd_val	bayform_rd_val_ch_2;	/**< Bayer Formatter Read Channel 2 Control */
	struct pp_ssif_bayform_rd_val	bayform_rd_val_ch_3;	/**< Bayer Formatter Read Channel 3 Control */
};

/**
 * @struct pp_ssif_outcntl_val
 * @brief Sensor I/F Output Control Register Control Value
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct pp_ssif_outcntl_val {
	unsigned short		outcntl_vtot_ofst;	/**< Total VSYNC Start Offset */
	unsigned short		outcntl_vtot_size;	/**< Total VSYNC Size */
	unsigned short		outcntl_vob_ofst;	/**< Top/Bottom OB Vertical Start Number */
	unsigned short		outcntl_vob_size;	/**< Top/Bottom OB Vertical Size */
	unsigned short		outcntl_vact_ofst;	/**< Effect Image Vertical Start Number */
	unsigned short		outcntl_vact_size;	/**< Effect Image Vertical Size */
	unsigned short		outcntl_hact_ofst;	/**< Effect HSync Start Offset Value */
	unsigned short		outcntl_hact_size;	/**< Effect HSync Size Value */
	unsigned short		outcntl_vaf_ofst;	/**< Vertical New AF Offset */
	unsigned short		outcntl_vaf_size;	/**< Vertical New AF Size */
	unsigned short		outcntl_haf_ofst;	/**< Horizontal New AF Offset */
	unsigned short		outcntl_haf_size;	/**< Horizontal New AF Size */
	unsigned short		outcntl_mask_af;	/**< Masking for New AF */
	unsigned short		outcntl_mask_pp;	/**< Masking for PP */
};

/**
 * @struct pp_ssif_vs_val
 * @brief Video Stabilizer Control Register Control Value
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct pp_ssif_vs_val {
	unsigned short		bayform_dis_on;	/**< Digital Image Stabilizer On */
	unsigned short		bayform_clip_on;	/**< Image Clip On */
	unsigned short		bayform_output_ch_num;	/**< Output Channel Number */
	unsigned short		bayform_ssg_dis_xshft;	/**< DIS X Shift Value */
	unsigned short		bayform_ssg_dis_xofst;	/**< DIS X Offset Value */
	unsigned short		bayform_ssg_dis_xlimt;	/**< DIS X Limit Value */
	unsigned short		bayform_ssg_dis_xsize;	/**< DIS X Size Value */
	unsigned short		bayform_dis_yshft;	/**< DIS Y Shift Value */
	unsigned short		bayform_dis_yofst;	/**< DIS Y Offset Value */
	unsigned short		bayform_dis_ylimt;	/**< DIS Y Limit Value */
	unsigned short		bayform_dis_ysize;	/**< DIS Y Size Value */
};

/**
 * @struct pp_ssif_clip_val
 * @brief Image Clip Control Register Control Value
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct pp_ssif_clip_val {
	unsigned short		dis_clip_on;	/**< Image Clip On Register Control Value */
	unsigned short		dis_clip_xofst;	/**< Image Clip X Offset Register Control Value */
	unsigned short		dis_clip_yofst;	/**< Image Clip Y Offset Register Control Value */
};

/************************************************************
 *
 *				MIPI Dependance Parameter
 *
 ************************************************************/

/**
 * @struct mipi_rx_ctrl0_val
 * @brief MIPI Receiver Control Register Control Value 0
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct mipi_rx_ctrl0_val {
	unsigned int		mipi_rx_endian_ch;	/**< MIPI Endian Select */
	unsigned int		mipi_rx_byte_msbsel;	/**< MIPI Byte MSB/LSB Select */
	unsigned int		mipi_rx_byte_ch;	/**< MIPI Byte Channel Select : Test Register */
	unsigned int		mipi_rx_raw_num;	/**< MIPI Byte RAW Format Select : Test Register */
	unsigned int		mipi_rx_raw16_effsel;	/**< MIPI RAW 16bit Effect Bit Select : Test Register */
};

/**
 * @struct mipi_rx_ctrl1_val
 * @brief MIPI Receiver Control Register Control Value 1
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct mipi_rx_ctrl1_val {
	unsigned int		mipi_rx_656out_sel;	/**< 656 Input Select */
	unsigned int		mipi_rx_yuv_num;	/**< YUV Format Select */
	unsigned int		mipi_rx_yuv_ch;	/**< YUV Channel Select : Test Register */
	unsigned int		mipi_rx_on;	/**< MIPI Receiver On Register */
};

/**
 * @struct mipi_tx_ctrl0_val
 * @brief MIPI Tranciver Control Register Control Value
 *
 * @author Kim Sung Hoon, DeokEun Cho
 */
struct mipi_tx_ctrl0_val {
	unsigned int		mipi_tx_msblsb_ch;		/**< MIPI Tranciver MSB/LSB Select */
	unsigned int		mipi_tx_endian_ch;	/**< MIPI Tranciver Endian Select */
};

#endif /* PP_SSIF_USER_TYPE_DEF_H_ */
