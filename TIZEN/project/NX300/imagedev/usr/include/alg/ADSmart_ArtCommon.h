/**
 * @file    ADSmart_ArtCommon.h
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


#ifndef	_ADSMART_ART_COMMON_H_
#define	_ADSMART_ART_COMMON_H_

/************************************************************************************/
// Include
/************************************************************************************/


/************************************************************************************/
// Define
/************************************************************************************/
//#define ADSMART_ART_DISPLAY
#undef ADSMART_ART_DISPLAY

/************************************************************************************/
// Structures
/************************************************************************************/



/**			
   * @brief	Smart Art Error		
   * @author	Yim Hyunock 		
   */			
typedef enum				
{				
	ADSMART_ART_ERR_NO	= 	0,	
	ADSMART_ART_ERR_GET_NEEDEDFACTOR		=	-1,	
	ADSMART_ART_ERR_SET_PROCESS_BEAUTYPORTRAIT	=	-2,	
	ADSMART_ART_ERR_SET_PROCESS_SENSITIVELANDSCAPE		=	-3,
	ADSMART_ART_ERR_SET_PROCESS_ROMANTICSUNSET	=	-4,
	ADSMART_ART_ERR_SET_PROCESS_MOODWHITE 		=	-5,
	ADSMART_ART_ERR_SET_PROCESS_MOODBACKLIGHT	= -6,	
	ADSMART_ART_ERR_SET_PROCESS_BEAUTIFULNIGHT		=	-7,
	ADSMART_ART_ERR_SET_PROCESS_BEAUTIFULSCENARY	=	-8,
	ADSMART_ART_ERR_SET_PROCESS_CLOSEUP			=	-9,
	ADSMART_ART_ERR_SET_PROCESS_MOTION			=	-10,
	ADSMART_ART_ERR_SET_PROCESS_NORMAL		=	-11
}ADSMART_ART_ERROR;		

/**			
   * @brief	Selected Image Process for Smart Art 	
   * @author	Yim Hyunock 		
   */			
typedef enum				
{				
	ADSMART_ART_SELECTED_PROCESS_ONE		=	1,	
	ADSMART_ART_SELECTED_PROCESS_TWO		=	2,	
	ADSMART_ART_SELECTED_PROCESS_THREE	=	3,
	ADSMART_ART_SELECTED_PROCESS_FOUR		=	4,
	ADSMART_ART_SELECTED_PROCESS_FIVE		=	5	
}ADSMART_ART_SELECTED_PROCESS;	

/**			
   * @brief	ADSMART_ART_CONTROL_IMAGE		
   * @author	Yim Hyunock 		
   */			
typedef enum				
{				
	ADSMART_ART_CONTROL_NORMAL		=0,	
	ADSMART_ART_CONTROL_BEAUTYSHOT=	1,
	ADSMART_ART_CONTROL_LENSEFFECT	=	2,
	ADSMART_ART_CONTROL_CONTSHOT	=	3,	
	ADSMART_ART_CONTROL_HDR			=	4,	
	ADSMART_ART_CONTROL_HDRART		=	5,
	ADSMART_ART_CONTROL_LLS		=	6,	
	ADSMART_ART_CONTROL_SHUTTER	=	7,
	ADSMART_ART_CONTROL_APERTURE	=	8,
	ADSMART_ART_CONTROL_CONTRAST	=	9,
	ADSMART_ART_CONTROL_SHARPNESS	=	10,
	ADSMART_ART_CONTROL_SATURATION				=	11,
	ADSMART_ART_CONTROL_CCM	=	12
}ADSMART_ART_CONTROL_IMAGE;		

/************************************************************************************/
// Global Variable  Declaration
/************************************************************************************/


/************************************************************************************/
// External Variable Declaration
/************************************************************************************/


/************************************************************************************/
// Function Prototype Declaration
/************************************************************************************/
int ADSmart_Art_DecideImageProcessMotion(void);
int ADSmart_Art_DecideImageProcessBeautifulNight(void);
int ADSmart_Art_DecideImageProcessMoodBacklight(void);
int ADSmart_Art_DecideImageProcessMoodWhite(void);
int ADSmart_Art_DecideImageProcessSensitiveLandscape(void);
int ADSmart_Art_DecideImageProcessRomanticSunset(void);
int ADSmart_Art_DecideImageProcessBeautyPortrait(void);
int ADSmart_Art_DecideImageProcessBeautifulScenery(void);
int ADSmart_Art_DecideImageProcessCloseup(void);
int ADSmart_Art_DecideImageProcessNormal(void);


/************************************************************************************/
// External Function Declaration
/************************************************************************************/

#endif  /*_ADSMART_ART_COMMON_H_ */
