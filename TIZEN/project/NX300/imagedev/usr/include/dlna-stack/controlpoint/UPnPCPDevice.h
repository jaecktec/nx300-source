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
* @file		UPnPCPDevice.h
* @brief		This file has defines, class and function prototype of UPnPCPDevice.
* @author		Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef UPNPCPDEVICE_H
#define UPNPCPDEVICE_H

/* Header files included */
#include "GenericCP.h"
#include "StatusNotifier.h"
#include "UPnPDevice.h"
#include "CPProfile.h"
#include "HTTPInfo.h"
#include "ServiceAggregator.h"
#include "ExternalUPnPDevice.h"
#include "HTTPServerPacketHandler.h"
#include "UPnPDeviceList.h"
#include "DescriptionClientManagerList.h"
#include  "SubscriptionMananager.h"

typedef struct 
{
	SMPString* pIp;
	SMPPort nPort;
}
Interfaceinfo;


/**
  * @brief UPnPCPDevice Class
  *
  * This class manages the control point functionalities.
  */
class UPnPCPDevice : public StatusNotifier, public UPnPDevice, public GenericCP
{
	/* Constructors and destructor s */
	public :
		/**
		  * UPnPCPDevice Constructor.
   		  *
		  * @param	device - CPProfile class object.
		  * @param	path - CP device configuration file path.
		  * @param	isGenericDevice - Is it generic device or not.
	   	  * @return 	None
		  * @see		None
		  * @remark	None
		  *
	  */
		UPnPCPDevice ( SMPString* path);

		SMPUint InitUPnPCPDevice(CPProfile* pCPProfileDevice, SMPString* path, SMPBool isGenericDevice);

		/**
		  * UPnPCPDevice Destructor.
   		  *
		  * @param	None
	   	  * @return 	None
		  * @see		None
		  * @remark	None
		  *
	  */
		~UPnPCPDevice ( SMPVoid );

	/* Public member functions for managing HTTP data receiving. */
	public :

		SMPUint Initialize ( SMPVoid );

		SMPVoid Terminate ( SMPVoid );
		
		/*
		  * This is a server callback function to receive the advertisement packet. \n
		  *
		  * @param	[In] pHTTPInfo - HTTPInfo class instance.
		  * @return 	None
		  * @see		MSearchResponseReceived ( ), NotifyReceived ( )
		  * @remark	None
		  */
		SMPVoid AdvertisementReceived ( HTTPInfo* pHTTPInfo );

		/*
		  * This is a server callback function to receive the multicast notification packet. \n
		  *
		  * @param	[In] pHTTPInfo - HTTPInfo class instance.
		  * @return 	None
		  * @see		MSearchResponseReceived ( ), NotifyReceived ( )
		  * @remark	None
		  */
		SMPVoid MultiCastNotificationReceived ( HTTPInfo* pHTTPInfo );

		/*
		  * This is a client callback function to receive response of the Gereric CP related packets like HTTP-GET(Description), GENA(Eventing).\n
		  *
		  * @param	[In] pHTTPInfo - HTTPInfo class instance.
		  * @return 	None
		  * @see		ProfileHTTPReceived ( )
		  * @remark	None
		  */
		SMPVoid GenericCPHTTPReceived ( HTTPInfo* pHTTPInfo );

		/*
		  * This is a server callback function to receive the M-Search response. \n
		  *
		  * @param	[In] pHTTPInfo - HTTPInfo class instance.
		  * @return 	None
		  * @see		AdvertisementReceived ( ), NotifyReceived ( )
		  * @remark	None
		  */
		SMPVoid MSearchResponseReceived ( HTTPInfo* pHTTPInfo );

		/*
		  * This is a server callback function to receive the Notify message. \n
		  *
		  * @param	[In] pHTTPInfo - HTTPInfo class instance.
		  * @return 	None
		  * @see		AdvertisementReceived ( ), MSearchResponseReceived ( )
		  * @remark	None
		  */
		SMPVoid NotifyReceived ( HTTPInfo* pHTTPInfo );

		/*
		  * This is a client callback function to receive response of the CP profile related packets like POST(Control).\n
		  *
		  * @param	[In] pHTTPInfo - HTTPInfo class instance.
		  * @return 	None
		  * @see		GenericCPHTTPReceived ( )
		  * @remark	None
		  */
		SMPVoid CPProfileHTTPReceived ( HTTPInfo* pHTTPInfo );

