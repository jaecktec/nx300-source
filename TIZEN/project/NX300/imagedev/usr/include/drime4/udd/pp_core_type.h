/**
 * @file pp_core_type.h
 * @brief DRIMe4 PP Core enumeration & structure
 * @author Sunghoon Kim <bluesay.kim@samsung.com>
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

#ifndef PP_CORE_USER_TYPE_DEF_H_
#define PP_CORE_USER_TYPE_DEF_H_

#define	PP_CORE_SUCCESS	 0	/**< 동작 결과 Success 인 경우 */
#define	PP_CORE_FAIL	-1	/**< 동작 결과 Fail 인 경우 */

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

/**
 * @enum pp_onoff
 * @brief ON/OFF및 동작 설정을 위한 Enumeration
 *
 * @author Kim Sung Hoon
 */
enum pp_onoff {
	PP_OFF,		/**< 동작  중지 및 설정 OFF */
	PP_ON		/**< 동작  중지 및 설정 ON*/
};

/**
 * @enum pp_core_lut_selection
 * @brief PP Core에서 사용되는 LookUp Table 선택을 위한 Enumeration
 *
 * @author Kim Sung Hoon
 */
enum pp_core_lut_selection {
	PP_LUT_DPC,	/**< DPC LookUp Table 선택 */
	PP_LUT_XYS,	/**< XYS LookUp Table 선택 */
	PP_LUT_BG,	/**< BG LookUp Table 선택 */
	PP_LUT_CS,	/**< CS LookUp Table 선택 */
	PP_LUT_HBR,	/**< HBR LookUp Table 선택 */
	PP_LUT_VBR,	/**< VBR LookUp Table 선택 */
};

/**
 * @enum pp_ctrl_mode
 * @brief PP Core에서 사용되는 Mode 선택을 위한 인자
 *
 * @author Kim Sung Hoon
 * @note 	PP_LIVEVIEW_MODE: Liveview or Daul Capture 시 사용이 된다.               <br>
 *							  Dual Capture는 3:2 기준으로   최대 14M(4600x3066)까지 지원  <br>
 *			PP_STILL_MODE:    Capture 및 Quick view시에 사용이 된다.			  <br>
 * 							  Capture 영상은 Horizontal 기준 8192까지 가능           <br>
 *
 */
enum pp_ctrl_mode {
	PP_LIVEVIEW_MODE		 	= 0,	/**< Liveview or Daul Capture 시 사용 */
	PP_STILL_MODE	         	= 1,	/**< Capture 및 Quick view 시에 사용 */
	PP_CORE_MEMORY_RW_MODE	 	= 2,	/**< Memory Read 한 Data 를  PP Core 에서 처리 후 Write 할수 있는 Mode, BR이 중간에 위치 */
	PP_CORE_MEMORY_RW_MODE_2 	= 3,	/**< Memory Read 한 Data 를  PP Core 에서 처리 후 Write 할수 있는 Mode, BR이 뒤쪽에 위치 */
	PP_CORE_INPUT_WRITE_MODE 	= 4		/**< PP Core 입력 Data 를 Write 하는 Mode */
};

/**
 * @enum pp_bayer_type
 * @brief SSIF를 통해서 들어오는 Bayer type 선택을 위한 Enumeration
 *
 * @author Kim Sung Hoon
 * @note 예제 )---------				     	<br>
 *            | R | G |  -> PP_BAYER_RGGB를 선택 <br>
 *            ---------							<br>
 *            | G | B |							<br>
 *            ---------							<br>
 */
enum pp_bayer_type {
	PP_BAYER_RGGB,	/**< Bayer Type이 R/Gr/Gb/B인 경우 선택 */
	PP_BAYER_GRBG,	/**< Bayer Type이 Gr/R/B/Gb인 경우 선택 */
	PP_BAYER_BGGR,	/**< Bayer Type이 B/Gb/Gr/R인 경우 선택 */
	PP_BAYER_GBRG	/**< Bayer Type이 Gb/B/R/Gr인 경우 선택 */
};

