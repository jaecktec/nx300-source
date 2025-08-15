/******************************************************************************/
/**
* <B><I>
* Copyright 2012 by DSC R&D Group, SEC, Co., LTD.,<br>
* 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyungki-Do, Korea. All rights reserved.<br>
* <br>This software is the confidential and proprietary information of SEC, Co., LTD.
*  ("Confidential Information").<br>
* You shall not disclose such Confidential Information and shall use it only in
* accordance with the terms of the license agreement you entered into with Samsung.
* <br><br></I></B>
*
* @file		ADE_Wrapper.h
* @brief		
* @author	sk.sk.kim
* @date		2012/05/14 
*******************************************************************************/
#ifndef _ADE_MNF_WRAPPER_H_
#define _ADE_MNF_WRAPPER_H_


#include <ADE_Image.h>
#include <ep.h>


typedef enum {
	ADE_EP_YC_INVAL = -1, /**< Invalid type */
	ADE_EP_YC420 = 0, /**< 420 Chroma subsampling */
	ADE_EP_YC422 = 1, /**< 422 Chroma subsampling */
	ADE_EP_YC444 = 2	/**< 444 Chroma subsampling */
} eADE_yc_type;

typedef enum {
	ADE_MNF_FILTER_MODE_Y = 0,
	ADE_MNF_FILTER_MODE_C = 1,
	ADE_MNF_FILTER_MODE_BAYER = 2,
	ADE_MNF_SIGNAL_MODE_YCC_422_PACK = 8,
} eADE_filter_mode;




/////////////////////////////////////////// MnF block Common setting //////////////////////////////////////

int  ADE_MnF_Open();
void  ADE_MnF_Close();

int  ADE_MnF_Register_SET_YCC_1C(ADE_Image* pADEImgInfo, MnF_parameter* pADE_MnF_info);
int  ADE_MnF_Register_SET_YCC_2C(ADE_Image* pADEImgInfo, MnF_parameter* pADE_MnF_info);
int ADE_MnF_Register_SET_YCC_2C_DifferentType(ADE_Image* pADEImgInfo, MnF_parameter* pADE_MnF_info, eADE_YCC_SAMPLING src2YccType);

unsigned int ADE_MnF_get_tile_size(enum MnF_operation_mode operation_mode);
unsigned int ADE_MnF_calculate_overlap(enum MnF_operation_mode operation_mode);


/////////////////////////////////////////// MnF block Register setting //////////////////////////////////////

int  ADE_MnF_Miniature_MnFparam_SET(ADE_Image* pADEImgInfo);
int  ADE_MnF_Miniature_View_MnFparam_SET(ADE_Image* pADEImgInfo);
int  ADE_MnF_Boke_MnFparam_SET(ADE_Image* pADEImgInfo);
int  ADE_MnF_RadialBlur_MnFparam_SET(ADE_Image* pADEImgInfo);
int  ADE_MnF_Vignetting_MnFparam_SET(ADE_Image* pADEImgInfo);
int  ADE_MnF_Vignetting_PreView_MnFparam_SET(ADE_Image* pADEImgInfo);
int  ADE_MnF_Animate_MnFparam_SET(ADE_Image* pADEImgInfo, MnF_parameter* pADE_MnF_info);
int  ADE_MnF_Suchae_MnFparam_SET(ADE_Image* pADEImgInfo, MnF_parameter* pADE_MnF_info);

int ADE_MnF_Blur_YCC_MnFparam_SET(ADE_Image* pADEImgInfo);
int ADE_MnF_Blur2_YCC_MnFparam_SET(ADE_Image* pADEImgInfo);
int ADE_MnF_Blur3_YCC_MnFparam_SET(ADE_Image* pADEImgInfo);
int ADE_MnF_Blur_Y2C1_YCC_MnFparam_SET(ADE_Image* pADEImgInfo);

int ADE_MnF_Convolution_MnFparam_SET(ADE_Image* pADEImgInfo, int* coff, eADE_filter_mode filter_mode);
int ADE_MnF_Y_Only_Convolution_MnFparam_SET(ADE_Image* pADEImgInfo, int* coff);

int ADE_MnF_Convolution_Offset_SET(ADE_Image* pADEImgInfo, int* offset, eADE_filter_mode filter_mode);
int ADE_MnF_Convolution_Add_SET(ADE_Image* pADEImgInfo, int add, eADE_filter_mode filter_mode);
int ADE_MnF_Convolution_Add_Shifter_SET(ADE_Image* pADEImgInfo, int add, int shifter, eADE_filter_mode filter_mode);
int ADE_MnF_Convolution_Mul_SET(ADE_Image* pADEImgInfo, int mul, eADE_filter_mode filter_mode);
int ADE_MnF_Convolution_Offset_Coff_SET(ADE_Image* pADEImgInfo, int* offset, int* coff, eADE_filter_mode filter_mode);

int ADE_MnF_YCC_Mixer_MnFparam_SET(ADE_Image* pADEImgInfo, int* weightG);
int ADE_MnF_YCC_Mixer_MnFparam_DifferentType_SET(ADE_Image* pADEImgInfo, int* weightG, eADE_YCC_SAMPLING src2YccType);

int ADE_MnF_BYPASS_MnFparam_SET(ADE_Image* pADEImgInfo);


#endif //_ADE_MNF_WRAPPER_H_
