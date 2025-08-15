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
* @file		PMRCPSupport.h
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

#ifndef PMRCPSUPPORT_H
#define PMRCPSUPPORT_H

#include "SMPType.h"
#include "SMPAppInterface.h"
#include "SMPStructure.h"
#include "BasicPAL.h"

#include "SMPPMRCPUI.h"  /* added for the definition of SMPRequest and SMPResponse */

stArgument* PMRCPCreateArgument ( const SMPChar* pArgName, const SMPChar* pArgVal );
SMPRequest PMRCPGenerateSendingRequest(IN const SMPChar* ServiceType, IN const SMPChar* ActionName, IN SMPRequest pArgumentList);
SMPVoid  PMRCPFreeUIRequestList(IN SMPRequest pRequest);
SMPChar* __PMRCPGenerateRequestSOAPBody (IN const SMPChar* servicetype, IN const SMPChar* actionname, IN SMPRequest pArgumentList, IN SMPString * strSoapRequest );
SMPVoid PMRCPFreeDeviceInfo ( SMPAny* pUserData );
SMPVoid PMRCPFreeArgumentList ( SMPAny* pUserData );

#endif // PMRCPSUPPORT_H
