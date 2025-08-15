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
* @file		SMPGenericControlDevice.h
* @brief		This file has implementation of SMP Generic Control Device.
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

#ifndef SMPGENERICCONTROLDEVICE_H
#define SMPGENERICCONTROLDEVICE_H

/* Header files included */
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "SMPGenericCommon.h"

/**
  * @defgroup SMPGenericControlDevice <t>	Generic Control Device
  * 
  */


/**
  * This function is used to send the action response to the control point.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	nActionId
  *					[IN] Action ID to match the response data.
  *
  * @param	nErr
  *					[IN] SMP_ERROR_CODE Error code.
  *
  * @param	pResponse
  *					[IN] SOAP body content of that action.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPConnect, SMPDisconnect, SMPCheckConnectStatus
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID;
  *
  * SMPInt SendActionResponse ( SMPUint actionID, SMPChar* servicetype, SMPChar* actionname, SMPAppList* pArgumentList )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  * 			SMPChar * pSOAPBody = GenerateSOAPBody ( servicetype, actionname, pArgumentList );
  *
  *				if ( pSOAPBody )
  * 			{
  *					SMPInt				nErrorCode = DERR_NO_ERROR;
  *					SMPResponse 		pResponse = NULL;
  *
  *					pResponse = HSMPCDAllocResponseResources( );
  *
  * 				if ( !pResponse )
  *					{
  *						return DERR_OUT_OF_MEMORY;
  * 				}
  *
  *					HSMPCDInsertSOAPMsgInResponse ( pResponse, pSOAPBody );
  *
  * 				nErrorCode = SMPDeviceCommandResponse ( gnCDConnectionID, actionID, DERR_NO_ERROR, pResponse );
  *
  * 				HSMPReleaseResponseResource ( pResponse );
  *
  * 				return nErrorCode;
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
SMP_ERROR_CODE SMPDeviceCommandResponse  (	IN SMPInt	nConnectionId,
											IN SMPInt			nActionId,
											IN SMP_ERROR_CODE	nErr,
											IN SMPResponse 		pResponse );
																						
/**
  * This function is used to send the multiple event notification to the control point.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pState
  *					[IN] List of State variables and values.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPConnect, SMPDisconnect, SMPCheckConnectStatus
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID;
  *
  * SMPInt SendMultipleEvent ( SMPChar* servicetype, stArgument*	pstStateVar, SMPInt nNoOfState )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			SMPStateVarContainer		pSateVarCon = NULL;
  *			SMPInt	nCount 			= 0;
  *			SMPInt	nErrorCode 	= DERR_NO_ERROR;
  *
  *			pSateVarCon = HSMPCDAllocStateVarResources ( );
  *			if ( !pSateVarCon )
  *			{
  *				return DERR_INVALID_PARAM;
  *			}
  *
  *			for ( nCount = 0; nCount < nNoOfState; nCount++ )
  *			{
  *				HSMPCDInsertStateVarInContainer ( pSateVarCon, servicetype, pstStateVar[nCount].pArgumentName, pstStateVar[nCount].pArgumentVal );
  *			}
  *
  *			nErrorCode = SMPCDSendMultipleEventNotification ( gnCDConnectionID,  pSateVarCon );
  *
  *			HSMPReleaseStateVarResource ( pSateVarCon );
  *
  *			return nErrorCode;
  *		}
  *		return DERR_NO_PROFILE;
  *	}
  *
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPCDSendMultipleEventNotification (	IN SMPInt  nConnectionId,
													IN SMPStateVarContainer  	pState );


/**
  * This function is used to send multicast event notification to other CDs and CPs.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pState
  *					[IN] List of State variables and values.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPConnect, SMPDisconnect, SMPCheckConnectStatus
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID;
  *
  * 	SMPInt SendMulticastEvent ( SMPChar* servicetype, stArgument*	pstStateVar, SMPInt nNoOfState )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			SMPStateVarContainer		pSateVarCon = NULL;
  *			SMPInt						nCount = 0;
  *
  *			pSateVarCon = HSMPCDAllocStateVarResources ( );
  *			if ( !pSateVarCon )
  *			{
  *				return DERR_INVALID_PARAM;
  *			}
  *			
  *			// 	NOTE: 	First Argument should have eventImportance information
  *			//			Argument Name: "eventLevel"
  *			//			Argument Value: "upnp:/info" OR "upnp:/emergency" etc.. depending on the event importance
  *
  *			for ( nCount = 0; nCount < nNoOfState; nCount++ )
  *			{
  *				HSMPCDInsertStateVarInContainer ( pSateVarCon, servicetype, pstStateVar[nCount].pArgumentName, pstStateVar[nCount].pArgumentVal );
  *			}
  *
  *			SMPCDSendMulticastEventNotification ( gnCDConnectionID,  pSateVarCon );
  *
  *			HSMPReleaseStateVarResource ( pSateVarCon );
  *		}
  *		return DERR_NO_PROFILE;
  *	}
  *
  *  @endcode
  *
  */			

