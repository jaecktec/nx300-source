///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) Samsung Electronics Co., LTD., All Rights Reserved.
//!@file				VersionInformation.h
//!@brief				System Version Information
//!@note				System Version Information<br>
//!					F/W, H/W (Board), ... etc. Version
//!@author			Peter Jun
//!@date				Modification<br>
//					2011/01/29	First Draft.<br>
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#ifndef __VersionInformation_h__
#define __VersionInformation_h__

#define CONFIG_NX300_PR3_BOARD
#define CONFIG_BOOT_TIME_CHECK

#ifdef CONFIG_BOOT_TIME_CHECK
	#if defined(CONFIG_PROJECT_NX300)
	#define SW_DBG_P0_HIGH()	*(volatile unsigned int *)(0x300683fc) |= 0x10;					// TP30 : GPIO_24(4)
	#define SW_DBG_P0_LOW()	*(volatile unsigned int *)(0x300683fc) &= 0xffffffef;			// TP30 : GPIO_24(4)
	#define SW_DBG_P1_HIGH()	*(volatile unsigned int *)(0x3005c3fc) |= 0x10;					// TP15 : GPIO_12(4)
	#define SW_DBG_P1_LOW()	*(volatile unsigned int *)(0x3005c3fc) &= 0xffffffef;			// TP15 : GPIO_12(4)
	#elif defined(CONFIG_PROJECT_NX2000)
	#define SW_DBG_P0_HIGH()	*(volatile unsigned int *)(0x300683fc) |= 0x10; 				// TP30 : GPIO_24(4)
	#define SW_DBG_P0_LOW() 	*(volatile unsigned int *)(0x300683fc) &= 0xffffffef;			// TP30 : GPIO_24(4)
	#define SW_DBG_P1_HIGH()
	#define SW_DBG_P1_LOW()
	#else
	#define SW_DBG_P0_HIGH()
	#define SW_DBG_P0_LOW()
	#define SW_DBG_P1_HIGH()
	#define SW_DBG_P1_LOW()
	#endif
#else
	#define SW_DBG_P0_HIGH()
	#define SW_DBG_P0_LOW()
	#define SW_DBG_P1_HIGH()
	#define SW_DBG_P1_LOW()
#endif


#ifdef CONFIG_PROJECT_NX2000
enum EBdVersion
{
	eBdVer_RSV  = -1,
	eBdVer_JIG = 0,
	eBdVer_DV1,
	eBdVer_DV2, 
	eBdVer_PV1,
	eBdVer_PV1B,
	eBdVer_PV2,
	eBdVer_Max
} EBrdVersion;

#else
enum EBdVersion
{
	eBdVer_RSV  = -1,
	eBdVer_DV4 = 0,
	eBdVer_DV5, 	
	eBdVer_PV1,
	eBdVer_PV2,
	eBdVer_PV3,
	eBdVer_PV4,
	eBdVer_PV5,
	eBdVer_PR1,
	eBdVer_PR1B,	
	eBdVer_PR2,	
	eBdVer_PR3, 
	eBdVer_Max
} EBrdVersion;
#endif

typedef union 
{
	unsigned char  byte;
	
	struct
	{
		unsigned char Minor	: 7;
		unsigned char Major	: 1;

	} bit;
	
} UFwVerInfo;


//--------------------------------------------------------------------------
//!@brief				Version Information Initialize
//!@note				Version Information Initialize
//--------------------------------------------------------------------------
void VersionInfo_Initialize();

//--------------------------------------------------------------------------
//!@brief				Get Board Version
//!@note				Get Board Version
//--------------------------------------------------------------------------
int GetBoardVersion();

//--------------------------------------------------------------------------
//!@brief				Get Board Version Name
//!@note				Get Board Version Name
//--------------------------------------------------------------------------
const char * GetBoardVersionName();

//--------------------------------------------------------------------------
//!@brief				Get IPL F/W  Version
//!@note				Get IPL F/W  Version
//--------------------------------------------------------------------------
UFwVerInfo GetIPLVersion();

//--------------------------------------------------------------------------
//!@brief				Get PNLBL F/W  Version
//!@note				Get PNLBL F/W  Version
//--------------------------------------------------------------------------
UFwVerInfo GetPNLBLVersion();


#endif		// __VersionInformation_h__

