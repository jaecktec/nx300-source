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
* @file		SMPGenericCommon.h
* @brief		This file has implementation of common function for Generic Device and Generic Control point.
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



#ifndef SMPGENERICCOMMON_H
#define SMPGENERICCOMMON_H

/* Header files included */
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"

/**
  * @defgroup SMPGenericCommon SMP Generic Common Functions
  */


/**
* @brief List of State variables and values
*/
typedef SMPAppList*		SMPStateVarContainer;

/**
* @brief List of Exception information
*/
typedef SMPAppList*		SMPExceptionInfo;

/**
* @brief List of Device information and device status information
*/
typedef SMPAppList*		SMPInfo;

/**
* @brief List of Action Request information like action name, argument value, etc.
*/
typedef SMPAppList*		SMPRequest;

/**
* @brief List of Action Response information like action name, argument value, etc.
*/
typedef SMPAppList*		SMPResponse;


/**
  * This callback function is used to throw the exception from SMP to upper layer.\n
  *
  * The following cases, SMP will notify to upper layer using this callback.\n
  * 1. Any changes occurs in the network.\n
  * 2. Any error occurs in the SMP.\n
  *
  * @param	nConnectionID
  *				[IN] Connection Id is given by the upper layer.
  * @param	ExepttionResp
  *				[IN] Exception Info.
  *
  * @return 	None
  * @see
  * @remark	1. This callback function will be called by SMP. \n
  *         2. This callback function pointer will be given by user using stSMPGenericProfileCallback structure while calling SMPInitializeProfile ().\n
  *			3. This callback function will be handled by control point.\n
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnConnectionID;
  *
  *	.....
  *
  *	SMPVoid ExceptionCallback ( SMPInt nConnectionID, SMPExceptionInfo ExepttionResp)
  *	{
  *		eExceptionEvents pExceptionType;
  *
  *		HSmpGetTypeOfException ( ExepttionResp, &pExceptionType)
  *
  *		if ( pExceptionType == SMP_NET_NOTIFICATION_NIC_DISCONNECTED )
  *		{
  *			SMPGenericStopProfile ( gnConnectionID );
  *			SMPDisconnect ( gnConnectionID );
  *		}
  *
  *		HSmpReleaseExceptionResource( ExepttionResp );
  *	}
  *
  * @endcode
  *
  */
typedef SMPVoid (* SMPExceptionCallback)( SMPInt nConnectionID, SMPExceptionInfo ExepttionResp);

/**
  * This callback function is used to update the device add/remove status from SMP to upper layer.\n
  *
  * @param	nConnectionID
  *				[IN] Connection Id is given by the upper layer.
  *
  * @param	nEvent
  *				[IN] SMP event type.\n
  *								1. SMP_DEVICE_ADDED\n
  *								2. SMP_DEVICE_REMOVED\n
  *
  * @param	nErr
  *				[IN] Error code ( SMP_ERROR_CODE ).
  *
  * @param	pInfo
  *				[IN]List of Device information.
  *
  * @return 	None
  * @see
  * @remark	1. This callback function will be called by SMP. \n
  *         2. This callback function pointer will be given by user using stSMPGenericProfileCallback structure while calling SMPInitializeProfile ().\n
  *			3. SMPInfo memory should be free by upper layer developer.\n
  *			4. This callback function will be handled by control point.\n
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPVoid DeviceInfoNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo )
  *	{
  *		SMPChar* pDeviceType = NULL;
  *
  *		if ( DERR_NO_ERROR != SMPUIValidateUIResponse ( nEvent, pInfo ) )
  *		{
  *			return;
  *		}
  *
  *		SMP_ERROR_CODE err = SMPUIGetDeviceType ( pInfo, &pDeviceType );
  *
  *		if ( !pDeviceType )
  *		{
  *			return;
  *		}
  *
  *		if ( nEvent == SMP_DEVICE_ADDED )
  *		{
  *			if ( _tcsstr ( pDeviceType, _T("MediaServer") )  )
  *			{
  *				serverListView->Add ( nProfileID,  nEvent, nErr, pInfo );
  *			}
  *			else if( _tcsstr ( pDeviceType, _T("MediaRenderer") )  )
  *			{
  *				rendererListView->Add (nProfileID, nEvent, nErr, pInfo);
  *			}
  *		}
  *		else if ( nEvent == SMP_DEVICE_REMOVED )
  *		{
  *			if ( _tcsstr ( pDeviceType, _T("MediaServer") )  )
  *			{
  *				serverListView->Delete ( nProfileID,  nEvent, nErr, pInfo );
  *			}
  *			else if( _tcsstr ( pDeviceType, _T("MediaRenderer") )  )
  *			{
  *				rendererListView->Delete (nProfileID, nEvent, nErr, pInfo);
  *			}
  *		}
  *		SMPUIReleaseUIReponseData ( nEvent, pInfo );
  *	}
  *
  * @endcode
  *
  */
