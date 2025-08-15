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
* @file		SubscriptionManager.h
* @brief	This file implements the description client request to get the device and service descriptions.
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

#ifndef SubscriptionManager_H
#define SubscriptionManager_H
#include "SMPList.h"
#include "SubscribedServiceInfo.h"
#include "StatusNotifier.h"
#include "ExternalUPnPDevice.h"
#include "SubscriptionType.h"
#include "CoreErrorCode.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



// edward 2012.08.13 code fix for porting from D3 to linux
//class SubscriptionManager : private SMPUncopyable
class SubscriptionManager
{
public:

	/**
		* This function is a constructor for SubscriptionManager
		* 
		* @param   	[IN]Status Notifier
		*
		* @return 	None
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*		SubsManager = new SubscriptionManager(this);
		*
		* @endcode
		*/
		
	SubscriptionManager(StatusNotifier* p_pAttStatusNotifier);

	/**
		* This function is a destructor for SubscriptionManager
		* 
		* @param   	None
		*
		* @return 	None
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*
		* @endcode
		*/
		
	~SubscriptionManager();
	
	/**
		* This function Sets the Subscription Service Type
		* 
		* @param   	[IN] Service Type
		* @param   	[IN] Event URL
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SubsManager->SetSubscriptionServiceType(serviceType, strUrl);
		*
		* @endcode
		*/

	SMPVoid SetSubscriptionServiceType(SMPString *tServiceType, SMPString *tEventURL);

	/**
		* This function subscribes to all services of a device.
		* 
		* @param   	[IN] External device info
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SubsManager->Subscribe ( pDevice );
		*
		* @endcode
		*/
		
	SMPVoid Subscribe(ExternalUPnPDevice *device);

	/**
		* This function subscribes to device for a particular service based on SID.
		* 
		* @param   	[IN] External device info
		* @param   	[IN] Service ID
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SubsManager->Subscribe ( pDevice, pServiceID );
		*
		* @endcode
		*/

	SMPVoid Subscribe(ExternalUPnPDevice *device, SMPString *SID);

	/**
		* This function unsubscribes to all services of a device.
		* 
		* @param   	[IN] External device info
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SubsManager->Unsubscribe ( pDevice );
		*
		* @endcode
		*/

	CORE_ERROR_CODE Unsubscribe(ExternalUPnPDevice *device);

	/**
		* This function unsubscribes to device for a particular service based on SID.
		* 
		* @param   	[IN] External device info
		* @param   	[IN] Service ID		
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SubsManager->Unsubscribe ( pDevice, pServiceID );
		*
		* @endcode
		*/
		
	CORE_ERROR_CODE Unsubscribe(ExternalUPnPDevice *device, SMPString *SID);

	/**
		* This function removes the subscribed device from subscribed device list
		* 
		* @param   	[IN] deviceUDN
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SubsManager->RemoveSubscribedDevice ( pUniqueID );
		*
		* @endcode
		*/
		
	SMPVoid RemoveSubscribedDevice(SMPString *deviceUDN);

	/**
		* This function removes the subscribed device from subscribed device list
		* 
		* @param   	[IN] deviceUDN
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SubsManager->RemoveSubscribedDevice ( pUniqueID, sid );
		*
		* @endcode
		*/

	SMPVoid RemoveSubscribedService(SMPString *deviceUDN, SMPString *SID);

	/**
		* This function updates the subscribed service
		* 
		* @param   	[IN] deviceUDN
		* @param   	[IN] Subscription ID
		* @param   	[IN] Service ID	
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SubsManager->UpdateSubscribedService(deviceUDN, tSid, pService->GetServiceID());
		*
		* @endcode
		*/

	SMPVoid UpdateSubscribedService(SMPString *deviceUDN, SMPString *SID, SMPInt serviceID);

	/**
		* This function removes all subscribed device information from subscribed service list.
		* 
		* @param   	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	RemoveAllSubscribedDeviceInfos();
		*
		* @endcode
		*/
	SMPVoid RemoveAllSubscribedDeviceInfos ( SMPVoid );