/**
 * @enum pp_ch_num
 * @brief PP Core 입력 및 출력 Channel 설정을 위한 Enumeration
 *
 * @author Kim Sung Hoon
 */

enum pp_ch_num {
	PP_CH_1,	/**< Channel 1 개 사용 */
	PP_CH_2,	/**< Channel 2 개 사용 */
	PP_CH_4		/**< Channel 4 개 사용 */
};

/**
 * @enum pp_bit_width
 * @brief Bit width 설정을 위한 Enumeration
 *
 * @author Kim Sung Hoon
 */
enum pp_bit_width {
	PP_BIT_8,	/**< bitwidth  8 bit */
	PP_BIT_10,	/**< bitwidth 10 bit */
	PP_BIT_12,	/**< bitwidth 12 bit */
	PP_BIT_14,	/**< bitwidth 14 bit */
	PP_BIT_16	/**< bitwidth 16 bit, WDMA Setting에만 사용 */
};

/**
 * @enum pp_core_obd_selection
 * @brief OBD(Optical Black Detection) 선택을 위한  Enumeration
 *
 * @author Kim Sung Hoon
 * @note OBD는  총 3개가 있다. - OBD1/ OB2/OBD3 <br>
 *       필요에 의해 선택을 하면 된다.            <br>
 */
enum pp_core_obd_selection {
	PP_OBD_NO_SEL = 0,	/**< OBD  미선택시 사용 */
	PP_OBD1_SEL = 1,	/**< OBD1 선택시 사용 */
	PP_OBD2_SEL = 2,	/**< OBD2 선택시 사용 */
	PP_OBD3_SEL = 3		/**< OBD3 선택시 사용 */
};

/**
 * @enum pp_core_ooc_selection
 * @brief OOC(Optical Offset Correction) 선택을 위한  Enumeration
 *
 * @author Kim Sung Hoon
 * @note OOC는  총 2개가 있다. - OOC1/ OOC2 <br>
 * 		 필요에 의해 선택을 하면 된다.		    <br>
 */
enum pp_core_ooc_selection {
	PP_OOC1_SEL,	/**< OOC1 선택시 사용 */
	PP_OOC2_SEL		/**< OOC2 선택시 사용 */
};

/**
 * @enum pp_core_obr_selection
 * @brief OBR(Optical Black Remove) 선택을 위한  Enumeration
 *
 * @author Kim Sung Hoon
 * @note OBR은  총 2개가 있다. - OBR1/ OBR2
 *       필요에 의해 선택을 하면 된다.
 */
enum pp_core_obr_selection {
	PP_OBR1_SEL,	/**< OBR1 선택시 사용 */
	PP_OBR2_SEL		/**< OBR2 선택시 사용 */
};

/**
 * @enum pp_core_dpc_selection
 * @brief DPC(Defect Pixel Correction) 선택을 위한  Enumeration
 *
 * @author Kim Sung Hoon
 */
enum pp_core_dpc_selection {
	STATIC_DPC_SEL,		/**< Static DPC 선택시 사용 */
	DYNAMIC_DPC_SEL		/**< Dynamic DPC 선택시 사용 */
};

/**
 * @enum pp_core_knee_selection
 * @brief KNEE블럭의 입력/출력 data bitwidh 선택을 위한  Enumeration
 *
 * @author Kim Sung Hoon
 * @note KNEE 블록을 통해서, 1 Pixel 당 bitwidth를 줄여서                         <br>
 * 		 Data 양을 줄이기 위해서 사용한다.							<br>
 *		 실제 입력 bitwidth와 줄이기를 원하는 bitwidth에 맞게 설정하면 된다.	<br>
 */
