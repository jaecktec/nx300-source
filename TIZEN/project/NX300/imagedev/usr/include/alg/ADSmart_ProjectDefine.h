/**
 * @file    ADSmart_ProjectDefine.h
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


#ifndef	_ADSMART_PROJECTDEFINE_H_
#define	_ADSMART_PROJECTDEFINE_H_

/************************************************************************************/
// Include
/************************************************************************************/


/************************************************************************************/
// Define
/************************************************************************************/
/* 20120420 HOYIM DSP별  Definition */
#undef ADSMART_SAMSUNG_DRIMe3			
//#define ADSMART_SAMSUNG_DRIMe3	

//#undef ADSMART_SAMSUNG_DRIMe4
#define ADSMART_SAMSUNG_DRIMe4

//----------------------------------------------------------------------------------/
/* 20120420 HOYIM :: Smart Art , Manual 카테고리 판단부 튜닝 파라미터 셋팅 부분임.  */
#ifdef ADSMART_SAMSUNG_DRIMe3
#define ADSMART_DISTINCTION_PARAM0		100				// Beauty Portrait FSize_X Threshold : Default 100 
#define ADSMART_DISTINCTION_PARAM1		100				// Beauty Portrait FSize_Y Threshold : Default 100
#define ADSMART_DISTINCTION_PARAM2		5
#define ADSMART_DISTINCTION_PARAM3		0
#define ADSMART_DISTINCTION_PARAM4		0
#define ADSMART_DISTINCTION_PARAM5		0
#define ADSMART_DISTINCTION_PARAM6		0
#define ADSMART_DISTINCTION_PARAM7		0
#else
#define ADSMART_DISTINCTION_PARAM0		150//100				// Beauty Portrait FSize_X Threshold : Default 100 
#define ADSMART_DISTINCTION_PARAM1		250//150				// Beauty Portrait FSize_Y Threshold : Default 100
#define ADSMART_DISTINCTION_PARAM2		5
#define ADSMART_DISTINCTION_PARAM3		0
#define ADSMART_DISTINCTION_PARAM4		0
#define ADSMART_DISTINCTION_PARAM5		0
#define ADSMART_DISTINCTION_PARAM6		0
#define ADSMART_DISTINCTION_PARAM7		0
#endif

//----------------------------------------------------------------------------------/
/* 20120420 HOYIM :: Smart Art , Manual 카테고리 처리부 튜닝 파라미터 셋팅 부분임.  */
#ifdef ADSMART_SAMSUNG_DRIMe3
#define ADSMART_PROCESSING_PARAM0		3				// Beauty Face Tone Level : Default max.				
#define ADSMART_PROCESSING_PARAM1		3				// Beauty Face Retouch Level : Default max36	
#define ADSMART_PROCESSING_PARAM2		3				// continuous shot number.
#define ADSMART_PROCESSING_PARAM3		6				// sensitivelandscape color level 
#define ADSMART_PROCESSING_PARAM4		8				// sensitivelandscape sharpness level 
#define ADSMART_PROCESSING_PARAM5		6				// romanticsunset color level
#define ADSMART_PROCESSING_PARAM6		8				// romanticsunset contrast level
#define ADSMART_PROCESSING_PARAM7		6				// BeautifulScenery color level
#define ADSMART_PROCESSING_PARAM8		7				// closeup contrast level
#define ADSMART_PROCESSING_PARAM9		7				// closeup color level
#define ADSMART_PROCESSING_PARAM10		10				// closeup fnum.
#define ADSMART_PROCESSING_PARAM11		2				// beautiful night color level
#define ADSMART_PROCESSING_PARAM12		1				// Smart Art Cap. Num : Default 2. ( if not motion )
#define ADSMART_PROCESSING_PARAM13		8000			// romanticsunset kelvin
#define ADSMART_PROCESSING_PARAM14		1				// backlight level
#define ADSMART_PROCESSING_PARAM15		0
#define ADSMART_PROCESSING_PARAM16		0
#define ADSMART_PROCESSING_PARAM17		0
#define ADSMART_PROCESSING_PARAM18		0
#define ADSMART_PROCESSING_PARAM19		0
#define ADSMART_PROCESSING_PARAM20		0

#else
#define ADSMART_PROCESSING_PARAM0		3				// Beauty Face Tone Level : Default max.			
#define ADSMART_PROCESSING_PARAM1		3				// Beauty Face Retouch Level : Default max36	
#define ADSMART_PROCESSING_PARAM2		3				// continuous shot number.
#define ADSMART_PROCESSING_PARAM3		6				// sensitivelandscape color level  
#define ADSMART_PROCESSING_PARAM4		8				// sensitivelandscape sharpness level 
#define ADSMART_PROCESSING_PARAM5		6				// romanticsunset color level
#define ADSMART_PROCESSING_PARAM6		8				// romanticsunset contrast level
#define ADSMART_PROCESSING_PARAM7		6				// BeautifulScenery color level
#define ADSMART_PROCESSING_PARAM8		7				// closeup contrast level
#define ADSMART_PROCESSING_PARAM9		7				// closeup color level
#define ADSMART_PROCESSING_PARAM10		0x50			// closeup fnum.  // 18-55 lens기준  min=59, max=149
#define ADSMART_PROCESSING_PARAM11		2				// beautiful night color level
#define ADSMART_PROCESSING_PARAM12		1				// Smart Art Cap. Num : Default 2. ( if not motion )
#define ADSMART_PROCESSING_PARAM13		8000			// romanticsunset kelvin
#define ADSMART_PROCESSING_PARAM14		1				// backlight level
#define ADSMART_PROCESSING_PARAM15		0
#define ADSMART_PROCESSING_PARAM16		0
#define ADSMART_PROCESSING_PARAM17		0
#define ADSMART_PROCESSING_PARAM18		0
#define ADSMART_PROCESSING_PARAM19		0
#define ADSMART_PROCESSING_PARAM20		0

#endif


#endif  /*_ADSMART_PROJECTDEFINE_H_ */