SMP_ERROR_CODE SMPCDSendMulticastEventNotification (	IN SMPInt  nConnectionId,
														IN SMPStateVarContainer  pState );
/**
  * This function is used to send the event notification to the control point.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pServiceType
  *					[IN] Which service we are going to send the action.
  *
  * @param	pStateVariableName
  *					[IN] State variable name.
  *
  * @param	pStateVariableVal
  *					[IN] State variable value.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPConnect, SMPDisconnect, SMPCheckConnectStatus
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID;
  *
  * SMPInt SendEvent ( SMPChar* servicetype, stArgument*	pstStateVar )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			return SMPDeviceUpdateStateVariableValue ( gnCDConnectionID, servicetype, pstStateVar->pArgumentName, pstStateVar->pArgumentVal );
  *		}
  *		return DERR_NO_PROFILE;
  *	}
  *
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPDeviceUpdateStateVariableValue (	IN SMPInt		nConnectionId,
																										INCONST SMPChar*	pServiceType,
																										INCONST SMPChar*	pStateVariableName,
																										IN SMPChar*	pStateVariableVal );

/**
  * This function is used to set the UDN value to be used by the device .
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pDeviceUDN
  *					[IN] The UDN value to be set for the device.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceGetDeviceUDN
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPInt ChangeUdnOfDevice ( SMPChar* pUdn )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			return SMPDeviceSetDeviceUDN ( gnCDConnectionID,pUdn );
  *		}
  *		return DERR_NO_PROFILE;
  *	}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceSetDeviceUDN(IN SMPInt nConnectionId, IN SMPChar* pDeviceUDN);

/**
  * This function is used to get the UDN value being used by the device .
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pDeviceUDN
  *					[OUT] The UDN of the device.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceSetDeviceUDN
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPChar* GetUdnOfDevice ( )
  *	{
  *		SMPChar* pDeviceUDN = NULL ;
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			
  *			SMPDeviceGetDeviceUDN ( gnCDConnectionID,&pDeviceUDN );		
  * 
  *		}
  *		return pDeviceUDN ; 	
  *	}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceGetDeviceUDN(IN SMPInt nConnectionId, OUT SMPChar** pDeviceUDN);

/**
  * This function is used to set the friendly name to be used by the device .
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pFriendlyName
  *					[IN] The Friendly name to be used.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceGetFriendlyName
  *
  * @remark
  *
   * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPInt SetFriendlyNameOfDevice (SMPChar* pSamsungName)
  *	{
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			
  *			return SMPDeviceSetFriendlyName ( gnCDConnectionID,pSamsungName );		
  * 
  *		}
  *		return DERR_UNKNOWN	
  *	}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceSetFriendlyName(IN SMPInt		nConnectionId, IN SMPChar* pFriendlyName);

/**
  * This function is used to get the friendly name currently used by the device .
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pFriendlyName
  *					[OUT] The Friendly name of the device.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceSetFriendlyName
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPChar* GetFriendlyNameOfDevice ( )
  *	{
  *		SMPChar* pDeviceFriendlyName = NULL ;
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			
  *			SMPDeviceGetDeviceUDN ( gnCDConnectionID,&pDeviceFriendlyName );		
  * 
  *		}
  *		return pDeviceFriendlyName ; 	
  *	}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceGetFriendlyName(IN SMPInt		nConnectionId, OUT SMPChar** pFriendlyName);

/**
  * This function is used to get the list of icons currently used by the device .
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pIconList
  *					[OUT] The List of icons currently being used.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceGetFriendlyName
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMP_ERROR_CODE SMPGetDeviceIconList ( IN SMPResponse* pResponse)
  *	{
  *		SMPInt nCount = 0;
  *		SMPAppList* pIconList = NULL;
  *		ret = SMPDeviceGetIconList(nConnectionId, &pIconList);
  *		HSmpCDGetNoOfDeviceIconFromResponse(pIconList, &nCount);
  *		...
  *	}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceGetIconList(IN SMPInt	nConnectionId, OUT SMPAppList** pIconList);


/**
  * This function is used to get the value of any field in the device description for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *  
  * @param	pTagName
  *					[IN] Name of the Description Field.
  *
  * @param	pTagValue
  *					[OUT] Value of the particular field.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceGetServiceDescriptionFieldValue
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPChar* GetDescriptionFieldOfDevice (SMPChar* pName )
  *	{
  *		SMPChar* pValue = NULL ;
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			SMPDeviceGetDescriptionFieldValue ( gnCDConnectionID,pName,&pValue );		
  *		}
  *		return pValue ;
  *}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceGetDescriptionFieldValue(IN SMPInt nConnectionId, IN SMPChar* pTagName, OUT SMPChar** pTagValue);

/**
  * This function is used to get the value of any field in any service descriptions for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pServiceName
  *					[IN] Name of the service which contains the field.
  *  
  * @param	pTagName
  *					[IN] Name of the Description Field.
  *
  * @param	pTagValue
  *					[OUT] Value of the particular field.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceGetDescriptionFieldValue
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPChar* GetDescriptionFieldOfService (SMPChar* pServerName , SMPChar* pName )
  *	{
  *		SMPChar* pValue = NULL ;
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			SMPDeviceGetServiceDescriptionFieldValue ( gnCDConnectionID,pServerName , pName,&pValue );		
  *		}
  *		return pValue ;
  *}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceGetServiceDescriptionFieldValue(IN SMPInt nConnectionId, IN SMPChar* pServiceName, IN SMPChar* pTagName, OUT SMPChar** pTagValue);


/**
  * This function is used to set the moderate event for the state variable.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pServiceType
  *					[IN] Which service we are going to send the action.
  *
  * @param	pStateVarName
  *					[IN] State variable name.
  *
  * @param	pStateVarValue
  *					[IN] State variable value.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPConnect, SMPDisconnect, SMPCheckConnectStatus
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPChar* GetDescriptionFieldOfService (SMPChar* pServerName , SMPChar* pStateVarName,SMPChar* pStateVarValue )
  *	{
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			SMPCDSetStateVariableModerated ( gnCDConnectionID,pServerName , pStateVarName,pStateVarValue );		
  *		}
  *}
  *
  *  @endcode
  */

