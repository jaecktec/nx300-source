/**
 * @file be_type.h
 * @brief DRIMe4 User Level BayerEngine TYPES for Device Driver
 * @author Niladri Mukherjee <n.mukherjee@samsung.com>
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

#ifndef __USER_DD_BE_TYPE_H__
#define __USER_DD_BE_TYPE_H__

#include <media/drime4/be/d4_be_type.h>


enum be_iso_value {
	BE_ISO_100,
	BE_ISO_200,
	BE_ISO_400,
	BE_ISO_800,
	BE_ISO_1600,
	BE_ISO_3200,	
	BE_ISO_6400,	
	BE_ISO_12800,
	BE_ISO_25600,	
	BE_ISO_MAX,	
};


/**
 * @enum		be_addr_mode
 * @brief   BE ?êÏÑú ?¨Ïö©??Address??Ï¢ÖÎ•ò
 */
enum be_addr_mode {
	USE_BE_VIRTUAL_ADDR,
	USE_BE_PHYSICAL_ADDR = 0x123,
};

/**
 * @enum be_head_color
 * @brief  Bayer head color Command type
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_head_color {
	BE_HEAD_COLOR_RGGB = 0,
	BE_HEAD_COLOR_GRBG = 1,
	BE_HEAD_COLOR_GBRG = 2,
	BE_HEAD_COLOR_BGGR = 3,
	BE_HEAD_COLOR_MAX,
};

/**
 * @enum be_bit_type
 * @brief  Bayer Image Bit
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_ip_data_bit {
	BE_BIT_TYPE_BAYER_16BIT = 0,
	BE_BIT_TYPE_BAYER_14BIT = 0,
	BE_BIT_TYPE_BAYER_12BIT = 1,
	BE_BIT_TYPE_BAYER_10BIT = 2,
	BE_BIT_TYPE_BAYER_8BIT = 3
};

/**
 * @enum be_bit_type
 * @brief  Bayer Image Bit
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_dma_data_bit {
	BE_UNPACKED_DATA_BIT = 4,
	BE_PACKED_16BIT = 4,
	BE_PACKED_14BIT = 3,
	BE_PACKED_12BIT = 2,
	BE_PACKED_10BIT = 1,
	BE_PACKED_8BIT = 0,
};



/**
 * @enum be_snr_control_mode
 * @brief  Bayer SNR Operation Command type
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_snr_control_mode {
	BE_SNR_CONTROL_MODE_SNR = 0,
	BE_SNR_CONTROL_MODE_WNR = 1,
	BE_SNR_CONTROL_MODE_BI_FILTER = 2,
	BE_SNR_CONTROL_MODE_MORPH = 3,
	BE_SNR_CONTROL_MODE_4_ADD_1 = 4,
	BE_SNR_CONTROL_MODE_HALF_RESIZE = 5,
	BE_SNR_CONTROL_MODE_BYPASS = 6
};

/**
 * @enum be_wlet_mode
 * @brief  Bayer Wavelet Operation Control Command type
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_wlet_mode {
	BE_WLET_MODE_GD_AMHDR = 0,
	BE_WLET_MODE_DG_AMHDR = 1,
	BE_WLET_MODE_GD_F1_LLS = 2,
	BE_WLET_MODE_GD_F2F3F4_LLS = 3,
	BE_WLET_MODE_SUM_LLS = 4,
	BE_WLET_MODE_CHECKLIST = 5,
};


/**
 * @enum be_data_format
 * @brief  Bayer data format
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_pack_fmt {
	BYR_UNPACKED = 0,
	BYR_PACKED = 1
};

enum be_wlet_nr_level {
	BE_NR_LEVEL_MIN = 1,
	BE_NR_LEVEL_MID = 2,
	BE_NR_LEVEL_MAX = 3
};

/**
 * @enum be_dma_read_type
 * @brief  Bayer DMA read Command type
 * @author Niladri Mukherjee
 *
 */
enum be_dma_read_type {
	BE_DMA_RD_TYPE_BAYER_BYPASS = 0x0,
	BE_DMA_RD_TYPE_B2R = 0x1,
	BE_DMA_RD_TYPE_B2R_LUT = 0x2,
	BE_DMA_RD_TYPE_YCC_BYPASS = 0x3,
	BE_DMA_RD_TYPE_MAX,
};

/**
 * @enum be_dma_write_type
 * @brief  Bayer DMA Write Command type
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_dma_write_type {
	BE_DMA_WD_TYPE_BAYER_BYPASS = 0x0,
	BE_DMA_WD_TYPE_R2B = 0x1,
	BE_DMA_WD_TYPE_YCC_BYPASS = 0x2,
	BE_DMA_WD_TYPE_MAX,
};

/**
 * @enum be_img_type
 * @brief  Bayer image type
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_img_type {
	BE_IMAGE_TYPE_BAYER = 0, BE_IMAGE_TYPE_YCC = 1, BE_IMAGE_TYPE_MAX,
};

enum sg_prf_values {
	PRF_BINSLOW = 2048, PRF_BINSHIGH = 2048, PRF_ENTRY = 2048
};


/**
 * @enum d4_be_error_code
 * @brief  Bayer Engine Error Code
 * @author Niladri Mukherjee
 */
