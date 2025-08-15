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
* @file		UNSUBSCRIBE.h
* @brief	This file has the class to handle unsubscribtion request.
* @author	Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef UNSUBSCRIBE_H
#define UNSUBSCRIBE_H

#include "HTTPSubscription.h"
#include "UPnPControlDevice.h"
#include <StatusNotifier.h>
#include "HTTPUtility.h"

/**
* @brief This class handles  the unsubscribtion request.
*
* This class is used to handle the unsubscribtion message and it deletes the
*  the subscribtion to which the request has recevied.
*
*/
class UNSUBSCRIBE : public HTTPSubscription
{

public :
	/**
	 * @brief
	 *		Constructor which initialises the fields Attributes used in UNSUBSCRIBE class.
	 *
	 * @param      [in] StatusNotifier* pStatusNotifier, UPnPControlDevice instance
	 * @param      [in] UPnPControlDevice* pUD, UPnPControlDevice instance
	 * @return	   No return type
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 * @ingroup    UNSUBSCRIBE	 	 
	 *
	 */
	UNSUBSCRIBE(IN StatusNotifier* pStatusNotifier, IN UPnPControlDevice* pUD);
	/**
	 * @brief
	 *		Destrctor deletes the field attributes used in the class
	 *
	 * @param      none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 * @ingroup    UNSUBSCRIBE	 
	 *
	 */
	~UNSUBSCRIBE();

public :

	/**
	 * @brief
	 *		ProcessSocketEvent handles the request recevied for Unsubscribtion. It parses the request
	 *      unsubscribes the subscriber and send the response for the request.
	 *
	 * @param      [in]  eventType		- Event to differentiate the scoket event (READ,WRITE)
	 * @param      [in]  HTTPInfo		- Contains Inforamtion about the HTTP packet received
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see		   HTTPHandlerRegister::InvokeService()
	 * @remark	   None
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	 virtual SMPVoid ProcessSocketReadEvent(HSMPSocket socketEvent, HTTPInfo* pHTTPInfo);
	/**
	 * @brief
	 *		ProcessTimerEvent handles the timer time out condition
	 *
	 * @param      [in]  szTimerName	- Timer name used while creating the timer(helps to identify which timer timed out)
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see
	 * @remark	   Not Used
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	virtual SMPVoid ProcessTimerEvent(SMPString* pTimerName);
	/**
	 * @brief
	 *		. ProcessServiceEvent handles the service request from the other service.
	 *
	 * @param      [in]  NotifyEvent	- Event to differentiate the Initial notification and
	 *									  Notification for state change.
	 * @param      [in]  SvcNotifyInfo* - Information need for the notification.
	 * @return	   SMPVoid
	 * @see
	 * @remark	   Not Used
	 * @ingroup    UNSUBSCRIBE	 	 
	 *
	 */
	virtual SMPVoid ProcessServiceEvent(NotifyEvent serviceEvent,SvcNotifyInfo* pServiceNotifyInfo);

	/**
	 * @brief
	 *		. ProcessSocketCloseEvent handles the service request from the other service. It handles
	 * socket close event.
	 * @param      [in]  SocketFd	- Socket descriptor
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   none
	 * @ingroup    UNSUBSCRIBE	 
	 *
	 */
	 
