/////////////////////////////////////////////////////////////////////////////
//
//  LensUIControl.h
//
//  SAMSUNG Electronics CO.,LTD. PROPRIETARY INFORMATION.
//  The following contains information proprietary to
//  SAMSUNG Electronics CO.,LTD., and may not be copied
//  nor disclosed except upon written agreement
//  by SAMSUNG Electronics CO.,LTD..
//
//  Copyright (C) 2010 SAMSUNG Electronics CO.,LTD. All rights reserved.
//
//!	@file		LensUIControl.h
//!	@brief
//!	@author		euihwa.noh
//!	@date		updating history
//! -			2010/04/05 1st version
/////////////////////////////////////////////////////////////////////////////

#ifndef __LENS_UI_CONTROL_H__
#define __LENS_UI_CONTROL_H__
//#include "LensPlatformInterface.h"
#include <diosal/PlatDataTypes.h>

#include "LensCodeSet.h"
#include "LensNotifier.h"

class CLensInfoControl; 

class CLensUIControl : public ILensNotifier
{
public:
	static CLensUIControl* GetInstance(void);	

private:
	
	CLensUIControl();
	virtual ~ CLensUIControl();
	explicit CLensUIControl(const CLensUIControl &);
	CLensUIControl & operator=(const CLensUIControl &);	

public:

/// set value to lens 	
	static const BYTE OPERATING_METHOD_EVENT_CLOCK_WISE 		= 0x00; 

	static const BYTE OPERATING_METHOD_ALL_PERMITTED 			= 0x00;
	static const BYTE OPERATING_METHOD_ALL_NOT_PERMITTED 		= 0x01;
	static const BYTE OPERATING_METHOD_ONLY_1ST_METHOD_PERMITTED= 0x10;
	static const BYTE OPERATING_METHOD_ONLY_1ST_NOT_PERMITTED	= 0x11;
	static const BYTE OPERATING_METHOD_ONLY_2ND_PERMITTED	 	= 0x20;
	static const BYTE OPERATING_METHOD_ONLY_2ND_NOT_PERMITTED	= 0x21;
	static const BYTE OPERATING_METHOD_ONLY_3RD_PERMITTED	 	= 0x40;
	static const BYTE OPERATING_METHOD_ONLY_3RD_NOT_PERMITTED	= 0x41;

	static const BYTE MF_RING_EVENT_PROHIBITED 					= 0x00;
	static const BYTE MF_RING_EVENT_PERMITTED_ONCE_PER_3_DEGREES = 0x01;
	static const BYTE MF_RING_EVENT_PERMITTED_ONCE_PER_6_DEGREES = 0x02;
	static const BYTE MF_RING_EVENT_PERMITTED_ONCE_PER_9_DEGREES = 0x03;
	static const BYTE MF_RING_EVENT_PERMITTED_ONCE_PER_15_DEGREES = 0x05;
	static const BYTE MF_RING_EVENT_PERMITTED_ONCE_PER_30_DEGREES = 0x0A;
	static const BYTE MF_RING_EVENT_PERMITTED_ONCE_PER_45_DEGREES = 0x0F;
	static const BYTE MF_RING_EVENT_PERMITTED_ONCE_PER_90_DEGREES = 0x1E;

/// value of event from lens 
	static const BYTE OPERATING_METHOD_VALUE_CLOCK_WISE 		= 0x00; 
	static const BYTE OPERATING_METHOD_VALUE_COUNTER_CLOCK_WISE = 0x01;
	static const BYTE OPERATING_METHOD_VALUE_PRESSED 			= 0x02;
	static const BYTE OPERATING_METHOD_VALUE_RELEASED 			= 0x03;

	static const BYTE MF_RING_EVENT_VALUE_CLOCK_WISE 			= 0x00;
	static const BYTE MF_RING_EVENT_VALUE_COUNTER_CLOCK_WISE 	= 0x01;	

	
	typedef struct{
		BYTE bMethodNumber;
		BYTE bValue;
	}OperatingMethodEvent;

	typedef struct{
		BYTE bValue; 
	}MFRingEvent;

	typedef enum{
		eLENS_ZOOM_OPERATING_TELE, 
		eLENS_ZOOM_OPERATING_WIDE, 	
		eLENS_ZOOM_OPERATING_STOP,
		eLENS_ZOOM_OPERATING_STEP
	}eLENS_ZOOM_OPERATING_TYPE;
	
	void Initialize(void); 
	INT SetOperatingMethodEventPermission(BYTE bPermit); 
	INT SetMFRingEventPermission(BYTE bPermit); 

	void response_notifier( ULONG iCode=0, ULONG lParam = 0L );
	void complete_notifier( ULONG iCode=0, ULONG lParam = 0L );

	INT DriveZoomControl(eLENS_ZOOM_OPERATING_TYPE Type, WORD wStep); 
	
private:
	CLensInfoControl *m_pcLensInfoControl; 	
}; 

#endif
