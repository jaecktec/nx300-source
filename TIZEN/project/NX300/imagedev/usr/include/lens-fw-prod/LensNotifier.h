/////////////////////////////////////////////////////////////////////////////
//
//  LensNotifier.h
//
//  SAMSUNG Digital Imaging CO.,LTD. PROPRIETARY INFORMATION.
//  The following contains information proprietary to
//  SAMSUNG Digital Imaging CO.,LTD., and may not be copied
//  nor disclosed except upon written agreement
//  by SAMSUNG Digital Imaging CO.,LTD..
//
//  Copyright (C) 2009 SAMSUNG Digital Imaging CO.,LTD. All rights reserved.
//
//!	@file		LensNotifier.h
//!	@brief
//!	@author		euihwa.noh
//!	@date		updating history
//! -			2009/03/17 1st version
/////////////////////////////////////////////////////////////////////////////

#ifndef __LENS_NOTIFIER_H__
#define __LENS_NOTIFIER_H__


#include <diosal/PlatDataTypes.h>


class ILensNotifier 
{
public:
	virtual ~ILensNotifier() {}
	
public:

	virtual void response_notifier( ULONG iCode=0, ULONG lParam = 0L ) = 0;
	virtual void complete_notifier( ULONG iCode=0, ULONG lParam = 0L ){}
	virtual void complete_notifier2( ULONG iCode=0, ULONG lParam = 0L ){}	
};

#endif 

