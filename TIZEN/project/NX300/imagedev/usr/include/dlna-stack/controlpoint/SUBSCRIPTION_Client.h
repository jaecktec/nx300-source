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
* @file		SUBSCRIPTION_Client.h
* @brief	This file has the class to handle the subscription, unsubscription and renewing activities
* @author	Saravanan SG
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/



#ifndef SUBSCRIPTION_Client_H
#define SUBSCRIPTION_Client_H

#include "CoreErrorCode.h"
#include "StatusNotifier.h"
#include "Service.h"
#include "UPnPDevice.h"
#include "UPnPService.h"
#include "Command.h"
#include "UPnPHelper.h"
#include "UPnPCPDevice.h"


#define DEFAULT_SUBSCRIPTION_TIMEOUT 		300
#define DEFAULT_REQUEST_SIZE				1024
#define THIRTY_SEC_TIMER					30000


typedef enum
{
	NOT_SUBSCRIBED,
	SUBSCRIBE,
	RENEW,
	UNSUBSCRIBE,
	EXPIRY
} SUBSCRIPTION_TYPE ;


/**
* @brief This class handles the subscription, unsubscription and renewing activities
*
* This class is used when DMC wants to send subscription, unsubscription and renew.
*/

class SUBSCRIPTION_Client : public Service
{

public :
	/**
	 * @brief SUBSCRIPTION_Client
	 *		Constructor which initialises the fields Attributes used in SUBSCRIPTION_Client class.
	 *		Create the mutex and List which is used to store the Notified Client Info.
	 *
	 * @param      [in]  pStatusNotifier - StatusNotifier object pointer
	 * @param      [out] none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 *
	 */

	SUBSCRIPTION_Client( StatusNotifier* pStatusNotifier, UPnPCPDevice* pUPnPCP );

	/**
	 * @brief SUBSCRIPTION_Client
	 *		Destrctor deletes the field attributes used in the class
	 *
	 * @param      [in]  none
	 * @param      [out] none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 */

      ~SUBSCRIPTION_Client();

	/**
	 * @brief SetUniqueID
	 *		SetServiceID set the Service ID of the service
	 *
	 * @param      [in]  iServiceId - Service Id
	 * @param      [out] none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 */
	SMPVoid SetServiceID( SMPUint iServiceId ) ;

	/**
	 * @brief SetSocketID
	 *		SetSocketID set the socket handler used in the service
	 *
	 * @param      [in]  socket - Socket id
	 * @param      [out] none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 */
	SMPVoid SetSocketID(HSMPSocket socket);

	/**
	 * @brief SetUniqueID
	 *		SetUniqueID sets the unique id used in the service
	 *
	 * @param      [in]  pUniqueID - Unuique Id
	 * @param      [out] none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 */
	SMPVoid SetUniqueID(SMPString* pUniqueID);

	/**
	 * @brief GetUniqueID
	 *		GetUniqueID gets the unique id used in the service
	 *
	 * @param      [in]  None
	 * @param      [out] None
	 * @return	  char* - Unique ID
	 * @see
	 * @remark	   None
	 */
	SMPString* GetUniqueID( SMPVoid );

	/**
	 * @brief GetSocketID
	 *		GetSocketID gets the socket id used in the service
	 *
	 * @param      [in]  None
	 * @param      [out] None
	 * @return	 HDlnaSocket- Socket id
	 * @see
	 * @remark	   None
	 */
	HSMPSocket GetSocketID( SMPVoid );

	/**
	 * @brief GetServiceID
	 *		GetServiceID gets the service id used in the service
	 *
	 * @param      [in]  None
	 * @param      [out] None
	 * @return	 SMPUint - ServiceID
	 * @see
	 * @remark	   None
	 */
	SMPUint GetServiceID( SMPVoid ) ;

	/**
	 * @brief ProcessApplicationEvent
	 *		ProcessApplicationEvent To Process the global event
	 *
	 * @param      [in]  pCommand- Command object, which holds the input
	 * @param      [out] None
	 * @return	 None
	 * @see
	 * @remark	   None
	 */
   	SMPVoid ProcessApplicationEvent( Command* pCommand ) ;

