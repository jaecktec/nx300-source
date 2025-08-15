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
* @file		SMPGenericFree.h
* @brief		This file has class declaration, defines and typedefs of free functions.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef _GENERICFREE_H
#define _GENERICFREE_H

#include "BasicPAL.h"
#include "SMPStructure.h"


SMPVoid FreeUIStateVarContainer ( SMPAny* pUserData );
SMPVoid FreeUIArgumentList ( SMPAny* pUserData );
SMP_ERROR_CODE FreeStringParamInfo ( PARAM_INFO_T* pParamInfo );
SMP_ERROR_CODE FreeIntParamInfo ( PARAM_INFO_T* pParamInfo );
SMPVoid FreeUIDeviceInfo ( SMPAny* pUserData );

SMPVoid FreeUIDeviceServiceInfo ( SMPAny* pData );

SMPVoid FreeUIDetailDeviceInfo ( DETAIL_DEVICE_INFO_T* pDevInfo );
SMPVoid FreeUIDeviceIconInfo ( SMPAny* pData );

#endif // _GENERICFREE_H