		/**
		  * The services will use this API to notify its status to the service manager, which will inturn take corresponding action
		  *
		  * @param      [in] event - NofifyEvent enum
		  * @param      [in] serviceId - Service Id
		  * @param      [in] pNotifyInfo - SvcNotifyInfo structure which will hold other information for service manager
		  * @param      [out] none
		  * @return	   none
		  * @see
		  * @remark	   None
		  *
		  */
		SMPVoid NotifyServiceStatus ( NotifyEvent eEventType, SMPUint nServiceId, SvcNotifyInfo * pSVCNotifyInfo );

		static SMPVoid UPnPCPDeviceTimerCallback ( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm );

		SMPVoid HTTPClientNotifyRecv (	eHTTPClientErrorCode		nErrorCode,
																	HSMPSocket				hSocket,
																	eHTTPClientContentType	eType,
																	SMPString*					pLocation );

	/* Public dummy member functions of the control device. */
	public :

		SMPVoid NetworkNotificationReceived ( eNetworkNotificationEvent eType, HSMPSocket hSocket ) ;
		
		SMPVoid DescriptionRequestReceived(HTTPInfo* pHTTPInfo) ;

		SMPVoid ControlRequestReceived(HTTPInfo* pHTTPInfo) ;

		SMPVoid GetIconRequestReceived(HTTPInfo* pHTTPInfo);

		SMPVoid SearchRequestReceived(HTTPInfo* pHTTPInfo) ;

		SMPVoid SubscribeRequestReceived(HTTPInfo* pHTTPInfo);

		SMPVoid DeviceProfileHTTPReceived(HTTPInfo* pHTTPInfo) ;

		SMPVoid GenericDeviceHTTPReceived(HTTPInfo* pHTTPInfo) ;

		SMPVoid StreamingRequestReceived(HTTPInfo* pHTTPInfo) ;


	/* Public member functions for device list management. */
	public :
		/*
		  * This function is used to add a new ExternalUPnPDevice information into the List.\n
		  *
		  * 1. Check, whether this device information is already available in the List using GetDeviceInfo API.\n
		  * 2. If the device is not available in the list, then add the new device into the List.\n
    		  * 3. If the device is already available in the list, then return CORE_DEVICE_ALREADY_EXISTS error.\n
    		  *
    		  * @param	[In] pstDeviceInfo - ExternalUPnPDevice information of the new device.
    		  * @return 	Error Code.\n
    		  *				1. CORE_SUCCESS 					- Success.\n
    		  *				2. CORE_INVALID_PARAM				- Required param is not valid.\n
    		  *				3. CORE_FAILED						- Device is not added in the list.\n
    		  *				4. CORE_DEVICE_ALREADY_EXISTS	- Device is already exists in the list.\n
    		  *				5. CORE_MEMORY_NOT_AVAILABLE	- Memory is not available to get UDN value.\n
    		  * @see		GetDeviceInfo ( ), DeleteDevice ( )
    		  * @remark	None
    		  */
		SMPInt AddDevice ( ExternalUPnPDevice* pstDeviceInfo );

		/*
		  * This function is used to delete the ExternalUPnPDevice information from the List.\n
		  *
		  * 1. Get the device information of given UDN value from the List using GetDeviceInfo API.\n
		  * 2. If the device is available in the list, then delete the device from the list.\n
		  * 3. If the device is not available in the list, then return CORE_DEVICE_NOT_FOUND error code.\n
		  *
		  * @param	[In] pszUDN - UDN value of the device.
		  * @return 	Error Code.\n
		  *					1. CORE_SUCCESS 				- Success.\n
		  *					2. CORE_INVALID_PARAM			- Required param is not valid.\n
		  *					3. CORE_FAILED					- Device is not deleted from the list.\n
		  *					4. CORE_DEVICE_NOT_FOUND		- Device is not available in the list.\n
		  * @see		GetDeviceInfo ( ), DmcAddDMSDevice ( )
		  * @remark	None
		  *
		  */
		SMPVoid DeleteDevice ( SMPString* pszUDN );


		/*
		  * This function is used to get the ExternalUPnPDevice information from the List.\n
		  *
		  * 1. Search the device information of given UDN value from the List.\n
		  * 2. If the device is available in the list, then return the ExternalUPnPDevice information.\n
		  * 3. If the device is not available in the list, then return NULL.\n
		  *
		  * @param	[In] pszUDN - UDN value of the device.
		  * @return 	Return the ExternalUPnPDevice information.
		  * @see		None
		  * @remark	None
		  */
		ExternalUPnPDevice *  GetDeviceInfo ( SMPString* pszUDN );

