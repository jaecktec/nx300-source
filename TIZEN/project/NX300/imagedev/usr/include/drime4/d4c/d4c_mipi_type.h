/**
 * @file d4c_mipi_type.h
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

#ifndef _D4C_MIPI_USER_TYPE_DEF_H_
#define _D4C_MIPI_USER_TYPE_DEF_H_

#define D4C_MIPI_INITIAL					0
#define D4C_MIPI_NULL   					NULL

#define	D4C_MIPI_CSIM_SUCCESS               0
#define	D4C_MIPI_CSIM_IRQ_FAIL              (-1)
#define D4C_MIPI_CSIM_NULL_CALLBACK         (-2)
#define D4C_MIPI_CSIM_INVALID_INT_NUM       (-3)
#define	D4C_MIPI_CSIM_P_FULL_ERROR          (-4)
#define	D4C_MIPI_CSIM_H_FULL_ERROR          (-5)

#define	D4C_MIPI_CSIS_SUCCESS               0
#define	D4C_MIPI_CSIS_IRQ_FAIL              (-1)
#define D4C_MIPI_CSIS_NULL_CALLBACK         (-2)
#define D4C_MIPI_CSIS_INVALID_INT_NUM       (-3)
#define	D4C_MIPI_CSIS_ID_ERROR              (-4)
#define	D4C_MIPI_CSIS_CRC_ERROR             (-5)
#define	D4C_MIPI_CSIS_ECC_ERROR             (-6)
#define	D4C_MIPI_CSIS_FIFO_OVERFLOW         (-7)
#define	D4C_MIPI_CSIS_LOST_FE_ERROR         (-8)
#define	D4C_MIPI_CSIS_LOST_FS_ERROR         (-9)
#define	D4C_MIPI_CSIS_SOT_HS_ERROR          (-10)
#define	D4C_MIPI_CSIS_ODD_AFTER_ERROR       (-11)
#define	D4C_MIPI_CSIS_ODD_BEFORE_ERROR      (-12)
#define	D4C_MIPI_CSIS_EVEN_AFTER_ERROR      (-13)
#define	D4C_MIPI_CSIS_EVEN_BEFORE_ERROR     (-14)

#define	D4C_MIPI_SUCCESS					0
#define	D4C_MIPI_FAIL       				(-1)

#define D4C_MIPI_RESULT 					int

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

/**
 * @enum MIPI_CLK_ONOFF
 * @brief MIPI CLK on/off 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum D4C_MIPI_CLK_ONOFF {
   D4C_MIPI_CLK_DISABLE = 0,		/**< MIPI Clock Disable  */
   D4C_MIPI_CLK_ENABLE,     		/**< MIPI Clock Enable  */
};

/**
 * @enum MIPI_RST_ONOFF
 * @brief MIPI Reset State 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum D4C_MIPI_RST_ONOFF {
	D4C_MIPI_RST_ASSERT = 0, 	 /**< MIPI Reset Assert  */
	D4C_MIPI_RST_RELEASE,		/**< MIPI Reset Release  */
};

/**
 * @enum D4C_MIPI_NUM_OF_LANE
 * @brief MIPI 동작 Lane 수를 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	TX/RX 모두 사용
 */
enum D4C_MIPI_NUM_OF_LANE {
   D4C_MIPI_LANE_1 = 0,				/**< MIPI 1 lane   */
   D4C_MIPI_LANE_2,					/**< MIPI 2 lanes  */
   D4C_MIPI_LANE_3,					/**< MIPI 3 lanes  */
   D4C_MIPI_LANE_4,					/**< MIPI 4 lanes  */
};

/**
 * @enum D4C_MIPI_LANE_CLK_EN
 * @brief MIPI 각 Lane별 CLK Enable 결정
 *        단, 1/2/3/4 Lane별 순서대로 동작됨
 *        LANE_1_CLK_EN -> 1번 Lane
 *        LANE_2_CLK_EN -> 1/2번 Lane
 *        LANE_3_CLK_EN -> 1/2/3번 Lane
 *        LANE_4_CLK_EN -> 1/2/3/4번 Lane
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	각 Lane별 독립적인 사용 안
 */
