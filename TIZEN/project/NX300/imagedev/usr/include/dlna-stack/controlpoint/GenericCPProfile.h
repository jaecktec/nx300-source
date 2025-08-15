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
* @file		GenericCPProfile.h
* @brief		This file has class declaration, defines and typedefs of GenericCPProfile.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef GENERICCPPROFILE_H
#define GENERICCPPROFILE_H

/* Header files included */
#include "SMPType.h"
#include "SMPString.h"
#include "CPProfile.h"
#include "UPnPCPDevice.h"
#include "SMPAppInterface.h"
#include "SMPStructure.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"

typedef struct
{
	SMPAny*		pContext;
	SMPString*		actionName;
	HSMPSocket	socketfd;
	HSMPTimer		hTimerID; 	/* Action timer id */
}stSocketMapping;

typedef enum
{
	CP_DEVICE_NOTIFICATION,
	CP_DEVICE_STATUS_NOTIFICATION,
	CP_COMMAND_RESPONSE_NOTIFICATION,
	CP_EXCEPTION_NOTIFICATION
}eCPEventType;


/**
* @brief GenericCPProfile
*
* This class provides the handling of the Generic control point.
*
*/


// edward 2012.08.13 code fix for porting from D3 to linux
//class GenericCPProfile : public CPProfile, private SMPUncopyable
class GenericCPProfile : public CPProfile
{

public:
    /**
	*    GenericCPProfile Constructor
	*
	* @param	path
	*				[INCONST] GenericCPProfile's device profile file path.
	*
	* @param	callback
	*				[INCONST] Application's notification/request receive callback.
	*
	* @return	None
	* @see
	* @remark	None
	*
	* @ingroup GenericCPProfile
	*
	*/
	GenericCPProfile ( );

	SMPUint InitGenericCPProfile(INCONST SMPString* path, INCONST SMP_INIT_T* callback );

    /**
	*    GenericCPProfile Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	* @ingroup GenericCPProfile
	*
	*/
	~GenericCPProfile ( SMPVoid );


public:

	/**
	* This function initializes GenericCPProfile classe.
	*
	* @param 	None
	* @return	SMPUint : CORE_SUCCESS or Error code
	* @remark	None
	* @ingroup 	GenericCPProfile
	* @code
	* @endcode
	*
	*/
	SMPUint Initialize ( SMPVoid );

	/**
	* This function terminate GenericCPProfile classe.
	*
	* @param 	None
	* @return	SMPUint : CORE_SUCCESS or Error code
	* @remark	None
	* @ingroup 	GenericCPProfile
	* @code
	* @endcode
	*
	*/
	SMPVoid Terminate ( SMPVoid );

    /**
	*  This function returns the decription of the GenericCPProfile profile.
	*
	* @return	Pointer of SMPString which contains description.
	* @see
	* @remark	None
	*
	* @ingroup GenericCPProfile
	*
	*/
	SMPString*	GetDescriptionMA ( SMPVoid );

    /**
	* This is a function to get the type of the device.
	*
	* @return	This function returns the profile type (PROFILE_GenericCPProfile).
	* @see		eProfileType
	* @remark	None
	*
	* @ingroup GenericCPProfile
	*
	*/
	eProfileType GetType ( SMPVoid );

    /**
	* This is function to set ID of the device
	*
	* @param	nID
	*				ID of profile, this function should be called from StatUp module in CnC
	* @return	None
	* @see		None
	* @remark	None
	*
	* @ingroup GenericCPProfile
	*
	*/
	SMPVoid SetProfileID ( SMPUint nID );

    /**
	* This is function to get the profile ID of the device.
	*
	* @return	This function returns the device's profile ID.
	* @see		None
	* @remark	None
	*
	* @ingroup GenericCPProfile
	*
	*/
	SMPUint GetProfileID ( SMPVoid );