		SMPVoid CreateInValidDeviceList ( SMPVoid );

		SMPVoid RemoveUnRespondedDevices ( SMPVoid );

		/*
		  * This function is used to return the List.
		  *
		  * @param	None
		  * @return 	Return the SMPList of Server.
		  * @see		None
		  * @remark	None
		  */
		UPnPDeviceList *GetDeviceList ( SMPVoid );


	/* Public member functions of GenericCP interface. */
	public:
		/*
		  * This function returns the external device action information based on the given UDN value, service name and action name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pActionName - Action name.
    		  * @return 	stActionInfo - pointer of the action information structure.
    		  * @see		SMPGetExternalDeviceActionListMA ( )
    		  * @remark	None
    		  */
		stActionInfo* SMPGetExternalDeviceActionInfoMA (	SMPString* pUDN,
																				SMPString* pServiceType,
																				SMPString* pActionName );

		/*
		  * This function returns the action list of the external device based on the given UDN value and service name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - list of the action information structure.
    		  * @see		SMPGetExternalDeviceActionListMA ( )
    		  * @remark	None
    		  */
		SMPList* SMPGetExternalDeviceActionListMA ( SMPString* pUDN, SMPString* pServiceType );

		/*
		  * This function returns the external device argument information based on the given UDN value, service name,\n
		  * action name and argument name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pActionName - Action name.
    		  * @param	[In] pArgumentName - Argument name.
    		  * @return 	stArgumentInfo - pointer of the argument information structure.
    		  * @see		SMPGetExternalDeviceActionListMA ( )
    		  * @remark	None
    		  */
		stArgumentInfo* SMPGetExternalDeviceArgumentInfoMA (	SMPString* pUDN,
																							SMPString* pServiceType,
																							SMPString* pActionName,
																							SMPString* pArgumentName );

		/*
		  * This function returns the detailed device information external device based on the given UDN value.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @return 	stDetailDeviceInfo - pointer of the detail device information structure.
    		  * @see
    		  * @remark	None
    		  */
		stDetailDeviceInfo* SMPGetExternalDeviceDetailInfoMA ( SMPString* pUDN );

		/*
		* This function returns the device description xml data which comes from external device based on the given UDN value.\n
		*
		* @param	[In] pUDN - UDN value of the external device.
		* @return 	stDetailDeviceInfo - pointer of the detail device information structure.
		* @see
		* @remark	None
		*/
		SMPChar* SMPGetExternalDeviceDescriptionXMLMA ( SMPString* pUDN );

		/*
		* This function returns the device description xml data which comes from external device based on the given UDN value.\n
		*
		* @param	[In] pUDN - UDN value of the external device.
		* @param	[In] pServiceType - Service type of the external device.
		* @return 	stDetailDeviceInfo - pointer of the detail device information structure.
		* @see
		* @remark	None
		*/
		SMPChar* SMPGetExternalServiceDescriptionXMLMA ( SMPString* pUDN , SMPString* pServiceType );

		/*
		  * This function returns the detailed service  information of the external device based on the given UDN value and service name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	stDetailServiceInfo - pointer of the detail service information structure.
    		  * @see
    		  * @remark	This function modifies the service version to CP's supported if the service version of external device is higher than that of CP's.
    		  */
		stDetailServiceInfo* SMPGetExternalDeviceDetailServiceInfoMA ( SMPString* pUDN, SMPString* pServiceType );

		/*
		  * This function returns the list of external device information.\n
		  *
    		  * @return 	SMPList - list of the device information structure.
    		  * @see
    		  * @remark	None
    		  */
		SMPList* SMPGetExternalDeviceInfoListMA ( SMPVoid );

		/*
		  * This function returns the external device service information as a list based on the given UDN value.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - list of the service information structure.
    		  * @see
    		  * @remark	None
    		  */
		SMPList* SMPGetExternalDeviceServiceInfoListMA ( SMPString* pUDN );

		/*
		  * This function Updates Subscription Service Type List\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPInt
    		  * @see
    		  * @remark	None
    		  */
		CORE_ERROR_CODE SMPUpdateSubSvcList( SMPString* pServiceType);