SMP_ERROR_CODE SMPCDSetStateVariableModerated(IN SMPInt  nConnectionId,
											INCONST SMPChar* pServiceType,
											INCONST SMPChar* pStateVarName,
											IN SMPInt pStateVarValue);


/**
  * This function is used to add new SSDP headers to byebye messages. The generic profle will send only the standard UPnP SSDP headers in the BYEBYE message.
  * This method allows the profile to define profile specific headers to be added in the BYEBYE message. This function must be called after initializing the profle.
  * The headers set by this functions will affect the GDPSetDeviceUDN, GDPSetFriendlyName, SMPConnect, SMPGenericStopProfile features.
  * These 4 functions sends BYEBYE messages internally. So the new headers will be added along with the startndard BYEBYE messages.
  *
  * @param	nConnectionId
  *			[IN] Connection ID of the profile.
 *
  * @param	pHeaderTag
  *			[IN] New header tag to be added to the BYEBYE message.
  *
  * @param	pHeaderVal
  *			[IN] New header value for the header tag to be added to the BYEBYE message.
  *
  * @return	DERR_NO_ERROR - Success.
  *			DERR_UNKNOWN_ERROR - Unknown Error.
  *
  * @see		GDPSetDeviceUDN, GDPSetFriendlyName, SMPStartProfile, SMPStopProfile RemoveSSDPHeader.
  *
  * @remark   Profile must call this API before calling the above 4 API's to send the additional headers.
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPInt AddSSDPHeader ( )
  *	{
  *		SMPChar* pHeaderTag = "Samsung";
  *		SMPChar* pHeaderValue = "Electronics";
  *		SMP_ERROR_CODE nErr ;
  *		nErr = SMPAddSSDPHeader ( gnCDConnectionID,pHeaderTag , pHeaderVal );		
  *      ...
  *}
  *
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPAddSSDPHeader(IN SMPInt nConnectionId, IN SMPChar* pHeaderTag, IN SMPChar* pHeaderVal );

/**
  * This function is used to remove previously added new SSDP headers by AddSSDPHeader functions.
  * The headers removed by this functions will affect the GDPSetDeviceUDN, GDPSetFriendlyName, SMPConnect, SMPGenericStopProfile features.
  * These 4 functions sends BYEBYE messages. So the new headers will be added in the BYEBYE messages.
  *
  * @param	nConnectionId
  *			[IN] Connection ID of the profile.
 *
  * @param	pHeaderTag
  *			[IN] Header tag to be removed from the BYEBYE message.
  *
  * @return	DERR_NO_ERROR - Success.
  *			DERR_UNKNOWN_ERROR - Unknown Error.
  *
  * @see		GDPSetDeviceUDN, GDPSetFriendlyName, SMPStartProfile, SMPStopProfile AddSSDPHeader.
  *
  * @remark  Profile must call this API before calling the above 4 API's to send the additional headers.
  *
  * @ingroup GenericDeviceProfileUI
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPInt RemoveHeaderTag ( )
  *	{
  *		SMPChar* pHeaderTag = "Samsung";
  *		SMP_ERROR_CODE nErr ;
  *		nErr = SMPRemoveSSDPHeader ( gnCDConnectionID,pHeaderTag);		
  *      ...
  *}
  *
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPRemoveSSDPHeader(IN SMPInt nConnectionId, IN SMPChar* pHeaderTag );


/**
  * This function is used to get the value of any state variable in any services on the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pServiceType
  *					[IN] Type of the service which contains the State variable.
  *  
  * @param	pStateVariableName
  *					[IN] Name of the state variable.
  *
  * @param	pStateVariableVal
  *					[OUT] Current value of the state variable.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceGetDescriptionFieldValue
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPChar* GetStateVariableValue (SMPChar* pServerName , SMPChar*  pStatevarName )
  *	{
  *		SMPChar* pValue = NULL ;
  *		if ( SMPCheckConnectStatus ( gnCDConnectionID ) ==  DERR_NO_ERROR )
  *		{
  *			SMPDeviceGetStateVariableValue ( gnCDConnectionID,pServerName , pName,&pValue );		
  *		}
  *		return pValue ;
  *}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceGetStateVariableValue(IN SMPInt nConnectionId, INCONST SMPChar* pServiceType, INCONST SMPChar* pStateVariableName, OUT SMPChar** pStateVariableVal);

/**
  * This function is used to get list of services provided by the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pServiceList
  *					[OUT] List of services.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceGetStateVarList
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPInt GetServiceList ( )
  *	{
  *		SMPAppList* pServiceLists = NULL ;
  *		SMPDeviceGetServiceList ( gnCDConnectionID,&pServiceLists);		
  *		
		if(NULL == pServiceList)
		{
			return DERR_INVALID_PARAM;	
		}

		tmpServiceList = pServiceList;

		for(i=0;i<sidx;i++)
		{
			if(tmpServiceList != NULL)
			{
				tmpServiceList = tmpServiceList->pNext;
			}
			else
			{
				SMPListRemoveAllListItem(pServiceList, _freeServiceList);
				return DERR_INVALID_PARAM;
			}
		}

		serviceInfo = (DEVICE_SERVICE_INFO_T*) (tmpServiceList->pvData);

		if(NULL == serviceInfo)
		{
			SMPListRemoveAllListItem(pServiceList, _freeServiceList);
			return DERR_INVALID_DATA;
		}

  *		..
  *}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceGetServiceList(IN SMPInt nConnectionId, OUT SMPAppList** pServiceList);

/**
  * This function is used to get the list of state variable for a service type for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pServiceType
  *					[IN] Type of the service.
  *
  * @param	pStateVarList
  *					[OUT] List of state variable for the service type.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceGetServiceList
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
    * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  * SMPInt GetStateVarList (SMPChar* pServiceType )
  *	{
  *		SMPAppList* pStateVarLists = NULL ;
  *		SMPDeviceGetStateVarList ( gnCDConnectionID,pServiceType , &StateVarLists );		
  *		if(NULL == pStateVarList)
		{
			SMPListRemoveAllListItem(pServiceList, _freeServiceList);
			return DERR_INVALID_PARAM;	
		}
		
		tmpStateVarList = pStateVarList;

		for(i=0;i<sv_idx;i++)
		{
			if(tmpStateVarList !=NULL)
			{
				tmpStateVarList = tmpStateVarList->pNext;
			}
			else
			{
				SMPListRemoveAllListItem(pServiceList, _freeServiceList);
				SMPListRemoveAllListItem(pStateVarList, _freeStateVarList);
				return DERR_INVALID_PARAM;
			}
		}

		stateVarInfo = (DEVICE_SERVICE_STATE_VAR_INFO_T*) (tmpStateVarList->pvData);

		if(stateVarInfo == NULL)
		{
			SMPListRemoveAllListItem(pServiceList, _freeServiceList);
			SMPListRemoveAllListItem(pStateVarList, _freeStateVarList);
			return DERR_INVALID_DATA;
		}
  *		err = SMPDeviceGetStateVariableValue(nConnectionId, serviceInfo->pServiceType, stateVarInfo->pStateVarName, ppVal);

		SMPListRemoveAllListItem(pServiceList, _freeServiceList);
		SMPListRemoveAllListItem(pStateVarList, _freeStateVarList);
		...
  *}
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceGetStateVarList (IN SMPInt nConnectionId, INCONST SMPChar* pServiceType, OUT SMPAppList** pStateVarList);

/**
  * This function is used to send bye bye messages followed by alive messages from the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see 
  *
  * @remark
  * 
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID; Connection ID returned by the SMPConnect
  *
  SMPInt ASMPUPnP_CD_SendIntialByeByeAndAlive( SMPInt handle )
	{
		SMP_ERROR_CODE nErrorCode = DERR_NO_ERROR;

		nErrorCode = SMPGenericSendByeByeAndAlive( deviceInfo[handle]->connectionID );

		return nErrorCode;
	} 
  *
  *  @endcode
  */
