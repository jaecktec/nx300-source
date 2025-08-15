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
* @file	SMPMrcpUI.h	
* @brief	This file has  all MRCP Helper functions.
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

#ifndef SMPMRCPUI_H
#define SMPMRCPUI_H

#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"

/**
*
* @defgroup MRCPUI MRCP API functions
*	@{
*/

/**
* @defgroup MRCPControl MRCP Control API
*/

/**
* @defgroup MRCPRequest MRCP Request API
*/

/**
* @}
*/

#ifdef __cplusplus
extern "C" {
#endif

/**
* This function is used to convey to the UI Developer any exception that happened in the SMP MRCP Stack. The UI developer must handle the exception with appropriate reaction. \n
*
* @param	nConnectionId
*						[IN] The unique connection id representing the DMR's connection  with the SMP STACKexceptionInfo.
* @param	ExceptionResp
*						[IN] Exception information. 
*
* @return	This function returns SMPVoid. 
*
* @ingroup	MRCPUI
* <p><b>Example:</b>
* @code
*
*	SMPVoid ExceptionCallback (SMPInt nConnectionID, SMPExceptionInfo ExceptionResp)
*	{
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

*	}

*
* @endcode
*/
typedef SMPVoid	(*  SMPMRCPExceptionCallback )		(IN SMPInt nConnectionID, IN SMPExceptionInfo ExceptionResp);

/**
* This function is used to convey to the UI Developer device information notification that happened in the SMP MRCP Stack. \n
* @param	nProfileID
*						[IN] The unique connection id representing the DMR's connection  with the SMP STACK
* @param	nEvent
*						[IN] One of the possible notification events such as SMP_DEVICE_ADDED, SMP_DEVICE_REMOVED.
* @param	nErr
*						[IN] One of the possible SMP_MRCP_ERROR_CODE for SMP stack to use.
* @param	pParamList
*						[IN] The value-list needed for the device Information notification action. \n
*							 	
*
* @return	This function returns SMPVoid. 
*
* @ingroup	MRCPUI
* <p><b>Example:</b>
* @code

void MRCPDeviceInfoNotification(SMPInt nProfileID, SMPChar* nEvent , SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{
	if(isDLNARunning == FALSE)
		return;

	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[GUI] Renderer MRCPDeviceInfoNotification error !\n"));
		return;
	}

	HSmpMRCPRQGetDeviceUDN(pParamList, &dmrUdn); // get udn

	if(devices are added)
	{
		HSmpMRCPRQGetDeviceName(pParamList, &dmrName);	// get name
		
		context = (SMPChar*)SMPMemAllocMA(sizeof(SMPChar)*128);   // context initialize
		wcscpy(context, dmrUdn);		

		SMPRequest CPRequest = NULL;     // memory allocate for list
		CPRequest = HSmpMRCPAllocRequestResources();

		HSmpMRCPRQSetActionName (CPRequest, _T("GetProtocolInfo")); //get protocolInfo if it is needed

		// renderer is added
		SMPMRCPSubscribeDevice ( nProfileID, dmrName );   // subscribe
		SMPMRCPGetProtocolInfo ( nProfileID , dmrUdn, CPRequest, (void*)context);   //getprotocol info for match the protocol between renderer and items in server
	}
	else if(devices are removed)
	{
		// if needed memory free
	}

	// if needed memory free
	HSmpReleaseUIReponseData(nEvent, pParamList);  // release the list

}

*
* @endcode
*/
typedef SMPVoid (*	SMPMRCPDeviceNotificationCallback )	(IN SMPInt nProfileID,IN SMPChar* nEvent ,IN SMP_ERROR_CODE nErr,IN SMPInfo pDeviceInfo);

/**
* This function is used to convey to the UI Developer device status information notification that happened in the SMP MRCP Stack. \n
* @param	nConnectionId
*						[IN] The unique connection id representing the DMR's connection  with the SMP STACK
* @param	nErr
*						[IN] One of the possible SMP_MRCP_ERROR_CODE for SMP stack to use.
*						
* @param	pEvent
*						[IN] The value-list needed for the device status Information. \n
*							 	
* @return	This function returns SMPVoid. 
*
* @ingroup	MRCPUI
* <p><b>Example:</b>
* @code

void MRCPDeviceStatusNotificationCallback(SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pEvent)
{
	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[GUI] Renderer MRCPDeviceStatusNotificationCallback error !\n"));
		//goto END;
	}


	if(HSmpMRCPValidateInfo(_T("STATUS_NOFITICATION"), pEvent) == FALSE)
	{
		return;
	}

	HSmpMRCPDIGetDeviceUDN(pEvent, &pUDN);
	HSmpMRCPDIGetServiceType(pEvent, &pServiceType);

	HSmpMRCPDIGetNumOfArgument(pEvent, &nNumberOfArgument);

	for (int nCnt = 0; nCnt < nNumberOfArgument; nCnt++)
	{
		HSmpMRCPDIGetStateVariable(pEvent, nCnt, &pStateVarName, &pStateVarVal);

		CString* pVarName = new CString(pStateVarName);

		if ( -1 < pVarName->Find ( _T("LastChange")) )
		{
			// Excute specific event according to each state ex) playing, stopped, paused, trasitioning
		}	
		delete pVarName;
	}

	HSmpMRCPReleaseInfoResources ( pEvent );
}

*
* @endcode
*/
typedef SMPVoid (*	SMPMRCPDeviceStatusNotificationCallback )	(IN SMPInt nConnectionID,IN SMP_ERROR_CODE nErr,IN SMPInfo pEvent);

/**
*This function is used to convey to the UI Developer device status information notification that happened in the SMP MRCP Stack. \n
* @param	nConnectionId
*						[IN] The unique connection id representing the DMR's connection  with the SMP STACK
* @param	pActionname
*						[IN] The action name to identify this particular request
* @param	nErr
*						[IN] One of the possible SMP_MRCP_ERROR_CODE for SMP stack to use.
* @param	pParamList
*						[IN] The value-list needed for the device Information notification action. \n
*
* @return	This function returns SMPVoid. 
*
* @ingroup	MRCPUI
* <p><b>Example:</b>
* @code

void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{
	if(isDLNARunning == FALSE)
		return;

	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[GUI] Renderer MRCPCommandResponse error !\n"));
		return;
	}

	if(!((_wcsnicmp(pActionname, _T("Play"), wcslen(_T("Play")))))
	{
		//todo
	}
	else if(!(_wcsnicmp(pActionname, _T("Seek"), wcslen(_T("Seek")))))
	{
		//todo
	}
	else if(!(_wcsnicmp(pActionname, _T("Stop"), wcslen(_T("Stop")))))
	{
		//todo
	}
	else if(!((_wcsnicmp(pActionname, _T("Pause"), wcslen(_T("Pause")))))
	{
		//todo
	}
	else if(!(_wcsnicmp(pActionname, _T("GetVolume"), wcslen(_T("GetVolume")))))
	{
		//todo
	}
	else if(!(_wcsnicmp(pActionname, _T("GetPositionInfo"), wcslen(_T("GetPositionInfo")))))
	{
		//todo
	}
	else if(!(_wcsnicmp(pActionname, _T("GetProtocolInfo"), wcslen(_T("GetProtocolInfo")))))
	{
		//todo
	}
	else if 
	...

	else if(!(_wcsnicmp(pActionname, _T("COMMAND_ERROR"), wcslen(_T("COMMAND_ERROR")))))
	{
		if ( pErrorDescription )
			AfxMessageBox( pErrorDescription );
	}
}

*
* @endcode
*/
typedef SMPVoid (*	SMPMRCPCommandResponseCallback )	(IN SMPInt nConnectionID,IN const SMPChar* pActionname,IN SMP_ERROR_CODE nErr,IN SMPResponse pParamList);

/* Structures */
/**
* @brief MRCP API init structure
*
* This structure will be used to give the callback function pointer to the SMP stack.
*/
typedef struct stSMPMRCPInit 
{
	/** 
	*	fnAddMessageResponse: Pointer to function with prototype 
	*		typedef SMPVoid	(*  SMPMRCPExceptionCallback )		(IN SMPInt nConnectionID, IN SMPExceptionInfo ExceptionResp) */
	SMPMRCPExceptionCallback					fnException;

	/** 
	*	fnAddMessageResponse: Pointer to function with prototype 
	*		typedef SMPVoid (*	SMPMRCPDeviceNotificationCallback )	(int nProfileID, SMPChar* nEvent , SMP_ERROR_CODE nErr, SMPInfo pDeviceInfo) */
	SMPMRCPDeviceNotificationCallback 			fnDeviceNotify;

	/** 
	*	fnAddMessageResponse: Pointer to function with prototype 
	*		typedef SMPVoid (*	SMPMRCPDeviceStatusNotificationCallback )	(SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pEvent) */
	SMPMRCPDeviceStatusNotificationCallback				fnEventNotify;

	/** 
	*	fnAddMessageResponse: Pointer to function with prototype 
	*		typedef SMPVoid (*	SMPMRCPCommandResponseCallback )	(int nConnectionID, SMPChar* pActionname, SMP_ERROR_CODE nErr, SMPResponse pParamList) */
	SMPMRCPCommandResponseCallback					fnCommandResponse;

}SMP_MRCP_INIT_T;


/************************************************************************/
/*  INITIALIZE, TERMINATE                                               */
/************************************************************************/

/**
* This function takes in a pointer to the structure containing the  
* function pointers to the callback function implementations defined by the API.
*
* @ingroup	MRCPUI
* @param	stSMPMRCPInit
*				[IN] Specifies pointer to the structure containing function pointers to callback function implementations. 
* @param	nConnectionId
*				[OUT] Connection id that the MRCP uses to identify itself to the SMP stack
* @param	pDeviceDescripPath
*				[IN] The path of the target device class's description file for the MRCP.
*
* @return	This function returns SMP_ERROR_CODE 
* <p><b>Example:</b>
* @code

void main(void)
{

	// Set the callback-functions
	stMRCPInit.fnDeviceNotify = MRCPDeviceInfoNotification;
	stMRCPInit.fnEventNotify = MRCPDeviceStatusNotificationCallback;
	stMRCPInit.fnCommandResponse = MRCPCommandResponse;

	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;

	// Inintialize the SMP Stack..
	SMPInitializeSMP (_T("UPnPConfig.xml"));

	// Initialize the MRCP Profile and register callback-function structure.
	nErrorCode = SMPMRCPInitialize(&stSMPMRCPInit, &nConnectionId, pDeviceDescripPath);

	if(nErrorCode != DERR_NO_ERROR)
	{
	// Print out error message and error number.
	return;
	}

	// Start the network activity of MRCP Profile
	SMPMRCPStart(nConnectionId);

	...
	...
	...


	//stop the network activity of the MRCP
	SMPMRCPStop(nConnectionId);

	// Release the MRCP profile and registered callback-structure.
	SMPMRCPTerminate( pnConnectionId);
	...
	...

	// Terminate the SMP stack
	SMPTerminateSMP( );
}

*
* @endcode
*@see SMPMRCPTerminate, SMPMRCPStart, SMPMRCPStop	
*/

SMP_ERROR_CODE SMPMRCPInitialize (IN SMP_MRCP_INIT_T* stSMPMRCPInit, OUT SMPInt* nConnectionId, IN const SMPChar* pDeviceDescripPath);


/**
* This function unregisters the callback function pointer and stops the MRCP Profile.
* It MUST be called at the End of the Application Code 
*
* @param	nConnectionID: 
*				[IN] unique connection id for the MRCP
*
* @return	This function returns SMP_ERROR_CODE
*
* <p><b>Example:</b>	See the example for SMPMRCPInitialize 
* @ingroup MRCPControl
*/
SMP_ERROR_CODE SMPMRCPTerminate(IN SMPInt nConnectionID);


/**
* This function starts the MRCP Network Activity. 
*
* @param	nConnectionID: 
*				[IN] unique connection id for the MRCP
*
* @return	This function returns SMP_ERROR_CODE
* <p><b>Example:</b>	See the example for SMPMRCPInitialize 
* @ingroup MRCPControl
*/
SMP_ERROR_CODE SMPMRCPStart(IN SMPInt nConnectionID);

/**
* This function stops the MRCP Network Activity. 
*
* @param	nConnectionID: 
*				[IN] unique connection id for the MRCP
*
* @return	This function returns SMP_ERROR_CODE
*
* <p><b>Example:</b>	See the example for SMPPMRCPInitialize
*
* @ingroup MRCPControl
*/
SMP_ERROR_CODE SMPMRCPStop(IN SMPInt nConnectionID);



/**
* This function will get the renderer device information list which are all available in the network.Helper functions will be
* used to get the exact device name and the udn value of the renderers.
*
* @param 	nConnectionId:
*				[IN] connection ID of the MRCP.
*
* @param 	pResponse
*				[OUT] pResponse* response for the given request. User defined List is updated with the network searched
*                    dmr information. Helper funcitons will be used to extract the actual device information.
*
* @return		This function returns error code.\n
*					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
*					DERR_NO_ERROR			- No errors\n
*
*
* @remark	This function is a syncronus function.
*
* <p><b>Example: </b></p>
* @code
*
SMP_ERROR_CODE SMPMRCPGetDeviceList ( IN SMPInt nConnectionId, OUT SMPResponse *pResponse)
{

	nErrorCode = SMPGetDeviceList( nConnectionId, &pGCPResponse ); // get device list from stack

	if(nErrorCode == DERR_NO_ERROR)
	{
		*pResponse = HSmpMRCPAllocResponseResources();  // allocate memory space for device list. it will be used on API layer


		HSmpCPGetNoOfDeviceFromResponse ( pGCPResponse, &nNoOfDevice );  //get number of devices from stack

		HSmpMRCPCRSetActionName(*pResponse, _T("GetDeviceList"));  // set action name with tag name(GetDeviceList)
		HSmpMRCPCRSetNumberOfDevices(*pResponse, &nNoOfDevice);  // set number of devices for API layer

		for( nCount = 0; nCount < (unsigned int)nNoOfDevice; nCount++ )
		{
			// todo :  set device name type, udn, device information values for API layer
	
		}

		HSmpCPFreeDeviceListResponse(pGCPResponse); // Allocated memory from stack layer is released. 

		return DERR_NO_ERROR;
	}
	return DERR_INVALID_PARAM;
}
*
* @endcode
*
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPGetDeviceList( IN SMPInt nConnectionId, OUT SMPResponse *pResponse);

  /**
* This function will send the MSearch for rescanning the network for the media rendereres.
*
* @param 	nConnectionId:
*				[IN] connection ID of the MRCP or DMC
*
*
* @remark
* <p><b>Example: </b></p>
* @code
SMP_ERROR_CODE SMPMRCPRescanNetwork ( IN SMPInt  nConnectionId   )
{
	SMPMRCPRescanNetwork(nProfileId);
}
* @endcode
* @ingroup MRCPRequest
*
*/

SMP_ERROR_CODE SMPMRCPRescanNetwork ( IN SMPInt  nConnectionId   );


/**
* This function will get the device object information list which is all available in the network.
*
* @param 	nConnectionId:
*				[IN] connection ID of the MRCP or DMC
*
* @param	pUDN
*				[IN] Udn value of the Renderer
*                              Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param 	pResponse
*				[OUT] pParamList* response for the given request. User defined List is updated with the device information.
*				Helper funcitons will be used to extract the actual device information.
*
* @return	DERR_NO_ERROR 					on succeess.
*			DERR_OUT_OF_MEMORY,				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.
*
* @remark	This function is a syncronus function.
*
*
* <p><b>Example: </b></p>
* @code
*
SMP_ERROR_CODE SMPMRCPGetDeviceInfo ( IN SMPInt nConnectionId, IN SMPChar *pUDN, OUT SMPResponse *pResponse)
{
	SMPAppList*	  pIconList = NULL;
	DEVICE_ICON_INFO_T* tempIcon = NULL;

	nErrorCode = SMPGetDeviceInfo( nConnectionId, pUDN, &pGCPResponse );  // get device information list from stack layer 
	if(nErrorCode == DERR_NO_ERROR)
	{
		*pResponse = HSmpMRCPAllocResponseResources();
		if(*pResponse != NULL)
		{
			HSmpCPGetUDNFromDetailDeviceInfo(pGCPResponse, &ppUDN);        // get the device informations from stack layer
			HSmpCPGetDeviceNameFromDetailDeviceInfo(pGCPResponse, &pDeviceName);
			HSmpCPGetDeviceTypeFromDetailDeviceInfo(pGCPResponse, &pDeviceType);
			HSmpCPGetIPAddressFromDetailDeviceInfo(pGCPResponse, &pDeviceIPAddress);
			HSmpCPGetManufacNameFromDetailDeviceInfo(pGCPResponse, &pDeviceManufacName);
			HSmpCPGetModelNameFromDetailDeviceInfo(pGCPResponse, &pModelName);
			HSmpCPGetModelNoFromDetailDeviceInfo(pGCPResponse, &pModelNo);
			HSmpCPGetSerialNoFromDetailDeviceInfo(pGCPResponse, &pSerialNo);

			HSmpMRCPCRSetActionName(*pResponse, _T("GetDeviceInfo"));    // the device informations from stack layer are reallocate for API layer 
			HSmpMRCPCRSetName(*pResponse, pDeviceName);
			HSmpMRCPCRSetType(*pResponse, pDeviceType);
			HSmpMRCPCRSetUDN(*pResponse, ppUDN);
			HSmpMSCPCRSetIPAddress(*pResponse, pDeviceIPAddress);
			HSmpMSCPCRSetManufacturer(*pResponse, pDeviceManufacName);
			HSmpMSCPCRSetModelName(*pResponse, pModelName);
			HSmpMSCPCRSetModelNumber(*pResponse, pModelNo);
			HSmpMSCPCRSetSerialNumber(*pResponse, pSerialNo);

			HSmpCPGetNoOfIconsFromDetailDeviceInfo ( pGCPResponse, &nCount);   // for icon list
			if(nCount > 0 )
			{
				SMPAppList* tempIconList = NULL;
				HSmpCPGetIconListFromDetailDeviceInfo(pGCPResponse, &tempIconList);
				HSmpMRCPCRSetIconList(*pResponse, (SMPAny*)tempIconList);
			}

			HSmpCPFreeDeviceInfoResponse ( pGCPResponse );   // release allocated memory from stack layer

			return DERR_NO_ERROR;
		}
	}
	return DERR_INVALID_PARAM;
}
*
* @endcode
*
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPGetDeviceInfo ( IN SMPInt nConnectionId, IN SMPChar *pUDN, OUT SMPResponse *pResponse);


/**
* This function will get the GetProtocolInfo of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*					   ActionName("Get ProtocolInfo") is included
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPGetProtocolInfo ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	else if(!(_wcsnicmp(pActionname, _T("GetProtocolInfo"), wcslen(_T("GetProtocolInfo")))))
	{
		//todo
	}
}

}
* @endcode
* @see	SMPMRCPCommandResponseCallback
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPGetProtocolInfo ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );


/**
* This function will get the SetAVTransportURI of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*					   Action Name, Instance ID, Matched URI are listed
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPSetAVTransportURI ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	else if(!(_wcsnicmp(pActionname, _T("SetAVTransportURI"), wcslen(_T("SetAVTransportURI")))))
	{
		//todo
	}
}

}
* @endcode
* @see	SMPMRCPCommandResponseCallback
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPSetAVTransportURI ( IN SMPUint nConnectionId ,IN const SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );


/**
* This function will get the Mute of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @code
*
SMP_ERROR_CODE SMPMRCPGetMute ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
return nError;
}
*
* @endcode
* @ingroup MRCPRequest
*
*/

SMP_ERROR_CODE SMPMRCPGetMute( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

/**
* This function will set the Mute value of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @code
*
SMP_ERROR_CODE SMPMRCPSetMute ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPSetMute ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

  /**
* This function will get Volume of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*					   Action Name, Instance ID, Channel, Volume are listed
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPGetVolume ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{
	else if(!(_wcsnicmp(pActionname, _T("GetVolume"), wcslen(_T("GetVolume")))))
	{
		//todo
	}
}
*
* @endcode
* @see	SMPMRCPCommandResponseCallback
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPGetVolume ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

/**
* This function will set volume of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*					   Action Name, Instance ID, Channel, Volume are listed
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @code
*
SMP_ERROR_CODE SMPMRCPSetVolume ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPSetVolume ( IN SMPUint nConnectionId, IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

  /**
* This function will perform Play action of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*					   Action Name, Instance ID, Play Speed are listed
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPAVPlay ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	else if(!(_wcsnicmp(pActionname, _T("Play"), wcslen(_T("Play")))))
	{
		//todo
	}
}

}
*
* @endcode
* @see	SMPMRCPCommandResponseCallback
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPAVPlay ( IN SMPUint nConnectionId ,IN const SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

/**
* This function will perform Pause action of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*					   Action Name, Instance ID are listed
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPAVPause ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	else if(!(_wcsnicmp(pActionname, _T("Pause"), wcslen(_T("Pause")))))
	{
		//todo
	}
}

}
*
* @endcode
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPAVPause(IN SMPUint nConnectionId ,IN const SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

  /**
* This function will perform Resume action of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPAVResume ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	else if(!(_wcsnicmp(pActionname, _T("Resume"), wcslen(_T("Resume")))))
	{
		//todo
	}
}

}
*
* @endcode
* @see	SMPMRCPCommandResponseCallback
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPAVResume(IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

/**
* This function will get the SetAVTransportURI of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*					   Action ID, Instance ID are listed
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPAVStop ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	else if(!(_wcsnicmp(pActionname, _T("Stop"), wcslen(_T("Stop")))))
	{
	//todo
	}
}

}
*
* @endcode
* @see	SMPMRCPCommandResponseCallback
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPAVStop( IN SMPUint nConnectionId ,IN const SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

 /**
* This function will perfomr Seek action of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*					   Action Name, Instance ID, Seek Unit are listed
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPAVSeek ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	else if(!(_wcsnicmp(pActionname, _T("Seek"), wcslen(_T("Seek")))))
	{
		//todo
	}
}
*
* @endcode
*
* @see	SMPMRCPCommandResponseCallback
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPAVSeek( IN SMPUint nConnectionId ,IN const SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

/**
* This function will perfomr Seek action of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param  pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param  CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*
* @param  context
*				  [IN] context value. this value will be appear at response.
*
* @return	  This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPGetPlayPositioninfo ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	else if(!(_wcsnicmp(pActionname, _T("GetPositionInfo"), wcslen(_T("GetPositionInfo")))))
	{
		//todo
	}
}
*
* @endcode
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPGetPlayPositioninfo( IN SMPUint nConnectionId ,IN const SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

/**
* This function will perfomr Seek action of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param	pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param	CPRequest
*				  [IN] This list values will be used to pass parameters the Request from the UI to the MRCP Stack.
*					   Action Name, Instance ID are listed
*
* @param	context
*				  [IN] context value. this value will be appear at response.
*
* @return	This function returns error code.\n
*				  DERR_OUT_OF_MEMORY  - Memory is not available for allocating memory\n
*				  DERR_NO_ERROR 		  - No errors\n
*
* @remark  Response will be returned with MRCPCommandResponse callback function.
* @code
*
SMP_ERROR_CODE SMPMRCPGetPlayState ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context )
{	
	nError = __MRCPSendAction(nConnectionId, context, pUdn, CPRequest, CM_SERVICE_TYPE_VER, GET_PROTO_INFO);
	return nError;
}
*
* @endcode
* @code
*
* Callback Handling
void MRCPCommandResponse(int nConnectionID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	else if(!(_wcsnicmp(pActionname, _T("GetTransportInfo"), wcslen(_T("GetTransportInfo")))))
	{
		//todo
	}
}
* @endcode
* @see	SMPMRCPCommandResponseCallback
* @ingroup MRCPRequest
*
*/
SMP_ERROR_CODE SMPMRCPGetPlayState( IN SMPUint nConnectionId ,IN SMPChar* pUdn, IN SMPRequest CPRequest, IN SMPVoid* context );

/**
* This function used to Get Description Field the event for the given device UDN.\n
*
* @param 	nConnectionId
*				[IN]	Profile ID of the MRCP or DMC.
* @param	pUDN
*				[IN]		UDN value of the external device.
* @param	pTagName
*				[IN]		Tag name in the description file.
* @param	pTagValue
*				[OUT]		value of the tag name.
* @return 	SMP_ERROR_CODE - Error Code.\n
*					1. DERR_NO_ERROR - No Error.\n
*					2. DERR_INVALID_PARAM - Invalid input parameter.\n
* @see
* @remark	None
* @ingroup	MRCPRequest
*/


SMP_ERROR_CODE SMPMRCPUIGetDescriptionFieldMA ( IN SMPUint nConnectionId,IN SMPChar* pUDN ,IN SMPChar* pTagName,OUT SMPChar** pTagValue);

 /**
   * This function used to subscribe the event for the given device UDN.\n
   *
   * @param 	nConnectionId
   *				[IN]	Profile ID of the MRCP or DMC.
   * @param		pUDN
   *				[IN]		UDN value of the external device.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	None
   * @ingroup	MRCPRequest
   */
SMP_ERROR_CODE SMPMRCPSubscribeDevice ( IN SMPUint nConnectionId, IN SMPChar* pUDN );

 /**
   * This function used to set the user agent of the cp.\n
   *
   * @param		nConnectionId
   *				[IN]	Profile ID of the MRCP or DMC.
   * @param		pUserAgent
   *				[IN]		user agent of the control point.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	None
   * @ingroup	MRCPRequest
   */
   SMP_ERROR_CODE SMPMRCPSetUserAgent ( IN SMPUint nConnectionId, IN const SMPChar* pUserAgent );
   
 /**
   * This function used to subscribe the event for a particular Service of the given device UDN.\n
   *
   * @param 	nConnectionId
   *				[IN]	Profile ID of the MRCP or DMC.
   * @param		pUDN
   *				[IN]		UDN value of the external device.
   * @param		pServiceID
   *				[IN]		Service ID of the external device.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	None
   * @ingroup	MRCPRequest
   */
SMP_ERROR_CODE SMPMRCPSubscribeService ( IN SMPUint nConnectionId, IN SMPChar* pUDN, IN SMPChar* pServiceID );


 /**
   * This function used to unsubscribe the event for the given device UDN.\n
   *
   * @param 	nConnectionId
   *				[IN]	Profile ID of the MRCP or DMC.
   * @param		pUDN
   *				[IN]		UDN value of the external device.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	None
   * @ingroup	MRCPRequest
   */
SMP_ERROR_CODE SMPMRCPUnSubscribeDevice ( IN SMPUint nConnectionId, IN SMPChar* pUDN );


 /**
   * This function used to unsubscribe the event for a particular Service of the given device UDN.\n
   *
   * @param 	nConnectionId
   *				[IN]	Profile ID of the MRCP or DMC.
   * @param		pUDN
   *				[In]		UDN value of the external device.
   * @param		pServiceID
   *				[In]		Service ID of the external device.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
   * @see
   * @remark	None
   * @ingroup	MRCPRequest
   */
SMP_ERROR_CODE SMPMRCPUnSubscribeService ( IN SMPUint nConnectionId, IN SMPChar* pUDN, IN SMPChar* pServiceID );

/**
* This function will perfomr Seek action of the given media renderer.
*
* @param 	nConnectionId
*					[IN] connection ID of the MRCP
*
* @param	pUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @param	pOutParamList
*				  [OUT] This list values contains protocol information.
*
* @code
*
SMPVoid SMPMRCPGetProtocolInfoList(SMPUint nConnectionId , SMPChar* pUdn, SMPAppList** pOutParamList)
	{
		return  __MRCPGetProtocolInfoFromList(pUdn, pOutParamList); // getting protocol information from list
	}
* @endcode
* @ingroup	MRCPRequest
*
*/
SMPVoid SMPMRCPGetProtocolInfoList(IN SMPUint nConnectionId ,IN SMPChar* pUdn,OUT SMPAppList** pOutParamList);


/**
* This function will perfomr Seek action of the given media renderer.
*
* @param 	pTagValue
*					[IN] protocol information
*
* @param	DmrUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @code
*
SMPVoid SMPMRCPstoreRendererProtocolInfo(SMPChar* pTagValue, SMPChar* DmrUdn )
{
	todo;  // protocol list is stored when Renderer is added to renderer list
}
* @endcode
* @ingroup MRCPRequest
*
*/
SMPVoid SMPMRCPstoreRendererProtocolInfo(IN SMPChar* pTagValue,IN SMPChar* DmrUdn );


/**
* This function will perfomr Seek action of the given media renderer.
*
* @param  DmrUdn
*				  [IN] Udn value of the Renderer
*							  Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*
* @code
*
SMPVoid SMPMRCPdeleteRendererProtocolInfo(SMPChar* DmrUdn )
{
	todo; // delete protocol list when render is removed
}
* @endcode
* @ingroup MRCPRequest
*
*/
SMPVoid SMPMRCPdeleteRendererProtocolInfo(IN SMPChar* DmrUdn );


/**
* This function will get the current URI playing on the DMR.
*
* @param  nConnectionId
*				  [IN] connection ID of the MRCP
* @param  pUdn
*				  [IN] Udn value of the Renderer
					Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
* @param  pUriValue
*				  [OUT] current playing uri of the renderer
					 
* @code
*
SMPVoid SMPMRCPGetCurrentPlayingUri(SMPChar* DmrUdn )
{
	get CurrentURI state variable value of the UDN
}
* @endcode
* @ingroup MRCPRequest
*
*/

SMP_ERROR_CODE SMPMRCPGetCurrentPlayingUri( IN SMPUint nConnectionId ,IN SMPChar* pUdn, OUT SMPChar** pUriValue  );
#ifdef __cplusplus
	}
#endif

#endif

