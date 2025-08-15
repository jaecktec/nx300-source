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
* @file		NOTIFY.h
* @brief	This file contains the class declaration which manages the Notify Server Service
* @author	Bharadwaj
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef NOTIFY_H
#define NOTIFY_H

#include "StatusNotifier.h"
#include "UPnPCPDevice.h"
#include "Service.h"

/**
* @brief This class handles the HTTP Notification messages sent by Control Devices
*
* This class instance will validate the header of the HTTP Notify messages and store the   \n
* XML body which comes with it. The evented variables which are sent as a part of this XML \n
* are stored in the corresponding state variable instances creates by Description Client   \n
* while parsing the service description file. Also, these are intimated to the UI in some cases.
*
*/
class NOTIFY : public Service
{

public :
     /**
		 * @brief 		Constructor is used to store the passed StatusNotifier address locally and to initialise other variables to NULL\n
		 *
		 * @param		[in]statusnotifier pointer
		 * @param		[in]Pointer to UPnPCPDevice Object
		 *
		 * @return		None
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
	 NOTIFY(StatusNotifier* passedStatusNotifier, UPnPCPDevice* pUPnPCP );


	 /**
		 * @brief		The destructor of the function must also free the memory allocated by service manager when calling SetUniqueID.\n
		 *				The SetUniqueID function sets the unique ID to the class member variable pAttUniqueID.\n
		 *				We will have to free the memory allocated by SetUniqueID in the destructor of this class.\n
		 *
		 * @param		None
		 *
		 * @return		None
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
	 ~NOTIFY();


	/**
		 * @brief		This function is invoked by the ServiceManager whenever there is some data on the corresponding registered socket.\n
		 *				Usually invoked by the Service manager for server services.\n
		 *
		 * @param		[in] First parameter-Socket Event Type. Second parameter-Contains data about the incoming packet
		 * @param		[in] HTTP Info.		 
		 *
		 * @return		None
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			__NotifyRecv
		 *
		 */
	 SMPVoid ProcessSocketReadEvent(HSMPSocket eventtype, HTTPInfo *pInfo);

	//SMPVoid NotifyServiceStatus(const Service& service);


	 /**
	 * @brief		This function is used by the ServiceManager class to retrieve the serviceID that was set when this instance was first created
	 *
	 * @param		SMPVoid
	 *
	 * @return		serviceID of this instance
	 *
	 * @warning		None
	 *
	 * @exception	None
	 *
	 * @see			None
	 *
	 */
	 SMPUint GetServiceID( SMPVoid );


	 /**
		 * @brief		This function is used by the ServiceManager class to set the serviceID when a new instance of this class is created
		 *
		 * @param		[in]The service ID for this instance passed by the Service Manager
		 *
		 * @return		SMPVoid
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
	 SMPVoid SetServiceID( SMPUint iServiceId );


	 /**
		 * @brief		This function is used by the ServiceManager class to get the UniqueID whenever needed by it
		 *
		 * @param		SMPVoid
		 *
		 * @return		Returns the uniqueID previously set(char*).
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
	 SMPString* GetUniqueID( SMPVoid ) ;


	 /**
		 * @brief		This function is used by the ServiceManager class to set the serviceID when a new instance of this class was created
		 *				The service manager would have allocated memory to this unique ID. The destructor implementation of this class should free it.
		 *
		 * @param		[in]Unique ID passed by the service manager-(char *)
		 *
		 * @return		SMPVoid
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
	 SMPVoid SetUniqueID(SMPString* pUniqueID);


	 /**
		 * @brief		This function is invoked by the Service Manager for client services
		 *				Unused by this class since it happens to be a server service
		 *
		 * @param		[in]First Parameter-Command
		 *
		 * @return		SMPVoid
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
	 SMPVoid ProcessApplicationEvent( Command* pCommand ) ;


	 /**
		 * @brief		This function is invoked by the Service Manager on the expiry of a timer started by this service.
		 *				Notify service will not have any timers, so this function will remain unused.
		 *
		 * @param		[in]First Parameter-(char*) Timer identifier-the timer's name
		 *
		 * @return		SMPVoid
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
	 SMPVoid ProcessTimerEvent(SMPString *);


	 /**
		 * @brief		This function is invoked by the Service Manager, and handles the socket close event. 
		 *
		 * @param		[in]First Parameter-Socket Descriptor
		 *
		 * @return		SMPVoid
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */

