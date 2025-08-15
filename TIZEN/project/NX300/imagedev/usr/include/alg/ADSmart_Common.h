/**
 * @file    ADSmart_Common.h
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

#ifndef	_ADSMART_COMMON_H_
#define	_ADSMART_COMMON_H_

/************************************************************************************/
// Include
/************************************************************************************/
#include "ADSmart_ProjectDefine.h"

/************************************************************************************/
// Define
/************************************************************************************/
#define ADSMART_LIMIT(var,min,max)  (var) = ((var) <= (min)) ? (min) : \
                                    (((var) > (max)) ? (max) : (var))		//20120409 HOYIM 

#define ADSMART_MIN(a, b) ( (a) < (b) ? (a) : (b) )    	//20120409 HOYIM 
#define ADSMART_MAX(a, b) ( (a) > (b) ? (a) : (b) )	

#define ADSMART_POSITVIE(x)	 ( x <0 ? 0 : x )			//20120409 HOYIM 
#define ADSMART_ABS(val) ((val<0) ? -(val) : val)	//20120409 HOYIM 
	
#define ADSMART_NOT_DETECTED	0
#define ADSMART_DETECTED	1				//20120420 HOYIM 

#define ADSMART_DISABLE	0				//20120524 HOYIM 
#define ADSMART_ENABLE		1
#define ADSMART_ENABLE_CONVERSE	-1		// 20120530 HOYIM 

/* 20120406 HOYIM :: Smart Art 기능 상태- spec.에 의해 Art 기능 초기화를 Off 로 갈지 On으로 갈지 정해야함.  */	
#define ADSMART_ART_OFF		0		// Smart Art Off 상태
#define ADSMART_ART_ON		1		// Smart Art On 상태 :: 현재 초기 셋팅 상태 

/* 20120406 HOYIM :: Smart Art 에서 사용하는 Function의 존재 유/무   */	
#define ADSMART_FUNC_NOT_EXIST 0		// 해당 Function 이 없는 경우 
#define ADSMART_FUNC_EXIST	1		// 해당 Function이 揚獵?경우 

#ifndef NULL
#define NULL 0
#endif
/************************************************************************************/
// Structures
/************************************************************************************/

/**
   * @brief	Effect Level for Smart Art 	
   * @author	Ahn Eunsun	
*/
typedef enum				
{
	ADSMART_ART_LEVEL_0   =     0,
	ADSMART_ART_LEVEL_1	=	1,
	ADSMART_ART_LEVEL_2	=	2,
	ADSMART_ART_LEVEL_3	=	3,
	ADSMART_ART_LEVEL_4	=	4,
	ADSMART_ART_LEVEL_5	=	5,
	ADSMART_ART_LEVEL_6	=	6,
	ADSMART_ART_LEVEL_7	=	7,
	ADSMART_ART_LEVEL_8	=	8
}ADSMART_ART_LEVEL;
/**			
   * @brief	Lens Effect for Smart Art 	
   * @author	Yim Hyunock 		
   */			
typedef enum				
{				
	ADSMART_ART_LENSEFFECT_NONE	=	0,
	ADSMART_ART_LENSEFFECT_SOFTFOCUS		= 	1,	
	ADSMART_ART_LENSEFFECT_VINTAGE			=	2,	
	ADSMART_ART_LENSEFFECT_CROSSFILTER		=	3,	
	ADSMART_ART_LENSEFFECT_LOMO			=	4,
	ADSMART_ART_LENSEFFECT_SKETCHBOOK		=	5,
	ADSMART_ART_LENSEFFECT_VIVID			=	6,
	ADSMART_ART_LENSEFFECT_MINIATURE		=	7,
	ADSMART_ART_LENSEFFECT_SELECTIVECOLOR	=	8
}ADSMART_ART_LENSEFFECT;	


typedef enum				
{				
	ADSMART_NOCOLOR	= 	0,	
	ADSMART_RED		=	1,	
	ADSMART_GREEN		=	2,	
	ADSMART_BLUE		=	3,	
	ADSMART_YELLOW	=	4
}ADSMART_SELECTIVECOLOR;

/**
   * @struct	_ADS_COLOR_INFO_
   * @brief	color Info.
   * @author	Yim Hyunock
   */
