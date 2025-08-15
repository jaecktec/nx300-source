/**
 * @file    ipcm_type.h
 * @brief   DRIMe4 ipcm interface device driver header file
 * @author  TaeWook Nam <tw.nam@samsung.com>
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

#ifndef __U_IPCM_TYPE_H__
#define __U_IPCM_TYPE_H__


#define IPCM_MAX_BUFFER	0x10

/*
 *
 * IPCM Enumeration define section
 *
 */


/**
 * @brief IPCM operation error define
 */
enum ipcm_op_error {
	IPCM_OP_OK = 0,			/**< No error */
	IPCM_OP_ERROR = -1,		/**< Unknown operation error */
	IPCM_OP_PARAM_ERROR = -2,	/**< Invalid input parameter */
	IPCM_OP_TIMEOUT_ERROR = -3,	/**< Interrupt Time-out */
};

/**
 * @brief IPCM DMA의 처리 가능한 data bit-width
 */
#if 0
enum ipcm_bit_format {
	IPCM_8BIT,	/**< 8 bit */
	IPCM_10BIT,	/**< 10 bit */
	IPCM_12BIT,	/**< 12 bit */
	IPCM_14BIT,	/**< 14 bit */
	IPCM_16BIT	/**< 16 bit */
};
#endif
/**
 * @brief PP로부터의 input data channel
 */
enum ipcm_input_ch {
	IPCM_IN_1CH = 0,/**< 1 channel input */
	IPCM_IN_2CH,	/**< 2 channel input */
	IPCM_IN_4CH = 3,/**< 4 channel input */
};

/**
 * @brief Input bayer data format(head color)
 */
enum ipcm_head_color {
	IPCM_RGGB = 0,
	IPCM_GRBG,
	IPCM_GBRG,
	IPCM_BGGR
};

/**
 * @brief IPCM output YCC data format
 */
enum ipcm_ycc_type {
	IPCM_YCC420 = 0,
	IPCM_YCC422
};

/**
 * @brief IPCM output YCC scan type
 */
enum ipcm_scan_type {
	IPCM_INTERLACE,
	IPCM_PROGRESSIVE
};

/**
 * @brief IPCM output YCC chroma sub-sampling methods
 */
enum ipcm_ycc_subsample_type {
	IPCM_OUT_SS_OFF = 0,	/**< Do not sub-sample */
	IPCM_OUT_SS_LEFT = 2,	/**< Left Sub-sample pattern */
	IPCM_OUT_SS_CENTER	/**< Center Sub-sample pattern */
};

/**
 * @brief IPCM Main Resize's NLC encoding mode
 */
enum ipcm_nlc_rc {
	IPCM_NLC_LOSSY,		/**< Lossy encoding */
	IPCM_NLC_LOSSLESS	/**< Lossless encoding */
};

/**
 * @brief IPCM output switch
 */
enum ipcm_output_sw {
	IPCM_SW_OFF,		/**< OFF */
	IPCM_SW_ON,		/**< ON */
	IPCM_SW_PRESERVE	/**< Maintain pre-status */
};

/**
 * @brief IPCM Main-Resize input select
 */
enum ipcm_rsz_in_sel {
	IPCM_RSZ_INSEL_MAINOUT,	/**< Input from IPCM main */
	IPCM_RSZ_INSEL_RDMA	/**< Input from RDMA */
};

/**
 * @brief IPCM Sub-Resize input select
 */
enum ipcm_srsz_in_sel {
	IPCM_SRSZ_INSEL_MAINOUT,/**< Input from IPCM main(parallel) */
	IPCM_SRSZ_INSEL_RSZOUT,	/**< Input from IPCM rsz(serial) */
	IPCM_SRSZ_INSEL_RDMA	/**< Input from RDMA(parallel) */
};

/**
 * @brief IPCM Color Correction output select
 */
enum ipcm_gc_sel {
	IPCM_CC_OUT,	/**< Normal output */
	IPCM_GM_OUT	/**< Gamut Mapping output */
};

/**
 * @brief IPCM Main-Resize mode
 */
enum ipcm_rsz_mode {
	IPCM_RSZ_NORMAL = 0,	/**< Normal Resize mode */
	IPCM_RSZ_NEAREST	/**< Nearest Neighbor mode */
};

