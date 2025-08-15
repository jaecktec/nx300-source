/**
 * @file ep_type.h
 * @brief DRIMe4 EP Structure & Enumeration Define
 * @author Wooram Son <wooram.son@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_EP_TYPE_H__
#define __U_EP_TYPE_H__

#define HDR_BLKSUM_SIZE		49	/**< HDR Block Sum Size */

#define MNF_TILE_SIZE	256					/**< MNF Tile Size: 256 */
#define MNF_TILE_SIZE_16_BIT	184	/**< MNF Tile Size: 184 */
#define MNF_TILE_SIZE_16_BIT_YCC	128	/**< MNF Tile Size: 128 */

/******************************************************************************/
/*                Enumeration                   							  */
/******************************************************************************/

/**
 * @enum	ep_path
 * @brief   EP Path의 종류
 * 			주의: ep_path와 ep_k_path (d4_ep_type.h)은 항상 일치해야함
 */
enum ep_path {
	EP_STATE_INVALID = -1, /**< Invalid path */
	EP_STATE_LDC_NRM_PATH = 0, /**< On-The-Fly path: LDC->NRm */
	EP_STATE_LDC_HDR_NRM_PATH = 1, /**< On-The-Fly path: LDC->HDR->NRm */
	EP_STATE_LDC_NRM_MNF_PATH = 2, /**< On-The-Fly path: LDC->NRm->MnF */
	EP_STATE_LDC_MNF_PATH = 3, /**< On-The-Fly path: LDC->MnF */
	EP_STATE_LDC_HDR_MNF_PATH = 4, /**< On-The-Fly path: LDC->MnF */
	EP_STATE_LDC_HDR_NRM_MNF_PATH = 5, /**< On-The-Fly path: LDC->HDR->NRm->MnF */
	EP_STATE_NRM_MNF_PATH = 6, /**< On-The-Fly path: NRm->MnF */
	EP_STATE_NRM_STANDALONE = 7, /**< Standalone path: NRm (Noise Reduction for movie) */
	EP_STATE_MNF_STANDALONE = 8, /**< Standalone path: MnF (Mixer & Filter) */
	EP_STATE_FD_STANDALONE = 9, /**< Standalone path: FD (Face Detection) */
	EP_STATE_BBLT_STANDALONE = 10, /**< Standalone path: BBLT (BitBLT) */
	EP_STATE_LVR_VIDEO_STANDALONE = 11, /**< Standalone path: LVR Video (Liveview Rotator) */
	EP_STATE_LVR_VIDEO_OTFSYNC = 12, /**< Standalone path: LVR Video with OTF */
	EP_STATE_LVR_GRP_STANDALONE = 13,	/**< Standalone path: LVR Graphic */
	EP_STATE_LVR_VIDEO_GRP_STANDALONE = 14,	/**< Standalone path: LVR Video and Graphic */
	EP_STATE_MAX = 15
};
/**
 * @enum	ep_intr_flags
 * @brief   EP Core Interrupt flag 종류
 * 			주의: ep_intr_flags와 ep_k_intr_flags (d4_ep_type.h)은 항상 일치해야함
 */
enum ep_intr_flags {
	EP_INTR_INVALID = -1,	/**< Invalid parameter */
	EP_LDC_TILE_FINISH = 0, /**< LDC Tile Finish */
	EP_LDC_OPERATION_FINISH = 1, /**< LDC Operation Finish */
	EP_LDC_ERROR = 2, /**< LDC Error */
	EP_HDR_TILE_FINISH = 3, /**< HDR Tile Finish */
	EP_HDR_OPERATION_FINISH = 4, /**< HDR Operation Finish */
	EP_HDR_ERROR = 5, /**< HDR Error */
	EP_NRm_TILE_FINISH = 6, /**< NRm Tile Finish */
	EP_NRm_OPERATION_FINISH = 7, /**< NRm Operation Finish */
	EP_NRm_ERROR = 8, /**< NRm Error */
	EP_MnF_TILE_FINISH = 9, /**< MnF Tile Finish */
	EP_MnF_OPERATION_FINISH = 10, /**< MnF Operation Finish */
	EP_MnF_ERROR = 11, /**< MnF Error */
	EP_FD_TILE_FINISH = 12, /**< FD Tile Finish */
	EP_FD_OPERATION_FINISH = 13, /**< FD Operation Finish */
	EP_FD_ERROR = 14, /**< FD Error */
	EP_BITBLT_OPERATION_FINISH = 15, /**< BITBLT Operation Finish */
	EP_BITBLT_ERROR = 16, /**< BITBLT Error */
	EP_LVR_VIDEO_Y_TILE_FINISH = 17, /**< LVR Video Y Tile Finish */
	EP_LVR_VIDEO_Y_OPERATION_FINISH = 18, /**< LVR Video Y Operation Finish */
	EP_LVR_VIDEO_ERROR = 19, /**< LVR Video Error */
	EP_LVR_GRP_OPERATION_FINISH = 20, /**< LVR Graphic Operation Finish */
	EP_LVR_GRP_ERROR = 21, /**< LVR Graphic Error */
	EP_OTF_TILE_FINISH = 22, /**< OTF Tile Finish */
	EP_OTF_OPERATION_FINISH = 23, /**< OTF Operation Finish */
	EP_TOP_ERROR = 24, /**< TOP Error */
	EP_LVR_VIDEO_C_TILE_FINISH = 25, /**< LVR Video C Tile Finish */
	EP_LVR_VIDEO_C_OPERATION_FINISH = 26, /**< LVR Video C Operation Finish */
	EP_MAX_INTR = 27	/**< EP Core Interrupt의 전체 개수 */
};

/**
 * @enum	ep_dma_intr_flags
 * @brief   EP DMA Interrupt flag 종류
 * 			주의: ep_dma_intr_flags와 ep_k_dma_intr_flags (d4_ep_type.h)은 항상 일치해야함
 */
enum ep_dma_intr_flags {
	EP_DMA_INTR_INVALID = -1,	/**< Invalid parameter */
	EP_WDMA0_INPUT_END_NRm = 0, /**< WDMA 0 Channel (NRm) Input End */
	EP_WDMA0_BUS_END_NRm = 1, /**< WDMA 0 Channel (NRm) Bus End */
	EP_WDMA0_ERROR_NRm = 2, /**< WDMA 0 Channel (NRm) Error */
	EP_WDMA1_INPUT_END_MnF = 4, /**< WDMA 1 Channel (MnF) Input End */
	EP_WDMA1_BUS_END_MnF = 5, /**< WDMA 1 Channel (MnF) Bus End */
	EP_WDMA1_ERROR_MnF = 6, /**< WDMA 1 Channel (MnF) Error */
	EP_WDMA2_INPUT_END_BBLT = 8, /**< WDMA 2 Channel (BBLT) Input End */
	EP_WDMA2_BUS_END_BBLT = 9, /**< WDMA 2 Channel (BBLT) Bus End */
	EP_WDMA2_ERROR_BBLT = 10, /**< WDMA 2 Channel (BBLT) Error */
	EP_RDMA0_VSYNC_END_NRm = 12, /**< RDMA 0 (NRm) VSync End */
	EP_RDMA1_VSYNC_END_MnF1 = 13, /**< RDMA 1 (MnF1) VSync End */
	EP_RDMA2_VSYNC_END_MnF2 = 14, /**< RDMA 2 (MnF2) VSync End */
	EP_RDMA3_VSYNC_END_BBLT = 15, /**< RDMA 3 (MnF2) VSync End */
	EP_SM_SELF_DONE0 = 16, /**< Switching Matrix Self Done 0 */
	EP_SM_SELF_ERROR = 17, /**< Switching Matrix Self Error */
	EP_DMA_INTR_MAX = 18	/**< EP DMA Interrupt의 전체 개수 */
};

/**
 * @enum	ep_yc_type
 * @brief   YC 포맷 (Chroma subsampling) 종류
 */
enum ep_yc_type {
	EP_YC_INVAL = -1, /**< Invalid type */
	EP_YC420 = 0, /**< 420 Chroma subsampling */
	EP_YC422 = 1, /**< 422 Chroma subsampling */
	EP_YC444 = 2	/**< 444 Chroma subsampling */
};

/**
 * @enum	ep_yc_10bit_mode
 * @brief   YCC Bit Width 포맷 종류
 */
enum ep_yc_10bit_mode {
	EP_YCC_BIT_INVAL = -1,	/**< Invalid type */
	EP_YCC_8BIT = 0, /**< 8 bit */
	EP_YCC_10BIT = 1	/**< 10 bit */
};

/**
 * @enum	ep_ip_bypass
 * @brief   EP Sub-block의 Bypass 상태
 */
enum ep_ip_bypass {
	EP_IP_BYPASS_OFF = 0, /**< Bypass Off */
	EP_IP_BYPASS_ON = 1, /**< Bypass On */
	EP_IP_BYPASS_INVAL = 2	/**< Invalid type */
};

/**
 * @enum	ep_nlc_mode
 * @brief   NLC 모드
 */
enum ep_nlc_mode {
	EP_NLC_OFF, /**< NLC Off */
	EP_NLD, /**< NLC decoding mode */
	EP_NLE, /**< NLC encoding mode */
	EP_NLD_RINGPXL, /**< NLC decoding mode (NRm Only) */
	EP_NLE_RINGPXL,	/**< NLC encoding mode (NRm Only) */
	EP_NLD_NLE,	/**< NLC decoding, encoding mode */
	EP_NLD_NLE_RINGPXL	/**< NLC decoding, encoding mode (NRm Only) */
};

/**
 * @enum ep_onoff
 * @brief ON/OFF및 동작 설정을 위한 Enumeration
 *
 * @author Wooram Son
 */
enum ep_onoff {
	EP_OFF,		/**< 동작  중지 및 설정 OFF */
	EP_ON		/**< 동작  중지 및 설정 ON*/
};

/**
 * @enum	ep_scan_mode
 * @brief   영상 스캔 모드
 */
enum ep_scan_mode {
	INTERLACE, /**< Interlace mode */
	PROGRESSIVE	/**< Progressive mode */
};

/* EP TOP & Path Enumeration *******************************************************/

/**
 * @enum	ep_ip_swreset
 * @brief   SW Reset을 수행할 Sub-IP 선택
 */
enum ep_ip_swreset {
	SW_RESET_INVALID = 0x0, /**< Invalid parameter */
	SW_RESET_LDC = 0x1, /**< LDC Reset */
	SW_RESET_HDR = 0x2, /**< HDR Reset */
	SW_RESET_NRM = 0x4, /**< NRm Reset */
	SW_RESET_MNF = 0x8, /**< MnF Reset */
	SW_RESET_FD = 0x10, /**< FD Reset */
	SW_RESET_BBLT = 0x20, /**< BBLT Reset */
	SW_RESET_LVR = 0x40, /**< LVR Reset */
	SW_RESET_EPDMA = 0x80, /**< EP DMA Reset */
	SW_RESET_EPTOP = 0x100, /**< EP TOP Reset */
	SW_RESET_ALL = 0x200 /**< EP All Reset */
};

/**
 * @enum	ep_ip_swinit
 * @brief   SW Init을 수행할 Sub-IP 선택
 */
enum ep_ip_swinit {
	SW_INIT_INVALID = 0x0, /**< Invalid parameter */
	SW_INIT_LDC = 0x1, /**< LDC Init */
	SW_INIT_HDR = 0x2, /**< HDR Init */
	SW_INIT_NRM = 0x4, /**< NRm Init */
	SW_INIT_MNF = 0x8, /**< MnF Init */
	SW_INIT_FD = 0x10, /**< FD Init */
	SW_INIT_BBLT = 0x20, /**< BBLT Init */
	SW_INIT_LVR = 0x40, /**< LVR Init */
	SW_INIT_EPDMA = 0x80, /**< EP DMA Init */
	SW_INIT_EPTOP = 0x100, /**< EP TOP Init */
	SW_INIT_ALL = 0x200 /**< EP All Init */
};

/**
 * @enum	ep_path_reset
 * @brief   EP Path의 리셋여부
 */
enum ep_path_reset {
	EP_PATH_NOT_RESET,
	EP_PATH_RESET
};

