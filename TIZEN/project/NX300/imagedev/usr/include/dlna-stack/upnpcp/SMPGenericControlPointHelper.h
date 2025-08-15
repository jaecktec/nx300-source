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
* @file		SMPGenericControlPointHelper.h
* @brief		This file has defines, class and function prototype of UI helper functions for Generic Profile.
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

#ifndef _SMPGENERICCONTROLPOINTHELPER_H
#define _SMPGENERICCONTROLPOINTHELPER_H

/* Header files included */
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "SMPGenericCommon.h"

/**
  * @defgroup SMPGenericControlPointHelper Helper functions for a Generic Control Point
  */


/**
  * This function is used to create resource of SMPRequest.
  *
  * @return		SMPRequest
  *
  * @see
  *
  * @remark
  *
  * @ingroup SMPGenericControlPointHelper
  * 
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * SMPInt gnCPConnectionID;
  *
  * SMPInt SendActionRequest ( SMPAny* pContext, SMPChar* pUDN, SMPChar* servicetype, SMPChar* actionname, SMPAppList* pArgumentList )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCPConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *	 		SMPChar * pSOAPBody = GenerateSOAPBody ( servicetype, actionname, pArgumentList );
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
  * 			HSMPCPInsertActionInRequest ( pRequest, actionname );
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
  */
SMPRequest  HSmpCPAllocRequestResources ( SMPVoid );


/**
  * This function is used to insert the action name into the SMPRequest list for the action request.
  *
  * @param	pRequest
  *					[IN] Resource Allocated SMPRequest.
  *
  * @param	pActionName
  *					[IN] Action name.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n 
  *
  * @see		HSmpCPAllocRequestResources, HSmpCPInsertSOAPMsgInRequest
  *
  * @remark This function will be called after call the HSmpCPAllocRequestResources function.
  *
  * @ingroup SMPGenericControlPointHelper
  *
  * <p><b>Example: </b></p> See Example for HSmpCPAllocRequestResources
  * 
  */
SMP_ERROR_CODE HSmpCPInsertActionInRequest ( IN SMPRequest pRequest, IN SMPChar* pActionName );


/**
  * This function is used to insert the SOAP Message for the action request into the SMPRequest list for the action request.
  *
  * @param	pRequest
  *					[IN] Resource Allocated SMPRequest.
  *
  * @param	pSOAPMsg
  *					[IN] SOAP Message to be sent.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see		HSmpCPAllocRequestResources, HSmpCPInsertActionInRequest
  *
  * @remark This function will be called after call the HSmpCPAllocRequestResources and HSmpCPInsertActionInRequest functions.
  *
  * @ingroup SMPGenericControlPointHelper
  *
  * <p><b>Example: </b></p> See Example for HSmpCPAllocRequestResources
  *
  */
SMP_ERROR_CODE HSmpCPInsertSOAPMsgInRequest ( IN SMPRequest pRequest, IN SMPChar* pSOAPMsg );


/**
* This function is used to get the context id from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pContext
*					[OUT] Context ID of the response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetActionNameFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
* SMPVoid GenericCommandResponseCallback( SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPResponse CPResponse)
* {
*	SMPChar* pActionName = NULL;
*	SMPChar* pActionId = NULL;
*	SMPString* pszActionName = NULL;
*	SMPResponse plstAppCmdResponse = NULL;
*
*	if(CPResponse == NULL)
*	{
*		SMPPrintf(" Invalid Response!!!");
*		return;
*	}	
*
*	HSmpCPGetActionNameFromResponse ( CPResponse, &pActionName );
*	if(pActionName == NULL)
*	{
*		SMPPrintf(_T(" Action name is NULL!!! "));
*		return;
*	}
*	
*	HSmpCPGetContextFromResponse ( CPResponse, (void**)&pActionId );
*   
*	HSmpCPGetNoOfArgFromResponse ( CPResponse, &nNoOfArg );
*
*	for ( nCount = 0; nCount < nNoOfArg; nCount++ )
*	{
*		HSmpCPGetArgDetailsFromResponse ( CPResponse, nCount, &pArgName, &pArgValue );
*	}
*
*   ...
*	HSmpCPFreeResponseData (CPResponse); 
*
* }
*
* @endcode
*/
SMP_ERROR_CODE HSmpCPGetContextFromResponse ( IN SMPResponse pResponse, OUT SMPAny** pContext );

/**
* This function is used to get the action id from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pnActionId
*					[OUT] Action ID of the response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetActionNameFromResponse
*
* @remark
*
* @ingroup SMPUIGenericHelper
*
*/