/**
 * @brief IPCM outpt enumeration
 */
enum ipcm_Output {
	IPCM_OUT_MAIN,
	IPCM_OUT_RSZ,
	IPCM_OUT_SRSZ
};


enum ipcm_int_sig {
	IPCM_INTR_BUSEND_WDMA0 = 0,		/**< WMDA0의 Bus End Interrupt(Main Out) */
	IPCM_INTR_INPUTEND_WDMA0 = 1,		/**< WDMA0의 Input End Interrupt */
	IPCM_INTR_ERROR_WDMA0 = 2,		/**< WDMA0의 Error interrupt */

	IPCM_INTR_BUSEND_WDMA1 = 3,		/**< WMDA1의 Bus End Interrupt(Main Resize Out) */
	IPCM_INTR_INPUTEND_WDMA1 = 4,		/**< WDMA1의 Input End Interrupt */
	IPCM_INTR_ERROR_WDMA1 = 5,		/**< WDMA1의 Error Interrupt */

	IPCM_INTR_BUSEND_WDMA2 = 6,		/**< WMDA2의 Bus End Interrupt(Sub Resize1 Out) */
	IPCM_INTR_INPUTEND_WDMA2 = 7,		/**< WDMA2의 Input End Interrupt */
	IPCM_INTR_ERROR_WDMA2 = 8,		/**< WDMA2의 Error Interrupt */

	IPCM_INTR_BUSEND_WDMA3 = 9,		/**< WMDA3의 Bus End Interrupt(Sub Resize2 Out) */
	IPCM_INTR_INPUTEND_WDMA3 = 10,		/**< WDMA3의 Input End Interrupt */
	IPCM_INTR_ERROR_WDMA3 = 11,		/**< WDMA3의 Error Interrupt */

	IPCM_INTR_VSYNCEND_RDMA0 = 12,		/**< RDMA0의 VSYNCEND Interrupt */
	IPCM_INTR_VSYNCEND_RDMA1 = 13,		/**< RDAM1의 VSYNCEND Interrupt */

	IPCM_INTR_NLCD_DONE = 16,		/**< NLC Decoder(Read DMA) Done Interrupt */
	IPCM_INTR_NLCD_ERROR = 17,		/**< NLC Decoder(Read DMA) Error Interrup */

	IPCM_INTR_NLCE_DONE = 18,		/**< NLC Encoder(Write DMA) Done Interrupt */
	IPCM_INTR_NLCE_ERROR = 19,		/**< NLC Encoder(Write DMA) Error Interrupt */

	IPCM_MAX_INTR_NUM
} ;


enum ipcm_dma_idx {
	IPCM_DMA_ID_R,			/**< Read DMA */
	IPCM_DMA_ID_W0,			/**< Write DMA for main output */
	IPCM_DMA_ID_W1,			/**< Write DMA for resize output */
	IPCM_DMA_ID_W2,			/**< Write DMA for sub-resize output */
	IPCM_DMA_ID_R1			/**< Resize NLC Dec */
};

/*
 *
 * IPCM Structure define section
 *
 */

/**
 * @struct ipcm_bayer_info
 * @brief IPCM bayer Image information
 */
struct ipcm_bayer_info {
	unsigned int width;	/**< Input Width */
	unsigned int height;	/**< Input Height */
#if 0
	unsigned int stride;	/**< Stride(delta address) */

	unsigned int base_addr_ch0;	/**< Start Address */
	unsigned int base_addr_ch1;	/**< use only for 4CH input */
	unsigned int startx;		/**< Start pixel offset */
	enum ipcm_bit_format BitPerPix;	/**< input bit per pixel */
#endif
	enum ipcm_input_ch input_ch;	/**< input channel from pp */
	enum ipcm_head_color head_color;	/**< head color */

	/*unsigned int bayer_otf_flag;*/	/**< removed! */
	unsigned int bayer_packed_flag;	/**< inpu bayer data pack flag */
};

/**
 * @struct ipcm_ycc_info
 * @brief IPCM YCC Image information
 */
struct ipcm_ycc_info {
	unsigned int width;	/**< Width */
	unsigned int height;	/**< Height */

