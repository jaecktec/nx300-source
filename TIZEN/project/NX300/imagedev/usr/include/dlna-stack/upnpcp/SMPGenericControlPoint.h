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
* @file		SMPGenericControlPoint.h
* @brief		This file has implementation of Generic control point.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/


/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SMPGENERICCONTROLPOINT_H
#define SMPGENERICCONTROLPOINT_H

/* Header files included */
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "SMPGenericCommon.h"

/**
  * @defgroup SMPGenericControlPoint Generic Control Point Profile.
  */



/**
  * This function is used to send the action from control point to the particular device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pContext
  *					[IN] Context (from upper layer) to match the response data.
  *
  * @param	pUDN
  *					[IN] Udn value of the device
  *                              Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
  *
  * @param	pzServiceType
  *					[IN] Service type of the device
  *
  * @param	CPRequest
  *					[IN] Control point request data structure.
  *
  * @return	This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see 	SMPInitializeProfile, SMPConnect, SMPDisconnect, SMPTerminateProfile
  *
  * @remark	 Response will be returned with SMPCPDeviceCommandResponseCallback callback function.
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCPConnectionID;
  *
  * 	SMPInt SendActionRequest ( SMPAny* pContext, SMPChar* pUDN, SMPChar* servicetype, SMPChar* actionname, SMPAppList* pArgumentList )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCPConnectionID ) ==  DERR_NO_ERROR )
  *		{
  * 		SMPChar * pSOAPBody = GenerateSOAPBody ( servicetype, actionname, pArgumentList );
  *
  *			if ( pSOAPBody )
  * 		{
  *				SMPInt				nErrorCode = DERR_NO_ERROR;
  *				SMPRequest 		pRequest = NULL;
  *
  *				pRequest = HSMPCPAllocRequestResources( );
  *
  * 			if ( !pRequest )
  *				{
  *					return DERR_OUT_OF_MEMORY;
  * 			}
  *
  *				HSMPCPInsertActionInRequest ( pRequest, actionname );
  *
  *				HSMPCPInsertSOAPMsgInRequest ( pRequest, pSOAPBody );
  *
  * 			nErrorCode = SMPCPRequest ( gnCPConnectionID, pContext, pUDN, servicetype, pRequest );
  *
  * 			HSMPReleaseRequestResource ( pRequest );
  *
  * 			return nErrorCode;
  *			}
  *			return DERR_INVALID_PARAM;
  *
  *		}
  *		return DERR_NO_PROFILE;
  *	}
  *
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPCPRequest (	IN SMPInt 		nConnectionId,
								IN SMPAny* 	pContext,	
								IN const SMPChar*		pUDN,
								IN const SMPChar*		pzServiceType,
								IN SMPRequest	CPRequest );

/**
  * This function is used to send the action from control point to the SMP stack.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pActionName
  *					[IN] Action to be executed.
  *
  * @param	CPRequest
  *					[IN] Control point request data structure.
  *
  * @param 	CPResponse
  *					[OUT] Control point response data structure.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see 	
  *
  * @remark	
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCPConnectionID;
  *
  * SMP_ERROR_CODE SMPMRCPGetCurrentPlayingUri ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, OUT SMPChar** pUriValue )
  * {
  *		SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
  *		SMPResponse CPResponse = NULL;
  *		SMPAppList* pArgList = NULL;	
  *
  *		if(!pUdn)
  *		{
  *			return DERR_INVALID_PARAM;
  *		}
  *
  *		pArgList = SMPListCreate();
  *
  *		SMPChar* strUdn = strudup(pUDN);
  *		SMPChar* strSerType = strdup(_T("AVTransport"));
  *		SMPChar* strVarName = strdup( _T("CurrentTrackURI") );
  *
  *		SMPListAddItem(pArgList, strUdn);
  *		SMPListAddItem(pArgList, strSerType );
  *		SMPListAddItem(pArgList, strVarName );
  *		
  *		nErrorCode = SMPCPSyncRequest ( nConnectionId, _T("StateVariable"), pArgList, CPResponse);
  *	
  *		...
  *	}
  *
  *  @endcode
  *
  */
#if 0 /* WSYOON 091201 */
SMP_ERROR_CODE SMPCPSyncRequest (	IN SMPInt 			nConnectionId,											
												IN SMPChar*		pUDN,	
												IN SMPChar*		pzServiceType,
												IN SMPRequest	CPRequest,
												OUT SMPResponse *CPResponse);
