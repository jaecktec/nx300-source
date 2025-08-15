/**
 * @file    ADSmart_Interface.h
 * @brief
 *
 * @author Yim Hyunock 
 *
 * <B><I>
 * Copyright 2012 by Digital Imaging Business, Samsung Electronic, Co., LTD.,
 * 416 Meatan-3Dong, Yeongtong-Gu, Suwon-City, Kyunggi-Do, Korea.
 * All rights reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Electronic Co., LTD. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung.</I></B>
 */

#ifndef	_ADSMART_INTERFACE_H_
#define	_ADSMART_INTERFACE_H_

/************************************************************************************/
// Include
/************************************************************************************/
#include "ADSmart_Common.h"
#include "ADSmart_ArtCommon.h"

/************************************************************************************/
// Define
/************************************************************************************/
//------------------------------Debug Definition----------------------------------------------//
//-------------20120514 HOYIM Test용도 - Smart Art-------------------------------- //
//- 1) 시스템이나 외부 요인이 준비 되지 않은 경우, 임의로 셋팅해서 Test 가능함. 
//- 2) Category를 임의로 셋팅해서, 결과물이 제대로 나오는지 Test 가능함.  
//-     (Smart Auto Scene Detect 이용하여 Category 분류되지 않고, 직접적으로 category 셋팅) 
//- * 주의 사항 ! Release 전에 반드시 undefined 되도록 확인해야 함.

#undef ADSMART_ART_TEST			
//#define ADSMART_ART_TEST
//----------------------------------------------------//

#undef ADSMART_MANUAL_BAR_DISP			//20120514 Manual UI Display for Test
//#define ADSMART_MANUAL_BAR_DISP

#define ADSMART_MANUAL_BAR_STEP_NUM		9	// 20120515 Manual Controller Step 설정 : 현재 9단弱?

//#define _SMARTART_DEBUG_
#ifdef _SMARTART_DEBUG_
#define PRINTF(str, args...)  printf( str, ##args)
#else
#define PRINTF(str, args...)  
#endif

#ifdef ADSMART_ART_TEST
extern ADSMART_CATEGORY gADSmartArt_Category_Test;
extern ADSMART_ART_SELECTED_PROCESS gADSmartArt_Random_Test;
#endif

/************************************************************************************/
// Structures
/************************************************************************************/
/**			
   * @brief	ADSMART_MANUAL_CONTROLLER_NAME		
   * @author	Yim Hyunock 		
   */			
typedef enum				
{				
	ADSMART_MANUAL_NORMAL			=	0,	
	ADSMART_MANUAL_TRAJECTORY		=	1,	
	ADSMART_MANUAL_BACKGROUND		=	2,	
	ADSMART_MANUAL_SILHOUETTE		=	3,
	ADSMART_MANUAL_SENSIBILITY		=	4,
	ADSMART_MANUAL_FACE_BEAUTY		=	5,
	ADSMART_MANUAL_CONTROLLER_NUM	=	6
}ADSMART_MANUAL_CONTROLLER_NAME;		
	
/************************************************************************************/
// Global Variable  Declaration
/************************************************************************************/

/************************************************************************************/
// External Variable Declaration
/************************************************************************************/

/************************************************************************************/
// Function Prototype Declaration
/************************************************************************************/
#ifdef __cplusplus
extern "C" {
#endif
void ADSmartArt_TestFunction(void);
void ADSmart_Art_UIStatus(void);
void ADSmart_Art_Init(void);
void ADSmart_Art_StartFunction(void);
void ADSmart_Art_EndFunction(void);
short ADSmart_Art_GetCurrentCategory(void);
void ADSmart_Art_GetImageProcessing_Debug(void);
ADSMART_ART_CONTROL_STATE ADSmart_Art_GetImageProcessingStates(void);
ADSMART_ART_CONTROL_LEVEL ADSmart_Art_GetImageProcessingValues(void);
void ADSmart_SetSysUserValue(int value);
void ADSmart_SetCurrentSceneStatus(ADSMART_SCENE_INFO scene_info);
void ADSmart_SetFDInfo(ADSMART_FD_INFO fd_info);
void ADSmart_SetAEInfo(ADSMART_AE_INFO ae_info);
void ADSmart_SetAWBInfo(ADSMART_AWB_INFO awb_info);
void ADSmart_SetColorInfo(ADSMART_COLOR_INFO color_info);
void ADSmart_SetAFInfo(int af_info);
void ADSmart_SetLevelMeterInfo(int levelmeter_info);
void ADSmart_SetEffectiveRangeInfo(ADSMART_EFFECTIVE_RANGE_INFO effective_range);
void ADSmart_SetExistenceFunc(ADSMART_FUNC_EXIST_INFO exist_info);
int ADSmart_GetScene_GUI(int sa_scene);
int ADSmart_Art_MetaSave(unsigned char *metadata, int status);
unsigned char* ADSmart_Art_MetaAddr(bool status);
int ADSmart_Art_MetaSize();

/************************************************************************************/
// External Function Declaration
/************************************************************************************/
extern int ADSmart_Art_MainControl(void);

#ifdef __cplusplus
}
#endif

#endif  /*_ADSMART_INTERFACE_H_ */