	unsigned int stride_y;	/**< Y Stride */
	unsigned int stride_c;	/**< CbCr(Pack) Stride */

	enum ipcm_ycc_type ycc_type; /**< YCbCr Data Type(YCC420 or YCC422) */
	enum ipcm_ycc_subsample_type ss_mode; /**< Chroma sub-sample patter */
	enum ipcm_scan_type scan_type;	/**< Interlace or Progressive */

	unsigned int addr_y0;		/**< Y Even Address */
	unsigned int addr_y1;		/**< Y Odd Address */
	unsigned int addr_c0;		/**< CbCr Even Address */
	unsigned int addr_c1;		/**< CbCr Odd Address */

	unsigned int pix_offset_x;	/**< pixel offset on x-direction, must be even value */
	unsigned int pix_offset_y;	/**< pixel offset on y-direction, must be even value */

	unsigned int reverse_CbCr;	/**< CbCr packed output 순서 변경 */

	unsigned int NLC_sw;	/**< In/Out YCC's NLC sw (for Rsz In/Out only) */
	enum ipcm_nlc_rc NLC_rc;/**< In/Out YCC's NLC encoding rate */
};

/**
 * @struct ipcm_liveview_info
 * @brief Liveview에 필요한 IPCM 동작 정보
 */
struct ipcm_liveview_info {
	/* 1. param for in/out data */
	struct ipcm_bayer_info Src_Img_Bayer; /**< Source Image info */

	struct ipcm_ycc_info MainOut_Img; /**< Mainout Image info */
	struct ipcm_ycc_info RSZOut_Img; /**< Main Resize Image info */
	struct ipcm_ycc_info SRSZOut_Img;/**< Sub Resize1 Image info */

	enum ipcm_output_sw MainOut_SW; /**< Mainout process switch */
	enum ipcm_output_sw RSZ_SW; /**< Main Resize process switch (Down Scaling only) */
	enum ipcm_output_sw SRSZ_SW; /**< Sub Resize1 process switch (Down Scaling only) */

	enum ipcm_output_sw WDMA_MainOut_SW; /**< WDMA Mainout data output switch */
	enum ipcm_output_sw WDMA_RSZ_SW; /**< WDMA Main Resize data output switch */
	enum ipcm_output_sw WDMA_SRSZ_SW; /**< WDMA Sub Resize1 data output switch */

	enum ipcm_rsz_in_sel Rsz_In_Sel;  /**< Resize input selector */
	enum ipcm_srsz_in_sel Srsz_In_Sel;/**< Sub Resize input selector */

	/* 2. param for HD resize */
	unsigned int HDRSZ_x_on;	/**< HD RSZ x-on/off */
	unsigned int HDRSZ_y_on;	/**< HD RSZ y-on/off */
	unsigned int HDRSZ_Lpf_x_on;	/**< HD RSZ LPF x-on/off */
	unsigned int HDRSZ_Lpf_y_on;	/**< HD RSZ LPF y-on/off */
	unsigned int HDRSZ_Fir_x;	/**< HD RSZ FIR x-idx */
	unsigned int HDRSZ_Fir_y;	/**< HD RSZ FIR y-idx */

	unsigned int VRingless_off;	/**< Vertical Ringless mode off */

	unsigned int HDRSZ_Bypass;	/**< HD RSZ bypass(read only) */
	unsigned int HDRSZ_X4;		/**< HD RSZ X4 mode(read only) */

	/* 3. param for sub module sw */
	unsigned int PCSE_SW; /**< Primary Color Saturation Enhancement(PCSE) Top switch */
	unsigned int PCSE_GSHC_SW; /**< PCSE Global Saturation & Hue Control(GSHC) Sub Top switch */
	unsigned int PCSE_GHC_SP_SW; /**< PCSE GHC switch */
	unsigned int PCSE_GSC_SP_SW; /**< PCSE GSC switch */
	unsigned int PCSE_PSHC_SW; /**< PCSE Primary Color Saturation & Hue Control(PSHC) Sub Top switch */
	unsigned int PCSE_PHC_SP_SW; /**< PCSE PHC switch */
	unsigned int PCSE_PSC_SP_SW; /**< PCSE PSC switch */
	unsigned int PCSE_SE_SW; /**< PCSE Skin Enahancement(SE) Sub Top switch */

