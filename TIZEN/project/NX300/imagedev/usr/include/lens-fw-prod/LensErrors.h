/////////////////////////////////////////////////////////////////////////////
//
//  LensErrors.h
//
//  SAMSUNG Digital Imaging CO.,LTD. PROPRIETARY INFORMATION.
//  The following contains information proprietary to
//  SAMSUNG Digital Imaging CO.,LTD., and may not be copied
//  nor disclosed except upon written agreement
//  by SAMSUNG Digital Imaging CO.,LTD..
//
//  Copyright (C) 2009 SAMSUNG Digital Imaging CO.,LTD. All rights reserved.
//
//!	@file		LensErrors.h
//!	@brief
//!	@author		euihwa.noh
//!	@date		updating history
//! -			2009/03/17 1st version
/////////////////////////////////////////////////////////////////////////////

#ifndef __LENS_ERROR_H__
#define __LENS_ERROR_H__

#define LENS_SERVICE_ID 			0x20000000

enum
{
	LM_ILLEGAL = LENS_SERVICE_ID,
	LM_COLLISION_OCCURED,
	
	LM_START, 
	LM_OK = LM_START, 
	LM_FAIL, 
	
	LM_OPERATION_NOT_SUPPORT,
	LM_PARAMETER_NOT_SUPPORT,
	LM_SPECIFIC_NOT_SUPPORT,
	LM_DEVICE_NOT_SUPPORT,

	LM_CANNOT_MODIFY, 
	LM_ACCESS_DENIED,
	LM_DEVICE_BUSY,  //10

	LM_INVALID_CODE_FORMAT,
	LM_INVALID_DEVICE_ERROR_FORMAT,
	LM_INVALID_DEVICE_ERROR_VALUE,
	LM_INVALID_PARAMETER,
	LM_INVALID_SPECIFIC_FORMAT,
	LM_INVALID_SPECIFIC_VALUE,
	
	LM_END = LM_INVALID_SPECIFIC_VALUE, 

	LM_IRIS_SAME_POSITION,   //17

// new bl ->
	LM_FOCUS_STATUS,
	LM_IRIS_STATUS,
	LM_OIS_STATUS,
	LM_ZOOM_STATUS,
	LM_THREE_DIM_STATUS,
// new bl <-

	LM_STATUS_NO_LENS,  // 23
	LM_STATUS_INITIAL,
	LM_STATUS_READY,
	LM_STATUS_UNKNOWN_LENS,
	LM_STATUS_ERROR,
	LM_STATUS_SLEEP, 
	
	LM_COUNT 
}; 

#endif