		/*
		  * This function returns the external device detail service information as a list based on the given UDN value.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - list of the service information structure.
    		  * @see
    		  * @remark	None
    		  */
		SMPList* SMPGetExternalDeviceDetailServiceInfoListMA ( SMPString* pUDN );

		/*
		  * This function returns the list of state variable of the external device based on the given UDN value, and service name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - list of the state variable information structure.
    		  * @see
    		  * @remark	None
    		  */
		SMPList* SMPGetExternalDeviceStateVariableInfoListMA ( SMPString* pUDN, SMPString* pServiceType );

		/*
		  * This function returns the details state variable information of the external device based on the UDN value,\n
		  * service name and state variable name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pStateVarName - State variable name.
    		  * @return 	stDetailStateVariableInfo - pointer of the detail state variable information structure.
    		  * @see
    		  * @remark	None
    		  */
		stDetailStateVariableInfo* SMPGetExternalDeviceDetailStateVariableInfoMA (	SMPString* pUDN,
																					SMPString* pServiceType,
																					SMPString* pStateVarName );

		/*
		* This function returns UDN of the external device which has subscription matched with given SID value.\n
		*
		* @param	[In] SMPString* pSID, Subscription ID value
		* @return 	stSubscriberInfo*, subscriber information
		* @see
		* @remark	None
		*/
		stSubscriberInfo* SMPGetExternalDeviceUDNBySIDMA(SMPString* pSID);

		/*
		  * This function set device state variable value.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pStateVarName - State variable name.
    		  * @param	[In] pStateVarValue - State variable value.
    		  * @return 	SMPUint - Error code.
    		  * @see
    		  * @remark	None
    		  */
		SMPUint SMPSetStateVariableValue (	SMPString* pDeviceUDN,
											SMPString* pServiceType,
											SMPString* pStateVarName,
											SMPString* pStateVarValue );

		/*
		  * This function returns the taget device action information based on the given service name and action name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pActionName - Action name.
    		  * @return 	stActionInfo - pointer of the action information structure.
    		  * @see
    		  * @remark	None
    		  */
		stActionInfo* SMPGetTargetDeviceActionInfoMA ( SMPString* pServiceType, SMPString* pActionName );

		/*
		  * This function returns the action list of the target device based on the given service name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - List of the action information structure.
    		  * @see
    		  * @remark	None
    		  */
		SMPList* SMPGetTargetDeviceActionListMA ( SMPString* pServiceType );

		/*
		  * This function returns the argument information of the given argument name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pActionName - Action name.
    		  * @param	[In] pArgumentName - Argument Name.
    		  * @return 	stArgumentInfo - Pointer of the argument information structure.
    		  * @see
    		  * @remark	None
    		  */
		stArgumentInfo* SMPGetTargetDeviceArgumentInfoMA (	SMPString* pServiceType,
															SMPString* pActionName,
															SMPString* pArgumentName );

		/*
		  * This function returns the detailed service  information of the target device based on the given service name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	stDetailServiceInfo - Pointer of the detailed service information structure.
    		  * @see
    		  * @remark	None
    		  */
		stDetailServiceInfo* SMPGetTargetDeviceDetailServiceInfoMA ( SMPString* pServiceType );

		/*
		  * This function returns the detailed state variable information of the given service name and state variable name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pStateVarName - State variable name.
    		  * @return 	stDetailStateVariableInfo - Pointer of the detailed state varaible information structure.
    		  * @see
    		  * @remark	None
    		  */
		stDetailStateVariableInfo* SMPGetTargetDeviceDetailStateVariableInfoMA (	SMPString* pServiceType,
																					SMPString* pStateVarName );

		/*
		  * This function returns the detailed device information of the target device.\n
		  *
    		  * @return 	stDetailDeviceInfo - Pointer of the detailed device information structure.
    		  * @see
    		  * @remark	None
    		  */
		stDetailDeviceInfo* SMPGetTargetDeviceInfoMA ( SMPVoid );

		/*
		  * This function returns the available traget device service information as a list.\n
		  *
    		  * @return 	SMPList - List of the service information structure.
    		  * @see
    		  * @remark	None
    		  */
		SMPList* SMPGetTargetDeviceServiceInfoListMA ( SMPVoid );

		/*
		  * This function return the list of target device state variables.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - Pointer of the state varaible information structure.
    		  * @see
    		  * @remark	None
    		  */
		SMPList* SMPGetTargetDeviceStateVariableInfoListMA ( SMPString* pServiceType );