	unsigned int YCNR_SW;	/**< Y Chroma Noise Reduction(YCNR) switch */
	unsigned int Edge_NR_SW;/**< Edge NR switch */
	unsigned int YLUT_SW;	/**< Y Look Up Table switch */
	unsigned int MONO_SW;	/**< Monochrome switch */
	unsigned int NP_SW;	/**< Nega-Posi switch */
	unsigned int CNR_SW;	/**< CNR Booster switch */

	unsigned int CHM_LUT_SW;/**< Chroma Look Up Table switch */
	enum ipcm_gc_sel GC_Sel;/**< Color Correction output select */

	/* 4. misc parameter for RSZ, SRSZ */
	enum ipcm_rsz_mode RSZ_MODE;	/**< (Main)Resize Mode */
	unsigned int no_effect_rsz;	/**< no-effect on Rsz output */
	unsigned int no_effect_srsz;	/**< no-effect on SRsz output */
	unsigned int srsz_fir_x_autoset;	/**< set LPF parameter automatically with x scale step(refer rz_fir_th) */
	unsigned int srsz_fir_y_autoset;	/**< set LPF parameter automatically with y scale step(refer rz_fir_th) */
	unsigned int srsz_fir_x;	/**< set LPF parameter manually */
	unsigned int srsz_fir_y;	/**< set LPF parameter manually */
};

/**
 * @struct ipcm_ycc_combi_op_info
 * @brief YCC input에 의한 Resize에 필요한 IPCM 동작 정보
 */
struct ipcm_ycc_combi_op_info {
	/* 1. param for in/out data */
	struct ipcm_ycc_info Src_Img_Ycc; /**< Source Image info */

	/*struct ipcm_ycc_info MainOut_Img;*/ /**< Mainout Image info */
	struct ipcm_ycc_info RSZOut_Img; /**< Main Resize Image info */
	struct ipcm_ycc_info SRSZOut_Img;/**< Sub Resize1 Image info */

	/*enum ipcm_output_sw MainOut_SW;*/ /**< Mainout output switch */
	enum ipcm_output_sw RSZ_SW; /**< Main Resize output switch (Down Scaling only) */
	enum ipcm_output_sw SRSZ_SW; /**< Sub Resize1 output switch (Down Scaling only) */

	enum ipcm_output_sw WDMA_RSZ_SW; /**< WDMA Main Resize data output switch */
	enum ipcm_output_sw WDMA_SRSZ_SW; /**< WDMA Sub Resize1 data output switch */

	/*enum ipcm_rsz_in_sel Rsz_In_Sel;*/  /**< Resize input selector */
	enum ipcm_srsz_in_sel Srsz_In_Sel;/**< Sub Resize input selector */

	unsigned int Saturation_Correction_SW;	/**< Saturation Correction for YCC input */

	/* misc parameter for RSZ */
	enum ipcm_rsz_mode RSZ_MODE;	/**< (Main)Resize Mode */
	unsigned int srsz_fir_x_autoset;	/**< set LPF parameter automatically with x scale step(refer rz_fir_th) */
	unsigned int srsz_fir_y_autoset;	/**< set LPF parameter automatically with y scale step(refer rz_fir_th) */
	unsigned int srsz_fir_x;	/**< set LPF parameter manually */
	unsigned int srsz_fir_y;	/**< set LPF parameter manually */
};

/**
 * @struct ipcm_ycc_resize_info
 * @brief YCC to YCC 1frame resize에 필요한 IPCM 동작 정보
 */
struct ipcm_ycc_resize_info {
	/* 1. param for in/out data */
	struct ipcm_ycc_info Src_Img_Ycc; /**< Source Image info */

	struct ipcm_ycc_info MainOut_Img; /**< Mainout Image info */
	struct ipcm_ycc_info RSZOut_Img; /**< Main Resize Image info */
	struct ipcm_ycc_info SRSZOut_Img;/**< Sub Resize1 Image info */

