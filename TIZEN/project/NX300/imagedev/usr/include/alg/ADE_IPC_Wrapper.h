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
* @file		ADE_IPC_Wrapper.h
* @brief		
* @author	sk.sk.kim
* @date		2012/06/13
                        2012/08/22 add function for (ycc to ycc)
*******************************************************************************/
#ifndef _ADE_IPC_WRAPPER_H_
#define _ADE_IPC_WRAPPER_H_

#include <ADE_Image.h>

struct sADE_pcse_primary_gain {
	unsigned int r; /**< Red */
	unsigned int g; /**< Green */
	unsigned int b; /**< Blue */
	unsigned int c; /**< Cyan */
	unsigned int m; /**< Magenta */
	unsigned int y; /**< Yellow */
	unsigned int o; /**< Orange */
	unsigned int cg; /**< Cyan-Green */
	unsigned int v; /**< Violet */
	unsigned int yg; /**< Yellow-Green */
	unsigned int cb; /**< Cyan-Blue */
	unsigned int p; /**< Purple */
};

struct sADE_pcse_general_gain {
	unsigned int ghc_hue_gain; /**< GSHC General Hue Gain */
	unsigned int gsh_sat_gain; /**< GSHC General Saturation Gain */
};

struct sADE_pcse_se_gain {
	unsigned int se_hue_gain; /**< Skin color Hue Control Gain */
	unsigned int se_sat_gain; /**< Skin color Saturation Enahancement Gain */
};

struct sADE_pcse_sp_range {
	unsigned int min1; /**< Minimum1 Control Range */
	unsigned int min2; /**< Minimum2 Control Range */
	unsigned int max1; /**< Maximum1 Control Range */
	unsigned int max2; /**< Maximum2 Control Range */
};

struct sADE_color_correction_mat {
	unsigned int col_mat[9]; /**< MAT[0] ~ MAT[8] */
};

struct sADE_ycnr_param{
	unsigned int Ypower; 
	unsigned int Cpower;
};



int  ADE_Ipcs_Open();
void  ADE_Ipcs_switch_init();
void ADE_Ipcs_param_init();
int  ADE_Ipcs_Close();

int  ADE_Ipcs_Resize( ADE_Image* pADEImgInfo);
int  ADE_Ipcs_Resize_Ring( ADE_Image* pADEImgInfo);
int  ADE_Ipcs_Resize_Param_SET( ADE_Image* pADEImgInfo);
int  ADE_Ipcs_Resize_Ring_Param_SET( ADE_Image* pADEImgInfo);
int  ADE_Ipcs_1_64_Resize_Param_SET(ADE_Image* pADEImgInfo);
int  ADE_Ipcs_1_512_Resize_Param_SET(ADE_Image* pADEImgInfo);
int  ADE_Ipcs_Ycc_correct_Param_SET( ADE_Image* pADEImgInfo);

int  ADE_pcse_hue(sADE_pcse_primary_gain* sHUE);
int  ADE_pcse_sat(sADE_pcse_primary_gain* sSAT);
int  ADE_pcse_general(sADE_pcse_general_gain* pGAIN);
int  ADE_pcse_skin(sADE_pcse_general_gain* pGAIN);
int  ADE_pcse_skin_range_hue(sADE_pcse_sp_range* pRANGE);
int  ADE_pcse_skin_range_sat(sADE_pcse_sp_range* pRANGE);

int ADE_CC_mat(sADE_color_correction_mat* pCCmat);

void  ADE_RGBTONE_param(unsigned short* pTONE_8192);
void ADE_RGBTONE_linear();
void  ADE_RGBTONE_gain(double gain, unsigned short offset = 512);

void ADE_RGB3D_LUT_R(unsigned short* p3Dlut_730);
void ADE_RGB3D_LUT_G(unsigned short* p3Dlut_730);
void ADE_RGB3D_LUT_B(unsigned short* p3Dlut_730);

void ADE_CHM_table(unsigned int* pCHM_4);

void ADE_ycnr_param(sADE_ycnr_param* ycnr_param);

void ADE_Y_lut_param(unsigned short* pYlut_1024);
void ADE_Y_lut_linear();
void  ADE_Y_lut_gain(double gain, unsigned short offset = 512);

#endif //_ADE_IPC_WRAPPER_H_