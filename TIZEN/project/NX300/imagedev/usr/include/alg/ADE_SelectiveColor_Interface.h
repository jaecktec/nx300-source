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
* @file		ADE_SelectiveColor_Interface.h
* @brief		SelectiveColor관련 해더파일
* @author	S/W development group - sk.sk.kim 
* @date		2012/01/09
                   2012/05/18 - NX300향으로 변경
                   2012/07/13 - Ycc Process만 수행하기로 변경
*******************************************************************************/


#ifndef _ADE_SELCOLOR_INTERFACE_H_
#define _ADE_SELCOLOR_INTERFACE_H_

//#define _SELECTIVECOLOR_DEBUG_
#ifdef _SELECTIVECOLOR_DEBUG_
#define SC_PRINTF(str, args...)  printf( str, ##args )
#else
#define SC_PRINTF(str, args...)  
#endif


#include <ADE_Image.h>


///mode가 contruction 되어 있는지 여부
#define ADE_SELCOLOR_MODE_ON 1
#define ADE_SELCOLOR_MODE_OFF 0

/************************************************************************************/
// Structure
/************************************************************************************/


/**
* @brief		Selective Color mode Info.
* @brief		현재 Construct 된 모드 저장, Constructor나 Destructor가 이중으로 호출되는 것을 막기위함
* @author	sk.sk.kim
   */
typedef enum _eADE_SELCOLOR_MODE
{
	eADE_SELCOLOR_MODE_NONE,
	eADE_SELCOLOR_MODE_R,
	eADE_SELCOLOR_MODE_G,
	eADE_SELCOLOR_MODE_B,
	eADE_SELCOLOR_MODE_Y,
	eADE_SELCOLOR_MODE_USER,
	eADE_SELCOLOR_MODE_MAX
} eADE_SELCOLOR_MODE;


int ADE_SelColor_YccProcess(eADE_SELCOLOR_MODE mode, ADE_Image* pADEImgInfo);

void ADE_GetSelColorName(eADE_SELCOLOR_MODE mode, char* name);
	
extern "C" unsigned char* ADE_SelColor_MetaAddr(bool statusOnOff);
extern "C" int ADE_SelColor_MetaSize();
extern "C" int ADE_SelColor_MetaSave(unsigned char *metadata, int status);



#endif	//_ADE_SELCOLOR_INTERFACE_H_
