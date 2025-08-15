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
* @file			SMPGenericControlDeviceHelper.h
* @brief		This file has defines, class and function prototype of UI helper functions for Generic Control Device Profile.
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


#ifndef SMPGENERICCONTROLDEVICEHELPER_H
#define SMPGENERICCONTROLDEVICEHELPER_H


/* Header files included */
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "SMPGenericCommon.h"

/**
  * @defgroup SMPGenericControlDeviceHelper Helper Functions for Generic Control Device
  */



/**
* This function is used to create resource of SMPResponse.
* @return		SMPResponse
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
*
* <p><b>Example: </b></p>
*
* @code
	SMPInt SampleCode()
	{
		SMPString* pTempActionName = new SMPString(pActionName);
		SMPRequest pArgList;
		SMPStArgument* tempArgStore;

		if ( ! (pArgList = (SMPRequest) HSmpCDAllocResponseResources()))
		{
			delete pTempActionName;
			return;
		}
		tempArgStore = CreateArgument(_T("ActionName"), pActionName);
		if ( ! tempArgStore )
		{
			SMPMemFree( pArgList );
			delete pTempActionName;
			return;
		}

		DMPrArgListAddItem( (SMPRequest) pArgList, (SMPVoid *) tempArgStore);
			...
	}
* @endcode
*/
SMPResponse  HSmpCDAllocResponseResources ( SMPVoid );

/**
* This function is used to insert the SOAP Message into the SMPResponse.
*
* @param	pResponse
*					[IN] Resource Allocated SMPResponse.
*
* @param	pSOAPMsg
*					[IN] SOAP Message to be sent.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocResponseResources
*
* @remark This function will be called after call the HSmpCDAllocResponseResources function.
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode( IN SMPInt nConnectionId, IN SMPUint actionID, IN SMPChar* servicetype, IN SMPChar* actionname, IN SMPResponse pArgumentList)
{
	SMPChar * pSOAPBody = GenerateSOAPBody ( servicetype, actionname, pArgumentList );

	if ( pSOAPBody )
	{
		SMP_ERROR_CODE	nErrorCode = DERR_NO_ERROR;
		SMPResponse pResponse = NULL;

		if ( ! (pResponse = HSmpCDAllocResponseResources()))
		{
			SMPMemFree(pSOAPBody);
			return DERR_OUT_OF_MEMORY;
		}

		nErrorCode = HSmpCDInsertSOAPMsgInResponse ( pResponse, pSOAPBody );

		if (DERR_NO_ERROR != nErrorCode)
		{
			HSmpReleaseResponseResource(pResponse);
			return nErrorCode;
		}

		nErrorCode = SMPDeviceCommandResponse ( nConnectionId, actionID, DERR_NO_ERROR, pResponse );
		HSmpReleaseResponseResource(pResponse);
		return nErrorCode;
	}
	return DERR_INVALID_PARAM;
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDInsertSOAPMsgInResponse ( IN SMPResponse pResponse, IN SMPChar* pSOAPMsg );


/**
* This function is used to create resource of SMPStateVarContainer.
*
* @return		SMPStateVarContainer
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()
{
	*pStateContainer = HSmpCDAllocStateVarResources();
	if (*pStateContainer)
		return DERR_NO_ERROR;
	return DERR_UNKNOWN;
}
* @endcode
*
*/
SMPStateVarContainer HSmpCDAllocStateVarResources ( SMPVoid );


/**
* This function is used to insert the state variable into SMPStateVarContainer.
*
* @param	pSateVarCon
*					[IN] Resource Allocated SMPStateVarContainer.
*
* @param	pServiceType
*					[IN] State variable Service type.
*
* @param	pStateVarName
*					[IN] State variable Name.
*
* @param	pStateVarVal
*					[IN] State variable value.
*
* @return	This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocStateVarResources
*
* @remark This function will be called after call the HSmpCDAllocStateVarResources function.
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(OUT SMPStateVarContainer pStateContainer, IN SMPChar* pStateVarible, IN SMPChar* pStateVariableValue)
{
		return HSmpCDInsertStateVarInContainer( pStateContainer, PRINT_SERVICE, pStateVarible, pStateVariableValue );

}
* @endcode
*
*/
SMP_ERROR_CODE  HSmpCDInsertStateVarInContainer (	IN SMPStateVarContainer pSateVarCon,
																			IN const SMPChar* pServiceType,
																			IN SMPChar* pStateVarName,
																			IN SMPChar* pStateVarVal );