enum d4_be_error_code {
        /* Successful Operation*/
        BE_SUCCESS = 0,
        /* Invalid parameter*/
        BE_ERR_INVALID_PARAM = -1,
        /* Invalid parameter range*/
        BE_ERR_INVALID_RANGE = -2,
        BE_ERR_FILE_IO = -3,
        BE_ERR_FILE_SIZE = -4,
        BE_ERR_MEMORY_ALLOC_FAIL = -5,
        BE_ERR_INTERRUPT_INIT = -6,
        BE_ERR_OTHER_MODULE = -7,
        BE_ERR_REGISTER = -8,
        /* BE Interrupt Timeout Error */
        BE_ERR_INTR_TIME_OUT = -32,
        BE_AMHDR_FAILCHECK_DETECT = -33,
        /* SG SRAM access Error*/
        BE_ERR_SG_SRAM_ACCESS = -100,
        BE_ERR_SG_DMA_CHANNEL_SET_PARAM_ERROR = -101,
        BE_ERR_SG_UNSUPPORTED_IMG_TYPE = -102,
        BE_ERR_SG_INVALID_CMD = -103,
        BE_ERR_SG_TEST_RESULT_PROFILE = -104,
        BE_ERR_SG_TEST_RESULT_LME = -105,
        BE_ERR_SG_TEST_RESULT_GME = -106,
        BE_ERR_SG_TEST_RESULT_R2S = -107,
        BE_ERR_SG_TEST_RESULT_LMC = -108,
        BE_ERR_SG_TEST_RESULT_FWT = -109,
        BE_ERR_SG_TEST_RESULT_IWT = -110,
        BE_ERR_SG_TEST_RESULT_BLD_LUT = -111,
        BE_ERR_SG_TEST_RESULT_BLD_BLD = -112,
        /* DMA channel already used by another module*/
        BE_ERR_DMA_CHANNEL_ALREADY_USED = -200,
        /* DMA channel setting parameter error, invalid value*/
        BE_ERR_DMA_CHANNEL_SET_PARAM_ERROR = -201,
        BE_ERR_DMA_UNSUPPORTED_BIT_WIDTH = -202,
        BE_ERR_DMA_ADDRESS_NOT_ALIGNED = -203,
        BE_ERR_IRQ_REGISTER_FAIL = -300,
};

/**
 * @enum be_module
 * @brief  Bayer module
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_module {
	BE_MODULE_GHOST = 0x0001,
	BE_MODULE_SNR = 0x0002,
	BE_MODULE_SG = 0x0004,
	BE_MODULE_BLEND = 0x0008,
	BE_MODULE_FME = 0x0010,
	BE_MODULE_3DME = 0x0020,
	BE_MODULE_DMA = 0x0040,
	BE_MODULE_TOP = 0x0080,
	BE_MODULE_ALL = 0x00ff,
	BE_MODULE_MAX,
};

/**
 * @enum be_dma_mode
 * @brief  Bayer dma mode
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_dma_mode {
	BE_DMA_MODE_GHOST_GD = 0x0001,
	BE_DMA_MODE_GHOST_FCHK = 0x0002,
	BE_DMA_MODE_GHOST_FW = 0x0004,
	BE_DMA_MODE_GHOST_DB = 0x0008,
	BE_DMA_MODE_SNR = 0x0010,
	BE_DMA_MODE_SG = 0x0020,
	BE_DMA_MODE_BLD = 0x0040,
	BE_DMA_MODE_FME = 0x0080,
	BE_DMA_MODE_3DME = 0x0100,
	BE_DMA_MODE_MAX,
};

/**
 * @enum be_sram_mode
 * @brief  Bayer sram mode
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_sram_mode {
	BE_SRAM_MODE_GHOST_GD = 0x0001,
	BE_SRAM_MODE_GHOST_FCHK = 0x0002,
	BE_SRAM_MODE_GHOST_FW = 0x0004,
	BE_SRAM_MODE_GHOST_DB = 0x0008,
	BE_SRAM_MODE_SNR = 0x0010,
	BE_SRAM_MODE_SG = 0x0020,
	BE_SRAM_MODE_BLD = 0x0040,
	BE_SRAM_MODE_FME = 0x0080,
	BE_SRAM_MODE_3DME = 0x0100,
	BE_SRAM_MODE_MAX,
};

/**
 * @enum be_clock_switch
 * @brief  Bayer top clock control
 * @author Niladri Mukherjee
 */
enum be_clock_switch {
	BE_CLOCK_ENABLE = 1, BE_CLOCK_DISABLE = 0,
};

/**
 * @enum be_dma_opr
 * @brief  Bayer DMA Operation Process Control
 * @author Niladri Mukherjee
 */
enum be_dma_opr {
	BE_DMA_READ = 0, BE_DMA_WRITE = 1,
};

/**
 * @enum be_wlet_stack
 * @brief  Bayer Wavelet Operation Process Control
 * 			during Wavelet Operation
 * @author Niladri Mukherjee
 */
enum be_wlet_stack {
	BE_WLET_STACK_FWD = 0, BE_WLET_STACK_INV = 1, BE_WLET_STACK_INV_C = 2
};


