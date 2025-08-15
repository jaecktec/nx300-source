/**
 * @file    ipcs_type.h
 * @brief   ipcs interface device driver header file
 *
 * @author	Dongjin Jung <djin81.jung@samsung.com>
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
 *
 */

#ifndef __U_IPCS_TYPE_H__
#define __U_IPCS_TYPE_H__

#define IPCS_PANORAMA_ENABLE

#ifdef IPCS_PANORAMA_ENABLE
#define IPCS_PANORAMA_HV_ENABLE
#ifdef IPCS_PANORAMA_HV_ENABLE
#define IPCS_STRIP 105
#else
#define IPCS_STRIP (16 * 4)
#endif
#define IPCS_V_STRIP 4
#else
#define IPCS_STRIP 16
#endif

/* Enumeration *******************************************************/

/**
 * @enum	ipcs_error_id
 * @brief   IPCS 각 device deriver 함수의 error checking return value
 */
enum ipcs_op_error_id {
	IPCS_OP_OK = 0,/**< return OK */

	IPCS_OP_NG = -1,/**< error */
	IPCS_OP_INVALID_PARAM = -2,/**< 잘못된 Parameter setting */

	IPCS_INTR_INIT_NG = -3,/**< Interrupt initialization error */
	IPCS_INTR_TIMEOUT = -4,/**< DMA 동작완료 interrupt 에 time out error 발생*/

	IPCS_RSZ_SIZE_NG = -5,/**< 지원되지 않는 resize size */

	IPCS_RESOURCE_NG = -6/**< 중첩된 내부 블럭 및 DMA 사용*/
};

/**
 * @enum	ipcs_on_off
 * @brief	IPCS Device Driver의 On/Off member
 */
enum ipcs_on_off {
	IPCS_OFF = 0,/**< Off */
	IPCS_ON/**< On */
};

/**
 * @enum	ipcs_interrupt
 * @brief	IPCS VDMA Interrupt select
 * @note	WDMA0, WDMA1, WDMA2, WDMA3 의 BusEnd interrupt 만 check 한다.
 */
enum ipcs_interrupt {
	IPCS_INTR_BUSEND_WDMA0 = 0,/**< WMDA0의 Bus End Interrupt(Main Out)*/
	IPCS_INTR_INPUTEND_WDMA0 = 1,/* w_INT_DMA[1] */
	IPCS_INTR_ERROR_WDMA0 = 2,/* w_INT_DMA[2] */

	IPCS_INTR_BUSEND_WDMA1 = 3,/**< WMDA1의 Bus End Interrupt(Main Resize Out)*/
	IPCS_INTR_INPUTEND_WDMA1 = 4,/* w_INT_DMA[4] */
	IPCS_INTR_ERROR_WDMA1 = 5,/* w_INT_DMA[5] */

	IPCS_INTR_BUSEND_WDMA2 = 6,/**< WMDA2의 Bus End Interrupt(Sub Resize1 Out)*/
	IPCS_INTR_INPUTEND_WDMA2 = 7,/* w_INT_DMA[7] */
	IPCS_INTR_ERROR_WDMA2 = 8,/* w_INT_DMA[8] */

	IPCS_INTR_BUSEND_WDMA3 = 9,/**< WMDA3의 Bus End Interrupt(Sub Resize2 Out)*/
	IPCS_INTR_INPUTEND_WDMA3 = 10,/* w_INT_DMA[10] */
	IPCS_INTR_ERROR_WDMA3 = 11,/* w_INT_DMA[11] */

	IPCS_INTR_VSYNCEND = 12,/* w_INT_DMA[12] */

	IPCS_SELF_TEST_DMA = 14,/* w_INT_DMA[14] */
	IPCS_DMA_TEST_SEQ = 15,/* w_INT_DMA[15] */

	IPCS_INTR_MAX = 16
};

/**
 * @enum	ipcs_rsz_path
 * @brief	IPCS Resize Path select member
 *
 * @note	Serial path가 화질이 좋다. <BR>
 * [1] Case: Bayer to YCC, YCC Correction to YCC <BR>
 * A-0: \image html IPCS_Dia_path1_a.jpg <BR>
 *    : MainRSZ는 SRSZ1, SRSZ2의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR><BR>
 * B-1: \image html IPCS_Dia_path1_b.jpg <BR>
 *    : MainRSZ는 SRSZ2, SRSZ1의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR><BR>
 * C-2: \image html IPCS_Dia_path1_c.jpg <BR>
 *    : MainRSZ는 SRSZ1, SRSZ2의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR><BR>
 * D-3: \image html IPCS_Dia_path1_d.jpg <BR>
 * E-4: \image html IPCS_Dia_path1_e.jpg <BR>
 *    : SRSZ1는 SRSZ2의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR><BR>
 * F-5: \image html IPCS_Dia_path1_f.jpg <BR>
 *    : SRSZ2는 SRSZ1의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR><BR><BR>
 * [2] Case: Resize <BR>
 * A-0: \image html IPCS_Dia_path2_a.jpg <BR>
 *    : MainRSZ는 SRSZ1, SRSZ2의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR><BR>
 * B-1: \image html IPCS_Dia_path2_b.jpg <BR>
 *    : MainRSZ는 SRSZ2, SRSZ1의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR><BR>
 * C-2: \image html IPCS_Dia_path2_c.jpg <BR>
 *    : MainRSZ는 SRSZ1, SRSZ2의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR><BR>
 * D-3: \image html IPCS_Dia_path2_d.jpg <BR>
 * E-4: \image html IPCS_Dia_path2_e.jpg <BR>
 *    : SRSZ1는 SRSZ2의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR><BR>
 * F-5: \image html IPCS_Dia_path2_f.jpg <BR>
 *    : SRSZ2는 SRSZ1의 Size보다 커야한다.(HSIZE, VSIZE 모두)<BR>
 */
enum ipcs_rsz_path {
	IPCS_RSZ_PATH_A,/**< [IPCS Out YCC Format]->MainRsz->SRsz1->SRsz2 */
	IPCS_RSZ_PATH_B,/**< [IPCS Out YCC Format]->MainRsz->SRsz2->SRsz1 */
	IPCS_RSZ_PATH_C,/**< [IPCS Out YCC Format]->MainRsz->SRsz1, [IPCS Out YCC Format]->MainRsz->SRsz2 */
	IPCS_RSZ_PATH_D,/**< [IPCS Out YCC Format]->MainRsz, [IPCS Out YCC Format]->SRsz1, [IPCS Out YCC Format]->SRsz2 */
	IPCS_RSZ_PATH_E,/**< [IPCS Out YCC Format]->MainRsz, [IPCS Out YCC Format]->SRsz1->SRsz2 */
	IPCS_RSZ_PATH_F/**< [IPCS Out YCC Format]->MainRsz, [IPCS Out YCC Format]->SRsz2->SRsz1 */
};

/**
 * @enum	ipcs_input_image_format
 * @brief	IPCS Input Image Format select member
 */
enum ipcs_input_image_format {
	IPCS_BAYER_IN,/**< IPCS Input Format is Bayer(RAW) */
	IPCS_YCC_IN,/**< IPCS Input Format is YCbCr */
	IPCS_RGB_IN,/**< IPCS Input Format is RGB(or YCbCr convert RGB) */
};

/**
 * @enum	ipcs_bit_pack_mode
 * @brief	IPCS Bayer Image Bit pack Format select member
 */