typedef SMPVoid (* SMPCPDeviceInfoNotificationCallback)( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo );



/**
  * This callback function is used to update the device status from SMP to upper layer.\n
  *
  * @param	nConnectionID
  *				[IN]Connection Id is given by the upper layer.
  *
  * @param	nEvent
  *				[IN]SMP event type.\n
  *							1. SMP_EVENT_NOTIFICATION \n
  *
  * @param	nErr
  *				[IN]Error code ( SMP_ERROR_CODE ).
  *
  * @param	pEvent
  *				[IN]List of Device status information.
  *
  * @return 	None
  * @see		HSMPCPGetUDNFromEvent, HSMPCPGetServiceTypeFromEvent, HSMPCPFreeEventData
  * @remark	1. This callback function will be called by SMP. \n
  *         2. This callback function pointer will be given by user using stSMPGenericProfileCallback structure while calling SMPInitializeProfile ().\n
  *			3. SMPInfo memory should be free by upper layer developer.\n
  *			4. This callback function will be handled by control point.\n
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPVoid DeviceStatusCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pEvent )
  *	{
  *		if ( nEvent == SMP_EVENT_NOTIFICATION )
  *		{
  *			SMPChar*		pServiceType = NULL;
  *			SMPChar*		pUDN = NULL;
  *
  *			HSMPCPGetUDNFromEvent ( pEvent, &pUDN );
  *			HSMPCPGetServiceTypeFromEvent ( pEvent, &pServiceType );
  *
  *			.....
  *			HSMPCPFreeEventData ( pEvent );
  *		}
  *	}
  *
  * @endcode
  *
  */
typedef SMPVoid (* SMPCPDeviceStatusCallback)( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pEvent );



/**
  * This callback function is used to return the command response from SMP to upper layer.\n
  *
  * @param	nConnectionID
  				[IN]Connection Id is given by the upper layer.
  *
  * @param	nErr
  *				[IN]Error code ( SMP_ERROR_CODE ).
  *
  * @param	pCpResponse
  *				[IN]List of object and device information.
  *
  * @return 	None
  * @see		HSMPCPGetActionNameFromResponse, HSMPCPGetNoOfArgFromResponse, HSMPCPGetArgDetailsFromResponse, HSMPCPFreeResponseData
  * @remark	1. This callback function will be called by SMP. \n
  *         2. This callback function pointer will be given by user using stSMPGenericProfileCallback structure while calling SMPInitializeProfile ().\n
  *			3. SMPResponse memory should be free by upper layer developer.\n
  *			4. This callback function will be handled by control point.\n
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPVoid DeviceCommandResponseCallback ( SMPInt nConnectionID,SMP_ERROR_CODE nErr, SMPResponse pCpResponse )
  *	{
  *		SMPChar*		pActionName = NULL;
  *
  *		HSMPCPGetActionNameFromResponse ( pCpResponse, &pActionName );
  *
  *		if ( _tcsstr ( pActionName, _T("Print") )  )
  *		{
  *			SMPInt		nNoOfArg = 0;
  *			SMPInt		nCount = 0;
  *			SMPChar*	pArgName = NULL;
  *			SMPChar*	pArgValue = NULL;
  *
  *			HSMPCPGetNoOfArgFromResponse ( pCpResponse, &nNoOfArg );
  *
  *			for ( nCount = 0; nCount < nNoOfArg; nCount++ )
  *			{
  *				HSMPCPGetArgDetailsFromResponse ( pCpResponse, nCount, &pArgName, &pArgValue );
  *				......
  *			}
  *		}
  *		HSMPCPFreeResponseData ( pCpResponse );
  *	}
  *
  * @endcode
  *
  */
