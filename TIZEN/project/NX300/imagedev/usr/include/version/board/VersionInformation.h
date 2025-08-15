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

#include "board_version.h"
#include <time.h>

//-----------------------------------------------------------------------------------------------------------------
//!@class				CVersionInformation (Singleton)
//-----------------------------------------------------------------------------------------------------------------
//!@brief				System Version Information
//!@note				F/W, H/W (Board), ... etc. Version
//-----------------------------------------------------------------------------------------------------------------
class CVersionInformation 
{

public:

	typedef union 
	{
		unsigned short  ushort;
		
		struct
		{
			unsigned char Minor	: 8;		// Minor Version
			unsigned char Major	: 8;		// Major Version

		} byte;
		
	} UUserFwVerInfo;

	
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

public:

	//--------------------------------------------------------------------------
	//!@brief				Get Singleton Instance
	//!@note				Get Singleton Instance
	//--------------------------------------------------------------------------
	static CVersionInformation* GetInstance(void);

	//--------------------------------------------------------------------------
	//!@brief				Get Project Name
	//!@note				Get Project Name
	//--------------------------------------------------------------------------
	const char* GetProjectName(void) const;

	//--------------------------------------------------------------------------
	//!@brief				Get Project ID
	//!@note				Get Project ID
	//--------------------------------------------------------------------------
	const EProjectId GetProjectID(void) const;

	//--------------------------------------------------------------------------
	//!@brief				Get F/W Version (Full)
	//!@note				Get F/W Version (Full)
	//--------------------------------------------------------------------------
	const char* GetFwVersionFull(void) const;

	//--------------------------------------------------------------------------
	//!@brief				Get F/W Version (User)
	//!@note				Get F/W Version (User)
	//--------------------------------------------------------------------------
	const char* GetFwVersionUser(void) const;

	//--------------------------------------------------------------------------
	//!@brief				Get Board Version
	//!@note				Get Board Version
	//--------------------------------------------------------------------------
	EBdVersion GetBoardVersion(void) const;

	//--------------------------------------------------------------------------
	//!@brief				SW Debug Port Signal Out
	//!@note				SW Debug Port Signal Out
	//--------------------------------------------------------------------------
	int SwDbgSigOut(ESwDbgPort eOutPort, int iOutData, ESwDbgPortCtrlMode eCtrlMode = eSwDbgPortCtrlMode_Default);
	
	//--------------------------------------------------------------------------
	//!@brief				Boot Time Check & Recording
	//!@note				Boot Time Check & Recording
	//--------------------------------------------------------------------------
	int TimingMarker(int type, const char * pLabel);

	//--------------------------------------------------------------------------
	//!@brief				Get Board Version Name
	//!@note				Get Board Version Name
	//--------------------------------------------------------------------------
	const char* GetBoardVersionName(void) const;

	//--------------------------------------------------------------------------
	//!@brief				Get ONBL1 F/W  Version
	//!@note				Get ONBL1 F/W  Version
	//--------------------------------------------------------------------------
	UUserFwVerInfo GetOnbl1Version(void) const;

	//--------------------------------------------------------------------------
	//!@brief				Get ONBL2 F/W  Version
	//!@note				Get ONBL2 F/W  Version
	//--------------------------------------------------------------------------
	UUserFwVerInfo GetOnbl2Version(void) const;

	//--------------------------------------------------------------------------
	//!@brief				Get ONBL2 F/W  Version
	//!@note				Get Get Gpio Number
	//--------------------------------------------------------------------------
	int GetGpioNumber(EGpioName name);

	//--------------------------------------------------------------------------
	//!@brief				Get ONBL2 F/W  Version
	//!@note				Get Get Gpio Number
	//--------------------------------------------------------------------------
	int GetComChannel(EComChannel ch);



	//--------------------------------------------------------------------------
	//!@brief				Display Version & Gpio define
	//!@note				Display Version & Gpio define
	//--------------------------------------------------------------------------
	void DisplayInfo(void);

private:
	void InitTpPort(void);
	void SetupBoardVersion(void);

	//--------------------------------------------------------------------------
	//!@brief				Overriding Operator =
	//!@note				Overriding Operator =
	//--------------------------------------------------------------------------
	CVersionInformation& operator=(const CVersionInformation&);

	//--------------------------------------------------------------------------
	//!@brief				Constructor (Default)
	//!@note				Constructor (Default)
	//--------------------------------------------------------------------------
	CVersionInformation(void);

	//--------------------------------------------------------------------------
	//!@brief				Constructor (Copy)
	//!@note				Constructor (Copy)
	//--------------------------------------------------------------------------
	CVersionInformation(const CVersionInformation&);

	//--------------------------------------------------------------------------
	//!@brief				Destructor
	//!@note				Destructor
	//--------------------------------------------------------------------------
	virtual ~CVersionInformation(void);


	//--------------------------------------------------------------------------
	//!@brief				Print GPIO Name & Number
	//!@note				Print GPIO Name & Number
	//--------------------------------------------------------------------------
	void PrintGPIODefine(EGpioName name);

	//--------------------------------------------------------------------------
	//!@brief				Print GPIO Name & Number
	//!@note				Print GPIO Name & Number
	//--------------------------------------------------------------------------
	void PrintChannelDefine(EComChannel ch);


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

private:

	EProjectId			m_eProjectID;
	EBdVersion			m_eBoardVersion;
	UUserFwVerInfo		m_uONBL1Version;
	UUserFwVerInfo		m_uONBL2Version;
	ESwDbgPortCtrlMode 	m_eSwDbgPortCtrlMode;

	struct timespec m_tBaseTimeSpec;
	unsigned int m_uiBufIndex;
	bool m_blInitFlag;

	static char m_pcnchProject[20];
	static char m_pcnchFwVerShort[20];
	static char m_pcnchFwVerFull[30];
	static char m_pcnchFwVerUser[10];

#if defined (CONFIG_PROJECT_NX300)
	static int gGpioMap_nx300[2][eGPIONameMax];
	static int gChannelMap[eChanel_Num_Max];

#elif defined (CONFIG_PROJECT_NX2000)
	static int gGpioMap_nx2000[2][eGPIONameMax];
	static int gChannelMap[eChanel_Num_Max];

#elif defined (CONFIG_PROJECT_NX1) || (CONFIG_PROJECT_GALAXYNX)
	static int gGpioMap[eBdVer_Max-eBdVer_ES1][eGPIONameMax];
	static int gChannelMap[eBdVer_Max-eBdVer_ES1][eChanel_Num_Max];
	
#endif

};

#endif		// __VersionInformation_h__

