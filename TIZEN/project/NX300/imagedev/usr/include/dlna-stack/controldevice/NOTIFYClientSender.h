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
* @file		NOTIFYClientSender.h
* @brief	This file has the class to generate and send the Notify message.
* @author	Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef NOTIFY_CLIENT_SENDER_H
#define NOTIFY_CLIENT_SENDER_H


#include "SMPList.h"
#include "UPnPControlDevice.h"
#include "NOTIFYSendingInfo.h"


/**
* @brief This class generates the GENA message and send the message to the Subscribers
*
* This class used when a service want to send a notification to the subscriber regarding the
* state change. This class also used in send the initial notification message when a user subscribe
* for a service.
*
*/
class NOTIFYClientSender : public Service
{
public :
    /**
	 * @brief
	 *		Constructor which initialises the fields Attributes used in NotifyClient class.
	 *		Create the mutex and List which is used to store the Notified Client Info.
	 *
	 * @param      [in]  serviceID (int)	- ServiceID assigned by the service Manager.
	 * @param      [in]  StatusNotifier* - To intimate status of the service to service manager
	 * @param      [out] none
	 * @return	   No return type
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 * @ingroup	   NOTIFYClientSender		 
	 *
	 */
     	NOTIFYClientSender(StatusNotifier* pStatusNotifier, UPnPControlDevice* pUD);
    /**
	 * @brief
	 *		Destrctor deletes the field attributes used in the class
	 *		Create the mutex and List which is used to store the Notified Client Info.
	 *
	 * @param      [in]  none
	 * @param      [out] none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 * @ingroup	   NOTIFYClientSender	 
	 *
	 */
     ~NOTIFYClientSender();

public :
    /**
	 * @brief
	 *		ProcessSocketEvent handles the response from the server to which notification was sent and
	 *		If intial notification response received, notify service manager to stop the service and
	 *		timer used. If Response for state varible change is received, delete the info of the notification
	 *		from the List of notified servers and notify service manager to stop the service and
	 *		timer used.
	 *
	 * @param      [in]  eventType		- Event to differentiate the scoket event (READ,WRITE)
	 * @param      [in]  HTTPInfo		- Contains Inforamtion about the HTTP packet received
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see		   HTTPHandlerRegister::callReceiveHandler()
	 * @remark	   None
	 * @ingroup	   NOTIFYClientSender	 
	 */
	 SMPVoid ProcessSocketReadEvent(HSMPSocket socketEvent, HTTPInfo* pHTTPInfo);
	/**
	 * @brief
	 *		ProcessTimerEvent handles the timer time out condition
	 *		When notification message time out, it will try to send the notification message to other
	 *		callback URL. If there is no callback URL, Service will notify the service manager to stop the service
	 *
	 * @param      [in]  szTimerName	- Timer name used while creating the timer(helps to identify which timer timed out)
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see		   ServiceManager::__TimerCallback()
	 * @remark	   None
	 * @ingroup	   NOTIFYClientSender	 
	 */
	SMPVoid ProcessTimerEvent(SMPString* pTimerName);
	/**
	 * @brief
	 *		. ProcessServiceEvent handles the service request from the other service. It handles
	 * state variable change event and handles the event for sending initial notification to the
	 * subscriber with all the eventable state variables status.
	 *
	 * @param      [in]  NotifyEvent	- Event to differentiate the Initial notification and
	 *									  Notification for state change.
	 * @param      [in]  SvcNotifyInfo* - Information need for the notification.
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 * @ingroup	   NOTIFYClientSender	 
	 *
	 */
	SMPVoid ProcessServiceEvent(NotifyEvent serviceEvent,SvcNotifyInfo* pServiceNotifyInfo);