enum ipcs_bit_pack_mode {
	IPCS_BIT_UNPACK,/**< unpack */
	IPCS_BIT_PACK/**< pack */
};

/**
 * @enum	ipcs_bayer_input_bit_format
 * @brief	IPCS Bayer Image Bit pack Format select member
 */
enum ipcs_bayer_bit_format {
	IPCS_BAYER_8BIT,/**< 8Bit per 1 Pixel */
	IPCS_BAYER_10BIT,/**< 10Bit per 1 Pixel */
	IPCS_BAYER_12BIT,/**< 12Bit per 1 Pixel */
	IPCS_BAYER_14BIT,/**< 14Bit per 1 Pixel */
	IPCS_BAYER_16BIT/**< 16Bit per 1 Pixel */
};

/**
 * @enum	ipcs_ycc_bit_format
 * @brief	IPCS YCC Image Bit pack Format select member
 */
enum ipcs_ycc_bit_format {
	IPCS_YCC_8BIT,/**< 8Bit per 1 Pixel */
	IPCS_YCC_12BIT/**< 12Bit per 1 Pixel(실제 유효 Data는 10bit이다) */
};

/**
 * @enum	ipcs_rgb_bit_format
 * @brief	IPCS RGB Image Bit unpack Format select
 */
enum ipcs_rgb_bit_format {
	IPCS_RGB_12BIT/**< 12Bit per 1 Pixel */
};

/**
 * @enum	ipcs_head_color
 * @brief	IPCS Input Image Head color select member
 */
enum ipcs_head_color {
	IPCS_RGGB = 0,/**< Sensor Headcolor RGGB */
	IPCS_GRBG = 1,/**< Sensor Headcolor GRBG */
	IPCS_GBRG = 2,/**< Sensor Headcolor GBRG */
	IPCS_BGGR = 3/**< Sensor Headcolor BGGR */
};

/**
 * @enum	ipcs_output
 * @brief	IPCS Output Image select member
 */
enum ipcs_output {
	IPCS_MAIN_OUT = 0,/**< IPCS Core Main Output */
	IPCS_MAIN_RSZ,/**< IPCS Resize Main Output(Up/Down Scaling) */
	IPCS_SUB_RSZ1,/**< IPCS Resize Sub1 Output(Down Scaling) */
	IPCS_SUB_RSZ2/**< IPCS Resize Sub2 Output(Down Scaling) */
};

/**
 * @enum	ipcs_sub_sampling
 * @brief	IPCS Output Image Sub Sampling select member
 */
enum ipcs_sub_sampling {
	/*IPCS_SS_NO = 0,*//**< Not SubSampling */
	IPCS_SS_LEFT = 2,/**< Left SubSampling */
	IPCS_SS_CENTER = 3/**< Center SubSampling */
};

/**
 * @enum	ipcs_ycc_type
 * @brief	IPCS YCC Image type select member
 */
enum ipcs_ycc_type {
	IPCS_YCC420,/**< YCbCr 420 */
	IPCS_YCC422,/**< YCbCr 422 */
	IPCS_YCC444/**< YCbCr 444 */
};

/**
 * @enum	ipcs_scan_type
 * @brief	IPCS YCC Scan type select member
 */
enum ipcs_scan_type {
	IPCS_INTERLACE,/**< Interlace type */
	IPCS_PROGRESSIVE/**< Progressive type */
};

/**
 * @enum	ipcs_rsz_mode
 * @brief	IPCS Resize Mode select member
 */
enum ipcs_rsz_mode {
	IPCS_NORMAL = 0,/**< Normal Resize mode */
	IPCS_NEAREST/**< Nearest Resize mode */
};

/**
 * @enum	ipcs_deknee_bit
 * @brief	DeKnee Bit per pixel select member
 */
enum ipcs_deknee_bit {
	IPCS_DEKNEE_12BIT = 0,/**< DeKnee 12bit */
	IPCS_DEKNEE_10BIT = 1,/**< DeKnee 10bit */
	IPCS_DEKNEE_8BIT = 2,/**< DeKnee 8bit */
	IPCS_DEKNEE_14BIT = 3/**< DeKnee 14bit */
};

/**
 * @enum	ipcs_lc_on
 * @brief	IPCS Line Crawling Adjustment type select member
 */
enum ipcs_lc_on {
	IPCS_LC1,/**< Line 의존의 Line Crawling 보정 */
	IPCS_LC2/**< 색 의존의 Line Crawling 보정 */
};

/**
 * @enum	ipcs_edge_nr_on
 * @brief	IPCS Edge NR select member
 */
enum ipcs_edge_nr_on {
	IPCS_EDGE_NR_A,/**< A filter */
	IPCS_EDGE_NR_B/**< B filter */
};

/**
 * @enum	ipcs_tile_path
 * @brief	IPCS core의 분화된 세부 Block의 개별 tile setting을 위한 select member
 */
enum ipcs_tile_path {
	IPCS_ALLPATH_TILE,/**< IPCS core 전체 */

	IPCS_CI_TILE,/**< Color Interpolation block */
	IPCS_LPF_TILE,/**< Low Path Filter block */
	IPCS_MRSZ_TILE,/**< Main resize block */
	IPCS_SRSZ1_TILE,/**< Sub resize1 block */
	IPCS_SRSZ2_TILE/**< Sub resize2 block */
};

/**
 * @enum	ipcs_moire_sel
 * @brief	IPCS Moire Block 의 내부 select member
 */
enum ipcs_moire_sel {
	IPCS_MOIRETOP,/**< Moire Reduction Top */
	IPCS_MEDIAN,/**< Moire Median */
	IPCS_DIVIDE/**< Moire divide */
};

/**
 * @enum	ipcs_pcse_sel
 * @brief	IPCS PCSE(Primary Color Saturation Enhancement) Block 내부 select member
 */
enum ipcs_pcse_sel {
	IPCS_PCSE_TOP_SW,/**< PCSE Top */
	IPCS_GSHC_SW,/**< PCSE GSHC(General Saturation & Hue Control) - All Color's Saturation & Hue Control */
	IPCS_GHC_SP_SW,/**< PCSE GSHC Module, Skin Protection on Hue Control */
	IPCS_GSC_SP_SW,/**< PCSE GSHC Module, Skin Protection on Saturation Enhancement */
	IPCS_PSHC_SW,/**< PCSE PSHC(Primary Color Saturation & Hue Control) */
	IPCS_PHC_SP_SW,/**< PCSE PSHC Module, Skin Protection on Hue Control */
	IPCS_PSC_SP_SW,/**< PCSE PSHC Module, Skin Protection on Saturation Enhancement */
	IPCS_SE_SW/**< PCSE SE(Skin Color Enhancement) */
};

/**
 * @enum	ipcs_lpf_xy
 * @brief	IPCS Low Path Filter X/Y 축 select member
 */
enum ipcs_lpf_xy {
	IPCS_LPFX,/**< Low Path Filter X축 */
	IPCS_LPFY/**< Low Path Filter Y축 */
};

/**
 * @enum	ipcs_lpf_sel
 * @brief	IPCS Core쪽 2개의 Low Path Filter를 select member
 */
enum ipcs_lpf_sel {
	IPCS_NOLPF,/**< Not Used Low Path Filter */
	IPCS_LPF1,/**< Low Path Filter 1(LPF2보다 성능좋음) */
	IPCS_LPF2/**< Low Path Filter 2(Sub Sampling Patten과 같이 사용하여 1/16까지 Down Scaling 가능 */
};

