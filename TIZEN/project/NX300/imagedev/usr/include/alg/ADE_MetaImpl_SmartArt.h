/******************************************************************************/
/**
* @file		ADE_MetaImplg_SmartArt.h
* @brief		Meta data save implement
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
* @date		2012/07/20 Draft
*******************************************************************************/
#ifndef _ADE_METAIMPL_SMARTART_H_
#define _ADE_METAIMPL_SMARTART_H_

#include <ADE_MetaData.h>
#include "ADSmart_ArtRepeater.h"
#include "ADSmart_Art.h"

class CMetaImpl_SmartArt : public CMetaData
{
	private:
		unsigned char* m_MetaData;
		static CMetaImpl_SmartArt* m_pInstance;

		int m_BufPtr;
		
	public:
		static CMetaImpl_SmartArt* GetInstance(void);

		CMetaImpl_SmartArt();
		~CMetaImpl_SmartArt();
		void setMetaData();
		void ResetBuffer();
		void ClearBuffer();
		unsigned char* getMetaData();
		int AddData(unsigned char* ptr, int byte);
};

#endif