/**
 * @enum be_sg_opr_mode
 * @brief  Bayer Sg Operation Command type
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_sg_opr_mode {
	BE_SG_MODE_AMHDR = 0, BE_SG_MODE_LLS = 1
};

enum be_sg_block_const_param {
	HistO_SCALE = 4,
	HistO_SCALE_1 = 1,
	SAMPLE_NUM = 4096,
	LOWBRIGHT = 14 * 10,
	LUT_bias = (1 << (14)),
	slope_div = (1 << (14))
};

/**
 * @enum be_sg_profiler_mode
 * @brief  Bayer Sg PRF Command type
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_sg_profiler_mode {
	prf_mode_0 = 0, prf_mode_1 = 1
};


/**
 * @enum be_wavelet_band
 * @brief  Bayer wavelet band Command type
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_wavelet_band {
	LL = 0, LH = 1, HL = 2, HH = 3
};

/**
 * @enum be_ghost_fchk_fw_cmd_type
 * @brief  Bayer Ghost Command type
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_ghost_fchk_fw_cmd_type {
	BE_GHOST_CMD_GD = 0,
	BE_GHOST_CMD_FW_PRE = 1,
	BE_GHOST_CMD_FW_WEIGHT = 2,
	BE_GHOST_BAYER_DEGHOST_BLEND = 3,

	/*Double Threshold Forward*/
	BE_GHOST_FCHK_MODE_DTH_FWD = 4,
	/*Double Threshold Reverse*/
	BE_GHOST_FCHK_MODE_DTH_REV = 5,
	/*Over Spec Motion Check - Low Ghost Detect*/
	BE_GHOST_FCHK_MODE_OSMC_LGD = 6,
	/*Over Spec Motion Check - Low Ghost Count*/
	BE_GHOST_FCHK_MODE_OSMC_LGC = 7,
	/*Fail Check 2*/
	BE_GHOST_FCHK_MODE_FCHK2 = 8,
	BE_GHOST_FCHK	 = 9,
	BE_GHOST_FCHK_MODE_OFF = -1,
};

/**
 * @enum be_ghost_mode
 * @brief  Bayer Ghost Operation mode
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_ghost_mode {
	BE_GHOST_MODE_AMHDR = 0, BE_GHOST_MODE_LLS = 1
};


/**
 * @enum be_ycc_type
 * @brief  Bayer YCC Operation mode
 * 			for Amhdr
 * @author Niladri Mukherjee
 */
enum be_ycc_type {
	BE_YCC_8BITS, BE_YCC_10BITS,
};

/**
 * @enum be_snr_opr_mode
 * @brief  Bayer SNR Operation mode
 * 			for LLS and Amhdr
 * @author Niladri Mukherjee
 */
enum be_snr_opr_mode {
	BE_SNR_BI_FILTER = 1,
	BE_SNR_BLEND = 2,
	BE_SNR_MORPH = 3,
	BE_SNR_WNR = 4,
	BE_SNR_SNR = 5
};


/**
 * @enum cme_intr_control
 * @brief 3DME interrupt setting value
 *
 * @author Yunmi Lee
 */
enum cme_intr_control {
    BE_3DME_INTR_OFF = 0, /**< 3DME Interrupt Disable */
    BE_3DME_INTR_ON = 1  /**< 3DME Interrupt Enable */
};

/**
 * @enum cme_intr_type
 * @brief 3DME interrupt type
 *
 * @author Yunmi Lee
 */
enum cme_intr_type {
    CME_INTR_FIN = 0,        /**< 3DME Î™®Îì† ?àÎèÑ?∞Ïóê ?Ä???ôÏûë???ÑÎ£å???Ä??Interrupt - only available */
    CME_INTR_EACH_N_FIN = 1, /**< Î™®Îì† ?àÎèÑ?∞Ïùò ?ôÏûë ?ÑÎ£å?úÏ†êÍ≥?Í∞ÅÍ∞Å???àÎèÑ?∞Ïóê ?Ä???ôÏûë?ÑÎ£å ?úÏ†ê Î™®Îëê Î∞úÏÉù?òÎäî Interrupt(?¨Ïö©?òÏ? ?äÏùå) - disable */
    CME_INTR_EACH = 2        /**< Í∞??àÎèÑ???ôÏûë?ÑÎ£å ?úÏ†ê??Î∞úÏÉù?òÎäî Interrupt(?¨Ïö©?òÏ? ?äÏùå) - disable */
};

/**
 * @enum fme_intr_control
 * @brief FME interrupt setting value
 *
 * @author Yunmi Lee
 */
enum fme_intr_control {
    BE_FME_INTR_OFF, /**< FME Interrupt Disable */
    BE_FME_INTR_ON   /**< FME Interrupt Enable */
};

/**
 * @enum fme_search_config
 * @brief FME ?àÎèÑ?∞Ïùò X Ï∂ïÏùò search Î≤îÏúÑ ?§Ï†ï Í∞? *
 * @author Yunmi Lee
 */
enum fme_search_config {
    FME_SEARCH_SHORT, /**< range -1~ +1*/
    FME_SEARCH_LARGE  /**< range -2~ +2*/
};


#define BE_WLET_LEVEL_MAX   3


/************************************
 * BAYER PROGRAMMING DATA TYPES
 ************************************/
/*======================================
 * RGB DATA TYPE
 *=====================================*/
struct be_rgb_data {
	int r_slope;
	int r_lowth;
	int r_highth;
	int r_wlut;
	int r_offset;

	int g_slope;
	int g_lowth;
	int g_highth;
	int g_wlut;
	int g_offset;

	int b_slope;
	int b_lowth;
	int b_highth;
	int b_wlut;
	int b_offset;

};


/**
 * @struct be_sg_dma_image_val
 * @brief  SG Block Programming for LLS
 * 			and Amhdr , dma image
 * 			values
 * @author Niladri Mukherjee
 */
struct be_sg_dma_image_val {
	unsigned short hsize;
	unsigned short vsize;
	unsigned int m_linear;
	struct be_rgb_data rbg_info;
};

/**
 * @struct be_sg_dma_info
 * @brief  SG Block Programming for LLS
 * 			and Amhdr , SG dma setting
 * 			values
 *
 *
 * @author Niladri Mukherjee
 */
struct be_sg_dma_info {
	int channel; /*channel number which is being used..*/
	int rw_type;
	int v_inv;
	int expand;
	int desel;
	enum be_head_color bayer_type;
	enum be_ip_data_bit bit_shift;
	enum be_dma_data_bit dma_bit;
	struct be_sg_dma_image_val sgdmaimg_info;
};