typedef SMPVoid (* SMPCPDeviceCommandResponseCallback)( SMPInt nConnectionID,SMP_ERROR_CODE nErr, SMPResponse pCpResponse );



/**
  * This callback function is used to give the action request from SMP to upper layer.\n
  *
  * @param	nConnectionID
  *				[IN]Connection Id is given by the upper layer.
  *
  * @param	nEvent
  *				[IN]SMP event type.\n
  *										1. COMMAND_GENERICPROFILE\n
  *
  * @param	nErr
  *				[IN]Error code ( SMP_ERROR_CODE ).
  *
  * @param	pDevReq
  *				[IN]List of Action Request information like action name, argument value, etc.
  *
  * @return 	None
  * @see		HSMPCDGetActionNameFromRequest, HSMPCDGetNoOfArgFromRequest, HSMPCDFreeRequestData
  * @remark	1. This callback function will be called by SMP. \n
  *         2. This callback function pointer will be given by user using stSMPGenericProfileCallback structure while calling SMPInitializeProfile ().\n
  *			3. SMPRequest memory should be free by upper layer developer.\n
  *			4. This callback function will be handled by control device.\n
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPVoid DeviceActionRequestCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPRequest pDevReq )
  *	{
  *		SMPChar*		pActionName = NULL;
  *
  *		HSMPCDGetActionNameFromRequest ( pDevReq, &pActionName );
  *
  *		if ( _tcsstr ( pActionName, _T("Print") )  )
  *		{
  *			SMPInt		nNoOfArg = 0;
  *			SMPInt		nCount = 0;
  *			SMPChar*	pArgName = NULL;
  *			SMPChar*	pArgValue = NULL;
  *
  *			HSMPCDGetNoOfArgFromRequest ( pDevReq, &nNoOfArg );
  *
  *			for ( nCount = 0; nCount < nNoOfArg; nCount++ )
  *			{
  *				HSMPCDGetArgDetailsFromRequest ( pDevReq, nCount, &pArgName, &pArgValue );
  *				......
  *			}
  *
  *		}
  *		HSMPCDFreeRequestData ( pDevReq );
  *	}
  *
  * @endcode
  *
  */
typedef SMPVoid (* SMPDeviceActionRequestCallback)( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPRequest pDevReq );


/* Structures */
/**
  * @brief stSMPGenericProfileCallback structure
  *
  * This structure will be used to give the callback function pointer to the Interface.
  */
typedef struct
{
	SMPExceptionCallback						fnException;			/**<  Exception Callback */
	SMPCPDeviceInfoNotificationCallback			fnDeviceNotify;			/**<  Device Add/Remove Notification Callback */
	SMPCPDeviceStatusCallback					fnEventNotify;			/**<  Device Status Notification Callback */
	SMPCPDeviceCommandResponseCallback			fnCommandResponse;		/**<  Browse and Device information return Callback */
	SMPDeviceActionRequestCallback				fnActionRequest;		/**<  Action request receive Callback */
}stSMPGenericProfileCallback;


