/*
* Copyright (c) 2008 TN R&D center, Samsung Electronics, Inc.
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*/

/**
* @file		
* @brief		
* @author	Satish Verma  ( satish.verma@samsung.com )
* @version	$1.0$
*/

#ifndef _DVCPSUPPORT_H_
#define _DVCPSUPPORT_H_


#include "SMPType.h"
#include "SMPAppInterface.h"
#include "SMPStructure.h"

#include "SMPDVCPUI.h"  

stArgument* CreateArgument ( const SMPChar* pArgName, const SMPChar* pArgVal );


SMPVoid FreeDeviceInfo ( SMPAny* pUserData );


SMPVoid FreeArgumentList ( SMPAny* pUserData );


SMPChar* __GenerateRequestSOAPBody (IN const SMPChar* servicetype, IN const SMPChar* actionname, IN SMPRequest pArgumentList );


SMPRequest
GenerateSendingRequest(IN const SMPChar* ServiceType, IN const SMPChar* ActionName, IN SMPRequest pArgumentList);



SMPVoid  FreeUIRequestList(IN SMPRequest pRequest);


#endif