enum D4C_MIPI_LANE_CLK_EN {
   D4C_LANE_1_CLK_EN = 0x3,    		/**< MIPI 1 lane clock enable   */
   D4C_LANE_2_CLK_EN = 0x7, 		/**< MIPI 2 lanes clock enable  */
   D4C_LANE_3_CLK_EN = 0xF, 		/**< MIPI 3 lanes clock enable  */
   D4C_LANE_4_CLK_EN = 0x1F, 		/**< MIPI 4 lanes clock enable  */
};

/**
 * @enum D4C_MIPI_IMG_FORMAT
 * @brief MIPI RX의 수신 IMG 포맷 결정
 *        단. MIPI TX는 YUV422 고정이므로
 *        RX는 MIPI_IMG_FORMAT_422만 사용
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum D4C_MIPI_IMG_FORMAT {
   D4C_MIPI_IMG_FORMAT_422   = 0x1E,	/**< 422 Format    */
   D4C_MIPI_IMG_FORMAT_RAW8  = 0x2A,	/**< RAW8 Format   */
   D4C_MIPI_IMG_FORMAT_RAW10 = 0x2B,	/**< RAW10 Format  */
   D4C_MIPI_IMG_FORMAT_RAW12 = 0x2C,	/**< RAW12 Format  */
   D4C_MIPI_IMG_FORMAT_RAW14 = 0x2D,	/**< RAW14 Format  */
};

/**
 * @enum D4C_MIPI_XTAL_SRC
 * @brief MIPI Crystal Source Clk 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	회로 구성을 참고해서 선택할 것
 */
enum D4C_MIPI_XTAL_SRC {
   D4C_MIPI_XTAL_24M = 0,		/**< MIPI Xtal 24MHz Source  */
   D4C_MIPI_XTAL_27M,			/**< MIPI Xtal 27MHz Source  */
};

/**
 * @enum D4C_MIPI_CH_FREQ
 * @brief MIPI TX/RX 동작 Frequency 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	Source Clk에 따라 동작주파수가 다름
 */
enum D4C_MIPI_CH_FREQ {
	D4C_MIPI_27M_81M = 0,       /**< MIPI CSIM Channel Freq 81MHz  */
	D4C_MIPI_27M_99M,           /**< MIPI CSIM Channel Freq 99MHz  */
	D4C_MIPI_27M_148_25M,       /**< MIPI CSIM Channel Freq 148.25MHz  */
	D4C_MIPI_27M_180M,          /**< MIPI CSIM Channel Freq 180MHz  */
	D4C_MIPI_27M_209_45M,       /**< MIPI CSIM Channel Freq 209.45MHz  */
	D4C_MIPI_27M_297M,          /**< MIPI CSIM Channel Freq 297MHz  */
	D4C_MIPI_27M_324M,          /**< MIPI CSIM Channel Freq 324MHz  */
	D4C_MIPI_27M_414M,          /**< MIPI CSIM Channel Freq 414MHz  */
	D4C_MIPI_27M_477M,          /**< MIPI CSIM Channel Freq 477MHz  */
	D4C_MIPI_27M_540M,          /**< MIPI CSIM Channel Freq 540MHz  */
	D4C_MIPI_27M_594M,          /**< MIPI CSIM Channel Freq 594MHz  */
	D4C_MIPI_27M_657M,          /**< MIPI CSIM Channel Freq 657MHz  */
	D4C_MIPI_27M_756M,          /**< MIPI CSIM Channel Freq 756MHz  */
	D4C_MIPI_27M_792M,          /**< MIPI CSIM Channel Freq 792MHz  */
	D4C_MIPI_27M_837M,          /**< MIPI CSIM Channel Freq 837MHz  */
	D4C_MIPI_27M_900M,          /**< MIPI CSIM Channel Freq 900MHz  */
	D4C_MIPI_27M_999M,          /**< MIPI CSIM Channel Freq 999MHz  */