/**
 * @struct be_image_info
 * @brief  Bayer Top Programming for LLS
 * 			and Amhdr ,Image Info
 * 			these are generic structures
 * 			used for programming
 * @author Niladri Mukherjee
 */
struct be_image_info {
	unsigned int img_width;
	unsigned int img_height;
	unsigned int byr_width;
	unsigned int byr_height;
	/* THis should be half of img_stride*/
	unsigned int byr_stride;
	/*This is used only in case of Ghost Detection*/
	unsigned int ghost_stride;
	/*This is the full image stride*/
	unsigned int img_stride;
};


/**
 * @struct be_img_addr
 * @brief  Bayer Top Programming for LLS
 * 			and Amhdr ,Image address
 * 			these are generic structures
 * 			used for programming
 * @author Niladri Mukherjee
 */
struct be_img_addr {
	unsigned int addr0;
	unsigned int addr1;
	unsigned int addr2;
	unsigned int addr3;
};

/**
 * @struct be_wlet_addr
 * @brief  Bayer Top Programming for LLS
 * 			and Amhdr ,Image address
 * 			these are generic structures
 * 			used for programming
 * @author Niladri Mukherjee
 */
struct be_wlet_addr {
	unsigned int LL_addr;
	unsigned int LH_addr;
	unsigned int HL_addr;
	unsigned int HH_addr;
};

/*======================================
 * RGB DATA TYPE
 *=====================================*/
struct be_rgb_in_addr {
	unsigned int rgb_in_r_addr;
	unsigned int rgb_in_g_addr;
	unsigned int rgb_in_b_addr;
};

struct be_rgb_out_addr {
	unsigned int rgb_out_r_addr;
	unsigned int rgb_out_g_addr;
	unsigned int rgb_out_b_addr;
};

struct be_blend_image_info {
	unsigned int img_width;
	unsigned int img_height;
	unsigned int img_swidth;
	unsigned int img_sheight;
	unsigned int byr_stride;
	unsigned int img_stride;
};

/*===============BAYER TOP=====================*/

/**
 * @struct be_path_info
 * @brief  Bayer Top Programming for LLS
 * 			and Amhdr ,top-path info
 * @author Niladri Mukherjee
 */
struct be_path_info {
	enum be_module module;
	enum be_clock_switch clock;
	int tile_num;
};


/**
 * @struct bayer_sram_dma_setter
 * @brief  Bayer Top Programming for LLS
 * 			and Amhdr ,sram and Dma setting
 * @author Niladri Mukherjee
 */
struct bayer_sram_dma_setter {
	/*DMA mode*/
	enum be_dma_mode dma_mode;
	/*SRAM mode*/
	enum be_sram_mode sram_mode;
};

/**
 * @struct be_dma_data_info
 * @brief  Bayer Top Programming for LLS
 * 			and Amhdr ,DMA setting
 * @author Niladri Mukherjee
 */
struct be_dma_data_info {
	unsigned short width;
	unsigned short height;
	unsigned int baseaddr_even;
	unsigned int baseaddr_odd;
	unsigned int delta;
	unsigned int startx; /*only for WDMA*/
	enum be_ip_data_bit bit_shift;
	enum be_dma_data_bit dma_bit;
	unsigned short burst_len;
};

/**
 * @struct BYR_Addr
 * @brief  Bayer Top Programming for LLS
 * 			and Amhdr ,Image address
 * 			these are generic structures
 * 			used for programming
 * @author Niladri Mukherjee
 */
struct BYR_Addr {
	unsigned int addr0;
	unsigned int addr1;
	unsigned int addr2;
	unsigned int addr3;
};


struct tBeDmaChannelInfo {
	enum be_dma_opr rw;
	unsigned char channel; /*channel number
	 which is being used..*/
	unsigned char data_info_num; /*number of data_info
	 field that has proper value.*/
	struct be_dma_data_info data_info[4];
};

/*============SNR-BLOCK DATA-TYPES=============*/
/**
 * @struct be_snr_info
 * @brief  SNR Block Programming
 * 			values
 * @author Niladri Mukherjee
 */
struct be_snr_info {
	/*common*/
	struct be_image_info snr_img_info;
	unsigned int tile_width;
	unsigned int tile_height;
	unsigned int rim_pixel;
	int half_size;
	struct be_rgb_in_addr rgb_in_addr;
	struct be_rgb_out_addr rgb_out_addr;
	enum be_head_color byr_type;
	enum be_ip_data_bit byr_bits;
	enum be_dma_data_bit dma_bit;
	enum be_snr_opr_mode snr_opp;
	enum be_pack_fmt byr_pak_fmt;
};
/*============SG-BLOCK DATA-TYPES=============*/

struct be_sg_img_info {
	unsigned int histo_scale;
	unsigned int norm;
	unsigned int bound;
	unsigned int intval;
	unsigned int m_linear;
};
/**
 * @struct motion_vector
 * @brief  SG Block Programming for LLS
 * 			and Amhdr , motion vector
 * 			values for x and y axis
 *
 *
 * @author Niladri Mukherjee
 */
struct motion_vector {
	int x_vector;
	int y_vector;
};

/**
 * @struct sg_bayer_add
 * @brief  SG Block Programming for LLS
 * 			and Amhdr , structure defines
 *			the address for each of let
 *			set, ret and lmc images
 *
 *
 * @author Niladri Mukherjee
 */
struct sg_bayer_add {
	struct be_img_addr let;
	struct be_img_addr ret;
	struct be_img_addr set;
	struct be_img_addr lmc;
};

/**
 * @struct sg_profiler_info
 * @brief  SG Block Programming for LLS
 * 			and Amhdr , defines profiling
 *			data structures for SG
 *
 *
 * @author Niladri Mukherjee
 */
