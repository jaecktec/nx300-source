/////////////////////////////////////////////////////////////////////////////
//
//  LensServiceCallbackID.h
//
//  SAMSUNG Digital Imaging CO.,LTD. PROPRIETARY INFORMATION.
//  The following contains information proprietary to
//  SAMSUNG Digital Imaging CO.,LTD., and may not be copied
//  nor disclosed except upon written agreement
//  by SAMSUNG Digital Imaging CO.,LTD..
//
//  Copyright (C) 2009 SAMSUNG Digital Imaging CO.,LTD. All rights reserved.
//
//!	@file		LensServiceCallbackID.h
//!	@brief
//!	@author		euihwa.noh
//!	@date		updating history
//! -			2009/03/17 1st version
/////////////////////////////////////////////////////////////////////////////

#ifndef __LENS_SERVICE_CALLBACK_ID_H__
#define __LENS_SERVICE_CALLBACK_ID_H__

#include "LensErrors.h"
#include "LensVersion.h"

////////////////////////////////////////////////////////////////////////
// enum
////////////////////////////////////////////////////////////////////////

#define LENS_CALLBACK_ID_MAX 32

enum 
{
	eLENS_CALLBACK_ID_PROPERTY_CHANGE_FOCUS_POSITION = LM_COUNT,
	
	eLENS_CALLBACK_ID_ATTATCH,  //30
	eLENS_CALLBACK_ID_DETACH,
	
	eLENS_CALLBACK_ID_READY,

	eLENS_CALLBACK_ID_RESET,
/// Lens Firmware Update 	
	eLENS_CALLBACK_ID_FIRMWARE_UPDATE_PROGRESS,

	eLENS_CALLBACK_ID_DOING_MF, 
	eLENS_CALLBACK_ID_DOING_ZOOM_TRACKING, 
//	eLENS_CALLBACK_ID_FOCUS_SW_CHANGED,

//	eLENS_CALLBACK_ID_OIS_SW_CHANGED,

	eLENS_CALLBACK_ID_FATAL_ERROR,
	
	eLENS_CALLBACK_ID_COMM_ERROR,

	eLENS_IRIS_INIT_DONE, 
	eLENS_FOCUS_INIT_DONE,  //euihwa.noh_110803
	eLENS_OIS_INIT_DONE, //euihwa.noh_110808
//#ifdef LENS_2ND_PHASE
	eLENS_CALLBACK_ID_EVENT_MF_RING_UI_EVENT,
	eLENS_CALLBACK_ID_EVENT_OPERATING_METHOD_UI_EVENT,
	eLENS_CALLBACK_ID_EVENT_FOCUS_LOCK,
//#endif	
#ifdef LENS_SPEC_VER1014
	eLENS_CALLBACK_ID_EVENT_TRACKING,
#endif	

	eLENS_CALLBACK_ID_REQUEST_UPDATE_DISTANCE_BAR,
	
	eLENS_CALLBACK_ID_PROPERTY_DATA_FOCUSMODE, 
	eLENS_CALLBACK_ID_PROPERTY_DATA_OISAVAIL,
	eLENS_CALLBACK_ID_PROPERTY_DATA_ZOOMPOINT,
	eLENS_CALLBACK_ID_PROPERTY_DATA_IRISPOINT, 
	eLENS_CALLBACK_ID_PROPERTY_DATA_FOCUSLIMIT, 
#ifdef LENS_SPEC_VER1010
	eLENS_CALLBACK_ID_PROPERTY_DATA_2D_3D_MODE,
	eLENS_THREE_DIM_DONE,
#endif
	eLENS_CALLBACK_ID_GENERAL_INFO,
#ifdef LENS_SPEC_VER1015
	eLENS_CALLBACK_ID_PROPERTY_DATA_ZOOMPOINT_DT,
#endif

	eLENS_CALLBACK_ID_MAX = LM_COUNT + LENS_CALLBACK_ID_MAX
};

#endif

