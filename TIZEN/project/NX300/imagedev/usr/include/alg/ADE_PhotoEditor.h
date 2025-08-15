/******************************************************************************/
/**
* @file		ADE_PhotoEditor.h
* @brief		Photo Editor unit functions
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
#ifndef _ADE_PHOTOEDITOR_H_
#define  _ADE_PHOTOEDITOR_H_

#include "ADE_Image.h"

#define _PHOTOEDITOR_DEBUG_
#ifdef _PHOTOEDITOR_DEBUG_
#define PRINTF(str, args...)  printf( str, ##args)
#else
#define PRINTF(str, args...)  
#endif

#ifndef NULL
#define NULL 0
#endif

class CPhotoEditor
{
	private:
		static CPhotoEditor* m_pInstance;
		ADE_Image m_pADEImgInfo;
		sADEImgSize m_ImgSize;
		sADEYccAddr m_SrcAddr;	
		sADEYccAddr m_DstAddr;
		sADEYccAddr m_Buffer1;	
		sADEYccAddr m_Buffer2;	

		int m_Rlevel, m_Glevel, m_Blevel;
		int m_Temperature;
		int m_Exposurelevel;
		int m_Hue;
		
	public:
		CPhotoEditor();
		CPhotoEditor(ADE_Image* pADEImgInfo);
		~CPhotoEditor();
	public:
		int SetImgInfo(ADE_Image* pADEImgInfo);
		int SetRGBGain(int Rlevel, int Glevel, int Blevel);
		int SetTemperature(int temperature);
		int SetExposure(int Exposurelevel);
		int SetHue(int Hue);
	public:
		static CPhotoEditor* GetInstance();
		virtual int AutoAdjustment();
		virtual int AdjustRGB();
		virtual int Temperature();
		virtual int Exposure();
		virtual int Hue();

};

#endif