/**
  * This function Initialize the profile given by the upper layer.
  *
  * @param 	pGenericProfileCallback
  *					[IN] Callback function structure which is used to send the data from SMP to upper layer
  *
  * @param 	pszProfileDeviceDescPath
  *					[IN] Device Description files path for the profile to be started
  *
  * @param 	nProfileType
  *					[IN] What kind of profile need to be initialize.\n
  *						1. SMP_PROFILE_GenericCP\n
  *						2. SMP_PROFILE_GenericDevice.\n
  *
  * @param	pnProfileId
  *					[OUT] ProfileId given by the UI library.
  *
  * @return		This function returns error code.\n
  *					DERR_OUT_OF_MEMORY	- Memory is not available\n
  *					DERR_NO_ERROR	- No error\n
  *
  * @see SMPTerminateProfile
  *
  * @remark
  *
  * @ingroup SMPGenericCommon
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDProfileID;
  *	SMPInt		gnCDConnectionID;
  *
  *	SMPInt InitOurProfile ( SMPVoid )
  *	{
  *		SMP_ERROR_CODE			Error = DERR_NO_ERROR;
  *		stSMPGenericProfileCallback	stGenericProfileCallback = { 0 };
  *
  *		if ( ( Error = SMPInitializeSMP ( _T("c:\\DLNA\\UPnPConfig.xml" ) ) ) != DERR_NO_ERROR )
  *		{
  *			return Error;
  *		}
  *
  *		stGenericProfileCallback.fnActionRequest = GenericActionRequest;
  *		stGenericProfileCallback.fnCommandResponse = GenericCommandResponse;
  *		stGenericProfileCallback.fnDeviceNotify = GenericDeviceInfoNotification;
  *		stGenericProfileCallback.fnEventNotify = GenericDeviceStatusNotification;
  *
  *		if ( ( Error = SMPInitializeProfile ( &stGenericProfileCallback, _T("c:\\DLNA\\xml\\GenericDevice"), SMP_PROFILE_GenericDevice, &gnCDProfileID ) ) != DERR_NO_ERROR )
  *		{
  *			return Error;
  *		}
  *
  *		return DERR_NO_ERROR;
  *	}
  *
  * @endcode
  *
  */
SMP_ERROR_CODE  SMPInitializeProfile (	IN stSMPGenericProfileCallback*	pGenericProfileCallback,
										IN const SMPChar*				pszProfileDeviceDescPath,
										IN SMP_PROFILETYPE		nProfileType,
										OUT SMPInt*				pnProfileId );

/**
  * This function should be called to check the SMP is available or not. Usually after SMPInitializeProfile,
  * this function will be called. As a result of this function, nConnectionId is returned. This connection ID
  * should be used by the profile developer for next invocation functions. This function will try to connect
  * to the SMP Stack and check the availability.
  *
  * @param	nProfileId
  *					[IN] ProfileId generated by the UI library.
  *
  * @param	nRetryCount
  *					[IN] No of Times user Library tries to connect to the SMPPlatform.
  *
  * @param	pnConnectionId
  *					[OUT] ConnectionID of the Profile.
  *
  * @return		This function returns error code.\n
  *					DERR_INVALID_PARAM	- Invalid input parameter\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPInitializeProfile, SMPDisconnect
  *
  * @remark		1. If this function fails, User should not be proceeding with the next operations.
  *
  * @ingroup SMPGenericCommon
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDProfileID;
  *	SMPInt		gnCDConnectionID;
  *
  *	SMPInt InitOurProfile ( SMPVoid )
  *	{
  *		SMP_ERROR_CODE			Error = DERR_NO_ERROR;
  *		stSMPGenericProfileCallback	stGenericProfileCallback = { 0 };
  *
  *		if ( ( Error = SMPInitializeSMP ( _T("c:\\DLNA\\UPnPConfig.xml" ) ) ) != DERR_NO_ERROR )
  *		{
  *			return Error;
  *		}
  *
  *		stGenericProfileCallback.fnActionRequest = GenericActionRequest;
  *		stGenericProfileCallback.fnCommandResponse = GenericCommandResponse;
  *		stGenericProfileCallback.fnDeviceNotify = GenericDeviceInfoNotification;
  *		stGenericProfileCallback.fnEventNotify = GenericDeviceStatusNotification;
  *
  *		if ( ( Error = SMPInitializeProfile ( &stGenericProfileCallback, _T("c:\\DLNA\\xml\\GenericDevice"), SMP_PROFILE_GenericDevice, &gnCDProfileID ) ) != DERR_NO_ERROR )
  *		{
  *			return Error;
  *		}
  *
  *		if ( ( Error = SMPConnect ( gnCDProfileID, 1, &gnCDConnectionID ) ) !=  DERR_NO_ERROR )
  *		{
  *			SMPTerminateProfile ( gnCDProfileID );
  *			SMPTerminateSMP ( );
  *			return Error;
  *		}
  *		return DERR_NO_ERROR;
  *	}
  *
  * @endcode
  *
  */
