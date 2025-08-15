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
* @file		CMetaImpl_SmartFilter.h
* @brief		
* @author	sk.sk.kim
* @date		2012/07/20 - greatjp ADE_MetaImplg_SmartArt.h
			2013/02/07 - √ æ»
*******************************************************************************/

#ifndef _ADE_METAIMPL_SMARTFILTER_H_
#define _ADE_METAIMPL_SMARTFILTER_H_


#include <ADE_MetaData.h>


class CMetaImpl_SmartFilter : public CMetaData
{
	private:
		unsigned char* m_MetaData;
		static CMetaImpl_SmartFilter* m_pInstance;

		int m_BufPtr;
		
	public:
		static CMetaImpl_SmartFilter* GetInstance(void);

		CMetaImpl_SmartFilter();
		~CMetaImpl_SmartFilter();
		void setMetaData();
		void ResetBuffer();
		void ClearBuffer();
		unsigned char* getMetaData();
		int AddData(unsigned char* ptr, int byte);
};

#endif

