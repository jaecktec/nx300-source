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
 * @file	SSDPCPReceiver.h
 * @brief	This file contains the definition of the class which manages the receiving part of SSDP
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

#ifndef SSDPCPReceiver_H
#define SSDPCPReceiver_H


#include "Service.h"
#include "ExternalUPnPDevice.h"
#include "UPnPCPDevice.h"


/**
* @brief This class handles the discovery of interested devices.
* This class handles Alive, Byebye and MSearch responses. Every device will have one instance of this class.
* If an Alive message or a response to an MSearch sent by DMC is receieved for the first time,
* the packet is checked for validity and this class intimates the Service Manager to invoke
* Description client. The Description client obtains all description files from this device and then
* adds this to Server/Renderer list. Upon subsequent Alive messages, only the timer is restarted.
* Alive messages from services are ignored to reduce complexity.
* If a device already in our list sends a Byebye message, then that device is deleted from our list.
* Byebye Messages from other devices are ignored.
*
*/
class SSDPCPReceiver : public Service
{

public :

	/**
		* Constructor is used to store the passed StatusNotifier address locally and to initialise other variables to NULL
		* 
		* @param   	[in]statusnotifier pointer
		* @param   	[in]pUPnPCP
		*
		* @return 	Success / Failure
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	pService = new SSDPCPReceiver ( this, this );
		*
		* @endcode
		*/

	 SSDPCPReceiver(StatusNotifier* pStatusNotifier, UPnPCPDevice* pUPnPCP);


	/**
		* The destructor of the function must also free the memory allocated by service manager when calling SetUniqueID.
	 	* The SetUniqueID function sets the unique ID to the class member variable pAttUniqueID.
	 	* We will have to free the memory allocated by SetUniqueID in the destructor of this class.
		* 
		* @param   	None
		*
		* @return 	None
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	
     ~SSDPCPReceiver();

	/**
		* This function is invoked by the Service Manager for client services, Unused by this class
		*
	 	* @param   	[IN] pCommand
		*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 SMPVoid ProcessApplicationEvent( Command* pCommand ) ;

	/**
		* This function is invoked by the ServiceManager whenever there is some data on the corresponding registered socket.
		* Usually invoked by the Service manager for server services.
		*
	 	* @param   	[IN] eventType
	 	* @param   	[IN] pInfo
		*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 SMPVoid ProcessSocketReadEvent(HSMPSocket eventType, HTTPInfo *pInfo);

	/**
		* This function is invoked by the Service Manager on the expiry of a timer started by this service.
		* The service will have to do the corresponding actions upon the expiry of its timer.
		*
		* @param 	[in]First Parameter-(char*) Timer identifier-the timer's name
	 	*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 SMPVoid ProcessTimerEvent(SMPString *);

	/**
		* This function is used by the ServiceManager class to retrieve the serviceID that was set when this instance was first created
		*
		* @param 	SMPVoid
	 	*
		* @return 	Service ID
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 SMPUint GetServiceID( SMPVoid );

	/**
		* This function is used by the ServiceManager class to set the serviceID when a new instance of this class was created
		*
		* @param 	SMPVoid
	 	*
		* @return 	Service ID
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 SMPVoid SetServiceID( SMPUint iServiceId ) ;

	/**
		* This function is used by the ServiceManager class to get the UniqueID whenever needed by it
		*
		* @param 	SMPVoid
	 	*
		* @return 	Returns the uniqueID previously set(char*).
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPString* GetUniqueID( SMPVoid ) ;

	/**
		* This function is used by the ServiceManager class to set the serviceID when a new instance of this class was created
		* The service manager would have allocated memory to this unique ID. The destructor implementation of this class should free it.
		*
		* @param 	[IN] pUniqueID
	 	*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 SMPVoid SetUniqueID(SMPString* pUniqueID);


	/**
		* This function returns the socketID	
		*
		* @param 	SMPVoid
	 	*
		* @return 	SocketID
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	HSMPSocket GetSocketID( SMPVoid );


	/**
		* This function is invoked by the Service Manager to set the socketID	
		*
		* @param 	[IN] socketID
	 	*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPVoid SetSocketID(HSMPSocket socket);

	/**
		* This function is invoked by the Service Manager, Unused by this class	
		*
		* @param 	[IN] SocketFd
	 	*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd ) ;

	/**
		* This function is invoked by the Service Manager, Unused by this class	
		*
		* @param 	[IN] pSocketWriteInfo
	 	*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
		
	SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;

	/**
		* This function is invoked by the Service Manager, Unused by this class	
		*
		* @param 	[IN] serviceEvent
		* @param 	[IN] pServiceNotifyInfo
		*
		* @return 	SMPVoid
		*
		* @ingroup	SSDPCPReceiver
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	SMPVoid ProcessServiceEvent(NotifyEvent serviceEvent,SvcNotifyInfo* pServiceNotifyInfo);

	SMPString* toString(SMPVoid);

private :

	 /**
	 * @param		[in]pInfo. Memory will be allocated to this. We will have to free this after use
	 * @return		None
	 * @warning		None
	 * @exception	None
	 * @see			None
	 * @remark		This function is called by the processsocketEvent.
	 *				This function checks for the validity of the arriving packet, fills a ExternalUPnPDevice object partially and sends it to Description Client
	 *				Limitataions-Timers are not separately maintained for all services. There is only one timer for one device.
	 *
	 */
     SMPBool __ProcessReceivedPacket(HTTPInfo * pInfo);


