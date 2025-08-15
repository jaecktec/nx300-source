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
* @file		Service.h
* @brief	This class serves as a interface for all the services. Service aggregator/ServiceManager uses this as an interface to access all underlying services.
* @author	Balasubramaniyan R
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/



#ifndef Service_H
#define Service_H


#include "HTTPInfo.h"
#include "HTTPUtility.h"
#include "StatusNotifier.h"
#include "Command.h"


/**
  * @brief	 This class serves as a interface for all the services. Service aggregator/ServiceManager uses this as an interface to access all underlying services.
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
class Service
{
public :


	/**
	* @brief destructor for Service class.
	*/
	virtual ~Service ( SMPVoid ) {};


	/**
	* @brief This function is called by the service manager. This returns the unique ID for UDP server. IP:Port combination
	*/
	virtual SMPString* GetUniqueID ( SMPVoid ) = 0;


	/**
	* @brief This function is called by the service manager. This returns the socket ID for tcp server. This helps in identifying unique service references.
	*/
	virtual HSMPSocket GetSocketID ( SMPVoid ) = 0;


	/**
	* @brief This function is called by the service manager. This is passed when a service is created. This is an unique identifier for services. used in identifying
	*            the timers. this is passed in the Service() constructor. Service(ServiceNotifier*,int);
	*/
	virtual SMPUint GetServiceID ( SMPVoid ) = 0;


	/**
	* @brief
	*
	*/
	virtual SMPVoid SetServiceID ( SMPUint nServiceID ) = 0;


	/**
	* @brief
	*
	*/
	virtual SMPVoid SetSocketID ( HSMPSocket socket ) = 0;

	virtual SMPString* toString(SMPVoid) = 0;

	/**
	* @brief
	*
	*/
	virtual SMPVoid SetUniqueID ( SMPString* pUniqueID ) = 0;


	/**
	* @brief This function is called by the service manager. This is used for delegating the UI event to the services.
	*/
	virtual SMPVoid ProcessApplicationEvent ( Command* pSvcCom ) = 0;


	/**
	* @brief This function is called by the service manager. This is used for delegating the socket read event ( http/udp server & client ) to the services.
	*		This function will be called only after the complete packet has been received.
	*/
	virtual SMPVoid ProcessSocketReadEvent ( HSMPSocket socketEvent, HTTPInfo* pHTTPInfo ) =0;

	/**
	* @brief This function is called by the service manager. This is used for delegating the socket close event ( http/udp server & client ) to the services.
	*
	*/
	virtual SMPVoid ProcessSocketCloseEvent(HSMPSocket socketFd) =0;

	/**
	* @brief This function is called by the service manager. This is used for delegating events across services. Source/destination are services.
	*/
	virtual SMPVoid ProcessServiceEvent ( NotifyEvent serviceEvent, SvcNotifyInfo* pServiceNotifyInfo ) = 0;

	/**
	* @brief This function is called by the service manager. This is used for timer about the expiry of the timer.
	*/
	virtual SMPVoid ProcessTimerEvent(SMPString* pTimerName) = 0;
};

#endif // Service_H

