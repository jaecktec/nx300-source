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
* @file		UPnPControlDevice.h
* @brief	UPnP DA Main class for device.
* @author	ChulSeung Kim (charles0.kim@samsung.com)
* @version	$1.0$
*/


/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/


#ifndef UPnPControlDevice_H
#define UPnPControlDevice_H

#include "Generic.h"
#include "GenericDevice.h"
#include "StatusNotifier.h"
#include "UPnPDevice.h"
#include "ServiceAggregator.h"
#include "ProfileServerCallback.h"
#include "ProfileClientCallback.h"
#include "ProfileNetworkNotificationCallback.h"
#include "HTTPServerPacketHandler.h"

//satish
#include "AccessControlInfo.h"
#include "AccessControlDef.h"


class DeviceProfile;
class HTTPInfo;
class ServiceAggregator;
class UPnPIcon;
class UPnPService;
class UPnPHelper;

typedef struct 
{
	SMPString *InterfaceIp;
	SMPUint 	nServiceId ;
} SMPAliveInterface;


void SetSmartphoneLinkIPAddr( SMPUint32 ip );


/**
* @brief UPnPControlDevice class
*
* This class is base class for every device profiles
*/
class UPnPControlDevice : public StatusNotifier, public UPnPDevice, public GenericDevice
{
public :
	/**
	*    UPnPControlDevice Constructor
	*
	* @param	DeviceProfile* device, Profile Instance pointer
	* @param	SMPString* path, Device description XML file's directory location
	* @param	SMPBool isGenericDevice, Indicate the profile is generic device or external device.
	* @return		None
	* @see
	* @remark	None
	*
	*/
    UPnPControlDevice(DeviceProfile* device, SMPString* path);

	SMPUint InitUPnPControlDevice();

	/**
	*    UPnPControlDevice Desctructor
	*
	* @return		None
	* @see
	* @remark	None
	*
	*/
    ~UPnPControlDevice();

	/**
	*    UPnPControlDevice Initialization
	*
	* @return		None
	* @see
	* @remark	None
	*
	*/
	SMPUint Initialize( SMPVoid );

	/**
	*    UPnPControlDevice Desctructor
	*
	* @return		None
	* @see
	* @remark	None
	*
	*/
	SMPVoid Terminate( SMPVoid );

public :

	/**
	* SendByeBye
	*
	* Send ByeBye message to UPnP network
	*
	* @return		None
	* @see
	* @remark	None
	*/
	SMPVoid SendByeBye(SMPVoid);

	/**
	*    GetDeviceClientCallbackMA
	*
	* This function return Notification Callback that is used for request sending function to get response of that.
	*
	* @return		ProfileServerCallback<Generic>* : callback function to receive response of sent packet.
	* @see
	* @remark	None
	*
	*/
	ProfileServerCallback* GetDeviceClientCallbackMA();

	/**
	*    GetNotificationCallbackMA
	*
	* This function return Notification Callback that is used for HTTPClient or HTTPChunkedClient transfer
	*  to get status of file transfer.
	*
	* @return		ProfileClientCallback<Generic>* : callback function to receive notification of HTTPClient status.
	* @see
	* @remark	None
	*
	*/
	ProfileClientCallback* GetNotificationCallbackMA();

	/**
	*    Timer Callback
	*
	* @return		None
	* @see
	* @remark	None	*
	*/
	static SMPVoid UPnPControlDeviceTimerCallback ( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm );



	//ACL Related Functions 
	SMPInt SMPACLInitialize();
	
	SMPInt SMPACLTerminate();

// edward 2012.08.21 merge from D3
	//add by jaekyung on 2012/07/16
	SMPString* GetClientMACAddressFromARP(SMPString* pstrClientIPAddress); 
	