SMP_ERROR_CODE HSmpCPGetContextFromResponse ( IN SMPResponse pResponse, OUT SMPAny** pContext );

/**
* This function is used to get the action name from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pActionName
*					[OUT] Action Name of the response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetContextFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetContextFromResponse
*
*/
SMP_ERROR_CODE HSmpCPGetActionNameFromResponse ( IN SMPResponse pResponse, OUT SMPChar** pActionName );


/**
* This function is used to get the action name from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pErrorCode
*					[OUT] error code of the response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetErrorDescFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
* SMPVoid GenericCommandResponseCallback( SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPResponse CPResponse)
* {
*	SMPChar* pActionName = NULL;
*	SMPChar* pActionId = NULL;
*	SMPString* pszActionName = NULL;
*	SMPResponse plstAppCmdResponse = NULL;
*
*	if(CPResponse == NULL)
*	{
*		SMPPrintf(" Invalid Response!!!");
*		return;
*	}	
*
*	if ( nErr != DERR_NO_ERROR )
*   {
*		SMPChar* pErrorCode = NULL;
*		SMPChar* pErrorDesc = NULL;
*		
*   	HSmpCPGetErrorCodeFromResponse( CPResponse, &pErrorCode);
*		HSmpCPGetErrorDescFromResponse( CPResponse, &pErrorDesc);   
*   	...
*       HSmpCPFreeErrorResponseData ( CPResponse );
*	}
*	
*   ...
*	HSmpCPFreeResponseData (CPResponse); 
*
* }
*
* @endcode
*/
SMP_ERROR_CODE HSmpCPGetErrorCodeFromResponse ( IN SMPResponse pResponse, OUT SMPChar** pErrorCode );

/**
* This function is used to get the action name from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pErrorDesc
*					[OUT] error description of the response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPFreeErrorResponseData
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetErrorCodeFromResponse
*
*/
SMP_ERROR_CODE HSmpCPGetErrorDescFromResponse ( IN SMPResponse pResponse, OUT SMPChar** pErrorDesc );


/**
* This function is used to get number of arguments from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pnNoOfArguments
*					[OUT] Number of arguments from Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetArgDetailsFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetContextFromResponse
*
*/
SMP_ERROR_CODE HSmpCPGetNoOfArgFromResponse ( IN SMPResponse pResponse, OUT SMPInt* pnNoOfArguments );

/**
* This function is used to get argument name and value from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	nArgumentIndex
*					[IN] Argument position in the Response.
*
* @param	pArgumentName
*					[OUT] Argument name from Response.
*
* @param	pArgumentVal
*					[OUT] Argument value from Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetNoOfArgFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetContextFromResponse
*
*/
SMP_ERROR_CODE HSmpCPGetArgDetailsFromResponse ( IN SMPResponse	pResponse, IN SMPInt nArgumentIndex, OUT SMPChar** pArgumentName, OUT SMPChar** pArgumentVal );


/**
* This function is used to free the SMPResponse memory.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetActionNameFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetContextFromResponse
*
*/
SMP_ERROR_CODE HSmpCPFreeResponseData (	IN SMPResponse pResponse );

/**
* This function is used to free the Error Response recieved for an action.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetErrorDescFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetErrorCodeFromResponse
*
*/
SMP_ERROR_CODE HSmpCPFreeErrorResponseData ( IN SMPResponse pResponse );

/**
* This function is used to free the Response recieved in the form of a state variable value.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetActionNameFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
* SMPInt		gnCPConnectionID;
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
*
*		HSmpCPFreeStateVarResponseData( CPResponse );
* }
*
* @endcode
*/
SMP_ERROR_CODE HSmpCPFreeStateVarResponseData (	IN SMPResponse pResponse );

/**
* This function is used to free the Response recieved in the form of a service list.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetActionNameFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetNoOfDeviceServicesInfo
*
*/
SMP_ERROR_CODE HSmpCPFreeServiceListResponse ( IN SMPResponse pResponse );

/**
* This function is used to free the exception response list.
*
* @param	pResponse
*					[IN] exception response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		MRCPGenericExceptionCallback
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for MRCPGenericExceptionCallback.
*
*/
SMP_ERROR_CODE HSmpCPFreeExceptionResponseData (IN SMPExceptionInfo pResponse );


