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
* @file			SMPGenericCommonHelper.h
* @brief		This file has defines, class and function prototype of UI helper functions for Generic Profile.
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

#ifndef SMPGENERICCOMMONHELPER_H
#define SMPGENERICCOMMONHELPER_H

#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "SMPGenericCommon.h"

/**
  * @defgroup SMPGenericCommonHelper Helper Functions for SMP Generic Common Actions
  */


/**
* This function is used to free the all the elements of SMPResponse and free the SMPResponse.
*
* @param	pResponse
*					[IN] Resource Allocated SMPResponse.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocResponseResources
*
* @remark
*
* @ingroup SMPGenericCommonHelper
*
* <p><b>Example:</b>
* @code
*
HandleResponse ( IN SMPInt nConnectionId, IN SMPUint actionID, IN SMPChar* servicetype, IN SMPChar* actionname, IN SMPResponse pArgumentList )
{
	SMPResponse pResponse = NULL;

	if ( ! (pResponse = HSmpCDAllocResponseResources()))
	{
		SMPMemFree(pSOAPBody);
		return DERR_OUT_OF_MEMORY;
	}

	....

	// Handle the response, extract the response information and process it...
	HSmpReleaseResponseResource(pResponse);

	return DERR_INVALID_PARAM;
}
* @endcode
*
*/
SMP_ERROR_CODE  HSmpReleaseResponseResource (IN SMPResponse pResponse );



/**
* This function is used to free the all elements of SMPRequest and free the SMPRequest.
*
* @param	pRequest
*					[IN] Resource Allocated SMPRequest.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCPAllocRequestResources
*
* @remark
*
* @ingroup SMPGenericCommonHelper
*
* <p><b>Example:</b>
* @code
*
SendAction(IN SMPInt nConnectionId, IN SMPVoid* Context, IN SMPChar *pUDN, IN SMPRequest CPRequest ,IN SMPChar* ServiceType, SMPChar* ActionName)
{
	SMP_ERROR_CODE	nErrorCode = DERR_UNKNOWN;
	SMPRequest 			pRequest = NULL;

	if(!ActionName || !ServiceType || !CPRequest)
	{
		return DERR_INVALID_PARAM;
	}

	...
	pRequest = //Generate the request to be sent...

	if(!pRequest)
	{
		return DERR_INVALID_PARAM;
	}

	...
	HSmpReleaseRequestResource (pRequest );

	return nErrorCode;
}
* @endcode
*
*/
SMP_ERROR_CODE  HSmpReleaseRequestResource (IN SMPRequest pRequest );