/**
 * @enum	ipcs_converter
 * @brief	IPCS Chroma Space Converter 제어 인자
 */
enum ipcs_converter {
	IPCS_ConverterOff = 0,/**< OFF(1도 Off) */
	IPCS_YCC2YPP = 2,/**< YCbCr input -> YPbPr output */
	IPCS_YPP2YCC = 3/**< YPbPr input -> YCbCr output */
};

/**
 * @enum	ipcs_mirroring
 * @brief	IPCS Core의 Mirroring 제어 select member
 */
enum ipcs_mirroring {
	IPCS_MIRROR_MAINOUT = 0,/**< IPCS Core MainOut에 관련된 Block을 Mirroring */
	IPCS_MIRROR_INERPATH,/**< IPCS Core 내부 path selector에 관련된 Block을 Mirroring */
	IPCS_MIRROR_LPF,/**< IPCS Core LPF에 관련된 Block을 Mirroring */
	IPCS_MIRROR_MAINRSZ,/**< IPCS Core Main RSZ에 관련된 Block을 Mirroring */
	IPCS_MIRROR_SUBRSZ1,/**< IPCS Core Sub RSZ1에 관련된 Block을 Mirroring */
	IPCS_MIRROR_SUBRSZ2,/**< IPCS Core Sub RSZ2에 관련된 Block을 Mirroring */
	IPCS_MIRROR_ALL,/**< IPCS Core 모든 Block을 'Low' 시까지 Mirroring */

	IPCS_MIRROR_VD/**< IPCS Next VD에 Register Mirroring */
};

/**
 * @enum	ipcs_panorama_mode
 * @brief	Panorama H or V mode
 */
enum ipcs_panorama_mode {
	IPCS_PANORAMA_H,/**< */
	IPCS_PANORAMA_V,/**< */
#ifdef IPCS_PANORAMA_HV_ENABLE
	IPCS_PANORAMA_HV/**< */
#endif
};

/**
 * @enum	ipcs_panorama_case
 * @brief	Resize panorama case
 */
enum ipcs_panorama_case {
	IPCS_PANORAMA_CASE1,/**< */
	IPCS_PANORAMA_CASE2,/**< */
	IPCS_PANORAMA_CASE3,/**< */
	IPCS_PANORAMA_CASE4,/**< */
	IPCS_PANORAMA_CASE5,/**< */
	IPCS_PANORAMA_CASE6,/**< */
	IPCS_PANORAMA_CASE7/**< */
};

/**
 * @enum	ipcs_dma_idx
 * @brief	DMA tuning
 */
enum ipcs_dma_idx {
	IPCS_DMA_ID_R0,/**< Read DMA0 */
	IPCS_DMA_ID_R1,/**< Read DMA1 */
	IPCS_DMA_ID_W0,/**< Write DMA for main output */
	IPCS_DMA_ID_W1,/**< Write DMA for resize output */
	IPCS_DMA_ID_W2,/**< Write DMA for sub-resize1 output */
	IPCS_DMA_ID_W3/**< Write DMA for sub-resize2 output */
};

/**
 * @enum	ipcs_op_mode
 * @brief	IPCS operation mode
 */
enum ipcs_op_mode {
	BAYER_YCC,/**< Bayer to YCC */
	RESIZE_SEVERAL,/**< Resize 3output */
	RESIZE_ONE,/**< Main resize output */
	RESIZE_PANORAMA,/**< Panoram resize output */
	BAYER_RGB,/**< Bayer to RGB */
	RGB_YCC,/**< RGB to YCbCr */
	YCC_CORRECTION_YCC/**< YCbCr correctrion */
};
/* Structure *********************************************************/
/**
 * @struct	ipcs_ring_size
 * @brief	IPCS Color Interpolation 처리후 발생한 ring pixel & line
 */
struct ipcs_ring_size {
	unsigned int Width;/**< Horizontal ring pixel */
	unsigned int Height;/**< Vertical ring line */
};

/**
 * @struct	ipcs_addr_bayer
 * @brief	IPCS Bayer FormatÀ(4개- R, Gr, Gb, B) Address 및 Stride를 설정
 * @note	8의 배수 설정을 해야한다.
 */
struct ipcs_addr_bayer {
	unsigned int Addr_Byr0;/**< 1번째 factor 주소(4개- R, Gr, Gb, B 중 하나이면 Head color에 따라 달라짐 */
	unsigned int Addr_Byr1;/**< 2번째 factor 주소(4개- R, Gr, Gb, B 중 하나이면 Head color에 따라 달라짐 */
	unsigned int Addr_Byr2;/**< 3번째 factor 주소(4개- R, Gr, Gb, B 중 하나이면 Head color에 따라 달라짐 */
	unsigned int Addr_Byr3;/**< 4번째 factor 주소(4개- R, Gr, Gb, B 중 하나이면 Head color에 따라 달라짐 */

	unsigned int Stride;/**< Bayer format DMA의 stride(Byte 단위) */

	unsigned int Start_X;/**< Horizontal Offset(Byte 단위) */
	unsigned int Start_Y;/**< Vertical Offset(Line 단위) */
};

/**
 * @struct	ipcs_addr_ycc
 * @brief	IPCS YCbCr Format의 Address 및 Stride를 설정
 * @note	8의 배수 설정을 해야한다.
 */
struct ipcs_addr_ycc {
	unsigned int Addr_Y0;/**< Y의 Even 주소 */
	unsigned int Addr_Y1;/**< Y의 Odd 주소(Scan type 이 Progressive 이면 사용하지 않는다 */
	unsigned int Addr_C0;/**< CbCr Even 주소 */
	unsigned int Addr_C1;/**< CbCr Odd 주소(Scan type 이 Progressive 이면 사용하지 않는다 */

	unsigned int Stride_Y;/**< Y의 Stride(Byte 단위) */
	unsigned int Stride_C;/**< CbCr(Pack) Stride(Byte 단위) */

	unsigned int Start_X_Y;/**< Horizontal Offset(Byte 단위) */
	unsigned int Start_Y_Y;/**< Vertical Offset(Line 단위) */
	unsigned int Start_X_C;/**< Horizontal Offset(Byte 단위) */
	unsigned int Start_Y_C;/**< Vertical Offset(Line 단위) */
};

/**
 * @struct	ipcs_strip_data
 * @brief	IPCS Tile별 Setting 정보를 가지는 구조체
 */
struct ipcs_strip_data {
	unsigned int HSize;/**< IPCS Core Input Horizontal size per tile */
	unsigned int VSize;/**< IPCS Core Input Vertical size per tile */

	unsigned int CA_HCenter;/**< CA horizontal size per tile */
	unsigned int CA_VCenter;/**< CA vertical size per tile*/

	unsigned int RING_OPTION;/**< Ring pixel A Filter value per tile */
	unsigned int RING_OPTION_B;/**< Ring pixel B Filter value per tile */

	unsigned int Bit_Cut;/**< Cut Start/End bit at Down sampling Mode */

	unsigned int HSize_LPF;/**< LPF block Input Horizontal size per tile */
	unsigned int VSize_LPF;/**< LPF block Input vertical size per tile */

	unsigned int LPF_xPhase;/**< LPF x phase per tile */
	unsigned int LPF_yPhase;/**< LPF y phase per tile */

	unsigned int HSize_RSZ;/**< Main Resize out horizontal size per tile */
	unsigned int VSize_RSZ;/**< Main Resize out vertical size per tile */

