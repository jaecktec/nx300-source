/**
 * @file pp_3a_type.h
 * @brief DRIMe4 PP 3A enumeration & structure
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

#ifndef PP_3A_USER_TYPE_DEF_H_
#define PP_3A_USER_TYPE_DEF_H_
#define	PP_3A_SUCCESS	 0	/**< 동작 결과 Success 인 경우 */
#define	PP_3A_FAIL	-1	/**< 동작 결과 Fail 인 경우 */

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

/**
 * @enum pp_3a_controller
 * @brief  Reset을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_controller {
	A3_CONTROLLER_INTERRUPT,	/**< Interrupt Logic 만 reset */
	A3_CONTROLLER_DMA,			/**< DMA Logic 만 reset */
	A3_CONTROLLER_RW,			/**< Control Logic 만 reset */
	A3_CONTROLLER_ALL			/**< 3A 전체 reset */
};

/**
 * @enum pp_3a_channel
 * @brief  3A 내부 데이터 채널 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_channel {
	A3_CHANNEL_1,	/**< 1채널 설정 */
	A3_CHANNEL_2,	/**< 2채널 설정 */
	A3_CHANNEL_4	/**< 4채널 설정 */
};

enum pp_3a_bit_shift_down {
	A3_0_BIT_SHIFT_DOWN,	/**<  0 Bit Shift Down */
	A3_1_BIT_SHIFT_DOWN,	/**<  0 Bit Shift Down */
	A3_2_BIT_SHIFT_DOWN,	/**<  0 Bit Shift Down */
	A3_3_BIT_SHIFT_DOWN	/**<  0 Bit Shift Down */
};

/**
 * @enum pp_3a_channel_config_value
 * @brief  0x008번 offset register 설정을 위한 채널별 셋팅값 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_channel_config_value {
	A3_CHANNEL_1_CONF_VAL = 0x1,		/**< 1채널 설정 */
	A3_CHANNEL_2_CONF_VAL = 0x5,		/**< 2채널 설정 */
	A3_CHANNEL_4_CONF_VAL = 0xF		/**< 4채널 설정 */
};

/**
 * @enum pp_3a_status
 * @brief  register Enable/Disable 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_status {
	A3_STATUS_DISABLE = 0,		/**< 비트 0 설정 */
	A3_STATUS_ENABLE = 1			/**< 비트 1 설정 */
};

/**
 * @enum pp_3a_filter_select
 * @brief  AF Sigma Input Source 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_filter_select {
	A3_IIR_SELECT = 0,	/**< IIR Filter Out을 AF Sigma Input Source로 설정 */
	A3_FIR_SELECT = 1		/**< FIR Filter Out을 AF Sigma Input Source로 설정 */
};

/**
 * @enum pp_3a_yg_select
 * @brief  AF Block의 Input Source Color 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_yg_select {
	A3_Y_SELECT = 0,		/**< Y Color를 AF Block Input Source로 설정 */
	A3_G_SELECT = 1		/**< G Color를 AF Block Input Source로 설정 */
};

/**
 * @enum pp_3a_mbp_win_select
 * @brief  MBP용 윈도우 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_mbp_win_select {
	A3_WIN_0_SELECT = 0,		/**< Window 0를 MBP Window로 설정 */
	A3_WIN_1_SELECT = 1		/**< Window 1을 MBP Window로 설정 */
};

/**
 * @enum pp_3a_sensor_type
 * @brief  Sensor Type 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_sensor_type {
	A3_Sensor_Normal = 0,		/**< AQUILA Sensor가 아닌 경우 설정 */
	A3_Sensor_Aquila = 1		/**< AQUILA Sensor인 경우 설정 */
};

/**
 * @enum pp_3a_ystep
 * @brief  두 Line 씩 data를 처리할 때 overlap 처리 여부 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_ystep {
	A3_YSTEP_OVERLAP = 0,		/**< Overlap 설정 */
	A3_YSTEP_NO_OVERLAP = 1		/**< No Overlap 설정(Default 설정임) */
};