/**
* This function is used to get UDN value from the SMPInfo.
*
* @param	pEvent
*					[IN] Event received from the stack.
*
* @param	pUDN
*					[OUT] UDN value of the Event.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetServiceTypeFromEvent
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
* SMPVoid GenericStatusNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo)
* {
*
*	if ( nEvent == SMP_EVENT_NOTIFICATION )
*	{
*		SMPChar* pServiceType = NULL;
*		SMPChar* pUDN = NULL;
*		SMPInt nNumberOfArg = 0;
*		SMPChar* pStateVarName = NULL;
*		SMPChar* pStateVarValue = NULL;

*		HSmpCPGetUDNFromEvent(pInfo, &pUDN);
*		HSmpCPGetServiceTypeFromEvent(pInfo, &pServiceType);
*		HSmpCPGetNoOfStateVarFromEvent(pInfo, &nNumberOfArg);
*
*		for(int nCnt = 0; nCnt < nNumberOfArg; nCnt++)
*		{
*			SMPChar* pArgName = NULL;
*			SMPChar* pArgValue = NULL;
*
*			HSmpCPGetStateVarFromEvent(pInfo, nCnt, &pArgName, &pArgValue);
*			...
*		}
*		...
*		HSmpCPFreeEventData(pInfo);
*	}
* } 
*
* @endcode
*/
SMP_ERROR_CODE HSmpCPGetUDNFromEvent ( IN SMPInfo pEvent, OUT SMPChar** pUDN );

/**
* This function is used to get Service Type from the SMPInfo.
*
* @param	pEvent
*					[IN] Event received from the stack.
*
* @param	pServiceType
*					[OUT] Service type of the Event.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetNoOfStateVarFromEvent
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromEvent
*
*/
SMP_ERROR_CODE HSmpCPGetServiceTypeFromEvent ( IN SMPInfo pEvent, OUT SMPChar** pServiceType );

/**
* This function is used to get number of state variables from the SMPInfo.
*
* @param	pEvent
*					[IN] Event received from the stack.
*
* @param	pnNoOfArguments
*					[OUT] Number of state variables from Event.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetStateVarFromEvent
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromEvent
*
*/
SMP_ERROR_CODE HSmpCPGetNoOfStateVarFromEvent ( IN SMPInfo pEvent, OUT SMPInt* pnNoOfArguments );

/**
* This function is used to get State variable name and value from the SMPInfo.
*
* @param	pEvent
*					[IN] Event received from the stack.
*
* @param	nStateVarIndex
*					[IN] State variable position in the Event.
*
* @param	pStateVarName
*					[OUT] State variable name from Event.
*
* @param	pStateVarVal
*					[OUT] State variable value from Event.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetNoOfStateVarFromEvent
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromEvent
*
*/
SMP_ERROR_CODE HSmpCPGetStateVarFromEvent (	IN SMPInfo pEvent, IN SMPInt nStateVarIndex, OUT SMPChar** pStateVarName, OUT SMPChar** pStateVarVal );

/**
* This function is used to free the SMPInfo memory that has device infomation for notification.
*
* @param	pDeviceInfo
*					[IN] Device information received as part of callback.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
* SMPVoid GenericDeviceNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo)
* {
*	SMP_ERROR_CODE eRes = DERR_UNKNOWN;	
*	SMPInfo pUIDeviceInfo = NULL;
*
*	SMPString* pszActionName = NULL;
*
*	SMPChar* pszCharDeviceName = NULL;
*	SMPChar* pszCharUDN = NULL;			
*	SMPChar* pszCharDeviceType = NULL;	
*
*	if(pInfo == NULL)
*	{
*		SMPPrintf(" Invalid Device notification!!!");
*		return;
*	}	
*
*	eRes = HSmpValidateUIResponse(nEvent, pInfo);
*	if(eRes != DERR_NO_ERROR)
*	{
*		SMPPrintf("Invalid Device information!!!");
*		HSmpCPFreeDeviceNotification(pInfo);
*		return;
*	}
*	
*	... 
*
* }
*
* @endcode
*	
*/
SMP_ERROR_CODE HSmpCPFreeDeviceNotification ( IN SMPInfo pDeviceInfo );

/**
* This function is used to free the SMPInfo memory.
*
* @param	pEvent
*					[IN] Event received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPGetServiceTypeFromEvent
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromEvent
*
*/
SMP_ERROR_CODE HSmpCPFreeEventData ( IN SMPInfo pEvent );

/**
* This function is used to get number of Device from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pnNoOfDevice
*					[OUT] Number of device from Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetDeviceInfoFromResponse
*
*/
SMP_ERROR_CODE HSmpCPGetNoOfDeviceFromResponse ( IN SMPResponse pResponse, OUT SMPInt* pnNoOfDevice );


