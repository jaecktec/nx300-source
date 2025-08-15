/******************************************************************************/
/**
* @file		ADE_MetaData.h
* @brief		Custom Varible and Function Definitions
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
* @date		2012/10/08 Moved from SmartArt package
*******************************************************************************/
#ifndef _ADE_METADATA_H_
#define  _ADE_METADATA_H_
#include "ADE_def.h"

#define METADATA_SIZE			512
#define SMARTART_SIZE			300
#define SMARTFILTER_SIZE		80
#define SELECTIVECOLOR_SIZE	40

#define SMARTART_OFFSET		0
#define SMARTFILTER_OFFSET		SMARTART_OFFSET + SMARTART_SIZE
#define SELECTIVECOLOR_OFFSET	SMARTFILTER_OFFSET + SMARTFILTER_SIZE


class CMetaData
{
	private:
		unsigned char* m_MetaData;
		
	public:
		CMetaData() {};
		~CMetaData() {};		
		virtual void setMetaData();
		virtual void ResetBuffer();
		virtual void ClearBuffer();
		virtual unsigned char* getMetaData();  
};

class CMetaDataFactory
{
	public:
		CMetaDataFactory() {};
		~CMetaDataFactory() {};		
		//CMetaData *getinstance(int type) {};
};

class CMetaDataHandler : public CMetaDataFactory
{
	public:
		CMetaDataHandler() {};
		~CMetaDataHandler() {};		
		CMetaData *gethandler(int type);
};

#endif 