	unsigned int xiOfst_RSZ;/**< Main Resize x_i Offset(수평시작위치) per tile */
	unsigned int yiOfst_RSZ;/**< Main Resize y_i Offset(수직시작위치) per tile */

	unsigned int xOutNum_RSZ;/**< Main resize out의 Horizontal size per tile */
	unsigned int yOutNum_Valid_RSZ;/**< Main resize out Vertical size per tile */
	unsigned int yOutNum_All_RSZ;/**< Main resize out의 가능한 Vertical size per tile */

	unsigned int xiOfst_SRSZ1;/**< Sub Resize1 x_i Offset(수평시작위치) per tile */
	unsigned int yiOfst_SRSZ1;/**< Sub Resize1 y_i Offset(수직시작위치) per tile */
	unsigned int xOutNum_SRSZ1;/**< Sub Resize1 out의 Horizontal size per tile */
	unsigned int yOutNum_SRSZ1;/**< Sub Resize1 out Vertical size per tile */

	unsigned int xiOfst_SRSZ2;/**< Sub Resize2 x_i Offset(수평시작위치) per tile */
	unsigned int yiOfst_SRSZ2;/**< Sub Resize2 y_i Offset(수직시작위치) per tile */
	unsigned int xOutNum_SRSZ2;/**< Sub Resize2 out의 Horizontal size per tile */
	unsigned int yOutNum_SRSZ2;/**< Sub Resize2 out Vertical size per tile */

	unsigned int xStartAddr_ByrIn;/**< Bayer format ImageÀ RDMA Start Address value per tile(Make YCCÀ °æ) */
	unsigned int xStartAddr_YccIn;/**< YCC format ImageÀ RDMA Start Address value per tile */

	unsigned int xStartaddr_CIout;/**< Main out의 WDMA Start Address value per tile */
	unsigned int xStartAddr_RSZout;/**< Main resize의 WDMA Start Address value per tile */
	unsigned int xStartAddr_SRSZ1out;/**< Sub resize1의 WDMA Start Address value per tile */
	unsigned int xStartaddr_SRSZ2out;/**< Sub resize2의 WDMA Start Address value per tile */
	unsigned int xStartAddr_CFAIout;/**< CFAI Out(RGB) 의 WDMA Start Address value per tile */
};

/**
 * @struct	ipcs_lcac_strip_data
 * @brief	LCAC Tile별 Setting 정보를 가지는 구조체
 */
struct ipcs_lcac_strip_data {
	unsigned int HSize;/**< LCAC Input Horizontal size per tile */
	unsigned int VSize;/**< LCAC Input Vertical size per tile */

	unsigned int Start_x;/**< LCAC Horizontal start value(수평시작위치) */
	unsigned int Start_y;/**< LCAC Vertical start value(수직시작위치) */
};

/**
 * @struct	ipcs_strip_data_lcac_on
 * @brief	LCAC의 각 Channel별 Tile setting 정보를 가지는 구조체
 */
struct ipcs_strip_data_lcac_on {
	struct ipcs_lcac_strip_data Byr_Ch0[IPCS_STRIP];/**< Bayer format의 R, G, B Channel중 첫번째 input Factor(Head Color 따라 달라짐 */
	struct ipcs_lcac_strip_data Byr_Ch1[IPCS_STRIP];/**< Bayer format의 R, G, B Channel중 두번째 input Factor(Head Color 따라 달라짐 */
	struct ipcs_lcac_strip_data Byr_Ch2[IPCS_STRIP];/**< Bayer format의 R, G, B Channel중 세번째 input Factor(Head Color 따라 달라짐 */
};

#ifdef IPCS_USE_MAKE_RAW
/**
 * @struct	ipcs_raw_format_strip_data
 * @brief	IPCS Raw format output Tile별 Setting 정보를 가지는 구조체
 */
struct ipcs_raw_format_strip_data {
	unsigned int HSize;/**< IPCS Core Input/Output Horizontal size per tile */
	unsigned int VSize;/**< IPCS Core Input/Output Vertical size per tile */

	unsigned int Start_X;/**< Image의 offset(Byte 단위) */
};
#endif

/**
 * @struct	ipcs_bayer_img_info
 * @brief	Bayer format(4Channel) Image 정보를 가지는 구조체(IPCS input)
 */
struct ipcs_bayer_img_info {
	enum ipcs_head_color Head_Color;/**< Head Color */

	unsigned int Width;/**< Width(Pixel 단위) */
	unsigned int Height;/**< Height(Pixel 단위) */

	enum ipcs_bit_pack_mode Pack_Mode;/**< Unpack mode일 경우는 14bit/pixel 만 지원*/
	enum ipcs_bayer_bit_format BitPerPix;/**< Bit per Pixel */

	unsigned int Addr_Byr0;/**< Address R, Gr, Gb, B 중 첫번째 input Factor(Head Color 따라 달라짐) */
	unsigned int Addr_Byr1;/**< Address R, Gr, Gb, B 중 두번째 input Factor(Head Color 따라 달라짐) */
	unsigned int Addr_Byr2;/**< Address R, Gr, Gb, B 중 세번째 input Factor(Head Color 따라 달라짐) */
	unsigned int Addr_Byr3;/**< Address R, Gr, Gb, B 중 네번째 input Factor(Head Color 따라 달라짐) */

	unsigned int Stride;/**< Image stride(8의 배수)(Byte 단위) */

	unsigned int Start_X;/**< Image의 Horizontal offset(Byte 단위) */
	unsigned int Start_Y;/**< Image의 Vertical offset(Line 단위) */
};

#ifdef IPCS_USE_MAKE_RAW
/**
 * @struct	ipcs_raw_img_info
 * @brief	Bayer format(1Channel) Image 정보를 가지는 구조체(IPCS output)
 */
struct ipcs_raw_img_info {
	enum ipcs_bit_pack_mode Pack_Mode;
	enum ipcs_bayer_bit_format BitPerPix;/**< Bit per Pixel */

	enum ipcs_scan_type Img_ScanType;/**< Scan Type */

	unsigned int Addr_Raw0;/**< Even Address output */
	unsigned int Addr_Raw1;/**< Odd Address output */

	unsigned int Addr_DonotCare;/**< Addr_Byr0 과 같은 Horizontal 사이즈 2Line 필요(DMA 특성상 Data channel off가 되지 않음) */

	unsigned int Stride;/**< Image stride(8의 배수)(Byte 단위) */
};
#endif

/**
 * @struct	ipcs_ycc_img_info
 * @brief	YCbCr format Image 정보를 가지는 구조체
 */
struct ipcs_ycc_img_info {
	unsigned int Width;/**< Width(Pixel 단위)(Mainout은 Width 지정이 필요없다) */
	unsigned int Height;/**< Height(Pixel 단위)(Mainout은 Height 지정이 필요없다) */

	enum ipcs_scan_type Img_ScanType;/**< Scan Type */

	enum ipcs_ycc_type Img_Type;/**< YCbCr type 설정(YCC444 output은 지원안됨) */
	enum ipcs_ycc_bit_format Bit_Format;/**< YCbCr Bit format per 1 pixel(MainOut, MainRsz만 12bit format 가능함) */
	enum ipcs_sub_sampling Img_Sampling;/**< SubSampling Pattern 설정(WDMA일때 만 사용) */

	unsigned int Addr_Y0;/**< Y Even Address */
	unsigned int Addr_Y1;/**< Y Odd Address(Progressive Format일 경우 사용) */
	unsigned int Addr_C0;/**< CbCr Even Address */
	unsigned int Addr_C1;/**< CbCr Even Address(Progressive Format일 경우 사용) */

