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

#ifndef MIPI_USER_TYPE_DEF_H_
#define MIPI_USER_TYPE_DEF_H_


#define	MIPI_SUCCESS                    0
#define	MIPI_FAIL                       (-1)

#define	MIPI_CSIM_SUCCESS               0
#define	MIPI_CSIM_IRQ_FAIL              (-1)
#define MIPI_CSIM_NULL_CALLBACK         (-2)
#define MIPI_CSIM_INVALID_INT_NUM       (-3)
#define	MIPI_CSIM_P_FULL_ERROR          (-4)
#define	MIPI_CSIM_H_FULL_ERROR          (-5)

#define	MIPI_CSIS_SUCCESS               0
#define	MIPI_CSIS_IRQ_FAIL              (-1)
#define MIPI_CSIS_NULL_CALLBACK         (-2)
#define MIPI_CSIS_INVALID_INT_NUM       (-3)
#define	MIPI_CSIS_ID_ERROR              (-4)
#define	MIPI_CSIS_CRC_ERROR             (-5)
#define	MIPI_CSIS_ECC_ERROR             (-6)
#define	MIPI_CSIS_FIFO_OVERFLOW         (-7)
#define	MIPI_CSIS_LOST_FE_ERROR         (-8)
#define	MIPI_CSIS_LOST_FS_ERROR         (-9)
#define	MIPI_CSIS_SOT_HS_ERROR          (-10)
#define	MIPI_CSIS_ODD_AFTER_ERROR       (-11)
#define	MIPI_CSIS_ODD_BEFORE_ERROR      (-12)
#define	MIPI_CSIS_EVEN_AFTER_ERROR      (-13)
#define	MIPI_CSIS_EVEN_BEFORE_ERROR     (-14)

#define MIPI_INITIAL     0
#define MIPI_NULL   NULL

#define MIPI_RESULT int

/**
 * @enum MIPI_CLK_ONOFF
 * @brief MIPI CLK on/off 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum MIPI_CLK_ONOFF {
   MIPI_CLK_DISABLE = 0,		/**< MIPI Clock Disable  */
   MIPI_CLK_ENABLE,     		/**< MIPI Clock Enable  */
};

/**
 * @enum MIPI_RST_ONOFF
 * @brief MIPI Reset State 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum MIPI_RST_ONOFF {
   MIPI_RST_RELEASE = 0,		/**< MIPI Reset Release  */
   MIPI_RST_RESET,      		/**< MIPI Reset Enable  */
};

/**
 * @enum MIPI_NUM_OF_LANE
 * @brief MIPI 동작 Lane 수를 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	TX/RX 모두 사용
 */
enum MIPI_NUM_OF_LANE {
   MIPI_LANE_1 = 0,				/**< MIPI 1 lane   */
   MIPI_LANE_2,					/**< MIPI 2 lanes  */
   MIPI_LANE_3,					/**< MIPI 3 lanes  */
   MIPI_LANE_4,					/**< MIPI 4 lanes  */
};

/**
 * @enum MIPI_LANE_CLK_EN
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
enum MIPI_LANE_CLK_EN {
   LANE_1_CLK_EN = 0x3,    		/**< MIPI 1 lane clock enable   */
   LANE_2_CLK_EN = 0x7, 		/**< MIPI 2 lanes clock enable  */
   LANE_3_CLK_EN = 0xF, 		/**< MIPI 3 lanes clock enable  */
   LANE_4_CLK_EN = 0x1F, 		/**< MIPI 4 lanes clock enable  */
};

/**
 * @enum MIPI_IMG_FORMAT
 * @brief MIPI RX의 수신 IMG 포맷 결정
 *        단. MIPI TX는 YUV422 고정이므로
 *        RX는 MIPI_IMG_FORMAT_422만 사용
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum MIPI_IMG_FORMAT {
   MIPI_IMG_FORMAT_422 = 0x1E,		/**< 422 Format    */
   MIPI_IMG_FORMAT_RAW8 = 0x2A,		/**< RAW8 Format   */
   MIPI_IMG_FORMAT_RAW10 = 0x2B,	/**< RAW10 Format  */
   MIPI_IMG_FORMAT_RAW12 = 0x2C,	/**< RAW12 Format  */
   MIPI_IMG_FORMAT_RAW14 = 0x2D,	/**< RAW14 Format  */
};

/**
 * @enum MIPI_XTAL_SRC
 * @brief MIPI Crystal Source Clk 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	회로 구성을 참고해서 선택할 것
 */
enum MIPI_XTAL_SRC {
   MIPI_XTAL_24M = 0,		/**< MIPI Xtal 24MHz Source  */
   MIPI_XTAL_27M,			/**< MIPI Xtal 27MHz Source  */
};