/**
* This function is used to get the exception type from the SMPExceptionInfo.
*
* @param	 ExceptionResp
*					[IN]  Exception received from the stack.
*
* @param	pExceptionType
*					[OUT] Predefined type of exception.
*
* @return		This function returns error code.\n
*					DERR_INVALID_PARAM	- Invalid Parameter.\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		SMPExceptionCallback HSmpGetNICExceptionInfo HSmpReleaseExceptionResource
*
* @remark
*
* @ingroup SMPGenericCommonHelper
*
* <p><b>Example:</b>
* @code
*
SMPVoid ExceptionCallback(SMPExceptionInfo ExepttionResp, SMPInt nConnectionID)
{

	SMPExceptionInfo ExceptionInfo=ExepttionResp;
	eExceptionEvents pExceptionType ;

	if( !ExceptionInfo)
		return;

	HSmpGetTypeOfException( ExceptionInfo,&pExceptionType);

	if(pExceptionType == SMP_NET_NOTIFICATION_NIC_DISCONNECTED)
	{
	....
	}

	//process exception...
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpGetTypeOfException( IN SMPExceptionInfo ExceptionResp, OUT eExceptionEvents* pExceptionType);



/**
* This function is used to get the exception information from the SMPExceptionInfo for the Network Interface Card errors.
*
* @param	 ExceptionResp
*					[IN]  Exception received from the stack.
*
* @param	pIPAdress
*					[OUT] IP address of the network interface, which caused this exception.
*
* @return		This function returns error code.\n
*					DERR_INVALID_PARAM	- Invalid Parameter.\n
*					DERR_INVALID_DATA - Invalid exceptional data.
*					DERR_NO_ERROR	- No errors\n
*
* @see		SMPExceptionCallback HSmpReleaseExceptionResource HSmpGetTypeOfException
*
* @remark
*
* @ingroup SMPGenericCommonHelper
*
* <p><b>Example:</b>
* @code
*
SMPVoid ExceptionCallback(SMPExceptionInfo ExepttionResp, SMPInt nConnectionID)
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
		//process the NIC Exception....
	}

	....
	return;
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpGetNICExceptionInfo( IN SMPExceptionInfo ExceptionResp, OUT SMPChar** pIPAdress ) ;


/**
* This function is used to free the all element of SMPExceptionInfo and free the SMPExceptionInfo.
*
* @param	ExceptionResp
*					[IN] Resource Allocated SMPExceptionInfo.
*
* @return		This function returns error code.\n
*					DERR_INVALID_PARAM	- Invalid Parameter.\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		SMPExceptionCallback
*
* @remark
*
* @ingroup SMPGenericCommonHelper
*
* <p><b>Example:</b>
* @code
*
SMPVoid ExceptionCallback(SMPExceptionInfo ExepttionResp, SMPInt nConnectionID)
{

	SMPExceptionInfo ExceptionInfo=ExepttionResp;
	eExceptionEvents pExceptionType ;

	if( !ExceptionInfo)
		return;

	HSmpGetTypeOfException( ExceptionInfo,&pExceptionType);

	if(pExceptionType == SMP_NET_NOTIFICATION_NIC_DISCONNECTED)
	{
		....
		//Handle the NIC Exception
	}
	else if (pExceptionType == SMP_NET_NOTIFICATION_NIC_CONNECTED)
	{
		....
		//Handle the NIC Exception
	}
	HSmpReleaseExceptionResource(ExepttionResp);

}
* @endcode
*
*/
SMP_ERROR_CODE  HSmpReleaseExceptionResource (IN SMPExceptionInfo ExceptionResp );


/**
* This function is used to free the SMPRequest memory.
*
* @param	pRequest
*					[IN] Request received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericCommonHelper
*
* <p><b>Example:</b>
* @code
*
SMPVoid ActionRequest (  SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPRequest pParamList)
{
	ngPMRConnectionId = nConnectionID;

	if (COMMAND_GENERICPROFILE != nEvent )
	{
		HSmpCDFreeRequestData(pParamList);
		return;
	}
	...
	//Process the request

	SMP_ERROR_CODE nErr = HSmpCDGetActionIdFromRequest( pParamList, (SMPUint*) &nActionID );

	HSmpCDFreeRequestData(pParamList);
	return;
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDFreeRequestData ( IN SMPRequest pRequest );


/**
* This function is used to free the SMPRequest event list which is an argument list .
*
* @param	pRequest
*					[IN] Request received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericCommonHelper
*
*/
SMP_ERROR_CODE HSmpCDFreeEventListData ( IN SMPRequest pRequest );


/**
* This function is used to get the error description from the SMPRequest.
*
* @param	pRequest
*					[IN] Request received from the stack.
*
* @param	pErrorDescription
*					[OUT] pErrorDescription of the request.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericCommonHelper
*
* <p><b>Example:</b>
* @code
*
SMPVoid CommandResponseCallback(SMPInt nConnectionID,SMP_ERROR_CODE nErr, SMPResponse pGenericCPResponse)
{
	if(nErr == DERR_NO_ERROR)
	{
	 //Command is successful...Process the response
	}

	else
	{
		SMPChar* pErrorDescription = NULL;

		HSmpCDGetErrorDescriptionFromRequest(pGenericCPResponse, &pErrorDescription);
		//Process the error response...
		...
	}

	return;
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDGetErrorDescriptionFromRequest ( IN SMPRequest pRequest, OUT SMPChar** pErrorDescription );

#endif // SMPGENERICCOMMONHELPER_H