#else
SMP_ERROR_CODE SMPCPSyncRequest(IN SMPInt 		nConnectionId,
								 IN const SMPChar*	pActionName,
								 IN SMPAppList*	CPRequest,
								 OUT SMPResponse *CPResponse);
#endif /* WSYOON 091201 */

/**
  * This function will get the detailed infomation about a device currently available in the network.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  * @param	pUDN
  *					[IN] Udn value of the device
  *                              Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
  * @param	CPResponse
  *					[IN] Control point response data structure - Device Information
  *
  * @return		This function returns error code.\n
  * 				DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
  *					DERR_NO_ERROR			- No errors\n
  *
  * @see		HSMPCPGetUDNFromDetailDeviceInfo, HSMPCPGetDeviceNameFromDetailDeviceInfo, HSMPCPGetDeviceTypeFromDetailDeviceInfo, HSMPCPFreeDeviceInfoResponse
  *
  * @remark
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * SMPInt gnCPConnectionID;        
  * 
  *	SMPInt GetDeviceInfo (SMPChar* pUDN )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCPConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			SMPInt		  nErrorCode 	= DERR_NO_ERROR;
  *			SMPResponse   pReponse 		= NULL;
  *			SMPChar*      pUDN 			= NULL;                        
  *			SMPChar*      pDeviceName = NULL;
  *			SMPChar*      pDeviceType = NULL; 
  *			
  *			nErrorCode = SMPGetDeviceInfo( gnCPConnectionID, pUDN, &pReponse );
  *			HSMPCPGetUDNFromDetailDeviceInfo( pReponse, &pUDN );
  *			HSMPCPGetDeviceNameFromDetailDeviceInfo( pReponse, &pDeviceName );
  *			HSMPCPGetDeviceTypeFromDetailDeviceInfo( pReponse, &pDeviceType );
  *			HSMPCPFreeDeviceInfoResponse ( pReponse );
  * 		return nErrorCode;
  *		}
  *		return DERR_NO_PROFILE;
  *	}
  *
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPGetDeviceInfo ( IN SMPInt nConnectionId, IN SMPChar* pUDN, OUT SMPResponse* CPResponse );


/**
  * This function will return the device description XML for a device currently available in the network.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  * @param	pUDN
  *					[IN] Udn value of the device
  *                              Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
  * @param	CPResponse
  *					[IN] Control point response data structure - Device Information
  *
  * @return		This function returns error code.\n
  * 				DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
  *					DERR_NO_ERROR			- No errors\n
  *
  * @see	HSMPCPGetUDNFromDetailDeviceInfo, HSMPCPGetDeviceNameFromDetailDeviceInfo, HSMPCPGetDeviceTypeFromDetailDeviceInfo,   HSMPCPFreeDeviceInfoResponse
  *
  * @remark
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  * 
  * @code
  *
  * SMPVoid GenericDeviceNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo)
  * {
  *		SMPChar* pszCharDeviceName = NULL;
  *		SMPChar* pszCharUDN = NULL;			
  *		SMPChar* pszCharDeviceType = NULL;	
  *		SMPResponse CPResponse = NULL;
  *
  *		if(pInfo == NULL)
  *		{
  *			SMPPrintf(" Invalid Device notification!!!");
  *			return;
  *		}
  *
  *		HSmpGetDeviceUDN(pInfo, &pszCharUDN);	  
  *
  *		switch(nEvent)
  *		{
  *			case SMP_DEVICE_ADDED:
  *						...
  *						SMPGetDeviceDescriptionXML( nConnectionId, pszCharUDN, &CPResponse );
  *						...	
  *						break;
  *			case SMP_DEVICE_REMOVED:
  *						....
  *						break;
  *			default :
  *						...
  *						return;
  *		}
  *		... 
  * }
  *
  * @endcode
  */
SMP_ERROR_CODE SMPGetDeviceDescriptionXML ( IN SMPInt nConnectionId, IN SMPChar* pUDN, OUT SMPResponse* CPResponse );