	 SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd );

	 /**
		 * @brief		This function is invoked by the Service Manager, and it handles socket write event, unused by this class
		 *
		 * @param		[in]First Parameter-Socket Write Info
		 *
		 * @return		SMPVoid
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
		 
     SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;


	 /**
		 * @brief		This function is invoked by the Service Manager, and it handles service event, unused by this class
		 *
		 * @param		[in]First Parameter-Service event
 		 * @param		[in]second Parameter-Service notify info
		 *
		 * @return		SMPVoid
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
		 
	 SMPVoid ProcessServiceEvent(NotifyEvent serviceEvent,SvcNotifyInfo* pServiceNotifyInfo);


	 /**
	 * @brief		This function returns the socketID
	 *
	 * @param		SMPVoid
	 *
	 * @return		SocketID
	 *
	 * @warning		None
	 *
	 * @exception	None
	 *
	 * @see			None
	 *
	 */
	 HSMPSocket GetSocketID(SMPVoid);


	 /**
		 * @brief		This function is invoked by the Service Manager to set the socketID
		 *
		 * @param		[in]First Parameter-SocketID
		 *
		 * @return		SMPVoid
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			None
		 *
		 */
	 SMPVoid SetSocketID(HSMPSocket socket);

	SMPString* toString(SMPVoid);