	D4C_MIPI_24M_80M = 0,       /**< MIPI CSIM Channel Freq 80MHz   */
	D4C_MIPI_24M_100M,          /**< MIPI CSIM Channel Freq 100MHz  */
	D4C_MIPI_24M_150M,          /**< MIPI CSIM Channel Freq 150MHz  */
	D4C_MIPI_24M_180M,          /**< MIPI CSIM Channel Freq 180MHz  */
	D4C_MIPI_24M_210M,          /**< MIPI CSIM Channel Freq 210MHz  */
	D4C_MIPI_24M_300M,          /**< MIPI CSIM Channel Freq 300MHz  */
	D4C_MIPI_24M_330M,          /**< MIPI CSIM Channel Freq 330MHz  */
	D4C_MIPI_24M_420M,          /**< MIPI CSIM Channel Freq 420MHz  */
	D4C_MIPI_24M_480M,          /**< MIPI CSIM Channel Freq 480MHz  */
	D4C_MIPI_24M_540M,          /**< MIPI CSIM Channel Freq 540MHz  */
	D4C_MIPI_24M_600M,          /**< MIPI CSIM Channel Freq 600MHz  */
	D4C_MIPI_24M_660M,          /**< MIPI CSIM Channel Freq 660MHz  */
	D4C_MIPI_24M_760M,          /**< MIPI CSIM Channel Freq 760MHz  */
	D4C_MIPI_24M_840M,          /**< MIPI CSIM Channel Freq 840MHz  */
	D4C_MIPI_24M_900M,          /**< MIPI CSIM Channel Freq 900MHz  */
	D4C_MIPI_24M_1000M,         /**< MIPI CSIM Channel Freq 1GHz  */
};

/**
 * @enum D4C_MIPI_DPDN_SWAP
 * @brief MIPI DP/DN SWAP 동작 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum D4C_MIPI_DPDN_SWAP {
   D4C_DPDN_SWAP_RELEASE = 0,	/**< MIPI DPDN SWAP Not Set  */
   D4C_DPDN_SWAP_SET,			/**< MIPI DPDN SWAP Set  */
};

/**
 * @enum D4C_MIPI_IMG_RESOL_STANDBY
 * @brief STANDBY 동작 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum D4C_MIPI_IMG_RESOL_STANDBY {
   D4C_RESOL_NOT_READY = 0,	/**< MIPI Standby for receiving ITU I/F Not ready  */
   D4C_RESOL_STANDBY,		/**< MIPI Standby for receiving ITU I/F  */
};

/**
 * @enum D4C_MIPI_PLL_BYPASS
 * @brief PLL 주파수 사용여부 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum D4C_MIPI_PLL_BYPASS {
   D4C_MIPI_PLL_OUTPUT = 0,		/**< MIPI CSIM PLL output  */
   D4C_MIPI_EXT_CLK,			/**< MIPI CSIM External Serial Clock  */
};

/**
 * @enum D4C_MIPI_BYTE_CLK_SRC_SEL
 * @brief BYTE Clk Source 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum D4C_MIPI_BYTE_CLK_SRC_SEL {
   D4C_MIPI_DPHY_PLL_SRC = 0,	/**< MIPI D-PHY PLL(default)  */
   D4C_MIPI_BIT_CLK_SRC,		/**< MIPI External bit clk source and byteclk source by dividing by 4  */
   D4C_MIPI_EXT_CLK_SRC,		/**< MIPI External clk bypass to Byteclk  */
};

/**
 * @enum D4C_MIPI_CSIS_PARALLEL
 * @brief MIPI RX Data alignment MASK 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum D4C_MIPI_CSIS_PARALLEL {
   D4C_NORMAL_OUTPUT = 0,	/**< MIPI Normal output  */
   D4C_BIT32_ALIGNMENT,		/**< MIPI 32 bit data alignment  */
};