SMP_ERROR_CODE SMPGenericSendByeByeAndAlive(IN SMPInt nConnectionId );




//ACL RELATED FUNCTIONS 

/**
  * This function is used initialize the ACL behaviour for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLTerminate
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *	SMPInt TestCode()
  * {	
  * 	SMPInt pnConnectionId;
		SMPInt deviceProfileID;
		SMP_ERROR_CODE smpIntializeErr;
		SMP_ERROR_CODE smpConnectErr;
		
		smpIntializeErr = SMPInitializeProfile ( &stGenericProfileCallback, (SMPChar*)(descPath),
    	                    SMP_PROFILE_GenericDevice, &deviceProfileID);
    	smpConnectErr = SMPConnect (deviceProfileID, 1, &pnConnectionId);
		SMPDeviceACLInitialize(pnConnectionId);
    	 
  * }
  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLInitialize(IN SMPInt nConnectionId);

/**
  * This function is used to stop and terminate the ACL behaviour for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLInitialize
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode()
  * {	
  *		SMPGenericStopProfile(connectionID);

		disconnectErr = SMPDisconnect(connectionID);
		SMPDeviceACLTerminate(connectionID);
		...
  * }
	@endcode
  */
SMP_ERROR_CODE SMPDeviceACLTerminate(IN SMPInt nConnectionId);

