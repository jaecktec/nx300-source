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
* @file		SUBSCRIBE.h
* @brief	This file has the class to handle and maintain a subscribtion.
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

#ifndef SUBSCRIBE_H
#define SUBSCRIBE_H

#include "HTTPSubscription.h"
#include <StatusNotifier.h>
#include "UPnPControlDevice.h"
#include "SMPList.h"
#include "HTTPUtility.h"

#define SUBSCRIBE_RETRY_RESPONSE	(0)
#define RE_SUBSCRIBE_RETRY_RESPONSE	(1)
#define ERROR_RETRY_RESPONSE	(2)
#define ERROR_RETRY_RESPONSE_CLOSE_SERVICE	(3)

/**
* @brief This class handles all the subscribtion and resubscribtion.
*
* This class is used to handle the subscribtion and resubscribtion and it chceks for the timeout
* of the subscribtion and removes the subscribtion.
*
*/
class SUBSCRIBE : public HTTPSubscription
{
public :
    /**
	 * @brief
	 *		Constructor which initialises the fields Attributes used in SUBSCRIBE class.
	 *
	 * @param      [in] StatusNotifier* pStatusNotifier, UPnPControlDevice instance
	 * @param      [in] UPnPControlDevice* pUD, UPnPControlDevice instance
	 * @return	   No return type
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE	 
	 *
	 */
	 SUBSCRIBE(IN StatusNotifier* pStatusNotifier, IN UPnPControlDevice* pUD) ;
	/**
	 * @brief
	 *		Destrctor deletes the field attributes used in the class
	 *
	 * @param      none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE	 
	 *
	 */
	~SUBSCRIBE();

public :

	/**
	 * @brief
	 *		ProcessSocketEvent handles the request from the server. It differentiate the subscribtion
	 *		message , resubscribtion message and the error message
	 *
	 * @param      [in]  eventType		- Event to differentiate the scoket event (READ,WRITE)
	 * @param      [in]  HTTPInfo		- Contains Inforamtion about the HTTP packet received
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see		   HTTPHandlerRegister::InvokeService()
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *
	 */
	 virtual SMPVoid ProcessSocketReadEvent(HSMPSocket socketEvent, HTTPInfo* pHTTPInfo);
	/**
	 * @brief
	 *		ProcessTimerEvent handles the timer time out condition
	 *		When the timer timesout this message will delete the subscribtion from the List of
	 *		subscrition for service.
	 * @param      [in]  szTimerName	- Timer name used while creating the timer(helps to identify which timer timed out)
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see		   ServiceManager::__TimerCallback()
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *
	 */
	virtual SMPVoid ProcessTimerEvent(SMPString* pTimerName);
	/**
	 * @brief
	 *		. ProcessServiceEvent handles the service request from the other service. It handles
	 * other service request to delete the subscribtion service
	 * @param      [in]  NotifyEvent	- Event to differentiate the Initial notification and
	 *									  Notification for state change.
	 * @param      [in]  SvcNotifyInfo* - Information need for the notification.
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   none
	 * @ingroup	   SUBSCRIBE	 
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
	 * @ingroup	   SUBSCRIBE	 
	 *
	 */
	virtual SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd ) ;

	/**
	 * @brief
	 *		. ProcessSocketWriteEvent handles the service request from the other service. It handles
	 * socket write event.
	 * @param      [in]  pSocketWriteInfo	- Socket write event
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   none
	 * @ingroup	   SUBSCRIBE	 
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
	 * @ingroup	   SUBSCRIBE
	 *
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
	 * @ingroup	   SUBSCRIBE
	 *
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
	 * @ingroup	   SUBSCRIBE
	 *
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
	 * @ingroup	   SUBSCRIBE
	 *	 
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
	 * @ingroup	   SUBSCRIBE
	 *	 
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
	 * @ingroup	   SUBSCRIBE
	 *	 
	*/
	virtual SMPVoid ProcessApplicationEvent( Command* pSvcCom);

	SMPString* toString(SMPVoid);