/**
 * @enum MIPI_CH_FREQ
 * @brief MIPI TX/RX 동작 Frequency 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	Source Clk에 따라 동작주파수가 다름
 */
enum MIPI_CH_FREQ {
	MIPI_27M_81M = 0,       /**< MIPI CSIM Channel Freq 81MHz  */
	MIPI_27M_99M,           /**< MIPI CSIM Channel Freq 99MHz  */
	MIPI_27M_148_25M,       /**< MIPI CSIM Channel Freq 148.25MHz  */
	MIPI_27M_180M,          /**< MIPI CSIM Channel Freq 180MHz  */
	MIPI_27M_209_45M,       /**< MIPI CSIM Channel Freq 209.45MHz  */
	MIPI_27M_297M,          /**< MIPI CSIM Channel Freq 297MHz  */
	MIPI_27M_324M,          /**< MIPI CSIM Channel Freq 324MHz  */
	MIPI_27M_414M,          /**< MIPI CSIM Channel Freq 414MHz  */
	MIPI_27M_477M,          /**< MIPI CSIM Channel Freq 477MHz  */
	MIPI_27M_540M,          /**< MIPI CSIM Channel Freq 540MHz  */
	MIPI_27M_594M,          /**< MIPI CSIM Channel Freq 594MHz  */
	MIPI_27M_657M,          /**< MIPI CSIM Channel Freq 657MHz  */
	MIPI_27M_756M,          /**< MIPI CSIM Channel Freq 756MHz  */
	MIPI_27M_837M,          /**< MIPI CSIM Channel Freq 837MHz  */
	MIPI_27M_900M,          /**< MIPI CSIM Channel Freq 900MHz  */
	MIPI_27M_999M,          /**< MIPI CSIM Channel Freq 999MHz  */

	MIPI_24M_80M = 0,       /**< MIPI CSIM Channel Freq 80MHz   */
	MIPI_24M_100M,          /**< MIPI CSIM Channel Freq 100MHz  */
	MIPI_24M_150M,          /**< MIPI CSIM Channel Freq 150MHz  */
	MIPI_24M_180M,          /**< MIPI CSIM Channel Freq 180MHz  */
	MIPI_24M_210M,          /**< MIPI CSIM Channel Freq 210MHz  */
	MIPI_24M_300M,          /**< MIPI CSIM Channel Freq 300MHz  */
	MIPI_24M_330M,          /**< MIPI CSIM Channel Freq 330MHz  */
	MIPI_24M_420M,          /**< MIPI CSIM Channel Freq 420MHz  */
	MIPI_24M_480M,          /**< MIPI CSIM Channel Freq 480MHz  */
	MIPI_24M_540M,          /**< MIPI CSIM Channel Freq 540MHz  */
	MIPI_24M_600M,          /**< MIPI CSIM Channel Freq 600MHz  */
	MIPI_24M_660M,          /**< MIPI CSIM Channel Freq 660MHz  */
	MIPI_24M_760M,          /**< MIPI CSIM Channel Freq 760MHz  */
	MIPI_24M_840M,          /**< MIPI CSIM Channel Freq 840MHz  */
	MIPI_24M_900M,          /**< MIPI CSIM Channel Freq 900MHz  */
	MIPI_24M_1000M,         /**< MIPI CSIM Channel Freq 1GHz  */
};

/**
 * @enum MIPI_DPDN_SWAP
 * @brief MIPI DP/DN SWAP 동작 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum MIPI_DPDN_SWAP {
   DPDN_SWAP_RELEASE = 0,	/**< MIPI DPDN SWAP Not Set  */
   DPDN_SWAP_SET,			/**< MIPI DPDN SWAP Set  */
};

/**
 * @enum MIPI_IMG_RESOL_STANDBY
 * @brief STANDBY 동작 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum MIPI_IMG_RESOL_STANDBY {
   RESOL_NOT_READY = 0,	/**< MIPI Standby for receiving ITU I/F Not ready  */
   RESOL_STANDBY,		/**< MIPI Standby for receiving ITU I/F  */
};

/**
 * @enum MIPI_PLL_BYPASS
 * @brief PLL 주파수 사용여부 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum MIPI_PLL_BYPASS {
   MIPI_PLL_OUTPUT = 0,		/**< MIPI CSIM PLL output  */
   MIPI_EXT_CLK,			/**< MIPI CSIM External Serial Clock  */
};

/**
 * @enum MIPI_BYTE_CLK_SRC_SEL
 * @brief BYTE Clk Source 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
enum MIPI_BYTE_CLK_SRC_SEL {
   MIPI_DPHY_PLL_SRC = 0,	/**< MIPI D-PHY PLL(default)  */
   MIPI_BIT_CLK_SRC,		/**< MIPI External bit clk source and byteclk source by dividing by 4  */
   MIPI_EXT_CLK_SRC,		/**< MIPI External clk bypass to Byteclk  */
};