/**
* This function is used to get UDN, Device Type, and Device name from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	nDeviceIndex
*					[IN] Device Info position in the Response.
*
* @param	pDeviceName
*					[OUT] Device name from Response.
*
* @param	pDeviceType
*					[OUT] Device Type from Response.
*
* @param	pUDN
*					[OUT] UDN value from Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		SMPGetDeviceList, HSMPCPGetNoOfDeviceFromResponse
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
*	SMPInt		gnCPConnectionID;
*
* 	SMPInt GetDeviceList ( SMPUint actionID )
*	{
*		if ( SMPCheckConnectStatus ( gnCPConnectionID ) ==  DERR_NO_ERROR )
*		{
*			SMPInt	nErrorCode = DERR_NO_ERROR;
*           SMPInt  nNoOfDevice = 0;              
*        	SMPInt  nCount = 0;                        
* 			SMPResponse pReponse = NULL;                        
* 			SMPChar*    pUDN = NULL;                        
* 			SMPChar*    pDeviceName = NULL;                       
* 			SMPChar*    pDeviceType = NULL;
*
*			nErrorCode = SMPGetDeviceList( gnCPConnectionID, &pReponse );
*			HSMPCPGetNoOfDeviceFromResponse ( pReponse, &nNoOfDevice );
*			for( nCount = 0; nCount < nNoOfDevice; nCount++ )
*			{
*				HSMPCPGetDeviceInfoFromResponse( pReponse, nCount, &pDeviceName, &pDeviceType, &pUDN  );
*              Dosomething();
* 			}
*
*			HSMPCPFreeDeviceListResponse ( pReponse );
*
* 			return nErrorCode;
*		}
*		return DERR_NO_PROFILE;
*	}
*  @endcode
*/
SMP_ERROR_CODE HSmpCPGetDeviceInfoFromResponse (	IN SMPResponse	pResponse,
												IN SMPInt			nDeviceIndex,
												OUT SMPChar**	pDeviceName,
												OUT SMPChar**	pDeviceType,
												OUT SMPChar**	pUDN);  


/**
* This function is used to free the device list response memory.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetDeviceInfoFromResponse
*
*/
SMP_ERROR_CODE HSmpCPFreeDeviceListResponse ( IN SMPResponse pResponse );


/**
* This function is used to get number of icons from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pnNoOfIcons
*					[OUT] Number of icons from Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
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
SMP_ERROR_CODE HSmpCPGetNoOfDeviceIconFromResponse ( IN SMPResponse pResponse, OUT SMPInt* pnNoOfIcons );


/**
* This function is used to get the icon information from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	nIconIndex
*					[IN] Icon Info position in the Response.
*
* @param	pMimeType
*					[OUT] Mime-type of the image.
*
* @param	pIconWidth
*					[OUT] horizontal pixels.
*
* @param	pIconHeight
*					[OUT] vertical pixels.

* @param	pIconDepth
*					[OUT] color depth.

* @param	pIconUrl
*					[OUT] URL to icon.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetNoOfDeviceIconFromResponse
*
*/
SMP_ERROR_CODE HSmpCPGetDeviceIconInfoFromResponse (	IN SMPResponse	pResponse,
													IN SMPInt		nIconIndex,
													OUT SMPChar**	pMimeType,
													OUT SMPChar**	pIconWidth,
													OUT SMPChar**	pIconHeight,
													OUT SMPChar**	pIconDepth,
													OUT SMPChar**	pIconUrl
													);

/**
* This function is used to free the SMPResponse memory.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetNoOfDeviceIconFromResponse
*
*/
SMP_ERROR_CODE HSmpCPFreeDeviceIconListResponse ( IN SMPResponse pResponse );