private :

	/**
		 * @brief		This function will be invoked by __NotifyRecv to validate the header according to specification in DLNA 2.0
		 *
		 * @param		[in]First Parameter-(char*) Multicast Notification packet header
		 *
		 * @return		Error code on failure, DLNA_SUCCESS on return.
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			__NotifyRecv
		 *
		 */
	SMPInt __ValidateMulticastHeader(SMPString* pHeader);

	/**
		 * @brief		This function will be invoked by __NotifyRecv to validate the header according to specification in DLNA 1.5
		 *				This function fills the pAttDevice and pAttService depending on where the notify message came from(using SID).
		 *				It also validates if the packets came in the right order using the SEQ field in the header.
		 *
		 * @param		[in]First Parameter-(char*) Notification packet header
		 *
		 * @return		Error code on failure, DLNA_SUCCESS on return.
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			__NotifyRecv
		 *
		 */
	 SMPInt __ValidateHeader(SMPString* pHeader);//, UPnPDevice * pObj);//Validates the received notify packet.

	 UPnPDevice* GetCorrespondingDevice( UPnPDeviceList* pDevices , SMPString* pCheckSID, 	UPnPSubscription**	existingSubsriber);

	 SMPString*  __GetHeaderValue(SMPString *header, SMPString * pszHeaderMethod);

	 /**
		 * @brief		This function is called from ProcessSocketEvent. It first sends the header to ValidateHeader function.
		 *				If the header is found valid, it then parses the body(which happens to be an XML notify message).
		 *				Depending on the last change value, a corresponding event is sent to the UI.
		 *
		 * @param		[in] First parameter-Socket descriptor. 
		 * @param		[in] Second parameter-Contains data about the incoming packet
		 * 
		 * @return		None
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			__NotifyRecv
		 *
		 */
	 SMPVoid  __NotifyRecv(HSMPSocket sockfd, HTTPInfo *pInfo);


	 /**
		 * @brief		This function is called from __NotifyRecv. If an error is found in the incoming packet, then this function is called to
		 *				send the corresponding error.
		 *
		 * @param		[in]First parameter-SocketID(The socket using which the response will be sent)
		 * @param		[in]Second parameter-ErrorType(Depending on what error is found in the notify message)
		 * @param		[in]Third parameter-The address to which the error message is to be sent
		 * @param		[in]Fourth parameter-The port to which the error message is to be sent
		 *
		 * @return		Returns TRUE if success, FALSE otherwise
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			__NotifyRecv
		 */
	 SMPBool __NotifyResponseError(HSMPSocket sockfd, SMPInt ErrorType, stSMPAddress strIP, SMPInt port);


	 /**
		 * @brief		This function is called from __NotifyRecv. If no error is found in the incoming packet, then this function is called to
		 *				send a 200 OK message.
		 *
		 * @param		[in]First parameter-SocketID(The socket using which the response will be sent)
		 * @param		[in]Second parameter-The address to which the error message is to be sent
		 * @param		[in]Third parameter-The port to which the error message is to be sent
		 *
		 * @return		DLNA_ERROR on failure, DLNA_SUCCESS if Ok
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			__NotifyRecv
		 *
		 */
	 SMPBool __NotifyResponseSendOK(HSMPSocket sockfd, stSMPAddress strIP, SMPInt port);


	 /**
		 * @brief		This function parses the Notify message sent by AVTS
		 *				This function is called from __NotifyRecv to parse the XML body, store the evented variables and intimate the
		 *				Transport state to the UI since it will showed to the user.
		 *
		 * @param		[in]First parameter-The body of the notification message
		 * @param		[in]Second parameter-The IP Address of the notification message
		 * @param		[in]Third parameter-The port number of the notification message
		 *	
		 * @return		DLNA_ERROR on failure, DLNA_SUCCESS if Ok
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			__NotifyRecv
		 */
	 SMPInt __ParseNotify ( UPnPService* pTargetDeviceService, SMPString* pSID, SMPString * pXmlData, SMPList** pOutEventList );

	 /**
		 * @brief		This function  updates the state var value from the event notification
		 *				
		 *
		 * @param		[in]pService parameter-Service of the Device like AVTService ..etc
		 * @param		[in]pStateVarName parameter- state variable name
		 * @param		[in]pStateVarVal parameter-state variable Value
		 *	
		 * @return		DLNA_ERROR on failure, DLNA_SUCCESS if Ok
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			__NotifyRecv
		 */
		 
	 SMPInt UpdateServiceStateVariable( UPnPService* pService,SMPString * pStateVarName,SMPString * pStateVarVal);

	 /**
		 * @brief		This function get the value of the attiribute .
		 *
		 * @param		[in]pAttribute parameter-Required Attribute Name
		 * @param		[in]pAttrlist parameter-attribute list

		 *	
		 * @return		DLNA_ERROR on failure, DLNA_SUCCESS if Ok
		 *
		 * @warning		None
		 *
		 * @exception	None
		 *
		 * @see			__NotifyRecv
		 */
		 
	 SMPString* __GetAttVal(const SMPChar* pAttribute  ,SMPString**  pAttrlist );


private :

////    Attributes    ////

	 /**
	 * @brief mServiceId To hold the service Id
	 */
		 SMPInt mServiceID;


	 /**
	 * @brief mServiceId To hold the service Id
	 */
	 HSMPSocket hSocket;

	 /**
	 * @brief StoredSeq To hold the SEQ number of the last arrived packet
	 */
	 SMPUint32 StoredSeq;


	 /**
	 * @brief mpStatusNotifier To hold the Status Notifier pointer
	 */
    	 StatusNotifier * pAttStatusNotifier;

	 /**
	 * @brief mpUPnPCPDevice To hold the UPnPCPDevice pointer
	 */
		UPnPCPDevice * mpUPnPCPDevice;


	 /*
	 * @brief pAttUniqueID To hold the unique Id
	 */
	 SMPString* pAttUniqueID;


	 /**
	 * @brief pAttDevice To hold the UPnPDevice that sent this notification message. Should be the current selected Server/Renderer.
	 */
	 UPnPDevice * pAttDevice;


	 /*
	 * @brief pAttDevice To hold the UPnPService that sent this notification message. Should be a service of the current selected Server/Renderer.
	 */
	 UPnPService * pAttService;

};


#endif // NOTIFY_H	

