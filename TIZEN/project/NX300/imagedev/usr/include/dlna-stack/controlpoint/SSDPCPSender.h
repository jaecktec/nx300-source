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
 * @file	SSDPCPSender.h
 * @brief	This file contains the definition of the class which manages the SSDPCPSender functionalities
 * @author 	Bharadwaj
 * @version   $1.0$
 */

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/


#ifndef SSDPCPSENDER_H_
#define SSDPCPSENDER_H_

#include "Service.h"
#include "StatusNotifier.h"
#include "Command.h"
#include "UPnPHelper.h"
#include "UPnPCPDevice.h"


/**
* @brief This class handles the MSearch sending part of DMC.
*
* This class instance will send an MSearch request and wait for the duration mentioned in the
* MX header before destroting itself and stopping the server which will receive MSearch responses.
*
*/
class SSDPCPSender  : public Service
{

public :

	/**
		* This API is a default constructor for SSDPCPSender, Constructor is used to store the passed StatusNotifier 
		* address locally and to initialise other variables to NULL
		*
		* @param	[IN] pStatusNotifier
		* @param	[IN] pUPnPCP
		*
		* @return 	None
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	pMSearchSender = new SSDPCPSender(this, this);
		*
		* @endcode
		*/
	 SSDPCPSender( StatusNotifier* pStatusNotifier, UPnPCPDevice* pUPnPCP );

	/**
		* The destructor of the function must also free the memory allocated by service manager when calling SetUniqueID.
		* The SetUniqueID function sets the unique ID to the class member variable pAttUniqueID.
		* We will have to free the memory allocated by SetUniqueID in the destructor of this class.
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	 ~SSDPCPSender();

	/**
		* This function is invoked by the Service Manager for client services
		* Since this is a client service, here is the actual entry point to this class.
		*
		* @param	[IN]First Parameter-Command
		*
		* @return 	None
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 void ProcessApplicationEvent(Command * sCom);


	/**
		* This function is invoked by the Service Manager on the expiry of a timer started by this service.
		* The service will have to do the corresponding actions upon the expiry of its timer.
		* For this service, on expiry a SERVICE_DONE is sent and the UDP Server has to be stopped by the Service Manager
		* 
		* @param	[IN]First Parameter-(char*) Timer identifier-the timer's name
		*
		* @return 	None
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	
	 void ProcessTimerEvent(SMPString * info);

	/**
		* This function is invoked by the Service Manager, Unused by this class
		* 
		* @param      [in] serviceEvent	:Service Event Type
		* @param      [in] pServiceNotifyInfo:	Service Notifier
		*
		* @return 	None
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 void ProcessServiceEvent(NotifyEvent serviceEvent,SvcNotifyInfo* pServiceNotifyInfo);

	/**
		* This function is invoked by the Service Manager, Unused by this class
		* 
		* @param      [in] SocketFd
		*
		* @return 	None
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 void ProcessSocketCloseEvent( HSMPSocket SocketFd ) ;

	/**
		* This function is invoked by the Service Manager, Unused by this class
		* 
		* @param      [in] pSocketWriteInfo
		*
		* @return 	None
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	 void ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;


	/**
		* This function is invoked by the Service Manager, Unused by this class
		* 
		* @param     [in]First parameter-Socket Event Type. Second parameter-Contains data about the incoming packet
		*
		* @return 	None
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	 void ProcessSocketReadEvent(HSMPSocket SocketFD, HTTPInfo *pHTTPInfo);

	/**
		* This function is used by the ServiceManager class to retrieve the serviceID 
		* that was set when this instance was first created
		* 
		* @param     SMPVoid
		*
		* @return 	serviceID of this instance
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	szTimerName->Format(_T("SSDPCPSenderTimer_%d"), GetServiceID());
		*
		* @endcode
		*/

	SMPUint GetServiceID( SMPVoid );


	/**
		* This function is used by the ServiceManager class to set the serviceID 
		* when a new instance of this class is created.
		* 
		* @param    [IN] iServiceId - serviceID of this instance
		*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	pService->SetServiceID(nServiceID);
		*
		* @endcode
		*/

	 SMPVoid SetServiceID( SMPUint iServiceId );


	/**
		* This function returns the socketID. However it will not be used for this class
		* 
		* @param   SMPVoid 
		*
		* @return 	HSMPSocket - SocketID
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	pService->GetSocketID();
		*
		* @endcode
		*/

     HSMPSocket GetSocketID( SMPVoid );


	/**
		* This function is invoked by the Service Manager to set the socketID. Unused for this class.
		* 
		* @param   	[in]First Parameter-SocketID
		*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	pService->SetSocketID( mhSocketFd );
		*
		* @endcode
		*/

	 SMPVoid SetSocketID(HSMPSocket socket);

	/**
		* This function is used by the ServiceManager class to set the serviceID when a new instance of this class was created
		* The service manager would have allocated memory to this unique ID. The destructor implementation of this class should free it.
		* 
		* @param   	[in]UniqueID
		*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	pService->SetUniqueID( pszUniqueID );
		*
		* @endcode
		*/
	 SMPVoid SetUniqueID(SMPString* passedUniqueID);


	/**
		* This function is used by the ServiceManager class to get the UniqueID whenever needed by it
		* 
		* @param   	SMPVoid
		*
		* @return 	Returns the uniqueID previously set(char*).
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	pService->GetUniqueID( );
		*
		* @endcode
		*/
		
	 SMPString* GetUniqueID( SMPVoid ) ;

	/**
		* This function is used to free the SSDP Socket info.
		* 
		* @param   	Socket descriptor info.
		*
		* @return 	Success / Failure
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	mpSocketList->RemoveAllListItem ( SSDPSocketFree );
		*
		* @endcode
		*/
	 static SMPInt SSDPSocketFree ( SMPAny* pUserData );

	 UPnPHelper* m_hUPnPHelper;

	SMPString* toString(SMPVoid);

private:


	/**
		* This function is invoked by the ProcessApplicationEvent
		* This function is used to multicast MSearch messages using the API's exposed by GlobalHTTPMClient.
	 	* MSearch messages are sent twice due to the unreliable nature of UDP. A 30 second timer is started after sending MSearch.
		* 
		* @param   	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPSender
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	__InitiateMSearch();
		*
		* @endcode
		*/
	 SMPInt __InitiateMSearch( SMPVoid );

	 SMPVoid __InitiateUMSearch( SMPChar* pDeviceIPAddr, SMPPort nPort);


	 //int __CreateMulticastSocket();//For windows testing only


	 /**
	 * @brief mServiceId To hold the service Id
	 */
	 SMPInt			mServiceID;


	 /**
	 * @brief mpStatusNotifier To hold the Status Notifier pointer
	 */
	 StatusNotifier* 	pStatusNotifier;

	 /**
	 * @brief mpUPnPCPDevice To hold the UPnPCPDevice pointer
	 */
	 UPnPCPDevice* 	mpUPnPCPDevice;


	 /**
	 * @brief pAttUniqueID To hold the unique Id
	 */
	 SMPString* 		pAttUniqueID;

	 /**
	 * @brief mhStillSendingTimerId To hold the StillSending timer Id
	 */
	 HSMPTimer		mhStillSendingTimerId;

	 SMPString*		InterfaceAddr;

	 SMPList*			mpSocketList;

};

#endif // SSDPCPSENDER_H_