	enum ipcm_output_sw MainOut_SW; /**< Mainout output switch */
	enum ipcm_output_sw RSZ_SW; /**< Main Resize output switch (Down Scaling only) */
	enum ipcm_output_sw SRSZ_SW; /**< Sub Resize1 output switch (Down Scaling only) */

	enum ipcm_output_sw WDMA_MainOut_SW; /**< WDMA Mainout data output switch */
	enum ipcm_output_sw WDMA_RSZ_SW; /**< WDMA Main Resize data output switch */
	enum ipcm_output_sw WDMA_SRSZ_SW; /**< WDMA Sub Resize1 data output switch */

	enum ipcm_rsz_in_sel Rsz_In_Sel;  /**< Resize input selector */
	enum ipcm_srsz_in_sel Srsz_In_Sel;/**< Sub Resize input selector */

	/* 2. param for sub module sw */
	unsigned int YCC2RGB_SW; /**< YCC to RGB module switch */

	unsigned int PCSE_SW; /**< Primary Color Saturation Enhancement(PCSE) Top switch */
	unsigned int PCSE_GSHC_SW; /**< PCSE Global Saturation & Hue Control(GSHC) Sub Top switch */
	unsigned int PCSE_GHC_SP_SW; /**< PCSE GHC switch */
	unsigned int PCSE_GSC_SP_SW; /**< PCSE GSC switch */
	unsigned int PCSE_PSHC_SW; /**< PCSE Primary Color Saturation & Hue Control(PSHC) Sub Top switch */
	unsigned int PCSE_PHC_SP_SW; /**< PCSE PHC switch */
	unsigned int PCSE_PSC_SP_SW; /**< PCSE PSC switch */
	unsigned int PCSE_SE_SW; /**< PCSE Skin Enahancement(SE) Sub Top switch */

	unsigned int Saturation_Correction_SW;	/**< Saturation Correction for YCC input */
	unsigned int YCNR_SW;	/**< Y Chroma Noise Reduction(YCNR) switch */
	unsigned int Edge_NR_SW;/**< Edge NR switch */
	unsigned int YLUT_SW;	/**< Y Look Up Table switch */
	unsigned int MONO_SW;	/**< Monochrome switch */
	unsigned int NP_SW;	/**< Nega-Posi switch */
	unsigned int CNR_SW;	/**< CNR Booster switch */

	unsigned int CHM_LUT_SW;/**< Chroma Look Up Table switch */
	enum ipcm_gc_sel GC_Sel;/**< Color Correction output select */

	/* 3. misc parameter for RSZ, SRSZ */
	enum ipcm_rsz_mode RSZ_MODE;	/**< (Main)Resize Mode */
	unsigned int no_effect_rsz;	/**< no-effect on Rsz output */
	unsigned int no_effect_srsz;	/**< no-effect on SRsz output */
	unsigned int srsz_fir_x_autoset;	/**< set LPF parameter automatically with x scale step(refer rz_fir_th) */
	unsigned int srsz_fir_y_autoset;	/**< set LPF parameter automatically with y scale step(refer rz_fir_th) */
	unsigned int srsz_fir_x;	/**< set LPF parameter manually */
	unsigned int srsz_fir_y;	/**< set LPF parameter manually */
};

/**
 * @struct ipcm_sw_reset_info
 * @brief IPCM sw reset paramter 구조체
 */
struct ipcm_sw_reset_info {
	unsigned char syri_ipcm_sw;
	unsigned char rdma2_sw;
	unsigned char rdma1_sw;
	unsigned char rdma0_sw;

	unsigned char wdma3_sw;
	unsigned char wdma2_sw;
	unsigned char wdma1_sw;
	unsigned char wdma0_sw;

	unsigned char ipcm_dma_top_sw;

	unsigned char ipcm_rsz_sw;

	unsigned char ipcm_ci_sw;
	unsigned char ldcm_sw;
	unsigned char md_sw;
	unsigned char dma_start_gen_sw;
};

/**
 * @struct ipcm_ycc_addr_info
 * @brief ipcm 입/출력 address 변경을 위한 data structure
 */
struct ipcm_ycc_addr_info {
	enum ipcm_Output out_sel;
	enum ipcm_scan_type scan_type;

	unsigned int nlc_sw;