/**
 * @enum D4C_MIPI_CSIS_UPDATE_SHADOW
 * @brief Shadow register 업데이트 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum D4C_MIPI_CSIS_UPDATE_SHADOW {
   D4C_DEFAULT_UPDATE_SHADOW_REG = 0,	/**< Strobe of updating shadow registers by default  */
   D4C_UPDATE_SHADOW_REG,				/**< Update shadow registers  */
};

/**
 * @enum D4C_MIPI_CSIS_RGB_SWAP
 * @brief RGB 위치 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum D4C_MIPI_CSIS_RGB_SWAP {
   D4C_MSB_R_LSB_B = 0,		/**< MSB is R and LSB is B  */
   D4C_MSB_B_LSB_R,			/**< MSB is B and LSB is R  */
};

/**
 * @enum D4C_MIPI_CSIS_WCLK_SRC
 * @brief Wrapper Clk 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum D4C_MIPI_CSIS_WCLK_SRC {
   D4C_CSIS_PCLK = 0,	/**< Wrapper clk source is PCLK  */
   D4C_CSIS_EXTCLK,		/**< Wrapper clk source is EXTCLK  */
};

/**
 * @enum D4C_MIPI_SEL_DEV
 * @brief Select device
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	none
 */
enum D4C_MIPI_SEL_DEV {
   D4C_MIPI_CSIM_ONLY = 0,				/**< Only use MIPI CSIM(Only use Tx part)   */
   D4C_MIPI_CSIS_ONLY,					/**< Only use MIPI CSIS(Only use Rx part)  */
   D4C_MIPI_ALL,					/**< use MIPI CSIM and CSIS(use both Tx and Rx part)  */
};

enum d4c_mipi_op_mode {
	MIPI_NORMAL = 0,
	MIPI_BYPASS = 1
};

enum d4c_mipi_bridge_mode {
	MIPI_BRG_NORMAL = 0,
	MIPI_BRG_BYPASS = 1
};

enum d4c_mipi_brg_inv {
	BRG_RX_WORD_INV_DISABLE = 0,
	BRG_RX_WORD_INV_ENABLE  = 1,
	BRG_RX_HW_INV_DISABLE   = 0,
	BRG_RX_HW_INV_ENABLE    = 1,
	BRG_RX_BYTE_INV_DISABLE = 0,
	BRG_RX_BYTE_INV_ENABLE  = 1,
	BRG_TX_WORD_INV_DISABLE = 0,
	BRG_TX_WORD_INV_ENABLE  = 1,
	BRG_TX_HW_INV_DISABLE   = 0,
	BRG_TX_HW_INV_ENABLE    = 1,
	BRG_TX_BYTE_INV_DISABLE = 0,
	BRG_TX_BYTE_INV_ENABLE  = 1
};

enum d4c_mipi_brg_mode {
	BRG_MIPI_MODE_FNR    = 0,
	BRG_MIPI_MODE_AF_DPC = 1
};

enum d4c_mipi_int_mask {
	D4C_MIPI_INT_UNMASK = 0,
	D4C_MIPI_INT_MASK   = 1
};

enum d4c_mipi_csim_int_src {
   D4C_CSIM_INT_P_FULL         = 0,		/* MIPI CSIM Payload full INT */
   D4C_CSIM_INT_H_FULL,	    			/* MIPI CSIM Header full INT */
   D4C_CSIM_INT_FRAME_DONE     = 24,   	/* MIPI CSIM Frame Done INT */
   D4C_CSIM_INT_SW_RST_RELEASE = 30,	/* MIPI CSIM Software Reset is released INT */
   D4C_CSIM_INT_PLL_STABLE     = 31,	/* MIPI CSIM Software Reset is released INT */
};