/**
* This function is used to get the action id from the SMPRequest.
*
* @param	pRequest
*					[IN] Request received from the stack.
*
* @param	pnActionId
*					[OUT] Action ID of the request.
*
* @return	This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()
{
if (COMMAND_GENERICPROFILE != nEvent )
	{
		HSmpCDFreeRequestData(pParamList);
		return;
	}

	if ( pParamList )
	{
		SMP_ERROR_CODE nErr;
		SMPInt		nActionID;
		SMPChar*	pServiceType = NULL;
		SMPChar*	pActionName = NULL;
		SMPRequest	pArgumentList = NULL;
		SMPChar*	pArgumentName = NULL;
		SMPChar*	pArgumentVal = NULL;
		SMPInt		nArguments;
		SMPStArgument* tempArgStore;

		nErr = HSmpCDGetActionIdFromRequest( pParamList, (SMPUint*) &nActionID );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

		nErr = HSmpCDGetActionNameFromRequest( pParamList, &pActionName );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}
		...
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDGetActionIdFromRequest ( IN SMPRequest pRequest, OUT SMPUint* pnActionId );

/**
* This function is used to get the action name from the SMPRequest.
*
* @param	pRequest
*					[IN] Request received from the stack.
*
* @param	pActionName
*					[OUT] Action Name of the request.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()
{
if (COMMAND_GENERICPROFILE != nEvent )
	{
		HSmpCDFreeRequestData(pParamList);
		return;
	}

	if ( pParamList )
	{
		SMP_ERROR_CODE nErr;
		SMPInt		nActionID;
		SMPChar*	pServiceType = NULL;
		SMPChar*	pActionName = NULL;
		SMPRequest	pArgumentList = NULL;
		SMPChar*	pArgumentName = NULL;
		SMPChar*	pArgumentVal = NULL;
		SMPInt		nArguments;
		SMPStArgument* tempArgStore;



		nErr = HSmpCDGetActionIdFromRequest( pParamList, (SMPUint*) &nActionID );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

		nErr = HSmpCDGetActionNameFromRequest( pParamList, &pActionName );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}
		nErr = HSmpCDGetServiceTypeFromRequest( pParamList, &pServiceType );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDGetActionNameFromRequest ( IN SMPRequest pRequest, OUT SMPChar** pActionName );

/**
* This function is used to get Service type from the SMPRequest.
*
* @param	pRequest
*					[IN] Request received from the stack.
*
* @param	pServiceType
*					[OUT] Service type of the request.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()
{
if (COMMAND_GENERICPROFILE != nEvent )
	{
		HSmpCDFreeRequestData(pParamList);
		return;
	}

	if ( pParamList )
	{
		SMP_ERROR_CODE nErr;
		SMPInt		nActionID;
		SMPChar*	pServiceType = NULL;
		SMPChar*	pActionName = NULL;
		SMPRequest	pArgumentList = NULL;
		SMPChar*	pArgumentName = NULL;
		SMPChar*	pArgumentVal = NULL;
		SMPInt		nArguments;
		SMPStArgument* tempArgStore;


		nErr = HSmpCDGetActionIdFromRequest( pParamList, (SMPUint*) &nActionID );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

		nErr = HSmpCDGetActionNameFromRequest( pParamList, &pActionName );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}
		nErr = HSmpCDGetServiceTypeFromRequest( pParamList, &pServiceType );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDGetServiceTypeFromRequest ( IN SMPRequest pRequest, OUT SMPChar** pServiceType );


/**
* This function is used to get number of arguments from the SMPRequest.
*
* @param	pRequest
*					[IN] Request received from the stack.
*
* @param	pnNoOfArguments
*					[OUT] Number of arguments from Request.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()
{

	if (COMMAND_GENERICPROFILE != nEvent )
	{
		HSmpCDFreeRequestData(pParamList);
		return;
	}

	if ( pParamList )
	{
		SMP_ERROR_CODE nErr;
		SMPInt		nActionID;
		SMPChar*	pServiceType = NULL;
		SMPChar*	pActionName = NULL;
		SMPRequest	pArgumentList = NULL;
		SMPChar*	pArgumentName = NULL;
		SMPChar*	pArgumentVal = NULL;
		SMPInt		nArguments;
		SMPStArgument* tempArgStore;

		nErr = HSmpCDGetActionIdFromRequest( pParamList, (SMPUint*) &nActionID );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

		nErr = HSmpCDGetActionNameFromRequest( pParamList, &pActionName );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}
		nErr = HSmpCDGetServiceTypeFromRequest( pParamList, &pServiceType );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

		if (-1 < nActionID)
		{
			nErr = HSmpCDGetNoOfArgFromRequest ( pParamList, &nArguments);

			if ( nErr)
			{
				HSmpCDFreeRequestData(pParamList);
				DMPrArgListFreeAllItem(pArgumentList);
				return;
			}
		}
		...
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDGetNoOfArgFromRequest ( IN SMPRequest pRequest, OUT SMPInt* pnNoOfArguments );


/**
* This function is used to get argument name and value from the SMPRequest.
*
* @param	pRequest
*					[IN] Request received from the stack.
*
* @param	nArgumentIndex
*					[IN] Argument position in the Request.
*
* @param	pArgumentName
*					[OUT] Argument name from Request.
*
* @param	pArgumentVal
*					[OUT] Argument value from Request.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()
{

		if ( ! (pArgumentList = HSmpCDAllocResponseResources()))
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

		for ( int i = 0; i < nArguments; i++ )
		{
			nErr = HSmpCDGetArgDetailsFromRequest(	pParamList, i, &pArgumentName, &pArgumentVal );

			if ( nErr)
			{
				HSmpCDFreeRequestData(pParamList);
				DMPrArgListFreeAllItem(pArgumentList);
				return;
			}

			tempArgStore = CreateArgument( pArgumentName, pArgumentVal);
			if ( ! tempArgStore )
			{
				DMPrArgListFreeAllItem(pArgumentList);
				HSmpCDFreeRequestData(pParamList);
				return;
			}
			DMPrArgListAddItem(pArgumentList, (SMPVoid *) tempArgStore);

		}

		DMPrProcessAction ( nConnectionID, nActionID, pServiceType, pActionName,  pArgumentList);

}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDGetArgDetailsFromRequest (	IN SMPRequest	pRequest,
																			IN SMPInt			nArgumentIndex,
																			OUT SMPChar**	pArgumentName,
																			OUT SMPChar**	pArgumentVal );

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
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()
{
		if ( ! (pArgumentList = HSmpCDAllocResponseResources()))
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

		for ( int i = 0; i < nArguments; i++ )
		{
			nErr = HSmpCDGetArgDetailsFromRequest(	pParamList, i, &pArgumentName, &pArgumentVal );

			if ( nErr)
			{
				HSmpCDFreeRequestData(pParamList);
				DMPrArgListFreeAllItem(pArgumentList);
				return;
			}

			tempArgStore = CreateArgument( pArgumentName, pArgumentVal);
			if ( ! tempArgStore )
			{
				DMPrArgListFreeAllItem(pArgumentList);
				HSmpCDFreeRequestData(pParamList);
				return;
			}
			DMPrArgListAddItem(pArgumentList, (SMPVoid *) tempArgStore);

		}
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDFreeRequestData ( IN SMPRequest pRequest );


/**
* This function is used to free the SMPRequest event list which is argument list .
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
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(SMPRequest pRequest )
{
	HSmpCDFreeEventListData
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDFreeEventListData ( IN SMPRequest pRequest );


/**
* This function is used to free the all elements of SMPStateVarContainer and free the SMPStateVarContainer.
*
* @param	pSateVarCon
*					[IN] Resource Allocated SMPStateVarContainer.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocStateVarResources
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(IN SMPStateVarContainer pStateContainer)
{
	return HSmpCDReleaseStateVarResource ( pStateContainer );
}
* @endcode
*
*/
SMP_ERROR_CODE  HSmpCDReleaseStateVarResource (IN SMPStateVarContainer pSateVarCon );