/**
 * @enum pp_3a_intr_type
 * @brief  Interrupt type 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_intr_type {
	A3_INT_DMA,				/**< DMA Interrupt 설정 */
	A3_INT_LAPLACIAN,			/**< Laplacian Interrupt 설정 */
	A3_INT_AF0,				/**< AF0 Interrupt 설정 */
	A3_INT_AF1,				/**< AF1 Interrupt 설정 */
	A3_INT_HIST,				/**< Histogram Interrupt 설정 */
	A3_INT_AWB,				/**< AWB Interrupt 설정 */
	A3_INT_AE,				/**< AE Interrupt 설정 */
	A3_INT_OVERRUN_ERROR,	/**< DMA Error Case Interrupt 설정 */
	A3_INT_FULL_INTFLAG,		/**< DMA Buffer Full Error Interrupt 설정 */
	A3_INT_MAX
};

/**
 * @enum pp_3a_head_color
 * @brief  Sensor Bayer format 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_head_color {
	A3_HEADCOLOR_RGGB = 0x00000000,	/**< RGGB 설정 */
	A3_HEADCOLOR_GRBG = 0x11111111,	/**< GRBG 설정 */
	A3_HEADCOLOR_GBRG = 0x22222222,	/**< GBRG 설정 */
	A3_HEADCOLOR_BGGR = 0x33333333	/**< BGGR 설정 */
};

/**
 * @enum pp_3a_fir_type
 * @brief  FIR Filter Type 구별을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_fir_type {
	A3_NORAML_FIR_1 = 0,		/**< FIR 1 Type 설정 */
	A3_NORAML_FIR_2 = 1,		/**< FIR 2 Type 설정 */
	A3_NORAML_FIR_3 = 2,		/**< FIR 3 Type 설정 */
	A3_NORAML_FIR_MM = 3,	/**< FIR Min Max Type 설정 */
	A3_AQUILA_FIR_1 = 4,		/**< AQUILA FIR 1 Type 설정 */
	A3_AQUILA_FIR_2 = 5,		/**< AQUILA FIR 2 Type 설정 */
	A3_AQUILA_FIR_3 = 6,		/**< AQUILA FIR 3 Type 설정 */
	A3_AQUILA_FIR_MM = 7		/**< AQUILA FIR Min Max Type 설정 */
};

/**
 * @enum pp_3a_iir_type
 * @brief  IIR Filter Type 구별을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_iir_type {
	A3_IIR_IIR1 = 0,				/**< IIR 1 Type 설정 */
	A3_IIR_IIR2 = 1,				/**< IIR 2 Type 설정 */
	A3_AQUILA_IIR_IIR1 = 2,			/**< AQUILA IIR 1 Type 설정 */
	A3_AQUILA_IIR_IIR2 = 3,			/**< AQUILA IIR 2 Type 설정 */
	A3_8_SEGMENT_AE_KNEE = 4	/**< KNEE Type 설정 */
};

enum pp_3a_ae_awb_type {
	A3_AE = 0,
	A3_AWB = 1
};

enum pp_3a_af_clip_ctrl_type {
	A3_AF_CLIP_INNER = 0,
	A3_AF_CLIP_OUTER = 1
};

enum pp_3a_af_min_max_data_path_type {
	A3_AF_FIR1_INPUT,
	A3_AF_FIR1_OUT,
	A3_AF_FIR2_OUT,
	A3_AF_NO_SELECT	/**< NO_SELECT is same FIR1_INPUT */
};

/**
 * @enum pp_3a_knee_type
 * @brief  KNEE Type 구별을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_knee_type {
	A3_4_SEG_KNEE = 0,	/**< 4 Segment knee Type 설정 */
	A3_8_SEG_KNEE = 1	/**< 8 Segment knee Type 설정 */
};

/**
 * @enum pp_3a_input_path_type
 * @brief  3A Input Data Source Path 구별을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_input_path_type {
	A3_PP_END = 0,		/**< PP 끝 단의 data를 input data로 사용  */
	A3_PP_FRONT = 1,		/**< PP 앞 단의 data를 input data로 사용  */
	A3_PP_MID = 2,		/**< PP 중간 단의 data를 input data로 사용  */
	A3_PP_END_PATH = 3	/**< PP 끝 단의 data를 input data로 사용  */
};