enum pp_core_knee_selection {
	PP_KNEE_14_TO_12_BIT,	/**< Bitwidth 14 bit -> 12 bit 인 경우 선택 */
	PP_KNEE_14_TO_10_BIT,	/**< Bitwidth 14 bit -> 10 bit 인 경우 선택 */
	PP_KNEE_14_TO_08_BIT,	/**< Bitwidth 14 bit ->  8 bit 인 경우 선택 */
	PP_KNEE_12_TO_10_BIT,	/**< Bitwidth 12 bit -> 10 bit 인 경우 선택 */
	PP_KNEE_12_TO_08_BIT,	/**< Bitwidth 12 bit ->  8 bit 인 경우 선택 */
	PP_KNEE_10_TO_08_BIT	/**< Bitwidth 10 bit ->  8 bit 인 경우 선택 */
};

/**
 * @enum pp_core_ob_type_selection
 * @brief OB Type 설정을 위한  Enumeration
 *
 * @author Kim Sung Hoon
 */
enum pp_core_ob_type_selection {
	OB_BOTTOM_RIGHT,	/**< Bottom 과 Right 에 OB가 있는  경우 선택 */
	OB_BOTTOM_LEFT,		/**< Bottom 과 Left  에 OB가 있는  경우 선택 */
	OB_TOP_RIGHT,		/**< Top    과 Right 에 OB가 있는  경우 선택 */
	OB_TOP_LEFT,		/**< Top    과 Left  에 OB가 있는  경우 선택 */
};

/**
 * @enum pp_core_dpc_hp_correction_mode
 * @brief Hot Pixel Correction Type 설정을 위한  Enumeration
 *
 * @author Kim Sung Hoon
 */
enum pp_core_dpc_hp_correction_mode {
	ARROUD_4_PIXEL_CORRECTION,	/**< 주변 4 개 Pixel 을 이용한  Hot Pixel 보정 */
	STATIC_METHOD_CORRECTION,	/**< Static Defect 보정과 같은 방식의 보정 */
};

/**
 * @enum pp_core_cs_sample_point
 * @brief CS Sample Point 설정을 위한  Enumeration
 *
 * @author Kim Sung Hoon
 */
enum pp_core_cs_sample_point {
	SAMPLE_POINT_16 	= 16,	/**< 16 Pixel 단위로 Sampling 을 하려는 경우 선택 */
	SAMPLE_POINT_32 	= 32,	/**< 32 Pixel 단위로 Sampling 을 하려는 경우 선택 */
	SAMPLE_POINT_64 	= 64,	/**< 64 Pixel 단위로 Sampling 을 하려는 경우 선택 */
	SAMPLE_POINT_128 	= 128	/**< 128 Pixel 단위로 Sampling 을 하려는 경우 선택 */
};

/**
 * @enum pp_core_xys_lut_selection
 * @brief PP XYS(X-Y Shading) 부분 LUT Update 시  XYS LUT 선택을 위한 Enumeration
 *
 * @author Kim Sung Hoon
 */
enum pp_core_xys_lut_selection {
	PP_XYS_LUT_H_OFFSET,	/**< XYS H Offset LUT 선택 */
	PP_XYS_LUT_V_OFFSET,	/**< XYS V Offset LUT 선택 */
	PP_XYS_LUT_H_GAIN,		/**< XYS H Gain LUT 선택 */
	PP_XYS_LUT_V_GAIN,		/**< XYS V Gain LUT 선택 */
};

/**
 * @enum pp_rdma_ch_mode
 * @brief RDMA Input channel 및 SECC 사용 여부 선택을 위한 Enumeration
  *
 * @author Kim Sung Hoon
  */
enum pp_rdma_ch_mode {
	PP_RDMA_1CH = 0,		/**< 1 Channel, Non SECC 에 사용 */
	PP_RDMA_2CH = 1,		/**< 1 Channel, Non SECC 에 사용 */
	PP_RDMA_SECC_1CH = 4,	/**< 1 Channel, SECC 에 사용 */
	PP_RDMA_SECC_2CH = 5,	/**< 2 Channel, SECC 에 사용 */
	PP_RDMA_SECC_4CH = 7	/**< 4 Channel, SECC 에 사용 */
};

