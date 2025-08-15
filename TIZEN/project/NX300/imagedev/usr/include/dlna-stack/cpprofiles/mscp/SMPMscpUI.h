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
* @file	SMPMscpUI.h	
* @brief	This file has  all MSCP Helper functions.
* @author	Ashok Channa	 (ashok.channa@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SMPMSCPUI_H
#define SMPMSCPUI_H
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"

/**
*
* @defgroup MSCPUI MSCP API functions
*	@{
*/

/**
* @defgroup MSCPNotificationCallback MSCP Notification Callback
*
*
*/

/**
* @defgroup MSCPResponseCallback MSCP Response Callback
*
*
*/

/**
* @defgroup MSCPControl MSCP Control API
*/

/**
* @defgroup MSCPRequest MSCP Request API
*/

/**
* @}
*/



#ifdef __cplusplus
extern "C" {
#endif

/* Function pointers */

;

/**
* Exception Callback
*
* @param	nConnectionID
*						[IN] The connection id that the MSCP uses to identify itself to the SMP stack.
* @param	ExepttionResp
*						[IN] Exception Information
*
* @return	This function returns SMPVoid. 
*
* @ingroup	MSCPNotificationCallback
*
* <p><b>Example:</b>
* @code
SMPVoid MSCPAppExceptionCallback(SMPExceptionInfo ExepttionResp, SMPInt nConnectionID)
{

	SMPExceptionInfo ExceptionInfo=ExepttionResp;
	eExceptionEvents pExceptionType ;

	if( !ExceptionInfo)
		return;

	HSmpGetTypeOfException( ExceptionInfo,&pExceptionType);

	if(pExceptionType == SMP_NET_NOTIFICATION_NIC_DISCONNECTED)
	{
		SMPChar* pszIpAddress = NULL ;
		DMSAppString* pIpAddress = NULL ;
		HSmpGetNICExceptionInfo(ExceptionInfo ,&pszIpAddress);

		pIpAddress = new DMSAppString(pszIpAddress);
		delete pIpAddress;
		
	}
	else if (pExceptionType == SMP_NET_NOTIFICATION_NIC_CONNECTED)
	{
		SMPChar* pszIpAddress = NULL ;
		DMSAppString* pIpAddress = NULL ;
		SMPInt nPort= 0 ;

		nPort = DMSAppGetHTTPStreamingPort();
		if ( nPort < 0  )
			return ;
	
		HSmpGetNICExceptionInfo(ExceptionInfo ,&pszIpAddress);

		pIpAddress = new DMSAppString(pszIpAddress);
		delete pIpAddress;
	}
	HSmpReleaseExceptionResource(ExepttionResp);	

	
}
* @endcode
* @see		
\n
<br>&nbsp;-&nbsp;HSmpDMRGetInstanceID,
*/
typedef SMPVoid (*SMPMSCPExceptionCallback)(SMPInt nConnectionID, SMPExceptionInfo ExepttionResp);

/**
* DeviceInfoNotificationCallback
*
* @param	nConnectionID
*						[IN] The connection id that the MSCP uses to identify itself to the SMP stack.
* @param	pEventType
*						[IN] The event type of Device notification.\n
*								1. SMP_MSCP_DEVICE_ADDED\n
*								2. SMP_MSCP_DEVICE_REMOVED\n
* @param	nErr
*						[IN] Error code ( SMP_ERROR_CODE ).
* @param	pDeviceInfo
*						[IN] List of Device information.
*
* @return	This function returns SMPVoid. 
*
* @ingroup	MSCPNotificationCallback
*
* <p><b>Example:</b>
* @code
void MSCPDeviceInfoNotification( SMPInt nConnectionID, SMPChar* pEventType, SMP_ERROR_CODE nErr, SMPInfo pDeviceInfo)
{
	if(pEventType == NULL || pDeviceInfo == NULL)
	{
		return;
	}

	if(wcscmp(pEventType, _T("DEVICE_ADDED")) == 0)
	{
		SMPChar* dmsName = NULL;
		SMPChar* dmsUdn = NULL;

		if(HSmpMSCPValidateInfo(_T("DEVICE_ADDED"), pDeviceInfo) == FALSE)
		{
			return;
		}

		HSmpMSCPDIGetDeviceUDN(pDeviceInfo, &dmsUdn);
		if( !dmsUdn )
			return;
		CString* strDmsUdn = new CString(dmsUdn);
		HSmpMSCPDIGetDeviceName(pDeviceInfo, &dmsName);

		if( !dmsName )
		{
			delete strDmsUdn;
			return;
		}
		CString* strDmsName = new CString(dmsName);
		AddServer(strDmsName, strDmsUdn);

		// Subscribe to Device, This operation is optional
		SMPMSCPSubscribeDevice(nConnectionID, (SMPChar*)strDmsUdn->GetString());
		delete strDmsName;
		delete strDmsUdn;
	}
	else if(wcscmp(pEventType, _T("DEVICE_REMOVED")) == 0)
	{
		SMPChar* dmsName = NULL;
		SMPChar* dmsUdn = NULL;

		if(HSmpMSCPValidateInfo(_T("DEVICE_REMOVED"), pDeviceInfo) == FALSE)
		{
			return;
		}

		HSmpMSCPDIGetDeviceUDN(pDeviceInfo, &dmsUdn);
		if( !dmsUdn )
			return;
		CString* strDmsUdn = new CString(dmsUdn);

		DeleteServer(strDmsUdn);
		delete strDmsUdn;
	}

	HSmpMSCPReleaseInfoResources(pDeviceInfo);
}

* @endcode
* @see
After receiving Devic notification, applciation developer should make the GUI notifies changes of device to user.
Application developer can know device's change status by nEvent and the UDN value that given by HSmpGetDeviceUDN(),
is kind of key to check changed device from a list.
<br>&nbsp;-&nbsp;HSmpMSCPValidateInfo()
<br>&nbsp;-&nbsp;HSmpMSCPReleaseInfoResources 
<br>
<br>&nbsp;-&nbsp;HSmpMSCPDIGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPDIGetDeviceUDN()
<br>&nbsp;-&nbsp;HSmpMSCPDIGetDeviceType()
<br>&nbsp;-&nbsp;HSmpMSCPDIGetDeviceName()
*/
typedef SMPVoid (*SMPMSCPDeviceInfoNotificationCallback)( SMPInt nConnectionID, SMPChar* pEventType, SMP_ERROR_CODE nErr, SMPInfo pDeviceInfo);

/**
* DeviceStatusNotificationCallback
*
* @param	nConnectionID
*						[IN] The connection id that the MSCP uses to identify itself to the SMP stack.
* @param	nErr
*						[IN] The error code for occurred exception ( SMP_ERROR_CODE ).
* @param	pEvent
*						[IN] The parameter list, that relate with event.
*
* @return	This function returns SMPVoid. 
*
* @ingroup	MSCPNotificationCallback
*
* <p><b>Example:</b>
* @code
void DeviceStatusNotification( int nProfileID, SMP_ERROR_CODE nErr, SMPInfo* pEvent)
{
	SMPChar* pUDN = NULL;
	SMPChar* pServiceType = NULL;
	SMPChar* pStateVarName = NULL;
	SMPChar* pStateVarVal = NULL;
	SMPUint nNumberOfArgument;

	if(HSmpMSCPValidateInfo(_T("STATUS_NOFITICATION"), pEvent) == FALSE)
	{
		return;
	}

	HSmpMSCPEIGetDeviceUDN(pEvent, &pUDN);
	HSmpMSCPEIGetServiceType(pEvent, &pServiceType);

	HSmpMSCPEIGetNumOfArgument(pEvent, &nNumberOfArgument);

	for (unsigned int nCnt = 0; nCnt < nNumberOfArgument; nCnt++)
	{
		HSmpMSCPEIGetStateVariable(pEvent, nCnt, &pStateVarName, &pStateVarVal);
		TRACE(_T("[Event] %s=%s\n"), pStateVarName, pStateVarVal);
	}

	HSmpMSCPReleaseInfoResources ( pEvent );
}
* @endcode
* @see
<br>&nbsp;-&nbsp;HSmpMSCPValidateInfo()
<br>&nbsp;-&nbsp;HSmpMSCPReleaseInfoResources 
<br>
<br>&nbsp;-&nbsp;HSmpMSCPEIGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPEIGetDeviceUDN()
<br>&nbsp;-&nbsp;HSmpMSCPEIGetServiceType()
<br>&nbsp;-&nbsp;HSmpMSCPEIGetNumOfArgument()
<br>&nbsp;-&nbsp;HSmpMSCPEIGetStateVariable()
*/
typedef SMPVoid (*SMPMSCPDeviceStatusNotificationCallback)( SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pEvent);

/**
* CommandResponseCallback
*
* @param	nConnectionID
*						[IN] The connection id that the MSCP uses to identify itself to the SMP stack.
* @param	pActionName
*						[IN] The Action name.
* @param	nErr
*						[IN] The error code for occurred exception ( SMP_ERROR_CODE )
* @param	pCpResponse
*						[IN] The List of object and device information.
*
* @return	This function returns SMPVoid. 
*
* @ingroup	MSCPResponseCallback
*
* <p><b>Example:</b>
* @code
void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("Browse")) == 0)
	{
		browseView->ProcessBrowseResponse(nConnectionID,  pActionName, nErr, pCpResponse);
	}
	else if(_wcsicmp(pActionName, _T("Search")) == 0)
	{
		TRACE(_T("[DmcUiDoc] %s ===> \n"), pActionName);
	}
	else if(_wcsicmp(pActionName, _T("CreateObject")) == 0)
	{
		SMPChar* pObjectID = NULL;
		SMPChar* pTitle = NULL;		
		SMPUint nNumberOfObjects;
		SMPUint nNumberOfResources;
		SMPChar* pURI = NULL;
		SMPChar* pImportURI = NULL;		
		SMPChar* pAdditionalProtocolInfo = NULL;
		SMPUint nCommandID;

		HSmpMSCPCRGetNumberOfObjects(pCpResponse, &nNumberOfObjects);

		HSmpMSCPCRGetObjectID(pCpResponse, nNumberOfObjects, &pObjectID);		
		HSmpMSCPCRGetObjectTitle(pCpResponse, nNumberOfObjects, &pTitle);

		HSmpMSCPCRGetObjectNumberOfResources(pCpResponse, nNumberOfObjects, &nNumberOfResources);
		HSmpMSCPCRGetObjectURI(pCpResponse, nNumberOfObjects, nNumberOfResources, &pURI);
		HSmpMSCPCRGetObjectImportURI(pCpResponse, nNumberOfObjects, nNumberOfResources, &pImportURI);
		HSmpMSCPCRGetObjectAdditionalProtocolInfo(pCpResponse, nNumberOfObjects, nNumberOfResources, &pAdditionalProtocolInfo);
		HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);

		TRACE(_T("[DmcUiDoc] %s ===> \n"), pActionName);
		TRACE(_T("[DmcUiDoc] ID = %s\n"), pObjectID);
		TRACE(_T("[DmcUiDoc] Title = %s\n"), pTitle);
		TRACE(_T("[DmcUiDoc] URI = %s\n"), pURI?pURI:_T("-"));
		TRACE(_T("[DmcUiDoc] ImportURI = %s\n"), pImportURI);
		TRACE(_T("[DmcUiDoc] Additional = %s\n"), pAdditionalProtocolInfo?pAdditionalProtocolInfo:_T("-"));

		// Call DownloadManager for post process
		DownloadManager::GetInstance()->HandleCreateObjectResponse(pImportURI, nCommandID);		
	}
	else if(_wcsicmp(pActionName, _T("DestroyObject")) == 0)
	{		
		TRACE(_T("[DmcUiDoc] %s \n"), pActionName);
	}
	else if(_wcsicmp(pActionName, _T("ImportResource")) == 0)
	{
		SMPChar* pTransferID = NULL;
		SMPUint nCommandID;

		HSmpMSCPCRGetTransferID(pCpResponse, &pTransferID);
		HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTransferID);

		// Call DownloadManager
		DownloadManager::GetInstance()->HandleImportResource(pTransferID, nCommandID);

		// Call CopyListView to send importURI
		copyListView->ProcessCopyitemResponse(nConnectionID, _T("ImportResource"), nErr, pCpResponse);
	}
	else if(_wcsicmp(pActionName, _T("StopTransfer")) == 0)
	{
		TRACE(_T("[DmcUiDoc] %s \n"), pActionName);
	}
	else if(_wcsicmp(pActionName, _T("GetTransferProgress")) == 0)
	{
		SMPChar* pTransferStatus = NULL;
		SMPChar* pTransferLength = NULL;
		SMPChar* pTransferTotal = NULL;

		HSmpMSCPCRGetTransferStatus(pCpResponse, &pTransferStatus);
		HSmpMSCPCRGetTransferLength(pCpResponse, &pTransferLength);
		HSmpMSCPCRGetTransferTotal(pCpResponse, &pTransferTotal);

		TRACE(_T("[DmcUiDoc] %s ===>\n"), pActionName);
		TRACE(_T("[DmcUiDoc] Status = %s\n"), pTransferStatus);
		TRACE(_T("[DmcUiDoc] Length = %s\n"), pTransferLength);
		TRACE(_T("[DmcUiDoc] Total = %s\n"), pTransferTotal);

		// Call CopyList to update copying progress
		copyListView->ProcessGetTransferStatus(nConnectionID, _T("TransferProgress"), nErr, pCpResponse);
	}
	else if(_wcsicmp(pActionName, _T("DeleteResource")) == 0)
	{
		TRACE(_T("[DmcUiDoc] %s \n"), pActionName);
	}
	else if(_wcsicmp(pActionName, _T("GetSearchCapabilities")) == 0)
	{
		SMPChar* pTmp = NULL;

		HSmpMSCPCRGetSearchCaps(pCpResponse, &pTmp);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTmp);
	}
	else if(_wcsicmp(pActionName, _T("GetSortCapabilities")) == 0)
	{
		SMPChar* pTmp = NULL;

		HSmpMSCPCRGetSortCaps(pCpResponse, &pTmp);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTmp);
	}
	else if(_wcsicmp(pActionName, _T("GetSystemUpdateID")) == 0)
	{
		SMPChar* pTmp = NULL;

		HSmpMSCPCRGetSystemUpdateID(pCpResponse, &pTmp);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTmp);
	}

	HSmpMSCPReleaseResponseResources(pCpResponse);

}
* @endcode
* @see
After receiving the command response from stack, application must check action name first, and forward response to proper dispatch functions.
<br>&nbsp;-&nbsp;HSmpMSCPReleaseResponseResources (IN SMPResponse pCPResponse);
<br>&nbsp;-&nbsp;HSmpMSCPValidateResponse(IN SMPChar *actionName, IN SMPResponse CPResponse);
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>
<b>GetDeviceList</b>
<br>
<b>Device Information for GetDeviceList</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetNumberOfDevices()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceNameByIndex()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceTypeByIndex()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceUDNByIndex()
<br>
<b>Detail Device Information for GetDeviceInfo</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceIPAddress()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceUDN()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceManufacturer()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceModelName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceModelNumber()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceSerialNumber()
<br>
<b>Browse, Search and CreateObject Result</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetNumberReturned()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTotalMatches()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTotalUpdateID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetNumberOfObjects()
<br>
<b>For Object of Browse, Search and CreateObject Result</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectTitle()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectDate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectArtist()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectSearchable()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectDuration()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectChildCount()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectParentID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetIsContainer()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectCreationDate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectThumbnailURI()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectFileSize()
<br>
<b>For Resources of Object in Browse, Search and CreateObject result</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectNumberOfResources()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectURI()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectImportURI()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectMimeType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectAdditionalProtocolInfo()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectBitrate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectSize()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectResolution()
<br>
<b>GetSearchCapabilities</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetSearchCaps()
<br>
<b>GetSortCapabilities</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetSortCaps()
<br>
<b>GetsystemUpdateID</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetSystemUpdateID()
<br>
<b>CreateObject</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCreatedObjectID()
<br>
<b>ImportResource</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferID()
<br>
<b>GetTransferProgress</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferStatus()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferLength(IN SMPResponse pReponse, OUT SMPChar** pTransferLength);
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferTotal(IN SMPResponse pReponse, OUT SMPChar** pTransferTotal);
*/
typedef SMPVoid (*SMPMSCPCommandResponseCallback)( SMPInt nConnectionID, const SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse);


/* Structures */
/**
* @brief SMP API init structure
*
* This structure will be used to give the callback function pointer to the SMP stack.
*/
typedef struct stSMPMSCPInit
{
	/** 
	*	fnException: Pointer to function with prototype 
	*		typedef SMPVoid (*SMPMSCPExceptionCallback)(SMPInt nConnectionID, SMPExceptionInfo ExepttionResp); */
	SMPMSCPExceptionCallback					fnException;
	/** 
	*	fnDeviceNotify: Pointer to function with prototype 
	*		typedef SMPVoid (*SMPMSCPDeviceInfoNotificationCallback)( SMPInt nConnectionID, SMPChar* pEventType, SMP_ERROR_CODE nErr, SMPInfo pDeviceInfo); */
	SMPMSCPDeviceInfoNotificationCallback		fnDeviceNotify;
	/** 
	*	fnEventNotify: Pointer to function with prototype 
	*		typedef SMPVoid (*SMPMSCPDeviceStatusNotificationCallback)( SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pEvent); */
	SMPMSCPDeviceStatusNotificationCallback		fnEventNotify;
	/** 
	*	fnCommandResponse: Pointer to function with prototype 
	*		typedef SMPVoid (*SMPMSCPCommandResponseCallback)( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse); */
	SMPMSCPCommandResponseCallback				fnCommandResponse;
}SMP_MSCP_INIT_T;


/************************************************************************/
/* MSCP Profile control                                                 */
/************************************************************************/

;

/**
* This function takes in a pointer to the structure containing the  
* function pointers to the callback function implementations defined by the API.
*
* @param	stSMPMSCPInit
*				[IN] Specifies pointer to the structure containing function pointers to callback function implementations. 
* @param	pnConnectionID
*				[OUT] Connection id that the MSCP uses to identify itself to the SMP stack
* @param	pDeviceDescripPath
*				[IN] The path of the target device class's description file for the MSCP.
*
* @return	This function returns SMP_ERROR_CODE 
*
* @ingroup	MSCPControl
*
* <p><b>Example:</b>
* @code

// For All MSCP APIs and Helper functions,
// below header files must be included.
#include "SMPMSCPHelper.h"
#include "SMPMscpUI.h"

// Declaration of the implementation functions which are corresponding to registered callback functions.
SMPVoid ExceptionCallback( SMPInt nConnectionID, SMP_ERROR_CODE nErr);
SMPVoid DeviceInfoNotificationCallback( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList);
SMPVoid DeviceStatusNotificationCallback( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList);
SMPVoid CommandResponseCallback( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList);
SMPVoid ActionRequestCallback( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList);


void main(void)
{

	// Set the callback-functions
	SMP_MSCP_INIT_T  stCallbacks = {
		ExceptionCallback,
		DeviceInfoNotificationCallback,
		DeviceStatusNotificationCallback,
		CommandResponseCallback,
	};


	SMPInt nConnectionID;

	...

	// Initialize the SMP Stack..
	SMPInitializeSMP (_T("D:\\DLNA\\UPnPConfig.xml"));

	// Initialize DMS Profile
	SMPMSCPInitialize (&stCallbacks, &nConnectionID, pDescriptionFilePath);

	// Start the network activity of the DMS
	SMPMSCPStart (nConnectionID);

	// Start Download Manger to support
	DownloadManager* pDM = DownloadManager::GetInstance();
	pDM->SetConnectionID(nConnectionID);


	...
	...


	// Stop Download Manager
	DownloadManager::DestroyInstance();

	// Stop the DMS operation
	SMPMSCPStop(nConnectionID);
	
	// Release the DMS profile and registered callback-structure.
	SMPMSCPTerminate(nConnectionID);
	...

	// Terminate the SMP stack
	SMPTerminateSMP( );
}

*
* @endcode
*@see SMPMSCPTerminate,  SMPMSCPStart, SMPMSCPStop		
*/
SMP_ERROR_CODE SMPMSCPInitialize (IN SMP_MSCP_INIT_T* stSMPMSCPInit, OUT SMPInt* pnConnectionID, IN const SMPChar* pDeviceDescripPath);

/**
* This function unregisters the callback function pointer and stops the MSCP Profile.
* It MUST be called at the End of the Application Code 
*
* @param	nConnectionID: 
*				[IN]	unique connection id for the MSCP
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	MSCPControl
*
* <p><b>Example:</b>	See the example for SMPMSCPInitialize() 
*
* @see		SMPMSCPInitialize
*/
SMP_ERROR_CODE SMPMSCPTerminate(IN SMPInt nConnectionID);

/**
* This function starts the MSCP Network Activity. 
*
* @param	nConnectionID:
*					[IN] unique connection id for the MSCP
*
* @return	This function returns SMP_ERROR_CODE
*
* @ingroup	MSCPControl
*
* <p><b>Example:</b>	See the example for SMPMSCPInitialize() 
*
* @see		SMPMSCPInitialize ,SMPMSCPStop  
*/
SMP_ERROR_CODE SMPMSCPStart(IN SMPInt nConnectionID);

/**
* This function stops the MSCP Network Activity. 
*
* @param	nConnectionID:
*					[IN] unique connection id for the MSCP
*
* @return	This function returns SMP_ERROR_CODE
*
* @ingroup	MSCPControl
*
* <p><b>Example:</b>	See the example for SMPMSCPInitialize() 
*
* @see		SMPMSCPInitialize, SMPMSCPStart
*/
SMP_ERROR_CODE SMPMSCPStop(IN SMPInt nConnectionID);


/************************************************************************/
/* Discovery & Description                                              */
/************************************************************************/

;

/**
* This function will get the digital media servers information list which are all available in the network.
* Its a syncronus function call. This funciton returns the dms list that searched from the network
*
* @param 	nConnectionID
*				[IN] Profile ID of the MSCP which is created by SMPMSCPInitialize function of MSCP.
* @param 	pOutParamList
*				[OUT] pOutParamList* response for the given request. User defined List is updated with the network searched
*                    dms information. Helper funcitons will be used to extract the actual device information.
*
* @return	DERR_NO_ERROR 					On succees.
*			DERR_OUT_OF_MEMORY 				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
*
* @see
<br>&nbsp;-&nbsp;HSmpMSCPCRGetNumberOfDevices()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceNameByIndex()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceTypeByIndex()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceUDNByIndex()
*
* @remark	This function is a synchronous function.
*
* <p><b>Example: </b></p>
* @code
*
void ApplicationGetDMSList(int nProfileID, int nProfileType)
{
	SMPAppList* pOutParamList = NULL ;
	SMP_ERROR_CODE nErr = DERR_NO_ERROR;

	nErr  = SMPMSCPGetDeviceList(nProfileID, &pOutParamList);

	if( nErr  == DERR_NO_ERROR)
	{
		if(DERR_NO_ERROR !=HSmpValidateUIResponse(COMMAND_GETDMSLIST, pOutParamList))
		{
			printf(" error returned from SMP for ApplicationGetDMSList %d \n" , nErr);
			return;
		}

		SMPInt nDeviceCount=0;
		HSmpGetDeviceCount(pOutParamList, &nDeviceCount);
		for(int ii = 1; ii <= nDeviceCount ; ii++)
		{
			SMPChar* pDeviceName = NULL;
			SMPChar* pDeviceUDN = NULL;

			HSmpMSCPCRGetDeviceNameByIndex(pOutParamList, ii, &pDeviceName);
			HSmpGetDeviceUDNFromIndex(pOutParamList, ii, &pDeviceUDN);

			printf(" No : %d Device Name : %s  Device Udn :%s \n " ,ii , pDeviceName , pDeviceUDN );

		}

		HSmpReleaseUIReponseData( COMMAND_GETDMSLIST, pOutParamList);
	}
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPGetDeviceList(IN SMPUint nConnectionID ,OUT SMPResponse* pOutParamList);

/**
* 20121125-YSHUR-device의 modelDescription을 받아오는 함수.
* modelDescription을 통해 AutoBackup PC 확인.
* AutoBackup PC는 modelDescription이 Samsung PC AutoBackup임.
*/
SMP_ERROR_CODE SMPMSCPUIGetDescriptionFieldMA ( IN SMPUint nConnectionId, SMPChar* pUDN , SMPChar* pTagName, SMPChar** pTagValue);

/**
* This function will get the device object information list which are all available in the network.
*
* @param	nConnectionID:
*					[IN] unique connection id for the MSCP
*
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param 	pOutParamList
*				[OUT] pParamList* response for the given request. User defined List is updated with the device
*				information . Helper funcitons will be used to extract the actual device information.
*
* @return	DERR_NO_ERROR 					on succeess.
*			DERR_OUT_OF_MEMORY,				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
*
* @see
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceIPAddress()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceUDN()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceManufacturer()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceModelName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceModelNumber()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDeviceSerialNumber()
* @remark	This function is a synchronous function.
*
* <p><b>Example: </b></p>
* @code
*
void ApplicationGetDeviceInfo(SMPUint nConnectionID ,SMPChar* dmsUdn)
{
	SMPResponse pRes = NULL;
	SMPChar*      pUDN 			= NULL;
	SMPChar*      pDeviceName = NULL;
	SMPChar*      pDeviceType = NULL;
	SMPChar*      pDeviceIPAddress = NULL;
	SMPChar*      pDeviceManufacName = NULL;
	SMPChar*      pModelName = NULL;
	SMPChar*      pModelNo = NULL;
	SMPChar*      pSerialNo = NULL;

	SMPMSCPGetDeviceInfo(nConnectionID, dmsUdn, &pRes);

	if(pRes)
	{
		HSmpMSCPCRGetDeviceType(pRes, &pDeviceType);
		HSmpMSCPCRGetDeviceName(pRes, &pDeviceName);
		HSmpMSCPCRGetDeviceIPAddress(pRes, &pDeviceIPAddress);
		HSmpMSCPCRGetDeviceUDN(pRes, &pUDN);
		HSmpMSCPCRGetDeviceManufacturer(pRes, &pDeviceManufacName);
		HSmpMSCPCRGetDeviceModelName(pRes, &pModelName);
		HSmpMSCPCRGetDeviceModelNumber(pRes, &pModelNo);
		HSmpMSCPCRGetDeviceSerialNumber(pRes, &pSerialNo);

		TRACE(_T("[Device Info] %s\n"), pDeviceType);
		TRACE(_T("[Device Info] %s\n"), pDeviceName);
		TRACE(_T("[Device Info] %s\n"), pDeviceIPAddress);
		TRACE(_T("[Device Info] %s\n"), pUDN);
		TRACE(_T("[Device Info] %s\n"), pDeviceManufacName);
		TRACE(_T("[Device Info] %s\n"), pModelName);
		TRACE(_T("[Device Info] %s\n"), pModelNo);
		TRACE(_T("[Device Info] %s\n"), pSerialNo);
		TRACE(_T("-----------------------------------------------\n"));

		HSmpMSCPReleaseInfoResources(pRes);
	}
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPGetDeviceInfo (IN SMPUint nConnectionID ,IN SMPChar* pUDN,OUT SMPResponse* pOutParamList);

/**
* This function will get the device description xml value.
*
* @param	nConnectionID:
*					[IN] unique connection id for the MSCP
*
* @param	pDeviceUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param 	pOutParamList
*				[OUT] pParamList* response for the given request. User defined List is updated with the device
*				information . Helper funcitons will be used to extract the actual device information.
*
* @return	DERR_NO_ERROR 					on succeess.
*			DERR_OUT_OF_MEMORY,				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
*
* @see
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDescriptionXML()
* @remark	This function is a synchronous function.
*
* <p><b>Example: </b></p>
* @code
*
void ApplicationGetDeviceDescription(SMPUint nConnectionID ,SMPChar* dmsUdn)
{
	SMPResponse pRes = NULL;
	SMPChar*      pUDN 			= NULL;
	SMPChar*      pDeviceDescription = NULL;

	SMPMSCPGetDeviceDescription(nConnectionID, dmsUdn, &pRes);

	if(pRes)
	{
		HSmpMSCPCRGetDescriptionXML(pRes, &pDeviceDescription);

		TRACE(_T("[Device Description] %s\n"), pDeviceDescription);
		TRACE(_T("-----------------------------------------------\n"));

		HSmpMSCPReleaseInfoResources(pRes);
	}
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPGetDeviceDescription(IN SMPUint nConnectionID ,IN SMPChar* pDeviceUDN,OUT SMPResponse* pOutParamList);

/**
* This function will get the service description xml value.
*
* @param	nConnectionID:
*					[IN] unique connection id for the MSCP
*
* @param	pDeviceUDN
*				[IN] Points to the character data of the DMS UDN value.
*					Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
* @param	pServiceTypeWithOutVer
*				[IN] Service Type without version.
*					Ex) urn:schemas-upnp-org:service:ContentDirectory
* @param 	pOutParamList
*				[OUT] pParamList* response for the given request. User defined List is updated with the device
*				information . Helper funcitons will be used to extract the actual device information.
*
* @return	DERR_NO_ERROR 					on succeess.
*			DERR_OUT_OF_MEMORY,				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
*
* @see
<br>&nbsp;-&nbsp;HSmpMSCPCRGetDescriptionXML()
* @remark	This function is a synchronous function.
*
* <p><b>Example: </b></p>
* @code
*
void ApplicationGetDeviceDescription(SMPUint nConnectionID ,SMPChar* dmsUdn)
{
	SMPResponse pRes = NULL;
	SMPChar*      pUDN 			= NULL;
	SMPChar*      pServiceDescription = NULL;

	SMPMSCPGetServiceDescription(nConnectionID, dmsUdn, "urn:schemas-upnp-org:service:ContentDirectory", &pRes);

	if(pRes)
	{
		HSmpMSCPCRGetDescriptionXML(pRes, &pServiceDescription);

		TRACE(_T("[Service Description] %s\n"), pServiceDescription);
		TRACE(_T("-----------------------------------------------\n"));

		HSmpMSCPReleaseInfoResources(pRes);
	}
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPGetServiceDescription(IN SMPUint nConnectionID ,IN SMPChar* pDeviceUDN,IN SMPChar* pServiceTypeWithOutVer, OUT SMPResponse* pOutParamList);

/**
* This function will send the MSearch for the given profile Id. Application can call the SMPMSCPGetDeviceList
* function to get the rescanned digital media devices.
*
* @param 	nConnectionID
*					[IN] Profile ID of the MSCP.
* @see MSCPUI
* @remark	This function is a synchronous function.
*			But By this function, you can get Device Notification events for searched devcies.
*
* @ingroup MSCPRequest
*
* <p><b>Example: </b></p>
* @code
void ApplicationRescanNetwork(int nProfileID)
{
	SMPMSCPRescanNetwork(nConnectionID);
}
* @endcode
*/
SMP_ERROR_CODE SMPMSCPRescanNetwork(IN SMPUint nConnectionID);

/**
* This function will send the MSearch for the given device UDN. Application can call the SMPMSCPCheckDevicePresence
* function to check if a device is still available on the network or not.
*
* @param 	nConnectionID
*					[IN] Profile ID of the MSCP.
* @param 	pUDN
*					[IN] UDN of the device.
* @see MSCPUI
* @remark	This function waits a fwe seconds before it decides if the device is available or not and generate the 
* appropriate event.
*
* @ingroup MSCPRequest
*
* <p><b>Example: </b></p>
* @code
void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		SMPMSCPCheckDevicePresence( nConnectionID, gSelectedDeviceUDN );
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	...
}
* @endcode
*/
SMP_ERROR_CODE SMPMSCPCheckDevicePresence(IN SMPUint nConnectionID, IN SMPChar * pUDN);


/************************************************************************/
/* Control                                                              */
/************************************************************************/

;

/**
* This is a function to send the SearchCapability Action through MSCP to check DMS's search ability. 
* This is asyncronus function call . Please check the callback how to handle the GetSearchCapability response
*
* @param 	nConnectionID
*				[IN] Profile ID of the MSCP  which is created by SMPInitProfile function of SMP.
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
*
* @return	DERR_NO_ERROR 					On succees.
*			DERR_OUT_OF_MEMORY 				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetSearchCaps
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
void SendGetSearchCapabilityRequest(unsigned int nConnectionID ,TCHAR* pUDN, unsigned int nActionID)
{
	SMPInt* nCmdID = NULL;
	nCmdID = (SMPInt*)malloc(sizeof(SMPInt));
	*nCmdID = nActionID;

	SMPMSCPGetSearchCapabilities(nConnectionID, pUDN, (SMPVoid*)nCmdID);	
}
*
* @endcode
* Callback Handling
* @code
*
// Command Response Callback
void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("Browse")) == 0)
	{
		browseView->ProcessBrowseResponse(nConnectionID,  pActionName, nErr, pCpResponse);
	}

	//...

	else if(_wcsicmp(pActionName, _T("GetSearchCapabilities")) == 0)
	{
		SMPChar* pTmp = NULL;

		HSmpMSCPCRGetSearchCaps(pCpResponse, &pTmp);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTmp);
	}

	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPGetSearchCapabilities(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPUint nActionID);

/**
* This is a function to send the SortCapability Action through MSCP to check DMS's sort ability. 
* This is asyncronus function call . Please check the callback how to handle the GetSearchCapability response
*
* @param 	nConnectionID
*				[IN] Profile ID of the MSCP  which is created by SMPInitProfile function of SMP.
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
*
* @return	DERR_NO_ERROR 					On succees.
*			DERR_OUT_OF_MEMORY 				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetSortCaps
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
void SendGetSortCapabilityRequest(unsigned int nConnectionID ,TCHAR* pUDN, unsigned int nActionID)
{
	SMPInt* nCmdID = NULL;
	nCmdID = (SMPInt*)malloc(sizeof(SMPInt));
	*nCmdID = nActionID;

	SMPMSCPGetSearchCapabilities(nConnectionID, pUDN, (SMPVoid*)nCmdID);	
}
*
* @endcode
* Callback Handling
* @code
*
// Command Response Callback
void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("Browse")) == 0)
	{
		browseView->ProcessBrowseResponse(nConnectionID,  pActionName, nErr, pCpResponse);
	}

	//...

	else if(_wcsicmp(pActionName, _T("GetSortCapabilities")) == 0)
	{
		SMPChar* pTmp = NULL;

		HSmpMSCPCRGetSortCaps(pCpResponse, &pTmp);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTmp);
	}

	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPGetSortCapabilities(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPUint nActionID);


/**
* This is a function to send the GetSystemUpdateID Action through MSCP to get DMS's CDS Update ID. 
* This is asyncronus function call . Please check the callback how to handle the GetSearchCapability response
*
* @param 	nConnectionID
*				[IN] Profile ID of the MSCP  which is created by SMPInitProfile function of SMP.
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
*
* @return	DERR_NO_ERROR 					On succees.
*			DERR_OUT_OF_MEMORY 				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetSystemUpdateID()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
void SendGetGetSystemUpdateIDRequest(unsigned int nConnectionID ,TCHAR* pUDN, unsigned int nActionID)
{
	SMPInt* nCmdID = NULL;
	nCmdID = (SMPInt*)malloc(sizeof(SMPInt));
	*nCmdID = nActionID;

	SMPMSCPGetSystemUpdateID(nConnectionID, pUDN, (SMPVoid*)nCmdID);	
}
*
* @endcode
* Callback Handling
* @code
*
// Command Response Callback
void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("Browse")) == 0)
	{
		browseView->ProcessBrowseResponse(nConnectionID,  pActionName, nErr, pCpResponse);
	}

	//...
	
	else if(_wcsicmp(pActionName, _T("GetSystemUpdateID")) == 0)
	{
		SMPChar* pTmp = NULL;

		HSmpMSCPCRGetSystemUpdateID(pCpResponse, &pTmp);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTmp);
	}

	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPGetSystemUpdateID(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPUint nActionID);

/**
* This is a function to send the SMP Browse Action through MSCP. This is asyncronus function call . Please check the callback
* how to handle the browse response
*
* @param 	nConnectionID
*				[IN] Profile ID of the MSCP  which is created by SMPInitProfile function of SMP.
*
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pObjectId
*				[IN] Objet ID of the object.
* @param	startIndex
*				[IN] Current users Start Index.
* @param	count
*				[IN] Item request count.
* @param	nActionID
*				[IN] Action ID. The value must bigger than 0. This value will be returned with response. Application must map request and response by this action ID.
*
* @return	DERR_NO_ERROR 					On succees.
*			DERR_OUT_OF_MEMORY 				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
* @see
* A Browse Response is consist of NumberReturned,TotalMatches, TotalUpdateID, ObjectNumberOfObjects and Objects
* [NumberReturned][TotalMatches][TotalUpdateID][ObjectNumberOfObjects][Object][Object...]
* The Object is consist of object metadata and Resources
* [Metadata][Metadata...][Resource][Resource...]
* The Resource is consist of resource data
* [Metadata][Metadata...]
<br>
<b>Browse, Search and CreateObject</b><br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetNumberReturned()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTotalMatches()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTotalUpdateID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectNumberOfObjects()
<br>
<b>For Object of Browse, Search and CreateObject Result</b><br>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectTitle()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectDate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectArtist()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectSearchable()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectDuration()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectChildCount()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectParentID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetIsContainer()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectCreationDate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectThumbnailURI()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectFileSize()
<br>
<b>For Resources of Object in Browse, Search and CreateObject result</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectNumberOfResources()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectURI()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectImportURI(
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectTransportProtocol()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectMimeType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectAdditionalProtocolInfo()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectBitrate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectSize()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectResolution()
<br>
<br>&nbsp;-&nbsp;HSmpReleaseUIReponseData()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
void BrowseView::BrowseDown(CString* CurrObjectId, int startIndex)
{
	CString* tempObjectId = NULL;
	CString* tempServer = NULL;

	const TCHAR* dmsUdn = serverListView->selectedServerUdn->GetString();
	CDmcUiDoc* tempDoc = (CDmcUiDoc *)GetDocument();

	if(currTotalMatchedCount != 0)
	{
		if(startIndex >= currTotalMatchedCount)
		{
			TRACE(_T("[GUI] No more items!!!\n"));
			return;
		}
	}

	// check whether this view comes from Search View or not
	if(isResultAfterSearch == TRUE)
	{
		tempObjectId = new CString(ReadPreviousObjectIdForSearch()->GetString());
		tempServer = new CString(serverListView->selectedServerUdn->GetString());
		DeleteAllBrowsedList();
		isResultAfterSearch = FALSE;
	}
	else
	{
		tempObjectId = new CString(CurrObjectId->GetString());
		tempServer = new CString(serverListView->selectedServerUdn->GetString());
	}

	unsigned int nCmdID = tempDoc->GetCommandID();
	if(0 == tempObjectId->Compare(_T("-1")))
	{
		serverListView->GetServerList();
		CMainFrame *pFrame=(CMainFrame *)AfxGetMainWnd();
		pFrame->SwitchView(CMainFrame::SERVER_VIEW);
	}
	else if(0 == tempObjectId->Compare(_T("0")))
	{
		SMPMSCPBrowse(gnDMCProfileID,(SMPChar*)tempServer->GetString(), _T("0"), 0, 20, (void*)&nCmdID);
		gBeforePreviousBrowseRequestID = gBrowseRequestID;
		gBrowseRequestID = _T("0");
	}
	else
	{
		SMPMSCPBrowse(gnDMCProfileID,(SMPChar*)tempServer->GetString(), (SMPChar *)tempObjectId->GetString(), startIndex, 20, (void*)&nCmdID);
		gBeforePreviousBrowseRequestID = gBrowseRequestID;
		gBrowseRequestID = *tempObjectId;
	}

	delete tempObjectId;
	delete tempServer;
}
*
* @endcode
* Callback Handling
* @code
*

// Command Response Callback
void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("Browse")) == 0)
	{
		ProcessBrowseResponse(nConnectionID,  pActionName, nErr, pCpResponse);
	}

	//...

	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
*
void BrowseView::ProcessBrowseResponse(int nProfileID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{
if(FALSE == HSmpMSCPValidateResponse(pActionName, pParamList))
{
return;
}

BOOL isBrowseView = TRUE;
CDmcUiApp *pApp = (CDmcUiApp *)AfxGetApp();
CMainFrame *pFrame=(CMainFrame *)pApp->GetMainWnd();
CView *currView = pFrame->GetActiveView();

if(currView->GetRuntimeClass() != RUNTIME_CLASS(BrowseView) )
{
isBrowseView = FALSE;
}

CString *pWillCurrentObjectID = new CString(ReadBrowseRequestId()->GetString());
CString* pPreviousObjectID = NULL;
CString* pCurrentObjectID = NULL;

pPreviousObjectID = ReadPreviousObjectId();
pCurrentObjectID = ReadCurrentObjectId();

// delete previous item list if the parent object id is deffrent !! 
if( pPreviousObjectID )
{
	if( 0 != pCurrentObjectID->Compare(pWillCurrentObjectID->GetString()))
	{			
		// New Container Browsing
		if( 0 != pPreviousObjectID->Compare(pWillCurrentObjectID->GetString()) ||
			0 == pPreviousObjectID->Compare(_T("NONE")) )
		{
			SetPreviousObjectId(pCurrentObjectID);
			SetCurrentObjectId(pWillCurrentObjectID);
			DeleteAllBrowsedList();
			pBrowseHistory->push(new CString(ReadBrowseRequestId()->GetString()));	
		}
		// else  "Browse Remain contents"

	}
	// else impossible
}
else
{
	TRACE("[ERROR]");
}

SMPUint nMatchedCount;
HSmpMSCPCRGetTotalMatches(pParamList, &nMatchedCount);
TRACE(_T("[GUI] Total Matches : %d !!\n"), nMatchedCount);
if(nMatchedCount == 0)
{
	TRACE(_T("[GUI] Total Matches is zero !!\n"));
	DeleteAllBrowsedList();
	//goto END;
}

currTotalMatchedCount = nMatchedCount;

SMPUint nReturnedObjectsCount;
SMPUint nSupportedObjectsCount;

HSmpMSCPCRGetNumberReturned(pParamList, &nReturnedObjectsCount);
TRACE(_T("[GUI] Total Browse Count : %d !!\n"), nReturnedObjectsCount);
if(nReturnedObjectsCount <= 0)
{
	TRACE(_T("[GUI] No more items !!\n"));
	//goto END;
}

// Add browsed items to ListCtrl in windows 
int itemIndex = browseListCtrl.GetItemCount();
HSmpMSCPCRGetNumberOfObjects(pParamList, &nSupportedObjectsCount);
TRACE(_T("[GUI] Total Supported Content Count : %d !!\n"), nReturnedObjectsCount);
for(unsigned int i = 0 ; i < nSupportedObjectsCount ; i++)
{
	int nType;
	SMPUint nDuration = 0;

	BROWSE_INFO* tempObjInfo =(BROWSE_INFO *) malloc(sizeof(BROWSE_INFO));
	memset(tempObjInfo, 0, sizeof(BROWSE_INFO));

	HSmpMSCPCRGetObjectDuration(pParamList, i+1, &nDuration);
	tempObjInfo->duration = nDuration;

	SMPUint nChildCount = 0;
	HSmpMSCPCRGetObjectChildCount(pParamList, i+1,  &nChildCount);
	tempObjInfo->nChildCount = nChildCount;

	SMPChar* pObjType = NULL;
	HSmpMSCPCRGetObjectType(pParamList, i+1, &pObjType);
	if(pObjType)
	{
		if(wcscmp(pObjType, _T("CONTAINER")) == 0)
		{
			tempObjInfo->nObjectType = SMP_OBJECT_CONTAINER;
		}
		else if(wcscmp(pObjType, _T("IMAGE")) == 0)
		{
			tempObjInfo->nObjectType = SMP_OBJECT_IMAGE;
		}
		else if(wcscmp(pObjType, _T("AUDIO")) == 0)
		{
			tempObjInfo->nObjectType = SMP_OBJECT_MUSIC;
		}
		else if(wcscmp(pObjType, _T("VIDEO")) == 0)
		{
			tempObjInfo->nObjectType = SMP_OBJECT_VIDEO;
		}
		else if(wcscmp(pObjType, _T("UNKNOWN")) == 0)
		{
			tempObjInfo->nObjectType = SMP_OBJECT_UNKNOWN;
		}
		else if(wcscmp(pObjType, _T("NOTSUPPORTED")) == 0)
		{
			tempObjInfo->nObjectType = SMP_OBJECT_NOTSUPPORTED;
		}
	}		

	SMPChar* pObjID;
	HSmpMSCPCRGetObjectID(pParamList, i+1, &pObjID);
	tempObjInfo->pObjectId = _wcsdup(pObjID);

	tempObjInfo->pObjectParentId = _wcsdup(pWillCurrentObjectID->GetString());


	SMPUint nNumberOfResource;
	HSmpMSCPCRGetObjectNumberOfResources(pParamList, i+1, &nNumberOfResource);
	if(nNumberOfResource < 1)
	{
		TRACE("[BrowseView] Error No Resource!!!, ProcessBrowseResponse");
	}
	else
	{
		SMPAppList* pResource = NULL;

		pResource = SMPListCreate();

		for(SMPUint nCnt = 0; nCnt < nNumberOfResource; nCnt++)
		{
			SMPChar* pURI = NULL;
			SMPChar* pTransport = NULL;
			SMPChar* pMimeType = NULL;
			SMPChar* pProtocolInfo = NULL;

			HSmpMSCPCRGetObjectURI(pParamList, i+1, nCnt+1, &pURI);
			HSmpMSCPCRGetObjectTransportProtocol(pParamList, i+1, nCnt+1, &pTransport);
			HSmpMSCPCRGetObjectMimeType(pParamList, i+1, nCnt+1, &pMimeType);
			HSmpMSCPCRGetObjectAdditionalProtocolInfo(pParamList, i+1, nCnt+1, &pProtocolInfo);

			if(pURI == NULL || pMimeType == NULL)
			{
				TRACE("[BrowseView] Error Invalid Resource!!!, ProcessBrowseResponse");
				continue;
			}

			RESOURCE_INFO* pRI = {0,};

			pRI = (RESOURCE_INFO*)malloc(sizeof(RESOURCE_INFO));
			memset(pRI, 0, sizeof(RESOURCE_INFO));

			pRI->pURI = _wcsdup(pURI);
			pRI->pTransport = _wcsdup(pTransport);
			pRI->pMimetype = _wcsdup(pMimeType);
			pRI->p4thField = _wcsdup(pProtocolInfo);

			SMPListAddItem(pResource, pRI);
		}
		tempObjInfo->plstURI = pResource;
	}

	SMPChar* pObjTitle = NULL;;
	SMPChar* pParseTitle	= NULL ;
	SMPChar* pTemp1 =  L"&amp";

	HSmpMSCPCRGetObjectTitle(pParamList, i+1, &pObjTitle);
	//to solve the problem of &amp; in the browse list.
	//iTemp = pObjTitle->Find("amp;");
	if ( pObjTitle )
	{
		pParseTitle = wcsstr( pObjTitle, pTemp1 );

		if ( pParseTitle )
		{
			pParseTitle = checkAmpersand( pObjTitle ) ;
			tempObjInfo->pTitle = _wcsdup(pParseTitle);
			delete pObjTitle;
		}
		else
			tempObjInfo->pTitle = _wcsdup(pObjTitle);

		nType = tempObjInfo->nObjectType;

		if((nType < 0) || (nType > 3)) {
			nType = 4;
		}
		
		if(isBrowseView == TRUE)
			browseListCtrl.InsertItem (
			LVIF_TEXT | LVIF_PARAM | LVIF_IMAGE,
			itemIndex,
			tempObjInfo->pTitle,
			NULL,
			NULL,
			nType,
			(LPARAM)tempObjInfo);
	}
	else
	{
		TRACE("[BrowseView] Error Title is NULL!!!, ProcessBrowseResponse");
		if ( tempObjInfo )
		{
			if(tempObjInfo->pObjectId )
				free(tempObjInfo->pObjectId);

			if(tempObjInfo->pObjectParentId )
				free(tempObjInfo->pObjectParentId);	

			if(tempObjInfo->pTitle )
				free(tempObjInfo->pTitle);

			SMPListFreeAllListItem(tempObjInfo->plstURI);

			free(tempObjInfo);
		}
	}
}
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPBrowse(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPChar* pObjectId,IN SMPInt startIndex,IN SMPInt count,IN SMPUint nActionID);

/**
* This is a function to send the SMP GetTransferService Progress  to the Requested udn
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pObjectId
*				[IN] ContainerId of the object.
* @param 	startIndex
*				[IN] Start index of the search.
* @param 	keyword
*				[IN] Search criteria or keyword that has to searched.
* @param 	count
* 				[IN] Item request count.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
*
* @see		
* A Search Response is consist of NumberReturned,TotalMatches, TotalUpdateID, ObjectNumberOfObjects and Objects
* [NumberReturned][TotalMatches][TotalUpdateID][ObjectNumberOfObjects][Object][Object...]
* The Object is consist of object metadata and Resources
* [Metadata][Metadata...][Resource][Resource...]
* The Resource is consist of resource data
* [Metadata][Metadata...]
<br>
<b>Browse, Search and CreateObject</b><br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetNumberReturned()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTotalMatches()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTotalUpdateID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectNumberOfObjects()
<br>
<b>For Object of Browse, Search and CreateObject Result</b><br>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectTitle()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectDate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectArtist()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectSearchable()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectDuration()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectChildCount()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectParentID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetIsContainer()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectCreationDate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectThumbnailURI()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectFileSize()
<br>
<b>For Resources of Object in Browse, Search and CreateObject result</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectNumberOfResources()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectURI()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectImportURI(
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectTransportProtocol()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectMimeType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectAdditionalProtocolInfo()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectBitrate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectSize()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectResolution()
<br>
<br>&nbsp;-&nbsp;HSmpReleaseUIReponseData()
* @remark	Response will be returned with CommandResponseCallback callback function.

* <p><b>Example: </b></p>
* @code
*
*
void SearchView::SearchObject()
{
	CString tempString;
	CDmcUiDoc* tempDoc = (CDmcUiDoc *)GetDocument();

	UpdateData(FALSE);
	SearchKeywordTextCtrl.GetWindowText(tempString);
	TRACE(_T("\n[GUI-Search] Container ID : %s\n"), ReadContainerID()->GetString());

	unsigned int nCmdID = tempDoc->GetCommandID();
	SMPMSCPSearch(gnDMCProfileID, (SMPChar*)serverListView->selectedServerUdn->GetString(), (SMPChar*)ReadContainerID()->GetString(), 0,(SMPChar *)tempString.GetString(), 50, &nCmdID);	

	CMainFrame *pFrame=(CMainFrame *)AfxGetMainWnd(); 
	pFrame->SwitchView(CMainFrame::BROWSE_VIEW);
}
*
* @endcode
* Callback Handling
* @code
*
// Command Response Callback
void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("Search")) == 0)
	{
		ProcessSearchResponse(nConnectionID,  pActionName, nErr, pCpResponse);
	}

	//...

	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
void ProcessSearchResponse(int nProfileID, TCHAR* nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{
	// Refer to Browse response dispatcher
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPSearch(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPChar* pObjectId,IN SMPInt startIndex,IN  SMPChar* keyword,IN  SMPInt count,IN SMPUint nActionID);

/**
* This is a function to send the CreatObjectRequest request to the Requested udn
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pDestContainerId
*				[IN] ContainerId of the object where object should be  created.
* @param 	pObjectInfo
				[IN]  object information.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
*
* @see			- SMPMSCPDestroyObject()
*				- HSmpSetObjectTitle(), HSmpSetObjectMimeType(), HSmpSetObjectURI(), HSmpSetObjectProtocolInfo()
*				- HSmpValidateUIResponse() ,HSmpGetGetImportURI(),HSmpReleaseUIReponseData()

* A CreateObject Request argument must set like below
* Object metadata and Resources
* [Metadata][Metadata...][Resource][Resource...]
* The Resource is consist of resource data
* [Metadata][Metadata...]
<br>
<br>&nbsp;-&nbsp;HSmpMSCPAllocRequestResources()
<br>&nbsp;-&nbsp;HSmpMSCPReleaseRequestResources ()
<br>&nbsp;-&nbsp;HSmpMSCPValidateResquest()
<br>
<b>CreateObject</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectParentID()
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectTitle()
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectDate()
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectArtist()
<br>
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectType()
<br>&nbsp;-&nbsp;HSmpMSCPRQAddObjectResource()
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectNumberOfResources()
<br>
<b>For Resource of Object of Browse, Search and CreateObject result</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectURI()
<br>&nbsp;-&nbsp;HSmpMSCPRQSeTransportProtocol()
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectMimeType()
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectAdditionalProtocolInfo()
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectBitrate()
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectSize()
<br>&nbsp;-&nbsp;HSmpMSCPRQSetObjectResolution()
<br>
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCreatedObjectID()
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
SMPBool
DownloadManager::__SendCreatObjectRequest(eFileTransferRequestType eFTRT,
						 SMPChar* pDestDMSUDN, 
						 SMPChar* pDestContainerID, 
						 SMPRequest pSrcObjectInfo,
						 SMPUint nActionId)
{
	FileTransferObjectInfo *pFileTransferObject = NULL;
	SMPChar* pTitle = NULL; 
	SMPChar* pObjectType = NULL; 
	SMPChar* pMIMEType = NULL; 
	SMPChar* pProtoInfo = NULL;
	SMPChar* pURI = NULL;
	SMPChar* pContainerID = NULL;

	SMPString* pszUDN = NULL;
	SMPString* pszTitle = NULL; 
	SMPString* pszObjectType = NULL; 
	SMPString* pszUPnPClass = NULL;
	SMPString* pszProtocolInfoTemplate = NULL;
	SMPString* pszProtocolInfo = NULL;
	SMPString* pszURI = NULL;
	SMPString* pszProtoInfo = NULL ;	
	SMPString* pszContainerID = NULL;

	SMPUint nNumberOfResource;

	pszUDN = new SMPString(pDestDMSUDN);
	if(pszUDN == NULL)
	{
		return FALSE;
	}

	if(pDestContainerID == NULL)
	{
		pszContainerID = new SMPString(_T("DLNA.ORG_AnyContainer"));
	}
	else
	{
		pszContainerID = new SMPString(pDestContainerID);
	}	
	if(pszContainerID == NULL)
	{
		goto FAILED;
	}
	pContainerID = pszContainerID->GetString();	

	HSmpMSCPRQGetObjectTitle(pSrcObjectInfo, &pTitle);
	HSmpMSCPRQGetObjectType(pSrcObjectInfo, &pObjectType);

	HSmpMSCPRQGetObjectNumberOfResources(pSrcObjectInfo, &nNumberOfResource);
	if(nNumberOfResource < 1)
	{
		goto FAILED;
	}
	HSmpMSCPRQGetObjectURI(pSrcObjectInfo, nNumberOfResource, &pURI);
	HSmpMSCPRQGetObjectMimeType(pSrcObjectInfo, nNumberOfResource, &pMIMEType);
	HSmpMSCPRQGetObjectAdditionalProtocolInfo(pSrcObjectInfo, nNumberOfResource, &pProtoInfo);

	pszTitle = new SMPString(pTitle);
	pszObjectType = new SMPString(pszObjectType); 
	pszURI = new SMPString(pURI);

	pFileTransferObject  = new FileTransferObjectInfo();
	pFileTransferObject->SetDmsUdn(pszUDN);
	pFileTransferObject->SetContainerId (pszContainerID);
	pFileTransferObject->SetTitle(pszTitle);

	pszUPnPClass = __GetClassForObject(pObjectType);
	if(pszUPnPClass)
	{
		pFileTransferObject->SetClassInfo(pszUPnPClass);
	}
	else
	{
		SMPPrintf(_T("[mscpui] Error to get object class, StartDownload"));
		goto FAILED;
	}

	pszProtocolInfoTemplate = new SMPString(_T("http-get:*:%s:%s"));
	pszProtocolInfo = new SMPString();
	pszProtocolInfo->Format(_T("http-get:*:%s:%s"), 
		pMIMEType, pProtoInfo?pProtoInfo:_T("*")); 
	pFileTransferObject->SetProtoInfo(pszProtocolInfo);

	pFileTransferObject->SetSourceUri(pszURI);
	pFileTransferObject->SetCurrentState(STATE_CREAT_OBJECT);
	pFileTransferObject->SetActionId(nActionId);
	pFileTransferObject->SetRequestType(eFTRT);

	SMP_ERROR_CODE nRes = DERR_UNKNOWN;
	SMPUint *nCmdID = NULL;
	nCmdID = (SMPUint*)SMPMemAllocMA(sizeof(SMPUint));
	*nCmdID = nActionId;
	
	nRes = SMPMSCPCreatObject(mnConnectionID, pDestDMSUDN, pContainerID, pSrcObjectInfo, (SMPVoid*)nCmdID);
	if(nRes != DERR_NO_ERROR)
	{
		goto FAILED;
	}

	mpDownloadReqList->AddItem(pFileTransferObject);

	SMPMemFree(pContainerID);
	if(pszTitle) delete pszTitle;
	if(pszObjectType) delete pszObjectType;
	if(pszProtocolInfoTemplate) delete pszProtocolInfoTemplate;
	if(pszProtoInfo) delete pszProtoInfo;
	if(pszURI) delete pszURI;
	if(pszUPnPClass) delete pszUPnPClass;

	if(pszUDN) delete pszUDN;
	if(pszProtoInfo) delete pszProtoInfo;
	if(pszContainerID) delete pszContainerID;
	
	return TRUE;

FAILED:
	SMPMemFree(pContainerID);
	if(pszTitle) delete pszTitle;
	if(pszObjectType) delete pszObjectType;
	if(pszProtocolInfoTemplate) delete pszProtocolInfoTemplate;
	if(pszProtoInfo) delete pszProtoInfo;
	if(pszURI) delete pszURI;
	if(pszUPnPClass) delete pszUPnPClass;

	if(pszUDN) delete pszUDN;
	if(pszProtoInfo) delete pszProtoInfo;
	if(pszContainerID) delete pszContainerID;

	return FALSE;
}

*
* @endcode
* Callback Handling
* @code
*
// Command Response Callback
void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("CreateObject")) == 0)
	{
		SMPChar* pObjectID = NULL;
		SMPChar* pTitle = NULL;		
		SMPUint nNumberOfObjects;
		SMPUint nNumberOfResources;
		SMPChar* pURI = NULL;
		SMPChar* pImportURI = NULL;		
		SMPChar* pAdditionalProtocolInfo = NULL;
		SMPUint nCommandID;

		HSmpMSCPCRGetNumberOfObjects(pCpResponse, &nNumberOfObjects);

		HSmpMSCPCRGetObjectID(pCpResponse, nNumberOfObjects, &pObjectID);		
		HSmpMSCPCRGetObjectTitle(pCpResponse, nNumberOfObjects, &pTitle);

		HSmpMSCPCRGetObjectNumberOfResources(pCpResponse, nNumberOfObjects, &nNumberOfResources);
		HSmpMSCPCRGetObjectURI(pCpResponse, nNumberOfObjects, nNumberOfResources, &pURI);
		HSmpMSCPCRGetObjectImportURI(pCpResponse, nNumberOfObjects, nNumberOfResources, &pImportURI);
		HSmpMSCPCRGetObjectAdditionalProtocolInfo(pCpResponse, nNumberOfObjects, nNumberOfResources, &pAdditionalProtocolInfo);
		HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);

		TRACE(_T("[DmcUiDoc] %s ===> \n"), pActionName);
		TRACE(_T("[DmcUiDoc] ID = %s\n"), pObjectID);
		TRACE(_T("[DmcUiDoc] Title = %s\n"), pTitle);
		TRACE(_T("[DmcUiDoc] URI = %s\n"), pURI?pURI:_T("-"));
		TRACE(_T("[DmcUiDoc] ImportURI = %s\n"), pImportURI);
		TRACE(_T("[DmcUiDoc] Additional = %s\n"), pAdditionalProtocolInfo?pAdditionalProtocolInfo:_T("-"));

		// Call DownloadManager for post process
		DownloadManager::GetInstance()->HandleCreateObjectResponse(pImportURI, nCommandID);		
	}


	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPCreatObject(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN  SMPChar* pDestContainerId,IN  SMPRequest pObjectInfo,IN SMPUint nActionID);

/**
* This is a function to send the  DestroyObjectRequest to the Requested udn
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
*
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pDestroyObjectId
*				[IN] ObjectId of the object to be destroyed.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.

* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
* @remark	Response will be returned with CommandResponseCallback callback function.
* <p><b>Example: </b></p>
* @code
*
void SendDestroyObjectRequest(int nProfileID, int pUDN, char* pObjectId)
{
	CDmcUiDoc* tempDoc = (CDmcUiDoc *)GetDocument();
	SMPMSCPDestroyObject(nConnectionID ,pUDN, pObjectId, &pObjectInfo,tempDoc->GetCommandID());
}
*
* @endcode
* Callback Handling
* @code
*
*
void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("DestroyObject")) == 0)
	{		
		TRACE(_T("[DmcUiDoc] %s \n"), pActionName);
	}

	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPDestroyObject(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPChar* pDestroyObjectId,IN SMPUint nActionID);

/**
* This is a function to send the SMP CreatObjectRequest and ImportUri request to the Requested udn
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
*
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pImportUri
*				[IN] ImportUri returned by the CreatObject.
* @param	pSourceUri
*				[IN] Source for the Dowloading the content.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
*
*
* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
SMPVoid
DownloadManager::__SendImportUriRequest(SMPChar* pDMSUDN, 
										SMPChar* pImportURI, 
										SMPChar* pSourceURI, 
										SMPUint nActionId)
{
	SMPUint *nCmdID = NULL;
	nCmdID = (SMPUint*)SMPMemAllocMA(sizeof(SMPUint));
	*nCmdID = nActionId;
	SMPMSCPImportResource(mnConnectionID, pDMSUDN, pImportURI, pSourceURI, (SMPVoid*)nCmdID);

	return;
}
*
* @endcode
* Callback Handling
* @code
*

void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("ImportResource")) == 0)
	{
		SMPChar* pTransferID = NULL;
		SMPUint nCommandID;

		HSmpMSCPCRGetTransferID(pCpResponse, &pTransferID);
		HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTransferID);

		// Call DownloadManager
		DownloadManager::GetInstance()->HandleImportResource(pTransferID, nCommandID);

		// Call CopyListView to send importURI
		copyListView->ProcessCopyitemResponse(nConnectionID, _T("ImportResource"), nErr, pCpResponse);
	}
	
	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPImportResource(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPChar* pImportUri,IN SMPChar* pSourceUri,IN  SMPUint nActionID);


/**
* This is a function to send the SMP CreatObjectRequest and Export resource to the Requested udn
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
*
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pExportURI
*				[IN] ExportURI returned by the CreatObject.
* @param	pSourceURI
*				[IN] Source for the Dowloading the content.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
*
*
* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
SMPVoid
DownloadManager::__SendExportUriRequest(SMPChar* pDMSUDN, 
										SMPChar* pExportURI, 
										SMPChar* pSourceURI, 
										SMPUint nActionId)
{
	SMPUint *nCmdID = NULL;
	nCmdID = (SMPUint*)SMPMemAllocMA(sizeof(SMPUint));
	*nCmdID = nActionId;
	SMPMSCPExportResource(mnConnectionID, pDMSUDN, pExportURI, pSourceURI, (SMPVoid*)nCmdID);

	return;
}
*
* @endcode
* Callback Handling
* @code
*

void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("ExportResource")) == 0)
	{
		SMPChar* pTransferID = NULL;
		SMPUint nCommandID;

		HSmpMSCPCRGetTransferID(pCpResponse, &pTransferID);
		HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTransferID);

		// Call DownloadManager
		DownloadManager::GetInstance()->HandleExportResource(pTransferID, nCommandID);

		// Call CopyListView to send importURI
		copyListView->ProcessCopyitemResponse(nConnectionID, _T("ImportResource"), nErr, pCpResponse);
	}
	
	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPExportResource(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPChar* pExportURI,IN SMPChar* pSourceURI,IN  SMPUint nActionID);

/**
* This is a function to send the Stop Resource Transfer request  to the Requested udn.
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
*
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pTransferId
*				[IN] Transfer Id. returned by the SMPMSCPImportResource.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
*
* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
void CopyListView::StopCopyItem()
{
	CDmcUiDoc* tempDoc = (CDmcUiDoc *)GetDocument();
	unsigned int commID = tempDoc->GetCommandID();
	unsigned int* pnCmdID = NULL;

	pnCmdID = (unsigned int*)malloc(sizeof(unsigned int));
	*pnCmdID = commID;
	
	SMPMSCPStopTransfer(gnDMCProfileID, (SMPChar *)ReadDestinationServerUdn()->GetString(), (SMPChar *)currentTransferID->GetString(), pnCmdID);
}
*
* @endcode
* Callback Handling
* @code
*

void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("StopTransfer")) == 0)
	{		
		TRACE(_T("[DmcUiDoc] %s \n"), pActionName);
	}

	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPStopTransfer(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN  SMPChar* pTransferId ,IN SMPUint nActionID);

/**
* This is a function to send the SMP GetTransferService Progress  to the Requested udn
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
*
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pTransferId
*				[IN] TransferId Dowloading the content.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.

* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferStatus()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferLength()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferTotal()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
*
void CopyListView::StartGetProgressStatus()
{
	CDmcUiDoc* tempDoc = (CDmcUiDoc *)GetDocument();

	SMPChar* pszDMSUDN = NULL;
	SMPChar* pszTransferID = NULL;
	SMPUint* pnCmdID = NULL;

	pszDMSUDN = (SMPChar *)ReadDestinationServerUdn()->GetString();
	pszTransferID = (SMPChar *)ReadTransferID()->GetString();
	pnCmdID = (SMPUint*)malloc(sizeof(SMPUint));
	*pnCmdID = tempDoc->GetCommandID();
	SMPMSCPGetTransferProgress(gnDMCProfileID, 
		pszDMSUDN, pszTransferID, (void*)pnCmdID);

	TRACE(_T("[GUI] Start GetProgressAction!!(index = %d)\n"), currentCopyItemIndex);
	SetTimer(TIMER_ID_GETPROGRESSS, TIMER_INTERVAL_GETPROGRESS, NULL);
}
*
* @endcode
* Callback Handling
* @code
*

void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("GetTransferProgress")) == 0)
	{
		SMPChar* pTransferStatus = NULL;
		SMPChar* pTransferLength = NULL;
		SMPChar* pTransferTotal = NULL;

		HSmpMSCPCRGetTransferStatus(pCpResponse, &pTransferStatus);
		HSmpMSCPCRGetTransferLength(pCpResponse, &pTransferLength);
		HSmpMSCPCRGetTransferTotal(pCpResponse, &pTransferTotal);

		TRACE(_T("[DmcUiDoc] %s ===>\n"), pActionName);
		TRACE(_T("[DmcUiDoc] Status = %s\n"), pTransferStatus);
		TRACE(_T("[DmcUiDoc] Length = %s\n"), pTransferLength);
		TRACE(_T("[DmcUiDoc] Total = %s\n"), pTransferTotal);

		// Call CopyList to update copying progress
		copyListView->ProcessGetTransferStatus(nConnectionID, _T("TransferProgress"), nErr, pCpResponse);
	}
	
	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPGetTransferProgress(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPChar* pTransferId,IN SMPUint nActionID);

/**
* This is a function to send the  Delete Import Res to the Requested udn
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pImportUri
*				[IN] Import URI of the created object.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID

* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferID()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
void SendDelImportResRequest(int nProfileID, int pUDN, SMP_EVENT pObjectId)
{
	CDmcUiDoc* tempDoc = (CDmcUiDoc *)GetDocument();
	SMPMSCPDelImportRes(nConnectionID ,pUDN, pImportUri,tempDoc->GetCommandID());
}
*
* @endcode
* Callback Handling
* @code
*

void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("DeleteResource")) == 0)
	{
		TRACE(_T("[DmcUiDoc] %s \n"), pActionName);
	}

	HSmpMSCPReleaseResponseResources(pCpResponse);
}
*
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPDeleteResource(IN SMPUint nConnectionID, IN SMPChar* pUDN, IN  SMPChar* pImportUri, IN SMPUint nActionID);

/**
* This is a function to copy Source content (pSrcObjectInfo) to Target DMS (pDestDMSUDN)
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
* @param	pDestDMSUDN
*				[IN] Target DMS (will store a source content) UDN value.
* @param	pDestContainerID
*				[IN] Target DMS's container ID
* @param	pSrcObjectInfo
*				[IN] Source content's information
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferID()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
void CopyListView::StartCopyItem(int itemIndex)
{
	CDmcUiDoc* tempDoc = (CDmcUiDoc *)GetDocument();
	unsigned commID = tempDoc->GetCommandID();
	COPY_ITEM_INFO* tempObj = (COPY_ITEM_INFO *)copyListCtrl.GetItemData(itemIndex);

	CString* tempDestinationUdn = ReadDestinationServerUdn();
	if(0 == tempDestinationUdn->Compare(_T("None")))
	{
		AfxMessageBox(_T("Select destination server and folder"));
		return;
	}

	CString* tempDestinationFolder = ReadDestinationFolderId();
	if(0 == tempDestinationFolder->Compare(_T("None")))
	{
		tempDestinationFolder = new CString(_T("0"));
	}
	TRACE(_T("[GUI] (COPY) UDN : %s, FolderID : %s\n"), serverListView->ReadSelectedSourceServerUdn()->GetString(), tempDestinationFolder->GetString());
	TRACE(_T("[GUI] (COPY) ITEM_TITLE : %s\n"), tempObj->pTitle);

	SMPAppList* pObjectInfo = NULL;

	pObjectInfo = HSmpMSCPAllocRequestResources();
	HSmpMSCPRQSetObjectParentID(pObjectInfo, tempObj->pObjectParentId);
	HSmpMSCPRQSetObjectTitle(pObjectInfo, tempObj->pTitle);

	switch (tempObj->nObjectType)
	{//'0'-> Container, '1'-> Image, '2'->Video, '3'->Music
	case 1:
		HSmpMSCPRQSetObjectType(pObjectInfo, _T("IMAGE"));
		break;
	case 2:
		HSmpMSCPRQSetObjectType(pObjectInfo, _T("VIDEO"));
		break;
	case 3:
		HSmpMSCPRQSetObjectType(pObjectInfo, _T("AUDIO"));
		break;
	default :
		TRACE("[CopyListView] Invalid copying object!!! %s, StartCopyItem", tempObj->pTitle);
		HSmpMSCPRQSetObjectType(pObjectInfo, _T("IMAGE"));
		break;

	}

	SMPAppList* pIter = NULL;
	SMPUint nNumOfRes = 0;

	pIter = tempObj->plstURI;
	if(pIter)
	{
		RESOURCE_INFO* pRes = NULL;

		pRes = (RESOURCE_INFO*)SMPListGetCurrentItemData(pIter);
		if(pRes)
		{
			SMPAppList* pInResource = NULL;

			pInResource = SMPListCreate();
			HSmpMSCPRQSetObjectURI(pInResource, pRes->pURI);
			HSmpMSCPRQSeTransportProtocol(pInResource, pRes->pTransport);
			HSmpMSCPRQSetObjectMimeType(pInResource, pRes->pMimetype);
			HSmpMSCPRQSetObjectAdditionalProtocolInfo(pInResource, pRes->p4thField);

			HSmpMSCPRQAddObjectResource(pObjectInfo, pInResource);
			nNumOfRes++;
		}

		pIter = SMPListGetNextItem(pIter);
	}

	HSmpMSCPRQSetObjectNumberOfResources(pObjectInfo, nNumOfRes);

	if(bAnyContainer == TRUE )
	{
		SMPMSCPStartCopyToDMS(gnMSCPProfileID, (SMPChar *)tempDestinationUdn->GetString(), NULL, pObjectInfo, commID);
	}
	else
	{		
		SMPMSCPStartCopyToDMS(gnMSCPProfileID, (SMPChar *)tempDestinationUdn->GetString(),(SMPChar *)tempDestinationFolder->GetString(), pObjectInfo, commID);
	}

	copyItemRequestID = commID;
	currentCopyItemIndex = itemIndex;
}


void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		SMPChar* pErrorDescription = NULL;

		HSmpMSCPCRGetErrorDescription(pCpResponse, &pErrorDescription);
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, Desc=%s, CommandID=%s\n"), pActionName, nErr, pErrorDescription, nCommandID);
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("StartCopyToDMS")) == 0)
	{
		SMPChar* pTransferID = NULL;
		SMPUint nCommandID;

		HSmpMSCPCRGetTransferID(pCpResponse, &pTransferID);
		HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTransferID);

		// Call CopyListView to send importURI
		copyListView->ProcessCopyitemResponse(nConnectionID, _T("StartCopyToDMS"), nErr, pCpResponse);
	}
	else
	{
		TRACE(_T("[DmcUiDoc] Invalid Action!!! %s ===> \n"), pActionName);
	}
	
	HSmpMSCPReleaseResponseResources(pCpResponse);
}
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPStartCopyToLocalDMS(IN SMPUint nConnectionID, IN SMPChar* pDestDMSUDN, IN SMPChar* pDestContainerID, IN SMPRequest pSrcObjectInfo, IN SMPUint nActionID);

/**
* This is a function to copy Source content (pSrcObjectInfo) to Target DMS (pDestDMSUDN). Remote DMS
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
* @param	pSourceDMSUDN
*				[IN] Source DMS (will post the content) UDN value. 
* @param	pDestDMSUDN
*				[IN] Target DMS (will store a source content) UDN value. Remote DMS
* @param	pDestContainerID
*				[IN] Target DMS's container ID
* @param	pSrcObjectInfo
*				[IN] Source content's information
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
* @see
<b>Result</b>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetActionName()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetCommandID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetErrorDescription()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTransferID()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*
void CopyListView::StartCopyItem(int itemIndex)
{
	CDmcUiDoc* tempDoc = (CDmcUiDoc *)GetDocument();
	unsigned commID = tempDoc->GetCommandID();
	COPY_ITEM_INFO* tempObj = (COPY_ITEM_INFO *)copyListCtrl.GetItemData(itemIndex);

	CString* tempDestinationUdn = ReadDestinationServerUdn();
	if(0 == tempDestinationUdn->Compare(_T("None")))
	{
		AfxMessageBox(_T("Select destination server and folder"));
		return;
	}

	CString* tempDestinationFolder = ReadDestinationFolderId();
	if(0 == tempDestinationFolder->Compare(_T("None")))
	{
		tempDestinationFolder = new CString(_T("0"));
	}
	TRACE(_T("[GUI] (COPY) UDN : %s, FolderID : %s\n"), serverListView->ReadSelectedSourceServerUdn()->GetString(), tempDestinationFolder->GetString());
	TRACE(_T("[GUI] (COPY) ITEM_TITLE : %s\n"), tempObj->pTitle);

	SMPAppList* pObjectInfo = NULL;

	pObjectInfo = HSmpMSCPAllocRequestResources();
	HSmpMSCPRQSetObjectParentID(pObjectInfo, tempObj->pObjectParentId);
	HSmpMSCPRQSetObjectTitle(pObjectInfo, tempObj->pTitle);

	switch (tempObj->nObjectType)
	{//'0'-> Container, '1'-> Image, '2'->Video, '3'->Music
	case 1:
		HSmpMSCPRQSetObjectType(pObjectInfo, _T("IMAGE"));
		break;
	case 2:
		HSmpMSCPRQSetObjectType(pObjectInfo, _T("VIDEO"));
		break;
	case 3:
		HSmpMSCPRQSetObjectType(pObjectInfo, _T("AUDIO"));
		break;
	default :
		TRACE("[CopyListView] Invalid copying object!!! %s, StartCopyItem", tempObj->pTitle);
		HSmpMSCPRQSetObjectType(pObjectInfo, _T("IMAGE"));
		break;

	}

	SMPAppList* pIter = NULL;
	SMPUint nNumOfRes = 0;

	pIter = tempObj->plstURI;
	if(pIter)
	{
		RESOURCE_INFO* pRes = NULL;

		pRes = (RESOURCE_INFO*)SMPListGetCurrentItemData(pIter);
		if(pRes)
		{
			SMPAppList* pInResource = NULL;

			pInResource = SMPListCreate();
			HSmpMSCPRQSetObjectURI(pInResource, pRes->pURI);
			HSmpMSCPRQSeTransportProtocol(pInResource, pRes->pTransport);
			HSmpMSCPRQSetObjectMimeType(pInResource, pRes->pMimetype);
			HSmpMSCPRQSetObjectAdditionalProtocolInfo(pInResource, pRes->p4thField);

			HSmpMSCPRQAddObjectResource(pObjectInfo, pInResource);
			nNumOfRes++;
		}

		pIter = SMPListGetNextItem(pIter);
	}

	HSmpMSCPRQSetObjectNumberOfResources(pObjectInfo, nNumOfRes);

	if(bAnyContainer == TRUE )
	{
		SMPMSCPStartCopyToDMS(gnMSCPProfileID, (SMPChar *)tempDestinationUdn->GetString(), NULL, pObjectInfo, commID);
	}
	else
	{		
		SMPMSCPStartCopyToDMS(gnMSCPProfileID, (SMPChar *)tempDestinationUdn->GetString(),(SMPChar *)tempDestinationFolder->GetString(), pObjectInfo, commID);
	}

	copyItemRequestID = commID;
	currentCopyItemIndex = itemIndex;
}


void MSCPDeviceCommandResponseCallback( SMPInt nConnectionID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
{
	SMPUint nCommandID;

	if(pCpResponse == NULL)
	{
		TRACE("[DmcUiDoc] CommandResponse, argument list is NULL\n");
		return;
	}

	nCommandID = HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
	if(nErr != DERR_NO_ERROR)
	{
		SMPChar* pErrorDescription = NULL;

		HSmpMSCPCRGetErrorDescription(pCpResponse, &pErrorDescription);
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, Desc=%s, CommandID=%s\n"), pActionName, nErr, pErrorDescription, nCommandID);
		TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, CommandID=%s\n"), pActionName, nErr, nCommandID);
		return;
	}

	if(_wcsicmp(pActionName, _T("StartCopyToDMS")) == 0)
	{
		SMPChar* pTransferID = NULL;
		SMPUint nCommandID;

		HSmpMSCPCRGetTransferID(pCpResponse, &pTransferID);
		HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
		TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTransferID);

		// Call CopyListView to send importURI
		copyListView->ProcessCopyitemResponse(nConnectionID, _T("StartCopyToDMS"), nErr, pCpResponse);
	}
	else
	{
		TRACE(_T("[DmcUiDoc] Invalid Action!!! %s ===> \n"), pActionName);
	}
	
	HSmpMSCPReleaseResponseResources(pCpResponse);
}
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPStartCopyToRemoteDMS(IN SMPUint nConnectionID, IN SMPChar* pSourceDMSUDN, IN SMPChar* pDestDMSUDN, IN SMPChar* pDestContainerID, IN SMPRequest pSrcObjectInfo, IN SMPUint nActionID);

/**
* This is a function to stop copy operation.
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
* @param	pDMSUDN
*				[IN] Target DMS (storing a source content) UDN value.
* @param	pObjectURI
*				[IN] Source content's URI
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID

* @see
* @remark	Response will be returned as "StopTransfer" with CommandResponseCallback callback function.
*
 * <p><b>Example: </b></p>
* @code
*SMP_ERROR_CODE
SMPMSCPStopCopyTransfer(IN SMPUint nConnectionID, IN SMPChar* pDMSUDN, IN SMPChar* pObjectURI, IN SMPUint nActionId)
{
	SMPBool bRes = FALSE;
	SMPUint ActionId = nActionId;
	bRes = gpCopyManager->StopTransfer(nConnectionID, pDMSUDN, pObjectURI, &ActionId);

	if(bRes == FALSE)
	{
		return DERR_UNKNOWN;
	}
	return DERR_NO_ERROR;
}
* @endcode
* @ingroup MSCPRequest
*
*/
SMP_ERROR_CODE SMPMSCPStopCopyTransfer(IN SMPUint nConnectionID, IN SMPChar* pDMSUDN, IN SMPChar* pObjectURI, IN SMPUint nActionID);

/************************************************************************/
/* Eventing                                                             */
/************************************************************************/

;

 /**
   * This function used to subscribe the event for the given device UDN.\n
   *
   * @param 	nConnectionID:
   *				[IN]	Profile ID of the MSCP.
   * @param	pUDN:
   *				[In]		UDN value of the external device.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	This function is a synchronous function.
   *
   * <p><b>Example: </b></p>
   * @code
   void ServerListView::ProcessServerAddNotification(int nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pParamList)
   {
	SMPChar* dmsName = NULL;
	SMPChar* dmsUdn = NULL;

	if(HSmpMSCPValidateInfo(_T("DEVICE_ADDED"), pParamList) == FALSE)
	{
		return;
	}

	HSmpMSCPDIGetDeviceUDN(pParamList, &dmsUdn);
	if( !dmsUdn )
		return;
	CString* strDmsUdn = new CString(dmsUdn);
	HSmpMSCPDIGetDeviceName(pParamList, &dmsName);

	if( !dmsName )
	{
		delete strDmsUdn;
		return;
	}
	CString* strDmsName = new CString(dmsName);
	AddServer(strDmsName, strDmsUdn);

	// Subscribe for all service of the device.
	SMPMSCPSubscribeDevice(nConnectionID, (SMPChar*)strDmsUdn->GetString());

	delete strDmsName;
	delete strDmsUdn;

   * @endcode
   * @ingroup MSCPRequest
   */
SMP_ERROR_CODE SMPMSCPSubscribeDevice (IN SMPUint nConnectionID,IN SMPChar* pUDN );

 /**
   * This function used to subscribe the event for a particular Service of the given device UDN.\n
   *
   * @param 	nConnectionID:
   *				[IN]	Profile ID of the MSCP.
   * @param	pUDN:
   *				[In]		UDN value of the external device.
   * @param	pServiceID:
   *				[In]		Service ID of the external device.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	This function is a synchronous function.
   * @ingroup MSCPRequest
   */
SMP_ERROR_CODE SMPMSCPSubscribeService (IN SMPUint nConnectionID, IN SMPChar* pUDN, IN SMPChar* pServiceID );

 /**
   * This function used to unsubscribe the event for the given device UDN.\n
   *
   * @param 	nConnectionID:
   *				[IN]	Profile ID of the MSCP.
   * @param	pUDN:
   *				[In]		UDN value of the external device.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	This function is a synchronous function.
   * @ingroup MSCPRequest
   */
SMP_ERROR_CODE SMPMSCPUnSubscribeDevice (IN SMPUint nConnectionID, IN SMPChar* pUDN );

 /**
   * This function used to unsubscribe the event for a particular Service of the given device UDN.\n
   *
   * @param 	nConnectionID:
   *				[IN]	Profile ID of the MSCP.
   * @param	pUDN:
   *				[In]		UDN value of the external device.
   * @param	pServiceID:
   *				[In]		Service ID of the external device.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	This function is a synchronous function.
   * @ingroup MSCPRequest
   */
SMP_ERROR_CODE SMPMSCPUnSubscribeService (IN SMPUint nConnectionID, IN SMPChar* pUDN, IN SMPChar* pServiceID );



/**
   * This function used to start the Backup Session \n
   *
   * @param 	nConnectionID:
   *				[IN]	Profile ID of the MSCP.
   * @param	pUDN:
   *				[In]	UDN value of the external device.
   * @param	pNumOfContents:
   *				[IN] Number of contents to backup. 
   * @param	nSystemOff:
   *				[IN] System off  (0: do not turn off, 1: turn off)
   * @param	nActionID:
   *				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	This function is a synchronous function.
   * @ingroup MSCPRequest
   */
SMP_ERROR_CODE SMPMSCP_X_BACKUP_START (IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPChar* pNumOfContents,IN SMPInt nSystemOff ,IN SMPUint nActionID);


/**
   * This function used to stop  the Backup Session \n
   *
   * @param 	nConnectionID:
   *				[IN]	Profile ID of the MSCP.
   * @param	pUDN:
   *				[In]	UDN value of the external device.
   * @param	nSystemOff:
   *				[IN] System off  (0: do not turn off, 1: turn off)
   * @param	nActionID:
   *				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	This function is a synchronous function.
   * @ingroup MSCPRequest
   */
SMP_ERROR_CODE SMPMSCP_X_BACKUP_DONE  (IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPInt nSystemOff ,IN SMPUint nActionID);

// Modify Function and Add for AutoBackup

/**
* This is a function to send the CreatObjectRequest request to the Requested udn
*
* @param 	nConnectionID:
*				[IN]	Profile ID of the MSCP.
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pDestContainerId
*				[IN] ContainerId of the object where object should be  created.
* @param 	pObjectInfo
				[IN]  object information.
* @param	nActionID
*				[IN] Action ID. This value will be returned with response. Application must map request and response by this action ID.
*
* @see			- SMPMSCPDestroyObject()
*				- HSmpSetObjectTitle(), HSmpSetObjectDate(), HSmpSetObjectMimeType(), HSmpSetObjectURI(), HSmpSetObjectProtocolInfo()
*				- HSmpValidateUIResponse() ,HSmpGetGetImportURI(),HSmpReleaseUIReponseData()
*/
SMP_ERROR_CODE SMPMSCPCreatObjectExt(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN  SMPChar* pDestContainerId,IN  SMPRequest pObjectInfo,IN SMPUint nActionID);

/**
* This is a function to send the SMP Browse Action through MSCP. This is asyncronus function call . Please check the callback
* how to handle the browse response
*
* @param 	nConnectionID
*				[IN] Profile ID of the MSCP  which is created by SMPInitProfile function of SMP.
*
* @param	pUDN
*				[IN] Points to the character data of the DMS UDN value.
* @param	pObjectId
*				[IN] Objet ID of the object.
* @param	startIndex
*				[IN] Current users Start Index.
* @param	count
*				[IN] Item request count.
* @param	nActionID
*				[IN] Action ID. The value must bigger than 0. This value will be returned with response. Application must map request and response by this action ID.
*
* @return	DERR_NO_ERROR 					On succees.
*			DERR_OUT_OF_MEMORY 				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
* @see
* A Browse Response is consist of NumberReturned,TotalMatches, TotalUpdateID, ObjectNumberOfObjects and Objects
* [NumberReturned][TotalMatches][TotalUpdateID][ObjectNumberOfObjects][Object][Object...]
* The Object is consist of object metadata and Resources
* [Metadata][Metadata...][Resource][Resource...]
* The Resource is consist of resource data
* [Metadata][Metadata...]
<br>
<b>Browse, Search and CreateObject</b><br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetNumberReturned()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTotalMatches()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetTotalUpdateID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectNumberOfObjects()
<br>
<b>For Object of Browse, Search and CreateObject Result</b><br>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectTitle()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectDate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectArtist()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectSearchable()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectDuration()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectChildCount()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectParentID()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetIsContainer()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectCreationDate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectThumbnailURI()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectFileSize()
<br>
<b>For Resources of Object in Browse, Search and CreateObject result</b>
<br>
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectNumberOfResources()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectURI()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectImportURI(
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectTransportProtocol()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectMimeType()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectAdditionalProtocolInfo()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectBitrate()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectSize()
<br>&nbsp;-&nbsp;HSmpMSCPCRGetObjectResolution()
<br>
<br>&nbsp;-&nbsp;HSmpReleaseUIReponseData()
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* <p><b>Example: </b></p>
* @code
*/
SMP_ERROR_CODE SMPMSCPBrowseExt(IN SMPUint nConnectionID ,IN SMPChar* pUDN,IN SMPChar* pObjectId,IN SMPInt startIndex,IN SMPInt count,IN SMPUint nActionID);



#ifdef __cplusplus
	}
#endif


#endif