	SMPBool CheckAccessControl(HTTPInfo* pHTTPInfo);
	SMPBool CheckRequestFromLocalMachine(SMPString *ipAddr);
	SMPBool  CheckCurrentCPExistAlready(SMPString *pmacAddr , SMPAclType *pType);
	SMPString*  GetDeviceNameForAcl(SMPString *pUserAgent) ;

    // Support for only one Device.
    SMPBool IsSmartphoneLinkStarted( void );
    SMPBool IsRVFStarted( void );

private:
	SMPVoid _RemoveSubscriberList( SMPString *InterfaceIPAddr );


	//## operation __ParseDAAction(HTTPInfo*,SMPString**,SMPString**,SMPList*)
	SMPUint __ParseDAAction(HTTPInfo* pHTTPInfo, SMPString* pServiceType, SMPString* pActionName, SMPList* pArgumentList);

	/**
	*    processes multicast notification message given by the notify service.
	*
	* @return	SMPUint
	* @see
	* @remark	None
	*
	*/

	SMPUint __ProcessMulticastNotification( SMPList* pNotifyList );

	/**
	*    Get Service ID
	*
	* @return	SMPUInt, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPUint __GetServiceID(SMPVoid);

	/**
	*    Get Request ID
	*
	* Generate ID for request of control point, this ID will be used between WL and remote module
	* @return	SMPUInt, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPUint __GetRequestID( SMPVoid );

	/**
	*    Send Alive Message
	*
	* @return	SMPInt, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPVoid SendAlive(SMPVoid);

	/**
	*    Send Alive Message
	*
	* @return	SMPInt, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPVoid __SendAlive(SMPString* interfaceIPAddr);

	/**
	*    Send ByeBye message
	*
	* @return	SMPInt, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPVoid __SendByeBye(SMPString* interfaceIPAddr);

	/**
	*    Parse SOAP Message
	*
	* @param      [in] SMPString* pXmlData, SOAP Body that requested by Control Point
	* @param      [out] DLNAList* listArgs, Parsed SOAP argument list
	* @return	SMPInt, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/

	SMPInt __ParseSOAPMessage(IN SMPString* pXmlData, OUT SMPList* listArgs);

	/**
	*    Send  State Variable Event Message
	*
	* @param      [in] Eventing Mode
	* @param      [in] UPnP Service
	* @param      [in] State Variable info	
	*
	* @return	SMPInt, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPVoid __SendSVEvent( IN eGenicDeviceEventingMode eMode,
		IN UPnPService* pUS,
		IN StateVariable* pSV );

	SMPVoid __SendSocketClosedEvent(eNetworkNotificationEvent eType, HSMPSocket hSocket);

	SMPString* __extractActionName(const SMPString *strAction);

	SMPBool __SetDeviceID();

	SMPUint RegisterDeviceIconsURIToHTTPTServer(SMPVoid);

	const SMPChar* __GetNameSpace( SMPNodeXml* pRootNode) ;

	SMPVoid __ClearVolatileData();

public :
	
	/************************************************************************/
	/* From StatusNotifier class                                                                     */
	/************************************************************************/
	SMPVoid NotifyServiceStatus(NotifyEvent event, SMPUint serviceId, SvcNotifyInfo* pNotifyInfo);

	/************************************************************************/
	/* From Generic class                                                                     */
	/************************************************************************/

	SMPVoid AdvertisementReceived(HTTPInfo* pHTTPInfo)   ;

	SMPVoid MSearchResponseReceived(HTTPInfo* pHTTPInfo)   ;

	SMPVoid NotifyReceived(HTTPInfo* pHTTPInfo) ;

	SMPVoid CPProfileHTTPReceived(HTTPInfo* pHTTPInfo)   ;

	SMPVoid GenericCPHTTPReceived(HTTPInfo* pHTTPInfo)  ;

	SMPVoid NetworkNotificationReceived(eNetworkNotificationEvent eType, HSMPSocket hSocket);

	SMPVoid DescriptionRequestReceived(HTTPInfo* pHTTPInfo);

