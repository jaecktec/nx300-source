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
* @file		ADE_Effect.h
* @brief		
* @author	sk.sk.kim
* @date		2012/03/20 
			2012/05/14  DeviceDriver관련 함수 ADE_Wrapper.cpp로 분리
*******************************************************************************/
#ifndef _ADE_EFFECT_H_
#define _ADE_EFFECT_H_

#include <ADE_Image.h>


int ADE_Miniature(ADE_Image* pADEImgInfo);
int ADE_Boke(ADE_Image* pADEImgInfo);
int ADE_RadialBlur(ADE_Image* pADEImgInfo);
int ADE_Animate(ADE_Image* pADEImgInfo);
int ADE_Uwha(ADE_Image* pADEImgInfo);
int ADE_Suchae(ADE_Image* pADEImgInfo);
int ADE_Damchae(ADE_Image* pADEImgInfo);
int ADE_Acril(ADE_Image* pADEImgInfo);
int ADE_Sumuk(ADE_Image* pADEImgInfo);
int ADE_Vignetting(ADE_Image* pADEImgInfo);

#endif	// _ADE_EFFECT_H_

