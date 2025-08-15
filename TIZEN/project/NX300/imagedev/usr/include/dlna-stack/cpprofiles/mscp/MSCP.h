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
* @file		MSCP.h
* @brief		This file has declarations of MSCP.
* @author	Ashok Babu Channa ( ashok.channa@samsung.com )
* @author	cskim ( charles0.kim@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef _MSCP_H
#define _MSCP_H


#include "SMPGenericCommon.h"


SMPVoid MSCPExceptionCallback(SMPInt nConnectionID, SMPExceptionInfo ExepttionResp);

SMPVoid MSCPCPDeviceInfoNotificationCallback(SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo);

SMPVoid MSCPCPDeviceStatusCallback(SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pEvent);

SMPVoid MSCPCPDeviceCommandResponseCallback(SMPInt nConnectionID,SMP_ERROR_CODE nErr, SMPResponse pCpResponse);


#endif