/**
 * @enum MIPI_CSIS_PARALLEL
 * @brief MIPI RX Data alignment MASK 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum MIPI_CSIS_PARALLEL {
   NORMAL_OUTPUT = 0,	/**< MIPI Normal output  */
   BIT32_ALIGNMENT,		/**< MIPI 32 bit data alignment  */
};

/**
 * @enum MIPI_CSIS_UPDATE_SHADOW
 * @brief Shadow register 업데이트 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum MIPI_CSIS_UPDATE_SHADOW {
   DEFAULT_UPDATE_SHADOW_REG = 0,	/**< Strobe of updating shadow registers by default  */
   UPDATE_SHADOW_REG,				/**< Update shadow registers  */
};

/**
 * @enum MIPI_CSIS_RGB_SWAP
 * @brief RGB 위치 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum MIPI_CSIS_RGB_SWAP {
   MSB_R_LSB_B = 0,		/**< MSB is R and LSB is B  */
   MSB_B_LSB_R,			/**< MSB is B and LSB is R  */
};

/**
 * @enum MIPI_CSIS_WCLK_SRC
 * @brief Wrapper Clk 결정
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	MIPI User Manual 참조
 */
enum MIPI_CSIS_WCLK_SRC {
   CSIS_PCLK = 0,	/**< Wrapper clk source is PCLK  */
   CSIS_EXTCLK,		/**< Wrapper clk source is EXTCLK  */
};

/**
 * @enum MIPI_SEL_DEV
 * @brief Select device
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	none
 */
enum MIPI_SEL_DEV {
   MIPI_CSIM_ONLY = 0,				/**< Only use MIPI CSIM(Only use Tx part)   */
   MIPI_CSIS_ONLY,					/**< Only use MIPI CSIS(Only use Rx part)  */
   MIPI_ALL,					/**< use MIPI CSIM and CSIS(use both Tx and Rx part)  */
};

/**
 * @struct MIPI_CSIM_Params
 * @brief MIPI CSIM Config structure
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
struct MIPI_CSIM_Params {
	enum MIPI_XTAL_SRC xtal_src;		/**< Xtal source clk  */
	enum MIPI_CH_FREQ ch_freq;			/**< MIPI Ch. Freqency  */
	enum MIPI_NUM_OF_LANE lane;			/**< Number of Lanes  */
	unsigned short img_h;						/**< Image Height  */
	unsigned short img_w;						/**< Image Width  */
	unsigned char skew_ctrl;					/**< skew control value (nomally 0)  */
	unsigned char afc_en;						/**< AFC enable (nomally enable(1))  */
	MIPI_RESULT result;
};

/**
 * @struct MIPI_CSIS_Params
 * @brief MIPI CSIS Config structure
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
struct MIPI_CSIS_Params {
	enum MIPI_CH_FREQ ch_freq;			/**< MIPI Ch. Freqency  */
	enum MIPI_IMG_FORMAT format;		/**< Image Format (normally 422 format)  */
	enum MIPI_NUM_OF_LANE lane;			/**< Number of Lanes  */
	unsigned short img_h;						/**< Image Height  */
	unsigned short img_w;						/**< Image Width  */
	MIPI_RESULT result;
};

/**
 * @struct MIPI_CON_Params
 * @brief MIPI CON Config structure
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
struct MIPI_CON_Params {
	enum MIPI_CLK_ONOFF tx_clk;			/**< MIPI CON TX CLK  */
	enum MIPI_RST_ONOFF tx_rst;			/**< MIPI CON RX CLK  */
	enum MIPI_CLK_ONOFF rx_clk;			/**< MIPI CON TX Reset  */
	enum MIPI_RST_ONOFF rx_rst;			/**< MIPI CON RX Reset  */
};

/**
 * @struct MIPI_PDMA_Params
 * @brief MIPI PDMA Config structure
 *
 * @author Gunwoo nam <gunwoo.nam@samsung.com>
 * @note 	None
 */
struct MIPI_PDMA_Params {
	unsigned int mipi_rdma_base;	/* mipi read dma setting*/
	unsigned int no_of_req; 		/* DPC Request for 1 frame*/
	unsigned int dpc_req_size_nKB;	/* bytes per request*/
	unsigned int x;					/* stride				*/
	unsigned int y;
	unsigned int prog_addr;			/* dma prog base addr*/
	unsigned int data_addr; 		/* dma data base addr*/
	unsigned char ui8GpioGroup;
	unsigned char ui8GpioPin;
};


#endif   /* MIPI_USER_TYPE_DEF_H_ */