/**
 * @enum	pp_dma_sm_selection
 * @brief	DMA SM selection for DMA tuning
 */
enum pp_dma_sm_selection {
	PP_DMA_SM_WDMA_PP_SSIF, /**< Write DMA 1 */
	PP_DMA_SM_WDMA_MIPI, 		/**< Write DMA 2 */
	PP_DMA_SM_WDMA_3A, 			/**< Write DMA 3, Manual */
	PP_DMA_SM_WDMA_VFPN, 		/**< Write DMA 4, Manual */

	PP_DMA_SM_RDMA_DPC, 		/**< Read DMA 3, Manual */
	PP_DMA_SM_RDMA_PP, 			/**< Read DMA 4 */
	PP_DMA_SM_RDMA_LUT, 		/**< Read DMA 5, Manual */
	PP_DMA_SM_RDMA_MIPI  		/**< Read DMA 6 */
};

/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/

/**
 * @struct pp_core_ctrl_info
 * @brief PP Core Control 위해 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_ctrl_info {
	enum pp_ctrl_mode	pp_mode;	/**< PP Core Mode 설정, 자세한 설명은 Enumeration 설명 참조. */
	enum pp_bayer_type	bayer_type;	/**< PP Core로 입력되는 bayer type 설정, 자세한 설명은 Enumeration 설명 참조. */
	enum pp_bit_width	bit_width;	/**< PP Core로 입력되는 Data의 1 Pixel당 bitwidth 설정 */
	enum pp_ch_num		in_ch_num;	/**< PP Core로 입력되는 Channel 수를 설정 */
};

/**
 * @struct pp_core_lut_load_info
 * @brief PP Coer에서 사용되는 LookUp Table의  정보설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_lut_load_info {
	unsigned int lut_start_addr;	/**< LookUp Table이 저장되어 있는 메모리의 시작 주소 */
	unsigned int lut_size;			/**< LookUp Table 사이즈 */
	unsigned int load_timeout;		/**< time out 시간 설정 */
};

/**
 * @struct pp_wdma_info
 * @brief PP WDMA 사용을 위한 정보설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_wdma_info {
	enum pp_ch_num in_ch_num; 	/**< Input Channel Number */
	enum pp_bit_width bit_width;/**< Data bit-width */
	unsigned int even_addr;		/**< Even Data 를 저장 하기 위한 메모리 시작주소 */
	unsigned int odd_addr;		/**< Odd Data 를 저장 하기 위한 메모리 시작주소 */
	unsigned int addr_delta;	/**< Even/Odd Data 가 저장되는  간격, byte 단위로 설정 */
};

/**
 * @struct pp_secc_addr_set
 * @brief SECC(Save Each Color Component) 방식으로  <br>
 *        address setting 하기 위한 structure <br>
 *
 * @author Kim Sung Hoon
 * @note  component 별 위치  ----------- 	 <br>
 *            				| 00 | 01 |  <br>
 *            				-----------	 <br>
 *            				| 10 | 11 |	 <br>
 *            				-----------	 <br>
 */
struct pp_secc_addr_set {
	unsigned int component_00_addr; /**< Component00 Data 를 저장 하기 위한 메모리 주소 */
	unsigned int component_01_addr; /**< Component01 Data 를 저장 하기 위한 메모리 주소 */
	unsigned int component_10_addr; /**< Component10 Data 를 저장 하기 위한 메모리 주소 */
	unsigned int component_11_addr; /**< Component11 Data 를 저장 하기 위한 메모리 주소 */
};

/**
 * @struct pp_wdma_secc_info
 * @brief PP WDMA를 SECC(Save Each Color Component) 방식으로  <br>
 *		  사용할 때 정보설정을 위한 Structure 				<br><br>
 *
 * @author Kim Sung Hoon
 */
