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
* @file		UPnPHelper.h
* @brief	This file contains the declarations for UPnP AV Devices & Services for CP
* @author   Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

/************************************************************************/
/*             Type of UPnP AV Devices                                                          */
/************************************************************************/

#ifndef UPNPHELPER_H
#define UPNPHELPER_H

#include "SMPString.h"

// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"

// WAS.Stack.Format String
// 2012.11.09	edward	format string 을 변수에서 상수 문자열로 변경
#define MSEARCH_FMT_STRING	\
"M-SEARCH * HTTP/1.1\r\n\
ST: %s\r\n\
MX: %d\r\n\
MAN: \"ssdp:discover\"\r\n\
HOST: 239.255.255.250:1900\r\n\
\r\n"

// 2012.11.09	edward	format string 을 변수에서 상수 문자열로 변경
#define MSEARCH_UNICAST_FMT_STRING	\
"M-SEARCH * HTTP/1.1\r\n\
HOST: %s:%d\r\n\
MAN: \"ssdp:discover\"\r\n\
ST: %s\r\n\
MX: 10\r\n\
\r\n"

#define SUBSCRIPTION_FMT_STRING	\
"SUBSCRIBE %s HTTP/1.1\r\n\
CALLBACK: <http://%s:%d%s/>\r\n\
NT: upnp:event\r\n\
TIMEOUT: Second-%d\r\n\
HOST: %s\r\n\
\r\n"

#define UNSUBSCRIPTION_FMT_STRING	\
"UNSUBSCRIBE %s HTTP/1.1\r\n\
HOST: %s\r\n\
SID: uuid:%s\r\n\
\r\n"

#define RESUBSCRIPTION_FMT_STRING	\
"SUBSCRIBE %s HTTP/1.1\r\n\
HOST: %s\r\n\
SID: uuid:%s\r\n\
TIMEOUT: Second-%d\r\n\
\r\n"

#define UPNP_SOAP_QUERY_BODY_FMT_STRING	\
"<s:Envelope \
s:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\" \
xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\">\
<s:Body><u:%s xmlns:u=\"%s\">%s</u:%s></s:Body>\
</s:Envelope>"

#define UPNP_SOAP_BODY_FMT_STRING	\
"<?xml version=\"1.0\" \encoding=\"utf-8\"?>\
<s:Envelope \
s:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\" \
xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\">\
<s:Body><u:%s xmlns:u=\"%s:%s\">%s</u:%s></s:Body>\
</s:Envelope>"

#define UPNP_SOAP_QUERY_FMT_STRING	\
"POST %s HTTP/1.1\r\n\
Accept: */*\r\n\
User-Agent: %s\r\n\
Host: %s\r\n\
SOAPACTION: \"%s#%s\"\r\n\
CONTENT-TYPE: %s\r\n\
Content-Length: %d\r\n\
Connection: close\r\n\
\r\n\
%s"

#define UPNP_SOAP_FMT_STRING	\
"POST %s HTTP/1.1\r\n\
Accept: */*\r\n\
User-Agent: %s\r\n\
Host: %s\r\n\
SOAPACTION: \"%s:%s#%s\"\r\n\
CONTENT-TYPE: %s\r\n\
Content-Length: %d\r\n\
Connection: close\r\n\
\r\n\
%s"

// edward 2012.08.13 code fix for porting from D3 to linux
//class UPnPHelper : private SMPUncopyable
class UPnPHelper
{
public:

	/**
		* @brief 	Gets the unique instance of UPnPHelper class
		*
		* @param	SMPVoid
		*
		* @return 	Returns the instance of UPnPHelper class
		*
		* @ingroup	UPnPHelper
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	
	static UPnPHelper* GetInstance( SMPVoid );

	/**
		* @brief 	Destroys the instance of UPnPHelper class
		*
		* @param	SMPVoid
		*
		* @return 	Returns TRUE if success, FALSE otherwise.
		*
		* @ingroup	UPnPHelper
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	static SMPBool DestroyInstance( SMPVoid );

public:

	SMPString* DeviceType_DMS ;

	SMPString* DeviceType_DMR ;

	SMPString* DMS_Version ;

	SMPString* DMR_Version ;

	/************************************************************************/
	/*             Type of UPnP Services                                                       */
	/************************************************************************/
	SMPString* ServiceType_CDS ;

	SMPString* ServiceType_CMS ;

	SMPString* ServiceType_AVT;
	
	SMPString* ServiceType_RCS;



	/************************************************************************/
	/*            Content Directory Service                                                      */
	/************************************************************************/
	/* Browse Action */
	SMPString* ACTION_Browse ;
	
	SMPString* ACTION_Search;
	
	SMPString* szBrowseTemplate ;
	
	SMPString *szSearchTemplate;

	SMPString*  BROWSE_FILTER ;
	
	SMPString*  BROWSE_SORT_CRITERIA ;
	
	SMPString*  CONTENT_TITLE ;

