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
* @file		ADE_Common.h
* @brief		
* @author	sk.sk.kim
* @date		2012/03/20 
*******************************************************************************/

#ifndef _ADE_COMMON_H_
#define _ADE_COMMON_H_

//#define _SMARTFILTER_DEBUG_
#ifdef _SMARTFILTER_DEBUG_
#define SF_PRINTF(str, args...)  printf( str, ##args )
#else
#define SF_PRINTF(str, args...)  
#endif


#include "ADE_Effect.h"


/**
* @brief		Lens effect mode Info.
* @brief		모드 열거
* @author	greatjp
   */
typedef enum{
	eADE_MODE_NONE,							///< 0,
	eADE_MODE_MINIATURE,					///< 1,
	eADE_MODE_BOKE,///삭제
	eADE_MODE_RADIALBLUR,///< 삭제
	eADE_MODE_ANIMATE,						///< 2, 
	eADE_MODE_UWHA,							///< 3, 
	eADE_MODE_SUCHAE,						///< 4, 
	eADE_MODE_DAMCHAE,						///< 5,
	eADE_MODE_ACRIL,						///< 6,
	eADE_MODE_SUMUK,						///< 7,
	eADE_MODE_VIGNETTING,					///< 8, A
	eADE_MODE_SOFTFOCUS,					///< B
	eADE_MODE_CROSS,						///< C,
	eADE_MODE_DEFOG,						///< D

	eADE_MODE_MAX
}eADE_MODE;



int ADE_SmartFilter_YccProcess( eADE_MODE mode, ADE_Image* adeImgInfo );

extern "C" unsigned char* ADE_SmartFilter_MetaAddr(bool statusOnOff);
extern "C" int ADE_SmartFilter_MetaSize();
extern "C" int ADE_SmartFilter_MetaSave(unsigned char *metadata, int status);

#endif	// _ADE_COMMON_H_