struct sg_profiler_info {
	/* profile */
	unsigned int bound;
	unsigned int intval;
	unsigned int m_linear;
	struct be_rgb_data rgb_info;
};

/**
 * @struct sg_me_info
 * @brief  SG Block Programming for LLS
 * 			and Amhdr , defines local motion
 * 			estimation data structures
 *
 *
 * @author Niladri Mukherjee
 */
struct sg_me_info {
	unsigned int gme_level;
	unsigned int lme_level;
	unsigned int subpixel;
	unsigned int llsorhdr;
	unsigned int w_th;
	unsigned int wlow;
	unsigned int whigh;
	unsigned int wlow2;
	unsigned int whigh2;
	unsigned int gme_kk;
	unsigned int lme_kk;
	unsigned int sadwc_th;
	unsigned int sumsad_low;
	unsigned int sumsad_high;
	unsigned char bw[16][16];
	int lmv_limit;
	struct motion_vector gmv;
	struct motion_vector lmv[18 * 18];
};

/**
 * @struct sg_lmc_info
 * @brief  SG Block Programming for LLS
 * 			and Amhdr , defines local motion
 * 			compensation factor in the
 * 			x and y axis
 *
 *
 * @author Niladri Mukherjee
 */
struct sg_lmc_info {
	unsigned int invoff_x;
	unsigned int invoff_y;
};

/**
 * @struct sg_r2s_info
 * @brief  SG Block Programming for LLS
 * 			and Amhdr , defines r2s exposure
 * 			value
 *
 *
 * @author Niladri Mukherjee
 */
struct sg_r2s_info {
	unsigned int r2s_expo;
};



/**
 * @struct sg_prf_cmd_info
 * @brief  SG Block Programming for LLS
 * 			and Amhdr used for LMC, Profiling
 * 			GME and R2S
 *
 *
 * @author Niladri Mukherjee
 */
struct sg_prf_cmd_info {
	struct sg_profiler_info sg_prf_val;
};


struct sg_bayer_add_lls {
	struct BYR_Addr let;
	struct BYR_Addr ret;
	struct BYR_Addr lmc;
};

/**
 * @struct sg_top_cmd_info
 * @brief  SG Block Programming for LLS
 * 			GME and R2S
 *
 *
 * @author Niladri Mukherjee
 */
struct sg_lls_cmd_info {
	enum be_head_color byr_type;
	enum be_ip_data_bit byr_bits;
	enum be_dma_data_bit dma_bit;
	enum be_pack_fmt byr_pak_fmt;
	enum be_sg_opr_mode mode;
	enum be_addr_mode addr_mode;
	struct sg_bayer_add_lls sg_bayer_addr;
	struct be_image_info sg_img_values;
	struct sg_me_info sg_me_val;
	struct sg_lmc_info sg_lmc_val;
	struct sg_r2s_info sg_r2s_val;
	int set_var;
};



struct sg_hdr_cmd_info {
	enum be_head_color byr_type;
	enum be_ip_data_bit byr_bits;
	enum be_dma_data_bit dma_bit;
	enum be_pack_fmt byr_pak_fmt;
	enum be_sg_opr_mode mode;
	enum be_addr_mode addr_mode;
	struct sg_bayer_add sg_bayer_addr;
	struct be_image_info sg_img_values;
	struct sg_profiler_info sg_prf_val;
	struct sg_me_info sg_me_val;
	struct sg_lmc_info sg_lmc_val;
	struct sg_r2s_info sg_r2s_val;
};


/*=============3DME BLOCK TYPES===============*/

/**
 * @struct cme_open_config
 * @brief 3DME Driver Î•?open ?òÍ∏∞?ÑÌïú ?∞Ïù¥?Ä Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct cme_open_config {
	unsigned int imgh; /**< ?ÅÏÉÅ??horizontal size */
	unsigned int imgv; /**< ?ÅÏÉÅ??vertical size */
	enum cme_intr_type intr; /**< 3DME Interrupt Type Í≤∞Ï†ï */
	enum d4_be_error_code err; /**< [out] open ?®Ïàò???ïÏÉÅ?òÌñâ ?¨Î? Í∞??Ä??*/
};

/**
 * @struct cme_window_info
 * @brief 3DME Window ?êÎ????ïÎ≥¥Î•??§Ï†ï?òÍ∏∞ ?ÑÌïú ?∞Ïù¥?Ä Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct cme_window_info {
	unsigned int win_id; /**< window identification (0 ~ 255) */
	unsigned int sizeh; /**< window horizontal size */
	unsigned int sizev; /**< window vertical size */
				/**< @note Í∞??àÎèÑ?∞Ïùò horizontal, valtical size ??Í∞ôÎã§. */
	unsigned int offsetx; /* window ?ÑÏπò??x Ï¢åÌëú */
	unsigned int offsety; /* window ?ÑÏπò??y Ï¢åÌëú */
	enum d4_be_error_code err; /*[out] window ?§Ï†ï???Ä???ïÏÉÅ?òÌñâ ?¨Î? Í∞??Ä??*/
};

/**
 * @struct cme_mv_result
 * @brief Í∞??àÎèÑ?∞Ïóê ?Ä??Í≤∞Í≥º motion vector Í∞??Ä??Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct cme_mv_result {
	unsigned int win_id; /**< window identification (0 ~ 255) */
	int mv_x; /**< [out] Í≤∞Í≥º Motion Vector ??x Ï¢åÌëú */
	int mv_y; /**< [out] Í≤∞Í≥º Motion Vector ??y Ï¢åÌëú */
	enum d4_be_error_code err; /**< [out] ?ïÏÉÅ?òÌñâ ?¨Î? Í∞??Ä??*/
};

