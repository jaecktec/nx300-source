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
* @file	SMPMRCPHelper.h
* @brief	This file has  all MRCP Helper functions.
* @author	
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/


#ifndef MRCP_HELPER_
#define MRCP_HELPER_

#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"

/**
*
* @defgroup MRCPHelperFunc MRCP Helper functions
*	
*/


#ifdef __cplusplus
extern "C" {
#endif

/**
* @brief renderer device status.
*/
typedef enum
{
	SMP_MRCP_DEVICE_STATUS_STOPPED,													/**<  DMR play is stopped. */
	SMP_MRCP_DEVICE_STATUS_PLAYING,														/**<  DMR is starting to play a content. */
	SMP_MRCP_DEVICE_STATUS_TRANSITIONING,
	SMP_MRCP_DEVICE_STATUS_PAUSED_PLAYBACK,										/**<  DMR playback is paused. */
	SMP_MRCP_DEVICE_NO_MEDIA_PRESENT
}SMP_MRCP_DEVICE_STATUS;

/**
* @brief Transport status of the renderer.
*/
	
typedef enum
{
	SMP_MRCP_TRANSPORT_STATUS_OK,													/**<  DMR play is stopped. */
	SMP_MRCP_TRANSPORT_STATUS_ERROR_OCCURRED
}SMP_MRCP_TRANSPORT_STATUS;

/************************************************************************************
*****************************Command Reponse related APIs****************************
************************************************************************************/

/**
* This function releases the UI response
*
* @param	actionName
*						[IN] action name for the request
* @param	CPInfo
*						[IN] request information
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @code

void MRCPDeviceStatusNotificationCallback(SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pEvent)
{
	SMPChar* pUDN = NULL;
	SMPChar* pServiceType = NULL;
	SMPChar* pStateVarName = NULL;
	SMPChar* pStateVarVal = NULL;
	SMPInt nNumberOfArgument;
	SMP_EVENT nEvent = SMP_DMR_NO_MEDIA_PRESENT;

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
			if ( pStateVarVal )
			{
				CString* pVarVal = new CString(pStateVarVal);

				if ( -1 < pVarVal->Find ( _T("TransportState") ) )
				{
					if ( -1 < pVarVal->Find( _T("PLAYING") ))
					{
						nEvent = SMP_DMR_PLAYING;
					}
					else if ( -1 < pVarVal->Find( _T("STOPPED") ))
					{
						nEvent = SMP_DMR_STOPPED;
					}
					else if ( -1 < pVarVal->Find( _T("PAUSED") ))
					{
						nEvent = SMP_DMR_PAUSED_PLAYBACK;
					}
					else if ( -1 < pVarVal->Find( _T("TRANSITIONING") ))
					{
						nEvent = SMP_DMR_TRANSITIONING;
					}
					playListView->ProcessRendererPlaybackEvent(nConnectionID,  nEvent, nErr, pEvent);
				}
				delete pVarVal;
			}
		}
		delete pVarName;
	}
	TRACE(_T("[Event] %s=%s\n"), pStateVarName, pStateVarVal);
	HSmpMRCPReleaseInfoResources ( pEvent );
}

* @endcode
*/ 
SMPBool  HSmpMRCPValidateInfo(IN const SMPChar *actionName, IN SMPRequest CPInfo);

/**
* This function allocate Request argument
*
* @return	The allocated Request argument
* @ingroup MRCPHelperFunc
* @code
void PlaybackSeek(SMPUint nProfileID, SMPChar* pRendererUDN, int currPos, void* context)
{
	SMPRequest CPRequest = NULL;
	CPRequest = HSmpMRCPAllocRequestResources();

	HSmpMRCPRQSetActionName (CPRequest, _T("Seek"));
	HSmpMRCPRQSetInstanceID(CPRequest, _T("0"));
	HSmpMRCPRQSetSeekUnit (CPRequest, _T("REL_TIME"));
	HSmpMRCPRQSetCurrPos(CPRequest, &currPos);

	SMPMRCPAVSeek(nProfileID, (SMPChar *)pRendererUDN, CPRequest, (void *)context);

	HSmpMRCPReleaseRequestResources ( CPRequest );
}
* @endcode
*/ 
	
SMPRequest  HSmpMRCPAllocRequestResources();

/**
* This function allocate Response argument
*
* @return	The allocated Response argument
* @ingroup MRCPHelperFunc
* @code
SMP_ERROR_CODE SMPMRCPGetDeviceList ( IN SMPInt nConnectionId, OUT SMPResponse *pResponse)
{
	SMPInt nErrorCode = DERR_NO_ERROR;
	SMPInt nNoOfDevice = 0;
	SMPUint nCount = 0;
	SMPResponse pGCPResponse = NULL;
	SMPChar* pUDN = NULL;
	SMPChar* pDeviceName = NULL;
	SMPChar* pDeviceType = NULL;

	nErrorCode = SMPGetDeviceList( nConnectionId, &pGCPResponse );

	if(nErrorCode == DERR_NO_ERROR)
	{
		*pResponse = HSmpMRCPAllocResponseResources();
		if(*pResponse == NULL)
		{
			HSmpCPFreeDeviceListResponse(pGCPResponse);
			return DERR_UNKNOWN;
		}

		HSmpCPGetNoOfDeviceFromResponse ( pGCPResponse, &nNoOfDevice );

		if(nNoOfDevice < 0)
		{
			HSmpCPFreeDeviceListResponse(pGCPResponse);
			return DERR_UNKNOWN;
		}

		HSmpMRCPCRSetActionName(*pResponse, _T("GetDeviceList"));
		HSmpMRCPCRSetNumberOfDevices(*pResponse, &nNoOfDevice);

		for( nCount = 0; nCount < (unsigned int)nNoOfDevice; nCount++ )
		{
			SMPAppList* pTmpDevice = NULL;
			pTmpDevice = (SMPAppList*)SMPListCreate();
			if(pTmpDevice == NULL)
			{
				HSmpCPFreeDeviceListResponse(pGCPResponse);
				return DERR_UNKNOWN;
			}

			HSmpCPGetDeviceInfoFromResponse(pGCPResponse, nCount, &pDeviceName, &pDeviceType, &pUDN);

			HSmpMRCPCRSetName(pTmpDevice, pDeviceName);
			HSmpMRCPCRSetType(pTmpDevice, pDeviceType);
			HSmpMRCPCRSetUDN(pTmpDevice, pUDN);

			HSmpMRCPCRSetDeviceInfomation(*pResponse, pTmpDevice);
		}

		HSmpCPFreeDeviceListResponse(pGCPResponse);

		return DERR_NO_ERROR;
	}
	return DERR_INVALID_PARAM;
}
* @endcode
*/ 
	
SMPResponse  HSmpMRCPAllocResponseResources();

/**
* This function allocate info resource argument
*
* @return	The allocated info resource argument
* @ingroup MRCPHelperFunc
* @code
SMPVoid MRCPGenericDeviceNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo)
{
	SMP_ERROR_CODE eRes = DERR_UNKNOWN;	
	SMPInfo pUIDeviceInfo = NULL;

	SMPString* pszActionName = NULL;

	SMPChar* pszCharDeviceName = NULL;			
	SMPChar* pszCharUDN = NULL;					
	SMPChar* pszCharDeviceType = NULL;			


	if(pInfo == NULL)
	{
		SMPPrintf("[MRCP] Invalid Device notification!!!, MRCPCPDeviceInfoNotificationCallback");
		return;
	}	

	eRes = HSmpValidateUIResponse(nEvent, pInfo);
	if(eRes != DERR_NO_ERROR)
	{
		SMPPrintf("[MRCP] Invalid Device information!!!, MRCPCPDeviceInfoNotificationCallback");
		HSmpCPFreeDeviceNotification(pInfo);
		return;
	}

	switch(nEvent)
	{
	case SMP_DEVICE_ADDED:
		pszActionName = new SMPString(_T("DMR_ADDED"));
		break;
	case SMP_DEVICE_REMOVED:
		pszActionName = new SMPString(_T("DMR_REMOVED"));
		break;
	default :
		SMPPrintf("[MRCP] Invalid Device notification!!!, MRCPCPDeviceInfoNotificationCallback");
		HSmpCPFreeDeviceNotification(pInfo);
		return;
	}

	pUIDeviceInfo = HSmpMRCPAllocInfoResources();
	if(pUIDeviceInfo == NULL)
	{
		if(pszActionName)
			delete pszActionName;
		SMPPrintf("[MRCP] Memory allocation Failed!!! pUIDeviceInfo, MRCPCPDeviceInfoNotificationCallback");
		HSmpCPFreeDeviceNotification(pInfo);
		return;
	}

	HSmpGetDeviceUDN(pInfo, &pszCharUDN);	
	HSmpGetDeviceType(pInfo, &pszCharDeviceType);
	HSmpGetDeviceName(pInfo, &pszCharDeviceName);

	if ( SMP_DEVICE_ADDED == nEvent )
	{
		if ( NULL == pszCharDeviceName ) 
		{
			SMPPrintf("[MRCP] Invalid Device Notification!!! UDN=%s,Type=%s,Name=%s, MRCPCPDeviceInfoNotificationCallback"
			, pszCharUDN?pszCharUDN:_T("NULL"), pszCharDeviceType?pszCharDeviceType:_T("NULL"), pszCharDeviceName?pszCharDeviceName:_T("NULL"));
			HSmpCPFreeDeviceNotification(pInfo);

			HSmpMRCPReleaseInfoResources ( pUIDeviceInfo );

			delete pszActionName;

			return;
		}
	}
	if(pszCharDeviceType == NULL ||
		pszCharUDN == NULL)
	{
		SMPPrintf("[MRCP] Invalid Device Notification!!! UDN=%s,Type=%s,Name=%s, MRCPCPDeviceInfoNotificationCallback"
			, pszCharUDN?pszCharUDN:_T("NULL"), pszCharDeviceType?pszCharDeviceType:_T("NULL"), pszCharDeviceName?pszCharDeviceName:_T("NULL"));

		HSmpMRCPReleaseInfoResources ( pUIDeviceInfo );
		delete pszActionName;
		HSmpCPFreeDeviceNotification(pInfo);
		return;
	}


	SMPChar* pTmpActionName = pszActionName->GetString();
	HSmpMRCPDISetActionName(pUIDeviceInfo, pTmpActionName);
	HSmpMRCPDISetDeviceUDN(pUIDeviceInfo, pszCharUDN);
	HSmpMRCPDISetDeviceType(pUIDeviceInfo, pszCharDeviceType);
	HSmpMRCPDISetDeviceName(pUIDeviceInfo, pszCharDeviceName);	

	if ( pszCharDeviceName )
		SMPPrintf(_T("[MRCP] DMS %s [%s],[%s]"), pszCharDeviceName, pszActionName->ReadString(), pszCharUDN);

	delete pszActionName;

	if(gpstSMPMRCPInit)
	{
		if(gpstSMPMRCPInit->fnDeviceNotify)
		{
			gpstSMPMRCPInit->fnDeviceNotify(nConnectionID, pTmpActionName, nErr, pUIDeviceInfo);
		}
	}

	if ( pTmpActionName )
		SMPMemFree(pTmpActionName) ; pTmpActionName = NULL ; 

	
	HSmpCPFreeDeviceNotification(pInfo);


	return;
}
* @endcode
*/ 
SMPInfo  HSmpMRCPAllocInfoResources();

/****************************************************************************/
/* Setter for Command Response, ReQuest, Device Interface, Event Interface  */
/****************************************************************************/

/**
* This function sets the instance ID in the Info list at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	input
*						[IN] value of the Instance ID
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocRequestResources
*/ 
SMP_ERROR_CODE  HSmpMRCPDISetInstanceID (IN SMPInfo pInfo, IN const SMPChar *input);

/**
* This function sets the instance ID in the Info list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Instance ID
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocRequestResources, HSmpMRCPRQSetVolume
*/
SMP_ERROR_CODE  HSmpMRCPRQSetInstanceID (IN SMPRequest CPRequest, IN const SMPChar *input);


/**
* This function sets the 'context' written in wide character in the Info list at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	input
*						[IN] value of the context. Only when it is written in wide character 
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocRequestResources
*/ 
SMP_ERROR_CODE  HSmpMRCPDISetTCharContext (IN SMPInfo pInfo, IN SMPChar *input);

/**
* This function sets the 'context' written in wide character in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	input
*						[IN] value of the context. Only when it is written in wide character 
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @code
SMPVoid MRCPGenericCommandResponseCallback( SMPInt nConnectionID,SMP_ERROR_CODE nErr, SMPResponse CPResponse)
{
	SMPChar* pActionName = NULL;
	SMPChar* pActionId = NULL;
	SMPString* pszActionName = NULL;
	SMPResponse plstAppCmdResponse = NULL;

// 	if(nErr != DERR_NO_ERROR)
// 	{
// 		SMPPrintf("[MRCP] Error!!!, MRCPGenericCommandResponseCallback");
// 		return;
// 	}	
	if(CPResponse == NULL)
	{
		SMPPrintf("[MRCP] Invalid Response!!!, MRCPGenericCommandResponseCallback");
		return;
	}	

	plstAppCmdResponse = HSmpMRCPAllocResponseResources();
	if(plstAppCmdResponse == NULL)
	{
		SMPPrintf(_T("[MRCP] Memory Allocation Error!!!, MRCPGenericCommandResponseCallback"));
		return;
	}

	HSmpCPGetActionNameFromResponse ( CPResponse, &pActionName );
	if(pActionName == NULL)
	{
		HSmpMRCPReleaseInfoResources(plstAppCmdResponse);
		SMPPrintf(_T("[MRCP] Action name is NULL!!!, MRCPGenericCommandResponseCallback"));
		return;
	}

	HSmpMRCPCRSetActionName(plstAppCmdResponse, pActionName);
	
	
	HSmpCPGetContextFromResponse ( CPResponse, (void**)&pActionId );
	HSmpMRCPCRSetTCharContext(plstAppCmdResponse, pActionId);
	
	if(nErr == DERR_NO_ERROR)
	{
		{
			SMPInt		nNoOfArg = 0;
			SMPInt		nCount = 0;
			SMPChar*	pArgName = NULL;
			SMPChar*	pArgValue = NULL;

			HSmpCPGetNoOfArgFromResponse ( CPResponse, &nNoOfArg );

			for ( nCount = 0; nCount < nNoOfArg; nCount++ )
			{
				HSmpCPGetArgDetailsFromResponse ( CPResponse, nCount, &pArgName, &pArgValue );
				if(pArgName)
				{
					HSmpMRCPCRSetArgument(plstAppCmdResponse, pArgName, pArgValue);
				}
			}
		}
	}

	if(gpstSMPMRCPInit)
	{
		if(gpstSMPMRCPInit->fnCommandResponse)
		{
			gpstSMPMRCPInit->fnCommandResponse(nConnectionID, pActionName, nErr, plstAppCmdResponse );
		}
	}

	if(nErr == DERR_NO_ERROR)
	{
		HSmpCPFreeResponseData (CPResponse);
	}
	else
	{
		HSmpCPFreeErrorResponseData(CPResponse);
	}
	return ;
}

*@endcode
*/
SMP_ERROR_CODE  HSmpMRCPCRSetTCharContext (IN SMPResponse CPResponse, IN SMPChar *input);


/**
* This function sets the Action name in the Info list at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	input
*						[IN] value of the Action name. \n
*							 SetAVTransportURI\n
*							 GetMute\n
*							 GetPositionInfo\n
*							 Play\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocInfoResources
*/ 
SMP_ERROR_CODE  HSmpMRCPDISetActionName (IN SMPInfo pInfo, IN const SMPChar *input);

/**
* This function sets the Action name in the Info list at ReQuest level.
*
* @param	CPRequest
*						[IN] Request list from stack to UI
* @param	input
*						[IN] value of the Action name. \n
*							 SetAVTransportURI\n
*							 GetMute\n
*							 GetPositionInfo\n
*							 Play\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocRequestResources , HSmpMRCPRQSetVolume
*/
SMP_ERROR_CODE  HSmpMRCPRQSetActionName (IN SMPRequest CPRequest, IN const SMPChar *input);

/**
* This function sets the Action name in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] Response list from stack to UI
* @param	input
*						[IN] value of the Action name. \n
*							 SetAVTransportURI\n
*							 GetMute\n
*							 GetPositionInfo\n
*							 Play\n 
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocResponseResources ,HSmpMRCPCmdGetStateVariable
*/
SMP_ERROR_CODE  HSmpMRCPCRSetActionName (IN SMPResponse CPResponse, IN const SMPChar *input);


/**
* This function sets the Device UDN in the Info list at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	input
*						[IN] value of the Device UDN. \n
*							 uuid:c6f8d5d4-b410-425b-ade0-3b3539bdae2b\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocInfoResources
*/ 
SMP_ERROR_CODE  HSmpMRCPDISetDeviceUDN (IN SMPInfo pInfo, IN SMPChar *input);

/**
* This function sets the Device UDN in the EventInfo list at Event Interface level.
*
* @param	pEventInfo
*						[IN] Event Info list from stack to UI
* @param	input
*						[IN] value of the Device UDN. \n
*							 uuid:c6f8d5d4-b410-425b-ade0-3b3539bdae2b\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPEISetServiceType
*/
SMP_ERROR_CODE  HSmpMRCPEISetDeviceUDN (IN SMPInfo pEventInfo, IN SMPChar *input);


/**
* This function sets the Device Type in the Info list at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	input
*						[IN] value of the Device Type.\n
*							 urn:schemas-upnp-org:device:MediaRenderer:1\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocInfoResources
*/ 
SMP_ERROR_CODE  HSmpMRCPDISetDeviceType (IN SMPInfo pInfo, IN SMPChar *input);


/**
* This function sets the Device name in the Info list at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	input
*						[IN] value of the Device name.\n
*							 Intel AV Renderer\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocInfoResources
*/ 
SMP_ERROR_CODE  HSmpMRCPDISetDeviceName (IN SMPInfo pInfo, IN SMPChar *input);

/**
* This function sets the Service type in the EventInfo list at Event Interface level.
*
* @param	pEventInfo
*						[IN] Event Info list from stack to UI
* @param	input
*						[IN] value of the Service type. \n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @code

SMPVoid MRCPGenericStatusNotificationCallback ( SMPInt nConnectionID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPInfo pInfo)
{

// 	if(nErr != DERR_NO_ERROR)
// 	{
// 		SMPPrintf("[MRCP] Error!!!, MRCPGenericStatusNotificationCallback");
// 		return;
// 	}	

	if(pInfo == NULL)
	{
		return;
	}

	if ( nEvent == SMP_EVENT_NOTIFICATION )
	{
		SMPChar* pServiceType = NULL;
		SMPChar* pUDN = NULL;
		SMPInt nNumberOfArg = 0;
		SMPChar* pStateVarName = NULL;
		SMPChar* pStateVarValue = NULL;

		HSmpCPGetUDNFromEvent(pInfo, &pUDN);
		HSmpCPGetServiceTypeFromEvent(pInfo, &pServiceType);
		HSmpCPGetNoOfStateVarFromEvent(pInfo, &nNumberOfArg);

		SMPInfo pUIEventInfo = NULL;

		pUIEventInfo = (SMPInfo)SMPListCreate();
		if(pUIEventInfo == NULL)
		{
			SMPPrintf("[MRCP] Memory allocation Failed!!! pUIDeviceInfo, MRCPCPDeviceInfoNotificationCallback");
			HSmpCPFreeEventData(pInfo);
			return;
		}

		HSmpMRCPEISetDeviceUDN(pUIEventInfo, pUDN);
		HSmpMRCPEISetServiceType(pUIEventInfo, pServiceType);
		HSmpMRCPEISetNumOfArgument(pUIEventInfo, &nNumberOfArg);

		for(int nCnt = 0; nCnt < nNumberOfArg; nCnt++)
		{
			SMPChar* pArgName = NULL;
			SMPChar* pArgValue = NULL;

			HSmpCPGetStateVarFromEvent(pInfo, nCnt, &pArgName, &pArgValue);
			HSmpMRCPEISetStateVariable(pUIEventInfo, pArgName, pArgValue);

			pArgName = NULL;
			pArgValue = NULL;
		}

		if(gpstSMPMRCPInit)
		{
			if(gpstSMPMRCPInit->fnEventNotify)
			{
				gpstSMPMRCPInit->fnEventNotify(nConnectionID, nErr, pUIEventInfo);
			}
		}

		HSmpCPFreeEventData(pInfo);
		//HSmpReleaseUIReponseData( nEvent, pInfo ) ;
	}
}

* @endcode
*/
SMP_ERROR_CODE  HSmpMRCPEISetServiceType (IN SMPInfo pEventInfo, IN SMPChar *input);


/**
* This function sets the volume value in the Info list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the volume
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @code
void GetRendererVolume(IN SMPUint gnMRCPProfileID ,IN SMPChar* pUdn, IN SMPVoid* context )
{
	SMPRequest CPRequest = NULL;
	CPRequest = HSmpMRCPAllocRequestResources();

	HSmpMRCPRQSetActionName (CPRequest, _T("GetVolume"));
	HSmpMRCPRQSetInstanceID(CPRequest, _T("0"));
	HSmpMRCPRQSetVolumeChannel(CPRequest, _T("Master"));
	SMPMRCPGetVolume(gnMRCPProfileID, pUdn, CPRequest, (void *)context);
	HSmpMRCPReleaseRequestResources ( CPRequest );
}

* @endcode
*/
SMP_ERROR_CODE  HSmpMRCPRQSetVolume (IN SMPRequest CPRequest, IN SMPInt *input);


/**
* This function sets the desired mute value in the Info list at Request level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	input
*						[IN] Value of the Desired Mute Either 0 or 1
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup 	MRCPHelperFunc
* @code

void SetMute(IN SMPUint gnMRCPProfileID ,IN SMPChar* pUdn, IN SMPVoid* context )
{
	SMPRequest CPRequest = NULL;
	CPRequest = HSmpMRCPAllocRequestResources();

	HSmpMRCPRQSetActionName (CPRequest, _T("SetMute"));
	HSmpMRCPRQSetInstanceID(CPRequest, _T("0"));
	HSmpMRCPRQSetVolumeChannel(CPRequest, _T("Master"));
	HSmpMRCPRQSetDesiredMute(CPRequest, _T("0"));
	
	SMPMRCPSetMute(gnMRCPProfileID, pUdn, CPRequest, (void *)context);

	HSmpMRCPReleaseRequestResources ( CPRequest );
}

* @endcode
*/

SMP_ERROR_CODE  HSmpMRCPRQSetDesiredMute(IN SMPRequest CPRequest, IN SMPChar *arg );

/**
* This function sets the Volume value in the Info list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the volume
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see  HSmpMRCPRQSetVolume
*/
SMP_ERROR_CODE  HSmpMRCPRQSetVolumeChannel (IN SMPRequest CPRequest, IN const SMPChar *input);


/**
* This function sets the Number of argument in the EventInfo list at Event Interface level.
*
* @param	pEventInfo
*						[IN] Event Info list from stack to UI
* @param	input
*						[IN] value of the How many arguments are in the pEventInfo list. \n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPEISetServiceType
*/
SMP_ERROR_CODE  HSmpMRCPEISetNumOfArgument (IN SMPInfo pEventInfo, IN SMPInt *input);

/**
* This function get the state variable value from the response list.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	pStateVarName
*						[out] value of the state variable name. \n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
*@code

SMP_ERROR_CODE SMPMRCPGetCurrentPlayingUri ( IN SMPUint nConnectionId ,IN SMPChar* pUdn, OUT SMPChar** pUriValue )
{
		SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPInt nActionID = 0;
	SMPRequest InputArgument = NULL;
	SMPResponse CPResponse = NULL;

	if(!pUdn)
	{
		return DERR_INVALID_PARAM;
	}

	InputArgument = HSmpCPAllocRequestResources();
	if(!InputArgument )
	{
		SMPPrintf("SMPMRCPGetCurrentPlayingUri Error ");
		return DERR_OUT_OF_MEMORY;
	}

	
	HSmpMRCPCRSetActionName (InputArgument, _T("GetMrCPStateVariable"));
	HSmpMRCPDISetStateVarName(InputArgument, _T("CurrentTrackURI"));

	nErrorCode =  SendSyncAction(  nConnectionId, pUdn,   InputArgument ,  _T("AVTransport"), _T("StateVariable"), &CPResponse);
	
	HSmpMRCPReleaseRequestResources(InputArgument);

	if( nErrorCode == DERR_NO_ERROR )
	{
		SMPChar *pStateVariableValue = NULL;
		HSmpMRCPCmdGetStateVariable  (CPResponse,  &pStateVariableValue);

		if(pStateVariableValue)
		{
			SMPString* pStrVarVal =  new SMPString(pStateVariableValue);
			*pUriValue = (SMPChar*)pStrVarVal->GetString();
			delete pStrVarVal;
		}
		if( DERR_NO_ERROR!=HSmpCPFreeStateVarResponseData(CPResponse))
		{
			SMPPrintf(("Create Job response not Released \n"));
			return DERR_INVALID_DATA;
		}
		return DERR_NO_ERROR;
	}

	SMPPrintf(("No Data Returned from Downlayer \n"));
	return DERR_INVALID_DATA;
}

*@endcode
*/

SMP_ERROR_CODE HSmpMRCPCmdGetStateVariable(IN SMPInfo pInfo,  OUT SMPChar** pStateVarName);

/**
* This function set the state variable value from the response list.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	input
*						[IN] value of the How many arguments are in the pEventInfo list. \n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCmdGetStateVariable
*/

SMP_ERROR_CODE  HSmpMRCPDISetStateVarName (IN SMPInfo pInfo, IN const SMPChar *input);

/**
* This function sets the exception type to the list.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Serial Number information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see 
*/
SMP_ERROR_CODE  HSmpMRCPEISetExceptionType (IN SMPInfo pInfo, IN SMPChar *input);

/**
* This function sets the exception value to the list.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Serial Number information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see 
*/
SMP_ERROR_CODE  HSmpMRCPEISetExceptionValue (IN SMPInfo pInfo, IN SMPChar *input);

/**
* This function sets the state variable's name and value in the EventInfo list at Event Interface level.
*
* @param	pEventInfo
*						[IN] Event Info list from stack to UI
* @param	pStateVarName
*						[IN] name of the state variable. \n
* @param	pStateVarVal
*						[IN] value of the state variable. \n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPEISetServiceType
*/
SMP_ERROR_CODE  HSmpMRCPEISetStateVariable(IN SMPInfo pEventInfo, IN SMPChar* pStateVarName, IN SMPChar* pStateVarVal);

/**
* This function sets the Action name and value in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] Response list from stack to UI
* @param	pActionName
*						[IN] name of the Action name. \n
* @param	pActionValue
*						[IN] value of the Action name. \n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetTCharContext
*/
SMP_ERROR_CODE  HSmpMRCPCRSetArgument(IN SMPResponse CPResponse, IN SMPChar* pActionName, IN SMPChar* pActionValue);


/**
* This function sets the Play speed in the Info list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the play speed (ex, 1 is normal, 2 is two times faster.
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @code
void PlaybackResume(SMPUint nProfileID, SMPChar* pRendererUDN, void* context)
{
	SMPInt playspeed = 1;
	SMPRequest CPRequest = NULL;
	CPRequest = HSmpMRCPAllocRequestResources();

	HSmpMRCPRQSetActionName (CPRequest, _T("Play"));
	HSmpMRCPRQSetInstanceID(CPRequest, _T("0"));
	HSmpMRCPRQSetPlaySpeed(CPRequest, &playspeed);
	SMPMRCPAVPlay(nProfileID, pRendererUDN, CPRequest, (void *)context);

	HSmpMRCPReleaseRequestResources (CPRequest);
}
*@endcode
*/
SMP_ERROR_CODE  HSmpMRCPRQSetPlaySpeed (IN SMPRequest CPRequest, IN SMPInt *input);


/**
* This function sets the Meta data in the Info list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of Meta data
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @code

void PlaybackPlayItem (SMPUint gnMRCPProfileID, SMPChar* pRendererUDN, PLAY_ITEM_INFO* pItem, SMPAny* context)
{
	SMPRequest CPRequest = NULL;
	SMPChar*	pMetadata = NULL;
	SMPRequest pRequest = NULL;
	SMPAppList* pResource = NULL;

	CPRequest = HSmpMRCPAllocRequestResources();
	pRequest = HSmpMRCPAllocRequestResources();

	HSmpMRCPRQSetObjectID(pRequest, pItem->pObjectId);
	HSmpMRCPRQSetObjectParentID(pRequest, pItem->pObjectParentId);
	HSmpMRCPRQSetObjectTitle(pRequest, pItem->pTitle);
	//HSmpMRCPRQSetObjectArtist(pRequest, _T("tester"));
	
	switch(pItem->nObjectType)
	{
	case 0 :
		/// "CONTAINER", "IMAGE", "AUDIO", "VIDEO", "UNKNOWN", "NOTSUPPORTED"
		HSmpMRCPRQSetObjectType(pRequest, _T("CONTAINER"));
		break;
	case 1 :
		HSmpMRCPRQSetObjectType(pRequest, _T("IMAGE"));
		break;
	case 2 :
		HSmpMRCPRQSetObjectType(pRequest, _T("VIDEO"));
		break;
	case 3 :
		HSmpMRCPRQSetObjectType(pRequest, _T("AUDIO"));
		break;
	default :
		HSmpMRCPRQSetObjectType(pRequest, _T("UNKNOWN"));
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
				HSmpMRCPRQSetObjectURI(pResource, pRI->pURI);
			}
			if(pRI->pTransport)
			{
				HSmpMRCPRQSeTransportProtocol(pResource, pRI->pTransport);
			}
			if(pRI->pMimetype)
			{
				HSmpMRCPRQSetObjectMimeType(pResource, pRI->pMimetype);
			}
			if(pRI->pSize)
			{
				HSmpMRCPRQSetObjectSize(pResource, pRI->pSize);
			}
			if(pRI->pResolution)
			{
				HSmpMRCPRQSetObjectResolution(pResource, pRI->pResolution);
			}
			if(pRI->nDuration > 0)
			{
				HSmpMRCPRQSetObjectDuration(pResource, pRI->nDuration);
			}
			if(pRI->p4thField)
			{
				HSmpMRCPRQSetObjectAdditionalProtocolInfo(pResource, pRI->p4thField);
			}
			HSmpMRCPRQAddObjectResource(pRequest, pResource);
		}
		pRI = NULL;
		pTemp = SMPListGetNextItem(pTemp);
		pRI = (RESOURCE_INFO*)SMPListGetCurrentItemData(pTemp);
	}

	HSmpMRCPRQSetObjectNumberOfResources(pRequest, nNumberOfRes);

	HSmpMRCPRQGetAVTransportURIMetadata(pRequest, &pMetadata);


	HSmpMRCPRQSetActionName (CPRequest, _T("SetAVTransportURI"));
	HSmpMRCPRQSetInstanceID(CPRequest, _T("0"));
	//HSmpMRCPRQSetMatchedURI(CPRequest, ( SMPChar* ) objectInfo->matchedURI->GetString()); // WSYOON 091119
	HSmpMRCPRQSetMatchedURI(CPRequest, ( SMPChar* ) pItem->pMatchedURI);
	HSmpMRCPRQSetMetaData(CPRequest, pMetadata);

	SMPMRCPSetAVTransportURI ( gnMRCPProfileID, pRendererUDN, CPRequest, (void *)context);

	HSmpMRCPReleaseRequestResources ( CPRequest );

	//HSmpReleaseUIReponseData( COMMAND_GETOBJECTINFO, pParamList);
}
*@endcode
*/
SMP_ERROR_CODE  HSmpMRCPRQSetMetaData (IN SMPRequest CPRequest, IN SMPChar *input);


/**
* This function sets the Current position in the Info list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Current position
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocRequestResources
*/
SMP_ERROR_CODE  HSmpMRCPRQSetCurrPos (IN SMPRequest CPRequest, IN SMPInt *input);


/**
* This function sets the Seek's unit value in the Info list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Seek' unit.\n
*							 REL_TIME\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocRequestResources
*/
SMP_ERROR_CODE  HSmpMRCPRQSetSeekUnit (IN SMPRequest CPRequest, IN const SMPChar *input);


/**
* This function sets the Matched URI in the Info list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Matched URI
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPRQSetMetaData
*/
SMP_ERROR_CODE  HSmpMRCPRQSetMatchedURI (IN SMPRequest CPRequest, IN SMPChar *input);


/****************************************************************************/
/* Getter for Command Response, ReQuest, Device Interface, Event Interface  */
/****************************************************************************/

/**
* This function gets the value of the 'context' written in wide character in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the context. Only when it is written in wide character
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @code
void StoreRendererProtocolInfo ( SMPUint nProfileID, SMPChar* nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList )
{
	SMPChar* pTagValue = NULL;
	SMPChar* DmrUdn = NULL;

	HSmpMRCPCRGetTCharContext (pParamList, &DmrUdn);
	HSmpMRCPCRGetSinkProtocolInfo (pParamList, &pTagValue);

	if ( pTagValue )
	{
		SMPMRCPstoreRendererProtocolInfo( pTagValue, DmrUdn );
	}
}
*@endcode
*/
SMP_ERROR_CODE  HSmpMRCPCRGetTCharContext (IN SMPResponse CPResponse, OUT SMPChar **output);


/**
* This function gets the value of the  Action name in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Action name. \n
*							 SetAVTransportURI\n
*							 GetMute\n
*							 GetPositionInfo\n
*							 Play\n 
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @see HSmpMRCPCRGetTCharContext
* @ingroup MRCPHelperFunc
*/
SMP_ERROR_CODE  HSmpMRCPCRGetActionName (IN SMPResponse CPResponse, OUT SMPChar **output);

		 	
/**
* This function gets the Device UDN in the Info list at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	output
*						[OUT] value of the Device UDN. \n
*							 uuid:c6f8d5d4-b410-425b-ade0-3b3539bdae2b\n				 	
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @see HSmpMRCPValidateInfo  
* @ingroup MRCPHelperFunc
* @see HSmpMRCPValidateInfo
*/
SMP_ERROR_CODE  HSmpMRCPDIGetDeviceUDN(IN SMPInfo pInfo, OUT SMPChar** output);


/**
* This function gets the Device UDN in the Request list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	output
*						[OUT] value of the Device UDN. \n
*							 uuid:c6f8d5d4-b410-425b-ade0-3b3539bdae2b\n			 	
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @code

void RendererListView::ProcessRendererNotification(int nProfileID, SMPChar* nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	CString* newDmrName = NULL;
	CString* newDmrUdn = NULL;

	SMPChar* dmrName;
	SMPChar* dmrUdn;

	//if(DERR_NO_ERROR !=HSmpValidateUIResponse(nEvent, pParamList))
	//{
	//	return;
	//}


	if(nErr != DERR_NO_ERROR)
	{
		TRACE(_T("[GUI] Renderer event error !\n"));
		//goto END;
	}

	if(!pParamList )
	{
		return;
	}

	HSmpMRCPRQGetDeviceUDN(pParamList, &dmrUdn);

	newDmrUdn = new CString(dmrUdn);

	if(!(_wcsnicmp(nEvent, _T("DMR_ADDED"), wcslen(_T("DMR_ADDED")))))
	{
		HSmpMRCPRQGetDeviceName(pParamList, &dmrName);
		newDmrName = new CString(dmrName);
		SMPChar* context = NULL;

		context = (SMPChar*)malloc(sizeof(SMPChar)*128);
		wcscpy(context, dmrUdn);

		AddRenderer(newDmrName, newDmrUdn);

		SMPMRCPSubscribeDevice ( gnMRCPProfileID, dmrUdn );
		GetRendererProtocolInfo(gnMRCPProfileID, dmrUdn, context);

		delete newDmrName; //Added : jithu-klockwrks

	}
	else if(!(_wcsnicmp(nEvent, _T("DMR_REMOVED"), wcslen(_T("DMR_REMOVED")))))
	{
		SMPMRCPdeleteRendererProtocolInfo( dmrUdn );
		DeleteRenderer(newDmrUdn);
	}
	delete newDmrUdn;
//	HSmpReleaseUIReponseData(nEvent, pParamList);
}

*@endcode
*/
SMP_ERROR_CODE  HSmpMRCPRQGetDeviceUDN(IN SMPRequest CPRequest, OUT SMPChar** output);

/**
* This function gets the Device UDN in the Request list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	output
*						[OUT] value of the Device UDN. \n
*							 uuid:c6f8d5d4-b410-425b-ade0-3b3539bdae2b\n			 	
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocResponseResources
*/
SMP_ERROR_CODE HSmpMRCPCRGetDeviceUDN(SMPRequest CPRequest, OUT SMPChar** output);
/**
* This function gets the Device type in the Request list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	output
*						[OUT] value of the Device type. \n
*							 urn:schemas-upnp-org:device:MediaRenderer:1\n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocResponseResources
*/
SMP_ERROR_CODE  HSmpMRCPRQGetDeviceType(IN SMPRequest CPRequest, OUT SMPChar** output);


/**
* This function gets the Device name in the Request list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	output
*						[OUT] value of the Device name. \n
*							 Intel AV Renderer\n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPRQGetDeviceUDN
*/
SMP_ERROR_CODE  HSmpMRCPRQGetDeviceName(IN SMPRequest CPRequest,  OUT SMPChar** output);


/**
* This function gets the Service type in the Info list at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	output
*						[OUT] value of the Service type. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @see HSmpMRCPValidateInfo  
* @ingroup MRCPHelperFunc
* @see  HSmpMRCPValidateInfo 
*/
SMP_ERROR_CODE  HSmpMRCPDIGetServiceType(IN SMPInfo pInfo, OUT SMPChar** output);


/**
* This function gets the volume value in the Request list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	output
*						[OUT] value of the volume. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @code

void PlayListView::ProcessGetVolumeResponse(int nProfileID, SMPChar* nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{

	SMPInt npVolume = -1;

	HSmpMRCPRQGetVolume( pParamList, &npVolume);

	int nVolume = npVolume;

	CString* rendererUdn = rendererListView->ReadSelectedRendererUdn();

	if(GetVolumeCommandState() == PLUS_COMMAND)
	{
		nVolume = nVolume + 1;
	}
	else if(GetVolumeCommandState() == MINUS_COMMAND)
	{
		if(nVolume < 1)
			nVolume = 0;
		else
			nVolume = nVolume - 1;
	}

	SetRendererMasterVolume(gnMRCPProfileID, (SMPChar *)rendererUdn->GetString(), nVolume, (void*)(_T("SetVolumeAction")));
}
* @endcode
*/
SMP_ERROR_CODE  HSmpMRCPRQGetVolume(IN SMPRequest CPRequest, OUT SMPInt* output);


/**
* This function gets the state variable's name and value in the Info list using index at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	nIndex
*						[IN] value of the index to distinguish the state variable. \n
* @param	pStateVarName
*						[OUT] name of the state variable. \n
* @param	pStateVarVal
*						[OUT] value of the state variable. \n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @see HSmpMRCPValidateInfo  
* @ingroup MRCPHelperFunc
*/
SMP_ERROR_CODE  HSmpMRCPDIGetStateVariable(IN SMPInfo pInfo, IN SMPUint nIndex, OUT SMPChar** pStateVarName, OUT SMPChar** pStateVarVal);


/**
* This function gets the Number of arguments in the Info list at Device Interface level.
*
* @param	pInfo
*						[IN] Info list from stack to UI
* @param	output
*						[OUT] number of arguements. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @see HSmpMRCPValidateInfo  
* @ingroup MRCPHelperFunc
*/
SMP_ERROR_CODE  HSmpMRCPDIGetNumOfArgument(IN SMPInfo pInfo, OUT SMPInt* output);


/**
* This function gets the value of the Sink's protocol Info in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the protocol information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRGetTCharContext
*/
SMP_ERROR_CODE  HSmpMRCPCRGetSinkProtocolInfo (IN SMPResponse CPResponse, OUT SMPChar **output);


/**
* This function gets the Transport information value in the Request list at ReQuest level.
*
* @param	CPRequest
*						[IN] request list from UI to stack
* @param	eTransportState
*						[OUT] value of the transport state. \n
*							  STOPPED.\n
*							  PLAYING.\n
*							  TRANSITIONING.\n
*							  PAUSED_PLAYBACK.\n
*							  NO_MEDIA_PRESENT.\n
*								
* @param	eTransportStatus
*						[OUT] value of the transport status. \n
*							  OK.\n
*							  ERROR_OCCURRED.\n
* @param	piCurrentSpeed
*						[OUT] value of the current speed. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @code

void PlayListView::ProcessPlaybackCommandResponse(int nProfileID, TCHAR* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{
	PLAY_ITEM_INFO	 *objectInfo = NULL ;
	CDmcUiDoc* tempDoc = NULL ;
	SMPChar*	pMetadata = NULL;
	SMPRequest CPRequest = NULL;


	if(!((_wcsnicmp(pActionname, _T("SetAVTransportURI"), wcslen(_T("SetAVTransportURI"))))))
	{
		TRACE(_T("[GUI] ***SET AVT URI response is received.!!\n"));

		KillTimer(TIMER_ID_SETAVTURI); //sg for No response

		int playspeed = 1;
		CPRequest = HSmpMRCPAllocRequestResources();

		HSmpMRCPRQSetActionName (CPRequest, _T("Play"));
		HSmpMRCPRQSetInstanceID(CPRequest, _T("0"));
		HSmpMRCPRQSetPlaySpeed(CPRequest, &playspeed);
		SMPMRCPAVPlay(gnMRCPProfileID,( SMPChar* ) rendererUdn->GetString(), CPRequest, (void *)(_T("SetAVTSAction")));
		SetTimer(TIMER_ID_PLAY, TIMER_INTERVAL_COMMNAD_RESPONSE, NULL);
	}
	else if(!((_wcsnicmp(pActionname, _T("Play"), wcslen(_T("Play"))))))
	{
		TRACE(_T("[GUI] ***PLAY response is received.!!\n"));
		rendererState = PLAYING;
		KillTimer(TIMER_ID_PLAY); //sg for No response
	}
	else if(!((_wcsnicmp(pActionname, _T("Stop"), wcslen(_T("Stop"))))))
	{
		TRACE(_T("[GUI] ***STOP response is received.!!\n"));
		rendererState = STOPPED;
		KillTimer(TIMER_ID_STOP); //sg for No response
	}
	else if(!((_wcsnicmp(pActionname, _T("Pause"), wcslen(_T("Pause"))))))
	{
		TRACE(_T("[GUI] ***PAUSE response is received.!!\n"));
		rendererState = PAUSED;
		KillTimer(TIMER_ID_PAUSE); //sg for No response
	}
	else if(!((_wcsnicmp(pActionname, _T("Resume"), wcslen(_T("Resume"))))))
	{
		TRACE(_T("[GUI] ***RESUME response is received.!!\n"));
		rendererState = PLAYING;
	}
	else if(!((_wcsnicmp(pActionname, _T("Seek"), wcslen(_T("Seek"))))))
	{
		TRACE(_T("[GUI] ***SEEK response is received.!!\n"));
	}
	else if(!((_wcsnicmp(pActionname, _T("GetTransportInfo"), wcslen(_T("GetTransportInfo"))))))
	{
		SMP_MRCP_DEVICE_STATUS eTransportState ;
		SMP_MRCP_TRANSPORT_STATUS eTransportStatus ;
		SMPInt piCurrentSpeed  = 0 ;

		if( nErr != DERR_NO_ERROR )
		{
			TRACE(_T("[GUI] ***GetTransportInfo Action returned error.!!\n"));
			return ;
		}

		HSmpMRCPRQGetTransportInfo(pParamList, &eTransportState,  &eTransportStatus, &piCurrentSpeed  ) ;
		rendererState = (PLAYBACK_STATE)eTransportState ;

		TRACE(_T("[GUI] ***GETSTATE response [ %d ] is received.!!\n"), rendererState );
	}
}

* @endcode
*/
SMP_ERROR_CODE  HSmpMRCPRQGetTransportInfo(IN SMPRequest CPRequest, OUT SMP_MRCP_DEVICE_STATUS* eTransportState,  OUT SMP_MRCP_TRANSPORT_STATUS* eTransportStatus, OUT SMPInt* piCurrentSpeed  );

/**
* This function gets the value of the TrackDuration Info in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the TrackDuration information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
*@code 

void PlayListView::ProcessGetPositionInfoResponse(int nProfileID, SMPChar* nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{
	SMPInt nPlayPosition = -1;
	SMPInt nDuration = -1;


	HSmpMRCPCRGetTrackDuration(pParamList, &nDuration);
	HSmpMRCPCRGetRelTime(pParamList, &nPlayPosition);

	unsigned int duration = nDuration/1000;
	unsigned int currPos = nPlayPosition/1000;

	if(isProgressrangeSet == FALSE)
	{
		if(duration > 0)
		{
			progressSliderCtrl.SetRange(0, duration);
			isProgressrangeSet = TRUE;
		}
		CurrentPosCtrl.SetWindowText(_T("00:00:00"));
		totalDurationCtrl.SetWindowText(_T("00:00:00"));
		progressSliderCtrl.SetPos(0);
	}
	else
		progressSliderCtrl.SetPos(currPos);
	}
	}
*@endcode
*/
SMP_ERROR_CODE  HSmpMRCPCRGetTrackDuration(IN SMPResponse CPResponse, OUT SMPInt* output);

/**
* This function gets the value of the Get RelTime Info in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the RelTime information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRGetTrackDuration 
*/
SMP_ERROR_CODE  HSmpMRCPCRGetRelTime(IN SMPResponse CPResponse, OUT SMPInt* output);

/**
* This function sets the Number Of Devices value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Number Of Devices.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocResponseResources
*/
SMP_ERROR_CODE  HSmpMRCPCRSetNumberOfDevices (IN SMPResponse CPResponse, IN SMPInt *input);

/**
* This function sets the Set Name value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Set Name.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocResponseResources
*/
SMP_ERROR_CODE  HSmpMRCPCRSetName (IN SMPResponse CPResponse, IN SMPChar *input);

/**
* This function sets the Set Type value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Set Type.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocResponseResources
*/
SMP_ERROR_CODE  HSmpMRCPCRSetType (IN SMPResponse CPResponse, IN SMPChar *input);

/**
* This function sets the Set UDN value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Set UDN.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocResponseResources
*/
SMP_ERROR_CODE  HSmpMRCPCRSetUDN (IN SMPResponse CPResponse, IN SMPChar *input);

/**
* This function sets the Device Infomation value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Device Infomation.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocResponseResources
*/
SMP_ERROR_CODE  HSmpMRCPCRSetDeviceInfomation (IN SMPResponse CPResponse, IN SMPVoid *input);

/**
* This function gets the Number Of Devices value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	output
*						[IN] value of the Number Of Devices.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
*@code

void RendererListView::ProcessDmrlistResponse(int nProfileID, SMP_EVENT nEvent, SMP_ERROR_CODE nErr, SMPAppList* pParamList)
{


	int itemIndex = rendererListCtrl.GetItemCount();

	SMPInt nDeviceCount;
	HSmpMRCPCRGetNumberOfDevices(pParamList, &nDeviceCount);
	for(int ii = 1; ii <= nDeviceCount ; ii++)
	{
		SMPChar* pDeviceName = NULL;
		SMPChar* pDeviceUDN = NULL;

		HSmpMRCPCRGetNameFromDeviceInfo(pParamList, ii, &pDeviceName); //sg changed for change in stack

		HSmpMRCPCRGetUDNFromDeviceInfo(pParamList, ii, &pDeviceUDN);

		itemIndex = itemIndex + 1;

		CString *dmrUdn = new CString(pDeviceUDN);

		if( 0 == dmrUdn->Compare(ReadSelectedRendererUdn()->GetString()) )
		{
			TRACE(_T(" ++ Selected DMR\n"));
			rendererListCtrl.InsertItem(LVIF_TEXT | LVIF_PARAM | LVIF_IMAGE, itemIndex, pDeviceName, NULL, NULL, 1, (LPARAM)dmrUdn);
		}
		else
			rendererListCtrl.InsertItem(LVIF_TEXT | LVIF_PARAM | LVIF_IMAGE, itemIndex, pDeviceName, NULL, NULL, 0, (LPARAM)dmrUdn);

	}
}
*@endcode
*/
SMP_ERROR_CODE  HSmpMRCPCRGetNumberOfDevices (IN SMPResponse CPResponse, OUT SMPInt *output);

/**
* DO NOT USE IN APPLICATION SIDE!!!
*/ 
SMP_ERROR_CODE  HSmpMRCPCRGetNameFromDeviceInfo(IN SMPResponse CPResponse, IN SMPUint nFirstListIndex, OUT SMPChar** pArgValue );

/**
* DO NOT USE IN APPLICATION SIDE!!!
*/ 
SMP_ERROR_CODE  HSmpMRCPCRGetTypeFromDeviceInfo(IN SMPResponse CPResponse, IN SMPUint nFirstListIndex, OUT SMPChar** pArgValue );

/**
* DO NOT USE IN APPLICATION SIDE!!!
*/ 
SMP_ERROR_CODE  HSmpMRCPCRGetUDNFromDeviceInfo(IN SMPResponse CPRequest, IN SMPUint nFirstListIndex, OUT SMPChar** pArgValue );

/**
* This function sets the IP Address value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the IP Address.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @code

SMP_ERROR_CODE SMPMRCPGetDeviceInfo ( IN SMPInt nConnectionId, IN SMPChar *pUDN, OUT SMPResponse *pResponse)
{
	SMPResponse pGCPResponse = NULL;
	SMPInt		  nErrorCode 	= DERR_NO_ERROR;
	SMPResponse   pReponse 		= NULL;
	SMPChar*      ppUDN 			= NULL;
	SMPChar*      pDeviceName = NULL;
	SMPChar*      pDeviceType = NULL;
	SMPChar*      pDeviceIPAddress = NULL;
	SMPChar*      pDeviceManufacName = NULL;
	SMPChar*      pModelName = NULL;
	SMPChar*      pModelNo = NULL;
	SMPChar*      pSerialNo = NULL;

	SMPAppList*	  pIconList = NULL;
	DEVICE_ICON_INFO_T* tempIcon = NULL;

	nErrorCode = SMPGetDeviceInfo( nConnectionId, pUDN, &pGCPResponse );

	if(nErrorCode == DERR_NO_ERROR)
	{
		*pResponse = HSmpMRCPAllocResponseResources();
		if(*pResponse != NULL)
		{
			HSmpCPGetUDNFromDetailDeviceInfo(pGCPResponse, &ppUDN);
			HSmpCPGetDeviceNameFromDetailDeviceInfo(pGCPResponse, &pDeviceName);
			HSmpCPGetDeviceTypeFromDetailDeviceInfo(pGCPResponse, &pDeviceType);

			HSmpCPGetIPAddressFromDetailDeviceInfo(pGCPResponse, &pDeviceIPAddress);
			HSmpCPGetManufacNameFromDetailDeviceInfo(pGCPResponse, &pDeviceManufacName);
			HSmpCPGetModelNameFromDetailDeviceInfo(pGCPResponse, &pModelName);
			HSmpCPGetModelNoFromDetailDeviceInfo(pGCPResponse, &pModelNo);
			HSmpCPGetSerialNoFromDetailDeviceInfo(pGCPResponse, &pSerialNo);

			HSmpMRCPCRSetActionName(*pResponse, _T("GetDeviceInfo"));
			HSmpMRCPCRSetName(*pResponse, pDeviceName);
			HSmpMRCPCRSetType(*pResponse, pDeviceType);
			HSmpMRCPCRSetUDN(*pResponse, ppUDN);

			HSmpMRCPCRSetIPAddress(*pResponse, pDeviceIPAddress);
			HSmpMRCPCRSetManufacturer(*pResponse, pDeviceManufacName);
			HSmpMRCPCRSetModelName(*pResponse, pModelName);
			HSmpMRCPCRSetModelNumber(*pResponse, pModelNo);
			HSmpMRCPCRSetSerialNumber(*pResponse, pSerialNo);

			SMPInt nCount = 0;
			HSmpCPGetNoOfIconsFromDetailDeviceInfo ( pGCPResponse, &nCount);
			if(nCount > 0 )
			{
				SMPAppList* tempIconList = NULL;
				HSmpCPGetIconListFromDetailDeviceInfo(pGCPResponse, &tempIconList);
				HSmpMRCPCRSetIconList(*pResponse, (SMPAny*)tempIconList);
			}

			HSmpCPFreeDeviceInfoResponse ( pGCPResponse );

			return DERR_NO_ERROR;
		}
	}
	return DERR_INVALID_PARAM;
}
* @endcode
*/
SMP_ERROR_CODE  HSmpMRCPCRSetIPAddress (IN SMPResponse CPResponse, IN SMPChar *input);

/**
* This function sets the Manufacturer value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Manufacturer.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetIPAddress
*/
SMP_ERROR_CODE  HSmpMRCPCRSetManufacturer (IN SMPResponse CPResponse, IN SMPChar *input);

/**
* This function sets the Model Name value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Model Name.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetIPAddress
*/
SMP_ERROR_CODE  HSmpMRCPCRSetModelName (IN SMPResponse CPResponse, IN SMPChar *input);

/**
* This function sets the Model Number value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Model Number.\n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetIPAddress
*/
SMP_ERROR_CODE  HSmpMRCPCRSetModelNumber (IN SMPResponse CPResponse, IN SMPChar *input);

/**
* This function sets the Serial Number in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the Serial Number.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetIPAddress
*/
SMP_ERROR_CODE  HSmpMRCPCRSetSerialNumber (IN SMPResponse CPResponse, IN SMPChar *input);

/**
* This function sets the  Icon List value in the Info list at ReQuest level.
*
* @param	CPResponse
*						[IN] request list from UI to stack
* @param	input
*						[IN] value of the IconList.\n
*				 	
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack. \n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetIPAddress
*/
SMP_ERROR_CODE  HSmpMRCPCRSetIconList (IN SMPResponse CPResponse, IN SMPVoid *input);

/**
* This function gets the value of the Device Name Info in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Device Name Information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRGetNumberOfDevices
*/
SMP_ERROR_CODE HSmpMRCPCRGetName(IN SMPResponse CPResponse,  OUT SMPChar** output);

/**
* This function gets the value of the IP Address Info in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the IP Address information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @code


BOOL ValidateIPaddressForPlayback(int nMRCPProfileID, SMPChar* pRendererUDN, SMPChar*	pResourceURI)
{
	SMPAppList* pParamList = NULL ;
	SMPChar* pRendererIPAddr = NULL ;
	SMPChar* pServerIPAddr = NULL ;

	if(!pResourceURI)
		return FALSE;


	SMPMRCPGetDeviceInfo(nMRCPProfileID, (SMPChar *) pRendererUDN, &pParamList) ;
	if( pParamList == NULL )
		return FALSE ;
	// get the DMR IP address
	HSmpMRCPCRGetIPAddress(pParamList, &pRendererIPAddr ) ;
	if(!pRendererIPAddr)
	{
		HSmpMRCPReleaseRequestResources (pParamList);
		return FALSE ;
	}


	SMPChar* pTempURI = NULL;
	pTempURI = (SMPChar*)_wcsdup(pResourceURI) ;
	if(!pTempURI)
	{
		free(pTempURI);
		HSmpMRCPReleaseRequestResources (pParamList);
		return FALSE ;
	}
	SMPChar* pIndicator = NULL ;


	pIndicator = wcstok(pTempURI, _T("//") );
	if( !pIndicator )
	{
		free(pTempURI);
		HSmpMRCPReleaseRequestResources (pParamList);
		return FALSE ;
	}

	pIndicator = wcstok(NULL, _T(":") );
	if( !pIndicator )
	{
		free(pTempURI);
		HSmpMRCPReleaseRequestResources (pParamList);
		return FALSE ;
	}
	pIndicator++ ;

	SMPChar* pDot = wcsrchr(pIndicator, '.') ;
	if(!pDot)
	{
		free(pTempURI);
		HSmpMRCPReleaseRequestResources (pParamList);
		return FALSE ;
	}

	pServerIPAddr = pIndicator;


	SMPChar* pNICIPforServer = SMPUtilGetInterfaceIPAddress(pServerIPAddr);
	free(pTempURI);
	if(!pNICIPforServer)
	{
		HSmpMRCPReleaseRequestResources (pParamList);
		return FALSE ;
	}


	SMPChar* pNICIPforRenderer = SMPUtilGetInterfaceIPAddress(pRendererIPAddr);

	HSmpMRCPReleaseRequestResources (pParamList);

	if(!pNICIPforRenderer)
		return FALSE ;


	if(wcscmp(pNICIPforRenderer, pNICIPforServer) == 0)
	{
		free(pNICIPforRenderer);
		free(pNICIPforServer);
		return TRUE;
	}

	free(pNICIPforRenderer);
	free(pNICIPforServer);
	return FALSE;
}

*@endcode
*/
SMP_ERROR_CODE  HSmpMRCPCRGetIPAddress(IN SMPResponse CPResponse,  OUT SMPChar** output);

/**
* This function gets the value of the Manufacturer Info in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Manufacturer information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetIPAddress
*/
SMP_ERROR_CODE  HSmpMRCPCRGetManufacturer(IN SMPResponse CPResponse,  OUT SMPChar** output);

/**
* This function gets the value of theModel Name Info in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Model Name information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetIPAddress
*/
SMP_ERROR_CODE  HSmpMRCPCRGetModelName(IN SMPResponse CPResponse,  OUT SMPChar** output);

/**
* This function gets the value of the Model Number information in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Model Number information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetIPAddress
*/
SMP_ERROR_CODE  HSmpMRCPCRGetModelNumber(IN SMPResponse CPResponse,  OUT SMPChar** output);

/**
* This function gets the value of the Serial Number Info in the Response list at Command Response level.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Serial Number information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPCRSetIPAddress
*/
SMP_ERROR_CODE  HSmpMRCPCRGetSerialNumber(IN SMPResponse CPResponse,  OUT SMPChar** output);

#if 1 /* WSYOON 091228 */
/**
	* This function gets no of device icons
	*
	* @param	pResponse
	*						[IN] response list from stack to UI
	* @param	pNumberOfIcons
	*						[OUT] No of Icons in the response
	*
	* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
	* @ingroup MRCPHelperFunc
	* @see HSmpMRCPCRSetIPAddress
	*/ 
SMP_ERROR_CODE HSmpMRCPCRGetNumOfDeviceIcons(IN SMPResponse pResponse, OUT SMPInt *pNumberOfIcons);

/**
* This function gets the value of the exception type Info in the Response list.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Serial Number information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see 
*/
SMP_ERROR_CODE  HSmpMRCPEIGetExceptionType (IN SMPInfo pInfo, OUT SMPChar **output);

/**
* This function gets the value of the exception value Info in the Response list.
*
* @param	CPResponse
*						[IN] response list from stack to UI
* @param	output
*						[OUT] value of the Serial Number information of sink. \n
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see 
*/
SMP_ERROR_CODE  HSmpMRCPEIGetExceptionValue (IN SMPInfo pInfo, OUT SMPChar **output);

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
	* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
	* @ingroup MRCPHelperFunc
	* @see HSmpMRCPCRSetIPAddress
	*/ 
	
SMP_ERROR_CODE HSmpMRCPCRGetDeviceIconInfo(IN SMPResponse pResponse, IN SMPInt nIndex,
										   OUT SMPChar**	pMimeType, 
										   OUT SMPChar**	pIconWidth,
										   OUT SMPChar**	pIconHeight,
										   OUT SMPChar**	pIconDepth,
										   OUT SMPChar**	pIconUrl
										   );
#endif /* WSYOON 091228 */

/**
* This function releases the UI response
*
* @param	pCPResponse
*						[IN] response list from stack to UI
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
*/
SMP_ERROR_CODE  HSmpMRCPReleaseResponseResources (IN SMPResponse pCPResponse);

/**
* This function releases the UI response
*
* @param	pInfo
*						[IN] pInfo list from stack to UI
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @see HSmpMRCPValidateInfo  
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocInfoResources
*/
SMP_ERROR_CODE  HSmpMRCPReleaseInfoResources (IN SMPInfo pInfo);

/**
* This function releases the UI response
*
* @param	pCPRequest
*						[IN] request list from stack to UI
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
* @see HSmpMRCPAllocRequestResources ,HSmpMRCPRQSetVolume
*/
SMP_ERROR_CODE  HSmpMRCPReleaseRequestResources (IN SMPRequest pCPRequest);
/**
* This function get the protocol info by given index value 
*
* @param	pUIResponse
*						[IN] request list from stack to UI
* @param	nIndex
*						[IN] index of the renderer in the received response
* @param	pProtocolInfo
*						[IN] protocol info for the given index renderer
*
* @return	This function returns SMP_ERROR_CODE for use by MRCP Stack
* @ingroup MRCPHelperFunc
*/
SMP_ERROR_CODE  HSmpMRCPGetProtocolInfoByIndex(IN SMPResponse pUIResponse, IN SMPInt nIndex, OUT SMPChar** pProtocolInfo) ;

#ifdef __cplusplus
	}
#endif
#endif //MRCP_HELPER_