	SMPVoid ControlRequestReceived(HTTPInfo* pHTTPInfo);

	SMPVoid GetIconRequestReceived(HTTPInfo* pHTTPInfo);

	SMPVoid StreamingRequestReceived(HTTPInfo* pHTTPInfo);

	// This is for generic Device's reponse.
	// The generic Device send HTTP-GET(Description), GENA(Eventing).
	// Argument HTTPInfo* pHTTPInfo :
	// This is for Read event
	//## operation GenericDeviceHTTPReceived(HTTPInfo*)
	SMPVoid GenericDeviceHTTPReceived(HTTPInfo* pHTTPInfo);

	// This is for profile's reponse.
	// The profile send POST(Control) request.
	//## operation ProfileHTTPReceived(HTTPInfo*)
	SMPVoid DeviceProfileHTTPReceived(HTTPInfo* pHTTPInfo);

	//## operation SearchRequestReceived(HTTPInfo*)
	SMPVoid SearchRequestReceived(HTTPInfo* pHTTPInfo);

	/*
	 * This is a server callback function to receive the multicast notification packet. \n
	 *
   	 * @param	[In] pHTTPInfo - HTTPInfo class instance.
   	 * @return 	None
   	 * @see
   	 * @remark	None
	*/
	SMPVoid MultiCastNotificationReceived ( HTTPInfo* pHTTPInfo );

	//## operation SubscribeRequestReceived(HTTPInfo*)
	SMPVoid SubscribeRequestReceived(HTTPInfo* pHTTPInfo);

	SMPVoid HTTPClientNotifyRecv ( eHTTPClientErrorCode  nErrorCode,
		HSMPSocket hSocket,
		eHTTPClientContentType eType,
		SMPString* pLocation );

	SMPInt GetAndRemoveAliveServiceId(SMPString* InterfaceIPAddr);

	/************************************************************************/
	/* From GenericDevice                                                                     */
	/************************************************************************/
	/**
	*    This function returns the target device action information based on the given service name and action name.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pActionName, Action name
	* @return		  stActionInfo, action information
	* @see
	* @remark	None
	*/
	stActionInfo* SMPGetDeviceActionInfoMA(IN SMPString* pServiceType, IN SMPString* pActionName);

	/**
	*    This function returns the action list of the target device based on the given service name.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @return		  SMPList* device action information(stActionInfo) list
	* @see
	* @remark	None
	*/
	SMPList* SMPGetDeviceActionListMA(IN SMPString* pServiceType);

	/**
	*    This function returns the argument information of the given argument name
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pActionName, Action name
	* @param      [in] SMPString* pArgumentName, Argument name
	* @return		  stArgumentInfo*, argument information
	* @see
	* @remark	None
	*/
	stArgumentInfo* SMPGetDeviceArgumentInfoMA(IN SMPString* pServiceType, IN SMPString* pActionName, IN SMPString* pArgumentName);

	/**
	*    This function returns the detailed service  information of the target device based on the given service name.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @return		  stDetailServiceInfo*, detail service information
	* @see
	* @remark	None
	*/
	stDetailServiceInfo* SMPGetDeviceDetailServiceInfoMA(IN SMPString* pServiceType);

	/**
	*    This function returns the detailed state variable information of the given service name and state variable name.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @return		  stDetailStateVariableInfo*, detail state variable information
	* @see
	* @remark	None
	*/
	stDetailStateVariableInfo* SMPGetDeviceDetailStateVariableInfoMA(IN SMPString* pServiceType, IN SMPString* pStateVarName);

	/**
	*    This function returns the detailed device information of the target device.
	*
	* @return		  stDetailDeviceInfo*, detail device information
	* @see
	* @remark	None
	*/
	stDetailDeviceInfo* SMPGetDeviceInfoMA();

	/**
	*    This function returns the available traget device service information as a list.
	*
	* @return		  SMPList*, device service infomation(stDetailServiceInfo) list
	* @see
	* @remark	None
	*/
	SMPList* SMPGetDeviceServiceInfoListMA();