/**
 * @enum pp_3a_reulst_mem_channel_offset
 * @brief  3A result mem의 채널 오프셋 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_reulst_mem_channel_offset {
	A3_1CH_SIGMA_OFFSET		=	0x00000,		/**< 1channel sigma offset  */
	A3_2CH_SIGMA_OFFSET 		=	0x10000,	/**< 2channel sigma offset  */
	A3_3CH_SIGMA_OFFSET 		=	0x20000,	/**< 3channel sigma offset  */
	A3_4CH_SIGMA_OFFSET 		=	0x30000,	/**< 4channel sigma offset  */
};

/**
 * @enum pp_3a_result_mem_Offset
 * @brief  3A result mem의 데이터 종류별 오프셋 설정을 위한 Enumeration
 *
 * @author Moon Kyoung Hwan
 */
enum pp_3a_result_mem_Offset {
	A3_AE_R_SIGMA_OFFSET			=	0x0000,	/**< AE R sigma offset  */
	A3_AE_GR_SIGMA_OFFSET			=	0x1000,	/**< AE GR sigma offset  */
	A3_AE_GB_SIGMA_OFFSET			=	0x2000,	/**< AE GB sigma offset  */
	A3_AE_B_SIGMA_OFFSET			=	0x3000,	/**< AE B sigma offset  */
	A3_AWB_R_SIGMA_OFFSET		=	0x4000,		/**< AWB R sigma offset  */
	A3_AWB_GR_SIGMA_OFFSET		=	0x5000,		/**< AWB GR sigma offset  */
	A3_AWB_GB_SIGMA_OFFSET		=	0x6000,		/**< AWB GB sigma offset  */
	A3_AWB_B_SIGMA_OFFSET		=	0x7000,		/**< AWB B sigma offset  */
	A3_AWB_COUNT_SIGMA_OFFSET	=	0x8000,		/**< AWB Count sigma offset  */
	A3_AF_LEVEL_SIGMA1_OFFSET		=	0x9000,	/**< AF Level 1 sigma offset  */
	A3_AF_LEVEL_SIGMA2_OFFSET		=	0x9100,	/**< AF Level 2 sigma offset  */
	A3_AF1_IIR_SIGMA1_OFFSET		=	0x9200,		/**< AF Window 1 IIR 1 sigma offset  */
	A3_AF1_IIR_SIGMA2_OFFSET		=	0x9300,		/**< AF Window 2 IIR 1 sigma offset  */
	A3_AF2_IIR_SIGMA1_OFFSET		=	0x9400,		/**< AF Window 1 IIR 2 sigma offset  */
	A3_AF2_IIR_SIGMA2_OFFSET		=	0x9500,		/**< AF Window 2 IIR 2 sigma offset  */
	A3_AF_FIR3_SIGMA1_OFFSET		=	0x9600,		/**< AF Window 1 FIR 3 sigma offset  */
	A3_AF_FIR3_SIGMA2_OFFSET		=	0x9700,		/**< AF Window 2 FIR 3 sigma offset  */
	A3_AF_LAP_SIGMA1_OFFSET		=	0x9800,		/**< AF Window 1 LAP sigma offset  */
	A3_AF_LAP_SIGMA2_OFFSET		=	0x9900,		/**< AF Window 2 LAP sigma offset  */
	A3_AF_CLIP_COUNTER1_OFFSET	=	0x9A00,		/**< AF Window 1 CLIP Counter sigma offset  */
	A3_AF_CLIP_COUNTER2_OFFSET	=	0x9B00,		/**< AF Window 2 CLIP Counter sigma offset  */
	A3_AF_MIN_MAX1_OFFSET			=	0x9C00,	/**< AF Window 1 MIN MAX sigma offset  */
	A3_AF_MIN_MAX2_OFFSET			=	0x9D00,	/**< AF Window 2 MIN MAX sigma offset  */
	A3_MR_AF0_OFFSET				=	0xAC00,	/**< MRAF 0 sigma offset  */
	A3_MR_AF1_OFFSET				=	0xAD00,	/**< MRAF 1 sigma offset  */
	A3_MR_AF2_OFFSET				=	0xAE00,	/**< MRAF 2 sigma offset  */
	A3_MR_AF3_OFFSET				=	0xAF00	/**< MRAF 3 sigma offset  */
};


