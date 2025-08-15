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
  * @file		Description_Client.h
  * @brief		This file implements the description client request to get the device and service descriptions.
  * @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
  * @author 	Hochul Shin (darkblue@samsung.com)
  * @version	$1.0$
  */

/**
* 	   Author									ChangeDescription
*   
*	
*  
*  
*  
*/



#ifndef DESCRIPTION_CLIENT_H
#define DESCRIPTION_CLIENT_H

/* Header files included */
#include "ExternalUPnPDevice.h"
#include "StatusNotifier.h"
#include "SMPString.h"
#include "UPnPCPDevice.h"
#include "Service.h"
#include "ServiceType.h"

/* Defines */
#define	DESCRIPTION_TIME_OUT		5000					/**< 5sec Timeout value of description timer */
#define	DESCRIPTION_ERROR_TIME_OUT		100					


/**
  * @brief Description Client Class
  *
  * This class will be managing the request and response of device and service descriptions.
  */
class Description_Client : public Service
{
/* Private member variables */
private:

	SMPUint			mServiceId;			/**<  To store the Service ID of the description service */

	HSMPSocket		mhSocketFd;			/**<  To store the Socket Id of get description. */

	ExternalUPnPDevice *		pDeviceInfo;			/**<  To store the UPnP Device information */

	SMPString*			pDescriptionURL;		/**<  To store the requested description URL */

	StatusNotifier*		mpStatusNotifier;		/**<  To store the status notifier object */

	UPnPCPDevice*	mpUPnPCPDevice;	/**<  To store the UPnPCPDevice class object */

	SMPString*			mpUniqueId;			/**<  To store the service unique ID of the description service */

	SMPBool			mbTimerResponse;	/**<  To check response monitor timer state */

	HSMPTimer			mhTimerId;			/**<  To store the timer ID. */

	SMPInt			pServiceType;

	SMPString *pDeviceUDN; 

	SMPString *pDeviceURL; 		

/* Private member function */
private:

	/** 
	* @brief	SendErrorResponse sends error response to the service manager.
	* @param	SMPVoid
	* @return 	SMPVoid
	* @warning 
	* @ingroup	Description_Client
	*/
	SMPVoid SendErrorResponse( SMPVoid );

	/** 
	* @brief	SendResponse sends response to the service manager.
	* @param	[in] iSuccessful
	* @return 	SMPVoid
	* @warning 
	* @ingroup	Description_Client
	*/

	SMPVoid SendResponse(SMPInt iSuccessful);
	/**
	  * @brief
	  * This is an internal function to send the get device or service description request to the device.\n
	  *
	  * 1. If socket is created successfully, then store that socket id into mhSocketFd member.\n
	  * 2. Then, start the description response timer ( 30Sec ) to monitor the description response.\n
	  * 3. If socket creation is failed, then return CORE_INVALID_PARAM error.\n
	  *
	  * @param	None
   	  * @return 	Error code.\n
   	  *				1. CORE_SUCCESS 		- Success.\n
   	  *				2. CORE_INVALID_PARAM	- Required param is not valid or socket creation is failed.\n
	  * @see		None
	  * @remark	None
	  * @ingroup	Description_Client	  
	  *
	  */
	SMPInt __SendGetDescription ( SMPVoid );

	/**
	* @brief	_getAbsoluteDescriptionPath
	* @param	strDescriptionURL
	* @param	strLocation
	* @param	strURLBase
	* @return AbsoluteDescriptionPath
	* @warning AbsoluteDescriptionPath must be freed by a caller
    * @ingroup	Description_Client	  	
	*/
	SMPString* _getAbsoluteDescriptionPath(SMPString *strDescriptionURL, SMPString* strLocation, SMPString* strURLBase);

/* Public member functions to perform the operation. */
public:

	/**
	  * @brief Description Client Constructor.
	  *
	  * @param	pStatusNotifier - StatusNotifier class object.
	  * @param	pUPnPCP - UPnPCPDevice class object.
   	  * @return 	None
	  * @see		None
	  * @remark	None
	  * @ingroup	Description_Client	  			  
	  *
	  */

	Description_Client ( StatusNotifier*	pStatusNotifier, UPnPCPDevice* pUPnPCP );

	/**
	  * @brief 	Description Client Destructor.\n
	  *
	  * 1. Stop the description timer, HTTP client.\n
	  * 2. Free the allocated memory.\n
	  *
	  * @param	None
   	  * @return 	None
	  * @see		None
	  * @remark	None
	  * @ingroup	Description_Client	  			  	  
	  *
	  */
	~Description_Client ( );

	/**
	  * @brief 		This is a virtual function to set the service ID of description service.
	  *
	  * @param		[In] nServiceId - Service Id of description service.
   	  * @return 	None
	  * @see		GetServiceID ( ).
	  * @remark		This function will be called from the ServiceManager.
	  * @ingroup	Description_Client	  			  	  
	  *
	  */
	SMPVoid SetServiceID ( SMPUint nServiceId );