	/**
	*    This function return the list of target device state variables.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @return		  SMPList*, service statevariable infomation(stDetailStateVariableInfo) list
	* @see
	* @remark	None
	*/
	SMPList* SMPGetDeviceStateVariableInfoListMA(SMPString* pServiceType);

	SMPVoid SMPSendByeByeAndAlive( SMPVoid );

	/**
	*    This function helps to get state variable value
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @return		  SMPString*, StateVariableValue
	* @see
	* @remark	None
	*/
	SMPString* SMPGetStateVariableValue(SMPString* pServiceType, SMPString* pStateVarName);

	/**
	*    This function return the list of target device state variables.
	*
	* @param      [in] eGenicDeviceEventingMode eMode, eventing mode
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @return		  SMPList*, service statevariable infomation(stDetailStateVariableInfo) list
	* @see
	* @remark	None
	*/
	SMPUint SMPSendEvent(eGenicDeviceEventingMode eMode, SMPString* pServiceType, SMPList* pStateVarList);

	/**
	*    This function helps to send HTTP response packet.
	*
	* @param      [in] HSMPSocket socket, Socket of the destination device
	* @param      [in] SOAPMessage* pSOAPBody
	* @return		  SMPUint, If success, GD_CORE_SUCCESS will return otherwise GD_CORE_FAILED or etc will return.
	* @see
	* @remark	None
	*/
	HSMPSocket SMPSendSOAPResponsePacket(HSMPSocket socket, SOAPMessage* pSOAPBody);

	/*
	* This function helps to stop HTTP request packet.\n
	*
	* @param	[In] HSMPSocket, socket FD number.
	* @return 	SMPVoid, none
	* @see
	* @remark	None
	*/
	SMPVoid SMPStopSOAPResponsePacket(HSMPSocket hSocket);

	/**
	*    This function helps to send HTTP response packet.
	*
	* @param      [in] HSMPSocket socket, Socket of the destination device
	* @param      [in] SMPUint size, packet size
	* @param      [in] SMPString* packet, packet string
	* @return		  HSMPSocket, If success socket fd number will return otherwise -1 or etc will return.
	* @see
	* @remark	None
	*/
	HSMPSocket SMPSendHTTPResponsePacket(HSMPSocket socket, SMPUint size, BufferPtr* packet);

	/**
	*    This function helps to send HTTP request packet.
	*
	* @param      [in] HSMPSocket socket, Socket of the destination device
	* @param      [in] SMPUint size, packet size
	* @param      [in] SMPString* packet, packet string
	* @return		  HSMPSocket, If success socket fd number will return otherwise -1 or etc will return.
	* @see
	* @remark	None
	*/
	HSMPSocket SMPSendHTTPRequestPacket(SMPString* addr, SMPUint port, SMPUint size, BufferPtr* packet);

	/*
	* This function helps to stop SOAP request packet.\n
	*
	* @param	[In] HSMPSocket, socket FD number.
	* @return 	SMPVoid, none
	* @see
	* @remark	None
	*/
	SMPVoid SMPStopHTTPPacket( HSMPSocket hSocket );

	/**
	*    This function helps to send Chunked HTTP response packet.
	*
	* @return		  HSMPSocket, If success socket fd number will return otherwise -1 or etc will return.
	* @see
	* @remark	None
	*/
	HSMPSocket SMPSendChunkedHTTPResponsePacket(	eHTTPClientContentType eType,
		SMPString* pLocation,
		SMPAny* pBufferPointer,
		SMPUint64 nStartOffset,
		SMPUint64 nSize,
		HSMPSocket hSocket,
		SMPString* pHeader);