/**
* This function is used to free the all element of SMPStateVarContainer and free the SMPStateVarContainer.
*
* @param	pRequest
*					[IN] Request received from the control point
** @param	pIPAddress
*					[OUT] Ip Adddress of the Control Point.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocStateVarResources
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPRequest pParamList)
{
	if (COMMAND_GENERICPROFILE != nEvent )
	{
		HSmpCDFreeRequestData(pParamList);
		return;
	}

	if ( pParamList )
	{
		SMP_ERROR_CODE nErr;
		SMPInt		nActionID = 0;
		SMPChar*	pServiceType = NULL;
		SMPChar*	pActionName = NULL;
		SMPChar*	pCPIPAddress = NULL;
		SMPRequest	pArgumentList = NULL;
		SMPChar*	pArgumentName = NULL;
		SMPChar*	pArgumentVal = NULL;
		SMPInt		nArguments;
		stArgument* tempArgStore;

	
		nErr = HSmpCDGetActionIdFromRequest( pParamList, (SMPUint*) &nActionID );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

		nErr = HSmpCDGetActionNameFromRequest( pParamList, &pActionName );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}
		nErr = HSmpCDGetServiceTypeFromRequest( pParamList, &pServiceType );

		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}

		nErr = HSmpCDGetCPIPFromRequest( pParamList, &pCPIPAddress );
		if ( nErr)
		{
			HSmpCDFreeRequestData(pParamList);
			return;
		}
		
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDGetCPIPFromRequest ( IN SMPRequest pRequest, OUT SMPChar** pIPAddress ) ;

#if 1 /* WSYOON 091109 */
/**
* This function is used to get the number of device icons in the device icon list response.
*
* @param	pResponse
*					[IN] Response with the device icons list.
* @param	pnNoOfIcons
*					[OUT] No of device icons present in the list.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDGetDeviceIconInfoFromResponse
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()
{
	SMPInt ret = 0;
	SMPInt nIndex = 0;
	SMPInt nCount = 0;
	SMPChar* pMimeType = NULL;
	SMPChar* pURL = NULL;
	SMPChar* pDepth = NULL;
	String* tempWidth = NULL;

	SMPAppList* pIconList = NULL;

	DEVICE_ICON_INFO_T* tempDeviceIcon = NULL;

	
	*(pResponse) = ( SMPAppList* ) SMPMemAllocMA ( sizeof ( SMPAppList ) );

	SMPAppList* pResponseList = *(pResponse);


	if ( !pResponseList )
	{
		return DERR_OUT_OF_MEMORY;
	}

	SMPMemSet ( pResponseList, 0, ( sizeof ( SMPAppList ) ) );

	ret = SMPDeviceGetIconList(nConnectionId, &pIconList);

	HSmpCDGetNoOfDeviceIconFromResponse(pIconList, &nCount);
	
	if(nCount <= 0)
	{
		HSmpCDFreeDeviceIconListResponse(pIconList);
		return DERR_INVALID_PARAM;
	}
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDGetNoOfDeviceIconFromResponse ( IN SMPAppList* pResponse, OUT SMPInt* pnNoOfIcons );

/**
* This function is used to extract each device icon from the device icons list.
*
* @param	pResponse
*					[IN] Response with the device icons list
* @param	nIconIndex
*					[IN] Index of the device icon required.
* @param	pMimeType
*					[OUT] Mime type of the device icon.
* @param	pIconWidth
*					[OUT] Width of the device icon.
* @param	pIconHeight
*					[OUT] Height of the device icon.
* @param	pIconDepth
*					[OUT] Depth of the device icon.
* @param	pIconUrl
*					[OUT] Url for retrieving the device icon.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDGetNoOfDeviceIconFromResponse
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(IN SMPInt nConnectionId, IN SMPResponse* pResponse)
{
SMPInt ret = 0;
	SMPInt nIndex = 0;
	SMPInt nCount = 0;
	SMPChar* pMimeType = NULL;
	SMPChar* pURL = NULL;
	SMPChar* pDepth = NULL;
	SMPChar* pHeight = NULL;
	SMPChar* pWidth = NULL;
	SMPString* tempMimeType = NULL;
	SMPString* tempURL = NULL;
	SMPString* tempDepth = NULL;
	SMPString* tempHeight = NULL;
	SMPString* tempWidth = NULL;

	SMPAppList* pIconList = NULL;

	DEVICE_ICON_INFO_T* tempDeviceIcon = NULL;


	*(pResponse) = ( SMPAppList* ) SMPMemAllocMA ( sizeof ( SMPAppList ) );

	SMPAppList* pResponseList = *(pResponse);


	if ( !pResponseList )
	{
		return DERR_OUT_OF_MEMORY;
	}

	SMPMemSet ( pResponseList, 0, ( sizeof ( SMPAppList ) ) );

	ret = SMPDeviceGetIconList(nConnectionId, &pIconList);

	HSmpCDGetNoOfDeviceIconFromResponse(pIconList, &nCount);
	
	if(nCount <= 0)
	{
		HSmpCDFreeDeviceIconListResponse(pIconList);//kw bug fixing
		return DERR_INVALID_PARAM;
	}

	for (nIndex = 0 ; nIndex < nCount ; nIndex++)
	{
		tempDeviceIcon = (DEVICE_ICON_INFO_T *)SMPMemAllocMA(sizeof(DEVICE_ICON_INFO_T));
		//kw bug fixing
		if ( !tempDeviceIcon )
		{
			HSmpCDFreeDeviceIconListResponse(pIconList);
			return DERR_OUT_OF_MEMORY;
		}

		SMPMemSet(tempDeviceIcon, 0, sizeof(DEVICE_ICON_INFO_T));

		HSmpCDGetDeviceIconInfoFromResponse(pIconList, nIndex+1, &pMimeType, &pWidth, &pHeight, &pDepth, &pURL);
		tempMimeType = new SMPString(pMimeType);
		tempDepth = new SMPString(pDepth);
		tempWidth = new SMPString(pWidth);
		tempHeight = new SMPString(pHeight);
		tempURL	= new SMPString(pURL);

		tempDeviceIcon->pMimeType = tempMimeType->GetString();
		tempDeviceIcon->pURL = tempURL->GetString();
		tempDeviceIcon->pHeight = tempHeight->GetString();
		tempDeviceIcon->pWidth = tempWidth->GetString();
		tempDeviceIcon->pDepth = tempDepth->GetString();

		SMPListAddItem (pResponseList, tempDeviceIcon);

		delete tempMimeType;
		tempMimeType = NULL;
		delete tempDepth;
		tempDepth = NULL;
		delete tempWidth;
		tempWidth = NULL;
		delete tempHeight;
		tempHeight = NULL;
		delete tempURL;
		tempURL = NULL;

		tempDeviceIcon = NULL;
	}

	HSmpCDFreeDeviceIconListResponse(pIconList);

	return DERR_NO_ERROR;
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDGetDeviceIconInfoFromResponse ( IN SMPAppList*	pResponse,
													IN SMPInt		nIconIndex,
													OUT SMPChar**	pMimeType,
													OUT SMPChar**	pIconWidth,
													OUT SMPChar**	pIconHeight,
													OUT SMPChar**	pIconDepth,
													OUT SMPChar**	pIconUrl
													);


/**
* This function is used to free the response containing the device icons list and all the device icon infos contained within.
*
* @param	pResponse
*					[IN] Response with device icons List.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDGetNoOfDeviceIconFromResponse, HSmpCDGetNoOfDeviceIconFromResponse
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()

	SMPString* tempURL = NULL;
	SMPString* tempDepth = NULL;
	SMPString* tempHeight = NULL;
	SMPString* tempWidth = NULL;

	SMPAppList* pIconList = NULL;

	DEVICE_ICON_INFO_T* tempDeviceIcon = NULL;


	*(pResponse) = ( SMPAppList* ) SMPMemAllocMA ( sizeof ( SMPAppList ) );

	SMPAppList* pResponseList = *(pResponse);


	if ( !pResponseList )
	{
		return DERR_OUT_OF_MEMORY;
	}


	SMPMemSet ( pResponseList, 0, ( sizeof ( SMPAppList ) ) );

	ret = SMPDeviceGetIconList(nConnectionId, &pIconList);

	HSmpCDGetNoOfDeviceIconFromResponse(pIconList, &nCount);
	
	if(nCount <= 0)
	{
		HSmpCDFreeDeviceIconListResponse(pIconList);
		return DERR_INVALID_PARAM;
	}
	HSmpCDFreeDeviceIconListResponse(pIconList);
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDFreeDeviceIconListResponse ( IN SMPAppList* pResponse );
#endif /* WSYOON 091109 */


