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
* @file		NOTIFYClient.h
* @brief	This file has the class to generate and send the Notify message.
* @author	Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   Ashok									Added Functions for moderate event checking .ServiceEvent start the timer intially 
*											and the timer event start the timer if it required.

*	
*  
*/


#ifndef NOTIFYClient_H
#define NOTIFYClient_H


#include "SMPList.h"
#include "UPnPControlDevice.h"


/**
* @brief This class generates the GENA message and send the message to the Subscribers
*
* This class used when a service want to send a notification to the subscriber regarding the
* state change. This class also used in send the initial notification message when a user subscribe
* for a service.
*
*/
class NOTIFYClient : public Service
{
public :
    /**
	 * @brief	Constructor which initialises the fields Attributes used in NotifyClient class.
	 *			Create the mutex and List which is used to store the Notified Client Info.
	 *
	 * @param      [in]  serviceID (int)	- ServiceID assigned by the service Manager.
	 * @param      [in]  StatusNotifier* - To intimate status of the service to service manager
	 * @param      [out] none
	 * @return	   No return type
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 * @ingroup	   NOTIFYClient	
	 *
	 */
     	NOTIFYClient(StatusNotifier* pStatusNotifier, UPnPControlDevice* pUD);
    /**
	 * @brief	Destrctor deletes the field attributes used in the class
	 *			Create the mutex and List which is used to store the Notified Client Info.
	 *
	 * @param      [in]  none
	 * @param      [out] none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 * @ingroup	   NOTIFYClient		 
	 *
	 */
     ~NOTIFYClient();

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
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPVoid ProcessSocketReadEvent(HSMPSocket socketEvent, HTTPInfo* pHTTPInfo) ;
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
	 * @ingroup	   NOTIFYClient		 
	 */
	 SMPVoid ProcessTimerEvent(SMPString* pTimerName) ;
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
	 * @ingroup	   NOTIFYClient		 
	 *
	 */
	SMPVoid ProcessServiceEvent(NotifyEvent serviceEvent,SvcNotifyInfo* pServiceNotifyInfo);

	/**
	 * @brief
	 *		. ProcessSocketCloseEvent handles the service request from the other service. It handles
	 * socket close event.
	 *
	 * @param      [in]  SocketFd - socket descriptor
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 * @ingroup	   NOTIFYClient		 
	 *
	 */
	 
	SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd );

	/**
	 * @brief
	 *		. ProcessSocketWriteEvent handles the service request from the other service, unused by this class
	 *
	 * @param      [in]  pSocketWriteInfo
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 * @ingroup	   NOTIFYClient		 
	 *
	 */

    SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;

	/**
	 * @brief
	 *		GetUniqueID handles UI request
	 *
	 * @param      SMPVoid
	 * @param      [out] none
	 * @return	   char* Unique ID to identify the service
	 * @see
	 * @remark	   Always return NULL
	 * @ingroup	   NOTIFYClient		 
	*/
	SMPString* GetUniqueID( SMPVoid );
	/**
	 * @brief
	 *		GetSocketID gives the socket handler INFO
	 *
	 * @param      SMPVoid
	 * @param      [out] none
	 * @return	   HDlnaSocket Socket Handle used by the service
	 * @see
	 * @remark	   Only for initial Notification mesage.
	 * @ingroup	   NOTIFYClient		 
	 */
	HSMPSocket GetSocketID( SMPVoid );
	/**
	 * @brief
	 *		GetServiceID gives the Service ID of the service
	 *
	 * @param      SMPVoid
	 * @param      [out] none
	 * @return	   ServiceID - Service ID given by the service manager
	 * @see
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPUint GetServiceID( SMPVoid );
	/**
	 * @brief
	 *		SetServiceID set the Service ID of the service
	 *
	 * @param		[in]  ServiceID - New Service ID to set
	 * @param		[out] none
	 * @return		void
	 * @see
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPVoid SetServiceID(SMPUint i);
	/**
	 * @brief
	 *		SetSocketID set the socket handler used in the service, Unused by this class
	 *
	 * @param		[in]  HDlnaSocket - New socket Handler
	 * @param		[out] none
	 * @return		SMPVoid
	 * @see
	 * @remark	   Not Implemented
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPVoid SetSocketID(HSMPSocket socket);
	/**
	 * @brief
	 *		SetUniqueID set the UniqueID to identify the service, unused by this class
	 *
	 * @param		[in]  pUniqueID - ID to identify the service
	 * @param		[out] none
	 * @return		SMPVoid
	 * @see
	 * @remark	   Not Implemented
	 * @ingroup	   NOTIFYClient		 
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
	 * @ingroup	   NOTIFYClient		 
	*/
	SMPVoid ProcessApplicationEvent(Command* pSvcCom);

	/*int receiveHandler(HDlnaSocket  b, HTTPInfo *c);*/


		SMPString* toString(SMPVoid);