	/**
	*    This function helps to send Chunked HTTP Request packet.
	*
	* @return		  HSMPSocket, If success socket fd number will return otherwise -1 or etc will return.
	* @see
	* @remark	None
	*/
	HSMPSocket SMPSendChunkedHTTPRequestPacket(	eHTTPClientContentType eType,
		SMPString* pLocation,
		SMPAny* pBufferPointer,
		SMPUint64 nStartOffset,
		SMPUint64 nSize,
		SMPString* pHeader,
		SMPString* pIPAddr,
		SMPPort nPort);

	/*
	* This function helps to stop Chunked HTTP packet.\n
	*
	* @param	[In] HSMPSocket, socket FD number.
	* @return 	SMPVoid, none
	* @see
	* @remark	None
	*/
	SMPVoid SMPStopChunkedHTTPPacket( HSMPSocket hSocket );

	/**
	*    This function helps to set state variable value with event
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @param      [in] SMPString* pStateVarValue, State variable value
	* @return		  SMPUint, If success, GD_CORE_SUCCESS will return otherwise GD_CORE_FAILED or etc will return.
	* @see
	* @remark	None
	*/
	SMPUint SMPSetStateVariableValue(SMPString* pServiceType, SMPString* pStateVarName, SMPString* pStateVarValue);

	/**
	*    This function helps to set state variable value without event
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @param      [in] SMPString* pStateVarValue, State variable value
	* @return		  SMPUint, If success, GD_CORE_SUCCESS will return otherwise GD_CORE_FAILED or etc will return.
	* @see
	* @remark	None
	*/
	SMPUint SMPSetStateVariableValueWithoutEvent(SMPString* pServiceType, SMPString* pStateVarName, SMPString* pStateVarValue);

	/**
	*    This function send a packet as chunked transfer method. So size argument is optional.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @param      [in] SMPString* pStateVarValue, State variable value
	* @return		  SMPUint, If success, GD_CORE_SUCCESS will return otherwise GD_CORE_FAILED or etc will return.
	* @see
	* @remark	None
	*/
	// This function send a packet as chunked transfer mehod. So size argument is optional.
	// Argument eHTTPClientContentType eType :
	// typedef enum enum_HTTPClientContentType
	// {
	// HTTPCLIENT_CONTENT_TYPE_BUFFER,
	// HTTPCLIENT_CONTENT_TYPE_FILE,
	// } eHTTPClientContentType
	// Argument SMPString* pLocation :
	// file path
	// Argument SMPAny* pBufferPointer :
	// for buffer or memory
	// Argument SMPUint nStartOffset :
	// Start offset of file and memory (bytes)
	// Argument SMPUint nSize :
	// file size, buffer size, memory size
	// Argument HSMPSocket hSocket :
	// accepted socket
	// Argument SMPString* pHeader :
	// Header for the chunked responses
	//## operation SMPStartChunkedHTTPClient(eHTTPClientContentType,SMPString*,SMPAny*,SMPUint,SMPUint,HSMPSocket,SMPString*,SMPNotifyChunkedStatusCallback)
	HSMPSocket SMPStartChunkedHTTPClient(eHTTPClientContentType eType, SMPString* pLocation, SMPAny* pBufferPointer, SMPUint nStartOffset, SMPUint nSize, HSMPSocket hSocket, SMPString* pHeader);

	/**
	*    This function send a packet as chunked transfer method. So size argument is optional.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @param      [in] SMPString* pStateVarValue, State variable value
	* @return		  SMPUint, If success, GD_CORE_SUCCESS will return otherwise GD_CORE_FAILED or etc will return.
	* @see
	* @remark	None
	*/
	// This function send a packet as chunked transfer mehod. So size argument is optional.
	// Argument eHTTPClientContentType eType :
	// typedef enum enum_HTTPClientContentType
	// {
	// HTTPCLIENT_CONTENT_TYPE_BUFFER,
	// HTTPCLIENT_CONTENT_TYPE_FILE,
	// } eHTTPClientContentType
	// Argument SMPString* pLocation :
	// file path
	// Argument SMPAny* pBufferPointer :
	// for buffer or memory
	// Argument SMPUint nStartOffset :
	// Start offset of file and memory (bytes)
	// Argument SMPUint nSize :
	// file size, buffer size, memory size
	// Argument SMPString* pHeader :
	// header
	//## operation SMPStartChunkedHTTPClient(eHTTPClientContentType,SMPString*,SMPAny*,SMPUint,SMPUint,SMPString*,SMPString*,SMPPort,SMPNotifyChunkedStatusCallback)
	HSMPSocket SMPStartChunkedHTTPClient(eHTTPClientContentType eType, SMPString* pLocation, SMPAny* pBufferPointer, SMPUint nStartOffset, SMPUint nSize, SMPString* pHeader, SMPString* pIPAddr, SMPPort nPort);