	unsigned int Stride_Y;/**< Y Stride(8의 배수)(Byte 단위) */
	unsigned int Stride_C;/**< CbCr Stride(8의 배수)(Byte 단위) */

	unsigned int Start_X_Y;/**< Image의 Horizontal offset Y(Pixel) */
	unsigned int Start_Y_Y;/**< Image의 Vertical offset Y(Line) */
	unsigned int Start_X_C;/**< Image의 Horizontal offset CbCr(Pixel) */
	unsigned int Start_Y_C;/**< Image의 Vertical offset CbCr(Line) */
};

/**
 * @struct	ipcs_rgb_img_info
 * @brief	RGB format Image 정보를 가지는 구조체
 */
struct ipcs_rgb_img_info {
	unsigned int Width;/**< Width(Pixel 단위)(RGB out일 경우 지정이 필요없다) */
	unsigned int Height;/**< Height(Pixel 단위)(RGB out일 경우 지정이 필요없다) */

	enum ipcs_scan_type Img_ScanType;/**< Scan Type */
	enum ipcs_rgb_bit_format Bit_Format;/**< YCbCr Bit format per 1 pixel(MainOut, MainRsz만 12bit format 가능함) */

	unsigned int Addr_R0;/**< Adrress R even */
	unsigned int Addr_R1;/**< Adrress R odd(Progresive 일 경우 사용 안함) */
	unsigned int Addr_G0;/**< Adrress G even */
	unsigned int Addr_G1;/**< Adrress G odd(Progresive 일 경우 사용 안함) */
	unsigned int Addr_B0;/**< Adrress B even */
	unsigned int Addr_B1;/**< Adrress B odd(Progresive 일 경우 사용 안함) */

	unsigned int Addr_DonotCare;/**< RGB Out일 경우에만 사용 B even과 같은 Horizontal 사이즈 2Line 필요(DMA 특성상 Data channel off가 되지 않음) */

	unsigned int Stride_R;/**< Image stride(8의 배수)(Byte 단위) */
	unsigned int Stride_G;/**< Image stride(8의 배수)(Byte 단위) */
	unsigned int Stride_B;/**< Image stride(8의 배수)(Byte 단위) */

	unsigned int Start_X;/**< Image의 Horizontal offset(Pixel 단위) */
	unsigned int Start_Y;/**< Image의 Vertical offset(Line 단위) */
};

/**
 * @struct	ipcs_bayer_to_ycc_param
 * @brief	IPCS Bayer Input Make YCC 구조체
 */
struct ipcs_bayer_to_ycc_param {
	struct ipcs_bayer_img_info Src_Img;/**< Source Image(Bayer 4channel format) information */

	struct ipcs_ycc_img_info MainOut_Img;/**< Mainout Image information */
	struct ipcs_ycc_img_info RSZOut_Img;/**< Main Resize Image information */
	struct ipcs_ycc_img_info SRSZ1Out_Img;/**< Sub Resize1 Image information */
	struct ipcs_ycc_img_info SRSZ2Out_Img;/**< Sub Resize2 Image information */

	enum ipcs_rsz_path RSZ_Path;/**< Resize Block을 사용하기 위한 Resize path 설정 */

	enum ipcs_on_off MainOut_SW;/**< Mainout 출력 switch */
	enum ipcs_on_off RSZ_SW;/**< Main Resize 출력 switch(Up/Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off SRSZ1_SW;/**< Sub Resize1 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off SRSZ2_SW;/**< Sub Resize2 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */

	enum ipcs_on_off WDMA_MainOut_SW;/**< WDMA Mainout 출력 switch */
	enum ipcs_on_off WDMA_RSZ_SW;/**< WDMA Main Resize 출력 switch(Up/Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off WDMA_SRSZ1_SW;/**< WDMA Sub Resize1 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off WDMA_SRSZ2_SW;/**< WDMA Sub Resize2 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */

	enum ipcs_lpf_sel SRSZ1_LPFSel;/**< Sub Resize1에서 사용할 LPF select */
	enum ipcs_lpf_sel SRSZ2_LPFSel;/**< Sub Resize2에서 사용할 LPF select */

	enum ipcs_rsz_mode RSZ_MODE;/**< Resize Mode */

	enum ipcs_on_off LCAC_SW;/**< Lateral Chromatic Aberration Correction(LCAC) block switch */

	enum ipcs_on_off DeKnee_SW;/**< DeKnee switch(PP block에서 Knee가 On일 경우만 사용 */

	enum ipcs_on_off LC1_SW;/**< Line Crawling(Line 의존) switch */
	enum ipcs_on_off LC2_SW;/**< Line Crawling(색 의존) switch */

	enum ipcs_on_off BNR_SW;/**< Bayer Noise Reduction switch */

	enum ipcs_on_off Moire_SW;/**< Moire Top switch */
	enum ipcs_on_off Moire_Median_SW;/**< Moire Median switch */
	enum ipcs_on_off Moire_Divide_SW;/**< Moire Divide switch */

	enum ipcs_on_off CA_SW;/**< Color Aberration Correction(CAC) switch */

	enum ipcs_on_off PCSE_SW;/**< Primary Color Saturation Enhancement(PCSE) Top switch */
	enum ipcs_on_off PCSE_GSHC_SW;/**< PCSE Global Saturation & Hue Control(GSHC) Sub Top switch */
	enum ipcs_on_off PCSE_GHC_SP_SW;/**< PCSE GHC switch */
	enum ipcs_on_off PCSE_GSC_SP_SW;/**< PCSE GSC switch */
	enum ipcs_on_off PCSE_PSHC_SW;/**< PCSE Primary Color Saturation & Hue Control(PSHC) Sub Top switch */
	enum ipcs_on_off PCSE_PHC_SP_SW;/**< PCSE PHC switch */
	enum ipcs_on_off PCSE_PSC_SP_SW;/**< PCSE PSC switch */
	enum ipcs_on_off PCSE_SE_SW;/**< PCSE Skin Enahancement(SE) Sub Top switch */

	enum ipcs_on_off GM_SW;/**< Gamut Mapping switch */

	enum ipcs_on_off RGB3D_LUT_SW;/**< 3D Look Up Table switch */

	enum ipcs_on_off EDGE_NR_A_SW;/**< Edge Noise Reduction Filter A switch */
	enum ipcs_on_off EDGE_NR_B_SW;/**< Edge Noise Reduction Filter B switch */

	enum ipcs_on_off YCNR_SW;/**< Y Chroma Noise Reduction(YCNR) switch */
	enum ipcs_on_off YCNR_BOOSTER_SW;/**< Y Chroma Noise Reduction(YCNR) Booster switch */

	enum ipcs_on_off CLUT_SW;/**< Chroma Look Up Table switch*/

	enum ipcs_on_off YLUT_SW;/**< Y Look Up Table switch */

	enum ipcs_on_off MONO_SW;/**< Monochrome switch */
	enum ipcs_on_off NP_SW;/**< Nega-Posi switch */

	enum ipcs_on_off LPF1x_SW;/**< Low Path Filter1 수평방향 switch */
	enum ipcs_on_off LPF1y_SW;/**< Low Path Filter1 수평방향 switch */
	unsigned int LPF1_FIRx;/**< Low Path Filter1 수평방향 Tap index */
	unsigned int LPF1_FIRy;/**< Low Path Filter1 수평방향 Tap index */