/**
 * @enum	ep_path_start_type
 * @brief   EP Path의 Start 종류 (Tile 혹은 Frame)
 */
enum ep_path_start_type {
	EP_PATH_TILE_START,
	EP_PATH_FRAME_START
};

/**
 * @enum	ep_k_incr_type
 * @brief   EP Path의 타일 동작모드 종류
 */
enum ep_incr_type {
	EP_MANUAL_INCREMENT = 0, /**< Manual Increment 모드 (타일단위 처리시 사용) */
	EP_AUTO_INCREMENT = 1	/**< Auto Increment 모드 (프레임단위 처리시 사용) */
};

/**
 * @enum	ep_dma_module
 * @brief   EP DMA Module 종류
 */
enum ep_dma_module {
	EP_DMA_MODULE_INVALID = -1,
	EP_DMA_RDMA0_NRm = 0,
	EP_DMA_RDMA1_MnF = 1,
	EP_DMA_RDMA2_MnF = 2,
	EP_DMA_RDMA3_BBLT = 3,
	EP_DMA_WDMA0_NRm = 4,
	EP_DMA_WDMA1_MnF = 5,
	EP_DMA_WDMA2_BBLT = 6,
	EP_DMA_LDC_RDMA0 = 7,
	EP_DMA_LDC_RDMA1 = 8,
	EP_DMA_SM = 9,
	EP_DMA_MODULE_MAX = 10,
};

/**
 * @enum		ep_dma_addr_mode
 * @brief   EP DMA에서 사용할 Address의 종류
 */
enum ep_dma_addr_mode {
	USE_VIRTUAL_ADDR,
	USE_PHYSICAL_ADDR = 0x123,
};

/**
 * @enum	ep_dma_sm_device
 * @brief   EP DMA Switching Matrix의 Device 종류
 */
enum ep_dma_sm_device {
	EP_DMA_SM_DEV_INVALID = -1,
	EP_DMA_SM_W0_NRm_WDMA = 0,
	EP_DMA_SM_W1_MnF_WDMA = 1,
	EP_DMA_SM_W2_BBLT_NLC_ENC = 2,
	EP_DMA_SM_W3_NRM_NLC_ENC = 3,
	EP_DMA_SM_W4_FD_WDMA = 4,
	EP_DMA_SM_W5_LVR_WDMA0 = 5,
	EP_DMA_SM_W6_LVR_WDMA2 = 6,
	EP_DMA_SM_W7_LVR_WDMA3 = 7,
	EP_DMA_SM_R0_LDC_RDMA0 = 8,
	EP_DMA_SM_R1_LDC_RDMA1 = 9,
	EP_DMA_SM_R2_NRm_RDMA_NLC_DEC = 10,
	EP_DMA_SM_R3_MnF_RDMA0 = 11,
	EP_DMA_SM_R4_MnF_RDMA1 = 12,
	EP_DMA_SM_R5_BBLT_RDMA_NLC_DEC = 13,
	EP_DMA_SM_R6_FD_RDMA = 14,
	EP_DMA_SM_R7_LVR_RDMA = 15,
	EP_DMA_SM_DEV_MAX = 16,
};

/* EP LDC Enumeration *******************************************************/

/**
 * @enum	ep_ldc_curve_param_type
 * @brief   LDC의 Curve parameter을 기본값 혹은 사용자가 입력한 파라미터로 사용여부 설정
 */
enum ep_ldc_curve_param_type {
	EP_LDC_USE_USER_PARAM = 0,				/**< 사용자가 LDC Parameter 직접 입력*/
	EP_LDC_USE_USER_CURVE_PARAM = 1, 		/**< 사용자가 Curve Parameter 입력 */
	EP_LDC_USE_DEFAULT_CURVE_PARAM = 2,		/**< 기본 Curve Parameter 사용 */
};

/**
 * @enum	ep_recti_param_type
 * @brief   Rectification의 Parameter을 기본값 혹은 사용자가 입력한 파라미터로 사용여부 설정
 */
enum ep_recti_param_type {
	EP_RECTI_USE_USER_PARAM = 0, /**< 사용자 입력 값 사용 */
	EP_RECTI_USE_DEFAULT_PARAM,	/**< 기본 값 사용 */
};

/**
 * @enum	ep_ldc_ratio_type
 * @brief	LDC Ratio 타입 설정
 */
enum ep_ldc_ratio_type {
	LDC_RATIO_0 = -1, /**< LDC Ratio Type 0 */
	LDC_RATIO_3 = 0, /**< LDC Ratio Type 3 */
	LDC_RATIO_6, /**< LDC Ratio Type 6 */
	LDC_RATIO_9, /**< LDC Ratio Type 9 */
	LDC_RATIO_12, /**< LDC Ratio Type 12 */
	LDC_RATIO_15, /**< LDC Ratio Type 15 */
	LDC_RATIO_17, /**< LDC Ratio Type 17 */
	LDC_RATIO_18	/**< LDC Ratio Type 18 */
};

/* EP HDR Enumeration *******************************************************/

/**
 * @enum	ep_hdr_roi_on_off
 * @brief	HDR의 ROI 기능의 사용 설정 (ROI를 사용할 경우 ROI 설정위치에서 Radius 크기만큼 영역에만 HDR 적용)
 */
enum ep_hdr_roi_on_off {
	HDR_ROI_OFF = 0, /**< ROI Off */
	HDR_ROI_ON	/**< ROI On */
};

/**
 * @enum	ep_hdr_roi_enable
 * @brief	최대 4개의 ROI 사용여부 설정 (최대 4개의 ROI 좌표를 설정 가능하고, 4개 각각의 사용 여부를 설정)
 */
enum ep_hdr_roi_enable {
	HDR_ROI_DISABLE = 0, /**< 해당 ROI 좌표 사용 안함 */
	HDR_ROI_ENABLE	/**< 해당 ROI 좌표 사용 */
};

/* EP NRm Enumeration *******************************************************/

/**
 * @enum	ep_nrm_nlc_ratio
 * @brief	EP NRm의 NLC 동작을 위한 Ratio 설정
 */
enum ep_nrm_nlc_ratio {
	EP_NRM_NLE_RATIO_0 = 0, EP_NRM_NLE_RATIO_2 = 1, EP_NRM_NLE_RATIO_4 = 2,
};

/**
 * @enum	ep_nrm_first_frame
 * @brief	NRm 동작모드에서 첫 번째 프레임 여부 설정
 */
enum ep_nrm_first_frame {
	NRM_NOT_FIRST_FRAME = 0, /**< 첫 번째 프레임이 아님 */
	NRM_FIRST_FRAME = 1	/**< 첫 번째 프레임 */
};

/**
 * @enum	ep_nrm_mode_control
 * @brief	NRm의 동작모드 종류
 */
enum ep_nrm_mode_control {
	MODE_LOOP_BACK_TEST = 0x8, /**< Loop-back 테스트 모드 */
	MODE_2DNR_RDMA_IN_OTF_OUT = 0x7, /**< 2DNR 모드, 입력: RDMA, 출력: OTF */
	MODE_2DNR_RDMA_IN_WDMA_OUT = 0x6, /**< 2DNR 모드, 입력: RDMA, 출력: WDMA */
	MODE_2DNR_RDMA_IN_OTFnWDMA_OUT = 0x5, /**< 2DNR 모드, 입력: RDMA, 출력: WDMA + OTF */
	MODE_2DNR_OTF_IN_OTF_OUT = 0x4, /**< 2DNR 모드, 입력: OTF, 출력: OTF */
	MODE_2DNR_OTF_IN_WDMA_OUT = 0x3, /**< 2DNR 모드, 입력: OTF, 출력: WDMA */
	MODE_2DNR_OTF_IN_OTFnWDMA_OUT = 0x2, /**< 2DNR 모드, 입력: OTF, 출력: WDMA + OTF */
	MODE_3DNR_OTFnRDMA_IN_WDMA_OUT = 0x1, /**< 3DNR 모드, 입력: OTF + RDMA, 출력: WDMA */
	MODE_3DNR_OTFnRDMA_IN_OTFnWDMA_OUT = 0x0,	/**< 3DNR 모드, 입력: OTF + RDMA, 출력: WDMA + OTF */
};

/* EP MnF Enumeration *******************************************************/

/**
 * @enum	MnF_operation_mode
 * @brief Operation mode
 */
enum MnF_operation_mode {
	MNF_OPMODE_YCC_ALU1 = 0,
	MNF_OPMODE_BAYER_ALU1 = 1,
	MNF_OPMODE_YCC_ALU2 = 2,
	MNF_OPMODE_BAYER_ALU2 = 3,
	MNF_OPMODE_MASKING = 4,
	MNF_OPMODE_BAYER_MIXER = 5,
	MNF_OPMODE_RANDOM_NOISE_GEN = 6,
	MNF_OPMODE_MINIATURE = 7,
	MNF_OPMODE_YCC_MIXER = 8,
	MNF_OPMODE_RADIAL_BLUR = 9,
	MNF_OPMODE_COLOR_MODE = 10,
	MNF_OPMODE_HDR_REGION_MAP = 11,
	MNF_OPMODE_3D_SIGNAL_GEN = 12,
	MNF_OPMODE_DE = 13,
	MNF_OPMODE_BYPASS = 14,
	MNF_OPMODE_CONVOLUTION = 15,
	MNF_OPMODE_SUMUK = 16,
	MNF_OPMODE_ANIMATE = 18,
	MNF_OPMODE_HISTOGRAM,
	MNF_OPMODE_BAYER_SPLIT,
	MNF_OPMODE_CONVOLUTION_BAYER,
	MNF_OPMODE_YUV2RGB,
	MNF_OPMODE_BAYER_MIXER_SPLIT_OTF,
	MnF_OPMODE_Y_ONLY_CONVOLUTION
};

/**
 * @enum	MnF_3d_signal_mode
 * @brief 3D signal gen mode
 */
enum MnF_3d_signal_mode {
	MNF_3D_SIGNAL_GEN_MODE_VERTICAL = 0, MNF_3D_SIGNAL_GEN_MODE_HORIZONTAL = 1
};

/**
 * @enum	MnF_animate_mode
 * @brief animate mode
 */
enum MnF_animate_mode {
	MNF_ANIMATE_MODE_LANDSCAPE = 0, MNF_ANIMATE_MODE_OIL_PRINT_LANDSCAPE = 1
};

/**
 * @enum	MnF_input_plane
 * @brief input plane mode
 */
enum MnF_input_plane {
	MNF_PLANE_ONE = 0, MNF_PLANE_TWO = 1,
};

/**
 * @enum	MnF_input_data_source
 * @brief input data source
 */
enum MnF_input_data_source {
	MNF_INPUT_SOURCE_MEMORY = 0, MNF_INPUT_SOURCE_OTF = 1
};

/**
 * @enum	MnF_bit_format
 * @brief Bit format
 */
enum MnF_bit_format {
	MNF_BIT_FORMAT_8 = 0,
	MNF_BIT_FORMAT_10 = 1,
	MNF_BIT_FORMAT_12 = 2,
	MNF_BIT_FORMAT_14 = 3,
	MNF_BIT_FORMAT_16 = 4,
};

/**
 * @enum	MnF_de_mode
 * @brief DE mode
 */
enum MnF_de_mode {
	MNF_DE_MODE_MAIN = 0, MNF_DE_MODE_SUCHAE = 1,
};

/**
 * @enum	MnF_effect_alu_mode
 * @brief ALU mode
 */
enum MnF_effect_alu_mode {
	EFFECT_ALU_MODE_BYPASS = 0,
	EFFECT_ALU_MODE_CB_CR_EXCHANGE = 1,
	EFFECT_ALU_MODE_REMOVE_COLOR = 2,
	EFFECT_ALU_MODE_MULTIPLY_COLOR = 4,
	EFFECT_ALU_MODE_ADD_COLOR = 8,
	EFFECT_ALU_MODE_SHADING = 16,
};

/**
 * @enum	MnF_blur_mode
 * @brief Blur mode
 */
enum MnF_blur_mode {
	MNF_BLUR_MODE_MINIATURE = 2, MNF_BLUR_MODE_BOKE = 8
};