/**
  * This function is used to add an acl entry to the device ACL list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_type
  *					[IN] Type of the ACL Entry.
  *  
  * @param	mac_addr
  *					[IN] Mac address associated with the ACL entry.
  *
  * @param	ip_addr
  *					[IN] IP address associated with the ACL entry.
  *
  * @param	dev_name
  *					[IN] Friendly name of device associated with the ACL entry.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLDelEntry
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * SMPInt TestCode(SMPInt handle, upnp_acl_t acl_type, SMPChar* mac_addr, SMPChar* ip_addr, SMPChar* dev_name)
  * {	
  *		SMPInt err;
	 
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLAddEntry(nConnectionId, (SMPInt)acl_type,  mac_addr, ip_addr, dev_name);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLAddEntry(IN SMPInt nConnectionId,IN SMPInt acl_type,IN SMPChar* mac_addr,
									IN SMPChar* ip_addr, IN SMPChar* dev_name);

/**
  * This function is used to delete an acl entry from the device ACL list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_type
  *					[IN] Type of the ACL Entry.
  *  
  * @param	mac_addr
  *					[IN] Mac address associated with the ACL entry.
  *
  * @param	ip_addr
  *					[IN] IP address associated with the ACL entry.
  *
  * @param	dev_name
  *					[IN] Friendly name of device associated with the ACL entry.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLAddEntry
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle, upnp_acl_t acl_type, SMPChar* mac_addr, SMPChar* iip_addr, SMPChar* dev_name)
  * {	
  *		SMPInt err;
	
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLDelEntry(nConnectionId, (SMPInt)acl_type, mac_addr, iip_addr, dev_name);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLDelEntry(IN SMPInt nConnectionId,IN SMPInt acl_type,IN SMPChar* mac_addr,
									IN SMPChar* ip_addr, IN SMPChar* dev_name);

/**
  * This function is used to swap an acl entry from one type to another in the device ACL list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_type
  *					[IN] New type of the ACL Entry.
  *  
  * @param	mac_addr
  *					[IN] Mac address associated with the ACL entry.
  *
  * @param	ip_addr
  *					[IN] IP address associated with the ACL entry.
  *
  * @param	dev_name
  *					[IN] Friendly name of device associated with the ACL entry.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLAddEntry
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode( SMPInt handle, upnp_acl_t acl_type,  const SMPChar*  mac_addr, const SMPChar*  ip_addr,const SMPChar*  dev_name)
  * {	
	  SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLSwpEntry(nConnectionId, (SMPInt)acl_type, (SMPChar*)mac_addr,(SMPChar*) ip_addr, (SMPChar*)dev_name);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLSwpEntry(IN SMPInt nConnectionId,IN SMPInt acl_type,IN SMPChar* mac_addr,
									IN SMPChar* ip_addr, IN SMPChar* dev_name);

/**
  * This function is used to add a device name filter rule to the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pattern
  *					[IN] Pattern for the device name filter.
  *  
  * @param	b_include
  *					[IN] If the pattern is included or not.
  *
  * @param	reject_chars
  *					[IN] Characters to be rejected in device name.
  *
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLRemoveDevNameFilterRule
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle )
  * {	
  *		SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);
		SMPChar * pattern = "Samsung";
		SMPInt b_include = 0 ;
		SMPChar* reject_chars = "/";
		err = SMPDeviceACLAddDevNameFilterRule(nConnectionId, pattern, b_include, reject_chars );

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE	SMPDeviceACLAddDevNameFilterRule( IN SMPInt nConnectionId, IN SMPChar* pattern , IN SMPInt b_include, IN SMPChar* reject_chars );

/**
  * This function is used to remove a device name filter rule from the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pattern
  *					[IN] Pattern for the device name filter.
  *
  * @param	reject_chars
  *					[IN] Characters to be rejected in device name.
  *
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLAddDevNameFilterRule
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle )
  * {	
		SMPInt err;
		SMPChar * pattern = "Samsung";
		SMPChar* reject_chars = "/";
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLRemoveAllDevNameFilterRule(nConnectionId,pattern,reject_chars);

		return err;
  * }
 *  @endcode
  */