	/**
	  * @brief		This is a virtual function to get the service ID of description service.
	  *
	  * @param		None
   	  * @return 	Service Id of description service
	  * @see		SetServiceID ( ).
	  * @remark		his function will be called from the ServiceManager.
	  *
	  * @ingroup	Description_Client	  			  	  
	  */
	SMPUint GetServiceID ( SMPVoid );

	/**
	  * @brief		This is a virtual function to set the socket ID of requested device or service description.
	  *
	  * @param		[In] hSocketFd - Socket ID of requested device or service description.
   	  * @return 	None
	  * @see		GetSocketID ( ).
	  * @remark		None.
	  * @ingroup	Description_Client	  			  	  
	  *
	  */
	SMPVoid SetSocketID ( HSMPSocket hSocketFd );

	/**
	  * @brief		This is a virtual function to get the socket ID of requested device or service description.
	  *
	  * @param		None
   	  * @return 	Socket ID of requested device or service description.
	  * @see		SetSocketID ( ).
	  * @remark		None.
	  * @ingroup	Description_Client	  			  	  
	  *
	  */
	HSMPSocket GetSocketID ( SMPVoid );

	/**
	  * @brief		This is a virtual function to set the unique ID of description service.
	  *
	  * @param		[In] pUniqueID - Unique ID string of description service.
   	  * @return 	None
	  * @see		GetUniqueID ( ).
	  * @remark		This function will be called from the ServiceManager.
	  * @ingroup	Description_Client	  			  	  
	  *
	  */
	SMPVoid SetUniqueID ( SMPString* pUniqueID );

	/**
	  * @brief		This is a virtual function to get the unique ID of description service.
	  *
	  * @param		None
   	  * @return 	Unique ID string of description service.
	  * @see		SetUniqueID ( ).
	  * @remark		This function will be called from the ServiceManager.
	  * @ingroup	Description_Client	  			  	  
	  *
	  */
	SMPString* GetUniqueID ( SMPVoid );

	/**
	  * @brief	This is a virtual function to process the application event of description service.\n
	  *
	  * 1. Get the device description URL from the device information which will get from the Command class object.\n
	  * 2. Send request to get device description of that device.\n
	  *
	  * @param		[In] pCommand - Command class object will have the Device information\n
	  *								     object to get device and service description.
   	  * @return 	None
	  * @see		__SendGetDescription ( )
	  * @remark		This function will be called from the ServiceManager.
	  * @ingroup	Description_Client	  			  	  
	  *
	  */
	SMPVoid ProcessApplicationEvent ( Command* pCommand );

	/**
	  * @brief	This is a virtual function to process the socket event of description service.\n
	  *
	  * 1. Stop the description response monitor timer and HTTP client.\n
	  * 2. Get the response body content from the HTTPInfo object.\n
	  * 3. Check the response for device or service.\n
	  * 4. Parse the response body of device or service description and store it into corresponding class.\n
	  *
	  * @param		[In] hSocketFd	- Socket ID of responsed device or service description.
	  * @param		[In] pHttpinfo	- HTTPInfo class object will have HTTP information of the response.
   	  * @return 	None
	  * @see		__SendGetDescription ( ), ExternalUPnPDevice ::ParseDeviceDescFile ( ), UPnPService::ParseServiceDescFile ( )
	  * @remark		This function will be called from the ServiceManager.
	  * @ingroup	Description_Client	  			  	  
	  *
	  */
	SMPVoid ProcessSocketReadEvent ( HSMPSocket hSocketFd, HTTPInfo *pHttpinfo );

	/**
	  * @brief	This is a virtual function to process the timer event of description service.\n
	  *
	  * 1. If the description response is not received within 30Sec, this timer event will be called.\n
	  * 2. Check, whether this event is called first time using mbTimerResponse member.\n
	  * 3. If it is first time, send device or service description request again.\n
	  * 4. If it is second time, then terminate the description service.\n
	  *
	  * @param	[In] pData	- Timer name of description timer.
   	  * @return 	None
	  * @see		__SendGetDescription ( )
	  * @remark	This function will be called from the ServiceManager.
	  * @ingroup	Description_Client	  			  	  
	  *
	  */
	SMPVoid ProcessTimerEvent ( SMPString* pData );

	/* @brief	This is a dummy function to avoid error. */
	SMPVoid ProcessSocketCloseEvent ( HSMPSocket SocketFd );

    SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;

	/* @brief 	This is a dummy function to avoid error. */
	SMPVoid ProcessServiceEvent(NotifyEvent serviceEvent,SvcNotifyInfo* pServiceNotifyInfo);

	SMPString* toString(SMPVoid);

};

#endif // DESCRIPTION_CLIENT_H