/**
 * @enum	MnF_randon_noise_mode
 * @brief Random noise mode
 */
enum MnF_randon_noise_mode {
	MNF_RANDOM_NOISE_GAUSIAN = 0, MNF_RANDOM_NOISE_IMPULSE = 1
};

/**
 * @enum	MnF_ycc_format
 * @brief YCC format
 */
enum MnF_ycc_format {
	MNF_YCC_422 = 0, MNF_YCC_420 = 1
};

/**
 * @enum	MnF_acc_signal_mode
 * @brief acc signal mode
 */
enum MnF_acc_signal_mode {
	MNF_SIGNAL_MODE_BAYER_16_BIT = 1,
	MNF_SIGNAL_MODE_BAYER_14_BIT = 2,
	MNF_SIGNAL_MODE_BAYER_12_BIT = 3,
	MNF_SIGNAL_MODE_BAYER_10_BIT = 4,
	MNF_SIGNAL_MODE_BAYER_8_BIT = 5,
};

/**
 * @enum	MnF_convolution_filter_mode
 * @brief convolution filter mode
 */
enum MnF_convolution_filter_mode {
	MNF_Y_CONVOLUTION = 0,
	MNF_C_CONVOLUTION = 1,
};

/* EP FD Enumeration *******************************************************/

/**
 * @enum	FD_endian
 * @brief Endian mode
 */
enum FD_endian {
	FD_ENDIAN_LITTLE = 0, FD_ENDIAN_BIG = 1
};

/**
 * @enum	FD_frame_number
 * @brief Frame number
 */
enum FD_frame_number {
	FD_FRAME_ONE = 1, FD_FRAME_TWO = 2, FD_FRAME_THREE = 3, FD_FRAME_FOUR = 4
};

/**
 * @enum	FD_scan_mode
 * @brief Scan mode
 */
enum FD_scan_mode {
	FD_SCAN_MODE_PROGRESSIVE = 0, FD_SCAN_MODE_INTERLACE = 1,
};

/* EP BBLT Enumeration *******************************************************/

/**
 * @enum	BBLT_image_flip
 * @brief Flip mode
 */
enum BBLT_image_flip {
	BBLT_FLIP_OFF = 0,
	BBLT_FLIP_HORIZONTAL,
	BBLT_FLIP_VERTICAL,
	BBLT_FLIP_HORIZONTAL_AND_VERTICAL
};

/**
 * @enum	BBLT_image_format
 * @brief Image format
 */
enum BBLT_image_format {
	BBLT_ARGB = 0,
	BBLT_YCC_422_8 = 1,
	BBLT_YCC_422_12 = 2,
	BBLT_YCC_420 = 3,
};

/**
 * @enum	BBLT_RGB_order
 * @brief RGB order
 */
enum BBLT_RGB_order {
	BBLT_RGB_ORDER_ARGB = 0,
	BBLT_RGB_ORDER_ABGRB = 1,
};

/**
 * @enum	Operation_mode
 * @brief Operation mode
 */
enum Operation_mode {
	BBLT_BLOCK_COPY = 1,
	BBLT_FILL = 2,
	BBLT_YCbCr2RGB = 4,
	BBLT_RGB2YCbCr = 8,
	BBLT_ARGB_SCALER = 16
};

/**
 * @enum	BBLT_NLE_ratio
 * @brief NLE ratio
 */
enum BBLT_NLE_ratio {
	BBLT_NLE_RATIO_0 = 0, BBLT_NLE_RATIO_2 = 1, BBLT_NLE_RATIO_4 = 2,
};

/**
 * @enum	BBLT_fill_enable
 * @brief fill enable
 */
enum BBLT_fill_enable {
	BBLT_FILL_DISABLE = 0,
	BBLT_FILL_ENABLE = 1
};

/* EP LVR Enumeration *******************************************************/

/**
 * @enum	LVR_flip
 * @brief Flip 동작 여부를 설정하는 enum
 */
enum LVR_flip {
	LVR_FLIP_OFF = 0, LVR_FLIP_ON = 1
};

/**
 * @enum	LVR_rotate
 * @brief Rotation 각도를 설정하는 enum
 */
enum LVR_rotate {
	LVR_ROTATE_DEGREE_0 = 0,
	LVR_ROTATE_DEGREE_90 = 1,
	LVR_ROTATE_DEGREE_180 = 2,
	LVR_ROTATE_DEGREE_270 = 3
};

/**
 * @enum	LVR_endian
 * @brief Endian type을 설정하는 enum
 */
enum LVR_endian {
	LVR_ENDIAN_LITTLE = 0, LVR_ENDIAN_BIG = 1
};

/**
 * @enum	LVR_ycc_mode
 * @brief YCbCr mode를 설정하는 enum
 */
enum LVR_ycc_mode {
	LVR_YCC_MODE_422 = 0, LVR_YCC_MODE_420 = 1
};

/**
 * @enum	LVR_graphic_data_sel
 * @brief graphic mode에서 data type을 선택하는 enum
 */
enum LVR_graphic_data_sel {
	LVR_aINDEX_MODE = 0, LVR_aRGB_MODE = 1
};

/* EP Common Structure *******************************************************/

/**
 * @struct	ep_image_addr
 * @brief	YC (Chroma Pack) 이미지주소를 담기위한 구조체
 */
struct ep_image_addr {
	unsigned int addr_y0; /**< Y0 영상 시작주소 */
	unsigned int addr_y1; /**< Y1 영상 시작주소 (Progressive 모드일 경우: Y0 주소 + Stride로 설정) */
	unsigned int addr_c0; /**< C0 영상 시작주소 */
	unsigned int addr_c1; /**< C1 영상 시작주소 (Progressive 모드일 경우: Y0 주소 + Stride로 설정) */
	unsigned int stride;  /**< 영상의 Stride 값 */
};

/**
 * @struct	ep_intr_wait_info
 * @brief	특정 Interrupt의 발생을 대기하는 IOCTL 인터페이스를 이용하기 위한 구조체
 * @note	사용자는 IOCTL 인터페이스를 이용하여 (EP_IOCTL_INTR_WAIT)
 * 			intr 변수에 선언된 인터럽트가 발생할때 까지 기다림.
 * 			최대 timeout_ms에 설정된 시간 (millisecond 단위)만큼 기다리고 인터럽트가 발생하지 않는다면 timeout 발생.
 */
struct ep_intr_wait_info {
	int timeout_ms; /**< 타임아웃 시간 (millisecond 단위) */
	enum ep_intr_flags intr; /**< 인터럽트 종류 */
};

/**
 * @struct	ep_dma_intr_wait_info
 * @brief	특정 EP DMA Interrupt의 발생을 대기하는 IOCTL 인터페이스를 이용하기 위한 구조체
 * @note	사용자는 IOCTL 인터페이스를 이용하여 (EP_IOCTL_DMA_INTR_WAIT)
 * 			intr 변수에 선언된 인터럽트가 발생할때 까지 기다림.
 * 			최대 timeout_ms에 설정된 시간 (millisecond 단위)만큼 기다리고 인터럽트가 발생하지 않는다면 timeout 발생.
 */
struct ep_dma_intr_wait_info {
	int timeout_ms; /**< 타임아웃 시간 (millisecond 단위) */
	enum ep_dma_intr_flags intr; /**< 인터럽트 종류 */
};


/* EP TOP & Path Structure *******************************************************/
/**
 * @struct	ep_path_ring_size_info
 * @brief	EP Path의 구성에 따라 계산된 Ring Pixel 정보를 담기 위한 구조체
 * @note	사용자는 IOCTL 인터페이스를 이용하여 (EP_IOCTL_PATH_GET_RINGSIZE)
 * 			현재 할당받은 Path path_id를 드라이버에게 넘겨주면,
 * 			드라이버에 의해 ldc_rsize, hdr_rsize, nrm_rsize가 계산됨
 * 			주의: ldc_rsize, hdr_rsize, nrm_rsize 변수는 사용자가 값 할당 금지
 */
struct ep_path_ring_size_info {
	int path_id; /**< 사용자가 할당받은 Path 의 ID */
	int ldc_rsize, hdr_rsize, nrm_rsize; /**< read only (드라이버에서 계산하는 변수, 사용자가 값 할당 금지) */
};


/**
 * @struct	ep_path_info
 * @brief	사용자가 EP Path를 할당받기 위한 IOCTL 인터페이스에서 사용하는 구조체
 * @note	사용자는 IOCTL 인터페이스를 이용하여 (EP_IOCTL_PATH_OPEN)
 * 			구조체에 선언한 형태의 EP Path를 할당받음.
 * 			주의: ring_size 변수를 제외한 모든 변수에 값을 할당해 줘야 함. (ring_size 변수는 값 할당 금지)
 */
struct ep_path_info {
	/* Path 종류 */
	enum ep_path path;	/**< Path 종류 */

	/* Top Control 특성 */
	enum ep_nlc_mode nlc_mode;	/**< BBLT, NRm 의 NLC 모드 */
	enum ep_incr_type incr_type;	/**< Tile의 Increment Mode 설정 (Frame 모드일 경우 Auto Increment) */
	int tile_num;	/**< Tile 개수 설정 */

	/* 영상 특성 */
	enum ep_yc_type yc_type;	/**< YC 영상 타입 설정 */
	enum ep_yc_10bit_mode yc_bit;	/**< YC 영상의 Bit 모드 설정 */

	/* IP Bypass 여부 */
	enum ep_ip_bypass ldc_bp;	/**< LDC의 Bypass 여부 */
	enum ep_ip_bypass nrm_bp;	/**< NRm의 Bypass 여부 */
	enum ep_ip_bypass mnf_bp;	/**< MnF의 Bypass 여부 */

	/* 개별 IP 특성 */
	enum MnF_operation_mode mnf_mode; /**< MnF 동작모드 설정 (MnF 블럭의 설정내용과 동일하게 입력), MnF 모드에 따라 다른 링 픽셀 정보를 구하기 위해 필요 */

	/* 링 픽셀 정보 (드라이버에 의해 계산) */
	struct ep_path_ring_size_info ring_size; /**< internal use only (드라이버에서 계산하는 변수, 사용자가 값 할당 금지) */
};

/**
 * @struct	ep_path_block_start_info
 * @brief	EP_IOCTL_PATH_FRAME_BLOCK_START, EP_IOCTL_PATH_TILE_BLOCK_START IOCTL 인터페이스를 이용하기 위한 구조체
 * @note	사용자는 IOCTL 인터페이스를 이용하여 (EP_IOCTL_PATH_FRAME_BLOCK_START, EP_IOCTL_PATH_TILE_BLOCK_START)
 * 			core_wait_info, dma_wait_info 변수에 선언된 인터럽트가 발생할때 까지 기다림.
 */
struct ep_path_block_start_info {
	int path_id; /**< 사용자가 할당받은 Path 의 ID */
	int tile_idx; /**< Manual Tile Mode 일 경우 현재 Start 하려는 타일의 번호 입력 (주의: Manual Tile Mode 일 경우, 필히 입력해야함, 0번 부터 시작) */
	struct ep_intr_wait_info core_wait_info; /**< 대기하려는 Core Interrupt와 Timeout 설정 */
	struct ep_dma_intr_wait_info dma_wait_info; /**< 대기하려는 DMA Interrupt와 Timeout 설정 */
};

/* EP DMA Structure *******************************************************/

