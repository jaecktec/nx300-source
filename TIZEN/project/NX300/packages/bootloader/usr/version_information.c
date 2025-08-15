///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) Samsung Electronics Co., LTD., All Rights Reserved.
//!@file				VersionInformation.cpp
//!@brief				System Version Information
//!@note				System Version Information<br>
//!					F/W, H/W, ... etc.
//!@author			Peter Jun
//!@date				Modification<br>
//					2011/01/29	First Draft.<br>
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "version_information.h"

#include "typedef.h"
#include "BoardConfig.h"
#include "D4_RegAddr.h"
#include "board_primitive_api.h"
#include "common.h"
#include "params.h"
#include "config.h"
#include "memory.h"
#include "string_utils.h"
#include "bootloader_shell.h"
#include "board_primitive_api.h"
#include <drv/gpio.h>


static const char* g_pcnchBdVerJIG			= "JIG";
static const char* g_pcnchBdVerDV1			= "DV1";
static const char* g_pcnchBdVerDV2			= "DV2";
static const char* g_pcnchBdVerDV4			= "DV4";
static const char* g_pcnchBdVerDV5			= "DV5";
static const char* g_pcnchBdVerPV1			= "PV1";
static const char* g_pcnchBdVerPV1B		= "PV1B";
static const char* g_pcnchBdVerPV2			= "PV2";
static const char* g_pcnchBdVerPV3			= "PV3";
static const char* g_pcnchBdVerPV4			= "PV4";
static const char* g_pcnchBdVerPV5			= "PV5";
static const char* g_pcnchBdVerPR1			= "PR1";
static const char* g_pcnchBdVerPR1B		= "PR1B";
static const char* g_pcnchBdVerPR2			= "PR2";
static const char* g_pcnchBdVerPR3			= "PR3";
static const char* g_pcnchBdVerRSV			= "N/A";

enum EBdVersion g_eBoardVersion = eBdVer_RSV;
static UFwVerInfo g_uIPLVersion;
static UFwVerInfo g_uPNLBLVersion;

static int g_iInitialized = 0;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//--------------------------------------------------------------------------
//!@brief				Version Information Initialize
//!@note				Version Information Initialize
//--------------------------------------------------------------------------
void VersionInfo_Initialize(void)
{
	volatile unsigned int uiPortData;

	*(volatile unsigned int *)(0x3006a400) &= 0xfffffff8;
	uiPortData = *(volatile unsigned int *)(0x3006a3fc);

	//uart_puts(" >>>>>>>>>>>>>>>>>> Board Version :  ");
	//uart_put_dec_to_hex(uiPortData & 0x7);	
	//uart_puts(" >>>>>>>>>>>>>>>>>>\n");
	
#ifdef CONFIG_PROJECT_NX2000
	switch (uiPortData & 0x7)
	{
		case 2:
			g_eBoardVersion = eBdVer_JIG;
			break;

		case 3:
			g_eBoardVersion = eBdVer_DV1;
			break;

		case 4:
			g_eBoardVersion = eBdVer_DV2;
			break;

		case 5:
			g_eBoardVersion = eBdVer_PV1;
			break;

		case 6:
			g_eBoardVersion = eBdVer_PV1B;
			break;

		case 7:
			g_eBoardVersion = eBdVer_PV2;
			break;

		default:
			g_eBoardVersion = eBdVer_RSV;
			break;
	}
#else
	switch (uiPortData & 0x7)
	{
		case 0:
			#ifdef CONFIG_NX300_PR3_BOARD	
			g_eBoardVersion = eBdVer_PR3;
			#else
			g_eBoardVersion = eBdVer_PV1;		
			#endif
			break;
			
		case 1:
			g_eBoardVersion = eBdVer_PV2;
			break;

		case 2:
			g_eBoardVersion = eBdVer_PV3;			// Also DV2
			break;
			
		case 3:
			g_eBoardVersion = eBdVer_PV4;			// Also DV3
			break;
			
		case 4:
			g_eBoardVersion = eBdVer_PV5;			// Also DV4
			break;
			
		case 5:
			g_eBoardVersion = eBdVer_PR1;			// Aso DV5
			break;
			
		case 6:
			g_eBoardVersion = eBdVer_PR1B;
			break;

		case 7:
			g_eBoardVersion = eBdVer_PR2;
			break;
	
		default:
			g_eBoardVersion = eBdVer_RSV;
			break;
	}

#endif

	g_iInitialized = 1;

	
}



