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
* @file		Generic.h
* @brief		
* @author	
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef _GENERIC_H_
#define _GENERIC_H_


#include "BasicPAL.h"
#include "ProfileClientCallback.h"
#include "ProfileNetworkNotificationCallback.h"


class HTTPInfo;


class Generic
{
public :

	/************************************************************************/
	/* To Initialize or Terminate the operation of UPnPControlDevice, UPnPCPDevice                  */
	/************************************************************************/

	/**
	* This function initializes UPnPControlDevice or UPnPCPDevice classes.
	*
	* @param None
	* @return		SMPUint : CORE_SUCCESS or Error code
	* @see			UPnPControlDevice, UPnPCPDevice
	* @remark	None
	* @ingroup Generic
	* @code
	* @endcode
	*	
	*/
	virtual SMPUint Initialize ( SMPVoid ) = 0;
	
	/**
	* This function terminate UPnPControlDevice or UPnPCPDevice classes.
	*
	* @param None
	* @return		SMPUint : CORE_SUCCESS or Error code
	* @see			UPnPControlDevice, UPnPCPDevice
	* @remark	None
	* @ingroup Generic
	* @code
	* @endcode
	*	
	*/
	virtual SMPVoid Terminate ( SMPVoid ) = 0;

	/************************************************************************/
	/* HTTPTServer/HTTPUServer/HTTPMServer handlers                                                             */
	/************************************************************************/

	// for Device

	 /**
	* This function is to process the description request from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see			HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("DescriptionUri")
	*		DescriptionRequestReceived(httpInfo);
	* }
	*
	* @endcode
	*	
	*/
	virtual SMPVoid DescriptionRequestReceived(HTTPInfo* pHTTPInfo) = 0;
	 /**
	* This function is to process the control request from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see			HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("ContorlUri")
	*		ControlRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid ControlRequestReceived(HTTPInfo* pHTTPInfo) = 0;
	 /**
	* This function is to process the serach request from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see			HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("MSearch")
	*		SearchRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid SearchRequestReceived(HTTPInfo* pHTTPInfo) = 0;
	 /**
	* This function is to process the subscribe request from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("Subscribe")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid SubscribeRequestReceived(HTTPInfo* pHTTPInfo) = 0;
	 
	 /**
	* This function is to process the stereaming request from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid StreamingRequestReceived(HTTPInfo* pHTTPInfo) = 0;

	// for CP

	/**
	* This function is to process the advertisment from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid AdvertisementReceived(HTTPInfo* pHTTPInfo) = 0;

	/**
	* This function is to process the multicast notification from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid MultiCastNotificationReceived(HTTPInfo* pHTTPInfo) = 0;


	/**
	* This function is to process the Get icon request.
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("smallicon")
	*		GetIconRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid GetIconRequestReceived(HTTPInfo* pHTTPInfo) = 0;


	/**
	* This function is to process the advertisment from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid MSearchResponseReceived(HTTPInfo* pHTTPInfo) = 0;

	/**
	* This function is to process the advertisment from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid NotifyReceived(HTTPInfo* pHTTPInfo) = 0;

	
	/**
	* This function is to process the advertisment from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid NetworkNotificationReceived(eNetworkNotificationEvent eType, HSMPSocket hSocket) = 0;

	/************************************************************************/
	/* HTTPTClient/HTTPUClient/HTTPMClient handlers                                                                 */
	/************************************************************************/

	// This is for profile's reponse.
	// The profile send POST(Control) request.
	//## operation DeviceProfileHTTPReceived(HTTPInfo*)
	
	/**
	* This function is to process the advertisment from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid DeviceProfileHTTPReceived(HTTPInfo* pHTTPInfo) = 0;

	// This is for profile's reponse.
	// The profile send POST(Control) request.
	//## operation GenericHTTPReceived(HTTPInfo*)
	
	/**
	* This function is to process the advertisment from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid CPProfileHTTPReceived(HTTPInfo* pHTTPInfo) = 0;

	// This is for generic CP's reponse.
	// The generic CP send HTTP-GET(Description), GENA(Eventing).
	// Argument HTTPInfo* pHTTPInfo :
	// This is for Read event
	//## operation GenericCPHTTPReceived(HTTPInfo*)
	
	/**
	* This function is to process the advertisment from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid GenericCPHTTPReceived(HTTPInfo* pHTTPInfo) = 0;

	// This is for generic Device's reponse.
	// The generic Device send HTTP-GET(Description), GENA(Eventing).
	// Argument HTTPInfo* pHTTPInfo :
	// This is for Read event
	//## operation GenericDeviceHTTPReceived(HTTPInfo*)
	
	/**
	* This function is to process the advertisment from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid GenericDeviceHTTPReceived(HTTPInfo* pHTTPInfo) = 0;

	// This is for notification of sending function.
	// this function notifies status of send or some network event.
	
	/**
	* This function is to process the advertisment from the external device
	* Implementation of this function will be available in child class.
	*
	* @param	pHTTPInfo
	*				[inconst] HTTPInfo HttpInfo Strcture.
	* @return	None
	* @see		HTTPServer
	* @remark	None
	* @ingroup Generic
	* @code
	* class XXCP
	* {
	*	HTTPInfo * httpInfo =  HTTPTCP::ExtractHTTPInfoMA(phttpdata);
	*	SMPString* TargetUrl = GetUri(httpInfo);
	*	if(TargetUrl.Compare("StreamingUri")
	*		SubscribeRequestReceived(httpInfo);
	*}
	* @endcode
	*	
	*/
	virtual SMPVoid HTTPClientNotifyRecv ( eHTTPClientErrorCode  nErrorCode,
																	HSMPSocket hSocket,
																	eHTTPClientContentType eType,
																	SMPString* pLocation ) = 0;


	virtual SMPVoid SMPHandleAddedInterface(SMPString *InterfaceAddr) = 0;

	virtual SMPVoid SMPHandleRemovedInterface(SMPString *InterfaceAddr) = 0;

};
#endif		//_GENERIC_H_

