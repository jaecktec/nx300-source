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
* @file		CSelectiveColor_Repeater.h
* @brief		
* @author	sk.sk.kim
* @date		2012/08/30 - greatjp ADSmart_ArtRepeater.h
			2013/02/07 - 초안
*******************************************************************************/

#ifndef _CSELCOLOR_REPEATER_H_
#define  _CSELCOLOR_REPEATER_H_

#include <ADE_Image.h>

#include "ADE_SelectiveColor_Interface.h"
#include "CMetaImpl_SelectiveColor.h"


/**
* @brief		Selective Color metadata 저장 Class
* @fn		CSelectiveColorRepeater
* @author	sk.sk.kim
* @note
*/
class CSelectiveColor_Repeater
{
	private:
		int m_SelColorStatus;
		eADE_SELCOLOR_MODE mode_SelColor;
		char effect_name[8];
		sADEImgSize src;
		int srcIsRotated;
		static CSelectiveColor_Repeater* m_pInstance;
		
		CSelectiveColor_Repeater() {};
		~CSelectiveColor_Repeater() {};		

				
	public:
		static CSelectiveColor_Repeater* GetInstance(void);
		
		void SetSelColorStatus(int status);
		void SetSelColorMode(eADE_SELCOLOR_MODE mode);
		void SetSelColorName(char* name);
		void SetSelColorImageSize(sADEImgSize imgSize);
		void SetSelColorImageIsRotated(int isRotated);

		int GetSelColorStatus(void);
		eADE_SELCOLOR_MODE GetSelColorMode(void);
		void GetSelColorName(char* data_name);
		sADEImgSize GetSelColorImageSize(void);
		int GetSelColorImageIsRotated(void);
		
};

#endif

