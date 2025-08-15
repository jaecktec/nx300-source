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
* @file	SMPMSCPHelper.h	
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

#ifndef SMPMSCPHELPER_H
#define SMPMSCPHELPER_H

#include "SMPMscpUI.h"
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"  

/**
* @defgroup MSCPHelperFunc MSCP Helper functions
*/

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

	/** 
	* HELPER FUNCTIONS to extract arguments from the argument list supplied in the callback functions 
	*/

	/**
	* @brief Error Values for the MSCP.
	*/
	typedef enum
	{
		SMP_MSCP_UI_SUCCESS =0,													/**<  Success. */
		SMP_MSCP_UI_INVALID_INDEX =1,											/**<  Invalid Index. */
		SMP_MSCP_UI_INVALID_PARAM =2,											/**<  Invalid input param. */
		SMP_MSCP_UI_UNKNOWN =-1													/**<  Unknown error. */
	}SMP_MSCP_UI_ERROR_CODE;

	/**
	* @brief Status of any data transfer.
	*/
	typedef enum
	{
		SMP_MSCP_TRANSFER_IN_PROGRESS,											/**<  Transfer in progress. */
		SMP_MSCP_TRANSFER_STOPPED,                                              /**<  Transfer currently stopped. */
		SMP_MSCP_TRANSFER_ERROR,                                                /**<  Error occured during transfer */
		SMP_MSCP_TRANSFER_COMPLETED                                             /**<  Transfer Completed */

	}SMP_MSCP_TRANSFER_STATUS;


	/************************************************************************************/
	/*****************************Command Response related APIs**************************/
	/************************************************************************************/

	/**
	* This function allocate Response argument
	*
	* @return	The allocated Response argument
	*
	* @ingroup	MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	SMP_ERROR_CODE
	SMPMSCPGetDeviceInfo(IN SMPUint nConnectionID ,IN SMPChar* pUDN,OUT SMPResponse* pOutParamList)
	{
		SMPResponse pGCPResponse = NULL;
		SMPInt		  nErrorCode 	= DERR_NO_ERROR;
		SMPInt		  nPort = -1;
		SMPResponse   pReponse 		= NULL;
		SMPChar*      ppUDN 			= NULL;
		SMPChar*      pDeviceName = NULL;
		SMPChar*      pDeviceType = NULL;
		SMPChar*      pDeviceIPAddress = NULL;
		SMPChar*      pDeviceManufacName = NULL;
		SMPChar*      pModelName = NULL;
		SMPChar*      pModelNo = NULL;
		SMPChar*      pSerialNo = NULL;
		SMPString	  stPort;
		SMPAppList*	  pIconList = NULL;
		DEVICE_ICON_INFO_T* tempIcon = NULL;

		if(pUDN == NULL)
		{
			return DERR_INVALID_PARAM;
		}

		nErrorCode = SMPGetDeviceInfo( nConnectionID, pUDN, &pGCPResponse );
		if(nErrorCode == DERR_NO_ERROR)
		{
			*pOutParamList = HSmpMSCPAllocResponseResources();
			if(*pOutParamList != NULL)
			{
				HSmpCPGetUDNFromDetailDeviceInfo(pGCPResponse, &ppUDN);
				HSmpCPGetDeviceNameFromDetailDeviceInfo(pGCPResponse, &pDeviceName);
				HSmpCPGetDeviceTypeFromDetailDeviceInfo(pGCPResponse, &pDeviceType);

				HSmpCPGetIPAddressFromDetailDeviceInfo(pGCPResponse, &pDeviceIPAddress);
				HSmpCPGetPortFromDetailDeviceInfo(pGCPResponse, &nPort);
				HSmpCPGetManufacNameFromDetailDeviceInfo(pGCPResponse, &pDeviceManufacName);
				HSmpCPGetModelNameFromDetailDeviceInfo(pGCPResponse, &pModelName);
				HSmpCPGetModelNoFromDetailDeviceInfo(pGCPResponse, &pModelNo);
				HSmpCPGetSerialNoFromDetailDeviceInfo(pGCPResponse, &pSerialNo);

				stPort.ConvertIntToString(nPort, 10);
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("ActionName"), _T("GetDeviceInfo"));
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("UDN"), ppUDN);
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("Name"), pDeviceName);
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("Type"), pDeviceType);
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("IPAddress"), pDeviceIPAddress);
				SMPChar* pPort = stPort.GetString() ;
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("Port"), pPort);
				SMPMemFree(pPort);
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("Manufacturer"), pDeviceManufacName);
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("ModelName"), pModelName);
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("ModelNumber"), pModelNo);
				HSmpMSCPCRSetCharArgument(*pOutParamList, _T("SerialNumber"), pSerialNo);

				SMPInt nCount = 0;
				HSmpCPGetNoOfIconsFromDetailDeviceInfo ( pGCPResponse, &nCount);
				if(nCount > 0 )
				{
					SMPAppList* tempIconList = NULL;
					HSmpCPGetIconListFromDetailDeviceInfo(pGCPResponse, &tempIconList);
					HSmpMSCPCRSetListArgument(*pOutParamList, _T("IconList"), (SMPAny*)tempIconList);
				}

				HSmpCPFreeDeviceInfoResponse ( pGCPResponse );

				return DERR_NO_ERROR;
			}

			HSmpCPFreeDeviceInfoResponse ( pGCPResponse );
		}
		return DERR_INVALID_PARAM;
	}

	* @endcode
	*/ 
	SMPResponse  HSmpMSCPAllocResponseResources();

	/**
	* This function releases the UI response
	*
	* @param	pCPResponse
	*						[IN] response list from stack to UI
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup 	MSCPHelperFunc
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
			SMPChar* pErrorDescription = NULL;

			HSmpMSCPCRGetErrorDescription(pCpResponse, &pErrorDescription);
			TRACE(_T("[DmcUiDoc] %s Error Response, Code=%d, Desc=%s, CommandID=%s\n"), pActionName, nErr, pErrorDescription, nCommandID);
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
		else if( (_wcsicmp(pActionName, _T("StartCopyToLocalDMS")) == 0) ||
				(_wcsicmp(pActionName, _T("StartCopyToRemoteDMS")) == 0) )
		{
			SMPChar* pTransferID = NULL;
			SMPUint nCommandID;

			HSmpMSCPCRGetTransferID(pCpResponse, &pTransferID);
			HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);
			TRACE(_T("[DmcUiDoc] %s ===> %s\n"), pActionName, pTransferID);

			copyListView->ProcessCopyitemResponse(nConnectionID, pActionName, nErr, pCpResponse);
		}
		else
		{
			TRACE(_T("[DmcUiDoc] Invalid Action!!! %s ===> \n"), pActionName);
		}

		HSmpMSCPReleaseResponseResources(pCpResponse);
	}
	* @endcode
	*/ 
	SMP_ERROR_CODE  HSmpMSCPReleaseResponseResources (IN SMPResponse pCPResponse);

	/**
	* This function validates the correctness of the arglist for a given nEvent
	*
	* @param	pActionName
	*						[IN] Action name from SMP stack to UI vice versa
	*						ex) - "Browse"
	*						    - "Search"
	*						    - "CreateObject"
	*						    - "DeleteResource"
	*						    - "DestoryObject"
	*						    - "GetTransferProgress"
	*						    - "ImportResource"
	*						    - "StopTransfer"
	*						    - "GetDeviceList"
	*						    - "GetSearchCapabilities"
	*						    - "GetSortCapabilities"
	*						    - "GetSystemUpdateID"
	*						    - "StartCopyToDMS"
	*
	* @param	CPResponse
	*						[IN] response list from stack to UI
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup	MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void ProcessBrowseResponse(int nProfileID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
	{
		if(FALSE == HSmpMSCPValidateResponse(pActionName, pParamList))
		{
			return;
		}
			.
			.
			.
	}
	* @endcode
	*/ 
	SMPBool  HSmpMSCPValidateResponse(IN const SMPChar *pActionName, IN SMPResponse CPResponse);


	/************************************************************************/
	/* Setter                                                                     */
	/************************************************************************/

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetActionName(IN SMPResponse pReponse, IN const SMPChar* pActionName);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetCharArgument(IN SMPResponse pReponse, IN const SMPChar* pArgName, IN const SMPChar* pArgValue);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetUintArgument(IN SMPResponse pReponse, IN const SMPChar* pArgName, IN SMPUint nArgValue);

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPCRSetListArgument(IN SMPResponse pReponse, IN const SMPChar* pArgName, IN SMPVoid* pArgValue);

	// Browse, Search and CreateObject Result

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetNumberReturned(IN SMPResponse pReponse, IN SMPUint nNumberReturned);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetTotalMatches(IN SMPResponse pReponse, IN SMPUint nTotalMatches);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetTotalUpdateID(IN SMPResponse pReponse, IN SMPUint nUpdateID);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRAddObject(IN SMPResponse pReponse, IN SMPAppList* plstObject);

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPCRSetObjectNumberOfObjects(IN SMPResponse pReponse, IN SMPUint nNumberOfObject);

	// For Object of Browse, Search and CreateObject result

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPCRSetObjectID(IN SMPAppList* plstObject, IN const SMPChar* pObjID);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectTitle(IN SMPAppList* plstObject, IN const SMPChar* pObjTitle);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectDate(IN SMPAppList* plstObject, IN const SMPChar* pObjDate);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectArtist(IN SMPAppList* plstObject, IN const SMPChar* pObjArtist);

		// "CONTAINER", "IMAGE", "AUDIO", "VIDEO", "UNKNOWN", "NOTSUPPORTED"

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectType(IN SMPAppList* plstObject, IN const SMPChar* pObjType);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectChildCount(IN SMPAppList* plstObject, IN SMPUint nChildCount);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectParentID(IN SMPAppList* plstObject, IN const SMPChar* pParentId);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetIsContainer(IN SMPAppList* plstObject, IN SMPUint bIscontainer);

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPCRSetObjectCreationDate(IN SMPAppList* plstObject, IN const SMPChar* pCreationDate);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectThumbnailURI(IN SMPAppList* plstObject, IN const SMPChar* pthumbNailURI);

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPCRAddObjectResource(IN SMPAppList* plstObject, IN SMPAppList* plstResource);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectNumberOfResources(IN SMPAppList* plstObject, IN SMPUint nNumberOfResource);

	// For Resource of Object of Browse, Search and CreateObject result

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectURI(IN SMPAppList* pResource, IN const SMPChar* pObjectURI);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectImportURI(IN SMPAppList* pResource, IN const SMPChar* pObjectImportURI);
	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectResumeUpload(IN SMPAppList* pResource, IN const SMPChar* pResumeUpload) ;

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectTransportProtocol(IN SMPAppList* pResource, IN const SMPChar* pTransport);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectMimeType(IN SMPAppList* pResource, IN const SMPChar* pMimeType);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectAdditionalProtocolInfo(IN SMPAppList* pResource,  IN const SMPChar* pAdditionalProtocolInfo);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectBitrate(IN SMPAppList* pResource, IN const SMPChar* ObjectBitrate);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectSize(IN SMPAppList* pResource, IN const SMPChar* ObjectSize);	

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectResolution(IN SMPAppList* pResource, IN const SMPChar* ObjectResolution);
	
	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPCRSetObjectDuration(IN SMPAppList* plstObject, IN SMPUint nDuration);

	/************************************************************************/
	/* Getter                                                                     */
	/************************************************************************/

	/**
	* This function gets the name of action.
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pActionName
	*						[OUT] value of the action name
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void GetServerList()
	{
		SMPResponse pParamList = NULL;

		SMPMSCPGetDeviceList(gnMSCPProfileID, &pParamList);

		if(pParamList)
		{
			SMPChar* pActionName = NULL;
			HSmpMSCPCRGetActionName(pParamList, &pActionName);
			if(pActionName)
			{
				ProcessDmslistResponse(gnMSCPProfileID,pActionName, DERR_NO_ERROR,  pParamList);
			}

			HSmpMSCPReleaseRequestResources ( pParamList );
		}
	}
	* @endcode
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetActionName(IN SMPResponse pResponse, OUT SMPChar** pActionName);

	/**
	* This function gets command ID
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nCommandID
	*						[OUT] value of the command ID
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup	MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void ProcessCopyitemResponse(int nProfileID, SMPChar* pEvent, SMP_ERROR_CODE nErr, SMPResponse pCpResponse)
	{
		SMPChar* pTransferID = NULL;
		SMPUint nCommandID;

		HSmpMSCPCRGetTransferID(pCpResponse, &pTransferID);
		HSmpMSCPCRGetCommandID(pCpResponse, &nCommandID);

		if(pTransferID)
		{
			CString* tempID = new CString(pTransferID);

			if(nCommandID == (int)copyItemRequestID)
			{
				.
				.
				.
			}
		}
	}
	* @endcode
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetCommandID(IN SMPResponse pResponse, OUT SMPUint* nCommandID);

	/**
	* This function gets the error description
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pErrorDescription
	*						[OUT] value of the error description
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup	MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPReleaseResponseResources()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetErrorDescription(IN SMPResponse pResponse, OUT SMPChar** pErrorDescription);

	// GetDeviceList

	// Device Information for GetDeviceList

	/**
	* This function gets Number of devices
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pnNumberOfDevices
	*						[OUT] value of the number
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup	MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void ServerListView::ProcessDmslistResponse(int nProfileID, SMPChar* pEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
	{
		if(FALSE == HSmpMSCPValidateResponse(pEvent, pParamList))
		{
			return;
		}
		if(wcscmp(pEvent, _T("GetDeviceList")) == 0)
		{
			int itemIndex = serverListCtrl.GetItemCount();

			SMPUint nDeviceCount;
			HSmpMSCPCRGetNumberOfDevices(pParamList, &nDeviceCount);
			for(unsigned int ii = 1; ii <= nDeviceCount ; ii++)
			{
				SMPChar* pDeviceName = NULL;
				SMPChar* pDeviceUDN = NULL;
				SMPChar* pDeviceType = NULL;

				HSmpMSCPCRGetDeviceNameByIndex(pParamList, ii, &pDeviceName);

				HSmpMSCPCRGetDeviceUDNByIndex(pParamList, ii, &pDeviceUDN);

				HSmpMSCPCRGetDeviceTypeByIndex(pParamList, ii, &pDeviceType);

				itemIndex = itemIndex + 1;

				CString *dmsUdn = new CString(pDeviceUDN);
				CString *dmsName = new CString(pDeviceName);

				if( 0 == dmsUdn->Compare(ReadSelectedServerUdn()->GetString()) )
				{
					TRACE(_T(" ++ Selected DMS\n"));
					serverListCtrl.InsertItem(LVIF_TEXT | LVIF_PARAM | LVIF_IMAGE, itemIndex, dmsName->GetString(), NULL, NULL, 1, (LPARAM)dmsUdn);
				}
				else
				{
					serverListCtrl.InsertItem(LVIF_TEXT | LVIF_PARAM | LVIF_IMAGE, itemIndex, dmsName->GetString(), NULL, NULL, 0, (LPARAM)dmsUdn);
				}
				delete dmsName;

			}
		}
	}
	* @endcode
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetNumberOfDevices(IN SMPResponse  pResponse, OUT SMPUint *pnNumberOfDevices);

	/**
	* This function gets device name
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] index value
	* @param	pDeviceName
	*						[OUT] value of the device name
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPCRGetNumberOfDevices()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceNameByIndex(IN SMPResponse  pResponse, IN SMPUint nObjectIndex, OUT SMPChar **pDeviceName);

	/**
	* This function gets device type
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] index value
	* @param	pDeviceType
	*						[OUT] value of the device type
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup	MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberOfDevices()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceTypeByIndex(IN SMPResponse  pResponse, IN SMPUint nObjectIndex, OUT SMPChar **pDeviceType);

	/**
	* This function gets device UDN
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] index value
	* @param	pDeviceUDN
	*						[OUT] value of the device UDN
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup	MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberOfDevices()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceUDNByIndex(IN SMPResponse  pResponse, IN SMPUint nObjectIndex, OUT SMPChar **pDeviceUDN);

	/**
	* This function gets description XML value (for Device, Service)
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pDescriptionXML
	*						[OUT] Description XML value
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDescriptionXML(IN SMPResponse	pResponse, OUT SMPChar **pDescriptionXML);

	// Detail Device Information for GetDeviceInfo

	/**
	* This function gets device type
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pDeviceType
	*						[OUT] value of the device type
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceType(IN SMPResponse	pResponse, OUT SMPChar **pDeviceType);

	/**
	* This function gets device name
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pDeviceName
	*						[OUT] value of the device name
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceName(IN SMPResponse	pResponse, OUT SMPChar **pDeviceName);

	/**
	* This function gets device IP address
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pDeviceIPAddress
	*						[OUT] value of the IP address
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceIPAddress(IN SMPResponse	pResponse, OUT SMPChar **pDeviceIPAddress);

	/**
	* This function gets device port
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pPort
	*						[OUT] value of the port
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDevicePort (IN SMPResponse pResponse, OUT SMPChar **pPort);

	/**
	* This function gets device IP UDN
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pDeviceUDN
	*						[OUT] value of the device UDN
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceUDN(IN SMPResponse	pResponse, OUT SMPChar **pDeviceUDN);

	/**
	* This function gets device manufacturer
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pDeviceManufacturer
	*						[OUT] value of the device manufacturer
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceManufacturer(IN SMPResponse	pResponse, OUT SMPChar **pDeviceManufacturer);

	/**
	* This function gets device model name
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pDeviceModelName
	*						[OUT] value of the device model name
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceModelName(IN SMPResponse	pResponse, OUT SMPChar **pDeviceModelName);

	/**
	* This function gets device model number
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pDeviceModelNumber
	*						[OUT] value of the device model number
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceModelNumber(IN SMPResponse pResponse, OUT SMPChar **pDeviceModelNumber);

	/**
	* This function gets device serial number
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pDeviceSerialNumber
	*						[OUT] value of the device  serial number
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceSerialNumber(IN SMPResponse pResponse, OUT SMPChar **pDeviceSerialNumber);

	/**
	* This function gets no of device icons
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pNumberOfIcons
	*						[OUT] No of Icons in the response
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetNumOfDeviceIcons(IN SMPResponse pResponse, OUT SMPInt *pNumberOfIcons);
	
	/**
	* This function gets device icon information
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nIndex
	*						[IN] index in the response 
	* @param	pMimeType
	*						[OUT] mime type of the icon
	* @param	pIconWidth
	*						[OUT] width of the device icon
	* @param	pIconHeight
	*						[OUT] height of the device icon
	* @param	pIconDepth
	*						[OUT] depth of the device icon
	* @param	pIconUrl
	*						[OUT] url of the device icon
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	
	SMP_ERROR_CODE HSmpMSCPCRGetDeviceIconInfo(	IN SMPResponse pResponse, 
												IN SMPInt nIndex,
												OUT SMPChar**	pMimeType, 
												OUT SMPChar**	pIconWidth,
												OUT SMPChar**	pIconHeight,
												OUT SMPChar**	pIconDepth,
												OUT SMPChar**	pIconUrl	);

	// Browse, Search and CreateObject Result

	/**
	* This function gets number of object returned in browse response
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nNumberReturned
	*						[OUT] value of the number of object returned
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void ProcessBrowseResponse(int nProfileID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
	{
		if(FALSE == HSmpMSCPValidateResponse(pActionName, pParamList))
		{
			return;
		}

		BOOL isBrowseView = TRUE;

		CString *pWillCurrentObjectID = new CString(ReadBrowseRequestId()->GetString());
		CString* pPreviousObjectID = NULL;
		CString* pCurrentObjectID = NULL;
		
		pPreviousObjectID = ReadPreviousObjectId();
		pCurrentObjectID = ReadCurrentObjectId();
		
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

		int itemIndex = browseListCtrl.GetItemCount();
		HSmpMSCPCRGetNumberOfObjects(pParamList, &nSupportedObjectsCount);
		TRACE(_T("[GUI] Total Supported Content Count : %d !!\n"), nReturnedObjectsCount);
		for(unsigned int i = 0 ; i < nSupportedObjectsCount ; i++)
		{
			int nType;

			BROWSE_INFO* tempObjInfo =(BROWSE_INFO *) malloc(sizeof(BROWSE_INFO));
			memset(tempObjInfo, 0, sizeof(BROWSE_INFO));

			SMPUint nChildCount = 0;
			HSmpMSCPCRGetObjectChildCount(pParamList, i+1,  &nChildCount);
			tempObjInfo->nChildCount = nChildCount;

			SMPChar* pObjType = NULL;
			HSmpMSCPCRGetObjectType(pParamList, i+1, &pObjType);
			if(pObjType)
			{
				if(wcscmp(pObjType, _T("CONTAINER")) == 0)
				{
					tempObjInfo->nObjectType = OBJECT_CONTAINER;
				}
				else if(wcscmp(pObjType, _T("IMAGE")) == 0)
				{
					tempObjInfo->nObjectType = OBJECT_IMAGE;
				}
				else if(wcscmp(pObjType, _T("AUDIO")) == 0)
				{
					tempObjInfo->nObjectType = OBJECT_MUSIC;
				}
				else if(wcscmp(pObjType, _T("VIDEO")) == 0)
				{
					tempObjInfo->nObjectType = OBJECT_VIDEO;
				}
				else if(wcscmp(pObjType, _T("UNKNOWN")) == 0)
				{
					tempObjInfo->nObjectType = OBJECT_UNKNOWN;
				}
				else if(wcscmp(pObjType, _T("NOTSUPPORTED")) == 0)
				{
					tempObjInfo->nObjectType = OBJECT_NOTSUPPORTED;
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
					SMPChar* pSize = NULL;
					SMPChar* pResolution = NULL;
					SMPUint  nDuration = NULL;
					SMPChar* pProtocolInfo = NULL;
					SMPChar* pObjDate = NULL;
					SMPChar* pObjArtist = NULL;

					HSmpMSCPCRGetObjectURI(pParamList, i+1, nCnt+1, &pURI);
					HSmpMSCPCRGetObjectTransportProtocol(pParamList, i+1, nCnt+1, &pTransport);
					HSmpMSCPCRGetObjectMimeType(pParamList, i+1, nCnt+1, &pMimeType);
					HSmpMSCPCRGetObjectSize(pParamList, i+1, nCnt+1, &pSize);
					HSmpMSCPCRGetObjectResolution(pParamList, i+1, nCnt+1, &pResolution);
					HSmpMSCPCRGetObjectAdditionalProtocolInfo(pParamList, i+1, nCnt+1, &pProtocolInfo);
					HSmpMSCPCRGetObjectDate(pParamList, i+1, nCnt+1, &pObjDate);
					HSmpMSCPCRGetObjectArtist(pParamList, i+1, nCnt+1, &pObjArtist);

					HSmpMSCPCRGetObjectDuration(pParamList, i+1, nCnt+1, &nDuration);
					tempObjInfo->duration = nDuration;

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
					pRI->pSize = _wcsdup(pSize);
					pRI->pResolution = _wcsdup(pResolution);
					pRI->nDuration = nDuration;
					pRI->p4thField = _wcsdup(pProtocolInfo);

					SMPListAddItem(pResource, pRI);
				}
				tempObjInfo->plstURI = pResource;
			}

			SMPChar* pObjTitle = NULL;;
			SMPChar* pParseTitle	= NULL ;
			SMPChar* pTemp1 =  L"&amp";

			HSmpMSCPCRGetObjectTitle(pParamList, i+1, &pObjTitle);
		}
	}
	* @endcode
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetNumberReturned(IN SMPResponse pResponse, OUT SMPUint* nNumberReturned);

	/**
	* This function gets number of all object of the container
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nTotalMatches
	*						[OUT] value of all object
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetTotalMatches(IN SMPResponse pResponse, OUT SMPUint* nTotalMatches);

	/**
	* This function gets CDS update id
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nUpdateID
	*						[OUT] value of the update id
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void ProcessResponse( int nProfileID, SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPAppList* pParamList )
	{
		SMPUint nUpdateID = 0;

		if(FALSE == HSmpMSCPValidateResponse(pActionName, pParamList))
		{
			return;
		}
		HSmpMSCPCRGetTotalUpdateID( pParamList, &nUpdateID);

	}
	* @endcode
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetTotalUpdateID(IN SMPResponse pResponse, OUT SMPUint* nUpdateID);

	/**
	* This function gets number of object in SMPResponse
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nNumberOfObject
	*						[OUT] value of the number of object
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetNumberOfObjects(IN SMPResponse pResponse, OUT SMPUint* nNumberOfObject);

	// For Object of Browse, Search and CreateObject Result

	/**
	* This function gets object ID
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	pObjID
	*						[OUT] object ID
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectID(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPChar** pObjID);

	/**
	* This function gets object title
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	pObjTitle
	*						[OUT] object Title
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectTitle(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPChar** pObjTitle);

	/**
	* This function gets object creation date
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	pObjDate
	*						[OUT] object Date
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectDate(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPChar** pObjDate);

	/**
	* This function gets artist
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	pObjArtist
	*						[OUT] object artiste
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectArtist(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPChar** pObjArtist);

	/**
	* This function gets object type
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of object index
	* @param	pObjType
	*						[OUT] value of the object type
	*					- "CONTAINER", "IMAGE", "AUDIO", "VIDEO", "UNKNOWN", "NOTSUPPORTED"
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectType(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPChar** pObjType);

	/**
	* This function gets container  searchable flag
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	bSearchable
	*						[OUT]  is that object searchable or not
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectSearchable(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPUint* bSearchable);

	/**
	* This function gets container's child count
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nChildCount
	*						[OUT] child count of the object 
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectChildCount(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPUint* nChildCount);

	/**
	* This function gets object's parent id
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	pParentId
	*						[OUT] parent id of the object
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectParentID(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPChar** pParentId);

	/**
	* This function gets boolean value whether container or not
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	bIscontainer
	*						[OUT] is it a container or not
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetIsContainer(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPUint* bIscontainer);

	/**
	* This function gets object creation date
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	pCreationDate
	*						[OUT] creation date of the object
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectCreationDate(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPChar** pCreationDate);

	/**
	* This function gets thumbnail URL
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	pthumbNailURI
	*						[OUT] thumbnail uri of the object
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectThumbnailURI(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPChar** pthumbNailURI);

	/**
	* This function gets file size
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	pFileSize
	*						[OUT] file size attribute of the object
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectFileSize(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPChar** pFileSize);

	// For Resources of Object in Browse, Search and CreateObject result

	/**
	* This function gets number of resource
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nNumberOfResource
	*						[OUT] no of resource for the object
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectNumberOfResources(IN SMPResponse pResponse, IN SMPUint nObjectIndex, OUT SMPUint* nNumberOfResource);

	/**
	* This function gets object URI of resource(nResourceIndex) and object(nObjectIndex)
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nResourceIndex
	*						[IN] resource index value
	* @param	pObjectURI
	*						[OUT] object uri with the index
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectURI(IN SMPResponse pResponse, IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPChar** pObjectURI);

	/**
	* This function gets import URI of resource(nResourceIndex) and object(nObjectIndex)
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nResourceIndex
	*						[IN] resource index value
	* @param	pObjectImportURI
	*						[OUT] import object uri with the index
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectImportURI(IN SMPResponse pResponse, IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPChar** pObjectImportURI);

	SMP_ERROR_CODE HSmpMSCPCRGetObjectResumeUpload(IN SMPResponse pReponse, IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPChar** pObjectResumeUpload) ;

	/**
	* This function gets transport information of resource(nResourceIndex) and object(nObjectIndex)
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of object index
	* @param	nResourceIndex
	*						[IN] value of resource index
	* @param	pTransport
	*						[OUT] value of the object type
	*					- "HTTP", "RTP"
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectTransportProtocol(IN SMPResponse pResponse, IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPChar** pTransport);

	/**
	* This function gets mime type of resource(nResourceIndex) and object(nObjectIndex)
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nResourceIndex
	*						[IN] resource index value
	* @param	pMimeType
	*						[OUT] mime type of the object
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectMimeType(IN SMPResponse pResponse, IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPChar** pMimeType);

	/**
	* This function gets additional protocol information of resource(nResourceIndex) and object(nObjectIndex)
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nResourceIndex
	*						[IN] resource index value
	* @param	pObjProtoInfo
	*						[OUT] object protocol info
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectAdditionalProtocolInfo(IN SMPResponse pResponse,  IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPChar** pObjProtoInfo);

	/**
	* This function gets bitrate of resource(nResourceIndex) and object(nObjectIndex)
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nResourceIndex
	*						[IN] resource index value
	* @param	pObjBitrate
	*						[OUT] object bit rate
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectBitrate(IN SMPResponse pResponse,  IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPChar** pObjBitrate);

	/**
	* This function gets size of resource(nResourceIndex) and object(nObjectIndex)
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nResourceIndex
	*						[IN] resource index value
	* @param	pObjSize
	*						[OUT] object size
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectSize(IN SMPResponse pResponse,  IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPChar** pObjSize);

	/**
	* This function resolution URI of resource(nResourceIndex) and object(nObjectIndex)
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nResourceIndex
	*						[IN] resource index value
	* @param	pObjResolution
	*						[OUT] object resolution
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectResolution(IN SMPResponse pResponse,  IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPChar** pObjResolution);

	/**
	* This function gets duration
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	nObjectIndex
	*						[IN] value of the number of object
	* @param	nResourceIndex
	*						[IN] resource index value
	* @param	unDuration
	*						[OUT] object duration
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetObjectDuration(IN SMPResponse pResponse, IN SMPUint nObjectIndex, IN SMPUint nResourceIndex, OUT SMPUint* unDuration);

	// GetSearchCapabilities
	/**
	* This function gets search capabilities of device
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pSearchCaps
	*						[OUT] value of the search capabilities
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPReleaseResponseResources()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetSearchCaps(IN SMPResponse pResponse, OUT SMPChar** pSearchCaps);

	// GetSortCapabilities
	/**
	* This function gets sort capabilities of device
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pSortCaps
	*						[OUT] value of the sort capabilities
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPReleaseResponseResources()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetSortCaps(IN SMPResponse pResponse, OUT SMPChar** pSortCaps);

	// GetsystemUpdateID
	/**
	* This function gets system update id of device
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pSystemUpdateID
	*						[OUT] value of the system update id
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPReleaseResponseResources()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetSystemUpdateID(IN SMPResponse pResponse, OUT SMPChar** pSystemUpdateID);

	// CreateObject
	/**
	* This function gets created object id
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pObjectID
	*						[OUT] value of the object ID
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetCreatedObjectID(IN SMPResponse pResponse, OUT SMPChar** pObjectID);

	// ImportResource
	/**
	* This function gets pTransferID
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pTransferID
	*						[OUT] value of the transfer ID
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetTransferID(IN SMPResponse pResponse, OUT SMPChar** pTransferID);

	// GetTransferProgress
	/**
	* This function gets transfer status
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pTransferStatus
	*						[OUT] value of the transfer status
	*	- This value is dependent from sending device.
	*		ex) "IN_PROGRESS", "STOPPED", "ERROR", "COMPLETED"
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetTransferStatus(IN SMPResponse pResponse, OUT SMPChar** pTransferStatus);

	/**
	* This function gets transferred bytes length
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pTransferLength
	*						[OUT] the length in bytes that has been transferred.
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetTransferLength(IN SMPResponse pResponse, OUT SMPChar** pTransferLength);

	/**
	* This function gets total length of transferred file.
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pTransferTotal
	*						[OUT] the total length of the file.
	*		- But the dms can't determine the total length, it will be set to zero.
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPCRGetTransferTotal(IN SMPResponse pResponse, OUT SMPChar** pTransferTotal);




	/************************************************************************************/
	/************************************** Request *************************************/
	/************************************************************************************/

	/**
	* This function allocate Request argument
	*
	* @return	The allocated Request argument
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMPRequest  HSmpMSCPAllocRequestResources();

	/**
	* This function releases the UI response
	*
	* @param	pCPRequest
	*						[IN] response list from stack to UI
	*				 	
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPCRGetActionName()
	*/ 
	SMP_ERROR_CODE  HSmpMSCPReleaseRequestResources (IN SMPRequest pCPRequest);

	/**
	* This function validates the correctness of the arglist for a given nEvent
	*
	* @param	pActionName
	*						[IN] Action Name
	* @param	CPRequest
	*						[IN] response list from stack to UI
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	*/ 
	SMPBool  HSmpMSCPValidateResquest(IN SMPChar *pActionName, IN SMPRequest CPRequest);


	// Setter

		// SetAVTransportURI
	/**
	* This function sets object ID, this function is used only for SetAVTransportURI
	*
	* @param	pRequest
	*						[IN] request list from UI to stack
	* @param	pObjID
	*						[IN] value of the object id
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void PlaybackPlayItem (SMPUint gnMRCPProfileID, SMPChar* pRendererUDN, PLAY_ITEM_INFO* pItem, SMPAny* context)
	{
		SMPRequest CPRequest = NULL;
		SMPChar*	pMetadata = NULL;
		SMPRequest pRequest = NULL;
		SMPAppList* pResource = NULL;

		CPRequest = HSmpMRCPAllocRequestResources();
		pRequest = HSmpMSCPAllocRequestResources();

		HSmpMSCPRQSetObjectID(pRequest, pItem->pObjectId);
		HSmpMSCPRQSetObjectParentID(pRequest, pItem->pObjectParentId);
		HSmpMSCPRQSetObjectTitle(pRequest, pItem->pTitle);
		
		//'0'-> Container, '1'-> Image, '2'->Video, '3'->Music 
		switch(pItem->nObjectType)
		{
		case 0 :
			/// "CONTAINER", "IMAGE", "AUDIO", "VIDEO", "UNKNOWN", "NOTSUPPORTED"
			HSmpMSCPRQSetObjectType(pRequest, _T("CONTAINER"));
			break;
		case 1 :
			HSmpMSCPRQSetObjectType(pRequest, _T("IMAGE"));
			break;
		case 2 :
			HSmpMSCPRQSetObjectType(pRequest, _T("VIDEO"));
			break;
		case 3 :
			HSmpMSCPRQSetObjectType(pRequest, _T("AUDIO"));
			break;
		default :
			HSmpMSCPRQSetObjectType(pRequest, _T("UNKNOWN"));
			break;
		}

		RESOURCE_INFO* pRI = NULL;
		SMPAppList* pTemp = NULL;
		SMPUint nNumberOfRes = 0;

		pTemp = pItem->plstURI;
		pRI = (RESOURCE_INFO*)SMPListGetCurrentItemData(pTemp);

		while (pRI)
		{
			if(!wcscmp(pRI->pURI, pItem->pMatchedURI) )
			{
				nNumberOfRes = 1; //only one resource corresponding to matched uri will be transmitted
				pResource = SMPListCreate();
				if(pRI->pURI)
				{
					HSmpMSCPRQSetObjectURI(pResource, pRI->pURI);
				}
				if(pRI->pTransport)
				{
					HSmpMSCPRQSeTransportProtocol(pResource, pRI->pTransport);
				}
				if(pRI->pMimetype)
				{
					HSmpMSCPRQSetObjectMimeType(pResource, pRI->pMimetype);
				}
				if(pRI->pSize)
				{
					HSmpMSCPRQSetObjectSize(pResource, pRI->pSize);
				}
				if(pRI->pResolution)
				{
					HSmpMSCPRQSetObjectResolution(pResource, pRI->pResolution);
				}
				if(pRI->nDuration > 0)
				{
					HSmpMSCPRQSetObjectDuration(pResource, pRI->nDuration);
				}
				if(pRI->p4thField)
				{
					HSmpMSCPRQSetObjectAdditionalProtocolInfo(pResource, pRI->p4thField);
				}
				HSmpMSCPRQAddObjectResource(pRequest, pResource);
			}
			pRI = NULL;
			pTemp = SMPListGetNextItem(pTemp);
			pRI = (RESOURCE_INFO*)SMPListGetCurrentItemData(pTemp);
		}

		HSmpMSCPRQSetObjectNumberOfResources(pRequest, nNumberOfRes);

		HSmpMSCPRQGetAVTransportURIMetadata(pRequest, &pMetadata);


		HSmpMRCPRQSetActionName (CPRequest, _T("SetAVTransportURI"));
		HSmpMRCPRQSetInstanceID(CPRequest, _T("0"));
		HSmpMRCPRQSetMatchedURI(CPRequest, ( SMPChar* ) pItem->pMatchedURI);
		HSmpMRCPRQSetMetaData(CPRequest, pMetadata);

		SMPMRCPSetAVTransportURI ( gnMRCPProfileID, pRendererUDN, CPRequest, (void *)context);

		HSmpMRCPReleaseRequestResources ( CPRequest );

	}
	* @endcode
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectID(IN SMPRequest pRequest, IN const SMPChar* pObjID);

		// SetAVTransportURI, CreateObject
	/**
	* This function sets parent ID
	*
	* @param	pRequest
	*						[IN] request list from UI to stack
	* @param	pObjParentID
	*						[IN] value of the object parent id
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b> See example for HSmpMSCPRQSetObjectID()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectParentID(IN SMPRequest pRequest, IN const SMPChar* pObjParentID);

		// CreateObject
	/**
	* This function sets object title
	*
	* @param	pRequest
	*						[IN] request list from UI to stack
	* @param	pObjTitle
	*						[IN] value of the object title 
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectTitle(IN SMPRequest pRequest, IN const SMPChar* pObjTitle);

	/**
	* This function sets object cration date
	*
	* @param	pRequest
	*						[IN] request list from UI to stack
	* @param	pObjDate
	*						[IN] value of the object creation date
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>	See example for HSmpMSCPCRGetNumberReturned()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectDate(IN SMPRequest pRequest, IN const SMPChar* pObjDate);

	/**
	* This function sets object artist
	*
	* @param	pRequest
	*						[IN] request list from UI to stack
	* @param	pObjArtist
	*						[IN] value of the artist
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectArtist(IN SMPRequest pRequest, IN const SMPChar* pObjArtist);
	
	/**
	* This function sets object type
	*
	* @param	pRequest
	*						[IN] request list from UI to stack
	* @param	pObjType
	*						[IN] value of the object type
	*				-  "CONTAINER", "IMAGE", "AUDIO", "VIDEO", "UNKNOWN", "NOTSUPPORTED"
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectType(IN SMPRequest pRequest, IN const SMPChar* pObjType);

	/**
	* This function adds object resource information list
	*
	* @param	pRequest
	*						[IN] request list from UI to stack
	* @param	plstResource
	*						[IN] value of the object resource information list
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQAddObjectResource(IN SMPRequest pRequest, IN SMPAppList* plstResource);

	/**
	* This function sets the number of resource
	*
	* @param	pRequest
	*						[IN] request list from UI to stack
	* @param	nNumberOfResource
	*						[IN] value of the number of resource
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectNumberOfResources(IN SMPRequest pRequest, IN SMPUint nNumberOfResource);

		// For Resource of Object of Browse, Search and CreateObject result
	/**
	* This function sets resource's URI
	*
	* @param	pResource
	*						[IN] resource information list, created by SMPListCreate()
	* @param	pObjectURI
	*						[IN] value of the resource's URI
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectURI(IN SMPAppList* pResource, IN const SMPChar* pObjectURI);

	/**
	* This function sets resource's transport protocol
	*
	* @param	pResource
	*						[IN] resource information list, created by SMPListCreate()
	* @param	pTransportProtocol
	*						[IN] value of the resource's transfer protocol
	*				- Ex) "HTTP", "RTP"
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void StartCopyItem(int itemIndex)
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
				HSmpMSCPRQSetObjectSize(pInResource, pRes->pSize);
				HSmpMSCPRQSetObjectResolution(pInResource, pRes->pResolution);
				HSmpMSCPRQSetObjectDuration(pInResource, pRes->nDuration);
				HSmpMSCPRQSetObjectAdditionalProtocolInfo(pInResource, pRes->p4thField);

				HSmpMSCPRQAddObjectResource(pObjectInfo, pInResource);
				nNumOfRes++;
			}

			pIter = SMPListGetNextItem(pIter);
		}
		
		HSmpMSCPRQSetObjectNumberOfResources(pObjectInfo, nNumOfRes);

		if(bAnyContainer == TRUE )
		{
			SMPMSCPStartCopyToLocalDMS(gnMSCPProfileID, (SMPChar *)tempDestinationUdn->GetString(), NULL, pObjectInfo, commID);
			
		}

		copyItemRequestID = commID;
		currentCopyItemIndex = itemIndex;
	}
	* @endcode
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSeTransportProtocol(IN SMPAppList* pResource, IN const SMPChar* pTransportProtocol);

	/**
	* This function sets resource's MIME type
	*
	* @param	pResource
	*						[IN] resource information list, created by SMPListCreate()
	* @param	pMimeType
	*						[IN] value of the resource's MIME type
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectMimeType(IN SMPAppList* pResource, IN const SMPChar* pMimeType);

	/**
	* This function sets resource's 4th field of protocol info
	*
	* @param	pResource
	*						[IN] resource information list, created by SMPListCreate()
	* @param	pAdditionalProtocolInfo
	*						[IN] value of the resource's additional protocolinfo (4th field)
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectAdditionalProtocolInfo(IN SMPAppList* pResource,  IN const SMPChar* pAdditionalProtocolInfo);

	SMP_ERROR_CODE HSmpMSCPRQSetObjectResumeUpload(IN SMPAppList* pResource,  IN const SMPChar* iResumeUpload ) ;

	/**
	* This function sets resource's bit-rate
	*
	* @param	pResource
	*						[IN] resource information list, created by SMPListCreate()
	* @param	ObjectBitrate
	*						[IN] value of the resource's bit-rate
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectBitrate(IN SMPAppList* pResource, IN const SMPChar* ObjectBitrate);

	/**
	* This function sets resource's size
	*
	* @param	pResource
	*						[IN] resource information list, created by SMPListCreate()
	* @param	ObjectSize
	*						[IN] value of the resource's size
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectSize(IN SMPAppList* pResource, IN const SMPChar* ObjectSize);	

	/**
	* This function sets resource's resolution
	*
	* @param	pResource
	*						[IN] resource information list, created by SMPListCreate()
	* @param	ObjectResolution
	*						[IN] value of the resource's resolution
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectResolution(IN SMPAppList* pResource, IN const SMPChar* ObjectResolution);

	/**
	* This function sets resource's duration
	*
	* @param	pResource
	*						[IN] resource information list, created by SMPListCreate()
	* @param	nObjectDuration
	*						[IN] value of the resource's duration
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPRQSeTransportProtocol()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQSetObjectDuration(IN SMPAppList* pResource, IN const SMPUint nObjectDuration);

	// For Object of Browse, Search and CreateObject Result

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectID(IN SMPRequest pRequest, OUT SMPChar** pObjID);

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPRQGetObjectParentID(IN SMPRequest pRequest, OUT SMPChar** pObjParentID);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectTitle(IN SMPRequest pRequest, OUT SMPChar** pObjTitle);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectDate(IN SMPRequest pRequest, OUT SMPChar** pObjDate);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectArtist(IN SMPRequest pRequest, OUT SMPChar** pObjArtist);

	// "CONTAINER", "IMAGE", "AUDIO", "VIDEO", "UNKNOWN", "NOTSUPPORTED"

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPRQGetObjectType(IN SMPRequest pRequest, OUT SMPChar** pObjType);

	// For Resources of Object in Browse, Search and CreateObject result

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPRQGetObjectNumberOfResources(IN SMPRequest pRequest, OUT SMPUint* nNumberOfResource);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectURI(IN SMPRequest pRequest, IN SMPUint nResourceIndex, OUT SMPChar** pObjectURI);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetTransportProtocol(IN SMPRequest pRequest, IN SMPUint nResourceIndex, OUT SMPChar** pTransportProtocol);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectMimeType(IN SMPRequest pRequest, IN SMPUint nResourceIndex, OUT SMPChar** pMimeType);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectAdditionalProtocolInfo(IN SMPRequest pRequest,  IN SMPUint nResourceIndex, OUT SMPChar** pObjProtoInfo);
	
	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectResumeUpload(IN SMPRequest pRequest,  IN SMPUint nResourceIndex, OUT SMPChar** pResumeUpload) ;

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPRQGetObjectBitrate(IN SMPRequest pRequest,  IN SMPUint nResourceIndex, OUT SMPChar** pObjBitrate);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectSize(IN SMPRequest pRequest,  IN SMPUint nResourceIndex, OUT SMPChar** pObjSize);
	
	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPRQGetObjectResolution(IN SMPRequest pRequest,  IN SMPUint nResourceIndex, OUT SMPChar** pObjResolution);

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPRQGetObjectDuration(IN SMPRequest pRequest, IN SMPUint nResourceIndex, OUT SMPUint* nDuration);

	
	// Metadata Generation for SetAVTransportURI
	/**
	* This function generate URI Metadata for SetAVTRansportURI
	*
	* @param	pRequest
	*						[IN] pRequest information list, include all information of the content
	* @param	pMetadata
	*						[OUT] value of generated URI metadata
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example: </b></p>	See example for HSmpMSCPRQSetObjectID()
	*/ 
	SMP_ERROR_CODE HSmpMSCPRQGetAVTransportURIMetadata(IN SMPRequest pRequest, OUT SMPChar** pMetadata);

	/************************************************************************************/
	/******************************SMPInfo Related APIs**********************************/
	/************************************************************************************/

	/**
	* This function allocate Resource argument
	*
	* @return	The allocated Resource argument
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>
	*/ 
	SMPInfo  HSmpMSCPAllocInfoResources();

	/**
	* This function releases the UI response
	*
	* @param	pCPInfo
	*					[IN] response list from stack to UI
	*				 	
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/
	SMP_ERROR_CODE  HSmpMSCPReleaseInfoResources (IN SMPInfo pCPInfo);

	/**
	* This function validates the correctness of the arglist for a given nEvent
	*
	* @param	pActionName
	*						[IN] Action name from SMP stack to UI vice versa
	*						ex) - "DEVICE_ADDED"
	*							- "DEVICE_REMOVED"
	*							- "EVENT_RECEIVED"
	* @param	CPInfo
	*						[IN] response list from stack to UI
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void ProcessServerAddNotification(int nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pParamList)
	{
		SMPChar* dmsName = NULL;
		SMPChar* dmsUdn = NULL;
		SMPChar* dmsType = NULL;

		if(HSmpMSCPValidateInfo(_T("DEVICE_ADDED"), pParamList) == FALSE)
		{
			return;
		}

		HSmpMSCPDIGetDeviceUDN(pParamList, &dmsUdn);

		CString* strDmsUdn = new CString(dmsUdn);
		HSmpMSCPDIGetDeviceName(pParamList, &dmsName);
		HSmpMSCPDIGetDeviceType(pParamList, &dmsType);


		CString* strDmsName = new CString(dmsName);
		AddServer(strDmsName, strDmsUdn);
		SMPMSCPSubscribeDevice(nConnectionID, (SMPChar*)strDmsUdn->GetString());

		SMPResponse pRes = NULL;
		SMPChar*      pUDN 			= NULL;
		SMPChar*      pDeviceName = NULL;
		SMPChar*      pDeviceType = NULL;
		SMPChar*      pDeviceIPAddress = NULL;
		SMPChar*      pDeviceManufacName = NULL;
		SMPChar*      pModelName = NULL;
		SMPChar*      pModelNo = NULL;
		SMPChar*      pSerialNo = NULL;
		SMPChar*	  pDescXML  = NULL;
		SMPChar*	  pPort	  = NULL;

		SMPInt		nNumOfIcons = 0;

		SMPMSCPGetDeviceInfo(nConnectionID, dmsUdn, &pRes);

		if(pRes)
		{
			HSmpMSCPCRGetDeviceType(pRes, &pDeviceType);
			HSmpMSCPCRGetDescriptionXML(pRes, &pDescXML);
			HSmpMSCPCRGetDeviceName(pRes, &pDeviceName);
			HSmpMSCPCRGetDeviceIPAddress(pRes, &pDeviceIPAddress);
			HSmpMSCPCRGetDevicePort(pRes, &pPort);
			HSmpMSCPCRGetDeviceUDN(pRes, &pUDN);
			HSmpMSCPCRGetDeviceManufacturer(pRes, &pDeviceManufacName);
			HSmpMSCPCRGetDeviceModelName(pRes, &pModelName);
			HSmpMSCPCRGetDeviceModelNumber(pRes, &pModelNo);
			HSmpMSCPCRGetDeviceSerialNumber(pRes, &pSerialNo);
			HSmpMSCPCRGetNumOfDeviceIcons(pRes, &nNumOfIcons);

			for( int i = 1; i <= nNumOfIcons; i++ )
			{
				SMPChar* pMimeType = NULL;
				SMPChar* pIconWidth = NULL;
				SMPChar* pIconHeight = NULL;
				SMPChar* pIconDepth = NULL;
				SMPChar* pIconUrl = NULL;


				HSmpMSCPCRGetDeviceIconInfo(	pRes, i,
												&pMimeType, 
												&pIconWidth,
												&pIconHeight,
												&pIconDepth,
												&pIconUrl	);

				printf("%s %s %s %s %s\n", pMimeType, pIconWidth, pIconHeight, pIconDepth, pIconUrl);
			}

			HSmpMSCPReleaseInfoResources(pRes);
		}

		SMPRequest pObjectInfo = NULL;
		SMPAppList* pResource = NULL;;

		pObjectInfo = HSmpMSCPAllocRequestResources();
		HSmpMSCPRQSetObjectTitle(pObjectInfo, _T("Test"));
		HSmpMSCPRQSetObjectArtist(pObjectInfo, _T("tester"));
		HSmpMSCPRQSetObjectType(pObjectInfo, _T("AUDIO"));

		pResource = SMPListCreate();
		HSmpMSCPRQSetObjectURI(pResource, _T("http://11.11.11.11:9090/test"));
		HSmpMSCPRQSetObjectMimeType(pResource, _T("audio/mp3"));
		HSmpMSCPRQSetObjectAdditionalProtocolInfo(pResource, _T("DLNA_OP=01"));
		HSmpMSCPRQSetObjectBitrate(pResource, _T("111"));
		HSmpMSCPRQSetObjectSize(pResource, _T("222"));
		HSmpMSCPRQSetObjectResolution(pResource, _T("333"));

		HSmpMSCPRQAddObjectResource(pObjectInfo, pResource);
		HSmpMSCPRQSetObjectNumberOfResources(pObjectInfo, 1);

	}
	* @endcode
	*/
	SMPBool  HSmpMSCPValidateInfo(IN const SMPChar *pActionName, IN SMPInfo CPInfo);

	/************************************************************************************/
	/*****************************Device Info Related APIs*******************************/
	/************************************************************************************/

	/************************************************************************/
	/* Setter                                                                     */
	/************************************************************************/

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPDISetActionName(SMPInfo pInfo, IN const SMPChar* pActionName);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPDISetDeviceUDN(SMPInfo pInfo, IN const SMPChar* pDeviceUDN);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPDISetDeviceType(SMPInfo pInfo, IN const SMPChar* pDeviceType);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPDISetDeviceName(SMPInfo pInfo, IN const SMPChar* pDeviceName);

	/************************************************************************/
	/* Getter                                                                     */
	/************************************************************************/

	/**
	* This function gets the value of the action name from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	pActionName
	*						[OUT] value of the action name
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/
	SMP_ERROR_CODE HSmpMSCPDIGetActionName( IN SMPInfo pInfo, OUT SMPChar** pActionName);

	/**
	* This function gets the value of the device UDN information from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	pDeviceUDN
	*						[OUT] value of the device UDN information
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/
	SMP_ERROR_CODE HSmpMSCPDIGetDeviceUDN(	IN SMPInfo pInfo, OUT SMPChar** pDeviceUDN);

	/**
	* This function gets the value of the device type information from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	pDeviceType
	*						[OUT] value of the device type information
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/
	SMP_ERROR_CODE HSmpMSCPDIGetDeviceType( IN SMPInfo pInfo, OUT SMPChar** pDeviceType);

	/**
	* This function gets the value of the device name information from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	pDeviceName
	*						[OUT] value of the device name information
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See example for HSmpMSCPValidateInfo()
	*/
	SMP_ERROR_CODE HSmpMSCPDIGetDeviceName( IN SMPInfo pInfo,  OUT SMPChar** pDeviceName);

	/************************************************************************************/
	/*****************************Event Info Related APIs********************************/
	/************************************************************************************/

	/************************************************************************/
	/* Setter                                                                     */
	/************************************************************************/

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE  HSmpMSCPEISetExceptionType (IN SMPInfo pInfo, IN SMPChar *pExceptioinType);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE  HSmpMSCPEISetExceptionValue (IN SMPInfo pInfo, IN SMPChar *pExceptionValue);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPEISetActionName( IN SMPInfo pInfo, IN const SMPChar* pActionName);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPEISetDeviceUDN( IN SMPInfo pInfo, IN const SMPChar* pDeviceUDN);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPEISetServiceType( IN SMPInfo pInfo, IN const SMPChar* pServiceType);

	// DO NOT USE IN APPLICATION SIDE!!! 
	SMP_ERROR_CODE HSmpMSCPEISetNumOfArgument( IN SMPInfo pInfo, IN SMPUint NumOfArgument);

	// DO NOT USE IN APPLICATION SIDE!!!
	SMP_ERROR_CODE HSmpMSCPEISetStateVariable( IN SMPInfo pInfo, IN const SMPChar* pStateVarName, IN const SMPChar* pStateVarVal);

	/************************************************************************/
	/* Getter                                                                     */
	/************************************************************************/

	/**
	* This function gets the value of the action name from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	pActionName
	*						[OUT] value of the action name
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>
	* @code
	void MSCPDeviceStatusNotificationCallback(SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pEvent)
	{
		SMPChar* pUDN = NULL;
		SMPChar* pServiceType = NULL;
		SMPChar* pStateVarName = NULL;
		SMPChar* pStateVarVal = NULL;
		SMPChar* pActionName = NULL;
		SMPUint nNumberOfArgument;

		if(HSmpMSCPValidateInfo(_T("STATUS_NOFITICATION"), pEvent) == FALSE)
		{
			return;
		}

		HSmpMSCPEIGetDeviceUDN(pEvent, &pUDN);
		HSmpMSCPEIGetServiceType(pEvent, &pServiceType);
		HSmpMSCPEIGetActionName(pEvent, &pActionName);

		HSmpMSCPEIGetNumOfArgument(pEvent, &nNumberOfArgument);

		for (unsigned int nCnt = 0; nCnt < nNumberOfArgument; nCnt++)
		{
			HSmpMSCPEIGetStateVariable(pEvent, nCnt, &pStateVarName, &pStateVarVal);
			TRACE(_T("[Event] %s=%s\n"), pStateVarName, pStateVarVal);
		}

		HSmpMSCPReleaseInfoResources ( pEvent );
	}
	* @endcode
	*/
	SMP_ERROR_CODE HSmpMSCPEIGetActionName( IN SMPInfo pInfo, OUT SMPChar** pActionName);

	/**
	* This function gets the value of the exception type information from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	pExceptioinType
	*						[OUT] value of the exception type information
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See Example for HSmpMSCPEIGetActionName()
	*/
	SMP_ERROR_CODE  HSmpMSCPEIGetExceptionType (IN SMPInfo pInfo, OUT SMPChar **pExceptioinType);

	/**
	* This function gets the value of the exception value information from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	pExceptionValue
	*						[OUT] exception value information
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See Example for HSmpMSCPEIGetActionName()
	*/
	SMP_ERROR_CODE  HSmpMSCPEIGetExceptionValue (IN SMPInfo pInfo, OUT SMPChar **pExceptionValue);

	/**
	* This function gets the value of the device UDN information from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	pDeviceUDN
	*						[OUT] value of the device UDN information
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See Example for HSmpMSCPEIGetActionName()
	*/
	SMP_ERROR_CODE HSmpMSCPEIGetDeviceUDN( IN SMPInfo pInfo, OUT SMPChar** pDeviceUDN);

	/**
	* This function gets the value of the device type information from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	pServiceType
	*						[OUT] value of the service type information
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See Example for HSmpMSCPEIGetActionName()
	*/
	SMP_ERROR_CODE HSmpMSCPEIGetServiceType( IN SMPInfo pInfo, OUT SMPChar** pServiceType);

	/**
	* This function gets the number of argument in event
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	NumOfArgument
	*						[OUT] value of the number of argument
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See Example for HSmpMSCPEIGetActionName()
	*/
	SMP_ERROR_CODE HSmpMSCPEIGetNumOfArgument( IN SMPInfo pInfo, OUT SMPUint* NumOfArgument);

	/**
	* This function gets the value of the device type information from the response list
	*
	* @param	pInfo
	*						[IN] response list from stack to UI
	* @param	nIndex
	*						[IN] value of state variable index
	* @param	pStateVarName
	*						[OUT] value of the name of state variable
	* @param	pStateVarVal
	*						[OUT] value of the value of state variable
	*
	* @return	This function returns SMP_ERROR_CODE for use by MSCP Stack
	*
	* @ingroup MSCPHelperFunc
	*
	* <p><b>Example:</b>		See Example for HSmpMSCPEIGetActionName()
	*/
	SMP_ERROR_CODE HSmpMSCPEIGetStateVariable( IN SMPInfo pInfo, IN SMPUint nIndex, OUT SMPChar** pStateVarName, OUT SMPChar** pStateVarVal);


#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif // SMPMSCPHELPER_H

