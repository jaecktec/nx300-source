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
* @file		PrCPSupport.h
* @brief	
* @author	Tarun Mittal ( tarun.mittal@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef PRCPSUPPORT_H
#define PRCPSUPPORT_H

#include "SMPType.h"
#include "SMPAppInterface.h"
#include "SMPStructure.h"

#include "SMPPrCPUI.h"  /* added for the definition of SMPRequest and SMPResponse */


stArgument* CreateArgument ( const SMPChar* pArgName, const SMPChar* pArgVal );
//SMPVoid FreeIntParamInfo (  SMPAny* pUserData );
//SMPVoid FreeStringParamInfo (  SMPAny* pUserData );
//SMPVoid FreeStructParamInfo(SMPAny* pUserData );
//SMPVoid FreeDetailDeviceInfo(SMPAny* pUserData);
SMPVoid FreeDeviceInfo ( SMPAny* pUserData );

SMPVoid FreePrCPArgumentList ( SMPAny* pUserData );
SMPChar* __GenerateRequestSOAPBody (IN const SMPChar* servicetype, IN const SMPChar* actionname, IN SMPRequest pArgumentList );

SMPRequest
GenerateSendingRequest(IN const SMPChar* ServiceType, IN const SMPChar* ActionName, IN SMPRequest pArgumentList);
//GenerateAsyncRequest(IN SMPChar* pUdn, IN SMPChar* ServiceType, IN SMPChar* ActionName, IN SMPRequest pArgumentList);
SMPVoid  FreeUIRequestList(IN SMPRequest pRequest);


#endif // PRCPSUPPORT_H