SMP_ERROR_CODE SMPConnect ( IN SMPInt nProfileId, IN SMPInt nRetryCount, OUT SMPInt* pnConnectionId );


/**
  * This function should be called to start the SMP Profile on the stack. After SMPConnect, this function will be called.
  * As a result of this function, Profile will be started on SMP.
  *
  * @param	nConnectionId
  *					[IN] ConnectionID of the Profile.
  *
  * @param	pCurrState
  *					[IN] Current state of the state variables if any changes w.r.t initial state.
  *
  * @return		This function returns error code.\n
  *					DERR_INVALID_INDEX	- Invalid param \n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPInitializeProfile, SMPConnect, SMPGenericStopProfile
  *
  * @remark		1. Before calling this function, developer has to call SMPCheckConnectStatus function to check the SMP Stack availability.\n
  *				2. If this function fails, User should not be proceeding with the next operations.\n
  *
  * @ingroup SMPGenericCommon
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDProfileID;
  *	SMPInt		gnCDConnectionID;
  *
  *	SMPInt InitOurProfile ( SMPVoid )
  *	{
  *		SMP_ERROR_CODE			Error = DERR_NO_ERROR;
  *		stSMPGenericProfileCallback	stGenericProfileCallback = { 0 };
  *
  *		if ( ( Error = SMPInitializeSMP ( _T("c:\\DLNA\\UPnPConfig.xml" ) ) ) != DERR_NO_ERROR )
  *		{
  *			return Error;
  *		}
  *
  *		stGenericProfileCallback.fnActionRequest = GenericActionRequest;
  *		stGenericProfileCallback.fnCommandResponse = GenericCommandResponse;
  *		stGenericProfileCallback.fnDeviceNotify = GenericDeviceInfoNotification;
  *		stGenericProfileCallback.fnEventNotify = GenericDeviceStatusNotification;
  *
  *		if ( ( Error = SMPInitializeProfile ( &stGenericProfileCallback, _T("c:\\DLNA\\xml\\GenericDevice"), SMP_PROFILE_GenericDevice, &gnCDProfileID ) ) != DERR_NO_ERROR )
  *		{
  *			return Error;
  *		}
  *
  *		if ( ( Error = SMPConnect ( gnCDProfileID, 1, &gnCDConnectionID ) ) !=  DERR_NO_ERROR )
  *		{
  *			SMPTerminateProfile ( gnCDProfileID );
  *			SMPTerminateSMP ( );
  *			return Error;
  *		}
  *
  *		if ( ( Error = SMPGenericStartProfile ( gnCDProfileID, NULL ) ) !=  DERR_NO_ERROR )
  *		{
  *			SMPDisconnect ( gnCDConnectionID );
  *			SMPTerminateProfile ( gnCDProfileID );
  *			SMPTerminateSMP ( );
  *			return Error;
  *		}
  *	}
  *
  * @endcode
  *
  */
SMP_ERROR_CODE SMPGenericStartProfile ( IN SMPInt  nConnectionId, IN SMPStateVarContainer  pCurrState );


/**
  * This function stops the profile from the SMP . If UI developer want to send any action after stop,
  * developer need to call to SMPGenericStartProfile again ( which will start the profile in the SMP ).
  *
  * @param	nConnectionId
  *					[IN] ConnectionID of the Profile.
  *
  * @return		This function returns error code.\n
  *					DERR_INVALID_INDEX	- Invalid param\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPInitializeProfile, SMPConnect, SMPGenericStartProfile
  *
  * @remark
  *
  * @ingroup SMPGenericCommon
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID;
  *
  *	SMPInt TermOurProfile ( SMPVoid )
  *	{
  *		SMP_ERROR_CODE			Error = DERR_NO_ERROR;
  *
  *		if ( ( Error = SMPGenericStopProfile ( gnCDConnectionID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMPGenericStopProfile Error = %d\n", Error );
  *		}
  *
  *		if ( ( Error = SMPDisconnect ( gnCDConnectionID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMPDisconnect Error = %d\n", Error );
  *		}
  *
  *		if ( ( Error = SMPTerminateProfile ( gnCDProfileID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMPTerminateProfile Error = %d\n", Error );
  *		}
  * }
  *
  * @endcode
  *
  */