/**
 * @struct	ep_dma_sm_set_thread_id
 * @brief	EP DMA SM의 Thread ID 설정을 위한 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_dma_sm_set_thread_id {
	enum ep_dma_sm_device device;
	unsigned int thread_id;
};

/**
 * @struct	ep_dma_sm_set_wait_time
 * @brief	EP DMA SM의 Wait Time 설정을 위한 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_dma_sm_set_wait_time {
	enum ep_dma_sm_device device;
	unsigned int wait_time;
};

/**
 * @struct	ep_dma_enable_dma_moa
 * @brief	EP DMA의 MoA 설정을 위한 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_dma_enable_dma_moa {
	enum ep_dma_module dma_module;
	unsigned int moa_length;
};


/**
 * @struct	ep_dma_rdma
 * @brief	EP RDMA 설정을 위한 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_dma_rdma {
	unsigned int en0;	/**< DE/DATA0을 사용할 지 여부 */
	unsigned int en1;	/**< DE/DATA1을 사용할 지 여부 */
	unsigned int bit_format0;	/**< Packed Format (0:8, 1:10, 2:12, 3:14, 4:16 Bit 5:20, 6:24, 7:28, 8:32 Bit) */
	unsigned int bit_format1;	/**< Packed Format (0:8, 1:10, 2:12, 3:14, 4:16 Bit 5:20, 6:24, 7:28, 8:32 Bit) */
	unsigned int vrepeat0;	/**< 1일 경우, 같은 DATA를 두 HSYNC 동안 반복하여 출력한다. 0일 경우에 비해 Data를 1/2 적게 읽게 됨 */
	unsigned int vrepeat1;	/**< 1일 경우, 같은 DATA를 두 HSYNC 동안 반복하여 출력한다. 0일 경우에 비해 Data를 1/2 적게 읽게 됨 */
	unsigned int hrepeat0;	/**< DATA0을 설정된 값만큼 반복하며, DATA0의 간격을 이 값만큼 벌여준다 */
	unsigned int hrepeat1;	/**< DATA1을 설정된 값만큼 반복하며, DATA0의 간격을 이 값만큼 벌여준다 */
	unsigned int width0;	/**< Data0의 Image Width. 0x24의 AUTO_WIDTH/STARTx가 1이면 이 값은 무시됨(외부 I/O값으로 변경) */
	unsigned int width1;	/**< Data1의 Image Width. 0x24의 AUTO_WIDTH/STARTx가 1이면 이 값은 무시됨(외부 I/O값으로 변경) */
	unsigned int height;	/**< Image의 Height. VREPEAT이 1인 Data Port는 Height/2만큼 읽게 됨 */
	unsigned int addr_even0;	/**< DATA0의 Even Field의 Base Address. 즉, 0번 Line의 시작 어드레스 / 하위 3BIT는 0이어야 함 */
	unsigned int addr_odd0;		/**< DATA0의 Odd Field의 Base Address. 즉, 1번 Line의 시작 어드레스 / 하위 3BIT는 0이어야 함 */
	unsigned int addr_delta0;	/**< 동일 Field 사이의 Address 차이 / 하위 3BIT는 0이어야 함 */
	unsigned int invmode0;	/**< 1이면 DELTAADDR0만큼 감소하면서 Data Read, 0이면 DELTAADDR0만큼 Address 증가하면서 Data Read */
	unsigned int addr_even1;	/**< DATA1의 Even Field의 Base Address. 즉, 0번 Line의 시작 어드레스 / 하위 3BIT는 0이어야 함 */
	unsigned int addr_odd1;	/**< DATA1의 Odd Field의 Base Address. 즉, 1번 Line의 시작 어드레스 / 하위 3BIT는 0이어야 함 */
	unsigned int addr_delta1;	/**< 동일 Field 사이의 Address 차이 / 하위 3BIT는 0이어야 함 */
	unsigned int invmode1;	/**< 1이면 DELTAADDR1만큼 감소하면서 Data Read, 0이면 DELTAADDR1만큼 Address 증가하면서 Data Read */
	unsigned int moa_len;	/**< MoA Length */
	unsigned int moa_en;	/**< Multiple Outstanding Address Control Enable */
	unsigned int auto_sdw;	/**< 1일 때, Start X / Width를 외부 I/O로 받음 (EP에 한정). 0이면 APB Register가 유효한 Setting이 됨 */
	unsigned int startx0;	/**< DE/DATA0의 현재 Tile의 시작 x 위치. 0x24의 AUTO_WIDTH/STARTx가 1이면 이 값은 무시됨(외부 값으로변경) */
	unsigned int startx1;	/**< DE/DATA1의 현재 Tile의 시작 x 위치. 0x24의 AUTO_WIDTH/STARTx가 1이면 이 값은 무시됨(외부 값으로변경) */
	unsigned int timer_threshold;	/**< Data burst 사이의 간격을 클럭 단위로 설정을 함. 클 수록 B/W발생량이 작아지는 대신 처리 속도가 늦어짐 */
	unsigned int t_delay;	/**< 이 값이 0보다 클 경우, H(V)START인가 후 일정 DELAY 후에 Bus Transaction이 시작됨. */
	unsigned int burstlen;	/**< AXI단위의 Burst Length (0~15). 15 사용을 권장. */
	unsigned int reverse1;
	unsigned int c_format; /**< DE1 Setting for YUV 420 */

	/* DMA에서 Virtual/Physical Address Mode 설정 */
	enum ep_dma_addr_mode addr_mode;
};

/**
 * @struct	ep_dma_wdma
 * @brief	EP WDMA 설정을 위한 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_dma_wdma {
	/* Image Format */
	unsigned int bit_format0;	/**< Packed Format (0:8, 1:10, 2:12, 3:14, 4:16 Bit 5:20, 6:24, 7:28, 8:32 Bit) */
	unsigned int bit_format1;	/**< Packed Format (0:8, 1:10, 2:12, 3:14, 4:16 Bit 5:20, 6:24, 7:28, 8:32 Bit) */
	unsigned int vrepeat;	/**< (VREPEAT + 1)만큼 입력된 HSYNC를 반복하여 DATA를 Write한다. */
	unsigned int flip;	/**< 이미지의 좌우를 바꾸어 저장한다. 이 때 실제 Tile의 시작 위치는 STARTx#에서 (FLIP_OFFSET# - STARTx#)로 대체 */

	/* Additional Feature */
	unsigned int reverse0;	/**< 1: DATA0[15:0] --> {DATA0[7:0], DATA0[15:8]} (Reverse Data byte order) */
	unsigned int reverse1;	/**< 1: DATA1[15:0] --> {DATA1[7:0], DATA1[15:8]} (Reverse Data byte order) */
	unsigned int masken;	/**< If 1, mask out input data. */
	unsigned int mask_timing;	/**< If 1, MASK EN is updated at Vblank */

	/* Address for DATA0 */
	unsigned int addr_even0;	/**< DATA0의 Even Field의 Base Address. 즉, 0번 Line의 시작 어드레스 /하위 3BIT는 0 */
	unsigned int addr_odd0;		/**< DATA0의 Odd Field의 Base Address. 즉, 1번 Line의 시작 어드레스 /하위 3BIT는 0 */
	unsigned int addr_delta0;	/**< 동일 Field 사이의 Address 차이 / 하위 3BIT는 0 */
	unsigned int invmode0;	/**< 1이면 DELTAADDR0만큼 감소하면서 Data Read, 0이면 DELTAADDR0만큼 Address 증가하면서 Data Read */

	/* Address for DATA1 */
	unsigned int addr_even1;	/**< DATA1의 Even Field의 Base Address. 즉, 0번 Line의 시작 어드레스 /하위 3BIT는 0 */
	unsigned int addr_odd1;	/**< DATA1의 Odd Field의 Base Address. 즉, 1번 Line의 시작 어드레스 /하위 3BIT는 0 */
	unsigned int addr_delta1;	/**< 동일 Field 사이의 Address 차이 / 하위 3BIT는 0 */
	unsigned int invmode1;	/**< 1이면 DELTAADDR1만큼 감소하면서 Data Read, 0이면 DELTAADDR1만큼 Address 증가하면서 Data Read */

	/* MOA & Auto Mode */
	unsigned int moa_len;	/**< MoA Length */
	unsigned int moa_en;	/**< Multiple Outstanding Address Control Enable */
	unsigned int auto_sdw;	/**< 1일 때, Start X / Width를 외부 I/O로 받음 (EP에 한정). 0이면 APB Register가 유효한 Setting이 됨 */

	/* FLIP OFFSET @ Flip Mode */
	unsigned int flip_offset0;	/**< DATA0의 Flip Offset. FLIP이 1일 때 활성화. 이미지를 좌우로 뒤집을 때, STARTx#는 기존 Setting그대로 사용 */
	unsigned int flip_offset1;	/**< DATA1의 Flip Offset. FLIP이 1일 때 활성화. 이미지를 좌우로 뒤집을 때, STARTx#는 기존 Setting그대로 사용 */

	/* STARTx */
	unsigned int startx0;	/**< DE/DATA0의 현재 Tile의 시작 x 위치. 0x24의 AUTO_WIDTH/STARTx가 1이면 이 값은 무시됨 */
	unsigned int startx1;	/**< DE/DATA1의 현재 Tile의 시작 x 위치. 0x24의 AUTO_WIDTH/STARTx가 1이면 이 값은 무시됨 */

	/**< TRANSACTION PREF. */
	unsigned int timer_threshold;	/**< Data burst 사이의 간격을 클럭 단위로 설정을 함. 클 수록 B/W발생량이 작아지는 대신 처리 속도가 늦어짐 */
	unsigned int t_delay;	/**< 이 값이 0보다 클 경우, H(V)START인가 후 일정 DELAY 후에 Bus Transaction이 시작됨. */

	/**< Burst length */
	unsigned int burstlen;	/**< AXI단위의 Burst Length (0~15). 15 사용을 권장. */

	/* DMA에서 Virtual/Physical Address Mode 설정 */
	enum ep_dma_addr_mode addr_mode;
};

/**
 * @struct	ep_dma_ldc_rdma
 * @brief	EP LDC RDMA 설정을 위한 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_dma_ldc_rdma {
	unsigned int en;	/**< [0] : Y(0번 Port)의 Enable, [1] : CbCr(1번 Port)의 Enable */

	unsigned int width0;
	unsigned int width1;

	unsigned int addr_even0;	/**< DATA1의 Even Field의 Base Address. 즉, 0번 Line의 시작 어드레스 */
	unsigned int addr_odd0;		/**< DATA1의 Odd Field의 Base Address. 즉, 1번 Line의 시작 어드레스 */
	unsigned int addr_delta0;	/**< 동일 Field 사이의 Address 차이 */

	unsigned int addr_even1;	/**< DATA1의 Even Field의 Base Address. 즉, 0번 Line의 시작 어드레스 */
	unsigned int addr_odd1;		/**< DATA1의 Odd Field의 Base Address. 즉, 1번 Line의 시작 어드레스 */
	unsigned int addr_delta1;	/**< 동일 Field 사이의 Address 차이 */

	unsigned int bitformat0;	/**< Packed Format (0:8, 1:10, 2:12, 3:14, 4:16 Bit 5:20, 6:24, 7:28, 8:32 Bit) */
	unsigned int bitformat1;	/**< Packed Format (0:8, 1:10, 2:12, 3:14, 4:16 Bit 5:20, 6:24, 7:28, 8:32 Bit) */
	unsigned int moa_len;	/**< MoA Length */
	unsigned int yuv_420;	/**< YUV 420일 때 사용. 짝수 번째 HSYNC에서만 DE1/DATA1이 출력. */

	unsigned int burstlen;	/**< AXI단위의 Burst Length (0~15). 15 사용을 권장. */

	/* DMA에서 Virtual/Physical Address Mode 설정 */
	enum ep_dma_addr_mode addr_mode;
};