    /**
	* This function is to send the error response received for the request to the profiles
	*
	* @param	hSocket
	*				[inconst] HSMPSocket hSocket, response's socket value
	* @param	pErrorCode
	*				[inconst] Action response's Error code
	* @param	pErrorDescription
	*				[inconst] Action response's Error description
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,												// Success\n
	*					CORE_FAILED,													// Failed\n
	*					CORE_INVALID_PARAM,									// Invalid function argument\n
	* @see			HandleActionInvoke()
	* @remark	None
	* @ingroup GenericCPProfile
	* @code
	* class XXCP
	* {
	*	if ( SMPStringNotFound < pstrHeader->FindI ( _T("HTTP/1.1 200") ) )
	*	{
	*		received success full error response // call HandleActionResponse.
	*	}
	*	else
	*	{
	*		SMPString*		pstrErrorCode = NULL;
	*		SMPString*		pstrErrorDesc = NULL;
	*
	*		if ( __ParseErrorResponse ( pHTTPInfo, &pstrErrorCode, &pstrErrorDesc ) == CORE_SUCCESS )
	*		{
	*
	*			mpCPProfile->HandleActionErrorResponse ( pHTTPInfo->GetSocket(),  pstrErrorCode, pstrErrorDesc );
	*		}
	*	}
	* @endcode
	*
	*/
	SMPUint HandleActionErrorResponse (INCONST HSMPSocket hSocket,
		INCONST SMPString*	pErrorCode,
		INCONST SMPString*	pErrorDescription, SMPBool iDeleteTimer);

	/**
	* This function is to send the error response received for the request to the profiles
	*
	* @param	pContext
	*				[inconst] SMPAny* pContext, Action's unique context
	* @param	pActionName
	*				[inconst] SMPString* pActionName, repuest's action name
	* @param	pErrorCode
	*				[inconst] Action response's Error code
	* @param	pErrorDescription
	*				[inconst] Action response's Error description
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,												// Success\n
	*					CORE_FAILED,													// Failed\n
	*					CORE_INVALID_PARAM,									// Invalid function argument\n
	* @see			HandleActionInvoke()
	* @remark	None
	* @ingroup GenericCPProfile
	* @code
	* class XXCP
	* {
	*	if ( SMPStringNotFound < pstrHeader->FindI ( _T("HTTP/1.1 200") ) )
	*	{
	*		received success full error response // call HandleActionResponse.
	*	}
	*	else
	*	{
	*		SMPString*		pstrErrorCode = NULL;
	*		SMPString*		pstrErrorDesc = NULL;
	*
	*		if ( __ParseErrorResponse ( pHTTPInfo, &pstrErrorCode, &pstrErrorDesc ) == CORE_SUCCESS )
	*		{
	*
	*			mpCPProfile->HandleActionErrorResponse ( pHTTPInfo->GetSocket(),  pstrErrorCode, pstrErrorDesc );
	*		}
	*	}
	* @endcode
	*
	*/
	SMPUint HandleActionErrorResponse (	INCONST SMPAny* pContext,
		INCONST SMPString* pActionName,
		INCONST SMPString*	pErrorCode,
		INCONST SMPString*	pErrorDescription, SMPBool iDeleteTimer =  TRUE  );