/**
* This function is used to get UDN from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pUDN
*					[OUT] UDN value of the Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
* SMP_ERROR_CODE GetDeviceInfo ( IN SMPInt nConnectionId, IN SMPChar *pUDN, OUT SMPResponse *pResponse)
* {
*	SMPResponse pGCPResponse = NULL;
*	SMPInt		  nErrorCode 	= DERR_NO_ERROR;
*	SMPResponse   pReponse 		= NULL;
*	SMPChar*      ppUDN 			= NULL;
*	SMPChar*      pDeviceName = NULL;
*	SMPChar*      pDeviceType = NULL;
*	SMPChar*      pDeviceIPAddress = NULL;
*	SMPChar*	  nPort = -1;
*	SMPChar*      pDeviceManufacName = NULL;
*	SMPChar*      pModelName = NULL;
*	SMPChar*      pModelNo = NULL;
*	SMPChar*      pSerialNo = NULL;
*
*	SMPAppList*	  pIconList = NULL;
*	DEVICE_ICON_INFO_T* tempIcon = NULL;
*
*	nErrorCode = SMPGetDeviceInfo( nConnectionId, pUDN, &pGCPResponse );
*
*	if(nErrorCode == DERR_NO_ERROR)
*	{
*		*pResponse = HSmpMRCPAllocResponseResources();
*		if(*pResponse != NULL)
*		{
*			HSmpCPGetUDNFromDetailDeviceInfo(pGCPResponse, &ppUDN);
*			HSmpCPGetDeviceNameFromDetailDeviceInfo(pGCPResponse, &pDeviceName);
*			HSmpCPGetDeviceTypeFromDetailDeviceInfo(pGCPResponse, &pDeviceType);
*
*			HSmpCPGetIPAddressFromDetailDeviceInfo(pGCPResponse, &pDeviceIPAddress);
*			HSmpCPGetPortFromDetailDeviceInfo(pGCPResponse, &nPort);
*			HSmpCPGetManufacNameFromDetailDeviceInfo(pGCPResponse, &pDeviceManufacName);
*			HSmpCPGetModelNameFromDetailDeviceInfo(pGCPResponse, &pModelName);
*			HSmpCPGetModelNoFromDetailDeviceInfo(pGCPResponse, &pModelNo);
*			HSmpCPGetSerialNoFromDetailDeviceInfo(pGCPResponse, &pSerialNo);
*
*			SMPInt nCount = 0;
*			HSmpCPGetNoOfIconsFromDetailDeviceInfo ( pGCPResponse, &nCount);
*			if(nCount > 0 )
*			{
*				SMPAppList* tempIconList = NULL;
*				HSmpCPGetIconListFromDetailDeviceInfo(pGCPResponse, &tempIconList);
*				for(i = 0 ; i < nCount ; i++)
*				{	
*					SMPChar* pMime;
*					SMPChar* pDepth;
*					SMPChar* pHeight;
*					SMPChar* pWidth;
*					SMPChar* pURL;
*
*					HSmpCPGetIconInfoFromDetailDeviceInfo(tempIconList, i+1, &pMime, &pWidth, &pHeight, &pDepth, &pURL);				
*					...
*				}
*				...
*			}
*
*           ... 
*			HSmpCPFreeDeviceInfoResponse ( pGCPResponse );
*
*			return DERR_NO_ERROR;
*		}
*	}
*	return DERR_INVALID_PARAM;
* }
*
* @endcode
*/
SMP_ERROR_CODE HSmpCPGetUDNFromDetailDeviceInfo ( IN SMPResponse pResponse, OUT SMPChar** pUDN );


/**
* This function is used to get exceptioin type and value from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	eType
*					[OUT] Exception type.
* @param	pValue
*					[OUT] Exception value.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
* SMP_ERROR_CODE HSmpCPGetExceptionType (	IN SMPResponse	pResponse, OUT SMPInt*	eType, OUT SMPChar**	pValue )
*	{
*	SMPResponse				pNextItem = pResponse;
*	SMPInt pParamType = NULL;
*	SMPChar*			pParamVal = NULL;
*
*	if ( ( !pResponse  ) || ( !pValue  ) )
*	{
*		return DERR_INVALID_PARAM;
*	}
*
*	pParamType = *(( SMPInt* ) SMPListGetCurrentItemData ( pNextItem ));
*
*	pNextItem = SMPListGetNextItem ( pNextItem );
*
*	pParamVal = ( SMPChar* ) SMPListGetCurrentItemData ( pNextItem );
*	
*	if ( !pParamVal )
*	{
*		return DERR_INVALID_PARAM;
*	}
*
*	*eType = pParamType;
*	*pValue = pParamVal;
*
*	return DERR_NO_ERROR;
*	}
*
* @endcode
*/
SMP_ERROR_CODE HSmpCPGetExceptionType (	IN SMPResponse	pResponse,
									   OUT SMPInt*	eType, OUT SMPChar**	pValue );