/**
 * @struct cme_sad_result
 * @brief Í∞??àÎèÑ?∞Ïóê ?Ä??Í≤∞Í≥º minimum SAD Í∞??Ä??Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct cme_sad_result {
    unsigned int win_id; /**< window identification (0 ~ 255) */
    unsigned int min_sad;  /**< [out] Í≤∞Í≥º minimum SAD Í∞?*/
    enum d4_be_error_code err; /**< [out] ?ïÏÉÅ?òÌñâ ?¨Î? Í∞??Ä??*/
};

/**
 * @struct cme_search_config
 * @brief 3DME window ??search range ?§Ï†ï Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct cme_search_config {
	unsigned int range_x; /**< window ??x Ï∂ïÏùò search range (10~ 40) */
	unsigned int range_y; /**< window ??y Ï∂ïÏùò search range (0~ 10) */
	unsigned int num_search; /**< window ??Í∞úÏàò (1~ 256) */
	enum d4_be_error_code err; /*[out] ?ïÏÉÅ?òÌñâ ?¨Î? Í∞??Ä??*/
};

/**
 * @struct cme_set_dma
 * @brief 3DME Read Video DMA ?§Ï†ï Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct cme_set_dma {
	unsigned int d0_addr; /**< ?ºÏ™Ω ?ÅÏÉÅ???∞Ïù¥?Ä Ï£ºÏÜå */
	int d0_stride; /**< ?ºÏ™Ω ?ÅÏÉÅ???∞Ïù¥?Ä stride */
	unsigned int d1_addr; /**< ?§Î•∏Ï™??ÅÏÉÅ???∞Ïù¥?Ä Ï£ºÏÜå */
	int d1_stride; /**< ?§Î•∏Ï™??ÅÏÉÅ???∞Ïù¥?Ä Ï£ºÏÜå */
};

/**
 * @struct be_3dme_window_info
 * @brief user widnow config data
 *
 * @author Yunmi Lee
 */
struct be_3dme_window_info {
	unsigned int window_id; 		/**< id number of an window : 0 ~ 255 */
	unsigned int window_h;				/**< window horizontal size - all windows have same value */
	unsigned int window_v;				/**< window vertical size - all windows have same value */
	unsigned int offset_x;				/**< offset x of an window */
	unsigned int offset_y;				/**< offset y of an window */
};

/**
 * @struct be_3dme_data_info
 * @brief input data info
 *
 * @author Yunmi Lee
 */
struct be_3dme_data_info {
	unsigned int src_addr0;			/**< source image 0 address */
	unsigned int src_stride0; 	/**< source image 1 address */
	unsigned int src_addr1; 		/**< source image 0 stride */
	unsigned int src_stride1; 	/**< source image 1 stride */
};

/**
 * @struct be_motion_vector
 * @brief motion vector
 *
 * @author Yunmi Lee
 */
struct be_motion_vector {
	int mv_x;								/**< x value of a motion vector */
	int mv_y;								/**< y value of a motion vector */
};

/**
 * @struct be_3dme_result_info
 * @brief 3dme result data
 *
 * @author Yunmi Lee
 */
struct be_3dme_result_info {
	unsigned int window_id;				/**< id number of an window : 0 ~ 255  */
	struct be_motion_vector mv;	/**< a motion vector */
	unsigned int sad;								/**< sum of absolute difference */
};

/*=============FME BLOCK TYPES===============*/

/**
 * @struct fme_open_config
 * @brief FME Driver Î•?open ?òÍ∏∞?ÑÌïú ?∞Ïù¥?Ä Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct fme_open_config {
    unsigned int img_h; /**< ?ÅÏÉÅ??horizontal size */
    unsigned int img_v; /**< ?ÅÏÉÅ??vertical size */
    enum d4_be_error_code err; /**< [out] open ?®Ïàò???ïÏÉÅ?òÌñâ ?¨Î? Í∞??Ä??*/
};

/**
 * @struct fme_window_info
 * @brief FME window Î•??§Ï†ï?òÍ∏∞ ?ÑÌïú Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct fme_window_info {
	unsigned int size_h; /**< window horizontal size */
	unsigned int size_v; /**< window vertical size */
	unsigned int offset_x; /**< window ?ÑÏπò??x Ï¢åÌëú */
	unsigned int offset_y; /**< window ?ÑÏπò??y Ï¢åÌëú */
	enum d4_be_error_code err; /**< [out] ?ïÏÉÅ ?òÌñâ ?¨Î?Í∞??Ä??*/
};

/**
 * @struct fme_mv_result
 * @brief FME ?òÌñâ Í≤∞Í≥º Motion Vector Í∞??Ä??Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct fme_mv_result {
    unsigned int mv_x; /**< [out] Motion vector ??x Ï¢åÌëú */
    unsigned int mv_y; /**< [out] Motion vector ??y Ï¢åÌëú */
};

/**
 * @struct fme_search_info
 * @brief FME search ?òÌñâ Í∞??Ä??Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct fme_search_info {
    enum fme_search_config config; /**< search config */
    enum d4_be_error_code err; /**< [out] ?ïÏÉÅ ?òÌñâ ?¨Î?Í∞??Ä??*/
};

/**
 * @struct fme_dma_info
 * @brief FME Read Video DMA Í∞??Ä??Íµ¨Ï°∞Ï≤? *
 * @author Yunmi Lee
 */