	/**
	 * @brief
	 *		. ProcessSocketCloseEvent handles the service request from the other service. It handles
	 * socket close event.
	 *
	 * @param      [in]  SocketFd - Socket descriptor
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 * @ingroup	   NOTIFYClientSender	 
	 *
	 */
	SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd );

	/**
	 * @brief
	 *		. ProcessSocketWriteEvent handles the service request from the other service, unused by this class.
	 *
	 * @param      [in]  pSocketWriteInfo - socket write info
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 * @ingroup	   NOTIFYClientSender	 
	 *
	 */
    SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;

	/**
	 * @brief
	 *		GetUniqueID handles UI request, unused by this class
	 *
	 * @param      [in]  NotifyEvent	-  Service Identifier
	 * @param      [in]  Command		-  Command from UI
	 * @param      [out] none
	 * @return	   char* Unique ID to identify the service
	 * @see
	 * @remark	   Always return NULL
	 * @ingroup	   NOTIFYClientSender	 
	*/
	SMPString* GetUniqueID( SMPVoid );
	/**
	 * @brief
	 *		GetSocketID gives the socket handler INFO
	 *
	 * @param      [in]  SMPVoid
	 * @param      [out] none
	 * @return	   HDlnaSocket Socket Handle used by the service
	 * @see
	 * @remark	   Only for initial Notification mesage.
	 * @ingroup	   NOTIFYClientSender	 
	 */
	HSMPSocket GetSocketID( SMPVoid );
	/**
	 * @brief
	 *		GetServiceID gives the Service ID of the service
	 *
	 * @param      [in]  SMPVoid
	 * @param      [out] none
	 * @return	   ServiceID - Service ID given by the service manager
	 * @see
	 * @remark
	 * @ingroup	   NOTIFYClientSender	 
	 */
	SMPUint GetServiceID( SMPVoid );
	/**
	 * @brief
	 *		SetServiceID set the Service ID of the service
	 *
	 * @param		[in]  ServiceID - New Service ID to set
	 * @param		[out] none
	 * @return		SMPVoid
	 * @see
	 * @remark
	 * @ingroup	   NOTIFYClientSender	 
	 */
	SMPVoid SetServiceID(SMPUint i);
	/**
	 * @brief
	 *		SetSocketID set the socket handler used in the service
	 *
	 * @param		[in]  HDlnaSocket - New socket Handler
	 * @param		[out] none
	 * @return		SMPVoid
	 * @see
	 * @remark	   Not Implemented
	 * @ingroup	   NOTIFYClientSender	 
	 */
	SMPVoid SetSocketID(HSMPSocket socket);
	/**
	 * @brief
	 *		SetUniqueID set the UniqueID to identify the service
	 *
	 * @param		[in]  pUniqueID - ID to identify the service
	 * @param		[out] none
	 * @return		SMPVoid
	 * @see
	 * @remark	   Not Implemented
	 * @ingroup	   NOTIFYClientSender	 
	 */
	SMPVoid SetUniqueID(SMPString* pUniqueID);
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
	 * @ingroup	   NOTIFYClientSender	 
	*/
	SMPVoid ProcessApplicationEvent(Command* pSvcCom);

		SMPString* toString(SMPVoid);
private :

private:

	/**
	 * @brief mServiceID holds the service ID given to the service by service manager
	 */
	SMPInt mServiceID;
	/**
	 * @brief  mhSockFD holds the socket handler created for the initial notification message
	 */
	HSMPSocket mhSockFD;
	/**
	 * @brief   mpStatusNotifier holds the address to Status notifier which helps to send status of the service
	 */
	StatusNotifier* mpStatusNotifier;
	/**
	* @brief   UPnPControlDevice instance
	*/
	UPnPControlDevice* mpUPnPControlDevice;
	/**
	* @brief   NotifySendingInfo
	*/
	NotifySendingInfo* mpNSI;
	/**
	* @brief   HSMPTimer instance
	*/
	HSMPTimer	mhNTTMTimerID;
	/**
	* @brief mCurrentEvent hold the event type (Notify to single subscriber or notify state change)
	*/
	SMPInt mCurrentEvent;
	/**
	* @brief mMutex - For syncronization between Asysnc select thread and application thread
	*	There is chance that after registering to Asyncselect thread in ProcessServiceEvent by cnc:SMPSendHttpRequestPacket , 
	*	async select thread can send the requeset and delete this service. still applicaiton will register to the timer with imporper instance.
	*	there is no lock for the sending the event by tthe application 
		instance. 
 	*/
	HSMPMutex mpMutex ;
};


#endif // NOTIFY_CLIENT_SENDER_H