enum d4c_mipi_csis_int_src {
	D4C_CSIS_INT_ERR_ID				= 0,	/* Unknown ID Err  */
	D4C_CSIS_INT_ERR_CRC,                   /* CRC Err  */
	D4C_CSIS_INT_ERR_ECC,                   /* ECC Err  */
	D4C_CSIS_INT_ERR_OVER,                  /* Image FIFO overflow  */
	D4C_CSIS_INT_ERR_LOST_FE,               /* Lost of Frame End packet  */
	D4C_CSIS_INT_ERR_LOST_FS,               /* Lost of Frame Start packet  */
	D4C_CSIS_INT_ERR_SOT_HS         = 12,   /* Start of transmission error  */
	D4C_CSIS_INT_ERR_ODD_AFTER      = 28,   /* Non image data are received at odd frame and Arter image  */
	D4C_CSIS_INT_ERR_ODD_BEFORE,            /* Non image data are received at odd frame and Before image  */
	D4C_CSIS_INT_ERR_EVEN_AFTER,            /* Non image data are received at even frame and Arter image  */
	D4C_CSIS_INT_ERR_EVEN_BEFORE,           /* Non image data are received at even frame and Before image  */
};

/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/

/**
 * @struct D4C_MIPI_CSIM_Params
 * @brief MIPI CSIM Config structure
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
struct D4C_MIPI_CSIM_Params {
	enum D4C_MIPI_XTAL_SRC xtal_src;		/**< Xtal source clk  */
	enum D4C_MIPI_CH_FREQ ch_freq;			/**< MIPI Ch. Freqency  */
	enum D4C_MIPI_NUM_OF_LANE lane;			/**< Number of Lanes  */
	unsigned short img_h;					/**< Image Height  */
	unsigned short img_w;					/**< Image Width  */
	unsigned char skew_ctrl;				/**< skew control value (nomally 0)  */
	unsigned char afc_en;					/**< AFC enable (nomally enable(1))  */
	D4C_MIPI_RESULT result;
};

/**
 * @struct D4C_MIPI_CSIS_Params
 * @brief MIPI CSIS Config structure
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
struct D4C_MIPI_CSIS_Params {
	enum D4C_MIPI_CH_FREQ ch_freq;			/**< MIPI Ch. Freqency  */
	enum D4C_MIPI_IMG_FORMAT format;		/**< Image Format (normally 422 format)  */
	enum D4C_MIPI_NUM_OF_LANE lane;			/**< Number of Lanes  */
	unsigned short img_h;					/**< Image Height  */
	unsigned short img_w;					/**< Image Width  */
	D4C_MIPI_RESULT result;
};

/**
 * @struct D4C_MIPI_CON_Params
 * @brief MIPI CON Config structure
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
struct D4C_MIPI_CON_Params {
	enum D4C_MIPI_CLK_ONOFF tx_clk;			/**< MIPI CON TX CLK  */
	enum D4C_MIPI_RST_ONOFF tx_rst;			/**< MIPI CON RX CLK  */
	enum D4C_MIPI_CLK_ONOFF rx_clk;			/**< MIPI CON TX Reset  */
	enum D4C_MIPI_RST_ONOFF rx_rst;			/**< MIPI CON RX Reset  */
};

struct d4c_mipi_tx_info {
	unsigned int tx_data_h_size; /* width */
	unsigned int tx_data_v_size; /* height */
};

struct d4c_mipi_rx_info {
	unsigned int rx_data_h_size; /* width */
	unsigned int rx_data_v_size; /* height */
};

struct d4c_mipi_ctrl_info {
	enum D4C_MIPI_XTAL_SRC mipi_src_clock;
	enum D4C_MIPI_CH_FREQ mipi_ch_freq;
	enum D4C_MIPI_NUM_OF_LANE mipi_lane;
	enum d4c_mipi_op_mode mipi_op_mode;
	enum d4c_mipi_bridge_mode mipi_bridge_param;
};

struct d4c_mipi_info {
	struct d4c_mipi_tx_info mipi_tx_param;
	struct d4c_mipi_rx_info mipi_rx_param;
	struct d4c_mipi_ctrl_info mipi_ctrl_param;
};


#endif /* _D4C_MIPI_USER_TYPE_DEF_H_ */