		/*
		  * This function helps to send HTTP request packet.\n
		  *
    		  * @param	[In] pSOAPRequest - SOAP request structure.
    		  * @return 	SMPUint - Error code.
    		  * @see
    		  * @remark	None
    		  */
		HSMPSocket SMPSendSOAPRequestPacket ( UPnPSOAPRequest* pSOAPRequest );

		/*
		  * This function helps to stop the HTTP request packet sending.\n
		  *
    		  * @param	[In] hSocket - Socket handle.
    		  * @return 	None.
    		  * @see
    		  * @remark	None
    		  */
		SMPVoid SMPStopSOAPRequestPacket ( HSMPSocket hSocket );

		/*
		  * This function send a packet as chunked transfer method. So size argument is optional.
		  *
    		  * @param	[In] eType - HTTPClient content type.
    		  * @param	[In] pLocation - File path of the content.
    		  * @param	[In] pBufferPointer - Pointer of the buffer content.
    		  * @param	[In] nStartOffset - Start offset of file and memory (bytes).
    		  * @param	[In] nSize - File size, buffer size, memory size.
    		  * @param	[In] hSocket - Accepted socket.
    		  * @param	[In] pHeader - Header for the chunked response.
    		  * @return 	SMPUint - Error code.
    		  * @see
    		  * @remark	None
    		  */
		HSMPSocket SMPStartChunkedHTTPClient (	eHTTPClientContentType eType,
																SMPString* pLocation,
																SMPAny* pBufferPointer,
																SMPUint nStartOffset,
																SMPUint nSize,
																HSMPSocket hSocket,
																SMPString* pHeader );

		/*
		  * This function send a packet as chunked transfer mehod. So size argument is optional.
		  *
    		  * @param	[In] eType - HTTPClient content type.
    		  * @param	[In] pLocation - File path of the content.
    		  * @param	[In] pBufferPointer - Pointer of the buffer content.
    		  * @param	[In] nStartOffset - Start offset of file and memory (bytes).
    		  * @param	[In] nSize - File size, buffer size, memory size.
    		  * @param	[In] pIPAddr - IP address.
    		  * @param	[In] nPort - Port number.
    		  * @param	[In] pHeader - Header for the chunked resposponse.
    		  * @return 	SMPUint - Error code.
    		  * @see
    		  * @remark	None
    		  */
		HSMPSocket SMPStartChunkedHTTPClient (	eHTTPClientContentType eType,
																SMPString* pLocation,
																SMPAny* pBufferPointer,
																SMPUint nStartOffset,
																SMPUint nSize,
																SMPString* pHeader,
																SMPString* pIPAddr,
																SMPPort nPort );

		/*
		  * This function helps to stop the HTTP chunked packet sending.\n
		  *
 		  * @param	[In] hSocket - Socket handle.
 		  * @return 	None.
 		  * @see
 		  * @remark	None
 		  */
		SMPVoid SMPStopChunkedHTTPClient ( HSMPSocket hSocket );

		SMPVoid SMPCheckDevice ( SMPChar* pszUDN );

		/*
		  * This function helps to send the MSearch packet.\n
		  *
		  * @return 	SMPVoid, none
		  * @see
		  * @remark	None
		  */
		SMPVoid SMPDiscoverDevice ( SMPVoid );

		/*
		  * This function helps to send the MSearch packet.\n
		  *
		  * @return 	SMPVoid, none
		  * @see
		  * @remark	None
		  */
		SMPVoid SMPReDiscoverDevices ( SMPVoid );

		/*
		  * This function used to subscribe the event for the given device UDN.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @return 	SMPUint - Error Code.\n
    		  *					1. CORE_SUCCESS - No Error.\n
    		  *					2. CORE_INVALID_PARAM - Invalid input parameter.\n
    		  *					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
    		  * @see
    		  * @remark	None
    		  */
		SMPUint SMPSubscribeDevice ( SMPString*	pUDN );

		/*
		  * This function used to subscribe the event for a particular Service of the given device UDN.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceID - Service ID of the external device.
    		  *
    		  * @return 	SMPUint - Error Code.\n
    		  *					1. CORE_SUCCESS - No Error.\n
    		  *					2. CORE_INVALID_PARAM - Invalid input parameter.\n
    		  *					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
    		  * @see
    		  * @remark	None
    		  */
		SMPUint SMPSubscribeService ( SMPString* pUDN, SMPString* pServiceID );