	/**
	* This function is used to invoke actions using HTTP. UI uses this function of the profile to send the requests to the client.
	*
	* @param	pUdn
	*				[inconst] Device UDN value
	*				ex ) uuid:8c1ba600-004e-1000-9306-000e35c6028e
	* @param	pServiceType
	*				[inconst] Service type that specified in UPnP specification to get the action
	*				ex )	"urn:schemas-upnp-org:service:ContentDirectory"
	*						"urn:schemas-upnp-org:service:ConnectionManager"
	*						"urn:schemas-upnp-org:service:AVTransport"
	* @param	pActionName
	*				[inconst] Action name in UPnP specification
	* @param	pArgumentList
	*				[inconst] Action argument list, the list include stArgument structure.
	* @param	pContext
	*				[inout] Context which comes from application
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,												// Success\n
	*					CORE_FAILED,													// Failed\n
	*					CORE_INVALID_PARAM,									// Invalid function argument\n
	* @see			stArgument
	* @remark	None
	* @ingroup GenericCPProfile
	* <p><b>Example:</b>
	* @code
	* class XXCP
	* {
	* 	SMPString* udn = "uuid:8c1ba600-004e-1000-9306-000e35c6028e";
	* 	SMPString* serviceType = "urn:schemas-upnp-org:service:ConnectionManager";
	* 	SMPString* actionName = "PrepareForConnection";
	*
	*	 stArgument *RemoteProtocolInfo = (stArgument*) SMPMemAlloc( sizeof(stArgument) );
	*	 stArgument *PeerConnectionManager = (stArgument*) SMPMemAlloc( sizeof(stArgument) );
	* 	tArgument *PeerConnectionID = (stArgument*) SMPMemAlloc( sizeof(stArgument) );
	* 	stArgument *Direction = (stArgument*) SMPMemAlloc( sizeof(stArgument) );
	*
	*	 SMPList* argument = new SMPList*;
	* 	argument->AddItem((SMPAny*)RemoteProtocolInfo);
	* 	argument->AddItem((SMPAny*)PeerConnectionManager);
	* 	argument->AddItem((SMPAny*)PeerConnectionID);
	* 	argument->AddItem((SMPAny*)Direction);
	*
	* 	mpCPProfile->HandleActionInvoke(udn, serviceType, actionName, argument, pContext);
	*}
	* @endcode
	*
	*/
	SMPUint HandleActionInvoke (	INCONST	SMPString*		pszUDN,
												INCONST	SMPString*		pServiceType,
												INCONST	SMPString*		pActionName,
												IN	SMPList*		pArgumentList,
												INOUT	SMPAny*			pContext,
												OUT SMPAppList** pOutParamList );

   	/**
	* This function is used to invoke synchronous actions. UI uses this function of the profile to send the requests to the client.
	*
	* @param	pActionName
	*				[inconst] Action name in UPnP specification
	* @param	pArgumentList
	*				[inconst] Action argument list, the list include stArgument structure.
	* @param	pOutParamList
	*				[inout] Action Response
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,												// Success\n
	*					CORE_FAILED,													// Failed\n
	*					CORE_INVALID_PARAM,									// Invalid function argument\n
	* @see			stArgument
	* @remark	None
	* @ingroup GenericCPProfile
	* <p><b>Example:</b>
	* @code
	*
	* @endcode
	*
	*/
	SMPUint HandleSyncActionInvoke (	INCONST	SMPString*		pActionName,
									INCONST	SMPAppList*		pArgumentList,
									OUT SMPAppList**		pOutParamList );

    /**
	* This function is to handle the response of an action which is received from the HTTP.
	*
	* @param	pSOAPResponse
	*				[inconst] UPnPSOAPResponse strcture having all the information .
	*						like ServiceType ,Action Name and Argument list
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,												// Success\n
	*					CORE_FAILED,													// Failed\n
	*					CORE_INVALID_PARAM,									// Invalid function argument\n
	* @see			HandleActionInvoke()
	* @remark	None
	* @ingroup GenericCPProfile
	* @code
	* class XXCP
	* {
	* 	If the HTTPInfo instance is valid, then proceed.
	*	if ( pHTTPInfo )
	*	{
	*		SMPString*		pstrHeader = pHTTPInfo->ReadHeader ( );
	*
	*		if ( !pstrHeader )
	*		{
	*			return;
	*		}
	*
	*		if ( SMPStringNotFound < pstrHeader->FindI ( _T("HTTP/1.1 200") ) )
	*		{
	*			if ( __ParseDAAction ( pHTTPInfo, &pServiceType, &pActionName, pArgumentList ) != CORE_SUCCESS )
	*			{
	*				return;
	*			}
	*
	*			pSOAPResponse = new UPnPSOAPResponse ( );
	*
	*			pSOAPResponse->SetSocket ( pHTTPInfo->GetSocket ( ) );
	*			pSOAPResponse->SetServiceType ( pServiceType );
	*			pSOAPResponse->SetOutArgumentList ( pArgumentList );
	*			pSOAPResponse->SetActionName ( pActionName );
	*
	*
	*			mpCPProfile->HandleActionResponse ( pSOAPResponse );
	*
	*
	*
	*			return;
	*		}
	* }
	* @endcode
	*
	*/
	SMPUint HandleActionResponse ( INCONST UPnPSOAPResponse* pSOAPResponse );