SMP_ERROR_CODE	SMPDeviceACLRemoveDevNameFilterRule( IN SMPInt nConnectionId, IN SMPChar* pattern, IN SMPChar* reject_chars );

/**
  * This function is used to remove all device name filters from the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLRemoveDevNameFilterRule
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle)
  * {	
	  SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLRemoveAllDevNameFilterRule(nConnectionId);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE 	SMPDeviceACLRemoveAllDevNameFilterRule ( IN SMPInt nConnectionId );

/**
  * This function is used to get the no of device name filters in the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *  
  * @param	nFilterCount
  *					[OUT] The Number of device name filters.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLGetDevNameFilters
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle ,SMPInt* nFilterCount)
  * {	
	  SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLGetDevNameFilterCount(nConnectionId,nFilterCount);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE	SMPDeviceACLGetDevNameFilterCount( SMPInt nConnectionId, OUT SMPInt* nFilterCount );

/**
  * This function is used to get all the device name filters in the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *  
  * @param	pDevNameFilters
  *					[OUT] The device name filters used by the device.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLGetDevNameFilterCount
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  SMPInt TestCode(SMPInt handle ,SMPResponse* pDevNameFilters)
  * {	
	  SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLGetDevNameFilters(nConnectionId,pDevNameFilters);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE	SMPDeviceACLGetDevNameFilters( SMPInt nConnectionId, SMPResponse* pDevNameFilters );

/**
  * This function is used to save the list of ACL entries used by the device to a file.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_conf_path
  *					[IN]Path where the entries are to be saved
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLLoadFromFile
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
   * SMPInt TestCode(SMPInt handle, SMPChar* acl_conf_path)
  * {	
	  *	SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLSaveToFile(nConnectionId, acl_conf_path);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLSaveToFile(IN SMPInt nConnectionId, IN SMPChar* acl_conf_path);

/**
  * This function is used to load the acl entries for a device from a file.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_conf_path
  *					[IN] Path to the file containing the ACL entries.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLSaveToFile
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt nTestCode(SMPInt handle, SMPChar* acl_conf_path)
  * {	
  **	SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLSaveToFile(nConnectionId, acl_conf_path);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLLoadFromFile(IN SMPInt nConnectionId, IN SMPChar* acl_conf_path);

/**
  * This function is used to set the default mode (accept/deny/..) for the ACL entries for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_mode
  *					[IN] The mode of ACL acceptance.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLGetMode
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle, upnp_acl_mode_t acl_mode)
  * {	
	   SMPInt err;
			
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLSetMode(nConnectionId, (SMPInt)acl_mode);
		
		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLSetMode(IN SMPInt nConnectionId, IN SMPInt acl_mode);

/**
  * This function is used to get the default mode (accept/deny/..) for the ACL entries for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_mode
  *					[OUT] The mode of ACL acceptance.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLSetMode
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle)
  * {	
	   SMPInt err;
		, SMPInt acl_mode	
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLSetMode(nConnectionId, &acl_mode);
		
		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLGetMode(IN SMPInt nConnectionId,OUT SMPInt* acl_mode);

/**
  * This function is used to get all the ACL entries of a particular type for a device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_type
  *					[IN] Type of the ACL Entry.
  *  
  * @param	entry_num
  *					[OUT] Number of entries for the particular type .
  *
  * @param	entry
  *					[OUT] List of entries for the particular type.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLAddEntry
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt nTestCode(SMPInt handle)
  * {	
		SMPAppList *entryList = NULL;
		SMPInt entryNum;
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);
  *		SMPDeviceACLGetEntries(nConnectionId, UPNP_ACL_P, &entryNum, &entryList);
		tmpEntryList = entryList;
		for(i=0;i<entryNum;i++)
		{
			pAclEntry = (stAclEntry*) tmpEntryList->pvData;

			aclEntry[i] = (upnp_acl_entry_t*) SMPMemAllocMA(sizeof(upnp_acl_entry_t)*1);

			SMPMemSet( aclEntry[i], 0, (sizeof(upnp_acl_entry_t)*1) );

			SMPMemSet(aclEntry[i]->dev_name, 0, UPNP_ACL_IP_ADDR_STR_LEN);
			SMPMemSet(aclEntry[i]->mac_addr, 0 , UPNP_ACL_MAC_ADDR_STR_LEN);
			SMPMemSet(aclEntry[i]->ip_addr, 0, (UPNP_ACL_DEV_NAME_STR_LEN + 1));

			

			SMPMemCpy(aclEntry[i]->dev_name, pAclEntry->device_name , SMPConversions::SMPGetANSILength(pAclEntry->device_name));
			printf("SMPDeviceACLGetEntries - Device Name %s  " ,aclEntry[i]->dev_name);
			SMPMemCpy(aclEntry[i]->ip_addr, pAclEntry->ip_addr, SMPConversions::SMPGetANSILength(pAclEntry->ip_addr));
			printf("SMPDeviceACLGetEntries - IP Addresse %s  " ,aclEntry[i]->ip_addr);
			SMPMemCpy(aclEntry[i]->mac_addr, pAclEntry->mac_addr , SMPConversions::SMPGetANSILength(pAclEntry->mac_addr));
			printf("SMPDeviceACLGetEntries -MAC Address %s  \n" ,aclEntry[i]->mac_addr);

			
			tmpEntryList = tmpEntryList->pNext;
			
	  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLGetEntries(IN SMPInt nConnectionId, IN SMPInt acl_type, OUT SMPInt* entry_num , OUT SMPResponse *entry);

/**
  * This function is used to get the ACL entry for a particular ip address for a device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_type
  *					[IN] Type of the ACL Entry.
  *  
  * @param	pIPAddress
  *					[IN] IP address for which the ACL entry is to be retrieved .
  *
  * @param	entry
  *					[OUT] List containing the ACL entry as the first element.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLAddEntry
  *
  * @remark
  *
  * @ingroup SMPGenericControlDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt nTestCode()
  * {	
		SMPChar* pIPAddress = "xx.xx.xx.xx";
		for( nAclType=0; nAclType<3; nAclType++)
			{
				if( !SMPDeviceACLGetEntryByIP( nConnectionId, nAclType,  pIPAddress, &entry ) )
				{
					pAclEntry = (stAclEntry*) entry->pvData;						
					
					SMPMemCpy(stPeerAclEntry.dev_name, pAclEntry->device_name , SMPConversions::SMPGetANSILength(pAclEntry->device_name));
					printf("SMPDeviceACLEntryByIP - Device Name %s  " ,stPeerAclEntry.dev_name);
					SMPMemCpy(stPeerAclEntry.ip_addr, pAclEntry->ip_addr, SMPConversions::SMPGetANSILength(pAclEntry->ip_addr));
					printf("SMPDeviceACLEntryByIP - IP Addresse %s  " ,stPeerAclEntry.ip_addr);
					SMPMemCpy(stPeerAclEntry.mac_addr, pAclEntry->mac_addr , SMPConversions::SMPGetANSILength(pAclEntry->mac_addr));
					printf("SMPDeviceACLEntryByIP -MAC Address %s  \n" ,stPeerAclEntry.mac_addr);
					break;
				}
			}

					
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPDeviceACLGetEntryByIP( IN SMPInt nConnectionId, IN SMPInt acl_type, IN SMPChar* pIPAddress, OUT SMPResponse *entry);

// edward 2012.08.21 merge from D3
/**
	Addtional Feature
	Send Alive Packet only one time via All NICs
	add by jaekyung on 2012/05/25
*/
SMP_ERROR_CODE SMPGenericSendAliveTemporary(IN SMPInt nConnectionId );
#endif // SMPGENERICCONTROLDEVICE_H