//--------------------------------------------------------------------------
//!@brief				Get Board Version
//!@note				Get Board Version
//--------------------------------------------------------------------------
int GetBoardVersion(void) 
{
	if(!g_iInitialized)
	{
		VersionInfo_Initialize();
	}

	return (int)g_eBoardVersion;
}

//--------------------------------------------------------------------------
//!@brief				Get Board Version Name
//!@note				Get Board Version Name
//--------------------------------------------------------------------------
const char * GetBoardVersionName(void) 
{
	if(!g_iInitialized)
	{
		VersionInfo_Initialize();
	}

#ifdef CONFIG_PROJECT_NX2000
	if(g_eBoardVersion == eBdVer_JIG)
	{
		return g_pcnchBdVerJIG;
	}
	else if(g_eBoardVersion == eBdVer_DV1)
	{
		return g_pcnchBdVerDV1;
	}
	else if(g_eBoardVersion == eBdVer_DV2)
	{
		return g_pcnchBdVerDV2;
	}
	else if(g_eBoardVersion == eBdVer_PV1)
	{
		return g_pcnchBdVerPV1;
	}
	else if(g_eBoardVersion == eBdVer_PV1B)
	{
		return g_pcnchBdVerPV1B;
	}
	else if(g_eBoardVersion == eBdVer_PV2)
	{
		return g_pcnchBdVerPV2;
	}
	else
	{
		return g_pcnchBdVerRSV;
	}
#else
	if(g_eBoardVersion == eBdVer_DV5)
	{
		return g_pcnchBdVerDV5;
	}
	else if(g_eBoardVersion == eBdVer_PV1)
	{
		return g_pcnchBdVerPV1;
	}
	else if(g_eBoardVersion == eBdVer_PV2)
	{
		return g_pcnchBdVerPV2;
	}
	else if(g_eBoardVersion == eBdVer_PV3)
	{
		return g_pcnchBdVerPV3;
	}
	else if(g_eBoardVersion == eBdVer_PV4)
	{
		return g_pcnchBdVerPV4;
	}
	else if(g_eBoardVersion == eBdVer_PV5)
	{
		return g_pcnchBdVerPV5;
	}
	else if(g_eBoardVersion == eBdVer_PR1)
	{
		return g_pcnchBdVerPR1;
	}
	else if(g_eBoardVersion == eBdVer_PR1B)
	{
		return g_pcnchBdVerPR1B;
	}
	else if(g_eBoardVersion == eBdVer_PR2)
	{
		return g_pcnchBdVerPR2;
	}
	else if(g_eBoardVersion == eBdVer_PR3)
	{
		return g_pcnchBdVerPR3;
	}
	else
	{
	    return g_pcnchBdVerRSV;
	}
#endif
}

//--------------------------------------------------------------------------
//!@brief				Get IPL F/W  Version
//!@note				Get IPL F/W  Version
//--------------------------------------------------------------------------
UFwVerInfo GetIPLVersion(void) 
{
	if(!g_iInitialized)
	{
		VersionInfo_Initialize();
	}

	return g_uIPLVersion;
}

//--------------------------------------------------------------------------
//!@brief				Get PNLBL F/W  Version
//!@note				Get PNLBL F/W  Version
//--------------------------------------------------------------------------
UFwVerInfo GetPNLBLVersion(void) 
{
	if(!g_iInitialized)
	{
		VersionInfo_Initialize();
	}

	return g_uPNLBLVersion;
}