/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/
/**
 * @struct pp_3a_pos_param
 * @brief Window Start Position 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_pos_param {
	unsigned int x;	/**< Window Start X Position */
	unsigned int y;	/**< Window Start Y Position */
};

/**
 * @struct pp_3a_img_size_param
 * @brief Window 또는 Image의 Size 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_img_size_param {
	unsigned int width;		/**< Image Width */
	unsigned int height;	/**< Image Height */
};

/**
 * @struct pp_3a_mem_param
 * @brief 3A Result Data Storage memory address 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_mem_param {
	unsigned int base_addr_0;	/**< state 0 memory address */
	unsigned int base_addr_1;	/**< state 1 memory address */
	unsigned int base_addr_2;	/**< state 0 memory address for AQUILA */
	unsigned int base_addr_3;	/**< state 2 memory address for AQUILA */
};

/**
 * @struct pp_3a_channel_param
 * @brief channel 설정 정보를 저장하기 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_channel_param {
	unsigned int	channel_num;		/**< channel number info */
	unsigned int	sub_sample;		/**< sub sample on/off */
	unsigned int	r_power;			/**< reduce power on/off */
};

/**
 * @struct pp_3a_rgb2rgb_param
 * @brief rgb to rgb Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_rgb2rgb_param {
	unsigned int rgb2rgb_enable;
	unsigned short r_coef_r;
	unsigned short r_coef_gr;
	unsigned short r_coef_gb;
	unsigned short r_coef_b;
	unsigned short gr_coef_r;
	unsigned short gr_coef_gr;
	unsigned short gr_coef_gb;
	unsigned short gr_coef_b;
	unsigned short gb_coef_r;
	unsigned short gb_coef_gr;
	unsigned short gb_coef_gb;
	unsigned short gb_coef_b;
	unsigned short b_coef_r;
	unsigned short b_coef_gr;
	unsigned short b_coef_gb;
	unsigned short b_coef_b;
};

/**
 * @struct pp_3a_rgb2y_param
 * @brief rgb to y Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_rgb2y_param {
	unsigned short y_coef_r;
	unsigned short y_coef_gr;
	unsigned short y_coef_gb;
	unsigned short y_coef_b;
};

/**
 * @struct pp_3a_rgb2ycbcr_param
 * @brief rgb to ycbcr Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_rgb2ycbcr_param {
	unsigned short y_coef_r;
	unsigned short y_coef_g;
	unsigned short y_coef_b;
	unsigned short cb_coef_r;
	unsigned short cb_coef_g;
	unsigned short cb_coef_b;
	unsigned short cr_coef_r;
	unsigned short cr_coef_g;
	unsigned short cr_coef_b;
};

/**
 * @struct pp_3a_awb_count_threshold_param
 * @brief awb count threshold Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_awb_count_threshold_param {
	unsigned short y_lower;
	unsigned short y_upper;
	unsigned short cb_lower;
	unsigned short cb_upper;
	unsigned short cr_lower;
	unsigned short cr_upper;
	unsigned short af_y_lower;
	unsigned short af_y_upper;
	unsigned short r_lower;
	unsigned short r_upper;
	unsigned short g_lower;
	unsigned short g_upper;
	unsigned short b_lower;
	unsigned short b_upper;
};

/**
 * @struct pp_3a_knee_sub_param
 * @brief knee 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_knee_sub_param {
	unsigned int inc;		/**< knee 기울기 */
	unsigned int offset;	/**< knee offset */
	unsigned int seg;		/**< knee X upper range */
};

/**
 * @struct pp_3a_4seg_knee_param
 * @brief 4 Segment knee 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_4seg_knee_param {
	struct pp_3a_knee_sub_param knee_0;	/**< 첫번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_1;	/**< 두번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_2;	/**< 세번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_3;	/**< 네번째 영역 정보 */
};

struct pp_3a_5seg_knee_param {
	struct pp_3a_knee_sub_param knee_0;	/**< 첫번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_1;	/**< 두번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_2;	/**< 세번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_3;	/**< 네번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_4;	/**< 다섯번째 영역 정보 */
};