	/*
	* This function helps to stop HTTP request packet.\n
	*
	* @param	[In] HSMPSocket, socket FD number.
	* @return 	SMPVoid, none
	* @see
	* @remark	None
	*/
	SMPVoid SMPStopChunkedHTTPClient(HSMPSocket hSocket);

	SMPVoid SMPHandleAddedInterface(SMPString *InterfaceAddr);


	SMPVoid SMPHandleRemovedInterface(SMPString *InterfaceAddr);

	SMPUint SMPSetStateVariableModerated(SMPString* pServiceType,
											SMPString* pStateVarName,
											SMPInt pStateVarValue);
	SMPString* GetDescriptionField(SMPString* pTagName);
	SMPString* GetDescriptionField(SMPString* pServiceName, SMPString* pTagName);

	SMPString* SMPGetFriendlyName();
	
	CORE_ERROR_CODE SMPSetFriendlyName(SMPString* pFriendlyName);
	
	SMPString* SMPGetDeviceUDN();
	
	CORE_ERROR_CODE SMPSetDeviceUDN(SMPString* pDeviceUDN);

	SMPList* SMPGetIconList();

	static SMPInt _DoNothing ( SMPAny* pUserData );

	
	/**
	* This function is used to set the SSDP additional headers to the UPnPControlDevice object. 
	*
	* @param	pList
	*			[IN] SSDP headers list.
	*
	* @return	None
	*
	* @see		RemoveNewSSDPHeader, AddNewSSDPHeader
	*
	* @remark  
	*
	* @ingroup 
	*
	*/
	SMPVoid SetAdditionalSSDPHeaders( SMPList* pList ) ;

	//ACL RELATED STUFFF 
	#if defined(ENABLE_ACL)
	SMPInt  SMPACLGetNewDeviceIndex( SMPInt*  pNewDeviceIdx);
	SMPInt SMPACLFindEntry(SMPAclType nAclType, const SMPString* pStrMAC);
	SMPInt SMPACLAddEntry(SMPAclType aclType,SMPString*  pstrMacAddr,SMPString* pstrIPAddr,SMPString* pstrDevName);
	SMPInt SMPACLDelEntry(SMPAclType aclType,SMPString*  pstrMacAddr,SMPString* pstrIPAddr,SMPString* pstrDevName);
	SMPInt SMPACLSwpEntry(SMPAclType aclType,SMPString*  pstrMacAddr,SMPString* pstrIPAddr,SMPString* pstrDevName);

	SMPInt SMPACLAddDevNameFilterRule( SMPString* pPattern, SMPInt b_include, SMPString* pRejectChars );
	SMPInt SMPACLRemoveDevNameFilterRule( SMPString* pattern, SMPString* reject_chars );
	SMPInt SMPACLRemoveAllDevNameFilterRule( SMPVoid  );
	SMPInt SMPACLGetDevNameFilterCount( SMPInt* nsFilterCount );
	SMPInt SMPACLGetDevNameFilterRule(  SMPAppList** pDevNameFilters );