struct pp_wdma_secc_info {
	enum pp_ch_num in_ch_num; 	 		/**< Input Channel Number */
	enum pp_bit_width bit_width; 		/**< Data bit-width */
    struct pp_secc_addr_set secc_addr;  /**< Component 별 시작 address 설정 */
	unsigned int addr_delta;  			/**< 각Component별 Data 가 저장되는 간격, byte 단위로 설정 */
};

/**
 * @struct pp_rdma_info
 * @brief PP RDMA 사용을 위한 정보설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_rdma_info {
	enum pp_ch_num in_ch_num; 	/**< Input Channel Number */
	enum pp_bit_width bit_width;/**< Data bit-width */
	unsigned short image_width;	/**< Read image width */
	unsigned short image_height;/**< Read image Height */
	unsigned int even_addr;		/**< Even Data 를 읽어오기 위한 메모리 시작주소 */
	unsigned int odd_addr;		/**< Odd Data 를 읽어오기 위한 메모리 시작주소 */
	unsigned int addr_delta;	/**< Even/Odd Data 를 읽어오는 간격, byte 단위로 설정 */
};

/**
 * @struct pp_rdma_secc_info
 * @brief PP RDMA를 SECC(Save Each Color Component) 방식으로  <br>
 *		  사용할 때 정보설정을 위한 Structure 				<br><br>
 *
 * @author Kim Sung Hoon
 */
struct pp_rdma_secc_info {
	enum pp_ch_num in_ch_num; 	 /**< Input Channel Number */
	enum pp_bit_width bit_width; /**< Data bit-width */
	unsigned short image_width;	 /**< Read image width */
	unsigned short image_height; /**< Read image Height */
    struct pp_secc_addr_set secc_addr;  /**< Component 별 시작 address 설정 */
	unsigned int addr_delta;  	 /**< 각Component별 Data 를 읽어오는 간격, byte 단위로 설정 */
};


/**
 * @struct pp_core_hbr_info
 * @brief HBR 사용에 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_hbr_info {
	enum pp_ch_num in_ch_num;		/**< HBR 앞 단에 채널 수 설정 */
	enum pp_ch_num out_ch_num;		/**< HBR 뒷 단에 채널 수 설정 */

	unsigned short input_h_size;	/**< 입력 horizontal 사이즈 */
	unsigned short input_v_size;	/**< 입력 Vertical 사이즈 */
	unsigned short left_skip_size;	/**< Left 쪽 Resize 제외 영역, 일반적으로 Left OB 영역 크기로 설정 */
	unsigned short right_skip_size;	/**< Right 쪽 Resize 제외 영역, 일반적으로 Right OB 영역 크기로 설정 */

	unsigned short output_h_size;	/**< Resize 하려고 하는 Horizontal 결과 사이즈 */
};

/**
 * @struct pp_core_vbr_info
 * @brief VBR 사용에 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_vbr_info {
	unsigned short input_h_size;		/**< 입력 horizontal 사이즈, HBR 사용 시 HBR Output Horizontal 사이즈 */
	unsigned short input_v_size;		/**< 입력 Vertical 사이즈 */
	unsigned short top_skip_size;		/**< Top 쪽 Resize 제외 영역, 일반적으로 Left OB 영역 크기로 설정*/
	unsigned short bottom_skip_size;	/**< Bottom 쪽 Resize 제외 영역, 일반적으로 Bottom OB 영역 크기로 설정 */

	unsigned short output_v_size;		/**< Resize 하려고 하는 Vertical 결과 사이즈 */
};

/**
 * @struct pp_core_area_set
 * @brief 사용 영역 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_area_set {
	unsigned short h_start;	/**< Horizontal 시작 */
	unsigned short h_size;	/**< Horizontal 사이즈 */
	unsigned short v_start;	/**< Vertical 시작 */
	unsigned short v_size;	/**< Vertical 사이즈 */
};