/**
* This function is used to get Device name from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pDeviceName
*					[OUT] Device name of the Response.
*
* @return	This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetDeviceNameFromDetailDeviceInfo ( IN SMPResponse pResponse, OUT SMPChar** pDeviceName );

/**
* This function is used to get IP address from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pIPAddress
*					[OUT] IP Address of the Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetIPAddressFromDetailDeviceInfo ( IN SMPResponse pResponse, OUT SMPChar** pIPAddress );

/**
* This function is used to get port number from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	nPort
*					[OUT] Port Number of the device.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetPortFromDetailDeviceInfo ( IN SMPResponse pResponse, OUT SMPInt* nPort );

/**
* This function is used to get Manufacture name from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pManufacturerName
*					[OUT] Manufacture name of the Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetManufacNameFromDetailDeviceInfo ( IN SMPResponse pResponse, OUT SMPChar** pManufacturerName );

/**
* This function is used to get Model name from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pModelName
*					[OUT] Model name of the Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetModelNameFromDetailDeviceInfo ( IN SMPResponse pResponse, OUT SMPChar** pModelName );

/**
* This function is used to get Device type from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pDeviceType
*					[OUT] Device Type of the Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetDeviceTypeFromDetailDeviceInfo ( IN SMPResponse pResponse, OUT SMPChar** pDeviceType );

/**
* This function is used to get Device description xml from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pDescriptionXML
*					[OUT] Device description of the Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
* SMP_ERROR_CODE CPGetDeviceDescription(IN SMPUint nConnectionID ,IN SMPChar* pDeviceUDN, OUT SMPResponse* pOutParamList)
* {
*	SMPResponse pGCPResponse = NULL;
*	SMPInt nErrorCode = DERR_NO_ERROR;
*	SMPChar* pDescription = NULL;
*
*	if(pDeviceUDN == NULL)
*	{
*		return DERR_INVALID_PARAM;
*	}
*
*	nErrorCode = SMPGetDeviceDescriptionXML(nConnectionID, pDeviceUDN, &pGCPResponse);
*	if(nErrorCode == DERR_NO_ERROR)
*	{
*		*pOutParamList = HSmpCPAllocResponseResources();
*		if(*pOutParamList != NULL)
*		{
*			HSmpCPGetDescriptionXMLFromResponse(pGCPResponse, &pDescription);
*			...
*			HSmpCPFreeDeviceInfoResponse ( pGCPResponse );
*
*			return DERR_NO_ERROR;
*		}
*
*		HSmpCPFreeDeviceInfoResponse ( pGCPResponse );
*	}
*	return DERR_INVALID_PARAM;
* }
* 
* @endcode
*/
SMP_ERROR_CODE HSmpCPGetDescriptionXMLFromResponse ( IN SMPResponse	pResponse, OUT SMPChar** pDescriptionXML );


/**
* This function is used to get Model No. of Device from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pModelNumber
*					[OUT] Model No. of the Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetModelNoFromDetailDeviceInfo ( IN SMPResponse pResponse, OUT SMPChar** pModelNumber );

/**
* This function is used to get Serial No. of Device from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pSerialNumber
*					[OUT] Serial No. of the Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetSerialNoFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pSerialNumber );


/**
* This function is used to get the list of icons from the Detailed Device Info Response.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pIconList
*					[OUT] List of icons.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetIconListFromDetailDeviceInfo ( IN SMPResponse pResponse, OUT SMPAppList** pIconList );

/**
* This function is used to get the no of icons from the Detailed Device Info Response.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pCount
*					[OUT] No of icons.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetNoOfIconsFromDetailDeviceInfo (	IN SMPResponse pResponse, OUT SMPInt* pCount );

/**
* This function is used to get a particular icons details from the list of icons recieved 
* in Detailed Device Info Response.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	nIndex
*					[IN] Index of the icon in the list.
*
* @param	pMimeType
*					[OUT] Mime Type of the icon.
*
* @param	pIconWidth
*					[OUT] Width of the icon.
*
* @param	pIconHeight
*					[OUT] Height of the icon.
*
* @param	pIconDepth
*					[OUT] Depth of the icon.
*
* @param	pIconUrl
*					[OUT] URL to retrieve the icon.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPGetIconInfoFromDetailDeviceInfo (	IN SMPResponse pResponse, IN SMPInt nIndex,
													  OUT SMPChar**	pMimeType, 
													  OUT SMPChar**	pIconWidth,
													  OUT SMPChar**	pIconHeight,
													  OUT SMPChar**	pIconDepth,
													  OUT SMPChar**	pIconUrl
													  );

    

/**
* This function is used to free the memory held by device information list.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetUDNFromDetailDeviceInfo
*
*/
SMP_ERROR_CODE HSmpCPFreeDeviceInfoResponse ( IN SMPResponse pResponse );