    /**
	* This function is to handle the device notification.Profile will be intimated about the devices existense throught this funtion
	*
	* @param	pUdn
	*				[inconst] Device UDN value
	*				ex ) "uuid:8c1ba600-004e-1000-9306-000e35c6028e"
	* @param	pDeviceName
	*				[inconst] Device friendly name
	* @param	nEvent
	*				[inconst] Event id
	* @param    pDeviceType
	*				[inconst] Device type
	*				ex ) "urn:schemas-upnp-org:device:MediaServer:1"
	*						"urn:schemas-upnp-org:device:MediaRenderer:1"
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,												// Success\n
	*					CORE_FAILED,													// Failed\n
	*					CORE_INVALID_PARAM,									// Invalid function argument\n
	* @see
	* @remark	None
	* @ingroup CPProfile
	* @code
	* class XXCP
	* {
	*	CPProfile *pProfile = GetProfile();
	*
	*		if(EVENT_GET_DESCRIPTION_DONE)
	*			pProfile->HandleDeviceNotification( pUdn,pDeviceName,DEVICE_ADDED,pDeviceType) ;
	*		if(EVENT_NOTIFY_DEVICE_REMOVED)
	*			pProfile->HandleDeviceNotification( pUdn,pDeviceName,DEVICE_REMOVED,pDeviceType) ;
	*
	* }
	* @endcode
	*
	*/
	SMPUint HandleDeviceNotification (	INCONST SMPString*	pUdn,
													INCONST SMPString*	pDeviceName,
													INCONST SMPInt		nEvent,
													INCONST SMPString*	pDeviceType, INCONST SMPList* pUnknownSSDPHeaders );

    /**
	* This function is to handle the event notification.Differnt type of events will be intimated to the profile through this call back.
	*
	* @param	pSid
	*				[inconst] SID value of UPnP specification
	*					Subscription identifier. Must be universally unique. Must begin with uuid:. Defined by UPnP vendor. Single URI
	* @param	pSeq
	*				[inconst] Sequence value, this is incremental value to check consistency for eventing.
	* @param	pPropertyList
	*				[inconst] Property List, this list include stEventProperty structure.
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,												// Success\n
	*					CORE_FAILED,													// Failed\n
	*					CORE_INVALID_PARAM,									// Invalid function argument\n
	* @see
	* @remark	None
	* @see			stEventProperty
	* @ingroup CPProfile
	* @code
	* class XXCP
	* {
	*	SMPString *pSId = GetSIDFromXmlOutputString(Unexcapedxmlstring);
	*	SMPString *pSeq = GetSeqNoFromXmlOutPutString(Unexcapedxmlstring);
	*	SMPList* pPropertyList = new SMPList();
	*
	*	pPropertyList = GetTheListOfAru(Unexcapedxmlstring);
	*
	*	CPProfile *pProfile = GetProfile();
	*	return pProfile->HandleEventNotification( pSid,pSeq,pPropertyList);
	*
	* }
	* @endcode
	*
	*/
	SMPUint HandleEventNotification (	INCONST SMPString*	pSid,
													INCONST SMPString*	pSeq,
													INCONST SMPList*		pPropertyList);

    /**
	* This function is to handle the multicast event notification. 3rd party notifications will be
    * intimated to the profile through this call back.
	* Implementation of this function will be available in child class.
	*
	* @param	pPropertyList
	*				[inconst] Property List, this list include stEventProperty structure.
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,								// Success\n
	*					CORE_FAILED,								// Failed\n
	*					CORE_INVALID_PARAM,							// Invalid function argument\n
	* @see
	* @remark	None
	* @see			stEventProperty
	* @ingroup CPProfile
	* @code
	* class XXCP
	* {
	*	SMPString *pSId = GetSIDFromXmlOutputString(Unexcapedxmlstring);
	*	SMPString *pSeq = GetSeqNoFromXmlOutPutString(Unexcapedxmlstring);
	*	SMPList* pPropertyList = new SMPList();
	*
	*	pPropertyList = GetTheListOfAru(Unexcapedxmlstring);
	*
	*	CPProfile *pProfile = GetProfile();
	*	return pProfile->HandleMultiCastEventNotification(pPropertyList);
	*
	* }
	* @endcode
	*
	*/
    SMPUint HandleMultiCastEventNotification(INCONST SMPList* pPropertyList, IN SMPString* pUDN, IN SMPString* pServiceType);

