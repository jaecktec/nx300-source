/*
* Product: Samsung Multimedia Platform (SMP)
* Version: 1.0
* 
* Copyright (C) 2008-2010 DMC, Samsung Electronics, Inc.
*
* All right reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*
*/

/**
* @file	ProfileServerCallback.h
* @brief	
* @author	
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/



#ifndef _PROFILESERVERCALLBACK_H_
#define _PROFILESERVERCALLBACK_H_
#include "Generic.h"

class HTTPInfo;


class cServerCallback
{
public:
	virtual SMPVoid Execute(HTTPInfo* pHTTPInfo) const =0;
	virtual ~cServerCallback()	{}
};

class ProfileServerCallback : public cServerCallback
{
public:
	ProfileServerCallback()    // constructor
	{
		pFunction = 0;
		cInst = NULL; 
	}

	typedef SMPVoid (Generic::*tServerFunction)(HTTPInfo* pHTTPInfo);

	 SMPVoid Execute(HTTPInfo* pHTTPInfo) const;

	SMPVoid SetCallback (Generic  *cInstancePointer,
		tServerFunction   pFunctionPointer);
	

private:
	Generic  *cInst;
	tServerFunction  pFunction;
};

#endif //_PROFILESERVERCALLBACK_H_

