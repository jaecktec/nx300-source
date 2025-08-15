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
* @file		ADE_IP_Platform.h
* @brief		
* @author	sk.sk.kim
* @date		2012/05/14 
*******************************************************************************/
#ifndef _ADE_IP_PLATFORM_H_
#define _ADE_IP_PLATFORM_H_


#include <ADE_MnF_Wrapper.h>
#include <ADE_IPC_Wrapper.h>


int ADE_MnF_Effect(ADE_Image* pADEImgInfo, MnF_parameter* pADE_MnF_info);

int ADE_Convolution_Y (ADE_Image* pADEImgInfo, int* coff);

int ADE_Convolution_C (ADE_Image* pADEImgInfo, int* coff);

int ADE_YCC_Mixer (ADE_Image* pADEImgInfo, int* weightG);

int ADE_YCC_Mixer_DifferentType(ADE_Image* pADEImgInfo, int* weightG,  eADE_YCC_SAMPLING src2YccType);

int ADE_ByPass(ADE_Image* pADEImgInfo);

int ADE_Resize(ADE_Image* pADEImgInfo);

int ADE_Resize_Ring(ADE_Image* pADEImgInfo);

void ADE_ProcessLut( unsigned char* pSrc, unsigned char* pDes, int inwidth, int inheight, int* x, int* y );

void ADE_RegFlushFunc(void(*pfunc)(unsigned int addr, unsigned int size));
	
#endif //_ADE_IP_PLATFORM_H_