typedef enum _ADSMART_COLOR_
{
	ADSMART_COLOR_RED,
	ADSMART_COLOR_YELLOW,
	ADSMART_COLOR_GREEN,
	ADSMART_COLOR_BLUE,
	ADSMART_COLOR_VIOLET,
	ADSMART_COLOR_ETC,
	NUM_OF_ADSMART_COLOR
}ADSMART_COLOR;				

/**			
   * @brief	CCMatrix for Smart Art 	
   * @author	Yim Hyunock 		
   */	
typedef enum
{
	ADSMART_ART_CCM_NORMAL	=	0,	//Normal
	ADSMART_ART_CCM_1		=	1,	//Classic
	ADSMART_ART_CCM_2		=	2,	//Calm
	ADSMART_ART_CCM_3		=	3,	//Forest
	ADSMART_ART_CCM_4		=	4,	//Vivid
	ADSMART_ART_CCM_5		=	5	//Retro
}ADSMART_ART_CCMatrix;

/**			
   * @brief	CCMatrix for Smart Art 	
   * @author	Yim Hyunock 		
   */	
typedef enum
{
	ADSMART_ART_CT_NORMAL	=	0,	
	ADSMART_ART_CT_1		=	1,	
	ADSMART_ART_CT_2		=	2,	
	ADSMART_ART_CT_3		=	3,	
	ADSMART_ART_CT_4		=	4,	
	ADSMART_ART_CT_5		=	5
}ADSMART_ART_ColorTemperature;

/**
   * @struct	ADSMART_KELVIN
   * @brief	
   * @author	Yim Hyunock
   */
typedef enum
{
	ADSMART_KELVIN_NORMAL=0	,
	ADSMART_KELVIN_2500	,
	ADSMART_KELVIN_2600	,
	ADSMART_KELVIN_2700	,
	ADSMART_KELVIN_2800	,
	ADSMART_KELVIN_2900	,
	ADSMART_KELVIN_3000	,
	ADSMART_KELVIN_3100	,
	ADSMART_KELVIN_3200	,
	ADSMART_KELVIN_3300	,
	ADSMART_KELVIN_3400	,
	ADSMART_KELVIN_3500	,
	ADSMART_KELVIN_3600	,
	ADSMART_KELVIN_3700	,
	ADSMART_KELVIN_3800	,
	ADSMART_KELVIN_3900	,
	ADSMART_KELVIN_4000	,
	ADSMART_KELVIN_4100	,
	ADSMART_KELVIN_4200	,
	ADSMART_KELVIN_4300	,
	ADSMART_KELVIN_4400	,
	ADSMART_KELVIN_4500	,
	ADSMART_KELVIN_4600	,
	ADSMART_KELVIN_4700	,
	ADSMART_KELVIN_4800	,
	ADSMART_KELVIN_4900	,
	ADSMART_KELVIN_5000	,
	ADSMART_KELVIN_5100	,
	ADSMART_KELVIN_5200	,
	ADSMART_KELVIN_5300	,
	ADSMART_KELVIN_5400	,
	ADSMART_KELVIN_5500	,
	ADSMART_KELVIN_5600	,
	ADSMART_KELVIN_5700	,
	ADSMART_KELVIN_5800	,
	ADSMART_KELVIN_5900	,
	ADSMART_KELVIN_6000	,
	ADSMART_KELVIN_6100	,
	ADSMART_KELVIN_6200	,
	ADSMART_KELVIN_6300	,
	ADSMART_KELVIN_6400	,
	ADSMART_KELVIN_6500	,
	ADSMART_KELVIN_6600	,
	ADSMART_KELVIN_6700	,
	ADSMART_KELVIN_6800	,
	ADSMART_KELVIN_6900	,
	ADSMART_KELVIN_7000	,
	ADSMART_KELVIN_7100	,
	ADSMART_KELVIN_7200	,
	ADSMART_KELVIN_7300	,
	ADSMART_KELVIN_7400	,
	ADSMART_KELVIN_7500	,
	ADSMART_KELVIN_7600	,
	ADSMART_KELVIN_7700	,
	ADSMART_KELVIN_7800	,
	ADSMART_KELVIN_7900	,
	ADSMART_KELVIN_8000	,
	ADSMART_KELVIN_8100	,
	ADSMART_KELVIN_8200	,
	ADSMART_KELVIN_8300	,
	ADSMART_KELVIN_8400	,
	ADSMART_KELVIN_8500	,
	ADSMART_KELVIN_8600	,
	ADSMART_KELVIN_8700	,
	ADSMART_KELVIN_8800	,
	ADSMART_KELVIN_8900	,
	ADSMART_KELVIN_9000	,
	ADSMART_KELVIN_9100	,
	ADSMART_KELVIN_9200	,
	ADSMART_KELVIN_9300	,
	ADSMART_KELVIN_9400	,
	ADSMART_KELVIN_9500	,
	ADSMART_KELVIN_9600	,
	ADSMART_KELVIN_9700	,
	ADSMART_KELVIN_9800	,
	ADSMART_KELVIN_9900	,
	ADSMART_KELVIN_10000	
}ADSMART_KELVIN; 

