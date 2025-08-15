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
* @file		SubscribedServiceInfo.h
* @brief		This file implements the description client request to get the device and service descriptions.
* @author	hochul shin ( darkblue@samsung.com ) 
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/



#ifndef SubscribedServiceInfo_H
#define SubscribedServiceInfo_H

#include "SMPString.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// edward 2012.08.13 code fix for porting from D3 to linux
//class SubscribedServiceInfo : private SMPUncopyable
class SubscribedServiceInfo
{
public:

	/**
		* This API is a constructor for SubscribedServiceInfo
		*
		* @param	[IN] device UDN
		* @param	[IN] subscription ID	
		*
		* @return 	None
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*	pInfo = new SubscribedServiceInfo(deviceUDN, pSID);
		*
		* @endcode
		*/
	SubscribedServiceInfo(INCONST SMPString *p_deviceUDN, INCONST SMPString *p_SID);

	/**
		* This API is a destructor for SubscribedServiceInfo
		*
		* @param	SMPVoid
		*
		* @return 	None
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	~SubscribedServiceInfo();

	/**
		* This API retrieves the device UDN from SubscribedServiceInfo object
		*
		* @param	SMPVoid
		*
		* @return 	UDN Information
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*	deviceUDN = pInfo->ReadDeviceUDN();
		*
		* @endcode
		*/
	SMPString *ReadDeviceUDN(SMPVoid);

	/**
		* This API retrieves the service type from SubscribedServiceInfo object
		*
		* @param	SMPVoid
		*
		* @return 	Service Type Information
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*	serviceType = pInfo->ReadServiceType();
		*
		* @endcode
		*/
	SMPString *ReadServiceType(SMPVoid);

	/**
		* This API retrieves the subscription ID from SubscribedServiceInfo object
		*
		* @param	SMPVoid
		*
		* @return 	Subscription ID Information
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*	sID = pInfo->ReadSID();
		*
		* @endcode
		*/
	SMPString *ReadSID(SMPVoid);

	/**
		* This API retrieves the service ID from SubscribedServiceInfo object
		*
		* @param	SMPVoid
		*
		* @return 	service ID Information
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*	serviceID = pInfo->GetServiceID();
		*
		* @endcode
		*/
	SMPInt GetServiceID(SMPVoid);
	
	/**
		* This API stores device UDN information in SubscribedServiceInfo object
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*	StoreDeviceUDN(p_deviceUDN);
		*
		* @endcode
		*/
	SMPVoid StoreDeviceUDN(INCONST SMPString *p_deviceUDN);

	/**
		* This API stores service type information in SubscribedServiceInfo object
		*
		* @param	[IN] pServiceType
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*	pInfo->StoreServiceType(pServiceType);
		*
		*
		* @endcode
		*/
	SMPVoid StoreServiceType(INCONST SMPString *pServiceType);

	/**
		* This API stores Subscription ID information in SubscribedServiceInfo object
		*
		* @param	[IN] Subscription ID
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*	pInfo->StoreSID(pSID);
		*
		*
		* @endcode
		*/
	SMPVoid StoreSID(INCONST SMPString *p_SID);

	/**
		* This API sets service ID information in SubscribedServiceInfo object
		*
		* @param	[IN] Subscription ID
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscribedServiceInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*	pInfo->SetServiceID(nServiceID);
		*
		*
		* @endcode
		*/
	SMPVoid SetServiceID(INCONST SMPInt p_Serviceid);

private:
	
	SMPString *deviceUDN;

	SMPString *tServiceType;

	SMPString *SID;

	SMPInt ServiceID;
};

#endif //SubscribedServiceInfo_H