	unsigned int y0;
	unsigned int y1;
	unsigned int c0;
	unsigned int c1;

	unsigned int stride_y;
	unsigned int stride_c;
};

/**
 * @struct ipcm_nlc_addr_info
 * @brief ipcm resize의 nlc type 입/출력 address 변경을 위한 data structure
 */
struct ipcm_nlc_addr_info {
	unsigned int y0;
	unsigned int c0;
};

/*
 *
 * MD Enumeration define section
 *
 */

enum ipcm_md_int_sig {
	IPCM_MD_INTR_GMV_END,		/**< MD의 GMV End Interrupt */
	IPCM_MD_INTR_RMV_END,		/**< MD의 RMV End Interrupt */
	IPCM_MD_MAX_INTR_NUM
} ;

/**
 * @brief MD on/off sw
 */
enum ipcm_md_sw {
	IPCM_MD_SW_OFF = 0,
	IPCM_MD_SW_ON
};

/**
 * @brief MD input source select
 */
enum ipcm_md_in_sel {
	IPCM_MD_IN_LIVEVIEW = 0,	/**< Get ipcm core's output */
	IPCM_MD_IN_YCC			/**< Get RDMA0's read data */
};

/*
 *
 * MD Structure define section
 *
 */

/**
 * @struct ipcm_md_op_param
 * @brief IPCM motion detector의 동작 설정을 위한 구조체
 */
struct ipcm_md_op_param {
	enum ipcm_md_in_sel in_sel;
	enum ipcm_md_sw internal_osd_enable;

	unsigned int in_width;
	unsigned int in_height;

	unsigned int mc_width;
	unsigned int mc_height;
};

/**
 * @struct ipcm_md_info
 * @brief MD의 1frame 동작 결과를 저장하는 구조체
 */
struct ipcm_md_info {
	int md_gmv_x;
	int md_gmv_y;
	int md_gmv_x_min_sad;
	int md_gmv_y_min_sad;
	int md_gmv_x_max_sad;
	int md_gmv_y_max_sad;
	int md_rmv_min_pos;
	int md_rmv_min_sad;
	int md_rmv_max_pos;
	int md_rmv_max_sad;
	int md_theta;

	int md_h_margin_mc;
	int md_v_margin_mc;
	int md_h_margin_pp;
	int md_v_margin_pp;
	int md_h_crop_pp;
	int md_v_crop_pp;
	int md_gmc_x;
	int md_gmc_y;
};

/**
 * @struct ipcm_md_box_info
 * @brief MD osd box drawing에 필요한 box 정보
 */
struct ipcm_md_box_info {
	unsigned int box_start_x;
	unsigned int box_start_y;
	unsigned int box_size_x;
	unsigned int box_size_y;
};

/**
 * @struct ipcm_md_osd_draw_info
 * @brief DP, GPU등 외부 IP를 사용하여 MD OSD를 그릴 경우 필요한 정보
 */
struct ipcm_md_osd_draw_info {
	struct ipcm_md_box_info center_box;
	struct ipcm_md_box_info mc_margin_box;
	struct ipcm_md_box_info pp_margin_box;
};

/*
 *
 * LDCm Enumeration define section
 *
 */

/**
 * @enum	ep_intr_flags
 * @brief   EP Core Interrupt flag 종류
 */