	 /**
	 * @param		[in]First Parameter-(char*) USN field in the Notify Akive message header
	 * @return		(char*) Returns the trimmed string
	 * @warning		None
	 * @exception	None
	 * @see			None
	 * @remark		This function is called by ProcessReceivedPacket to trim a string
	 *				Converts uuid:hgvbcsd-98092370d:urn:upnprootdevice to  uuid:hgvbcsd-98092370d.
	 *
	 */
	 SMPString * __FormUUID(SMPString * pUSN);


	 /**
	 * @param		[in and out]First Parameter-ExternalUPnPDevice instance which will be partially filled.
	 *				[in]The other parameters are used to fill this instance
	 * @return		None
	 * @warning		None
	 * @exception	None
	 * @see			None
	 * @remark		This function is invoked by the ProcessReceivedPacket to fill the ExternalUPnPDevice instance partially.
	 *				This instance will be given to Description Client for filling the other member variables.
	 *
	 */
	SMPVoid  __FillPartiallyAndAddDeviceInfo(ExternalUPnPDevice* pObj, SMPInt maxAge, SMPString* strUSN, SMPString* strLocation, SMPString *strDescriptionURL, stSMPAddress strIP, SMPPort port);//, char* strNT);


	 /**
	 * @param		[in]First Parameter-(char*) LOCATION field in the Notify Akive message header
	 * @return		(char*) returns the trimmed string
	 * @warning		None
	 * @exception	None
	 * @see			None
	 * @remark		This function is called by ProcessReceivedPacket to trim a string
	 *
	 */
	 SMPString * __FormLocation(SMPString * pstrLoc);


	 /**
	 * @param		[in](char*) String to be trimmed
	 * @return		(int) Port number present in the URL
	 * @warning		None
	 * @exception	None
	 * @see			None
	 * @remark		This function is called by  __ProcessReceivedPacket to obtain the port number from a URL
	 *
	 */
	 SMPInt __getPort( SMPString* pszLocation ) ;


	 /**
	 * @param		[in](char*) String to be trimmed
	 * @return		(int) Trimmed string
	 * @warning		None
	 * @exception	None
	 * @see			None
	 * @remark		This function is called by  __ProcessReceivedPacket to trim a string
	 *				Converts http://165.213.224.121:50845/DeviceDescription.xml to /DeviceDescription.xml
	 *
	 */
	 SMPString* __FormUrl(SMPString* strLoc);


	 /**
	 * @param		[in](char*) String to be trimmed
	 * @return		(int) Return the needed field
	 * @warning		None
	 * @exception	None
	 * @see			None
	 * @remark		This function is called by  __ProcessReceivedPacket to trim a string
	 *				Converts Cache-Control: maxage=1800 to 1800
	 *
	 */
	 SMPInt __GetMaxAge(SMPString * pszHeader);


	 /**
	 * @param		[in] ByeBye message string, where unknown headers to be found.
	 * @return		(int) Return the list of unknown headers.
	 * @warning		None
	 * @exception	None
	 * @see			None
	 * @remark		
	 *
	 */
	 SMPList* GetUnknownSSDPHeaders(IN SMPString* pBYEBYEMsg ) ;

	 /**
	 * @param		[in] pSSDPList - SSDPList to be freed.
	 * @return		None
	 * @warning		None
	 * @exception		None
	 * @see			None
	 * @remark		
	 *
	 */
	SMPVoid FreeSSDPHeaderList(SMPList* pSSDPList );

	 /**
	 * @param		[in] pHeaderString - Header string to be parsed for unknown headers.
 	 * @param		[inout] pHeadersList - Header list.
	 * @return		None
	 * @warning		None
	 * @exception		None
	 * @see			None
	 * @remark		
	 *
	 */
	SMPVoid MakeAdditionalHeaders( IN SMPString* pHeaderString, INOUT SMPList** pHeadersList ) ;

private :

	 /**
	 * @brief mpStatusNotifier To hold the Status Notifier pointer
	 */
   	 StatusNotifier* pAttStatusNotifier;


	 /**
	 * @brief mServiceId To hold the service Id
	 */
	 SMPInt mServiceID;

	 /**
	 * @brief pAttUniqueID To hold the unique Id
	 */
	 SMPString* pAttUniqueID;

	 /**
	 * @brief getdescriptionsent To hold whether the presence of the device of this device has been intimated to Description Client
	 */
	 SMPInt getdescriptionsent;

	 /**
	 * @brief strUUID stores the UUID of this Device.
	 */
	 SMPString* strUUID;

	 /**
	 * @brief mpUPnPCPDevice To hold the UPnPCPDevice pointer
	 */
	 UPnPCPDevice* mpUPnPCPDevice;

	 /**
	 * @brief mhTimerId To hold the timer ID
	 */
	 HSMPTimer	mhTimerId;

};

#endif // SSDPCPReceiver_H