SMP_ERROR_CODE SMPGenericStopProfile ( IN SMPInt  nConnectionId );


/**
  * This function disconnects the profile from the SMP . If UI developer want to send any action after disconnection,
  * developer need to call to SMPConnect again ( which will start the profile in the SMP ) and should use the connection ID returned by it.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @return		This function returns error code.\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPInitializeProfile, SMPConnect
  *
  * @remark
  *
  * @ingroup SMPGenericCommon
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDConnectionID;
  *
  *	SMPInt TermOurProfile ( SMPVoid )
  *	{
  *		SMP_ERROR_CODE			Error = DERR_NO_ERROR;
  *
  *		if ( ( Error = SMPGenericStopProfile ( gnCDConnectionID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMPGenericStopProfile Error = %d\n", Error );
  *		}
  *
  *		if ( ( Error = SMPDisconnect ( gnCDConnectionID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMPDisconnect Error = %d\n", Error );
  *		}
  *
  *		if ( ( Error = SMPTerminateProfile ( gnCDProfileID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMPTerminateProfile Error = %d\n", Error );
  *		}
  * }
  *
  * @endcode
  *
  */
SMP_ERROR_CODE  SMPDisconnect ( IN SMPInt nConnectionId );

/**
  * This function terminates the profile ( so, the GUILibrary will delete all information regarding this profile ).
  * After this function call, ProfileID is invalid with respect to the UI library since it is already deleted.
  *
  * @param	nProfileId
  *					[IN] ProfileId generated by the UI library.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPInitializeProfile
  *
  * @remark
  *
  * @ingroup SMPGenericCommon
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCDProfileID;
  *	SMPInt		gnCDConnectionID;
  *
  *	SMPInt TermOurProfile ( SMPVoid )
  *	{
  *		SMP_ERROR_CODE			Error = DERR_NO_ERROR;
  *
  *		if ( ( Error = SMPGenericStopProfile ( gnCDConnectionID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMPGenericStopProfile Error = %d\n", Error );
  *		}
  *
  *		if ( ( Error = SMPDisconnect ( gnCDConnectionID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMPDisconnect Error = %d\n", Error );
  *		}
  *
  *		if ( ( Error = SMPTerminateProfile ( gnCDProfileID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMPTerminateProfile Error = %d\n", Error );
  *		}
  *	}
  *
  * @endcode
  *
  */
SMP_ERROR_CODE  SMPTerminateProfile ( IN SMPInt nProfileId );


/**
  * This function is used to check the status of the connection. If the return is connection terminated, UI developer need to connect it again.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPInitializeProfile, SMPConnect, SMPDisconnect, SMPTerminateProfile
  *
  * @remark
  *
  * @ingroup SMPGenericCommon
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *	SMPInt		gnCPConnectionID;
  *
  *	SMPInt ProcessAction ( SMPVoid )
  *	{
  *		SMP_ERROR_CODE			Error = DERR_NO_ERROR;
  *
  *		if ( ( Error = SMPCheckConnectStatus ( gnCPConnectionID ) ) !=  DERR_NO_ERROR )
  *		{
  *			printf ( "SMP is not connected = %d\n", Error );
  *		}
  *		else
  *		{
  *			SMPRescanNetwork ( gnCPConnectionID );
  *		}
  *	}
  *
  * @endcode
  *
  */
SMP_ERROR_CODE SMPCheckConnectStatus ( IN SMPInt nConnectionId );

// edward 2012.08.21 merge from D3
/**
	Addtional Feature
	Send Alive Packet only one time via All NICs
	add by jaekyung on 2012/05/25
*/
SMP_ERROR_CODE SMPSendAlive( IN SMPInt  nConnectionId );

#endif // SMPGENERICCOMMON_H


