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
* @file		StatusNotifier.h
* @brief	This file has declarations for SvcNotifyInfo and StatusNotifier class
* @author	Balasubramaniyan R
* @version	$1.0$
*/


/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef STATUSNOTIFIER_H
#define STATUSNOTIFIER_H

#include "SMPType.h"
#include "SMPString.h"

typedef enum eNotifyEvent
{
	EVENT_NONE = 0,
	EVENT_SSDP_SENDER_DONE = 1,
	EVENT_SSDP_RECEIVER_DONE,
	EVENT_SUBSCRIBE_DONE,
	EVENT_UNSUBSCRIBE_DONE,
	EVENT_NOTIFY_DONE, /* for notify client not for ui */
	EVENT_NOTIFY_SENDING,
	EVENT_SUBSCRIBE,
	EVENT_UNSUBSCRIBE,
	EVENT_SUBSCRIBECLEAR,
	EVENT_GET_DESCRIPTION,
	EVENT_GET_DEVICEDESCRIPTION,
	EVENT_GET_DEVICEDESCRIPTION_DONE, 
	EVENT_GET_SERVICEDESCRIPTION, 
	EVENT_GET_SERVICEDESCRIPTION_DONE, 
	EVENT_GET_DESCRIPTION_DONE,

	EVENT_NOTIFY_DEVICE_ADDED,
	EVENT_NOTIFY_DEVICE_REMOVED,

	// UPnP Eventing
	EVENT_NOTIFY_ALL_SV = 400,
	EVENT_NOTIFY_SINGLE_SV = 401,
	EVENT_NOTIFY_MULTIPLE_SV = 402,
	EVENT_NOTIFY_MULTICAST = 403,

	// Socket Retry events.
	EVENT_SOCKET_RETRY_SUCCESS = 500,
	EVENT_SOCKET_RETRY_FAIL = 501,

	// General Service Events.
	EVENT_SERVICE_START = 900,
	EVENT_SERVICE_STOP = 901,
	EVENT_SERVICE_DONE = 903,
	EVENT_SERVICE_FAILED = 907,

	//Manjunath:Added for Rescan:
	EVENT_DEVICE_VALIDATED = 1200


}NotifyEvent;

/**
* @brief This class is used to send information from service
*/
class SvcNotifyInfo
{
public:

	/**
		* @brief 	Constructor for SvcNotifyInfo
		*
		* @param	[in] arg1
		* @param	[in] arg2		
		*
		* @return 	None
		*
		* @ingroup	SvcNotifyInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SvcNotifyInfo(SMPInt arg1, SMPAny* arg2)
	{
		param1 = arg1;
		param2 = arg2;
	}

	/**
		* @brief	Destructor for SvcNotifyInfo
		*
		* @param	SMPVoid		
		*
		* @return 	None
		*
		* @ingroup	SvcNotifyInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	~SvcNotifyInfo ( SMPVoid )
	{
		param1 = 0;
		param2 = NULL;
	}

	/**
	* @brief This will be used to send any integer parameter
	*/
	SMPInt param1;

	/**
	* @brief This will be used to send a reference to any data type.
	*/
	SMPAny* param2;
};


/**
  * @brief	 This class serves as an interface for services to send information to service manager
  *
  * @par Functions:
  * @par Interface:
  * @par Sequence:
  * @par Example
  * @code
  * @endcode
  * @see
  * @author Balasubramaniyan R
  */
class StatusNotifier
{
public :
	/**
	 * @brief
	 */
	virtual SMPVoid NotifyServiceStatus(NotifyEvent event, SMPUint serviceId, SvcNotifyInfo* pNotifyInfo) = 0;
};


#endif // STATUSNOTIFIER_H