/**
 * @struct pp_core_position_set
 * @brief 시작 위치 및 크기 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_position_set {
	unsigned short pos_start; /**< 시작 위치 설정 */
	unsigned short size;	  /**< 크기 설정 */
};

/**
 * @struct pp_bayer_data_set
 * @brief Bayer Data의 Componet별 설정이 필요한 경우 사용 되는 Structure
 *
 * @author Kim Sung Hoon
 * @note ----------- 	<br>
 * 		 | 00 | 01 |	<br>
 * 		  ---------		<br>
 * 		 | 10 | 11 |	<br>
 * 		 -----------	<br>
 */
struct pp_bayer_data_set {
	unsigned short data_Set_00;	/**< note 그림의 00 영역의 Data 설정 */
	unsigned short data_Set_01;	/**< note 그림의 01 영역의 Data 설정 */
	unsigned short data_Set_10;	/**< note 그림의 10 영역의 Data 설정 */
	unsigned short data_Set_11;	/**< note 그림의 11 영역의 Data 설정 */
};

/**
 * @struct pp_core_obd_info
 * @brief OBD 사용시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 * @note Median Filter는 대상 픽셀과 주변 픽셀 값중에서, 중간값을 취함으로써 <br>
 *		 Salt&Papper Noise 제거에 효과가 좋음.						 <br>
 *		 주변 픽셀에 비해 유난히 값이 급격히 변하는 값(Noise) 제거                      <br>
 */
struct pp_core_obd_info {
	enum pp_onoff	obd_h_median_filter_on;	/**< Horizontal Median Filter 사용 여부 결정 */
	enum pp_onoff	obd_v_median_filter_on;	/**< Vertical Median Filter 사용 여부 결정 */
	enum pp_onoff	obd_ob_clip_on;			/**< 특정 값 이상으로 들어오는 OB값은 사용하고 싶지 않을때 사용*/
	unsigned short	obd_ob_clip_threshold;	/**< obd_ob_clip_on시 사용하는 Clipping 기준값*/
	struct pp_core_area_set obd_ob_area_set;		/**< OB Detection 영역 설정, 구조체에 대한 설명은 pp_core_area_set 내용 참조*/
};

/**
 * @struct pp_core_ooc_info
 * @brief OOC 사용시 필요한설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 * @note
 */
struct pp_core_ooc_info {
	enum pp_core_obd_selection	obd_selection;	/**< OB값을 어디서 가져올지를 결정하기 위한 인자*/
	enum pp_onoff		area_select_mode_on;	/**< 특정 영역만을 OOC 하려고 할때 사용, PP_ON인 경우 아래 인자에 설정된 영역만 OOC함*/
	struct pp_core_area_set	image_area_set;		/**< OOC를 적용 하려고 하는 영역 설정, 구조체에 대한 설명은 pp_core_area_set 내용 참조 */
	struct pp_bayer_data_set maunal_ob_data;    /**< 수동으로 적용하기 위한 OB 데이터 설정 */
};

/**
 * @struct pp_core_knee_info
 * @brief KNEE 사용시 필요한 설정을 manual 로 설정하려고 할때 사용하는 structure
 *
 * @author Kim Sung Hoon
 * @note
 */
struct pp_core_knee_info {
	enum pp_core_knee_selection	in_out_bit; /**< In/Out bitwidth setting */
	unsigned int knee_boundary[9]; 	/**< The boundaries between knee lines */
	unsigned int knee_increase[10]; 	/**< The gradients for knee lines */
	unsigned int knee_offset[10]; 	/**< The offsets for knee lines */
};

/**
 * @struct pp_core_dpc_info
 * @brief Static DPC 동작 시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_dpc_info {
	unsigned int  input_h_size;		/**< input horizontal size */
	unsigned int  input_v_size;		/**< input vertical size */
	enum pp_core_ob_type_selection ob_type; /**< OB type selection */
	unsigned int  h_ob_size;		/**< horizontal OB size  */
	unsigned int  v_ob_size;		/**< vertical OB size  */
	unsigned int  defect_num;		/**< defect number */
	unsigned int  correction_threshold;	/**< correction threshold, 낮을 수록 민감하게 보정 */
};