	/* GetSortCapabilities Action */
	SMPString* ACTION_GetSortCapabilities ;

	SMPString* szGetSortCapabilitiesTemplate ;

	/* GetSearchCapabilities Action */
	SMPString* ACTION_GetSearchCapabilities;
	
	SMPString* ACTION_CreatObject;

	SMPString* szGetSearchCapabilitiesTemplate;

	SMPString* szCreatObjectTemplate;

	SMPString* ACTION_ImportUri;

	SMPString* szImportUriTemplate;

	SMPString* ACTION_DestroyObject ;

	SMPString*szDestroyObjectTemplate ;

	SMPString*	ACTION_DeleteResource ;

	SMPString*	szDeleteResourceTemplate ;

	SMPString*	ACTION_StopTransferResource ;

	SMPString*	szStopTransferResourceTemplate;

	SMPString*	ACTION_GetTransferProgress;

	SMPString*	szGetTransferProgressTemplate;


	/************************************************************************/
	/*            Connection Manager Service                                                    */
	/************************************************************************/

	/* GetProtocolInfo Action */
	SMPString* ACTION_GetProtocolInfo ;

	SMPString* szGetProtocolInfoTemplate ;

	/************************************************************************/
	/*            AVTransport Service                                                   */
	/************************************************************************/

	/* GetPositionInfo Action */
	SMPString* ACTION_GetPositionInfo ;

	SMPString* szGetPositionInfoTemplate ;


	/* GetTransportInfo Action */
	SMPString* ACTION_GetTransportInfo ;

	SMPString* szGetTransportInfoTemplate ;


	/* SetAVTransportURI Action */
	SMPString* ACTION_SetAVTransportURI ;

	SMPString* szSetAVTransportURITemplate ;

	/* Pause Action */
	SMPString* ACTION_Pause ;

	SMPString* szPauseTemplate ;


	/* Stop Action */
	SMPString* ACTION_Stop ;

	SMPString* szStopTemplate ;

	/* Seek Action */
	SMPString* ACTION_Seek ;

	SMPString* szSeekBody ;

	/* Play Action */
	SMPString* ACTION_Play ;

	SMPString* szPlayTemplate ;

	/************************************************************************/
	/*            Rendering Control Service                                                   */
	/************************************************************************/
	/* GetMute Action */
	SMPString* ACTION_GetMute;

	SMPString* szGetMuteTemplate ;

	/* SetMute Action */
	SMPString* ACTION_SetMute;

	SMPString* szSetMuteTemplate ;

	/* GetVolume Action */
	SMPString* ACTION_GetVolume;

	SMPString* szGetVolumeTemplate ;

	/* SetVolume Action */
	SMPString* ACTION_SetVolume;

	SMPString* szSetVolumeTemplate ;


	/************************************************************************/
	/*            UPnPDA related                                                   */
	/************************************************************************/
	SMPString* DeviceType_GenericUPnPDevice;

	SMPString* GenericUPnPDevice_Version;

	/************************************************************************/
	/*  Multicast Template                                                                     */
	/************************************************************************/

// 2012.11.09	edward	format string 을 변수에서 상수 문자열로 변경
//	SMPString* szMSearchTemplate;
//	SMPString* szUnicastMSearchTemplate;


	/************************************************************************/
	/*  Subscribe Request Template                                                                     */
	/************************************************************************/
// 2012.11.09	edward	format string 을 변수에서 상수 문자열로 변경
//	SMPString* szSubscribeTemplate;
//	SMPString* szUnsubscribeTemplate;
//	SMPString* szResubscribeTemplate;
//	SMPString* strSOAPTemplate;
//	SMPString* strSOAPBodyTemplate;

	// NOTE: Added to support QueryStateVariable feature

	/************************************************************************/
	/*  Query for state variable Request Template                                                                     */
	/************************************************************************/

	SMPString* szControlQueryServiceType;

// 2012.11.09	edward	format string 을 변수에서 상수 문자열로 변경
//	SMPString* szSOAPQueryTemplate;
//	SMPString* szSoapQueryBodyTemplate;
	
	SMPString* szSOAPQueryStateVariable;

// 2012.11.09	edward	format string 을 변수에서 상수 문자열로 변경
	// For Soap Normal/Error Template - Bala
//	SMPString* gStrSOAPResponseNormalTemplate;
//	SMPString* gStrSOAPResponseErrorTemplate;	
		
private:

	/**
		* @brief 	This is default constructor for UPnPHelper class
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	UPnPHelper
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpUPnPHelper = new UPnPHelper();
		*
		* @endcode
		*/
	UPnPHelper();

	/**
		* @brief 	This is destructor for UPnPHelper class
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	UPnPHelper
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpUPnPHelper = new UPnPHelper();
		*
		* @endcode
		*/
	~UPnPHelper();

	static UPnPHelper* mpUPnPHelper;
	
};

#endif // UPNPHELPER_H