	enum ipcs_on_off LPF2x_SW;/**< Low Path Filter2 수평방향 switch */
	enum ipcs_on_off LPF2y_SW;/**< Low Path Filter2 수평방향 switch */
	unsigned int LPF2_FIRx;/**< Low Path Filter2 수평방향 Tap index */
	unsigned int LPF2_FIRy;/**< Low Path Filter2 수평방향 Tap index */
	enum ipcs_on_off LPF2_SSPTNx_SW;/**< Low Path Filter2를 사용하여 수평방향 최대 < 1/16 Resize 가능 switch */
	enum ipcs_on_off LPF2_SSPTNy_SW;/**< Low Path Filter2를 사용하여 수직방향 최대 < 1/16 Resize 가능 switch */
	enum ipcs_on_off LPF2_xPhase_SW;/**< Low Path Filter2 x축 phase switch */
	enum ipcs_on_off LPF2_yPhase_SW;/**< Low Path Filter2 y축 phase switch */

	unsigned int SRSZ1_FIRx;/**< Sub Resize1 내부의 LPF 수평방향 Tap index */
	unsigned int SRSZ1_FIRy;/**< Sub Resize1 내부의 LPF 수직방향 Tap index */

	unsigned int SRSZ2_FIRx;/**< Sub Resize2 내부의 LPF 수평방향 Tap index */
	unsigned int SRSZ2_FIRy;/**< Sub Resize2 내부의 LPF 수직방향 Tap index */

	unsigned int Tile_Num;/**< Tile number(output) */
};

/**
 * @struct	ipcs_several_rsz_param
 * @brief	IPCS YCC input resize out 구조체(max 3out)
 */
struct ipcs_several_rsz_param {
	struct ipcs_ycc_img_info Src_Img;/**< Source Image(YCC format) information */

	struct ipcs_ycc_img_info RSZOut_Img;/**< Main Resize Image information */
	struct ipcs_ycc_img_info SRSZ1Out_Img;/**< Sub Resize1 Image information */
	struct ipcs_ycc_img_info SRSZ2Out_Img;/**< Sub Resize2 Image information */

	enum ipcs_rsz_path RSZ_Path;/**< Resize Block을 사용하기 위한 Resize path 설정 */

	enum ipcs_on_off RSZ_SW;/**< Main Resize 출력 switch(Up/Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off SRSZ1_SW;/**< Sub Resize1 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off SRSZ2_SW;/**< Sub Resize2 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */

	enum ipcs_on_off WDMA_RSZ_SW;/**< WDMA Main Resize 출력 switch(Up/Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off WDMA_SRSZ1_SW;/**< WDMA Sub Resize1 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off WDMA_SRSZ2_SW;/**< WDMA Sub Resize2 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */

	enum ipcs_rsz_mode RSZ_MODE;/**< Main Resize Mode */

	enum ipcs_lpf_sel SRSZ1_LPFSel;/**< Sub Resize1에서 사용할 LPF select */
	enum ipcs_lpf_sel SRSZ2_LPFSel;/**< Sub Resize2에서 사용할 LPF select */

	enum ipcs_on_off LPF1x_SW;/**< Low Path Filter1 수평방향 switch */
	enum ipcs_on_off LPF1y_SW;/**< Low Path Filter1 수평방향 switch */
	unsigned int LPF1_FIRx;/**< Low Path Filter1 수평방향 Tap index */
	unsigned int LPF1_FIRy;/**< Low Path Filter1 수평방향 Tap index */

	enum ipcs_on_off LPF2x_SW;/**< Low Path Filter2 수평방향 switch */
	enum ipcs_on_off LPF2y_SW;/**< Low Path Filter2 수평방향 switch */
	unsigned int LPF2_FIRx;/**< Low Path Filter2 수평방향 Tap index */
	unsigned int LPF2_FIRy;/**< Low Path Filter2 수평방향 Tap index */
	enum ipcs_on_off LPF2_SSPTNx_SW;/**< Low Path Filter2를 사용하여 수평방향 최대 < 1/16 Resize 가능 switch */
	enum ipcs_on_off LPF2_SSPTNy_SW;/**< Low Path Filter2를 사용하여 수직방향 최대 < 1/16 Resize 가능 switch */
	enum ipcs_on_off LPF2_xPhase_SW;/**< Low Path Filter2 x축 phase switch */
	enum ipcs_on_off LPF2_yPhase_SW;/**< Low Path Filter2 y축 phase switch */

	unsigned int SRSZ1_FIRx;/**< Sub Resize1 내부의 LPF 수평방향 Tap index */
	unsigned int SRSZ1_FIRy;/**< Sub Resize1 내부의 LPF 수직방향 Tap index */

	unsigned int SRSZ2_FIRx;/**< Sub Resize2 내부의 LPF 수평방향 Tap index */
	unsigned int SRSZ2_FIRy;/**< Sub Resize2 내부의 LPF 수직방향 Tap index */

	unsigned int Tile_Num;/**< Tile number(output) */
};

/**
 * @struct	ipcs_one_rsz_param
 * @brief	IPCS YCC input resize out 구조체(1out)
 */
struct ipcs_one_rsz_param {
	struct ipcs_ycc_img_info Src_Img;/**< Source Image(YCC format) information */

	struct ipcs_ycc_img_info RSZOut_Img;/**< Main Resize Image information(Up/Down) */

	enum ipcs_rsz_mode RSZ_MODE;/**< Main Resize Mode */

	enum ipcs_on_off LPF1x_SW;/**< Low Path Filter1 수평방향 switch */
	enum ipcs_on_off LPF1y_SW;/**< Low Path Filter1 수평방향 switch */
	unsigned int LPF1_FIRx;/**< Low Path Filter1 수평방향 Tap index */
	unsigned int LPF1_FIRy;/**< Low Path Filter1 수평방향 Tap index */

	unsigned int Tile_Num;/**< Tile number(output) */
};

#ifdef IPCS_PANORAMA_ENABLE
/**
 * @struct	ipcs_panorama_rsz_param
 * @brief	IPCS YCC input resize out 구조체(3out)
 */
struct ipcs_panorama_rsz_param {
	enum ipcs_on_off Size_Auto;/* Screen nail, Thumb nail size auto set */

	struct ipcs_ycc_img_info Src_Img;/**< Source Image(YCC format) information */

	struct ipcs_ycc_img_info RSZ_Img;/**< Main Image information */
	struct ipcs_ycc_img_info Screennail_Img;/**< Screen nail Image information */
	struct ipcs_ycc_img_info Thumbnail_Img;/**< Thumb nail Image information */
	struct ipcs_ycc_img_info Temp_Img;/**< 2 pass Temp image information */

	enum ipcs_on_off RSZ_SW;/**< WDMA Main 출력 switch(Down Scaling) */
	enum ipcs_on_off Screennail_SW;/**< WDMA Screen nail 출력 switch(Down Scaling)*/
	enum ipcs_on_off Thumbnail_SW;/**< WDMA Thumb nail 출력 switch(Down Scaling) */

	unsigned int Tile_Num;/**< Tile number(output) */
	enum ipcs_on_off Flags_2Pass;/* 2Frame mode flag output*/

	unsigned int tile_num_h;/**< Debug Tile horizontal number(output) */
	unsigned int tile_num_v;/**< Debug Tile vertical number(output) */
	enum ipcs_panorama_mode mode;/* Debug Horizontal or Vertical panorama set(output) */
	enum ipcs_panorama_case p_case;/* Debug panorama case(output)*/
};
#endif

