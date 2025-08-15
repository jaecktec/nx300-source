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
* @file		ProfileClientCallback.h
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



#ifndef _PROFILECLIENTCALLBACK_H_
#define _PROFILECLIENTCALLBACK_H_

#include "Generic.h"
typedef enum
{
	HTTPCLIENT_ERRORCODE_NO_ERROR,				// Sending is finished with no errors.
	HTTPCLIENT_ERRORCODE_SOCKET_CLOSED,		// Socket is closed.
	HTTPCLIENT_ERRORCODE_NIC_CHANGED,			// Network Interface is changed, socket is invalid.
} eHTTPClientErrorCode;

typedef enum enum_HTTPClientContentType
{
	HTTPCLIENT_CONTENT_TYPE_BUFFER,
	HTTPCLIENT_CONTENT_TYPE_FILE,
	HTTPCLIENT_NO_CONTENT,
} eHTTPClientContentType;

class HTTPInfo;

class Generic;
class cClientCallback
{
public:
	virtual SMPVoid Execute(eHTTPClientErrorCode  nErrorCode,
		HSMPSocket hSocket,
		eHTTPClientContentType eType,
		SMPString* pLocation) const =0;
};


//template <class cInstance1>
class ProfileClientCallback : public cClientCallback
{
public:

	typedef SMPVoid (Generic::*tFunction)(eHTTPClientErrorCode  nErrorCode,
		HSMPSocket hSocket,
		eHTTPClientContentType eType,
		SMPString* pLocation);

	ProfileClientCallback()   ; // constructor
	~ProfileClientCallback();

	SMPVoid Execute(eHTTPClientErrorCode  nErrorCode,
		HSMPSocket hSocket,
		eHTTPClientContentType eType,
		SMPString* pLocation) const;

	SMPVoid SetCallback (Generic  *cInstancePointer,
		tFunction pFunctionPointer);

	SMPVoid SetClientCallback (Generic  *cInstancePointer, tFunction   pFunctionPointer);

	
private:
	Generic  * cInst;
	tFunction  pFunction;
};

#endif //_PROFILECLIENTCALLBACK_H_

