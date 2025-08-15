/////////////////////////////////////////////////////////////////////////////
//
//  LensBootSystemConnection.h
//
//  SAMSUNG Digital Imaging CO.,LTD. PROPRIETARY INFORMATION.
//  The following contains information proprietary to
//  SAMSUNG Digital Imaging CO.,LTD., and may not be copied
//  nor disclosed except upon written agreement
//  by SAMSUNG Digital Imaging CO.,LTD..
//
//  Copyright (C) 2011 SAMSUNG Electronics CO.,LTD. All rights reserved.
//
//!	@file		LensBootSystemConnection.h
//!	@brief
//!	@author		euihwa.noh
//!	@date		updating history
//! -			2011/04/19 1st version
/////////////////////////////////////////////////////////////////////////////
#ifndef __LENS_BOOT_SYSTEM_CONNECTION_H__
#define __LENS_BOOT_SYSTEM_CONNECTION_H__
//#include "LensPlatformInterface.h"
#include <diosal/fx_eventflag.h>
#include <diosal/PlatDataTypes.h>

class CLensBootSystemConnection{

private:
	CLensBootSystemConnection();
	virtual ~ CLensBootSystemConnection();
	explicit CLensBootSystemConnection(const CLensBootSystemConnection &);
	CLensBootSystemConnection & operator=(const CLensBootSystemConnection &);

public:
	typedef struct{
		bool blIntervalCapture; 
		WORD FocusPosition; 
		WORD ZoomPositionDT; 
		BYTE FocusDirection; 
		BYTE ZoomDirection; 
	}sIntervalCaptureInfo;
	
private:
	s_eventID m_EventFlag; 	

	sIntervalCaptureInfo m_IntervalCapture; 

	static const s_eventFLAG ACTUATOR_DONE = 0x0001; 
	static const WORD FINALIZE_TIMEOUT = 10000; 


public:
    static CLensBootSystemConnection* GetInstance(void);	

	void StartLensService(sIntervalCaptureInfo *pInfo = NULL);
	void FinalizeLensActuator(bool blIntervalPowerOff = false);
	void SaveLensInfo(void);
	void WaitFinalizeLensActuatorDone(void);
	void SetFinalizeLensActuatorDone(void); 
	void WarmBoot_PowerOn(sIntervalCaptureInfo *pInfo = NULL);
	bool GetIntervalCaptureStatus(void){return m_IntervalCapture.blIntervalCapture; }
	WORD GetIntervalFocusPos(void){return m_IntervalCapture.FocusPosition; }
	WORD GetIntervalZoomPos(void){return m_IntervalCapture.ZoomPositionDT; }
	WORD GetIntervalZoomDir(void){return m_IntervalCapture.ZoomDirection; }

};

#endif