/**
 * @struct	ep_nlc_nle_component
 * @brief	EP NLC Component Register 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_nlc_nle_component {
	unsigned int height;		/**< Image의 높이 */
	unsigned char ycc_420;		/**< YCC 420 */
	unsigned int num_tile_m_1;	/**< 처리할 Image의 타일(128 Pixel)의 개수 - 1 (TILE_WIDTH (or IMG_WIDTH) / 128 - 1) */
	unsigned int max_bufsize;	/**< 1 Tile 당 할당 될 Bitstream의 Buffer Size(단위 8Bytes). 권장값 : 28 */

	unsigned int start_addr;	/**< Bitstream을 저장할 Base Address */

	unsigned int addr_offset;	/**< Tile간 Bitstream의 저장 Address 차이 */

	unsigned int rate_ctrl0_rc_off_eb;	/**< Rate Control Off 일때 사용할 Default ErrorBound(=QP)값 */
	unsigned int rate_ctrl0_rc_off;		/**< 1이면 Rate Control Off (Loseless Mode), 0이면 Lossy Mode (2:1 or 4:1) */
	unsigned int rate_ctrl0_bufchk_th;	/**< Bitstream이 Buffer상에 BUFCHK_TH이상 쌓여야 Bus에 Write(단위 8Bytes). 권장값 8. */
	unsigned int rate_ctrl0_sblev_th;	/**< 1 Tile Line (128 pixel)시 Bitstream발생 Max값 (단위 8 Bytes). 권장값 20. */

	unsigned int rate_ctrl1_rc_freq_line;	/**< Rate Control 주기, 1회/(N+1)line으로 설정됨, 0면 모든 line, 1이면 2line마다 한번씩 */
	unsigned int rate_ctrl1_rc_strt_line;	/**< 전체 bit 발생량 체크를 시작하는 line 을 지정. 0이면 첫 line부터. 권장값 5 */
	unsigned int rate_ctrl1_byte_per_line;	/**< 1 TILE LINE별로 발생코자 하는 Bitstream 크기(단위 Byte), 2:1의 경우 64. */

	unsigned int rate_ctrl2_err_term2;	/**< Line별 bit 발생량의 오차 허용범위. nPercent * nBytePerLine / 100. 권장값 5% */
	unsigned int rate_ctrl2_err_term1;	/**< 누적 bit 발생량의 오차 허용범위. nPercent * nBytePerLine. 권장값 5% */
};

/**
 * @struct	ep_dma_nlc_nle
 * @brief	EP NLC NLE 설정을 위한 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_nlc_nle {
	struct ep_nlc_nle_component ar_y;	/**< Component 0 Registers (Y, AR) */
	struct ep_nlc_nle_component gb_c; 	/**< Component 1 Registers (C, GB) */

	/* MISC */
	unsigned char r0;	/**< Data Port0가 16 Bit Format일 때 사용 (ex. ARGB format. CbCr Packed) */
	unsigned char r1;	/**< Data Port0가 CbCr처럼 Interleave되어 들어올 때 사용(ex. CbCr / AR, GB Format) */
	unsigned char r2;	/**< Data Port1가 16 Bit Format일 때 사용 (ex. ARGB format, CbCr Packed) */
	unsigned char r3;	/**< Data Port1가 CbCr처럼 Interleave되어 들어올 때 사용(ex. CbCr / AR, GB Format) */
	unsigned char sr;		/**< Software Reset */
	unsigned char burstlen;	/**< 기본 BurstLen 사이즈 - 1 */
	unsigned char endian;	/**< 0 = LITTLE ENDIAN / 1 = BIGENDIAN */

	/* AUTO CTRL */
	unsigned char auto_mode;	/**< Auto mode */
	unsigned int offset0;	/**< Offset 0*/
	unsigned int offset1;	/**< Offset 1*/

	/* DMA에서 Virtual/Physical Address Mode 설정 */
	enum ep_dma_addr_mode addr_mode;
};

/**
 * @struct	ep_nlc_nld_component
 * @brief	EP NLC Component Register 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_nlc_nld_component {
	unsigned int height;		/**< Image의 높이 */
	unsigned int num_tile_m_1;	/**< 처리할 Image의 타일(128 Pixel)의 개수 - 1 (TILE_WIDTH (or IMG_WIDTH) / 128 - 1) */
	unsigned int max_bufsize;	/**< 1 Tile 당 할당 될 Bitstream의 Buffer Size(단위 8Bytes). 권장값 : 28 */

	unsigned char yuv420;	/**< Component 1 Registers (C, GB)에서만 사용, YUV420 / ISP NLC Only */

	unsigned int start_addr;	/**< Bitstream을 저장할 Base Address */

	unsigned int addr_offset;	/**< Tile간 Bitstream의 저장 Address 차이 */

	unsigned int bufchk_th;	/**< Bitstream이 Buffer상에 BUFCHK_TH이상 쌓여야 Bus에 Write(단위 8Bytes). 권장값 8. */
	unsigned int sblev_th;	/**< 1 Tile Line (128 pixel)시 Bitstream발생 Max값 (단위 8 Bytes). 권장값 20. */
};

/**
 * @struct	ep_dma_nlc_nld
 * @brief	EP NLC NLD 설정을 위한 구조체
 * @note 	주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_nlc_nld {
	struct ep_nlc_nld_component ar_y;	/**< Component 0 Registers (Y, AR), 주의: YUV420 구조체멤버변수 사용안함 */
	struct ep_nlc_nld_component gb_c; 	/**< Component 1 Registers (C, GB), 주의: YUV420 구조체멤버변수 사용함 */

	/* MISC */
	unsigned char r0;	/**< Data Port0가 16 Bit Format일 때 사용 (ex. ARGB format. CbCr Packed) */
	unsigned char r1;	/**< Data Port0가 CbCr처럼 Interleave되어 들어올 때 사용(ex. CbCr / AR, GB Format) */
	unsigned char r2;	/**< Data Port1가 16 Bit Format일 때 사용 (ex. ARGB format, CbCr Packed) */
	unsigned char r3;	/**< Data Port1가 CbCr처럼 Interleave되어 들어올 때 사용(ex. CbCr / AR, GB Format) */
	unsigned char sr;		/**< Software Reset */
	unsigned char burstlen;	/**< 기본 BurstLen 사이즈 - 1 */
	unsigned char endian;	/**< 0 = LITTLE ENDIAN / 1 = BIGENDIAN */
	unsigned int width0;	/**< 0번 Channel (Y/AR)의 Width. Pixel 단위의 Width */
	unsigned int width1;	/**< 1번 Channel (Y/AR)의 Width. Pixel단위의 Width. CbCr의 경우 8Bit/Pixel로 가정 */

	/* AUTO CTRL */
	unsigned char auto_mode;	/**< Auto mode */
	unsigned int offset0;	/**< Offset 0 */
	unsigned int offset1;	/**< Offset 1 */

	/* DMA에서 Virtual/Physical Address Mode 설정 */
	enum ep_dma_addr_mode addr_mode;
};

/* EP LDC Structure *******************************************************/

/**
 * @struct	reg_ep_ldc_main_set
 * @brief	LDC의 Main Set 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_main_set {
	unsigned int reg_status_set;
	unsigned int ldc_dma_x_lsb_clip;
	unsigned int ldc_dma_x_offset;
	unsigned int ldc_lb_sel;
	unsigned int reg_ring_pixel;
};

/**
 * @struct	reg_ep_ldc_run_op
 * @brief	LDC의 Run Op 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_run_op {
	unsigned int enable;	/**< Run Operation Enable */
	unsigned int value;		/**< Run Operation Value */
};

/**
 * @struct	reg_ep_ldc_min_max
 * @brief	LDC의 Min Max 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_min_max {
	unsigned int min;	/**< Min */
	unsigned int max;	/**< Max */
};

/**
 * @struct	reg_ep_ldc_vs_rect_on
 * @brief	LDC의 VS Rect On 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_vs_rect_on {
	unsigned int ldc_addr_en;		/**< LDC Enable */
	unsigned int trans_addr_en;		/**< VS (Translation) Enable */
	unsigned int rolling_addr_en;	/**< VS (Rolling Shutter) Enable */
	unsigned int rot_addr_en;		/**< VS (Rotation) Enable */
	unsigned int rect_addr_en;		/**< Rectification Enable */
};

/**
 * @struct	reg_ep_ldc_vs_rot_calc
 * @brief	LDC의 VS ROT CALC 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_vs_rot_calc {
	unsigned int cos_val;	/**< Cosine parameter */
	unsigned int sine_val;	/**< Sine parameter */
};

/**
 * @struct	ep_ldc_ratio_value
 * @brief	LDC의 Ratio Value 레지스터를 셋팅하기 위한 구조체
 */
struct ep_ldc_ratio_value {
	unsigned int ratio_3;
	unsigned int ratio_6;
	unsigned int ratio_9;
	unsigned int ratio_12;
	unsigned int ratio_15;
	unsigned int ratio_17;
	unsigned int ratio_18;
};

/**
 * @struct	ep_ldc_curve_parameter
 * @brief	LDC의 Curve Parameter 레지스터를 셋팅하기 위한 구조체
 * 			주의: ep_ldc_curve_parameter, ep_ldc_user_parameter 둘중 하나만 사용
 */
struct ep_ldc_curve_parameter {
	struct ep_ldc_ratio_value ratio;
	struct ep_ldc_ratio_value shift;
};

/**
 * @struct	ep_ldc_user_parameter
 * @brief	LDC의 User Parameter 레지스터를 셋팅하기 위한 구조체
 * 			주의: ep_ldc_curve_parameter, ep_ldc_user_parameter 둘중 하나만 사용
 */
struct ep_ldc_user_parameter {
	unsigned int k1;	/**< K1 Parameter */
	unsigned int k2;	/**< K2 Parameter */
	unsigned int sft_k1;	/**< Shift K1 Parameter */
	unsigned int sft_k2;	/**< Shift K2 Parameter */
};

/**
 * @struct	reg_ep_ldc_vs_rect_seq
 * @brief	LDC의 VS Rect Seq 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_vs_rect_seq {
	unsigned int ldc_addr_out;
	unsigned int trans_addr_out;
	unsigned int rolling_addr_out;
	unsigned int rot_addr_out;
	unsigned int vs_addr_out;
};

/**
 * @struct	reg_ep_ldc_vs_mv_set
 * @brief	LDC의 VS MV Set 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_vs_mv_set {
	unsigned int frame_offset;
	unsigned int blank_line;
};

/**
 * @struct	reg_ep_ldc_vs_vel_xy
 * @brief	LDC의 VS Vel XY 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_vs_vel_xy {
	unsigned int rolling_vel_x;
	unsigned int rolling_vel_y;
};

/**
 * @struct	reg_ep_ldc_vs_acc_xy
 * @brief	LDC의 VS Acc XY 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_vs_acc_xy {
	unsigned int rolling_acc_x;
	unsigned int rolling_acc_y;
};

/**
 * @struct	reg_ep_ldc_vs_roll_calc
 * @brief	LDC의 VS Roll Calc 레지스터를 셋팅하기 위한 구조체
 */
struct reg_ep_ldc_vs_roll_calc {
	unsigned int multi_set;
	unsigned int shift_set;
};

/**
 * @struct	ep_ldc_bypass_config
 * @brief	LDC Bypass 설정을 위한 IOCTL 인터페이스에서 사용하는 구조체
 * @note	사용자는 아래의 구조체를 이용하여 IOCTL 인터페이스 (EP_IOCTL_LDC_BYPASS_SETUP)로 LDC를 Bypass 설정할 수 있음.
 * 			주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_ldc_bypass_config {
	int path_id; /**< 할당받은 EP Path의 Path ID */
	int width;		/**< 입력영상의 Width */
	int height;		/**< 입력영상의 Height */

	int tile_width;	/**< Tile 크기 */
	int tile_num;	/**< 처리해야할 전체 Tile 개수 */

	int ring_size;	/**< LDC 링 사이즈 */

	enum ep_yc_type yc_type;	/**< YC 영상 타입 */
	enum ep_yc_10bit_mode yc_bit_mode;	/**< YC 영상의 Bit 모드 */
	enum ep_scan_mode scan_type;	/**< 입력영상의 스캔 타입 (Progressive, Interlaced) */
	struct ep_image_addr src_addr;	/**< 입력영상 주소 */

	/* DMA에서 Virtual/Physical Address Mode 설정 */
	enum ep_dma_addr_mode addr_mode;
};

