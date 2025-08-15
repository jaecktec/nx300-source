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
* @file  		CPProfile.h
* @brief	 	CP Profile class.
* @author	ChulSeung Kim (charles0.kim@samsung.com)  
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


#ifndef _CPPROFILE_H

#define _CPPROFILE_H

#include "Profile.h"
//#include "AVStatusNotifier.h"
#include "SMPList.h"
#include "UPnPSOAPResponse.h"
#include "SMPAppList.h"

class CPProfile: public Profile //, public AVStatusNotifier
{
public :

 	 /**
	* This function is to send the error response received for the request to the profiles
	* Implementation of this function will be available in child class.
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
	* @ingroup CPProfile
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

    virtual SMPUint HandleActionErrorResponse(INCONST HSMPSocket hSocket, INCONST SMPString* pErrorCode,INCONST SMPString* pErrorDescription, SMPBool iDeleteTimer = TRUE ) = 0;

	/**
	* This function is to send the error response received for the request to the profiles
	* Implementation of this function will be available in child class.
	*
	* @param	pContext
	*				[inconst] SMPAny* pContext, repuest's contenxt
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
	* @ingroup CPProfile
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

	virtual SMPUint HandleActionErrorResponse(INCONST SMPAny* pContext, INCONST SMPString* pActionName, INCONST SMPString* pErrorCode,INCONST SMPString* pErrorDescription, SMPBool iDeleteTimer = TRUE ) = 0;


   	/**
	* This function is used to invoke actions using HTTP. UI uses this function of the profile to send the requests to the client.
	* Implementation of this function will be available in child class.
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
	*				[in] Context (from upper layer) to match the response data.
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,												// Success\n
	*					CORE_FAILED,													// Failed\n
	*					CORE_INVALID_PARAM,									// Invalid function argument\n
	* @see			stArgument
	* @remark	None
	* @ingroup CPProfile
	* <p><b>Example:</b>
	* @code
	* class XXCP
	* {
	* 	SMPString* udn = "uuid:8c1ba600-004e-1000-9306-000e35c6028e";
	* 	SMPString* serviceType = "urn:schemas-upnp-org:service:ConnectionManager";
	* 	SMPString* actionName = "PrepareForConnection";	* 	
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
    virtual SMPUint HandleActionInvoke(INCONST SMPString* pUdn, INCONST SMPString* pServiceType,INCONST SMPString* pActionName, IN SMPList* pArgumentList, SMPAny* pContext, SMPAppList** pOutParamList) = 0;

    /**
	* This function is to handle the response of an action which is received from the HTTP.
	* Implementation of this function will be available in child class.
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
	* @ingroup CPProfile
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

    virtual SMPUint HandleActionResponse(INCONST UPnPSOAPResponse* pSOAPResponse) = 0;

    /**
	* This function is to handle the device notification.Profile will be intimated about the devices existense throught this funtion
	* Implementation of this function will be available in child class.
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
    virtual SMPUint HandleDeviceNotification(INCONST SMPString* pUdn,INCONST SMPString* pDeviceName,INCONST SMPInt nEvent,INCONST SMPString* pDeviceType, INCONST SMPList* pUnknownSSDPHeaders ) = 0;

    /**
	* This function is to handle the event notification.Differnt type of events will be intimated to the profile through this call back.
	* Implementation of this function will be available in child class.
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
    virtual SMPUint HandleEventNotification(INCONST SMPString* pSid, INCONST SMPString* pSeq,INCONST SMPList* pPropertyList) = 0;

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
    virtual SMPUint HandleMultiCastEventNotification(INCONST SMPList* pPropertyList, IN SMPString* pUDN, IN SMPString* pServiceType) = 0;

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
	virtual SMPUint HandleSubscribeDevice ( SMPString* pUDN ) = 0;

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
	virtual SMPUint HandleSubscribeService ( SMPString* pUDN, SMPString* pServiceID ) = 0;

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
	virtual SMPUint HandleUnSubscribeDevice ( SMPString*	pUDN ) = 0;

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
	virtual SMPUint HandleUnSubscribeService ( SMPString*	pUDN, SMPString* pServiceID  ) = 0;

	virtual SMPUint HandleCheckDevice ( SMPChar* pUDN ) = 0;

};

#endif