enum ldcm_intr_flags {
	LDCM_LDC_TILE_FINISH = 0, /**< LDC Tile Finish */
	LDCM_LDC_OPERATION_FINISH = 1, /**< LDC Operation Finish */
	LDCM_LDC_ERROR = 2, /**< LDC Error */
	LDCM_HDR_TILE_FINISH = 3, /**< HDR Tile Finish */
	LDCM_HDR_OPERATION_FINISH = 4, /**< HDR Operation Finish */
	LDCM_HDR_ERROR = 5, /**< HDR Error */
	LDCM_NRm_TILE_FINISH = 6, /**< NRm Tile Finish */
	LDCM_NRm_OPERATION_FINISH = 7, /**< NRm Operation Finish */
	LDCM_NRm_ERROR = 8, /**< NRm Error */
	LDCM_MnF_TILE_FINISH = 9, /**< MnF Tile Finish */
	LDCM_MnF_OPERATION_FINISH = 10, /**< MnF Operation Finish */
	LDCM_MnF_ERROR = 11, /**< MnF Error */
	LDCM_FD_TILE_FINISH = 12, /**< FD Tile Finish */
	LDCM_FD_OPERATION_FINISH = 13, /**< FD Operation Finish */
	LDCM_FD_ERROR = 14, /**< FD Error */
	LDCM_BITBLT_OPERATION_FINISH = 15, /**< BITBLT Operation Finish */
	LDCM_BITBLT_ERROR = 16, /**< BITBLT Error */
	LDCM_LVR_VIDEO_Y_TILE_FINISH = 17, /**< LVR Video Y Tile Finish */
	LDCM_LVR_VIDEO_Y_OPERATION_FINISH = 18, /**< LVR Video Y Operation Finish */
	LDCM_LVR_VIDEO_ERROR = 19, /**< LVR Video Error */
	LDCM_LVR_GRP_OPERATION_FINISH = 20, /**< LVR Graphic Operation Finish */
	LDCM_LVR_GRP_ERROR = 21, /**< LVR Graphic Error */
	LDCM_OTF_TILE_FINISH = 22, /**< OTF Tile Finish */
	LDCM_OTF_OPERATION_FINISH = 23, /**< OTF Operation Finish */
	LDCM_TOP_ERROR = 24, /**< TOP Error */
	LDCM_MAX_INTR = 27	/**< EP Core Interrupt의 전체 개수 */
};

/**
 * @enum	ipcm_yc_type
 * @brief   YC 포맷 (Chroma subsampling) 종류
 */
enum ldcm_yc_type {
	LDCM_YC_INVAL = -1, /**< Invalid type */
	LDCM_YC420 = 0, /**< 420 Chroma subsampling */
	LDCM_YC422 = 1, /**< 422 Chroma subsampling */
};

/**
 * @enum	ipcm_yc_10bit_mode
 * @brief   YCC Bit Width 포맷 종류
 */
enum ldcm_yc_10bit_mode {
	LDCM_YCC_BIT_INVAL = 0,
	LDCM_YCC_8BIT = 1, /**< 8 bit */
	LDCM_YCC_10BIT = 2	/**< 10 bit */
};

/**
 * @enum	ipcm_scan_mode
 * @brief   영상 스캔 모드
 */
enum ldcm_scan_mode {
	LDCM_INTERLACE, /**< Interlace mode */
	LDCM_PROGRESSIVE	/**< Progressive mode */
};

/**
 * @enum	ldcm_incr_type
 * @brief   LDCm의 타일 동작모드 종류
 */
enum ldcm_incr_type {
	LDCM_MANUAL_INCREMENT = 0, /**< Manual Increment 모드 (타일단위 처리시 사용) */
	LDCM_AUTO_INCREMENT = 1	/**< Auto Increment 모드 (프레임단위 처리시 사용) */
};

/*
 *
 * LDCm Structure define section
 *
 */

/**
 * @struct	ldcm_scan_mode
 * @brief	YC (Chroma Pack) 이미지주소를 담기위한 구조체
 */
struct ldcm_image_addr {
	unsigned int addr_y0;
	unsigned int addr_y1;
	unsigned int addr_c0;
	unsigned int addr_c1;
	unsigned int stride;
};

/**
 * @struct	ldcm_user_parameter
 * @brief	LDCm의 User Parameter 레지스터를 셋팅하기 위한 구조체
 * 			주의: ldcm_curve_parameter, ldcm_user_parameter 둘중 하나만 사용
 */
struct ldcm_user_parameter {
	unsigned int k1;
	unsigned int k2;
	unsigned int sft_k1;
	unsigned int sft_k2;
};