/**
 * @struct	ep_ldc_config
 * @brief	LDC 설정을 위한 IOCTL 인터페이스에서 사용하는 구조체
 * @note	사용자는 아래의 구조체를 이용하여 IOCTL 인터페이스 (EP_IOCTL_LDC_SETUP)로 LDC를 설정할 수 있음.
 * 			주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_ldc_config {
	int path_id; /**< 할당받은 EP Path의 Path ID */
	unsigned int width; /**< 입력영상의 Width */
	unsigned int height; /**< 입력영상의 Height */
	unsigned int tile_num; /**< 처리해야할 전체 Tile 개수 */
	unsigned int tile_width; /**< Tile 크기 */
	enum ep_yc_type yc_type; /**< YC 영상 타입 */
	enum ep_yc_10bit_mode yc_bit_mode; /**< YC 영상의 Bit 모드 */

	struct reg_ep_ldc_main_set main_set;
	unsigned int addr_h;
	unsigned int hblank;
	unsigned int source_offset_address;
	struct reg_ep_ldc_run_op run_op;
	struct reg_ep_ldc_min_max min_max;
	struct reg_ep_ldc_vs_rect_on addr_enable;

	struct ep_image_addr src_addr; /**< 입력영상 주소 */
	enum ep_scan_mode scan_type; /**< 입력영상의 스캔 타입 (Progressive, Interlaced) */

	unsigned int center_x;	/**< Image Center X */
	unsigned int center_y;	/**< Image Center Y */
	unsigned int start_x;	/**< Image Start Position X */
	unsigned int start_y;	/**< Image Start Position Y */

	/* LDC Parameter 설정 변수 */
	enum ep_ldc_curve_param_type use_default_curve_param; /**< LDC 파라미터 입력방식 선택 */

	/* Curve Parameter를 이용한 LDC Parameter 설정 */
	enum ep_ldc_ratio_type ratio; /**< Curve 파라미터를 이용하여 LDC 파라미터를 입력할때 설정해야하는 변수*/
	struct ep_ldc_curve_parameter user_curve; /**< Curve 파라미터를 이용하여 LDC 파라미터를 입력할때 설정해야하는 변수*/

	/* LDC Parameter 직접 설정 */
	struct ep_ldc_user_parameter user_param; /**< 사용자가 직접 LDC 파라미터를 입력할때 설정해야하는 변수 */

	/* DMA에서 Virtual/Physical Address Mode 설정 */
	enum ep_dma_addr_mode addr_mode;
};

/**
 * @struct	ep_vs_config
 * @brief	VS (Video Stabilization) 설정을 위한 IOCTL 인터페이스에서 사용하는 구조체
 * @note	사용자는 아래의 구조체를 이용하여 IOCTL 인터페이스 (EP_IOCTL_VS_SETUP)로 VS를 설정할 수 있음.
 * 			주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_vs_config {
	int path_id; /**< 할당받은 EP Path의 Path ID */
	struct reg_ep_ldc_vs_rect_seq seq;

	unsigned int trans_x;
	unsigned int trans_y;

	struct reg_ep_ldc_vs_mv_set mv;
	unsigned int crop;
	struct reg_ep_ldc_vs_vel_xy rolling_vel;
	struct reg_ep_ldc_vs_acc_xy rolling_acc;

	struct reg_ep_ldc_vs_roll_calc rolling;
	unsigned int center_x;
	unsigned int center_y;
	struct reg_ep_ldc_vs_rot_calc rot;
};

/**
 * @struct	ep_recti_config
 * @brief	VS (Video Stabilization) 설정을 위해 IOCTL 인터페이스에서 사용하는 구조체
 * @note	사용자는 아래의 구조체를 이용하여 IOCTL 인터페이스 (EP_IOCTL_VS_SETUP)로 VS를 설정할 수 있음.
 * 			주의: 구조체 모든 내부변수에 값을 할당하여야 함.
 */
struct ep_recti_config {
	int path_id; /**< 할당받은 EP Path의 Path ID */
	int default_config_param_idx;
	enum ep_recti_param_type use_default_config;
	int coef[9];
	int min_x;
	int min_y;
	int offset;
};

/* EP HDR Structure *******************************************************/
/**
 * @struct	ep_minmaxi
 * @brief	EP HDR의 MIN_i, MAX_i 설정을 위한 구조체
 */
struct ep_minmaxi {
	unsigned int min_i;
	unsigned int max_i;
};

/**
 * @struct	ep_blksum
 * @brief	EP HDR의 Block Sum 값을 저장하는 구조체
 */
struct ep_blksum {
	unsigned int blk_sum[HDR_BLKSUM_SIZE];
};

/**
 * @struct	ep_hdr_roi_param
 * @brief	HDR의 ROI 파라미터를 설정하기 위한 구조체
 */
struct ep_hdr_roi_param {
	/* ROI Parameter */
	unsigned int roi_radian;
	unsigned int roi_param1_div_fac;
	unsigned int roi_param2_inv_div_fac;
	unsigned int roi_param3_min_amount;
	unsigned int roi_param3_max_amount;

	/* ROI #1 */
	enum ep_hdr_roi_enable roi0_en;
	unsigned int roi0_x;
	unsigned int roi0_y;

	/* ROI #2 */
	enum ep_hdr_roi_enable roi1_en;
	unsigned int roi1_x;
	unsigned int roi1_y;

	/* ROI #3 */
	enum ep_hdr_roi_enable roi2_en;
	unsigned int roi2_x;
	unsigned int roi2_y;

	/* ROI #4 */
	enum ep_hdr_roi_enable roi3_en;
	unsigned int roi3_x;
	unsigned int roi3_y;
};

/**
 * @struct	ep_hdr_phase0_result
 * @brief	HDR의 Phase0 수행 결과가 저장되는 구조체
 */
struct ep_hdr_phase0_result {
	int path_id; /**< 할당받은 EP Path의 Path ID */
	struct ep_minmaxi minmaxi;
	struct ep_blksum blksum;
};

/**
 * @struct	ep_hdr_core_param
 * @brief	HDR의 Core 파라미터 설정을 위한 IOCTL 인터페이스에서 사용하는 구조체
 * @note	IOCTL 인터페이스를 이용하여 HDR의 Phase0, Phase1 설정 가능
 * 			(EP_IOCTL_HDR_PHASE0_SETUP, EP_IOCTL_HDR_PHASE1_SETUP),
 * 			Movie mode 설정 가능 (EP_IOCTL_HDR_MOVIE_SETUP),
 * 			Bypass mode 설정 가능 (EP_IOCTL_HDR_BYPASS_SETUP)
 * 			주의: 구조체 모든 내부변수에 값을 할당하여야 함, frame_idx 변수는 HDR Movie Mode에서만 사용함
 */
struct ep_hdr_core_param {
	int path_id; /**< 할당받은 EP Path의 Path ID */
	enum ep_yc_10bit_mode bit_mode;
	unsigned int maxamount_init;
	unsigned int sigma;
	unsigned int drcontrol;
	unsigned int brightdiv_inv;
	unsigned int balance_param;
	unsigned int greyband;
	unsigned int greyband_inv;
	unsigned int max_balance;
	unsigned int greyband256_inv;
	unsigned int gwmean;
	unsigned int gwmean_inv;
	unsigned int c_corr;
	unsigned int c_base;
	unsigned int c_sat_cb;
	unsigned int c_sat_cr;
	unsigned int maxiq;
	unsigned int contrast3;
	unsigned int contrast2;
	unsigned int contrast1;
	unsigned int detail_param;
	unsigned int max_cont;
	unsigned int width;
	unsigned int height;
	enum ep_yc_type ycc_type;
	unsigned int twidth;
	unsigned int twidth_last;
	unsigned int ring_size;
	unsigned int tile_num;
	unsigned int tile_cnt;

	enum ep_hdr_roi_on_off roi_on;
	struct ep_hdr_roi_param roi_param;

	struct ep_hdr_phase0_result phase0_result; /**< 주의: Phase 1 수행시에만 필요한 변수 (Phase 0 결과 값) */
	unsigned int frame_idx; /**< 주의: HDR Movie mode에서만 설정필요 */
};

/* EP NRm Structure *******************************************************/

/**
 * @struct	ep_nrm_core_parameter_config
 * @brief	NRm의 Core 파라미터를 설정하기위한 구조체
 * @note	주의: 구조체 모든 내부변수에 값을 할당하여야 함
 */
struct ep_nrm_core_parameter_config {
	enum ep_nrm_mode_control nrm_mode;	/**< NRm 동작모드 설정 */
	unsigned int width;	/**< 입력영상의 Width */
	unsigned int height;	/**< 입력영상의 Height */
	unsigned int tile_width;	/**< Tile 크기 */
	unsigned int tile_num;	/**< 처리해야할 전체 Tile 개수 */

	unsigned int overlap_size;
	unsigned int hblank;
	unsigned int prev_ready_blank_len;
	unsigned int otfin_ready_blank_len;

	unsigned int param1_spa_num;
	unsigned int param1_tem_num;
	unsigned int param1_alpha;

	unsigned int param2_c_gradient;
	unsigned int param2_c_gradient_bit;
	unsigned int param2_c_constant;
	unsigned int param2_c_offset;

	unsigned int param3_y_sigma;
	unsigned int param3_sigma_coff;
};

/**
 * @struct	ep_nrm_bypass_config
 * @brief	NRm Bypass 설정을 위한 IOCTL 인터페이스에서 사용하는 구조체
 * @note	IOCTL 인터페이스를 이용하여 NRm Bypass 설정 가능 (EP_IOCTL_NRM_BYPASS_SETUP)
 * 			주의: 구조체 모든 내부변수에 값을 할당하여야 함
 */
struct ep_nrm_bypass_config {
	int path_id; /**< 할당받은 EP Path의 Path ID */
	int width;	/**< 입력영상의 Width */
	int height;	/**< 입력영상의 Height */

	int tile_width;	/**< Tile 크기 */
	int tile_num;	/**< 처리해야할 전체 Tile 개수 */

	enum ep_scan_mode scan_type;	/**< 출력영상의 스캔 타입 (Progressive, Interlaced) */
	struct ep_image_addr dst_addr;	/**< 출력영상 주소 */

	enum ep_dma_addr_mode wdma_addr_mode;
};

/**
 * @struct	ep_nrm_config
 * @brief	NRm의 설정을 위한 IOCTL 인터페이스에서 사용하는 구조체
 * @note	IOCTL 인터페이스를 이용하여 NRm 설정 가능 (EP_IOCTL_NRM_SETUP)
 * 			주의: 구조체 모든 내부변수에 값을 할당하여야 함
 */
struct ep_nrm_config {
	int path_id; /**< 할당받은 EP Path의 Path ID */
	enum ep_nrm_first_frame first_frame;	/**< NRm을 3DNR 모드로 동작할 시, first frame 여부 설정 */
	enum ep_yc_type yc_type;		/**< YC 영상 타입 */
	enum ep_scan_mode read_type;	/**< 입력영상의 스캔 타입 (Progressive, Interlaced) */
	enum ep_scan_mode write_type;	/**< 출력영상의 스캔 타입 (Progressive, Interlaced) */
	enum ep_nlc_mode nlc_mode;

	enum ep_dma_addr_mode wdma_addr_mode;
	enum ep_dma_addr_mode rdma_addr_mode;

	struct ep_image_addr in_rdma_img_addr;	/**< RDMA의 영상주소 */
	struct ep_image_addr out_wdma_img_addr;	/**< WDMA의 영상주소 */

	struct ep_nrm_core_parameter_config core_param;	/**< NRm 파라미터 */
};

/* EP FD Structure *******************************************************/

/**
 * @struct FD_parameter
 * @brief FD register setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct FD_parameter {
	unsigned char frame_number; /**< Frame number */
	unsigned char endian; /**< Endian  */
	unsigned char scan_mode; /**< Scan mode  */

	unsigned short read_stride; /**< Read stride  */
	unsigned short read_horizontal_size; /**< Read horizontal size  */
	unsigned short write_horizontal_size; /**< Write horizontal size  */
	unsigned short read_vertical_size; /**< Read vertical size  */
	unsigned short write_vertical_size; /**< Write vertical size  */

	unsigned int read_base_address_of_top; /**< Read base address of top filed  */
	unsigned int write_base_address_of_top; /**< Write base address of top filed  */

	enum ep_dma_addr_mode addr_mode;
};

/* EP BBLT Structure *******************************************************/

/**
 * @struct BBLT_image
 * @brief Input, output image에 대한 구조체
 * @author Kyunghoon Yoon
 */