/**
* This function is used to get the number of additional unknown SSDP headers in the Device notification callback response parameter.
* Using this count, the application can iterate through unknown SSDP headers.
*
* @param	pResponse
*					[IN] Response received from the stack.
* @param	pCount
*					[OUT] Count of SSDP headers.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see	HSmpCPGetNewSSDPHeadersByIndex HSmpReleaseUIDeviceInfoResponseData
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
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
*		SMPInt pCount = 0;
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
*						HSmpCPGetNewSSDPHeadersCount( pInfo, &pCount);
*						for ( int i = 0; i < pCount; i++ )
*						{
*							SMPChar* pHeaderTag = NULL;
*							SMPChar* pHeaderVal = NULL;
*							HSmpCPGetNewSSDPHeadersByIndex(pInfo, i+1, &pHeaderTag, &pHeaderVal );
*							...
*						}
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
SMP_ERROR_CODE HSmpCPGetNewSSDPHeadersCount( IN SMPResponse pResponse, OUT SMPInt* pCount  );


/**
* This function is used to retrive the additional unknown SSDP headers from the DeviceInfo notification callback response parameter.
* The application can iterate with the unknown SSDP headers using index till count retrived from HSmpCPGetNewSSDPHeadersCount function.
*
* @param	pResponse
*					[IN] Response received from the stack.
* @param	iIndex
*					[IN] Index of the SSDP header element in the pResponse. The iIndex must be >= 1.
* @param	pHeaderTag
*					[OUT] SSDP Header tag. Do not free this memory.
* @param	pHeaderVal
*					[OUT] SSDP Header value. Do not free this memory.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see	HSmpCPGetNewSSDPHeadersCount HSmpReleaseUIDeviceInfoResponseData
*
* @remark
*
* @ingroup SMPGenericControlPointHelper 
*
* <p><b>Example: </b></p> See example for HSmpCPGetNewSSDPHeadersCount
*
*/
SMP_ERROR_CODE HSmpCPGetNewSSDPHeadersByIndex( IN SMPResponse pResponse, IN SMPInt iIndex, OUT SMPChar** pHeaderTag, OUT SMPChar** pHeaderVal ) ;


/**
* This function is used to get the no of services from the Service List Response.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	pCount
*					[OUT] Serial No. of the Response.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
* 
* @code
*
*	SMPInt gConnectionID; //Holds the connection identifier for the profile
*	SMPChar* pSelectedUDN; //Holds UDN of currently selected Device
* 
*	...
*
*	SMPResponse CPResponse = NULL;
*	SMPInt pCount = 0;	
*
*	CPGetDeviceServicesList( gConnectionID, pSelectedUDN, &CPResponse);
*
*	HSmpCPGetNoOfDeviceServicesInfo(CPResponse, &pCount);
*	for ( int i = 0; i < pCount; i++ )
*	{
*		SMPChar* ppszServiceType = NULL; 
*		SMPChar* ppszServiceID = NULL;
*		SMPChar* ppszServiceVersion = NULL;
*		SMPChar* ppszSCPDURL = NULL;
*		SMPChar* ppszControlURL = NULL;
*		SMPChar* ppszEventURL = NULL;
*
*		HSmpCPGetServiceInfo( CPResponse, i+1, &ppszServiceType, &ppszServiceID, &ppszServiceVersion, &ppszSCPDURL, &ppszControlURL, &ppszEventURL );
*		...
*	}
*	HSmpCPFreeServiceListResponse(CPResponse);
*	... 
* @endcode
*/
SMP_ERROR_CODE HSmpCPGetNoOfDeviceServicesInfo ( IN SMPResponse pResponse, OUT SMPInt* pCount );

/**
* This function is used to get the info about a particular service from the Service List Response.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	nServiceIdx
*					[IN] Index of service in the list.
*
* @param	ppszServiceType
*					[OUT] Type of the Service.
*
* @param	ppszServiceID
*					[OUT] Id of the service.
*
* @param	ppszServiceVersion
*					[OUT] Verison of the service.
*
* @param	ppszSCPDURL
*					[OUT] Description URL for the service.
*
* @param	ppszControlURL
*					[OUT] Control URL for the Service.
*
* @param	ppszEventURL
*					[OUT] Event URL for the service.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p> See example for HSmpCPGetNoOfDeviceServicesInfo
*
*/
SMP_ERROR_CODE HSmpCPGetServiceInfo (		IN SMPResponse 	pResponse, 
											IN SMPInt 		nServiceIdx,
											OUT SMPChar**	ppszServiceType, 
											OUT SMPChar**	ppszServiceID,
											OUT SMPChar**	ppszServiceVersion,
											OUT SMPChar**	ppszSCPDURL,
											OUT SMPChar**	ppszControlURL,
											OUT SMPChar**	ppszEventURL	);