	virtual SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd )  ;

	/**
	 * @brief
	 *		. ProcessSocketWriteEvent handles the service request from the other service. It handles
	 * socket write event.
	 * @param      [in]  pSocketWriteInfo	- Socket write event
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   none
	 * @ingroup    UNSUBSCRIBE	  
	 *
	 */
	 
    SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;

	/**
	 * @brief
	 *		GetUniqueID handles UI request. SID is used as Unique ID
	 * @param      [in]  SMPVoid
	 * @return	   char* Unique ID to identify the service
	 * @see
	 * @remark
	 * @ingroup    UNSUBSCRIBE	 	 
	*/
	virtual SMPString* GetUniqueID( SMPVoid );
	/**
	 * @brief
	 *		GetSocketID gives the socket handler INFO
	 *
	 * @param      [in]  SMPVoid
	 * @param      [out] none
	 * @return	   HDlnaSocket Socket Handle used by the service
	 * @see
	 * @remark	   Only for initial Notification mesage.
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	virtual HSMPSocket GetSocketID( SMPVoid );
	/**
	 * @brief
	 *		GetServiceID gives the Service ID of the service
	 *
	 * @param      [in]  SMPVoid
	 * @param      [out] none
	 * @return	   ServiceID - Service ID given by the service manager
	 * @see
	 * @remark
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	virtual SMPUint GetServiceID( SMPVoid );
	/**
	 * @brief
	 *		SetServiceID set the Service ID of the service
	 *
	 * @param		[in]  ServiceID - New Service ID to set
	 * @param		[out] none
	 * @return		SMPVoid
	 * @see
	 * @remark
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	virtual SMPVoid SetServiceID(SMPUint i);
	/**
	 * @brief
	 *		SetSocketID set the socket handler used in the service
	 *
	 * @param		[in]  HDlnaSocket - New socket Handler
	 * @param		[out] none
	 * @return		SMPVoid
	 * @see
	 * @remark	   Not Implemented
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	virtual SMPVoid SetSocketID(HSMPSocket socket);
	/**
	 * @brief
	 *		SetUniqueID set the UniqueID to identify the service
	 *
	 * @param		[in]  pUniqueID - ID to identify the service
	 * @param		[out] none
	 * @return		SMPVoid
	 * @see
	 * @remark	   Not Implemented
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	virtual SMPVoid SetUniqueID(SMPString* pUniqueID);
	/**
	 * @brief
	 *		ProcessTimerEvent handles UI request
	 *
	 * @param      [in]  NotifyEvent	-  service identifier
	 * @param      [in]  Command		-  Command from UI
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see
	 * @remark	   Actually UI request is not handled
	 * @ingroup    UNSUBSCRIBE	 	 
	*/
	virtual SMPVoid ProcessApplicationEvent( Command* pSvcCom);


	SMPString* toString(SMPVoid);
private :
    /**
	 * @brief
	 *		__SendUnsubscribeResponse creates the response message for the unsubscribtion request and
	 *  send the response message to requested client
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @return	  SMPVoid
	 * @remark	   None
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	SMPInt __SendUnsubscribeResponse(HTTPInfo* pHTTPInfo);
	/**
	 * @brief
	 *		__IdentifyService helps to indentify the service to which the subscribtion request has recevied.
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [out] none
	 * @return	   UPnPService - the service which subscribtion has requested
	 * @see		   SUBSCRIBE::ProcessSocketEvent()
	 * @remark	   None
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	UPnPService* __IdentifyService(HTTPInfo* pHTTPInfo);
	/**
	 * @brief
	 *		__GetSID gets the SID header value form the HTTP request(resubscribtion)
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [out]  char** pSID - SID header value
	 * @return	   success/failure - ie DLNA_SUCCCESS or SUBSCRIBE_SID_ERROR
	 * @remark	   None
	 * @ingroup    UNSUBSCRIBE	 	 
	 */
	SMPInt __GetSID(HTTPInfo* pHTTPInfo,SMPString** pSID) ;

	/**
	 * @brief
	 *		__SendSubscribeErrResponse sends subscription error response
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [in]  errNo
	 * @return	   success/failure - ie DLNA_SUCCCESS or SUBSCRIBE_SID_ERROR
	 * @remark	   None
	 * @ingroup    UNSUBSCRIBE	 
	 *	 
	 */

	SMPInt __SendSubscribeErrResponse(HTTPInfo* pHTTPInfo,SMPInt errNo);
private:
     /**
	 * @brief mServiceID holds the service ID given to the service by service manager
	 */
	SMPUint mServiceID;
	/**
	 * @brief   mpStatusNotifier holds the address to Status notifier which helps to send status of the service
	 */
	StatusNotifier* mpStatusNotifier;
	/**
	* @brief   socket descriptor
	*/
	HSMPSocket mSocketFD;
	/**
	* @brief   UPnPControlDevice instance
	*/
	UPnPControlDevice* mpUPnPDevice;
};


#endif // UNSUBSCRIBE_H