private :

	/**
	 * @brief
	 *		__NotifyState function generates the Notify message and send that message to the
	 *		URL which is passed to htis function. Then starts the timer for the response timeout
	 *
	 * @param		[in]  pszURL - URL where the notification message can be sent
	 * @return		success or Failure  (on Success CORE_SUCCESS , on Failure CORE_FAILED)
	 * @see		   NOTIFYClient::ProcessTimerEvent()  NOTIFYClient::ProcessServiceEvent()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
 	SMPInt __NotifyState(const SMPString* pszURL);
    /**
	 * @brief
	 *		__NotifyStateChange function generates the Notify message and send that message to
	 *		all the subscriber. Then starts the timer for each request to find the check the timeout
	 *
	 * @param		[in]  none
	 * @return		success or Failure  (on Success CORE_SUCCESS , on Failure CORE_FAILED)
	 * @see		   NOTIFYClient::ProcessTimerEvent()  NOTIFYClient::ProcessServiceEvent()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
 	SMPInt __NotifyStateChange(const UPnPDevice& upnpDevice, SMPString* stateName);

	/**
	 * @brief
	 *		__CreateNotifyXMLBody function generates the GENA message. It checks for the eventable state varibales
	 *		and creates the GENA message.
	 *
	 * @param		[in]  none
	 * @param		[out] GENAMsg - GENA message to be sent as notification message
	 * @return		GenaMsgLenght - return the message lenth of the NOtification GENA msg
	 * @see		   NOTIFYClient::ProcessTimerEvent() , NOTIFYClient::__NotifyState(),NOTIFYClient::__NotifyStateChange()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPInt __CreateNotifyXMLBody(SMPString** pszGENAMsg);
	/**
	 * @brief
	 *		__NotifyStateChange function generates the Notify message and send that message to
	 *		all the subscriber. Then starts the timer for each request to find the check the timeout
	 *
	 * @param		[in]  none
	 * @return		success or Failure  (on Success CORE_SUCCESS , on Failure CORE_FAILED)
	 * @see		   NOTIFYClient::ProcessTimerEvent()  NOTIFYClient::ProcessServiceEvent()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPInt __NotifyStateChange( SMPVoid );

	/**
	 * @brief
	 *		__NotifyMultiCastEvent function generates the MultiCast Notify message and send that message
	 *		to all the devices.
	 *
	 * @param		[in]  none
	 * @return		success or Failure  (on Success CORE_SUCCESS , on Failure CORE_FAILED)
	 * @see		   NOTIFYClient::ProcessTimerEvent()  NOTIFYClient::ProcessServiceEvent()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPInt __NotifyMultiCastEvent( SMPVoid );

private :
	/**
	 * @brief
	 *		__ParseUrl function helps to parse the URL and get the server name, resource
	 *		path and port number seperatly
	 *
	 * @param		[in]  URL
	 * @param		[out]  Server name used in the URL
	 * @param		[out]  Resource Path used in the URL
	 * @param		[out]  port number used in the URL
	 * @return		success or Failure  (on Success CORE_SUCCESS , on Failure CORE_FAILED)
	 * @see		    NOTIFYClient::__NotifyState() NOTIFYClient::__NotifyStateChange()
	 *				NOTIFYClient::__CreateNotifyHeader()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPInt  __ParseUrl(const SMPString* pUrl,  SMPString** pServerIP , SMPString** pResourcePath, SMPInt* pnConnectingPort);
	/**
	 * @brief
	 *		__GetUrlInfo function helps to get the phost name and the port from the URLpassed
	 *
	 * @param		[in]  URL
	  * @param		[out]  Host name
	   * @param		[out]  port number
	 * @return		success or Failure  (on Success CORE_SUCCESS , on Failure CORE_FAILED)
	 * @see		   NOTIFYClient::__ParseUrl()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPInt __GetUrlInfo(const SMPString * pServerUrl,SMPString *pHost, SMPInt *pPort);
	/**
	 * @brief
	 *		__GetPortNumber function helps to get the port number from the URL passed
	 *
	 * @param		[in]  URL
	 * @return		port number
	 * @see		   NOTIFYClient::__ParseUrl()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPInt __GetPortNumber(IN const SMPString *pUrl);
	/**
	 * @brief
	 *		__FindHttpNode function helps to find the resource path of the URL passed
	 *
	 * @param		[in]  URL
	 * @return		pointer to the Resource PATH
	 * @see		   NOTIFYClient::__ParseUrl()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPString* __FindHttpNode(IN const SMPString* szUrl);

	/**
	 * @brief
	 *		__CreateNotifyHeader function generates the HTTP Header for Notification message.
	 *
	 * @param		[in]  UPnPSubscription - Holds the info about the Subscriber to whom message has to sent
	 * @param		[in]  nContentLength - Lenght of the GENA Message
	 * @param		[out] pNotifyHeader - HTTP header data
	 * @return		success or Failure  (on Success CORE_SUCCESS , on Failure CORE_FAILED)
	 * @see		   NOTIFYClient::ProcessTimerEvent() , NOTIFYClient::__NotifyState(),NOTIFYClient::__NotifyStateChange()
	 * @remark
	 * @ingroup	   NOTIFYClient		 
	 */
	SMPInt  __CreateNotifyHeader(IN const SMPString* pURL, IN UPnPSubscription* pSubscription,IN SMPInt nContentLength,OUT SMPString** pNotifyHeader);


	 SMPVoid __CreateTimer();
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
	 * @brief mCurrentEvent hold the event type (Notify to single subscriber or notify state change)
	 */
	NotifyEvent  mCurrentEvent;  //selab
	/**
	 * @brief mUPnPSubscription points to the Subscriber to whom initial notification has to be sent
	 */
	UPnPSubscription*  mUPnPSubscription;
	/**
	 * @brief mUPnPService points to the service to which the state variable belongs or to the subscriber belongs
	 */
	UPnPService*  mUPnPService;
	/**
	 * @brief MStateVariable points to the statvarible whoes sttaus has to be notified
	 */
	StateVariable* mStateVariable;
	/**
	 * @brief   mpStatusNotifier holds the address to Status notifier which helps to send status of the service
	 */
	StatusNotifier* mpStatusNotifier;
	/**
	* @brief   UPnPControlDevice instance
	*/
	UPnPControlDevice* mpUPnPControlDevice;

	/**
	* @brief   SMPList instance
	*/
	SMPList* mpMultiStateVarList;

	/**
	* @brief   Timer ID For Moderate Event
	*/
	HSMPTimer mhNTTMTimerID;
};

 
#endif // NOTIFYClient_H