/**
  * This function will return the service description XML for a particular service of a device currently available in the network.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  * @param	pUDN
  *					[IN] Udn value of the device
  *                              Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
  * @param	pServiceType
  *					[IN] service type (except version) value of the device
  *                              Ex) urn:schemas-upnp-org:service:ContentDirectory
  * @param	CPResponse
  *					[IN] Control point response data structure - Device Information
  *
  * @return		This function returns error code.\n
  * 				DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
  *					DERR_NO_ERROR			- No errors\n
  *
  * @see		HSMPCPGetUDNFromDetailDeviceInfo, HSMPCPGetDeviceNameFromDetailDeviceInfo, HSMPCPGetDeviceTypeFromDetailDeviceInfo, HSMPCPFreeDeviceInfoResponse
  *
  * @remark
  * 
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  * 
  * @code
  *
  * SMPVoid GenericDeviceNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo)
  * {
  *		SMPChar* pszCharDeviceName = NULL;
  *		SMPChar* pszCharUDN = NULL;			
  *		SMPChar* pszCharDeviceType = NULL;	
  *		SMPResponse CPResponse = NULL;
  *		SMPChar* pServiceType = ("urn:schemas-upnp-org:service:ContentDirectory");	
  *
  *		if(pInfo == NULL)
  *		{
  *			SMPPrintf(" Invalid Device notification!!!");
  *			return;
  *		}
  * 	
  *		HSmpGetDeviceUDN(pInfo, &pszCharUDN);	
  *
  *		switch(nEvent)
  *		{
  *			case SMP_DEVICE_ADDED:
  *						...
  *						SMPGetServiceDescriptionXML( nConnectionId, pszCharUDN, pServiceType, &CPResponse );
  *						...	
  *						break;
  *			case SMP_DEVICE_REMOVED:
  *						....
  *						break;
  *			default :
  *						...
  *						return;
  *		}
  *		... 
  * }
  *
  * @endcode
  */
SMP_ERROR_CODE SMPGetServiceDescriptionXML ( IN SMPInt nConnectionId, IN SMPChar* pUDN, IN SMPChar* pServiceType, OUT SMPResponse* CPResponse );


/**
  * This function will get the list of all devices of the same devicetype available in the network.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	CPResponse
  *					[IN] Control point response data structure - Device Information List
  *
  * @return		This function returns error code.\n
  *						DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
  *						DERR_NO_ERROR			- No errors\n
  *
  * @see	HSMPCPGetNoOfDeviceFromResponse, HSMPCPGetDeviceInfoFromResponse, HSMPCPFreeDeviceListResponse
  *
  * @remark  
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt	gnCPConnectionID;
  *
  * SMPInt GetDeviceList ( SMPUint actionID )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCPConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			SMPInt				nErrorCode = DERR_NO_ERROR;
  *         SMPInt                         nNoOfDevice = 0;              
  *        	SMPInt                         nCount = 0;                        
  * 		SMPResponse            pReponse = NULL;                        
  * 		SMPChar*                        pUDN = NULL;                        
  * 		SMPChar*                        pDeviceName = NULL;                       
  * 		SMPChar*                        pDeviceType = NULL;
  *
  *			nErrorCode = SMPGetDeviceList( gnCPConnectionID, &pReponse );
  *			HSMPCPGetNoOfDeviceFromResponse ( pReponse, &nNoOfDevice );
  *			for( nCount = 0; nCount < nNoOfDevice; nCount++ )
  *			{
  *				HSMPCPGetDeviceInfoFromResponse( pReponse, nCount, &pDeviceName, &pDeviceType, &pUDN  );
  * 		}
  *
  *			HSMPCPFreeDeviceListResponse ( pReponse );
  *
  * 		return nErrorCode;
  *		}
  *		return DERR_NO_PROFILE;
  *	}
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPGetDeviceList ( IN SMPInt nConnectionId, OUT SMPResponse *CPResponse );


/**
* This function will get the Icon information list for a specific device which is available in the network.
*
* @param	nConnectionId
*					[IN] Connection Id returned by SMPConnect.
*
* @param	CPResponse
*					[IN] Control point response data structure.
*
* @return		This function returns error code.\n
*					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
*					DERR_NO_ERROR			- No errors\n
*
* @see		HSmpCPGetNoOfDeviceIconFromResponse, HSmpCPGetDeviceIconInfoFromResponse, HSmpCPFreeDeviceIconListResponse
*
* @remark
*
* @ingroup SMPGenericControlPoint
*
* <p><b>Example: </b></p>
*
* @code
*
*  @endcode
*
* <p><b>Example: </b></p>
*
* @code
*
* SMPInt	gnCPConnectionID;
*
* SMPInt GetOwnDeviceIconInfo ( )
* {
* 	SMPResponse CPResponse = NULL;
*	SMPInt pnNoOfIcons = 0;
*
*	SMPGetDeviceIconList( gnCPConnectionID, &CPResponse);
*
*	if ( CPResponse )
*	{
* 		HSmpCPGetNoOfDeviceIconFromResponse(CPResponse, pnNoOfIcons);
*		for ( int i = 0; i < pnNoOfIcons; i++ )
*		{
*			SMPChar*	pMimeType;
*			SMPChar*	pIconWidth;
*			SMPChar**	pIconHeight;
*			SMPChar**	pIconDepth;
*			SMPChar**	pIconUrl;
*			HSmpCPGetDeviceIconInfoFromResponse( CPResponse, i+1, pMimeType, pIconWidth, pIconHeight, pIconDepth, pIconUrl)
*			
*			...
*		}
*		
*		...
*		HSmpCPFreeDeviceIconListResponse( CPResponse );
*	}
*   ...
* }
*
*  @endcode
*
*/
SMP_ERROR_CODE SMPGetDeviceIconList ( IN SMPInt nConnectionId, OUT SMPResponse *CPResponse );