	/**
	* This is function to handle Network Notification.Network changes are intimated thorgh this function to the profile
	*
	* @param	eNetworkNotificationEvent eType, Eventy type
	* @param	HSMPSocket hSocket, Socket Number
	* @return		None
	* @see			None
	* @remark	None
	* @ingroup Profile
	*
	*/
	SMPVoid HandleNetworkNotification ( eNetworkNotificationEvent eType, HSMPSocket hSocket );

	/**
	* This is function to handle Network Interface Notification. IP changes are intimated thorgh this function to the profile
	*
	* @param	eNetworkNotificationEvent eType, Eventy type
	* @param	HSMPSocket hSocket, Socket Number
	* @return		SMPVoid
	* @see			None
	* @remark	None
	* @ingroup Profile
	*
	*/
	SMPVoid HandleNICNotification(eNetworkNotificationEvent eType, SMPString* IPAddr);

    /*
	* This function used to subscribe the event for the given device UDN.\n
	*
	* @param	[In] pUDN - UDN value of the external device.
	* @return 	SMPUint - Error Code.\n
	*					1. CORE_SUCCESS - No Error.\n
	*					2. CORE_INVALID_PARAM - Invalid input parameter.\n
	*					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
	* @see
	* @remark	None
	*/
	SMPUint HandleSubscribeDevice ( SMPString* pUDN );

    /*
     	* This function used to subscribe the event for a particular Service of the given device UDN.\n
     	*
     	* @param	[In] pUDN - UDN value of the external device.
     	* @param	[In] pServiceID - Service ID of the external device.
     	*
     	* @return 	SMPUint - Error Code.\n
     	*					1. CORE_SUCCESS - No Error.\n
     	*					2. CORE_INVALID_PARAM - Invalid input parameter.\n
     	*					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
     	* @see
     	* @remark	None
     	*/
	SMPUint HandleSubscribeService ( SMPString* pUDN, SMPString* pServiceID );

    /*
   	* This function used to unsubscribe the event for the given device UDN.\n
   	*
   	* @param	[In] pUDN - UDN value of the external device.
   	* @return 	SMPUint - Error Code.\n
   	*					1. CORE_SUCCESS - No Error.\n
   	*					2. CORE_INVALID_PARAM - Invalid input parameter.\n
   	*					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
   	* @see
   	* @remark	None
   	*/
	SMPUint HandleUnSubscribeDevice ( SMPString*	pUDN );

	/*
	* This function used to unsubscribe the event for a particular Service of the given device UDN.\n
	*
	* @param	[In] pUDN - UDN value of the external device.
	* @param	[In] pServiceID - Service ID of the external device.
	*
	* @return 	SMPUint - Error Code.\n
	*					1. CORE_SUCCESS - No Error.\n
	*					2. CORE_INVALID_PARAM - Invalid input parameter.\n
	*					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
	* @see
	* @remark	None
	*/
	SMPUint HandleUnSubscribeService ( SMPString*	pUDN, SMPString* pServiceID  );

	SMPUint HandleCheckDevice ( SMPChar* pUDN ) ;

    /**
	* This function is used to notify the service status to MRCP.
	*
	* @param	eEventType
	*				Service notification event type like AVEVENT_AVTS_PLAY, AVEVENT_AVTS_STOP...
	*
	* @param	iServiceId
	*				Service Id of the calling service.
	*
	* @param	pSVCNotifyInfo
	*				AV service notification class instance. It will used to pass the data from service to MRCP.
	*
	* @return	None
	* @see		AVNotifyEvent, AVSvcNotifyInfo
	* @remark	This function is used inside the MRCP and MRCP's services.
	*
	*/
//	SMPVoid NotifyServiceStatus ( AVNotifyEvent eEventType, SMPUint iServiceId, AVSvcNotifyInfo * pSVCNotifyInfo ) { };

