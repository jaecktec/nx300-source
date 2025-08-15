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
* @file	SMPUIDeviceStatusResponse.h
* @brief	SMPUI Device Status Reponse Class
* @author	Manjunath D (manjunath.d@samsung.com)
* @version	$1.0$
*/


/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/



#ifndef SMP_DEVICE_STATUS_RESPONSE_H
#define SMP_DEVICE_STATUS_RESPONSE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
#include "SMPUILib.h"


class HSmpDeviceStatusResponse
{
public:
	static HSmpDeviceStatusResponse* GetInstance();

	static SMPVoid DestroyInstance();
	
	SMP_ERROR_CODE ReleaseDeviceStatusResponseData(IN SMP_EVENT nEvent, IN SMPResponse pUIResponse);


	SMP_ERROR_CODE ValidateDeviceStatusResponse(IN SMP_EVENT nEvent, IN SMPResponse pParamList);

	
	SMP_ERROR_CODE HSmpGetDeviceStatus(OUT SMPInt* eDeviceStatus);

private:
	HSmpDeviceStatusResponse();
	~HSmpDeviceStatusResponse();
	static HSmpDeviceStatusResponse* m_hDevStatusResp;
	static SMP_DEVICE_STATUS m_DeviceStatus;
};

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif //SMP_DEVICE_STATUS_RESPONSE_H