		/*
		  * This function used to unsubscribe the event for the given device UDN.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @return 	SMPUint - Error Code.\n
    		  *					1. CORE_SUCCESS - No Error.\n
    		  *					2. CORE_INVALID_PARAM - Invalid input parameter.\n
    		  *					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
    		  * @see
    		  * @remark	None
    		  */
		SMPUint SMPUnSubscribeDevice ( SMPString*	pUDN );

		/*
		  * This function used to unsubscribe the event for a particular Service of the given device UDN.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceID - Service ID of the external device.
		  *
    		  * @return 	SMPUint - Error Code.\n
    		  *					1. CORE_SUCCESS - No Error.\n
    		  *					2. CORE_INVALID_PARAM - Invalid input parameter.\n
    		  *					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
    		  * @see
    		  * @remark	None
    		  */
		SMPUint SMPUnSubscribeService ( SMPString*	pUDN, SMPString* pServiceID  );


		SMPVoid SMPHandleAddedInterface ( SMPString *InterfaceIPAddr );

		SMPVoid
			SMPHandleRemovedInterface ( SMPString *InterfaceIPAddr );

		SMPVoid SMPSetUserAgent(SMPString* pUserAgentValue);

		SMPString* SMPGetUserAgent(SMPVoid);

		SMPVoid SMPSetSearchTarget (	SMPString* pSearchTargetValue );

		SMPVoid	SMPSetMXValue( SMPUint nMX );

		SMPUint	SMPGetMXValue();

		SMPString* GetDescriptionField(SMPString* pUDN, SMPString* pTagName);
		SMPString* GetDescriptionField(SMPString* pUDN, SMPString* pServiceName, SMPString* pTagName);	/* Private member function */
		SMPVoid SetAdditionalSSDPHeaders(SMPList* AddHeaders);
		SMPList* GetAdditionalSSDPHeaders();

	private :

		/* For parse the Device architecture action response. */
		SMPUint __ParseDAAction (	HTTPInfo* pHTTPInfo, 
									SMPString** pServiceType,
									SMPString** pActionName, 
									SMPList* pArgumentList );

		/**
		*    processes multicast notification message given by the notify service.
		*
		* @return	SMPUint
		* @see
		* @remark	None
		*
		*/

		SMPUint __ProcessMulticastNotification( SMPList* pNotifyList );

		/**
		*    	Removes  the information of USN and the corresponding sequnce info 
		*	for the given UDN value.
		*
		* @return	SMPUint
		* @see
		* @remark	None
		*
		*/
		
		SMPUint __FreeMulticastNotificationList( INCONST SMPString* pUdn );
		

 		SMPUint __ParseAVResult ( SMPString* pXmlData, SMPList* pArgumentList );

 		SMPUint __ParseErrorResponse ( HTTPInfo* pHTTPInfo, SMPString** pErrorCode, SMPString** pErrorDesc );

		/**
		 * To Invoke the notify client and udp related services.
		 *
		 * @param      [in] serviceType - Service Type
		 * @param      [in] shttpinfo - Httpinfo structure received
		 * @param      [out] none
		 * @return	   none
		 * @see
		 * @remark	   None
		 *
		 */
		SMPUint __InvokeService ( SMPInt nServiceType, HTTPInfo* pHTTP_Info );

		/**
		 * To fill the command class object
		 *
		 * @param      [in] iServiceType - servie type
		 * @param      [in] iSubType - Sub type
		 * @param      [in] pData - mpData of Command class
		 * @param      [out] none
		 * @return	 Command - object
		 * @see
		 * @remark	   None
		 *
		 */
		//Command* __GenerateCommand ( SMPInt iServiceType, SMPInt iSubType, SMPAny* pData );

		/**
		 * @brief __SendMSearch
		 *		To Send the initial M Search message
		 * @param      [in] none
		 * @param      [out] none
		 * @return	 int - status
		 * @see
		 * @remark	   None
		 *
		 */
		SMPInt __SendMSearch (  SMPString *pInterfaceAddr, SMPPort nPort, MSEARCHTYPE nType );

		/* For free the ArgumentList instance from the list. */
		static SMPInt __FreeArgumentList ( SMPAny* pUserData );