/**
  * This function is used to rescan the network for devices of the same devicetype.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @see 		SMPCheckConnectStatus
  *
  * @remark
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt gnCPConnectionID;
  *
  *	SMPInt SendReScan ( SMPVoid )
  *	{
  *		SMP_ERROR_CODE			Error = DERR_NO_ERROR;
  *
  *		if ( ( Error = SMPCheckConnectStatus ( gnCPConnectionID ) ) ==  DERR_NO_ERROR )
  *		{
  *			SMPRescanNetwork ( gnCPConnectionID );
  *		}
  *	}
  *
  * @endcode
  *
  */
SMPVoid SMPRescanNetwork ( SMPUint  nConnectionId );

/**
  * This function is used to Scan the network for devices of the same devicetype.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @see 		SMPCheckConnectStatus
  *
  * @remark
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt gnCPConnectionID;
  *
  *	SMPInt SendMSearch ( SMPVoid )
  *	{
  *		SMP_ERROR_CODE			Error = DERR_NO_ERROR;
  *
  *		if ( ( Error = SMPCheckConnectStatus ( gnCPConnectionID ) ) ==  DERR_NO_ERROR )
  *		{
  *			SMPScanNetwork ( gnCPConnectionID );
  *		}
  *	}
  *
  * @endcode
  *
  */

SMPVoid SMPScanNetwork ( IN SMPUint  nConnectionId, IN SMPUint nMX );


/**
  * This function will send the MSearch request for a particular device to check if it is still
  * available on the network. 
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  * @param	pUDN
  *					[IN] UDN of the device.
  *
  * @see 
  *
  * @remark
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPChar* gSelectedUDN ; //hold the value of selected UDN
  * 
  * SMPVoid GenericCommandResponseCallback( SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPResponse CPResponse)
  * {
  *		SMPChar* pActionName = NULL;
  *		SMPChar* pActionId = NULL;
  *		SMPString* pszActionName = NULL;
  *		SMPResponse plstAppCmdResponse = NULL;
  *
  *		if(CPResponse == NULL)
  *		{
  *			SMPPrintf(" Invalid Response!!!");
  *			return;
  *		}	
  *
  *		if ( nErr = DERR_ACTION_TIMEOUT )
  *		{
  *			SMPCheckDevicePresence(nConnectionId, gSelectedUDN;)
  *			return;
  * 	}	
  *		...
  *		HSmpCPFreeResponseData (CPResponse); 
  *
  * }
  * @endcode
  *
  */
