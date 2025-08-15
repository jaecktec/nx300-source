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
  * @file		MRCP.h
  * @brief		Ashok Channa	(ashok.channa@samsung.com)
  * @version	$1.0$
  */

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef MRCP_H
#define MRCP_H

#include "SMPGenericCommon.h"

SMPVoid MRCPGenericExceptionCallback(SMPInt nConnectionID, SMPExceptionInfo ExceptionResponse);

SMPVoid MRCPGenericDeviceNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo );

SMPVoid MRCPGenericStatusNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr,SMPInfo pInfo);

SMPVoid MRCPGenericCommandResponseCallback( SMPInt nConnectionID,SMP_ERROR_CODE nErr, SMPResponse CPResponse);


#endif