/**
* This function is used to get the UDN Value of the device when a device notification is recieved.
*
* @param	pUIResponse
*					[IN] Response received from the stack.
* @param	pDeviceUDN
*					[OUT] UDN of the device.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see	 
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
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
*		SMPInt pCount = 0;
*
*		if(pInfo == NULL)
*		{
*			SMPPrintf(" Invalid Device notification!!!");
*			return;
*		}
*
*		HSmpGetDeviceUDN(pInfo, &pszCharUDN);	
*		HSmpGetDeviceType(pInfo, &pszCharDeviceType);
*		HSmpGetDeviceName(pInfo, &pszCharDeviceName);
*
*		switch(nEvent)
*		{
*			case SMP_DEVICE_ADDED:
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
SMP_ERROR_CODE HSmpGetDeviceUDN(SMPResponse pUIResponse, OUT SMPChar** pDeviceUDN);

/**
* This function is used to get the type of the device when a device notification is recieved.
*
* @param	pUIResponse
*					[IN] Response received from the stack.
* @param	pDeviceType
*					[OUT] Type of the device.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see	 
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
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
*		SMPInt pCount = 0;
*
*		if(pInfo == NULL)
*		{
*			SMPPrintf(" Invalid Device notification!!!");
*			return;
*		}
*
*		HSmpGetDeviceUDN(pInfo, &pszCharUDN);	
*		HSmpGetDeviceType(pInfo, &pszCharDeviceType);
*		HSmpGetDeviceName(pInfo, &pszCharDeviceName);
*
*		switch(nEvent)
*		{
*			case SMP_DEVICE_ADDED:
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
SMP_ERROR_CODE HSmpGetDeviceType(SMPResponse pUIResponse, OUT SMPChar** pDeviceType);

/**
* This function is used to get the friendly name of the device when a device notification is recieved.
*
* @param	pUIResponse
*					[IN] Response received from the stack.
* @param	pDeviceName
*					[OUT] Friendly name of the device.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see	 
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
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
*		SMPInt pCount = 0;
*
*		if(pInfo == NULL)
*		{
*			SMPPrintf(" Invalid Device notification!!!");
*			return;
*		}
*
*		HSmpGetDeviceUDN(pInfo, &pszCharUDN);	
*		HSmpGetDeviceType(pInfo, &pszCharDeviceType);
*		HSmpGetDeviceName(pInfo, &pszCharDeviceName);
*
*		switch(nEvent)
*		{
*			case SMP_DEVICE_ADDED:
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
SMP_ERROR_CODE HSmpGetDeviceName(SMPResponse pUIResponse,  OUT SMPChar** pDeviceName);

SMP_ERROR_CODE HSmpGetUDNFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pUDN );

SMP_ERROR_CODE HSmpGetDeviceNameFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pDeviceName );

SMP_ERROR_CODE HSmpGetIPAddressFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pIPAddress );

SMP_ERROR_CODE HSmpGetDeviceTypeFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pDeviceType );

SMP_ERROR_CODE HSmpGetModelNoFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pModelNumber );

SMP_ERROR_CODE HSmpGetSerialNoFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pSerialNumber );

SMP_ERROR_CODE HSmpGetManufacNameFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pManufacturerName );

SMP_ERROR_CODE HSmpGetModelNameFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pModelName );


/**
* This function is used to free the Device Info Response genereted during device notification .
*
* @param	nEvent 
*					[IN] The event generated.
* @param	pUIResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlPointHelper
*
* <p><b>Example: </b></p>
*
* @code
*
* void GenericDeviceInfoNotification(int nProfileID, int nProfileType, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
* {
*	switch ( nEvent )
*	{
*	case SMP_DEVICE_ADDED:
*	case SMP_DEVICE_REMOVED:
*		{
*			....
*		}
*		break;
*
*	case SMP_DEVICE_UPDATED:
*		{
*			....
*		}
*		break;
*
*	default:
*		break;
*	}
*
*	HSmpReleaseUIReponseData(nEvent, pParamList);
* }
*
* @endcode
*/
SMP_ERROR_CODE HSmpReleaseUIDeviceInfoResponseData(IN SMP_EVENT nEvent, IN SMPResponse pUIResponse) ;

#endif //_SMPGENERICCONTROLPOINTHELPER_H