SMPVoid SMPCheckDevicePresence ( IN SMPUint nConnectionId, IN SMPChar* pUDN);

	
/**
  * This function used to subscribe to all the events generated by a given device UDN.
  *
  * @param 	nConnectionId:
  *				[IN] Connection Id returned by SMPConnect.
  * @param		pUDN:
  *				[IN] UDN value of the external device.
  *
  * @return 	SMP_ERROR_CODE - Error Code.\n
  *					1. DERR_NO_ERROR - No Error.\n
  *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
  * @see SMPUnSubscribeDevice
  *
  * @remark	None
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  * 
  * @code
  *
  * SMPVoid GenericDeviceNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo)
  * {
  *		SMPChar* pszCharDeviceName = NULL;
  *		SMPChar* pszCharUDN = NULL;			
  *		SMPChar* pszCharDeviceType = NULL;	
  *		SMPResponse CPResponse = NULL;
  *
  *		if(pInfo == NULL)
  *		{
  *			SMPPrintf(" Invalid Device notification!!!");
  *			return;
  *		}
  *
  *		HSmpGetDeviceUDN(pInfo, &pszCharUDN);	  
  *
  *		switch(nEvent)
  *		{
  *			case SMP_DEVICE_ADDED:
  *						...
  *						SMPSubscribeDevice( nConnectionId, pszCharUDN );
  *						...	
  *						break;
  *			case SMP_DEVICE_REMOVED:
  *						....
  *						break;
  *			default :
  *						...
  *						return;
  *		}
  *		... 
  * }
  *
  * @endcode
  */
SMP_ERROR_CODE SMPSubscribeDevice ( IN SMPUint nConnectionId, IN SMPChar* pUDN );

 /**
   * This function used to subscribe to the events for a particular service of the given device UDN.
   *
   * @param 	nConnectionId:
   *				[IN] Connection Id returned by SMPConnect.
   * @param		pUDN:
   *				[IN] UDN value of the external device.
   * @param		pServiceID:
   *				[IN] ID of the particular service.
   *
   * @return 	SMP_ERROR_CODE - Error Code.\n
   *					1. DERR_NO_ERROR - No Error.\n
   *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
  * @see SMPUnSubscribeService
  *
  * @remark	None
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  * 
  * @code
  *
  * SMPVoid GenericDeviceNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo)
  * {
  *		SMPChar* pszCharDeviceName = NULL;
  *		SMPChar* pszCharUDN = NULL;			
  *		SMPChar* pszCharDeviceType = NULL;	
  *		SMPResponse CPResponse = NULL;
  *  	SMPChar* pServiceID = ("ContentDirectory:1");
  *
  *		if(pInfo == NULL)
  *		{
  *			SMPPrintf(" Invalid Device notification!!!");
  *			return;
  *		}
  *
  *		HSmpGetDeviceUDN(pInfo, &pszCharUDN);	  
  *
  *		switch(nEvent)
  *		{
  *			case SMP_DEVICE_ADDED:
  *						...
  *						SMPSubscribeService( nConnectionId, pszCharUDN, pServiceID );
  *						...	
  *						break;
  *			case SMP_DEVICE_REMOVED:
  *						....
  *						break;
  *			default :
  *						...
  *						return;
  *		}
  *		... 
  * }
  *
  * @endcode  
  */
SMP_ERROR_CODE SMPSubscribeService ( IN SMPUint nConnectionId, IN SMPChar* pUDN, IN SMPChar* pServiceID );


/**
  * This function used to unsubscribe to all the events generated by a given device UDN.
  *
  * @param 	nConnectionId:
  *				[IN] Connection Id returned by SMPConnect.
  * @param		pUDN:
  *				[IN] UDN value of the external device.
  *
  * @return 	SMP_ERROR_CODE - Error Code.\n
  *					1. DERR_NO_ERROR - No Error.\n
  *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
  * @see SMPSubscribeDevice
  *
  * @remark	None
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  * 
  * @code
  *
  * SMPVoid StopCP ( nConnectionId )
  * {
  *		SMPInt noOfDevices;
  *		... 
  *		HSmpCPGetNoOfDeviceFromResponse ( CPResponse, noOfDevices)
  *
  *		for ( int i = 0; i < noOfDevices; i++ )
  *		{
  *			...
  *			HSmpCPGetDeviceInfoFromResponse( CPResponse, i+1, pDeviceName, pDeviceType, pUDN );
  *			...
  *			SMPUnSubscribeDevice( nConnectionId, pUDN);
  *			...
  * 	}
  *		...
  * }
  *
  * @endcode  
  */
SMP_ERROR_CODE SMPUnSubscribeDevice ( IN SMPUint nConnectionId, IN SMPChar* pUDN );