/**
* This function is used to get the Acl event from the response.
*
* @param	pResponse
*					[IN] Response with the acl event info.
* @param	pnEvent
*					[OUT] Acl event generated.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocStateVarResources
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(SMPResponse pResponse)
{
	SMPUint nEvent= 0 ;
	HSmpCDACLGetEventFromResponse(pResponse,&nEvent);
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDACLGetEventFromResponse(IN SMPResponse pResponse, OUT SMPUint * pnEvent);

/**
* This function is used to get the type of the acl entry from the response.
*
* @param	pResponse
*					[IN] Response with the acl event info.
* @param	pnAclType
*					[OUT] Type of the acl entry.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocStateVarResources
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode()
{
printf("\n***** ASMPGenericEventNotificationHandler Entered ********* Connection Id %d \n" ,nConnectionID);

	if ( pEvent )
	{
		SMP_ERROR_CODE nErr;

		SMPResponse pResponse = NULL;

		upnp_acl_event_notif_t *eventMsg = NULL;

		SMPInt pnEventType =0 ;
		SMPUint  pnEvent  = 0;
		SMPChar* pIPAddress = NULL;
		SMPChar* pMacAddress = NULL;
		SMPChar *pDevName = NULL;

		BufferPtr* tmpBuf = NULL;
		SMPInt bufLen = 0;

		pResponse = pEvent;

		eventMsg = (upnp_acl_event_notif_t*) SMPMemAllocMA(sizeof(upnp_acl_event_notif_t)*1);


		SMPMemSet(eventMsg ,0 , sizeof (upnp_acl_event_notif_t) ) ;

	
		HSmpCDACLGetEventFromResponse(pResponse, &pnEvent);

		HSmpCDACLGetAclTypeFromResponse(pResponse, &pnEventType);

		HSmpCDACLGetIPAddrFromResponse(pResponse, &pIPAddress);

		HSmpCDACLGetMacAddrFromResponse(pResponse, &pMacAddress);
	}
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDACLGetAclTypeFromResponse ( IN SMPResponse pResponse, OUT SMPInt* pnAclType );

/**
* This function is used to get the ip address associated with the ACL entry from the response.
*
* @param	pResponse
*					[IN] Response with the acl event info.
* @param	ppIPAddress
*					[OUT] Ip address associated with the Acl Entry.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocStateVarResources
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pEvent )
{
	if ( pEvent )
	{
		

		HSmpCDACLGetIPAddrFromResponse(pResponse, &pIPAddress);

		HSmpCDACLGetMacAddrFromResponse(pResponse, &pMacAddress);
	}
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDACLGetIPAddrFromResponse ( IN SMPResponse pResponse, OUT SMPChar** ppIPAddress );

/**
* This function is used to get the mac address associated with the ACL entry from the response.
*
* @param	pResponse
*					[IN] Response with the acl event info.
* @param	ppMacAddress
*					[OUT] mac address associated with the Acl Entry.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocStateVarResources
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pEvent)
{
if ( pEvent )
	{
		SMP_ERROR_CODE nErr;


		HSmpCDACLGetIPAddrFromResponse(pResponse, &pIPAddress);

		HSmpCDACLGetMacAddrFromResponse(pResponse, &pMacAddress);

	}
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDACLGetMacAddrFromResponse ( IN SMPResponse pResponse, OUT SMPChar** ppMacAddress );

/**
* This function is used to get the Device Name associated with the DevNameFilter from the response.
*
* @param	pResponse
*					[IN] Response with the DeviceNameFilter info.
* @param	ppDevName
*					[OUT] Device Name associated with the filter.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocStateVarResources
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pEvent)
{
	if ( pEvent )
	{
		SMP_ERROR_CODE nErr;


		HSmpCDACLGetIPAddrFromResponse(pResponse, &pIPAddress);

		HSmpCDACLGetMacAddrFromResponse(pResponse, &pMacAddress);

	}

}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDACLGetDevNameFromResponse ( IN SMPResponse pResponse, OUT SMPChar** ppDevName );

/**
* This function is used to get the filter info associated with the DevNameFilter from the response.
*
* @param	pResponse
*					[IN] Response with the DeviceNameFilter info.
* @param	index
*					[IN] Index of the Device name filter.
* @param	pattern
*					[OUT] Pattern for the device name filter.
* @param	bInclude
*					[OUT] If the pattern is included or not.
* @param	reject_chars
*					[OUT] Characters to be rejected in device name.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see		HSmpCDAllocStateVarResources
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(SMPResponse pResponse)
{
	if ( pEvent )
	{
		SMPInt index = 0;
		SMPChar* pattern = NULL ;
		SMPInt  bInclude = 0;
		SMPChar* reject_chars = NULL;
		

		HSmpCDACLGetFilterDataFromFilterResponse(pResponse,index,&pattern, &reject_chars);
	}

}
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDACLGetFilterDataFromFilterResponse( IN SMPResponse pResponse, IN SMPInt index, OUT SMPChar** pattern, OUT SMPInt * bInclude, OUT SMPChar** reject_chars);

/**
* This function is used to free the device filters response.
*
* @param	pResponse
*					[IN] Device filters list.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see
*
* @remark
*
* @ingroup SMPGenericControlDeviceHelper
* <p><b>Example: </b></p>
*
* @code
SMPInt SampleCode(SMPResponse pResponse)
{
	HSmpCDACLFreeFilterResponse(pResponse);
}
* @endcode
*
*/
SMP_ERROR_CODE HSmpCDACLFreeFilterResponse(SMPResponse pResponse);

#endif // SMPGENERICCONTROLDEVICEHELPER_H