/**
 * @struct	ipcs_bayer_to_rgb_param
 * @brief	IPCS RGB output path 동작 구조체
 */
struct ipcs_bayer_to_rgb_param {
	struct ipcs_bayer_img_info Src_Img;/**< Source Image(Bayer 4channel format) information */

	struct ipcs_rgb_img_info RGBOut_Img;/**< Output Image information */

	enum ipcs_on_off LCAC_SW;/**< Lateral Chromatic Aberration Correction(LCAC) block switch */

	enum ipcs_on_off DeKnee_SW;/**< DeKnee switch(PP block에서 Knee가 On일 경우만 사용 */

	enum ipcs_on_off LC1_SW;/**< Line Crawling(Line 의존) switch */
	enum ipcs_on_off LC2_SW;/**< Line Crawling(색 의존) switch */

	enum ipcs_on_off BNR_SW;/**< Bayer Noise Reduction switch */

	unsigned int Tile_Num;/**< Tile number(output) */
};

/**
 * @struct	ipcs_rgb_to_ycc_param
 * @brief	IPCS RGB input YCC output path 동작 구조체
 */
struct ipcs_rgb_to_ycc_param {
	struct ipcs_rgb_img_info Src_Img;/**< Source Image(RGB format) information */

	struct ipcs_ycc_img_info MainOut_Img;/**< Main Out Image information */
	struct ipcs_ycc_img_info RSZOut_Img;/**< Main Resize Image information */
	struct ipcs_ycc_img_info SRSZ1Out_Img;/**< Sub Resize1 Image information */
	struct ipcs_ycc_img_info SRSZ2Out_Img;/**< Sub Resize2 Image information */

	enum ipcs_rsz_path RSZ_Path;/**< Resize Block을 사용하기 위한 Resize path 설정 */

	enum ipcs_on_off MainOut_SW;/**< Mainout 출력 switch */
	enum ipcs_on_off RSZ_SW;/**< Main Resize 출력 switch(Up/Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off SRSZ1_SW;/**< Sub Resize1 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off SRSZ2_SW;/**< Sub Resize2 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */

	enum ipcs_on_off WDMA_MainOut_SW;/**< WDMA Mainout 출력 switch */
	enum ipcs_on_off WDMA_RSZ_SW;/**< WDMA Main Resize 출력 switch(Up/Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off WDMA_SRSZ1_SW;/**< WDMA Sub Resize1 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off WDMA_SRSZ2_SW;/**< WDMA Sub Resize2 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */

	enum ipcs_rsz_mode RSZ_MODE;/**< Resize Mode */

	enum ipcs_on_off Moire_SW;/**< Moire Top switch */
	enum ipcs_on_off Moire_Median_SW;/**< Moire Median switch */
	enum ipcs_on_off Moire_Divide_SW;/**< Moire Divide switch */

	enum ipcs_on_off CA_SW;/**< Color Aberration Correction(CAC) switch */

	enum ipcs_on_off PCSE_SW;/**< Primary Color Saturation Enhancement(PCSE) Top switch */
	enum ipcs_on_off PCSE_GSHC_SW;/**< PCSE Global Saturation & Hue Control(GSHC) Sub Top switch */
	enum ipcs_on_off PCSE_GHC_SP_SW;/**< PCSE GHC switch */
	enum ipcs_on_off PCSE_GSC_SP_SW;/**< PCSE GSC switch */
	enum ipcs_on_off PCSE_PSHC_SW;/**< PCSE Primary Color Saturation & Hue Control(PSHC) Sub Top switch */
	enum ipcs_on_off PCSE_PHC_SP_SW;/**< PCSE PHC switch */
	enum ipcs_on_off PCSE_PSC_SP_SW;/**< PCSE PSC switch */
	enum ipcs_on_off PCSE_SE_SW;/**< PCSE Skin Enahancement(SE) Sub Top switch */

	enum ipcs_on_off GM_SW;/**< Gamut Mapping switch */

	enum ipcs_on_off RGB3D_LUT_SW;/**< 3D Look Up Table switch */

	enum ipcs_on_off EDGE_NR_A_SW;/**< Edge Noise Reduction Filter A switch */
	enum ipcs_on_off EDGE_NR_B_SW;/**< Edge Noise Reduction Filter B switch */

	enum ipcs_on_off YCNR_SW;/**< Y Chroma Noise Reduction(YCNR) switch */
	enum ipcs_on_off YCNR_BOOSTER_SW;/**< Y Chroma Noise Reduction(YCNR) Booster switch */

	enum ipcs_on_off CLUT_SW;/**< Chroma Look Up Table switch*/

	enum ipcs_on_off YLUT_SW;/**< Y Look Up Table switch */

	enum ipcs_on_off MONO_SW;/**< Monochrome switch */
	enum ipcs_on_off NP_SW;/**< Nega-Posi switch */

	enum ipcs_lpf_sel SRSZ1_LPFSel;/**< Sub Resize1에서 사용할 LPF select */
	enum ipcs_lpf_sel SRSZ2_LPFSel;/**< Sub Resize2에서 사용할 LPF select */

	enum ipcs_on_off LPF1x_SW;/**< Low Path Filter1 수평방향 switch */
	enum ipcs_on_off LPF1y_SW;/**< Low Path Filter1 수평방향 switch */
	unsigned int LPF1_FIRx;/**< Low Path Filter1 수평방향 Tap index */
	unsigned int LPF1_FIRy;/**< Low Path Filter1 수평방향 Tap index */

	enum ipcs_on_off LPF2x_SW;/**< Low Path Filter2 수평방향 switch */
	enum ipcs_on_off LPF2y_SW;/**< Low Path Filter2 수평방향 switch */
	unsigned int LPF2_FIRx;/**< Low Path Filter2 수평방향 Tap index */
	unsigned int LPF2_FIRy;/**< Low Path Filter2 수평방향 Tap index */
	enum ipcs_on_off LPF2_SSPTNx_SW;/**< Low Path Filter2를 사용하여 수평방향 최대 < 1/16 Resize 가능 switch */
	enum ipcs_on_off LPF2_SSPTNy_SW;/**< Low Path Filter2를 사용하여 수직방향 최대 < 1/16 Resize 가능 switch */
	enum ipcs_on_off LPF2_xPhase_SW;/**< Low Path Filter2 x축 phase switch */
	enum ipcs_on_off LPF2_yPhase_SW;/**< Low Path Filter2 y축 phase switch */

	unsigned int SRSZ1_FIRx;/**< Sub Resize1 내부의 LPF 수평방향 Tap index */
	unsigned int SRSZ1_FIRy;/**< Sub Resize1 내부의 LPF 수직방향 Tap index */

	unsigned int SRSZ2_FIRx;/**< Sub Resize2 내부의 LPF 수평방향 Tap index */
	unsigned int SRSZ2_FIRy;/**< Sub Resize2 내부의 LPF 수직방향 Tap index */

	unsigned int Tile_Num;/**< Tile number(output) */
};

/**
 * @struct	ipcs_ycc_correction_to_ycc_param
 * @brief	IPCS YCC input을 색보정후 YCC output path 동작 구조체
 */
struct ipcs_ycc_correction_to_ycc_param {
	struct ipcs_ycc_img_info Src_Img;/**< Source Image(YCC format) information */