	/**
		* This function Updates information in the subscriptionServiceTypes List
		* 
		* @param   	[IN] serviceType
		* @param   	[IN] eventURL
		*
		* @return 	SMPUint
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	UpdateSubscriptionServiceType(SMPString* serviceType, SMPString* eventURL);
		*
		* @endcode
		*/
	SMPUint UpdateSubscriptionServiceType(SMPString* serviceType, SMPString* eventURL);

private :

	/**
		* This function adds subscribed device information to subscribed service list.
		* 
		* @param   	[IN] SubscribedServiceInfo
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	_AddSubscribedDeviceInfo(pInfo);
		*
		* @endcode
		*/
	SMPVoid _AddSubscribedDeviceInfo(SubscribedServiceInfo* pInfo);

	/**
		* This function removes subscribed device information from subscribed service list.
		* 
		* @param   	[IN] SubscribedServiceInfo
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	_RemoveSubscribedDeviceInfo(pInfo);
		*
		* @endcode
		*/
	SMPVoid _RemoveSubscribedDeviceInfo(SubscribedServiceInfo* pInfo);

	/**
		* This function finds subscribed device information from subscribed service list.
		* 
		* @param   	[IN] deviceUDN
		* @param   	[IN] subscription ID
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	_RemoveSubscribedDeviceInfo(pInfo);
		*
		* @endcode
		*/
	SubscribedServiceInfo* _FindSubscribedDeviceInfo(SMPString *deviceUDN, SMPString *SID);

	/**
		* This function adds service type to the subscription service types.
		* 
		* @param   	[IN] serviceType
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	_AddSubscriptionServiceType(serviceType);
		*
		* @endcode
		*/
	SMPVoid _AddSubscriptionServiceType(SubscriptionType* serviceType);

	/**
		* This function removes service type from the subscription service types.
		* 
		* @param   	[IN] serviceType
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	_RemoveSubscriptionServiceType(serviceType);
		*
		* @endcode
		*/
	SMPVoid _RemoveSubscriptionServiceType(SubscriptionType* serviceType);

	/**
		* This function reads event URL for the given service type 
		* 
		* @param   	[IN] serviceType
		*
		* @return 	Event URL
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	_ReadEventURL(serviceType);
		*
		* @endcode
		*/
	SMPString* _ReadEventURL(SMPString* serviceType);

	/**
		* This function removes all service type from the subscription service types.
		* 
		* @param   	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	_RemoveSubscriptionServiceType(serviceType);
		*
		* @endcode
		*/
	SMPVoid _RemoveAllSubscriptionServiceTypes(SMPVoid);

	/**
		* This function removes list item information
		* 
		* @param   	[IN] list item data
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	subscribedServiceList->DeleteCurrentItem(__ListItemDelete);
		*
		* @endcode
		*/
	static SMPInt __ListItemDelete ( SMPAny* pUserData );

	/**
		* This function sends subscribe request
		* 
		* @param   	[IN] External Device Info
		* @param   	[IN] UPnP Service		
		* @param   	[IN] Event URL			
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	__SendSubscribeRequest(device, pService, EventURL);
		*
		* @endcode
		*/
	SMPVoid __SendSubscribeRequest(ExternalUPnPDevice *device, UPnPService *tService, SMPString* eventURL);

	/**
		* This function sends unsubscribe request
		* 
		* @param   	[IN] servuce ID
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	__SendUnsubscribeRequest(serviceID);
		*
		* @endcode
		*/
	SMPVoid  __SendUnsubscribeRequest(SMPInt serviceID);

	/**
		* This function removes subscribed service request information
		* 
		* @param   	[IN] serviceID
		*
		* @return 	SMPVoid
		*
		* @ingroup	SubscriptionManager
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	__SendRemoveSubscribedServiceRequest(serviceID);
		*
		* @endcode
		*/
	SMPVoid  __SendRemoveSubscribedServiceRequest(SMPInt serviceID);

	SMPList* subscribedServiceList;

	SMPList* subscriptionServiceTypes;

	StatusNotifier* pNotifier;
};


#endif //SubscriptionManager_H