/**
 * @struct	reg_ipcm_ldc_main_set
 * @brief	LDC의 Main Set 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ldcm_main_set {
	unsigned int reg_status_set;
	unsigned int ldc_dma_x_lsb_clip;
	unsigned int ldc_dma_x_offset;
	unsigned int ldc_lb_sel;
	unsigned int reg_ring_pixel;
};

/**
 * @struct	ldcm_bypass_config
 * @brief	LDC Bypass 설정을 위한 IOCTL 인터페이스에서 사용하는 구조체
 * @note	사용자는 아래의 구조체를 이용하여 IOCTL 인터페이스 (ipcm_IOCTL_LDC_BYPASS_SETUP)로 LDC를 Bypass 설정할 수 있음.
 * 			주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ldcm_bypass_config {
	int width;
	int height;

	int tile_width;
	int tile_num;

	int ring_size;

	enum ldcm_yc_type yc_type;
	enum ldcm_yc_10bit_mode yc_bit_mode;

	/* DMA Setting */
	struct ldcm_image_addr src_addr;
	enum ldcm_scan_mode src_scan_type;

	struct ldcm_image_addr dst_addr;
	enum ldcm_scan_mode dst_scan_type;
};

/**
 * @struct	ldcm_config
 * @brief	LDC 설정을 위한 IOCTL 인터페이스에서 사용하는 구조체
 * @note	사용자는 아래의 구조체를 이용하여 IOCTL 인터페이스 (ipcm_IOCTL_LDC_SETUP)로 LDC를 설정할 수 있음.
 * 			주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ldcm_config {
	/* Image Info */
	unsigned int width;
	unsigned int height;
	unsigned int tile_num;
	unsigned int tile_width;
	enum ldcm_incr_type incr_type;
	enum ldcm_yc_type yc_type;
	enum ldcm_yc_10bit_mode yc_bit_mode;

	/* LDC Setting */
	unsigned int ring_size;
	unsigned int center_x;
	unsigned int center_y;
	unsigned int start_x;
	unsigned int start_y;
	struct reg_ldcm_main_set main_set;

	/**< LDC Parameter 직접 설정 */
	struct ldcm_user_parameter user_param;

	/* DMA Setting */
	struct ldcm_image_addr src_addr;
	enum ldcm_scan_mode src_scan_type;

	struct ldcm_image_addr dst_addr;
	enum ldcm_scan_mode dst_scan_type;
};

/**
 * @struct	ldcm_intr_wait_info
 * @brief	특정 Interrupt의 발생을 대기하는 IOCTL 인터페이스를 이용하기 위한 구조체
 * @note	intr 변수에 선언된 인터럽트가 발생할때 까지 기다림.
 * 			최대 timeout_ms에 설정된 시간 (millisecond 단위)만큼 기다리고 인터럽트가 발생하지 않는다면 timeout 발생.
 */
struct ldcm_intr_wait_info {
	int timeout_ms; /**< 타임아웃 시간 (millisecond 단위) */
	enum ldcm_intr_flags intr; /**< 인터럽트 종류 */
};

/**
 * @struct	ldcm_block_start_info
 * @brief	LDCm을 동작 시키고 특정 인터럽트가 발생시까지 대기하는 인터페이스에서 사용하는 구조체
 * @note	사용자는 IOCTL 인터페이스를 이용하여 core_wait_info 변수에 선언된 인터럽트가 발생할때 까지 기다림.
 */
struct ldcm_block_start_info {
	int tile_idx; /**< Manual Tile Mode 일 경우 현재 Start 하려는 타일의 번호 입력 (주의: Manual Tile Mode 일 경우, 필히 입력해야함, 0번 부터 시작) */
	int timeout_ms; /**< 타임아웃 시간 (millisecond 단위) */
};

struct ipcm_normal_rsz_info {
	unsigned int src_use_phy_addr;
	unsigned int main_out_use_phy_addr;
	unsigned int rsz_out_use_phy_addr;
	unsigned int srsz_out_use_phy_addr;
	struct ipcm_ycc_resize_info	resize_param;
};

struct ipcm_combi_rsz_info {
	unsigned int src_use_phy_addr;
	unsigned int rsz_out_use_phy_addr;
	unsigned int srsz_out_use_phy_addr;
	struct ipcm_ycc_combi_op_info combi_op_param;
};

struct ipcm_ctx_info {
	struct ipcm_liveview_info		*liveview_info;
	struct ipcm_normal_rsz_info		*normal_rsz_info;
	struct ipcm_combi_rsz_info		*combi_rsz_info;
	struct ipcm_liveview_info		*quickview_info;
};

#endif   /* __U_IPCM_TYPE_H__ */