/**
 * @struct pp_3a_8seg_knee_param
 * @brief 8 Segment knee 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_8seg_knee_param {
	struct pp_3a_knee_sub_param knee_0;	/**< 첫번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_1;	/**< 두번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_2;	/**< 세번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_3;	/**< 네번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_4;	/**< 다섯번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_5;	/**< 여섯번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_6;	/**< 일곱번째 영역 정보 */
	struct pp_3a_knee_sub_param knee_7;	/**< 여덟번째 영역 정보 */
};

/**
 * @struct pp_3a_data_path_param
 * @brief AF block 입력 data path 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_data_path_param {
	unsigned int	af_input_select;	/**< AF Block Source Sellect (PP Front, Mid, End) */
	unsigned int	fir_1_yg_select;	/**< FIR 1 Y/G Sellect */
	unsigned int	fir_2_yg_select;	/**< FIR 2 Y/G Sellect */
	unsigned int	fir_3_knee_on;	/**< FIR 3 knee on/off */
	unsigned int	fir_mm_input_select;	/**< FIR Min Max Input Source Sellect */
	unsigned int	af_1_sigma_Src;	/**< AF 1 Sigma Input Source Sellect  (FIR1 or IIR1) */
	unsigned int	af_2_sigma_Src;	/**< AF 2 Sigma Input Source Sellect  (FIR2 or IIR2) */
	unsigned int	lap_yg_select;	/**< Laplacian Y/G Sellect */
	unsigned int	mbp_yg_select;	/**< MBP Y/G Sellect */
	unsigned int	mbp_win_select;	/**< MBP Window Sellect */
};

/**
 * @struct pp_3a_window_param
 * @brief Window설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_window_param {
	struct pp_3a_pos_param start;				/**< Window Start Position */
	struct pp_3a_pos_param block_size;			/**< Block 가로 세로 Size */
	struct pp_3a_pos_param block_effective_size;	/**< Block 가로 세로 유효 Size */
	struct pp_3a_pos_param block_count;			/**< Block 가로 세로 개수 */
};

/**
 * @struct pp_3a_lap_window_param
 * @brief Window설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_lap_window_param {
	struct pp_3a_pos_param start;		/**< Laplacian Window Start Position */
	struct pp_3a_pos_param end;		/**< Laplacian Window End Position */
};

/**
 * @struct pp_3a_ae_control_param
 * @brief ae control Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_ae_control_param {
	unsigned int knee_on;
	struct pp_3a_8seg_knee_param seg8_knee_info;	/**< 8 Segment Setting Info */
	struct pp_3a_rgb2rgb_param rgb2rgb_info;
};

/**
 * @struct pp_3a_awb_control_param
 * @brief awb control Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_awb_control_param {
	struct pp_3a_rgb2rgb_param rgb2rgb_info;
	struct pp_3a_rgb2ycbcr_param rgb2ycbcr_info;
	struct pp_3a_awb_count_threshold_param count_threshold_info;
	unsigned int awb_cnt_threshold_check_mask;
};

/**
 * @struct pp_3a_af_clip_control_param
 * @brief af clip control Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_af_clip_control_param {
	unsigned int clip_control;
	unsigned short clip_over;
	unsigned short clip_under;
};

/**
 * @struct pp_3a_af_control_param
 * @brief af control Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_af_control_param {
	struct pp_3a_data_path_param input_src_info;	/**< AF Data Path Setting Info */
	struct pp_3a_rgb2y_param rgb2y_info;
	struct pp_3a_af_clip_control_param clip_info;
};

/**
 * @struct pp_3a_control_param
 * @brief 3A 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_control_param {
	unsigned int	head_color;		/**< Head Color Sellect */
	unsigned int	bit_shift;		/**< Bayer Disributor Bit Shift Down Info */
	unsigned int	a3_input_select;	/**< 3A Block Source Sellect (PP Front, Mid, End) */
	struct pp_3a_img_size_param img_size;		/**< Input Image Size Info */
	struct pp_3a_mem_param result_addr;		/**< 3A Result Data Storage Memory Address Info */
	struct pp_3a_channel_param channel_info;		/**< Channel Info */
	struct pp_3a_af_control_param af_control_info;
	struct pp_3a_awb_control_param awb_control_info;
	struct pp_3a_ae_control_param ae_control_info;
};