private :

	/**
	 * @brief
	 *		__IdentifyService helps to indentify the service to which the subscribtion request has recevied.
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [out] none
	 * @return	   UPnPService - the service which subscribtion has requested
	 * @see		   SUBSCRIBE::ProcessSocketEvent()
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *	 
	 */
  	UPnPService* __IdentifyService(HTTPInfo* pHTTPInfo);
	/**
	 * @brief
	 *		__SendSubscribeResponse creates the response message for the subscribtion request and
	 *  send the response message to requested client
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [in] UPnPSubscription* pSubscription - Subscription Info recevied
	 * @return	   success/failure - ie DLNA_SUCCCESS or CORE_FAILED
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *	 
	 */
	SMPInt __SendSubscribeResponse(HTTPInfo* pHTTPInfo,UPnPSubscription* pSubscription);
	/**
	 * @brief
	 *		__ProcessReSubscribeMsg parses the re-subscribtion request and modify the subscrition timeout
	 *		Then send the response for the request. It also starts the timer to check
	 *      for the new subscribtion timeout
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [in] UPnPService* pUPnPService - Service to which the subscribtion request has received
	 * @return	    success/failure - ie DLNA_SUCCCESS or CORE_FAILED
	 * @see		   SUBSCRIBE::ProcessSocketEvent()
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *	 
	 */
	SMPInt __ProcessReSubscribeMsg(UPnPService* pUPnPService,HTTPInfo* pHTTPInfo) ;
	 /**
	 * @brief
	 *		__ProcessSubscribeMsg parses the subscribtion request and add the subscrition to the list
	 *		of subscribtions. Then send the response for the request. It also informs the
	 *      notifyClient to send the initial notify message and starts the timer to check
	 *      for the subscribtion timeout
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [in] UPnPService* pUPnPService - Service to which the subscribtion request has received
	 * @return	    success/failure - ie DLNA_SUCCCESS or CORE_FAILED
	 * @see		   SUBSCRIBE::ProcessSocketEvent()
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *	 
	 */
	SMPInt __ProcessSubscribeMsg(UPnPService* pUPnPService,HTTPInfo* pHTTPInfo);
	/**
	 * @brief
	 *		__GetCallBackURL gets the timeout header value form the HTTP request
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [out]  DLNAList** listCallbackURL - List of callback url in the request message
	 * @return	   success/failure - ie DLNA_SUCCCESS or CORE_FAILED
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *	 
	 */
	SMPInt __GetCallBackURL(HTTPInfo* pHTTPInfo,SMPList** listCallbackURL);
	/**
	 * @brief
	 *		__GetNT gets the NT header value form the HTTP request
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [out] char** pNT - NT headre value
	 * @return	   success/failure - ie DLNA_SUCCCESS or SUBSCRIBE_NT_ERROR
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *	 
	 */
	SMPInt __GetNT(HTTPInfo* pHTTPInfo,SMPString** pNT);
	/**
	 * @brief
	 *		__GetTimeout gets the timeout header value form the HTTP request
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	* @param      [out]  int& * timeOut - tIMEOUT header value
	 * @return	   success/failure - ie DLNA_SUCCCESS or SUBSCRIBE_ERROR
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *	 
	 */
	SMPInt __GetTimeout(HTTPInfo* pHTTPInfo,SMPInt& timeOut);
	/**
	 * @brief
	 *		__GetSID gets the SID header value form the HTTP request(resubscribtion)
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [out]  char** pSID - SID header value
	 * @return	   success/failure - ie DLNA_SUCCCESS or SUBSCRIBE_SID_ERROR
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *	 
	 */
	SMPInt __GetSID(HTTPInfo* pHTTPInfo ,SMPString** pSID);

	/**
	 * @brief
	 *		__SendSubscribeErrResponse sends subscription error response
	 *
	 * @param      [in]  HTTPInfo* pHTTPInfo	- Info about the http request recevied
	 * @param      [in]  errNo
	 * @return	   success/failure - ie DLNA_SUCCCESS or SUBSCRIBE_SID_ERROR
	 * @remark	   None
	 * @ingroup	   SUBSCRIBE
	 *	 
	 */
	SMPInt __SendSubscribeErrResponse(HTTPInfo* pHTTPInfo,SMPInt errNo);
private:
    /**
	 * @brief mServiceID holds the service ID given to the service by service manager
	 */
	SMPInt mServiceID;
	/**
	 * @brief mUPnPService points to the service to which the subscribtion has been requested
	 */
 	UPnPService* mpUPnPService;
	/**
	 * @brief   mpStatusNotifier holds the address to Status notifier which helps to send status of the service
	 */
	StatusNotifier* mpStatusNotifier;
	/**
	 * @brief   mSID holds the SID received for the subscription
	 */
	SMPString* mSID;
	/**
	* @brief   socket descriptor
	*/
	HSMPSocket mSocketFD;
	/**
	* @brief   Retry status
	*/
	SMPInt fRetryStatus;
	/**
	* @brief   UPnPControlDevice instance
	*/
	UPnPControlDevice* mpUPnPControlDevice;

	/**
	* @brief   HSMPTimer instance
	*/
	HSMPTimer	mhTimerID;

};


#endif // SUBSCRIBE_H