/**
 * @struct pp_core_cs_info
 * @brief CS(Color Shading) 동작 시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_cs_info {
	enum pp_ch_num ch_num; /**< 입력 channel 설정, 일반적으로 HBR 뒷 단에 채널 수와 같음. */
	struct pp_core_area_set	image_area_set;			/**< CS 를 적용하기 하려고 하는 영역 설정 */
	enum pp_core_cs_sample_point lut_sample_point;	/**< LUT의 Sampling 간격 설정 */
	unsigned char gain_ratio;						/**< 0 ~ 100 %로 설정 */
};

/**
 * @struct pp_core_cs_interpolation_lut_info
 * @brief CS(Color Shading) Interpolation LUT Update 에 필요한  <br>
 *        설정을 위한 Structure <br>
 *
 * @author Kim Sung Hoon
 */
struct pp_core_cs_interpolation_lut_info {
	unsigned int  cs_lut_1_addr;	/**< 첫번째 LUT address 설정 */
	unsigned int  cs_lut_2_addr;    /**< 두번째 LUT address 설정 */
	unsigned int  cs_lut_size;		/**< LUT size, 위 두개의 LUT는 값은 size 이여야 함 */
	unsigned char interpolation_ratio;	/**< 0 ~ 100 %로 설정, 두 번째 LUT의 비중 설정 */
};

/**
 * @struct pp_core_smear_info
 * @brief Smear 동작 시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_smear_info {
	unsigned short input_h_size;				/**< 입력 horizontal 사이즈 */
	unsigned short input_v_size;				/**< 입력 Vertical 사이즈 */
	struct pp_core_position_set h_ob_set;		/**< Horizontal OB 정보 설정 */
	struct pp_core_position_set v_ob_set;		/**< Vertical OB 정보 설정 */
	unsigned short saturation_threshold;		/**< Smear Correction 동작, 최대 값 */
	unsigned short low_saturation_threshold;	/**< Smear Correction 동작, 최소값 */
	unsigned short modify_saturation_threshold; /**< saturation_threshold 이상 값이 들어 온 이후 변경 되는 threshold */
	unsigned short low_pass_filter_threshold;   /**< 이 값 이하의 값이 들어오면  LPF 동작, 0 이면 동작 하지 않음 */
};

/**
 * @struct pp_core_bg_info
 * @brief BG(Bayer Gamma) 동작 시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_bg_info {
	struct pp_core_position_set h_ob_set;		/**< Horizontal OB 정보 설정 */
	struct pp_core_position_set v_ob_set;		/**< Vertical OB 정보 설정 */
	enum pp_onoff ob_region_correction_on;		/**< OB 영역도 Bayer Gamma 를 적용 할지 여부 설정 */
};

/**
 * @struct pp_core_hrn_info
 * @brief HRN(Horizontal Random Noise Correction) 동작 시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_hrn_info {
	struct pp_core_position_set h_ob_set;		/**< Horizontal OB 정보 설정 */
	struct pp_core_position_set v_ob_set;		/**< Vertical OB 정보 설정 */
	struct pp_core_position_set use_h_ob_set;	/**< 기준이 되는 H OB 영역 설정 */
	unsigned short diff_up_threshold; /**< OB 값 차이에 대한 Up threshold 설정, 만약 0이면 기능 OFF */
	enum pp_onoff median_filter_on;				/**< Median Filter 사용 여부 설정 */
};

