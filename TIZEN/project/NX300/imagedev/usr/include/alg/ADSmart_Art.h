/******************************************************************************/
/**
* @file		ADSmart_Art.h
* @brief		Smart art class definition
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
#ifndef _ADSMART_ART_H_
#define  _ADSMART_ART_H_

//#include "ADSmart_Common.h"
#include "ADSmart_Interface.h"


/**
* @brief		SmartArt 알고리즘을 처리
* @fn		CSmartArt
* @author	greatjp
* @note
*/
class CSmartArt
{
	private:
		static CSmartArt* m_pInstance;
		ADSMART_COMDATA m_sADSmartData;					//20120413 HOYIM :: Smart Art 에서 사용하는 공용 데이터
		ADSMART_ART_IMAGE_PROCESS m_sADSmartArtImageProcessing;

	private:
		int MainControl(void);
		void ReadyControl(void);
		int Art_Initialize(void);		
		void Initialize(void);
		int ArtMain(void);
		int SetImageProcess(void);
		void SetCapCountNum(void);
		void SetRawCapNum(int Cnt);
		
		virtual int DetectPortrait(void);
		virtual int DecideCategory(void);
		virtual int DecideImageProcessMotion(void);
		virtual int DecideImageProcessBeautifulNight(void);
		virtual int DecideImageProcessMoodBacklight(void);
		virtual int DecideImageProcessMoodWhite(void);
		virtual int DecideImageProcessSensitiveLandscape(void);
		virtual int DecideImageProcessRomanticSunset(void);
		virtual int DecideImageProcessBeautyPortrait(void);
		virtual int DecideImageProcessBeautifulScenery(void);
		virtual int DecideImageProcessCloseup(void);
		virtual int DecideImageProcessNormal(void);		

		virtual void SetControlImageProcessingContinuousShot(int shot_num);
		virtual void SetControlImageProcessingBeautyPortraitTone(int beauty_level);
		virtual void SetControlImageProcessingBeautyPortraitRetouch(int beauty_level);
		virtual void SetControlImageProcessingLensEffect(ADSMART_ART_LENSEFFECT selected_effect);
		virtual void SetControlImageProcessingCCMatrix(ADSMART_ART_CCMatrix selected_cc);
		virtual void SetControlImageProcessingContrast(int cont_level);
		virtual void SetControlImageProcessingSaturation(int sat_level);
		virtual void SetControlImageProcessingSharpness(int sharp_level);
		virtual void SetControlImageProcessingExposure(int exp_level);
		virtual void SetControlImageProcessingColorTemperature(int ct_level);
		virtual void SetControlImageProcessingShutter(int tvalue);
		virtual void SetControlImageProcessingAperture(int fn_level);
		virtual void SetControlImageProcessingSelectiveColor(ADSMART_SELECTIVECOLOR color_value);
		virtual void SetImageProcessingBeautyShotState(void);
		virtual void SetImageProcessingLensEffectState(void);
		virtual void SetImageProcessingContinuousState(void);
		virtual void SetImageProcessingHDRState(void);
		virtual void SetImageProcessingHDRArtState(void);
		virtual void SetImageProcessingLLSState(void);
		virtual void SetImageProcessingShutterState(void);
		virtual void SetImageProcessingApertureState(void);
		virtual void SetImageProcessingContrastState(void);
		virtual void SetImageProcessingSaturationState(void);
		virtual void SetImageProcessingSharpnessState(void);
		virtual void SetImageProcessingCCMState(void);
		virtual void SetImageProcessingExposureState(void);
		virtual void SetImageProcessingColorTemperatureState(void);
		virtual void SetImageProcessingEffectiveRange(void);

	public:
		CSmartArt() {};
		~CSmartArt() {};

		void InitArt();
		static CSmartArt* GetInstance(void);

		void StartFunction(void);
		void EndControl(void);
		short GetCurrentCategory(void);
		ADSMART_ART_CONTROL_STATE GetImageProcessingStates(void);
		ADSMART_ART_CONTROL_LEVEL GetImageProcessingValues(void);
};

#endif