/**
 * @struct pp_3a_iir_param
 * @brief IIR Filter Block 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_iir_param {
	unsigned int k0;								/**< IIR Filter Coefficient 0 */
	unsigned int k1;								/**< IIR Filter Coefficient 1 */
	unsigned int cor;								/**< IIR Filter Coring */
	unsigned int iir_filter_type;						/**< IIR Filter 0/1 Sellect */
	unsigned int knee_select;						/**< 4 or 8 Segment knee Sellect */
	struct pp_3a_4seg_knee_param seg4_knee_info;	/**< 4 Segment Setting Info */
	struct pp_3a_8seg_knee_param seg8_knee_info;	/**< 8 Segment Setting Info */
};

/**
 * @struct pp_3a_fir_param
 * @brief FIR Filter Block 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_fir_param {
	unsigned int fir_filter_type;	/**< FIR Filter 0/1/2/MM Sellect */
	unsigned int k0;			/**< FIR Filter Coefficient 0 */
	unsigned int k1;			/**< FIR Filter Coefficient 1 */
	unsigned int k2;			/**< FIR Filter Coefficient 2 */
	unsigned int k3;			/**< FIR Filter Coefficient 3 */
	unsigned int k4;			/**< FIR Filter Coefficient 4 */
	unsigned int cor;			/**< FIR Filter Coring */
	unsigned int gain;			/**< FIR Filter Gain */
};

/**
 * @struct pp_3a_mbp_iir_param
 * @brief af mbp control Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_mbp_iir_param {
	unsigned short coef_k0;
	unsigned short coef_k1;
	unsigned short coef_k2;
	unsigned short coef_k3;
	unsigned short coef_k4;
	unsigned short coef_k5;
	unsigned short coef_k6;
	unsigned short coef_k7;
	unsigned short coef_k8;
	unsigned short coef_k9;
	unsigned short coef_coring;
};

/**
 * @struct pp_3a_mbp_param
 * @brief af mbp control Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_mbp_param {
	struct pp_3a_mbp_iir_param iir0;
	struct pp_3a_mbp_iir_param iir1;
	struct pp_3a_mbp_iir_param iir2;
	struct pp_3a_mbp_iir_param iir3;
	struct pp_3a_5seg_knee_param seg5_knee_info;	/**< 5 Segment Setting Info */
};

/**
 * @struct pp_3a_filter_param
 * @brief AF Block 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_filter_param {
	struct pp_3a_fir_param fir_1_param;				/**< FIR 1 Filter Setting Info */
	struct pp_3a_fir_param fir_2_param;				/**< FIR 2 Filter Setting Info */
	struct pp_3a_fir_param fir_3_param;				/**< FIR 3 Filter Setting Info */
	struct pp_3a_fir_param fir_mm_param;				/**< FIR Min Max Filter Setting Info */
	struct pp_3a_iir_param iir_1_param;				/**< IIR 1 Filter Setting Info */
	struct pp_3a_iir_param iir_2_param;				/**< IIR 2 Filter Setting Info */
	struct pp_3a_mbp_param mbp_param;
};

/**
 * @struct pp_3a_all_window_param
 * @brief 3A Window 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_all_window_param {
	struct pp_3a_window_param ae_window_setting;		/**< AE Window Setting Info */
	struct pp_3a_window_param awb_window_setting;		/**< AWB Window Setting Info */
	struct pp_3a_window_param af_window_1_setting;		/**< AF Window 1 Setting Info */
	struct pp_3a_window_param af_window_2_setting;		/**< AF Window 2 Setting Info */
	struct pp_3a_lap_window_param af_lap_window_setting;	/**< Laplacian AF Window Setting Info */
};

/**
 * @struct pp_3a_param
 * @brief 3A 설정을 위한 Structure
 *
 * @author Moon Kyoung Hwan
 */
struct pp_3a_param {
	struct pp_3a_control_param control_param;		/**< 3A Control Setting Info */
	struct pp_3a_all_window_param all_window_param;	/**< 3A Window Setting Info */
	struct pp_3a_filter_param filter_param;			/**< 3A Filter Setting Info */
};


#endif /* PP_3A_USER_TYPE_DEF_H_ */