	/**
	 * @brief ProcessSocketEvent
	 *		ProcessSocketEvent To Process the socket event
	 *
	 * @param      [in]  hSocketFd- Scoket Fd or the socket event
	 * @param      [in]  pHttpinfo- Httpinfo structrue for the received data
	 * @param      [out] None
	 * @return	 None
	 * @see
	 * @remark	   None
	 */
  	 SMPVoid ProcessSocketReadEvent( HSMPSocket hSocketFd, HTTPInfo *pHttpinfo ) ;

	/**
	 * @brief ProcessTimerEvent
	 *		ProcessTimerEvent To Process timer event
	 *
	 * @param      [in]  pData- The timer name which has expired
	 * @param      [out] None
	 * @return	 None
	 * @see
	 * @remark	   None
	 */
   	SMPVoid ProcessTimerEvent( SMPString* pData ) ;

	/**
	 * @brief ProcessServiceEvent
	 *		ProcessServiceEvent To Process service event
	 *
	 * @param      [in]  NotifyEvent	- Event to differentiate the Initial notification and
	 *									  Notification for state change.
	 * @param      [in]  SvcNotifyInfo* - Information need for the notification.
	 * @param      [out] none
	 * @return	   SMPVoid
	 * @see		   ServiceManager::NotifyServiceStatus()
	 * @remark	   None
	 */
	SMPVoid ProcessServiceEvent(NotifyEvent serviceEvent,SvcNotifyInfo* pServiceNotifyInfo);


    SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;

	SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd );
	
	UPnPHelper* m_hUPnPHelper;

	SMPString* toString(SMPVoid);

 private:
		HSMPTimer			mhExpireTimerId;
		HSMPTimer			mhRequestTimerId;
		SMPString*			hExpireTimerName	;
		SMPString*			hRequestTimerName;
		SMPString*			targetDeviceUDN;
		SMPString*			targetSID;
		SMPString*			targetEventURL;
		SMPString*			ServiceEventURL;
		SMPString*			pDeviceServiceID;
 private :


	/**
	 * @brief mSubscriptionType To hold the subscription type
	 */
	SUBSCRIPTION_TYPE mSubscriptionType;

	/**
	 * @brief mpDevice To hold the Device information
	 */
	UPnPDevice* mpDevice ;

	UPnPService* mpService;

	/**
	 * @brief mpStatusNotifier To hold the Status Notifier pointer
	 */
	StatusNotifier* mpStatusNotifier ;

	/**
	 * @brief mpUPnPCPDevice To hold the UPnPCPDevice pointer
	 */
	UPnPCPDevice* mpUPnPCPDevice;

	/**
	 * @brief mSocket To hold the client socket
	 */
	HSMPSocket mSocket ;

	/**
	 * @brief mServiceId To hold the service Id
	 */
	SMPInt mServiceId;

	/**
	 * @brief mpszUniqueId To hold the unique Id
	 */
	SMPString* mpszUniqueId ;


	/**
	 * @brief __HandleSubscribeRequest
	 *		__HandleSubscribeRequest To Handle the subscribe request
	 *
	 * @param      pParam- UPnPDevice Information.
	 * @param      [out] none
	 * @return	 int - Status
	 * @see
	 * @remark	   None
	 */
	SMPInt __HandleSubscribeRequest(  SMPAny* pParam );

	/**
	 * @brief __HandleUnsubscribeRequest
	 *		__HandleUnsubscribeRequest To Handle the unsubscribe request
	 *
	 * @param      [in] none
	 * @param      [out] none
	 * @return	 int - Status
	 * @see
	 * @remark	   None
	 */
	SMPInt __HandleUnsubscribeRequest(  SMPVoid);

	/**
	 * @brief __SubscribeDevice
	 *		__SubscribeDevice To Handle the subscribe request
	 *
	 * @param      [in] pDevice- UPnPDevice information for which subscription has to happen
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - Status
	 * @see
	 * @remark	   None
	 */
	CORE_ERROR_CODE __SubscribeDevice( UPnPDevice* pDevice ) ;

	/**
	 * @brief __SubscribeService
	 *		__SubscribeService To Handle the subscribe request for a particular service
	 *
	 * @param      [in] pSerivce- UPnPService information for which subscription has to happen
	 * @param      [in] pszLocation - where subscription has to be sent
	 * @param      [in] pszCallback - Callback used for notification
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - Status
	 * @see
	 * @remark	   None
	 */
	CORE_ERROR_CODE __SubscribeService ( SMPVoid );

	/**
	 * @brief __UnSubscribeService
	 *		__UnSubscribeService To Handle the unsubscribe request for a particular service
	 *
	 * @param      [in] pSerivce- UPnPService information for which unsubscription has to happen
	 * @param      [in] pszLocation - where unsubscription has to be sent
	 * @param      [in] pszCallback - Callback used for notification
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - Status
	 * @see
	 * @remark	   None
	 */
	CORE_ERROR_CODE __UnSubscribeService (  SMPVoid );

	/**
	 * @brief __UpnpCpSubscribe
	 *		__UpnpCpSubscribe To Handle the subscribe request for a particular service
	 *
	 * @param      [in] pszEventSubUrl- Event url for which subscription has to be sent
	 * @param      [in] pszLocation - where subscription has to be sent
	 * @param      [in] pszCallback - Callback used for notification
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - Status
	 * @see
	 * @remark	   None
	 */
	HSMPSocket  __UpnpCpSubscribe( const SMPString* strDeviceIP, SMPInt nDevicePort, const SMPString* strHost, const SMPString* strEventPath, const SMPString* pszCallback );

	/**
	 * @brief __UpnpCpUnSubscribe
	 *		__UpnpCpUnSubscribe To Handle the unsubscribe request for a particular service
	 *
	 * @param      [in] pszEventSubUrl- Event url for which unsubscription has to be sent
	 * @param      [in] pszLocation - where unsubscription has to be sent
	 * @param      [in] pszCallback - Callback used for notification
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - Status
	 * @see
	 * @remark	   None
	 */
	CORE_ERROR_CODE __UpnpCpUnSubscribe( const SMPString* strDeviceIP, SMPInt nDevicePort,
		const SMPString* strHost, const SMPString *strEventPath, const SMPString* pszSID );

	/**
	 * @brief __UpnpCpRenew
	 *		__UpnpCpRenew To Handle the Renew request for a particular service
	 *
	 * @param      [in] pszEventSubUrl- Event url for which Renew has to be sent
	 * @param      [in] pszLocation - where Renew has to be sent
	 * @param      [in] pszCallback - Callback used for notification
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - Status
	 * @see
	 * @remark	   None
	 */
	CORE_ERROR_CODE __UpnpCpRenew( const SMPString* strDeviceIP, SMPInt nDevicePort,
		const SMPString* strHost, const SMPString *strEventPath, const SMPString* pszSID,  SMPInt* piTimeOut );


	/**
	 * @brief __ParseHeaderResponse
	 *		__ParseHeaderResponse To Parse the header for the HTTP response
	 *
	 * @param      [in] pszBuf- Http header
	 * @param      [out] none
	 * @return	 int - Status
	 * @see
	 * @remark	   None
	 */
	SMPInt __ParseHeaderResponse(SMPString *pszBuf);


	/**
	* @brief __SetSubscriptionDetails
	*		__SetSubscriptionDetails To set the subscription details
	*
	* @param      [in] pszEventUrl- event url information
	* @param      [in] pSubscription - Subscription information
	* @param      [out] none
	* @return	 CORE_ERROR_CODE - Status
	* @see
	* @remark	   None
	*/
	CORE_ERROR_CODE __SetSubscriptionDetails( SMPString* pszEventUrl, UPnPSubscription* pSubscription ) ;

	/**
	* @brief __ChangeSubscriptionDetails
	*		__ChangeSubscriptionDetails To change the subscription details
	*
	* @param      [in] pszEventUrl- event url information
	* @param      [in] pszSID - SID information
	* @param      [in] iTimeout - Timeout value
	* @param      [out] none
	* @return	 CORE_ERROR_CODE - Status
	* @see
	* @remark	   None
	*/
	CORE_ERROR_CODE __ChangeSubscriptionDetails( SMPString* pszEventUrl, SMPString* pszSID, SMPInt iTimeout ) ;


	SMPVoid __SendSubscribeErrorResponse( SMPVoid);

};


#endif // SUBSCRIPTION_Client_H