struct BBLT_image {
	unsigned int start_address_even0; /**< DATA0 even start address */
	unsigned int start_address_even1; /**< DATA1 even start address */
	unsigned int start_address_odd0; /**< DATA0 odd start address */
	unsigned int start_address_odd1; /**< DATA1 odd start address */
	unsigned int delta_address0; /**< DATA0 delta address */
	unsigned int delta_address1; /**< DATA1 delta address */
	unsigned int start_x; /**< DE/DATA0의 현재 tile 시작 x 위치 */
	unsigned int height; /**< Height */
	unsigned int width; /**< Width */
	enum BBLT_image_flip flip; /**< Flip */
	enum BBLT_image_format format; /**< Image format */
	enum BBLT_RGB_order	rgb_order;	/**< Select RGB order */
};

/**
 * @struct BBLT_scaler_parameter
 * @brief Scaler parameter에 대한 구조체
 * @author Kyunghoon Yoon
 */
struct BBLT_scaler_parameter {
	unsigned int src_tile_h_size; /**< Source image tile H size */
	unsigned int dst_tile_h_size; /**< Destination image tile H size */
	unsigned int tile_number; /**< Tile number */
	unsigned int src_h_offset; /**< Source image H offset */
	unsigned int dst_h_offset; /**< Destination image H offset */
	unsigned int h_ratio; /**< Scaling H ratio */
	unsigned int v_ratio; /**< Scaling V ratio */
	unsigned int head_mask_size0; /** First tile head masking pixel size */
	unsigned int head_mask_size1; /** Middle tiles head masking pixel size */
	unsigned int head_mask_size2; /** Last tile head masking pixel size */
	unsigned int tail_mask_size0; /** First tile tail masking pixel size */
	unsigned int tail_mask_size1; /** Middle tiles tail masking pixel size */
	unsigned int tail_mask_size2; /** Last tile tail masking pixel size */
	enum BBLT_NLE_ratio nle_ratio; /**< Ratio */
};

/**
 * @struct BBLT_fill_parameter
 * @brief Fill parameter에 대한 구조체
 * @author Junhee Jeong
 */
struct BBLT_fill_parameter {
	unsigned int fill_color;
	enum BBLT_fill_enable fill_enable;
};

/**
 * @struct BBLT_parameter
 * @brief BBLT register setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct BBLT_parameter {
	struct BBLT_image input; /**< Input image */
	struct BBLT_image output; /**< Output image */
	struct BBLT_scaler_parameter scaler_parameter; /**< Scaler parameter */
	struct BBLT_fill_parameter fill_parameter; /**< Fill parameter */

	enum ep_dma_addr_mode rdma_addr_mode;
	enum ep_dma_addr_mode wdma_addr_mode;
};

/* EP MnF Structure *******************************************************/
/**
 * @struct MnF_animate
 * @brief MnF animate setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_animate {
	enum MnF_animate_mode animate_mode; /**< Mode */
	unsigned char color_effect; /**< Color effect enable */
	unsigned char face; /**< Face: 1, Landscape: 0 */
	unsigned char lut_on; /**< Lut enable */
	unsigned char filter_kind; /**< Strength of LPF */
	unsigned char filter_step1; /**< Strength of HPF */
	unsigned char filter_step2; /**< Strength of HPF */
	unsigned char filter_compen; /**< HPF controlling */
	unsigned char lut_th1; /**< LUT X1 */
	unsigned char lut_th2; /**< LUT Y1 */
	unsigned char lut_th3; /**< LUT X2 */
	unsigned char lut_th4; /**< LUT Y2 */
	unsigned char lut_value1; /**< LUT value 1 */
	unsigned char lut_value2; /**< LUT value 2 */
	unsigned char lut_offset1; /**< LUT offset 1 */
	unsigned char lut_offset2; /**< LUT offset 2 */
	unsigned char weight1; /**< Weight 1 */
	unsigned char weight2; /**< Weight 2 */
	unsigned char weight3; /**< Weight 3 */
	unsigned char compen_gain; /**< Gain */
};

/**
 * @struct MnF_bayer_filter
 * @brief MnF bayer filter setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_bayer_filter {
	unsigned short filter_r_00; /**< Filter coefficient for R channel */
	unsigned short filter_r_01; /**< Filter coefficient for R channel */
	unsigned short filter_r_02; /**< Filter coefficient for R channel */
	unsigned short filter_r_10; /**< Filter coefficient for R channel */
	unsigned short filter_r_11; /**< Filter coefficient for R channel */
	unsigned short filter_r_12; /**< Filter coefficient for R channel */
	unsigned short filter_r_20; /**< Filter coefficient for R channel */
	unsigned short filter_r_21; /**< Filter coefficient for R channel */
	unsigned short filter_r_22; /**< Filter coefficient for R channel */
	unsigned short filter_gr_00; /**< Filter coefficient for GR channel */
	unsigned short filter_gr_01; /**< Filter coefficient for GR channel */
	unsigned short filter_gr_02; /**< Filter coefficient for GR channel */
	unsigned short filter_gr_10; /**< Filter coefficient for GR channel */
	unsigned short filter_gr_11; /**< Filter coefficient for GR channel */
	unsigned short filter_gr_12; /**< Filter coefficient for GR channel */
	unsigned short filter_gr_20; /**< Filter coefficient for GR channel */
	unsigned short filter_gr_21; /**< Filter coefficient for GR channel */
	unsigned short filter_gr_22; /**< Filter coefficient for GR channel */
	unsigned short filter_gb_00; /**< Filter coefficient for GB channel */
	unsigned short filter_gb_01; /**< Filter coefficient for GB channel */
	unsigned short filter_gb_02; /**< Filter coefficient for GB channel */
	unsigned short filter_gb_10; /**< Filter coefficient for GB channel */
	unsigned short filter_gb_11; /**< Filter coefficient for GB channel */
	unsigned short filter_gb_12; /**< Filter coefficient for GB channel */
	unsigned short filter_gb_20; /**< Filter coefficient for GB channel */
	unsigned short filter_gb_21; /**< Filter coefficient for GB channel */
	unsigned short filter_gb_22; /**< Filter coefficient for GB channel */
	unsigned short filter_b_00; /**< Filter coefficient for B channel */
	unsigned short filter_b_01; /**< Filter coefficient for B channel */
	unsigned short filter_b_02; /**< Filter coefficient for B channel */
	unsigned short filter_b_10; /**< Filter coefficient for B channel */
	unsigned short filter_b_11; /**< Filter coefficient for B channel */
	unsigned short filter_b_12; /**< Filter coefficient for B channel */
	unsigned short filter_b_20; /**< Filter coefficient for B channel */
	unsigned short filter_b_21; /**< Filter coefficient for B channel */
	unsigned short filter_b_22; /**< Filter coefficient for B channel */

	unsigned short offset_r_00; /**< Filter offset for R channel */
	unsigned short offset_r_01; /**< Filter offset for R channel */
	unsigned short offset_r_02; /**< Filter offset for R channel */
	unsigned short offset_r_10; /**< Filter offset for R channel */
	unsigned short offset_r_11; /**< Filter offset for R channel */
	unsigned short offset_r_12; /**< Filter offset for R channel */
	unsigned short offset_r_20; /**< Filter offset for R channel */
	unsigned short offset_r_21; /**< Filter offset for R channel */
	unsigned short offset_r_22; /**< Filter offset for R channel */
	unsigned short offset_gr_00; /**< Filter offset for GR channel */
	unsigned short offset_gr_01; /**< Filter offset for GR channel */
	unsigned short offset_gr_02; /**< Filter offset for GR channel */
	unsigned short offset_gr_10; /**< Filter offset for GR channel */
	unsigned short offset_gr_11; /**< Filter offset for GR channel */
	unsigned short offset_gr_12; /**< Filter offset for GR channel */
	unsigned short offset_gr_20; /**< Filter offset for GR channel */
	unsigned short offset_gr_21; /**< Filter offset for GR channel */
	unsigned short offset_gr_22; /**< Filter offset for GR channel */
	unsigned short offset_gb_00; /**< Filter offset for GB channel */
	unsigned short offset_gb_01; /**< Filter offset for GB channel */
	unsigned short offset_gb_02; /**< Filter offset for GB channel */
	unsigned short offset_gb_10; /**< Filter offset for GB channel */
	unsigned short offset_gb_11; /**< Filter offset for GB channel */
	unsigned short offset_gb_12; /**< Filter offset for GB channel */
	unsigned short offset_gb_20; /**< Filter offset for GB channel */
	unsigned short offset_gb_21; /**< Filter offset for GB channel */
	unsigned short offset_gb_22; /**< Filter offset for GB channel */
	unsigned short offset_b_00; /**< Filter offset for B channel */
	unsigned short offset_b_01; /**< Filter offset for B channel */
	unsigned short offset_b_02; /**< Filter offset for B channel */
	unsigned short offset_b_10; /**< Filter offset for B channel */
	unsigned short offset_b_11; /**< Filter offset for B channel */
	unsigned short offset_b_12; /**< Filter offset for B channel */
	unsigned short offset_b_20; /**< Filter offset for B channel */
	unsigned short offset_b_21; /**< Filter offset for B channel */
	unsigned short offset_b_22; /**< Filter offset for B channel */

	unsigned char shift_r;	/**< Filter shift operation for R */
	unsigned char shift_gr;	/**< Filter shift operation for GR */
	unsigned char shift_gb;	/**< Filter shift operation for GB */
	unsigned char shift_b;	/**< Filter shift operation for B */
};

/**
 * @struct MnF_bayer_mixer
 * @brief MnF bayer mixer setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_bayer_mixer {
	int bnr_a_r_wg; /**< 1st channel weight for R */
	int bnr_a_gr_wg; /**< 1st channel weight for GR */
	int bnr_a_b_wg; /**< 1st channel weight for B */
	int bnr_a_gb_wg; /**< 1st channel weight for GB */
	int bnr_b_r_wg; /**< 2nd channel weight for R */
	int bnr_b_gr_wg; /**< 2nd channel weight for GR */
	int bnr_b_b_wg; /**< 2nd channel weight for B */
	int bnr_b_gb_wg; /**< 2nd channel weight for GB */
	int bnr_uth; /**< Upper threshold */
	int bnr_lth; /**< Lower threshold */
};

/**
 * @struct MnF_convolution
 * @brief MnF convolution setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_convolution {
	enum MnF_convolution_filter_mode convolution_filter_mode; /**< Filter mode */
	short filter_00; /**< Filter coeff for Y, C data */
	short filter_01; /**< Filter coeff for Y, C data */
	short filter_02; /**< Filter coeff for Y, C data */
	short filter_03; /**< Filter coeff for Y, C data */
	short filter_04; /**< Filter coeff for Y, C data */
	short filter_10; /**< Filter coeff for Y, C data */
	short filter_11; /**< Filter coeff for Y, C data */
	short filter_12; /**< Filter coeff for Y, C data */
	short filter_13; /**< Filter coeff for Y, C data */
	short filter_14; /**< Filter coeff for Y, C data */
	short filter_20; /**< Filter coeff for Y, C data */
	short filter_21; /**< Filter coeff for Y, C data */
	short filter_22; /**< Filter coeff for Y, C data */
	short filter_23; /**< Filter coeff for Y, C data */
	short filter_24; /**< Filter coeff for Y, C data */
	short filter_30; /**< Filter coeff for Y, C data */
	short filter_31; /**< Filter coeff for Y, C data */
	short filter_32; /**< Filter coeff for Y, C data */
	short filter_33; /**< Filter coeff for Y, C data */
	short filter_34; /**< Filter coeff for Y, C data */
	short filter_40; /**< Filter coeff for Y, C data */
	short filter_41; /**< Filter coeff for Y, C data */
	short filter_42; /**< Filter coeff for Y, C data */
	short filter_43; /**< Filter coeff for Y, C data */
	short filter_44; /**< Filter coeff for Y, C data */
	short offset_00; /**< Filter offset for Y,C data */
	short offset_01; /**< Filter offset for Y,C data */
	short offset_02; /**< Filter offset for Y,C data */
	short offset_03; /**< Filter offset for Y,C data */
	short offset_04; /**< Filter offset for Y,C data */
	short offset_10; /**< Filter offset for Y,C data */
	short offset_11; /**< Filter offset for Y,C data */
	short offset_12; /**< Filter offset for Y,C data */
	short offset_13; /**< Filter offset for Y,C data */
	short offset_14; /**< Filter offset for Y,C data */
	short offset_20; /**< Filter offset for Y,C data */
	short offset_21; /**< Filter offset for Y,C data */
	short offset_22; /**< Filter offset for Y,C data */
	short offset_23; /**< Filter offset for Y,C data */
	short offset_24; /**< Filter offset for Y,C data */
	short offset_30; /**< Filter offset for Y,C data */
	short offset_31; /**< Filter offset for Y,C data */
	short offset_32; /**< Filter offset for Y,C data */
	short offset_33; /**< Filter offset for Y,C data */
	short offset_34; /**< Filter offset for Y,C data */
	short offset_40; /**< Filter offset for Y,C data */
	short offset_41; /**< Filter offset for Y,C data */
	short offset_42; /**< Filter offset for Y,C data */
	short offset_43; /**< Filter offset for Y,C data */
	short offset_44; /**< Filter offset for Y,C data */
	unsigned char shift; /**< Filter div for Y, C data */
};