/**
 * @struct pp_core_vfpn_info
 * @brief VFPN(Vertical Fixed Pattern Noise) 동작 시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_vfpn_info {
	unsigned short input_h_size;				/**< 입력 horizontal 사이즈 */
	enum pp_onoff median_filter_on;				/**< Median Filter 사용 여부 설정 */
	struct pp_core_position_set v_ob_set;		/**< Vertical OB 정보 설정, OB 사이즈는 짝수 이여야 함 */
	unsigned int saving_start_addr;				/**< 결과 입력을 하기 위한 시작 메모리 시작 주소 */
	unsigned int saving_size;				    /**< 결과 입력을 하기 위한 메모리 사이즈 */
};

/**
 * @struct pp_core_xys_info
 * @brief XYS(X-Y Shading) 동작 시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_xys_info {
	unsigned int  input_h_size;					/**< input horizontal size */
	unsigned int  input_v_size;					/**< input vertical size */
	struct pp_core_position_set h_ob_set;		/**< Horizontal OB 정보 설정 */
	struct pp_core_position_set v_ob_set;		/**< Vertical OB 정보 설정 */

	enum pp_onoff h_gain_enable;				/**<  H Gain LUT 사용 여부 설정 */
	enum pp_onoff h_offset_enable;				/**<  H Offset LUT 사용 여부 설정 */
	enum pp_onoff v_gain_enable;				/**<  V Gain LUT 사용 여부 설정 */
	enum pp_onoff v_offset_enable;				/**<  V Gain LUT 사용 여부 설정 */

	enum pp_onoff reg_offset_enable;			/**<  Register 로 설정한  Offset 사용 여부 설정 */
	struct pp_bayer_data_set reg_offset;		/**<  사용할 Offset 사용 여부 설정, 사용을 하지 않을 경우 0 */

	enum pp_onoff reg_ob_offset_enable;			/**<  Register 로 설정한 OB Offset 사용 여부 설정 */
	struct pp_bayer_data_set reg_ob_offset;     /**<  사용할 OB Offset 사용 여부 설정, 사용을 하지 않을 경우 0 */

	enum pp_onoff saturation_threshold_on;		/**< Saturation threshold 사용 여부 설정 */
	unsigned short saturation_threshold_value; 	/**< Saturation threshold 값, 사용을 하지 않을 경우 0 */
};

/**
 * @struct pp_core_dpc_dynamic_info
 * @brief Dynamic DPC 동작 시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_dpc_dynamic_info {
	enum pp_core_dpc_hp_correction_mode hot_pixel_correction_mode; /**< hot pixel correction mode 설정 */
	enum pp_onoff except_static_defect; /**< 주변에 static defect 이 있는 경우 제외 할지를 결정하는 인자 */
	unsigned short hot_pixel_threshold; /**< hot pixel threshold 설정 */
	unsigned short hot_pixel_range[16]; /**< hot pixel range 설정 */
	unsigned short hot_pixel_gain_high[16]; /**< hot pixel gain high 설정 */
	unsigned short hot_pixel_gain_low[16];  /**< hot pixel gain low 설정 */
};

/**
 * @struct pp_core_dpc_lut_gen_info
 * @brief DPC LUT generation 시 필요한 설정을 위한 Structure
 *
 * @author Kim Sung Hoon
 */
struct pp_core_dpc_lut_gen_info {
	unsigned int  input_h_size;		/**< input horizontal size */
	unsigned int  input_v_size;		/**< input vertical size */
	enum pp_core_ob_type_selection ob_type; /**< OB type selection */
	unsigned int  h_ob_size;		/**< horizontal OB size  */
	unsigned int  v_ob_size;		/**< vertical OB size  */
	enum pp_onoff defect_mode;		/**< defect mode selection:
						white defect mode(PP_OFF), black defect mode(PP_ON)   */
	enum pp_onoff update_on;		/**< Generation 된 LUT를  update 시 사용 */
	unsigned int  defect_threshold;	/**< defect threshold value(0 ~ 16383) */
	unsigned int  lut_buf_start_addr; /**< LUT buffer start address, virtual address */
};

#endif /* PP_CORE_USER_TYPE_DEF_H_ */