    /**
	* This function is used to get the Generic CP intance.
	*
	* @return	Retruns instance of GenericCP.
	*
	* @see		None
	*
	* @remark	This function is used inside the GenericCPProfile and GenericCPProfile's services.
	*
	*/
	GenericCP* GetGenericCPInstance ( SMPVoid );

	SMPUint SendUIResponse ( eCPEventType nUIEventType, SMP_EVENT nSMPEvent, SMP_ERROR_CODE nErrorCode, SMPAppList* pResponseList );

	SMPUint CancelAction(SMPAny* pContext);

	SMPString* GetDescriptionFieldMA(SMPChar* pUDN, SMPChar* pTagName);
	
	SMPString* GetDescriptionFieldMA(SMPChar* pUDN, SMPChar* pServiceName, SMPChar* pTagName);
	
private:
	
	SMPUint __GetServiceType ( SMPString* pServiceType );

	SMPUint __GetActionType ( SMPUint nServiceType, SMPString* pActionName );

	SMPUint __GetDeviceInformation ( SMPAppList** CPResponse, SMPString* pUDN );

	SMPUint __GetDeviceDescriptionXML ( SMPAppList** CPResponse, SMPString* pUDN );

	SMPUint __GetServiceDescriptionXML ( SMPAppList** CPResponse, SMPString* pUDN , SMPString* pServiceType);

	SMPUint __GetServiceInformation( SMPAppList** pServiceInfo, SMPString* pUDN );
	
	SMPUint __GetDeviceList ( SMPAppList** CPResponse );

	SMPUint __GetStateVariableValue(SMPAppList** pOutParamList, INCONST SMPString* pActionName, SMPString* pszUDN, SMPString* pServiceType, SMPString* pVariableName);

	SMPUint __SetUserAgent(SMPString* pUserAgent);

	SMPInt __InvokeSoapAction (		INCONST SMPString *strServiceType,
									INCONST SMPString *strActionName,
									INCONST SMPString* strDeviceUDN,
									INCONST SMPString* strSoapRequest,
									IN SMPAny*	pContext );

	SMPInt __AddToMappingList ( SMPAny* pContext, SMPString* actionName, HSMPSocket hSocket );

//	SMPUint __FindActionIDAndRemoveFromList ( HSMPSocket hSocket );

	SMPAny* __FindContextFromTimer( HSMPTimer hTimerID );

	SMPAny* __FindActionAndRemoveFromList(SMPAny* pContext);

	HSMPSocket __FindSocket(HSMPTimer hTimerID);

	SMPAny* __FindContext(HSMPSocket hSocket);

	SMPString* __FindActionName( HSMPSocket hSocket );

	SMPUint __RemoveActionInfoFromList ( HSMPSocket hSocket, SMPBool bDeleteTimer = TRUE );

	SMPVoid __RemoveAllActionInfoFromList (  SMPVoid );

	SMPAppList* __CreateActionResponseList ( SMPList* pArgumentList );

	static SMPVoid __CPTimerCallBack ( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm );

	static SMPVoid __FreeUIDeviceServiceInfo ( SMPAny* pData );

protected:
	
	UPnPCPDevice*	mpMyGenericCP;				/**<  Variable for storing the Generic CP device */

	SMPString*		mpStrPath;					/**<  Variable for storing the device file path */

	SMP_INIT_T*		mpUICallbackInit;			/**<  To store the UI callback function. */

	SMPUint			mnProfileID;					/**<  To store the ProfileID. */

	SMPList*			mpSocketMappingList;		/**<  To store the Socket and action id. */

	HSMPMutex 		hSocketMapperMutex;		/**<  To store the mutex for handling socket mapper list. */

};

#endif // GENERICCPPROFILE_H

