/******************************************************************************/
/**
* <B><I>
* Copyright 2013 by DSC R&D Group, SEC, Co., LTD.,<br>
* 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyungki-Do, Korea. All rights reserved.<br>
* <br>This software is the confidential and proprietary information of SEC, Co., LTD.
*  ("Confidential Information").<br>
* You shall not disclose such Confidential Information and shall use it only in
* accordance with the terms of the license agreement you entered into with Samsung.
* <br><br></I></B>
*
* @file		CSmartFilter_Repeater.h
* @brief		
* @author	sk.sk.kim
* @date		2012/08/30 - greatjp ADSmart_ArtRepeater.h
			2013/02/07 - 초안
*******************************************************************************/

#ifndef _CSMARTFILTER_REPEATER_H_
#define  _CSMARTFILTER_REPEATER_H_

#include <ADE_Image.h>

#include "ADE_Common.h"
#include "CMetaImpl_SmartFilter.h"


/**
* @brief		Smartfilter metadata 저장 Class
* @fn		CSmartFilterRepeater
* @author	sk.sk.kim
* @note
*/
class CSmartFilter_Repeater
{
	private:
		int m_SmartFilterStatus;
		eADE_MODE mode_SmartFilter;
		char effect_name[16];
		sADEImgSize src;
		int srcIsRotated;
		static CSmartFilter_Repeater* m_pInstance;
		
		CSmartFilter_Repeater() {};
		~CSmartFilter_Repeater() {};		

				
	public:
		static CSmartFilter_Repeater* GetInstance(void);
		
		void SetSmartFilterStatus(int status);
		void SetSmartFilterMode(eADE_MODE mode);
		void SetSmartFilterName(char* name);
		void SetSmartFilterImageSize(sADEImgSize imgSize);
		void SetSmartFilterImageIsRotated(int isRotated);

		int GetSmartFilterStatus(void);
		eADE_MODE GetSmartFilterMode(void);
		void GetSmartFilterName(char* data_name);
		sADEImgSize GetSmartFilterImageSize(void);
		int GetSmartFilterImageIsRotated(void);
		
};

#endif