/**
   * @struct	_ADSMART_CATEGORY
   * @brief	Smart Art, Manual를 위한 카테고리 분류
   * @author	Yim Hyunock
   */
typedef enum _ADSMART_CATEGORY
{
	ADSMART_NONE,								// 0
	ADSMART_BEAUTY_PORTRAIT,					// 1
	ADSMART_SENSITIVE_LANDSCAPE,			// 2
	ADSMART_ROMANTIC_SUNSET,				// 3
	ADSMART_MOOD_WHITE,		 				// 4
	ADSMART_MOOD_BACKLIGHT,					// 5
	ADSMART_BEAUTIFUL_NIGHT,					// 6
	ADSMART_BEAUTIFUL_SCENARY,				// 7
	ADSMART_CLOSEUP,							// 8
	ADSMART_MOTION,							// 9
	ADSMART_NORMAL,							// 10
	NUM_OF_SMART_CATEGORY					// 11
}ADSMART_CATEGORY;

/**
   * @struct	ADSMART_ART_CONTROL_STATE
   * @brief	
   * @author	Yim Hyunock
*/
typedef struct
{
	int beautyshot_state;
	int lenseffect_state;
	int contshot_state;
	int HDR_state;
	int HDRART_state;
	int LLS_state;
	int shutter_state;
	int aperture_state;
	int contrast_state;
	int sharpness_state;
	int saturation_state;
	int ccm_state;
	int exposure_state;
	int colortemperature_state;
 }ADSMART_ART_CONTROL_STATE;

/**
   * @struct	ADSMART_ART_CONTROL_LEVEL
   * @brief	
   * @author	Yim Hyunock
*/
typedef struct
{
	int beautyTone_value;		//20120604 HOYIM :: Smart Art Beauty Portrait 처리 
	int beautyRetouch_value;
	ADSMART_ART_LENSEFFECT lensEffect_value;	// 20120502 HOYIM :: Smart Art Lens Effect 처리  모드
	ADSMART_SELECTIVECOLOR selectivecolor_value;
	int contShot_value;
	int shutter_value;
	int aperture_value;		// 20120509 HOYIM :: Smart Art CCMatrix 처리 
	int contrast_value;
	int saturation_value;
	int sharpness_value;
	ADSMART_ART_CCMatrix ccm_value;
	int exposure_value;
	int colortemperature_value;
	int rawcapture_value;
 }ADSMART_ART_CONTROL_LEVEL;	

/**
   * @struct	ADSMART_ART_IMAGE_PROCESS
   * @brief	Smart Art 처리부 상태 값  
   * @author	Yim Hyunock
*/
typedef struct
{
	int CaptureNum;
	ADSMART_ART_CONTROL_STATE CurrentState;
	ADSMART_ART_CONTROL_LEVEL ControlLevel;
 }ADSMART_ART_IMAGE_PROCESS;

/**
   * @struct	ADSMART_SCENE
   * @brief	Smart Auto에서 판단한 장면 값 
   * @author	Yim Hyunock
   */
typedef struct
{
	int main_detected;			/* main scene value */
	int sub_detected;				/* sub scene value */
}ADSMART_SCENE_INFO;		// 20120413 HOYIM :: SmartArt 에서 사용하는 공용 데이터 

