/******************************************************************************/
/**
* @file		ADSmart_ArtRepeater.h
* @brief		Smart art data interfaces
* @Copyright 
* <B><I>
* Copyright 2011 by DSC R&D Group, SEC, Co., LTD.,<br>
* 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyungki-Do, Korea. All rights reserved.<br>
* <br>This software is the confidential and proprietary information of SEC, Co., LTD.
*  ("Confidential Information").<br>
* You shall not disclose such Confidential Information and shall use it only in
* accordance with the terms of the license agreement you entered into with Samsung.
* <br><br></I></B>
* 
* @author	greatjp
* @date		2012/08/30 Draft
*******************************************************************************/
#ifndef _ADSMART_ARTREPEATER_H_
#define  _ADSMART_ARTREPEATER_H_

#include "ADSmart_Common.h"

/**
* @brief		SmartArt를 처리하기 위해 필요한 데이터를 Capture로 부터 전달 받음
* @fn		CSmartArtRepeater
* @author	greatjp
* @note
*/
class CSmartArtRepeater
{
	private:
		int m_SmartArtFuncStatus;
		static CSmartArtRepeater* m_pInstance;
		ADSMART_SCENE_INFO m_sADSmartSceneInfo;						/* Scene Detect Information :: current scene values - main, sub */
		ADSMART_FD_INFO m_sADSmartFDInfo;								/* Face Detect Information */
		ADSMART_AE_INFO m_sADSmartAEInfo;								/* AE Information */
		ADSMART_AWB_INFO m_sADSmartAWBInfo;							/* AWB Information */
		ADSMART_COLOR_INFO m_sADSmartCOLORInfo;						/* SmartArt Color Info */
		int m_sADSmartAFInfo;											/* AF Info */
		int m_sADSmartLEVELMETERInfo;									/* Level Meter Info */
		ADSMART_EFFECTIVE_RANGE_INFO m_sADSmartEffectiveRangeInfo;	/* Effective Range Information */
		ADSMART_FUNC_EXIST_INFO m_sADSmartFuncExistenceInfo;			/* (IP)Function Existence Information */
		CSmartArtRepeater() {};
		~CSmartArtRepeater() {};		
	public:
		static CSmartArtRepeater* GetInstance(void);


		void SetSmartArtStatus(int status);
		void SetCurrentSceneStatus(ADSMART_SCENE_INFO scene_info);
		void SetFDInfo(ADSMART_FD_INFO fd_info);
		void SetAEInfo(ADSMART_AE_INFO ae_info);
		void SetAWBInfo(ADSMART_AWB_INFO awb_info);
		void SetColorInfo(ADSMART_COLOR_INFO color_info);
		void SetAFInfo(int af_info);
		void SetLevelMeterInfo(int levelmeter_info);
		void SetEffectiveRangeInfo(ADSMART_EFFECTIVE_RANGE_INFO effective_range);
		void SetExistenceFunc(ADSMART_FUNC_EXIST_INFO exist_info);

		int GetSmartArtStatus(void);
		ADSMART_SCENE_INFO GetCurrentSceneStatus(void);
		ADSMART_FD_INFO GetFDInfo(void);
		ADSMART_AE_INFO GetAEInfo(void);
		ADSMART_AWB_INFO GetAWBInfo(void);
		ADSMART_COLOR_INFO GetCOLORInfo(void);
		int GetAFInfo(void);
		int GetLevelMeterInfo(void);
		ADSMART_EFFECTIVE_RANGE_INFO GetEffectiveRangeInfo(void);
		ADSMART_FUNC_EXIST_INFO GetExistenceFunc(void);
		int DetectPortrait(void);
		int GetLValue(void);
		int GetExistenceLLS(void);
		int GetExistenceHDR(void);
		int GetExistenceBeautyShot(void);
		int GetExistenceLevelMeter(void);
};

#endif