/**
 * @struct MnF_de
 * @brief MnF DE setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_de {
	enum MnF_de_mode de_mode; /**< Mode */
	unsigned char color_effect; /**< Color effect enable */
	unsigned char lte_x1; /**< X source coordinate */
	unsigned char lte_x2; /**< X target coordinate */
	unsigned char lte_y1; /**< Y source coordinate */
	unsigned char lte_y2; /**< Y target coordinate */
	unsigned char lte_a1; /**< Slope 1 */
	unsigned char lte_a2; /**< Slope 2 */
	unsigned char lte_a3; /**< Slope 3 */
	unsigned char fh_gain; /**< Crispen gain */
	unsigned char lut_clip; /**< Crispen value clipping */
	unsigned char boundary_gain1; /**< Boundary gain */
	unsigned char boundary_gain2; /**< Boundary gain */
	unsigned char boundary_gain3; /**< Boundary gain */
	unsigned char boundary_gain4; /**< Boundary gain */
	unsigned char boundary_gain5; /**< Boundary gain */
	unsigned char boundary_gain6; /**< Boundary gain */
	unsigned char boundary_gain7; /**< Boundary gain */
	unsigned char boundary_gain8; /**< Boundary gain */
	unsigned char dist_th1; /**< Boundary gain th */
	unsigned char dist_th2; /**< Boundary gain th */
	unsigned char dist_th3; /**< Boundary gain th */
	unsigned char dist_th4; /**< Boundary gain th */
	unsigned char dist_th5; /**< Boundary gain th */
	unsigned char dist_th6; /**< Boundary gain th */
	unsigned char dist_th7; /**< Boundary gain th */
	unsigned short dist_offset1; /**< Boundary gain offset */
	unsigned short dist_offset2; /**< Boundary gain offset */
	unsigned short dist_offset3; /**< Boundary gain offset */
	unsigned short dist_offset4; /**< Boundary gain offset */
	unsigned short dist_offset5; /**< Boundary gain offset */
	unsigned short dist_offset6; /**< Boundary gain offset */
	unsigned short dist_offset7; /**< Boundary gain offset */
	unsigned char max_val_clip; /**< Peaking th */
	unsigned char max_val_clip2; /**< Peaking th2 */
	unsigned char peaking_gain_h; /**< Peaking gain horizontal */
	unsigned char peaking_gain_v; /**< Peaking gain vertical */
	unsigned char core_low; /**< Coring th */
	unsigned char grad_high; /**< Coring th */
	unsigned char wthresm; /**< Internal setting */
	unsigned char wthresm2; /**< Internal setting */
	unsigned char lpf_th; /**< Low pass filtering th */
	unsigned char gain_offset; /**< Peaking gain offset */
	unsigned char de_en; /**< De total enable */
	unsigned char peaking_en; /**< Peaking enable */
	unsigned char crispen_en; /**< Crispen enable */
	unsigned char boundary_en; /**< Boundary enable */
};

/**
 * @struct MnF_effect
 * @brief MnF effect setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_effect {
	enum MnF_effect_alu_mode alu_mode; /**< ALU mode */
	unsigned char add_y; /**< Value for adding to Y */
	unsigned char add_cb; /**< Value for adding to CB */
	unsigned char add_cr; /**< Value for adding to CR */
	unsigned char sel_cb_u; /**< Selection for CB upper value */
	unsigned char sel_cb_l; /**< Selection for CB lower value */
	unsigned short shading_x; /**< Shading position X */
	unsigned short shading_y; /**< Shading position Y */
	unsigned char shading_rate; /**< Shading gain */
	unsigned char mul_y; /**< Value for multiplying to Y */
	unsigned char mul_cb; /**< Value for multiplying to CB */
	unsigned char mul_cr; /**< Value for multiplying to CR */
	unsigned char sel_cr_u; /**< Selection for CR upper value */
	unsigned char sel_cr_l; /**< Selection for CR lower value */
};

/**
 * @struct MnF_hdr_mix
 * @brief MnF HDR mix setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_hdr_mix {
	unsigned short upper_th; /**< Threshold */
	unsigned short lower_th; /**< Threshold */
	unsigned short rma0; /**< Gain */
	unsigned short rmb0; /**< Gain */
	unsigned short rma1; /**< Gain */
	unsigned short rmb1; /**< Gain */
	unsigned short rma2; /**< Gain */
	unsigned short rmb2; /**< Gain */
};

/**
 * @struct MnF_image
 * @brief Input, output image에 대한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_image {
	unsigned int start_address_even0; /**< DATA0 even start address */
	unsigned int start_address_even1; /**< DATA1 even start address */
	unsigned int start_address_odd0; /**< DATA0 odd start address */
	unsigned int start_address_odd1; /**< DATA1 odd start address */
	unsigned int delta_address0; /**< DATA0 delta address */
	unsigned int delta_address1; /**< DATA1 delta address */
	enum MnF_bit_format bit_format; /**< Packed format */
	unsigned int height; /**< Height */
	unsigned int width; /**< Width */
	enum MnF_ycc_format ycc_format; /**< YCC format */
};

/**
 * @struct MnF_masking
 * @brief MnF masking setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_masking {
	unsigned char lower_bound; /**< Masking threshold */
	unsigned char upper_bound; /**< Masking threshold */
};

/**
 * @struct MnF_miniature
 * @brief MnF miniature setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_miniature {
	enum MnF_blur_mode blur_mode; /**< Blur mode */
	unsigned char boke_num; /**< Miniature setting */
	unsigned short boke_rate; /**< Miniature gain */
	unsigned short boke_x; /**< Miniature center for width */
	unsigned short boke_y; /**< Miniature center for height */
	unsigned short boke_xw; /**< Miniature for width */
	unsigned short boke_yw; /**< Miniature for height */
};

/**
 * @struct MnF_radial_blur
 * @brief MnF radial blur setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_radial_blur {
	unsigned short pf_radial_xx; /**< Radial gain for X */
	unsigned short pf_radial_yy; /**< Radial gain for Y */
	unsigned short pf_filter_th; /**< Threshold for radial blur */
	unsigned short pf_radial_xy; /**< Radial gain for XY */
};

/**
 * @struct MnF_random_noise
 * @brief MnF random noise setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_random_noise {
	enum MnF_randon_noise_mode mode; /** Mode */
	unsigned short speed; /**< Random function parameter for noise spreading */
	unsigned short gain; /**< Noise gain */
	unsigned short noise_up; /** Noise threshold */
	unsigned short noise_down; /** Noise threshold */
};

/**
 * @struct MnF_sumuk
 * @brief MnF sumuk setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_sumuk {
	unsigned char es_th1; /**< Threshold 1 */
	unsigned char es_th2; /**< Threshold 2 */
	unsigned char es_th3; /**< Threshold 3 */
	unsigned char es_th4; /**< Threshold 4 */
	unsigned char es_gain1; /**< Gain 1 */
	unsigned char es_gain2; /**< Gain 2 */
	unsigned char es_gain3; /**< Gain 3 */
	unsigned char es_gain4; /**< Gain 4 */
};

/**
 * @struct MnF_ycc_mixer
 * @brief MnF YCC mixer setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_ycc_mixer {
	unsigned short bnr_a_ycc_wg; /**< First image weight for YCC blending */
	unsigned short bnr_b_ycc_wg; /**< Second image weight for YCC blending */
};

/**
 * @struct MnF_parameter
 * @brief MnF register setting을 위한 구조체
 * @author Kyunghoon Yoon
 */
struct MnF_parameter {
	enum MnF_acc_signal_mode acc_signal_mode;
	enum MnF_operation_mode operation_mode; /**< Operation mode */
	enum MnF_input_data_source input_data_source; /**< Input data source */
	enum MnF_input_plane input_plane; /**< Input plane */
	enum MnF_3d_signal_mode mode_of_3d_signal; /**< 3D signal gen mode */
	unsigned int tile_size; /**< Tile size */
	unsigned int overlap; /**< Overlap */
	unsigned char ce_en; /**< Color mode enable */
	struct MnF_image input1; /**< Input image 1 */
	struct MnF_image input2; /**< Input image 2 */
	struct MnF_image input3; /**< Input image 3 */
	struct MnF_image output; /**< Output image */
	struct MnF_animate animate; /**< Animate parameter */
	struct MnF_bayer_filter bayer_filter; /**< Bayer filter parameter */
	struct MnF_bayer_mixer bayer_mixer; /**< Bayer mixer parameter */
	struct MnF_convolution convolution; /**< Convolution parameter */
	struct MnF_de de; /**< DE parameter */
	struct MnF_effect effect; /**< Effect parameter */
	struct MnF_hdr_mix hdr_mix; /**< HDR mix parameter */
	struct MnF_masking masking; /**< Masking parameter */
	struct MnF_miniature miniature; /**< Miniature parameter */
	struct MnF_radial_blur radial_blur; /**< Radial blur parameter */
	struct MnF_random_noise random_noise; /**< Random noise parameter */
	struct MnF_sumuk sumuk; /**< Sumuk parameter */
	struct MnF_ycc_mixer ycc_mixer; /**< YCC mixer */

	enum ep_dma_addr_mode wdma_addr_mode;
	enum ep_dma_addr_mode rdma_addr_mode;
};

/* EP LVR Structure *******************************************************/

/**
 * @struct LVR_image
 * @brief Input, output image에 대한 구조체
 * @author Junhee Jeong
 */
struct LVR_image {
	unsigned int height; /**< Image height */
	unsigned int width; /**< Image width */
	unsigned int start_address_even0; /**< DATA0 even start address */
	unsigned int start_address_even1; /**< DATA1 even start address */
	unsigned int start_address_odd0; /**< DATA0 odd start address */
	unsigned int start_address_odd1; /**< DATA1 odd start address */
	unsigned int stride; /**< Image stride */
};

/**
 * @struct LVR_video_parameter
 * @brief LVR video register setting을 위한 구조체
 * @author Junhee Jeong
 */
struct LVR_video_parameter {
	enum LVR_endian endian; /**< Endian mode */
	enum LVR_flip flip; /**< Flip mode */
	struct LVR_image input; /**< Input image information */
	struct LVR_image output; /**< Output image information */
	enum LVR_rotate rotate; /**< Rotation degree */
	enum LVR_ycc_mode ycc_mode; /**< YCbCr mode */

	enum ep_dma_addr_mode wdma_addr_mode;
	enum ep_dma_addr_mode rdma_addr_mode;
};

/**
 * @struct LVR_graphic_parameter
 * @brief LVR graphic register setting을 위한 구조체
 * @author Junhee Jeong
 */
struct LVR_graphic_parameter {
	enum LVR_endian endian; /**< Endian mode */
	enum LVR_flip flip; /**< Flip mode */
	enum LVR_graphic_data_sel graphic_data_sel; /**< aIndex/aRGB select */
	struct LVR_image input; /**< Input image information */
	struct LVR_image output; /**< Output image information */
	enum LVR_rotate rotate; /**< Rotation degree */

	enum ep_dma_addr_mode wdma_addr_mode;
	enum ep_dma_addr_mode rdma_addr_mode;
};

#endif /* __U_EP_TYPE_H__ */
