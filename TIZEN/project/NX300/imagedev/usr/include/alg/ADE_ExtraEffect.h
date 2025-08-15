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
* @file		ADE_ExtraEffect.h
* @brief		
* @author	hoewon.kim
* @date		2012/07/20 
			
*******************************************************************************/
#ifndef _ADE_EXTRAEFFECT_H_
#define _ADE_EXTRAEFFECT_H_

#include <ADE_Image.h>

/// 절대값 구하기
#define ADE_ABS(val) ((val<0) ? -(val) : val)

int ADE_Softfocus(ADE_Image* pADEImgInfo);
int ADE_Crossfilter(ADE_Image* pADEImgInfo);
int ADE_Defog(ADE_Image* pADEImgInfo);

#endif	// _ADE_EXTRAEFFECT_H_