	SMPInt SMPACLLoadFromFile(SMPString*  pstrFilePath);
	SMPInt SMPACLSaveToFile(SMPString*  pstrFilePath);
	SMPInt SMPACLSetMode(SMPAclMode aclMode);
	SMPAclMode SMPACLGetMode(SMPInt* aclMode);
	SMPInt SMPACLGetEntries(SMPAclType aclType,SMPInt* entry_num,SMPAppList** entry);
	SMPInt SMPACLGetEntryByIP(IN SMPAclType acl_type,IN const SMPChar* keyIPAddr, OUT SMPAppList** entryResponse);
	SMPInt SMPACLNotify(SMPAclEventNotificationType * notifyMesg);
	#endif

// edward 2012.08.21 merge from D3
/**
	Addtional Feature
	Send Alive Packet only one time via All NICs
	add by jaekyung on 2012/05/25
*/
	SMPVoid SendAliveTemporary(SMPVoid);	

private :
        SMPVoid SendUnAuthorisedErrorPacket(HTTPInfo* pHTTPInfo);

		SMPVoid SendErrorMsgForDeviceIconFile(IN HSMPSocket hSockFd);

		SMPString* GenerateDeviceIconCompletePath(UPnPIcon* pIcon);
			
		SMPVoid SendRequestDeviceIconFile(IN SMPString* pIconName, INCONST SMPString* szMimeType, IN HSMPSocket hSockFd );
			
		SMPVoid AcquireServiceLock();

		SMPVoid ReleaseServiceLock();

		SMPVoid CreateServiceLock();

		SMPVoid DeleteServiceLock();

		HSMPMutex ServiceLock;

		SMPServerHandlerID* m_nDeviceDescriporID;

private :

	
	#if defined(ENABLE_ACL)
	AccessControlInfo* mpAccessControlInfo;
	#endif

	/**
	* @brief	Profile instance
	*/
	DeviceProfile* mpDeviceProfile;

	/**
	* @brief	Service aggregator
	*/
	ServiceAggregator* mpServiceAggregator;

	/**
	* @brief This will be cyclic. assumed there wont be more than that services at a time... roll back
	*/
	SMPUint mServiceID;

	SMPUint					mBServiceID;				/**<  To hold the start of Service id */

	SMPUint					mEServiceID;				/**<  To hold the end of Service id */

	/**
	* @brief Request ID value
	*/
	SMPUint mRequestID;

	SMPUint					mBRequestID;				/**<  To hold the start of Service id */

	SMPUint					mERequestID;				/**<  To hold the end of Service id */


	/**
	* @brief Server Handler Callback for Search request
	*/
	ProfileServerCallback* mpSHCSearchRequest;

	/**
	* @brief Server Handler Callback for Description request
	*/
	ProfileServerCallback* mpSHCDescriptionRequest;

	/**
	* @brief Server Handler Callback for Description request
	*/
	ProfileServerCallback* mpSHIconRequest;

	/**
	* @brief Server Handler Callback for Multicast Notification request
	*/
	ProfileServerCallback* mpSHCMNotify;

	/**
	* @brief Server Callback ID list
	*/
	SMPList* mpServerCallbackIDList;

	/**
	* @brief Server Callback ID list
	*/
	SMPServerHandlerID mNetworkNotificationHandlerID;

	/**
	*    DMS Helper class, this class provides some string related DMS
	*
	* @see
	* @remark	None
	*
	*/
	///TODO:BALA DMSHelper* mpDMSHelper;  Since DMS is written using generic device this is removed
	UPnPHelper* mpUPnPHelper;

	/**
	*    Additional SSDP headers, used to send in the BYEBYE message.
	*
	* @see
	* @remark	None
	*
	*/
	SMPList* mpAdditionalSSDPHeaders ;
	
	/**
	* @brief Multicast Notification Book Keeping [USN, SEQ]list
	*/
	SMPList* mpMultiCastBookKeepingList;


	SMPList* mpAliverTimerList ;

	SMPString *profileName;
};


#endif // UPnPControlDevice_H