struct fme_dma_info {
	unsigned int d0_addr; /**< ?ºÏ™Ω?ÅÏÉÅ ?∞Ïù¥?Ä Ï£ºÏÜå */
	int d0_stride; /**< ?ºÏ™Ω ?ÅÏÉÅ ?∞Ïù¥?Ä stride */
	unsigned int d1_addr; /**< ?§Î•∏Ï™??ÅÏÉÅ ?∞Ïù¥?Ä Ï£ºÏÜå */
	int d1_stride; /**< ?§Î•∏Ï™??ÅÏÉÅ ?∞Ïù¥?Ä stride */
};

/**
 * @struct be_fme_window_info
 * @brief user widnow config data
 *
 * @author Yunmi Lee
 */
struct be_fme_window_info {
	unsigned int window_h;				/**< window horizontal size - all windows have same value */
	unsigned int window_v;				/**< window vertical size - all windows have same value */
	unsigned int offset_x;				/**< offset x of an window */
	unsigned int offset_y;				/**< offset y of an window */
};

/**
 * @struct be_fme_data_info
 * @brief input data info
 *
 * @author Yunmi Lee
 */
struct be_fme_data_info {
	unsigned int src_addr0;			/**< source image 0 address */
	unsigned int src_stride0; 	/**< source image 1 address */
	unsigned int src_addr1; 		/**< source image 0 stride */
	unsigned int src_stride1; 	/**< source image 1 stride */
};

/*=============GHOST BLOCK TYPES===============*/
/**
 * @struct be_ghost_img_addr
 * @brief  Ghost Detection Image Addresses
 * 		   - storage area  for LLS and Amhdr
 *
 * @author Niladri Mukherjee
 */
struct be_ghost_img_addr {
	unsigned int diff_addr;
	unsigned int diff_r_addr;

	unsigned int gf1_addr;
	unsigned int gf2_addr;
	unsigned int gf3_addr;

	unsigned int pre_gf3_addr;
	unsigned int morph_gf3_addr;
	unsigned int low_gf3_addr;

	unsigned int w1_addr;
	unsigned int w2_addr;
	unsigned int w1_r_addr;
	unsigned int w2_r_addr;
};

/**
 * @struct be_feathering_info
 * @brief  Featherign Data Structure used in
 * 		   - Ghost Detection programming
 * 		   for LLS and Amhdr
 *
 * @author Niladri Mukherjee
 */
struct be_feathering_info {
	unsigned short low_th;
	unsigned short high_th;
	unsigned short scale_weight;
	/* FW Params */
	unsigned short init_weight;
	unsigned short aout1;
	unsigned short aout2;
	unsigned short fw_offset;
};

struct be_amhdr_time {
	unsigned int let_time;
	unsigned int set_time;
};

/**
 * @struct be_ghost_info
 * @brief  Ghost Detection Data Structure used in
 * 		   - Ghost Image Detection for LLS and Amhdr
 *
 * @author Niladri Mukherjee
 */
struct be_ghost_info {
	struct be_image_info ghost_img_info;

	struct be_img_addr ret_nr_g_detect;
	struct be_img_addr ret_nr_de_ghost;
	struct be_img_addr lmc;
	struct be_img_addr let_dg;

	struct be_ghost_img_addr ghost_addr;
	struct be_rgb_data rgb_info;
	struct be_sg_img_info sg_info;
	struct be_feathering_info fw_info;
	struct be_amhdr_time amhdr_time;

	enum be_head_color byr_type;
	enum be_ip_data_bit byr_bits;
	enum be_dma_data_bit dma_bit;
	enum be_pack_fmt byr_pak_fmt;
	enum be_ghost_mode ghost_mode;
	enum be_ghost_fchk_fw_cmd_type mode;
	enum be_addr_mode addr_mode;
	enum be_iso_value iso_value;
};

/*==============Blend Types=====================*/
struct be_blend_ycc_addr {
	unsigned int set_y_addr;
	unsigned int set_c_addr;
	unsigned int let_y_addr;
	unsigned int let_c_addr;
	unsigned int set_vga_y_addr;
	unsigned int set_vga_c_addr;
	unsigned int let_vga_y_addr;
	unsigned int let_vga_c_addr;
	unsigned int bld_y_addr;
	unsigned int bld_c_addr;
};

/**
 * @struct be_blend_type
 * @brief  YCC Blend Data Structure used
 * 	- Blending in YCC domain programming   for Amhdr
 *	LPF_PreParam	    8bit    initial val = 4	    final val = (>>6)
 *	LPF_Param	        10bit 	initial val = 51    final val = 4096*0.0125
 *	BlendShadowParam	10bit 	initial val = 512	final val= 256*2		        for Blend Pre LUT
 *	ColorBalanceOffset	10bit	initial val = 768	0 (max), 1023 (min)		         -do-
 *
 *	CE_Weight1	        8bit	initial val = 80	0 (max), 255 (min)		         Blend
 *	CE_Weight2	        8bit	initial val = 80	0 (max), 255 (min)		         -do-
 *	SRC_Wt		        8bit	initial val = 126	0 (max), 255 (min)		         -do-
 *	HDRImg2Param	    8bit	initial val = 160	128*1.25			             -do-
 * @author Niladri Mukherjee
 */
struct be_blend_type {
	unsigned int lpf_preparam;
	unsigned int lpf_param;
	unsigned int blendshadowparam;
	unsigned int colorbalanceoffset;
	unsigned int ce_weight1;
	unsigned int ce_weight2;
	unsigned int src_wt;
	unsigned int hdrimg2param;
	unsigned int cmode;
	unsigned int width_lpf1;
	unsigned int height_lpf1;
	unsigned int width_lpf2;
	unsigned int height_lpf2;
	unsigned int numofx;
	unsigned int numofy;
	unsigned int numofxy;
};