/**
  * This function used to unsubscribe to the events for a particular service of the given device UDN.
  *
  * @param 	nConnectionId:
  *				[IN] Connection Id returned by SMPConnect.
  * @param		pUDN:
  *				[IN] UDN value of the external device.
  * @param		pServiceID:
  *				[IN] ID of the particular service.
  *
  * @return 	SMP_ERROR_CODE - Error Code.\n
  *					1. DERR_NO_ERROR - No Error.\n
  *					2. DERR_INVALID_PARAM - Invalid input parameter.\n
  * @see SMPSubscribeService
  *
  * @remark	None
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  * 
  * @code
  *
  * SMPVoid StopCP ( nConnectionId )
  * {
  *		SMPInt noOfDevices;
  *		... 
  *		HSmpCPGetNoOfDeviceFromResponse ( CPResponse, noOfDevices)
  *
  *		for ( int i = 0; i < noOfDevices; i++ )
  *		{
  *			SMPChar* pServiceID = _T("ContentDirectory:1");
  *			...
  *			HSmpCPGetDeviceInfoFromResponse( CPResponse, i+1, pDeviceName, pDeviceType, pUDN );
  *			...
  *			SMPUnSubscribeService( nConnectionId, pUDN, pServiceID);
  *			...
  * 	}
  *		...
  * }
  *
  * @endcode 
  */
SMP_ERROR_CODE SMPUnSubscribeService ( IN SMPUint nConnectionId, IN SMPChar* pUDN, IN SMPChar* pServiceID );


/**
  * This function will get the value of a description field item for the device description of a particular device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  * @param	pUDN
  *					[IN] UDN value of the external device.
  * @param	pTagName
  *					[IN] Description tag name.
  * @param	pTagValue
  *					[OUT] Description tag value.
  * @see
  *
  * @remark
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  * 
  * @code
  *
  * SMPVoid GenericDeviceNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo)
  * {
  *		SMPChar* pszCharDeviceName = NULL;
  *		SMPChar* pszCharUDN = NULL;			
  *		SMPChar* pszCharDeviceType = NULL;
  *		SMPChar* pTagValue = NULL;
  *		SMPResponse CPResponse = NULL;
  *
  *		if(pInfo == NULL)
  *		{
  *			SMPPrintf(" Invalid Device notification!!!");
  *			return;
  *		}
  *
  *		HSmpGetDeviceUDN(pInfo, &pszCharUDN);	  
  *
  *		switch(nEvent)
  *		{
  *			case SMP_DEVICE_ADDED:
  *						...
  *						SMPCPGetDescriptionFieldMA( nConnectionId, pszCharUDN, _T("DeviceLifeTime"), &pTagValue);
  *						...	
  *						break;
  *			case SMP_DEVICE_REMOVED:
  *						....
  *						break;
  *			default :
  *						...
  *						return;
  *		}
  *		... 
  * }
  *
  * @endcode
  */
SMP_ERROR_CODE SMPCPGetDescriptionFieldMA( IN SMPUint nConnectionId, IN SMPChar* pUDN, IN SMPChar* pTagName, OUT SMPChar** pTagValue) ;


/**
  * This function will send Cancel Action for recently sent action.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  * @param	pContext
  *					[IN] Context ID of action that has to be canceled.
  *
  * @see
  *
  * @remark
  *
  * @ingroup SMPGenericControlPoint
  *
  * <p><b>Example: </b></p>
  *
  * @code
  * 
  * SMP_ERROR_CODE APPBrowseAction ( IN SMPUint nConnectionId, IN SMPUint nContainerID )
  * {
  *    SMPInt pContext;
  *    ...
  *    ...
  *    if ( DeviceDisplayNotSet ) 
  *    {
  *      SMPCPCancelAction ( nConnectionId, &pContext );
  *      return DERR_UNKNOWN; 
  *    }
  *    ...
  * }
  *
  * @endcode
  */
SMP_ERROR_CODE SMPCPCancelAction( IN SMPUint nConnectionId, IN SMPAny* pContext);


/**
* This function will set the UserAgent value which is included in the header of a UPnP Action packet.
*
* @param	nConnectionId
*					[IN] Connection Id returned by SMPConnect.
* @param	pUserAgent
*					[IN] Value of the UserAgent.
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPoint
*
* <p><b>Example: </b></p>
*
* @code
*
* SMP_ERROR_CODE APPSetUserAgent ( IN SMPUint nConnectionId )
* {
*	 return SMPCPSetUserAgent ( nConnectionId, (SMPChar *)_T("SAMSUNG.SMP.MOBILE") );
* }
*
* @endcode
*/
SMP_ERROR_CODE SMPCPSetUserAgent( IN SMPUint nConnectionId, IN const SMPChar* pUserAgent);

#endif // SMPGENERICCONTROLPOINT_H