	struct ipcs_ycc_img_info MainOut_Img;/**< Main Out Image information */
	struct ipcs_ycc_img_info RSZOut_Img;/**< Main Resize Image information */
	struct ipcs_ycc_img_info SRSZ1Out_Img;/**< Sub Resize1 Image information */
	struct ipcs_ycc_img_info SRSZ2Out_Img;/**< Sub Resize2 Image information */

	enum ipcs_rsz_path RSZ_Path;/**< Resize Block을 사용하기 위한 Resize path 설정 */

	enum ipcs_on_off MainOut_SW;/**< Mainout 출력 switch */
	enum ipcs_on_off RSZ_SW;/**< Main Resize 출력 switch(Up/Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off SRSZ1_SW;/**< Sub Resize1 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off SRSZ2_SW;/**< Sub Resize2 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */

	enum ipcs_on_off WDMA_MainOut_SW;/**< WDMA Mainout 출력 switch */
	enum ipcs_on_off WDMA_RSZ_SW;/**< WDMA Main Resize 출력 switch(Up/Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off WDMA_SRSZ1_SW;/**< WDMA Sub Resize1 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */
	enum ipcs_on_off WDMA_SRSZ2_SW;/**< WDMA Sub Resize2 출력 switch(Down Scaling)(Down Scaling시 입력 대 출력 축소 비율은 Max 7.9 축소) */

	enum ipcs_rsz_mode RSZ_MODE;/**< Main Resize Mode */

	enum ipcs_on_off SCRCT_SW;/**< Saturation correction block switch */

	enum ipcs_on_off Moire_SW;/**< Moire Top switch */
	enum ipcs_on_off Moire_Median_SW;/**< Moire Median switch */
	enum ipcs_on_off Moire_Divide_SW;/**< Moire Divide switch */

	enum ipcs_on_off CA_SW;/**< Color Aberration Correction(CAC) switch */

	enum ipcs_on_off PCSE_SW;/**< Primary Color Saturation Enhancement(PCSE) Top switch */
	enum ipcs_on_off PCSE_GSHC_SW;/**< PCSE Global Saturation & Hue Control(GSHC) Sub Top switch */
	enum ipcs_on_off PCSE_GHC_SP_SW;/**< PCSE GHC switch */
	enum ipcs_on_off PCSE_GSC_SP_SW;/**< PCSE GSC switch */
	enum ipcs_on_off PCSE_PSHC_SW;/**< PCSE Primary Color Saturation & Hue Control(PSHC) Sub Top switch */
	enum ipcs_on_off PCSE_PHC_SP_SW;/**< PCSE PHC switch */
	enum ipcs_on_off PCSE_PSC_SP_SW;/**< PCSE PSC switch */
	enum ipcs_on_off PCSE_SE_SW;/**< PCSE Skin Enahancement(SE) Sub Top switch */

	enum ipcs_on_off GM_SW;/**< Gamut Mapping switch */

	enum ipcs_on_off RGB3D_LUT_SW;/**< 3D Look Up Table switch */

	enum ipcs_on_off EDGE_NR_A_SW;/**< Edge Noise Reduction Filter A switch */
	enum ipcs_on_off EDGE_NR_B_SW;/**< Edge Noise Reduction Filter B switch */

	enum ipcs_on_off YCNR_SW;/**< Y Chroma Noise Reduction(YCNR) switch */
	enum ipcs_on_off YCNR_BOOSTER_SW;/**< Y Chroma Noise Reduction(YCNR) Booster switch */

	enum ipcs_on_off CLUT_SW;/**< Chroma Look Up Table switch*/

	enum ipcs_on_off YLUT_SW;/**< Y Look Up Table switch */

	enum ipcs_on_off MONO_SW;/**< Monochrome switch */
	enum ipcs_on_off NP_SW;/**< Nega-Posi siwtch */

	enum ipcs_lpf_sel SRSZ1_LPFSel;/**< Sub Resize1에서 사용할 LPF select */
	enum ipcs_lpf_sel SRSZ2_LPFSel;/**< Sub Resize2에서 사용할 LPF select */

	enum ipcs_on_off LPF1x_SW;/**< Low Path Filter1 수평방향 switch */
	enum ipcs_on_off LPF1y_SW;/**< Low Path Filter1 수평방향 switch */
	unsigned int LPF1_FIRx;/**< Low Path Filter1 수평방향 Tap index */
	unsigned int LPF1_FIRy;/**< Low Path Filter1 수평방향 Tap index */

	enum ipcs_on_off LPF2x_SW;/**< Low Path Filter2 수평방향 switch */
	enum ipcs_on_off LPF2y_SW;/**< Low Path Filter2 수평방향 switch */
	unsigned int LPF2_FIRx;/**< Low Path Filter2 수평방향 Tap index */
	unsigned int LPF2_FIRy;/**< Low Path Filter2 수평방향 Tap index */
	enum ipcs_on_off LPF2_SSPTNx_SW;/**< Low Path Filter2를 사용하여 수평방향 최대 < 1/16 Resize 가능 switch */
	enum ipcs_on_off LPF2_SSPTNy_SW;/**< Low Path Filter2를 사용하여 수직방향 최재 < 1/16 Resize 가능 switch */
	enum ipcs_on_off LPF2_xPhase_SW;/**< Low Path Filter2 x축 phase switch */
	enum ipcs_on_off LPF2_yPhase_SW;/**< Low Path Filter2 y축 phase switch */

	unsigned int SRSZ1_FIRx;/**< Sub Resize1 내부의 LPF 수평방향 Tap index */
	unsigned int SRSZ1_FIRy;/**< Sub Resize1 내부의 LPF 수직방향 Tap index */

	unsigned int SRSZ2_FIRx;/**< Sub Resize2 내부의 LPF 수평방향 Tap index */
	unsigned int SRSZ2_FIRy;/**< Sub Resize2 내부의 LPF 수직방향 Tap index */

	unsigned int Tile_Num;/**< Tile number(output) */
};

#ifdef IPCS_USE_MAKE_RAW
/**
 * @struct	ipcs_make_raw_param
 * @brief	IPCS 4channel Bayer Input to Make raw format 구조체<br>
 * 			Still image시 4channel(R, Gr, Gb, B)의 영상을 1channel로 합성 출력(raw format)
 */
struct ipcs_make_raw_param {
	struct ipcs_bayer_img_info Src_Img;/**< Source Image(Bayer 4channel format) information */

	struct ipcs_raw_img_info RawOut_Img;/**< 1 Channel Bayer Image */

	unsigned int Tile_Num;/**< Tile number(output) */
};
#endif


struct ipcs_one_tile_bayer_to_ycc_param {
	unsigned int current_tile_num;
	unsigned int total_tile_num;
	struct ipcs_ring_size ring_size;
	struct ipcs_strip_data_lcac_on lcac_strip_data_set;
	struct ipcs_strip_data strip_data_set[IPCS_STRIP];
	struct ipcs_bayer_to_ycc_param bayer_to_ycc_param;
};

struct ipcs_one_tile_one_rsz_param {
	unsigned int current_tile_num;
	unsigned int total_tile_num;
	struct ipcs_strip_data strip_data_set[IPCS_STRIP];
	struct ipcs_one_rsz_param one_rsz_param;
};

struct ipcs_one_tile_several_rsz_param {
	unsigned int current_tile_num;
	unsigned int total_tile_num;
	struct ipcs_strip_data strip_data_set[IPCS_STRIP];
	struct ipcs_several_rsz_param several_rsz_param;
};

#endif /* __U_IPCS_TYPE_H__ */