/**
 * @struct be_ycc_blend_info
 * @brief  YCC Blend Data Structure used in
 * 		   - Blending in YCC domain programming
 * 		   for Amhdr
 * 		   be_head_color gives the head color for the image
 * 		   be_ip_data_bit bit format for Raw bayer file
 * 		   be_ycc_type to be converted to 10 bit or 8 bit ycc image
 * 		   SETIndex2Param    16bit(bit)  320(initial value)  256*1.25(max)
 *		   SETIndex3Param	 16bit(bit)  512(initial value)   256*2  (max)
 *		   SETImgMax		 10bit(bit)	 1023(initial value)
 * @author Niladri Mukherjee
 */
struct be_ycc_blend_info {
	struct be_blend_image_info img_info;
	enum be_head_color byr_type;
	enum be_ip_data_bit byr_bits;
	enum be_dma_data_bit dma_bit;
	enum be_ycc_type ycc_bits;
	enum be_pack_fmt byr_pak_fmt;
	enum be_addr_mode addr_mode;
	struct be_blend_ycc_addr ycc_addr;
	struct be_blend_type blend_type;
	unsigned int setindex2param, setindex3param;
	unsigned int init_setimgmax;
};

/*========Wavelet NR Types=======================*/
/**
 * @struct be_wavelet_addr
 * @brief  Wavelet Data Structure for Image
 * 		   - address storage
 *
 * @author Niladri Mukherjee
 */
struct be_wavelet_addr {
	/*RET*/
	struct BYR_Addr ibyr_addr;
	/*RET NR GD or RET NR DG - Result of IWT*/
	struct be_img_addr ibyr_ret_addr;
	struct be_wlet_addr addr0_nr_out;
	struct be_wlet_addr addr1_nr_out;
	struct be_wlet_addr addr2_nr_out;
	struct be_wlet_addr addr3_nr_out;

	unsigned int resize_out_addr[3];/*use only G component*/
	struct be_wlet_addr addr0_coeff[3];
	struct be_wlet_addr addr1_coeff[3];
	struct be_wlet_addr addr2_coeff[3];
	struct be_wlet_addr addr3_coeff[3];
};

/**
 * @struct be_wavelet_info
 * @brief  Wavelet Data Structure used in
 * 		   - Noise Reduction programming
 * 		   for LLS and Amhdr
 *
 * @author Niladri Mukherjee
 */
struct be_wavelet_info {
	/*RGGB, GBRG, GRBG, BGGR*/
	enum be_head_color byr_type;
	/*14, 12, 10, 8*/
	enum be_ip_data_bit byr_bits;
	enum be_dma_data_bit dma_bit;
	/*Packed/Un-Packed*/
	enum be_pack_fmt byr_pak_fmt;
	enum be_addr_mode addr_mode;
	enum be_wlet_mode mode;
	struct be_image_info wlet_img_info;
	struct be_wavelet_addr wlet_addr;
	int level;
};

/**
 * @struct be_pack_img_info
 * @brief  Wavelet Data Structure used in
 * 		   - Noise Reduction programming
 * 		   for LLS and Amhdr
 *
 * @author Niladri Mukherjee
 */
struct be_pack_img_info {
	enum be_head_color byr_type;
	enum be_ip_data_bit byr_write_ip_bits;
	enum be_ip_data_bit byr_read_ip_bits;
	enum be_dma_data_bit read_dma_bit;
	enum be_dma_data_bit write_dma_bit;
	struct BYR_Addr unpacked_source_addr;
	unsigned int packed_out_addr;
	unsigned int img_width;
	unsigned int img_height;
	unsigned int byr_width;
	unsigned int byr_height;
	unsigned int pack_comp_size;
	unsigned int unpack_comp_size;
};

/*========LLS Data Structues=====*/

/**
 * @struct be_lls_img_addr
 * @brief  LLS Data Structure image
 * 		   - address and destination
 * 		   -image address
 *
 * @author Niladri Mukherjee
 */
struct be_lls_img_addr {
	/*
	unsigned int src_img1;
	unsigned int src_img2;
	unsigned int src_img3;
	unsigned int src_img4;
	unsigned int dst_img;
	*/
	struct be_img_addr src_img1;
	struct be_img_addr src_img2;
	struct be_img_addr src_img3;
	struct be_img_addr src_img4;
	struct be_img_addr dst_img;
};

/**
 * @struct be_lls_info
 * @brief  LLS Data Structure used in
 * 		   - programming LLS
 *
 * @author Niladri Mukherjee
 */
struct be_lls_info {
	enum be_head_color byr_type;
	/*RGGB, GBRG, GRBG, BGGR*/
	enum be_ip_data_bit byr_bits;
	enum be_dma_data_bit dma_bit;
	/*Packed/Un-Packed*/
	enum be_pack_fmt byr_pak_fmt;
	enum be_addr_mode addr_mode;
	/*14, 12, 10, 8*/
	struct be_image_info lls_img_info;
	struct be_lls_img_addr img_addr;
	unsigned int component_size;
};


/**
 * @struct be_snr_morph
 * @brief  Morphology Data Structure used in
 * 		   - LLS and Amhdr
 *
 * @author Niladri Mukherjee
 */

struct be_snr_morph {
	/*RGGB, GBRG, GRBG, BGGR*/
	enum be_head_color byr_type;
	/*14, 12, 10, 8*/
	enum be_ip_data_bit byr_bits;
	enum be_dma_data_bit dma_bit;
	enum be_addr_mode addr_mode;
	unsigned int source_addr;
	unsigned int dst_addr;
	struct be_image_info morp_img_info;
};

#endif /*__USER_DD_BE_TYPE_H__*/