/**
   * @struct	ADSMART_FD
   * @brief	FD 관련 데이터 
   * @author	Yim Hyunock
   */
typedef struct
{
	short  enable;		/* Face Detected Flag 0: No Detect, 1: Detected */
	short  pos_X;			/* Face Detect X Position / 1024 */
	short  pos_Y;  		/* Face Detect Y Position / 1024 */
	short  size_X;		/* Face Detect X Size / 1024 */
	short  size_Y; 	 	/* Face Detect Y Size / 1024 */
	short  ave_Y; 	 	/* Y(Luminance) Value in Face Rectangle */
}ADSMART_FD_INFO;		// 20120413 HOYIM :: SmartArt 에서 사용하는 공용 데이터 

/**
   * @struct	ADSMART_AE_INFO
   * @brief	AE 관련 데이터 
   * @author	Yim Hyunock
   */
typedef struct
{
	int cap_Avalue;				
	int cap_Tvalue;			
	int cap_Svalue;
	int current_LV;						
}ADSMART_AE_INFO;		// 20120413 HOYIM :: SmartArt 에서 사용하는 공용 데이터 

/**
   * @struct	ADSMART_AWB_INFO
   * @brief	AWB 관련 데이터 
   * @author	Yim Hyunock
   */
typedef struct
{
	int cap_rgain;
	int cap_ggain;
	int cap_bgain;
}ADSMART_AWB_INFO;		// 20120413 HOYIM :: SmartArt 에서 사용하는 공용 데이터 

/**			
   * @struct	ADSMART_COLOR_INFO
   * @brief	Color 관련 데이터 
   * @author	Ahn Eunsun
   */
typedef struct
{
	int color_detectResult;
	int color_detectProb;
	int color_Index;
}ADSMART_COLOR_INFO;		// 20121207 ESAHN :: SmartArt 에서 사용하는 공용 데이터 

/**			
   * @brief	Smart Art & Manual State
   * @author	Yim Hyunock 		
   */			
typedef enum				
{				
	ADSMART_NO		= 	0,	
	ADSMART_ART		=	1,	
	ADSMART_MANUAL	=	2
}ADSMART_STATE;	

/**
   * @struct	ADSMART_EFFECTIVE_RANGE_INFO
   * @brief	유효한 범위 체크 위함.  
   * @author	Yim Hyunock
   */
typedef struct
{
	int contshot_num;
	int face_tone_min;
	int face_tone_max;
	int face_retouch_min;
	int face_retouch_max;
	int aperture_min;
	int aperture_max;
	int shutter_min;
	int shutter_max;
	int contrast_min;
	int contrast_max;
	int sharpness_min;
	int sharpness_max;
	int saturation_min;
	int saturation_max;
	int evc_min;
	int evc_max;
	int iso_min;
	int iso_max;
	int wb_min;
	int wb_max;
}ADSMART_EFFECTIVE_RANGE_INFO;		// 20120413 HOYIM :: SmartArt 에서 사용하는 공용 데이터 

/**
   * @struct	ADSMART_FUNC_EXIST_INFO
   * @brief	기능 유/무 체크 위함.
   * @author	Yim Hyunock
   */
typedef struct
{
	int HDR_FUNC;			// High Dynamic Range
	int HDRART_FUNC;		// High Dynamic Range Art
	int LLS_FUNC;			// Low Light Shot or MFNS
	int BeautyShot_FUNC;		// Beauty Shot
	int LevelMeter_FUNC;		// Level Meter Info.
}ADSMART_FUNC_EXIST_INFO;			// 20120809 HOYIM :: Smart Art에서 사용하는 공용 데이터 

/**			
   * @brief	Smart Art & Manual Error		
   * @author	Yim Hyunock 		
   */			
typedef enum				
{				
	ADSMART_ERR_NO	= 	0,	
	ADSMART_ERR_SYS_STATUS		=	-1,	
	ADSMART_ERR_PROCESS_LENSEFFECT		=	-2
}ADSMART_ERROR;		