		/* For free the stDeviceInfo instance from the list. */
		static SMPInt __FreestDeviceInfo ( SMPAny* pUserData );

		/* For free the UPnPIcon instance from the list. */
		static SMPInt __FreestDeviceIconInfo ( SMPAny* pUserData );

		stActionInfo* __GetDeviceActionInfoMA ( UPnPDevice*pDevice, SMPString* pServiceType, SMPString* pActionName );

		SMPList* __GetDeviceActionListMA ( UPnPDevice*pDevice, SMPString* pServiceType );

		stArgumentInfo* __GetDeviceArgumentInfoMA (	UPnPDevice*pDevice,
													SMPString* pServiceType,
													SMPString* pActionName,
													SMPString* pArgumentName );

		stDetailServiceInfo* __GetDeviceDetailServiceInfoMA ( UPnPDevice*pDevice, SMPString* pServiceType );

		stDetailStateVariableInfo* __GetDeviceDetailStateVariableInfoMA ( UPnPDevice*pDevice, SMPString* pServiceType, SMPString* pStateVarName );

		stDetailDeviceInfo* __GetDeviceDetailInfoMA ( UPnPDevice*pDevice );

		SMPList* __GetDeviceServiceInfoListMA ( UPnPDevice*pDevice );
		
		SMPList* __GetDeviceDetailServiceInfoListMA ( UPnPDevice*pDevice );
		
		SMPString* _getAbsoluteDescriptionPath(UPnPDevice *pDevice);
		
		SMPVoid __SetUserAgent(SMPString* pUserAgentValue);
		
		SMPString* __GetUserAgent(SMPVoid);		

		SMPVoid __SetSearchTarget ( SMPString* pSearchTargetValue );
		
		SMPString* _GetAbsoluteDescriptionPath(UPnPDevice *pDevice);
		
		SMPList* __GetDeviceStateVariableInfoListMA ( UPnPDevice*pDevice, SMPString* pServiceType );

		static SMPInt _DoNothing ( SMPAny* pUserData );

		SMPUint __GetServiceID();

		/* For setting and Getting MX Field	*/
		SMPVoid	_SetMXValue( SMPUint nMX );

		/* For Getting MX Value		*/
		SMPUint	_GetMXValue();

		SMPVoid __FreeSSDPHeaderLists(SMPList* pSSDPList );

	private:
		SMPVoid AcquireServiceLock();

		SMPVoid ReleaseServiceLock();

		SMPVoid CreateServiceLock();

		SMPVoid DeleteServiceLock();

		HSMPMutex ServiceLock;

	/* Private member variables */
	protected:
	
		ExternalUPnPDevice*		mpSelectedDevice; 			/**<  To store the current selected device information */

		CPProfile*				mpCPProfile;				/**<  To store the Control point profile instance */

		ServiceAggregator*		mpServiceAggregator;		/**<  To store the Service aggregator instance */

		SMPString*				mpStrPath;					/**<  To store the profile path */

		/* Added for VD. by WSYOON 091203 */
		SMPString*				mpUserAgentValue;			/**<  To store the UserAgent value */

		SMPUint					mServiceID;				/**<  To hold Service id */

		SMPUint					mBServiceID;				/**<  To hold the start of Service id */

		SMPUint					mEServiceID;				/**<  To hold the end of Service id */


		SMPServerHandlerID		mnNotifyTCPServerID;		/**<  To hold Notify HTTP TCP server ID */

		SMPServerHandlerID		mnMsearchUServerID;			/**<  To hold MSearch response HTTP U server ID */

		SMPServerHandlerID		mnSSDPMUServerID;			/**<  To hold SSDP HTTP MU server ID */

		SMPServerHandlerID		mnNotifyMUServerID;			/**<  To hold SSDP HTTP MU server ID */

	/* Private member variables */
	private:
	
		UPnPDeviceList*			mpDeviceList;				/**<  To store the list of ExternalUPnPDevice objects. */

		DescriptionClientManagerList* DCMList;

		SubscriptionManager *SubsManager;

		SMPList* mpMultiCastBookKeepingList;				/**<  Multicast Notification Book Keeping [USN, SEQ]list. */

		SMPString *profileName;

		SMP_RESCAN_STATE nRescanState;

		SMPUint		mnMX; /** For MX Field in MSEARCH Request.	*/
		SMPList* mAdditionalSSDPHeaders;
};


#endif // UPNPCPDEVICE_H