/**			
   * @struct	ADSMART_DISTINCTION_TUNING_PARAM
   * @brief	Smart Art, Manual 판별부 세부 파라미터 튜닝 
   * @author	Yim Hyunock
*/
typedef struct
{
	short data0;
	short data1;
	short data2;
	short data3;
	short data4;
	short data5;
	short data6;
	short data7;
	short data8;
	short data9;
	short data10;
 }ADSMART_DISTINCTION_TUNING_PARAM;

/**
   * @struct	ADSMART_PROCESSING_TUNING_PARAM
   * @brief	Smart Art, Manual 처리부 세부 파라미터 튜닝 
   * @author	Yim Hyunock
*/
typedef struct
{
	short data0;
	short data1;
	short data2;
	int data3;
	int data4;
	int data5;
	int data6;
	int data7;
	int data8;
	int data9;
	short data10;
	int data11;
	short data12;
	short data13;
	short data14;
	short data15;
	short data16;
	short data17;
	short data18;
	short data19;
	short data20;
 }ADSMART_PROCESSING_TUNING_PARAM;

/**
   * @struct	ADSMART_SCENE
   * @brief	Smart Auto(Scene Detect)에서 현재 판단된 Scene값
   * @author	Yim Hyunock
   */
typedef enum
{
 ADSMART_SCENE_NORMAL,   //0
 ADSMART_SCENE_PORTRAIT,   // 1
 ADSMART_SCENE_NIGHT,    // 2
 ADSMART_SCENE_NIGHTPORTRAIT,   // 3
 ADSMART_SCENE_BL,      // 4
 ADSMART_SCENE_BLPORTRAIT,   //  5
 ADSMART_SCENE_MACRO,     //  6
 ADSMART_SCENE_WHITE,     //  7
 ADSMART_SCENE_LANDSCAPE,   // 8
 ADSMART_SCENE_TEXT,     // 9
 ADSMART_SCENE_BLSUNSET,    // 10
 ADSMART_SCENE_BLUESKY,    // 11
 ADSMART_SCENE_MACROPORTRAIT,  // 12
 ADSMART_SCENE_NATURALGREEN,   // 13
 ADSMART_SCENE_COLOR,     // 14
 ADSMART_SCENE_COLOR_HIDDEN,   //  15
 ADSMART_SCENE_TRIPOD,    //  16
 ADSMART_SCENE_ACTION,    //  17
 ADSMART_SCENE_FIREWORKS,   //  18
 ADSMART_SCENE_ACTIVELIGHT,  //  19
 ADSMART_SCENE_SPOTLIGHT,			//20
ADSMART_SCENE_SPOTLIGHTPORTRAIT,	//21
ADSMART_SCENE_SPOTLIGHTMACRO,		//22
ADSMART_SCENE_LOWLIGHT,				//23
 NUM_OF_SCENE_ADSMART
}ADSMART_SCENE;	

/**
   * @struct 	ADSMART_COMDATA
   * @brief	Smart Art 에서 사용하는 공용 데이터 
   * @author	Yim Hyunock
   */
typedef struct
{
	ADSMART_CATEGORY current_cagetogy;					/* current category */
	ADSMART_STATE CurrentState;				
	ADSMART_DISTINCTION_TUNING_PARAM	DistinctionParam;	/* Category Distinction Tuning Parameter */
	ADSMART_PROCESSING_TUNING_PARAM	ProcessParam;		/* Image Processing Tuning Parameter */
}ADSMART_COMDATA;		// 20120413 HOYIM :: SmartArt , Manual 에서 사용하는 공용 데이터 

/************************************************************************************/
// Global Variable  Declaration
/************************************************************************************/

/************************************************************************************/
// External Variable Declaration
/************************************************************************************/


/************************************************************************************/
// Function Prototype Declaration
/************************************************************************************/
int ADSmart_GetMiddlePoint(int nCount, ...);
void ADSmart_GetDistinctionTuningParam(ADSMART_COMDATA* sADSmartData);
void ADSmart_GetProcessingTuningParam(ADSMART_COMDATA* sADSmartData);
int ADSmart_MakeRandomSelection(int num);
int ADSmart_MakeRandomSelectionByPriority(int num);
int ADSmart_ConvertColorTempIndex(int kelvin);

/************************************************************************************/
// External Function Declaration
/************************************************************************************/

#endif  /*_ADSMART_COMMON_H_ */
