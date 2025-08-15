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
* @file		GenericDevice.h
* @brief		The Interface for UPnPControlDevice
* @author	ChulSeung Kim (charles0.kim@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef _GenericDevice_H
#define _GenericDevice_H


#include "UPnPStructures.h"
#include "Generic.h"


class SOAPMessage;
class SMPList;
class SMPString;


/**
* @brief Eventing mode enum
* @see	  SMPUint SMPSendEvent(eGenicDeviceEventingMode eMode, SMPString* pServiceType, SMPString pStateVarName);
*/
typedef enum enum_EVENTING_MODE
{
	GD_EVENT_NOTIFY_ALL_SV = 400,
	GD_EVENT_NOTIFY_SINGLE_SV = 401,
	GD_EVENT_NOTIFY_MULTIPLE_SV = 402,
	GD_EVENT_NOTIFY_MULTICAST = 403,
	GD_EVENT_END
} eGenicDeviceEventingMode;


/* CORE Error code */
typedef enum enum_GenicDevice_ERROR_CODE
{
	GD_CORE_SUCCESS,										/* Success */
	GD_CORE_FAILED,											/* Failed */
	GD_CORE_INVALID_PARAM,								/* Invalid function argument */
}eGenicDeviceErrorCode;


/**
* @brief UPnPControlDevice Interface
*
*
*/
class GenericDevice : public Generic
{
////    Operations    ////
public :

	/**
	*    This function returns the taget device action information based on the given service name and action name.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pActionName, Action name
	* @return		  stActionInfo, action information
	* @see
	* @remark	None
	*/
    virtual stActionInfo* SMPGetDeviceActionInfoMA(IN SMPString* pServiceType, IN SMPString* pActionName) = 0;

	/**
	*    This function returns the action list of the target device based on the given service name.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @return		  SMPList* device action information(stActionInfo) list
	* @see
	* @remark	None
	*/
    virtual SMPList* SMPGetDeviceActionListMA(IN SMPString* pServiceType) = 0;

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
    virtual stArgumentInfo* SMPGetDeviceArgumentInfoMA(IN SMPString* pServiceType, IN SMPString* pActionName, IN SMPString* pArgumentName) = 0;

	/**
	*    This function returns the detailed service  information of the target device based on the given service name.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @return		  stDetailServiceInfo*, detail service information
	* @see
	* @remark	None
	*/
    virtual stDetailServiceInfo* SMPGetDeviceDetailServiceInfoMA(IN SMPString* pServiceType) = 0;

	/**
	*    This function returns the detailed state variable information of the given service name and state variable name.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @return		  stDetailStateVariableInfo*, detail state variable information
	* @see
	* @remark	None
	*/
    virtual stDetailStateVariableInfo* SMPGetDeviceDetailStateVariableInfoMA(IN SMPString* pServiceType, IN SMPString* pStateVarName) = 0;

	/**
	*    This function returns the detailed device information of the target device.
	*
	* @return		  stDetailDeviceInfo*, detail device information
	* @see
	* @remark	None
	*/
    virtual stDetailDeviceInfo* SMPGetDeviceInfoMA() = 0;

	/**
	*    This function returns the available traget device service information as a list.
	*
	* @return		  SMPList*, device service infomation(stDetailServiceInfo) list
	* @see
	* @remark	None
	*/
    virtual SMPList* SMPGetDeviceServiceInfoListMA() = 0;

	/**
	*    This function return the list of target device state variables.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @return		  SMPList*, service statevariable infomation(stDetailStateVariableInfo) list
	* @see
	* @remark	None
	*/
    virtual SMPList* SMPGetDeviceStateVariableInfoListMA(SMPString* pServiceType) = 0;


	virtual SMPVoid SMPSendByeByeAndAlive( SMPVoid ) = 0;

	/**
	*    This function helps to get state variable value
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @return		  SMPString*, StateVariableValue
	* @see
	* @remark	None
	*/
	virtual SMPString* SMPGetStateVariableValue(SMPString* pServiceType, SMPString* pStateVarName) = 0;

	/**
	*    This function helps to get Streaming URI value
	*
	* @return		  SMPString*, StateVariableValue
	* @see
	* @remark	None
	*/
//	virtual SMPString* SMPGetDeviceStreamingURIMA() = 0;

	/**
	*    This function return the list of target device state variables.
	*
	* @param      [in] eGenicDeviceEventingMode eMode, eventing mode
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPList* pStateVarName, State variable name
	* @return		  SMPList*, service statevariable infomation(stDetailStateVariableInfo) list
	* @see
	* @remark	None
	*/
    virtual SMPUint SMPSendEvent(eGenicDeviceEventingMode eMode, SMPString* pServiceType, SMPList* pStateVarlist) = 0;

	/**
	*    This function helps to send SOAP response packet.
	*
	* @param      [in] HSMPSocket socket, Socket of the destination device
	* @param      [in] SOAPMessage* pSOAPBody
	* @return		  HSMPSocket, If success socket fd number will return otherwise -1 or etc will return.
	* @see
	* @remark	None
	*/
    virtual HSMPSocket SMPSendSOAPResponsePacket(HSMPSocket socket, SOAPMessage* pSOAPBody) = 0;

	/*
	* This function helps to stop SOAP request packet.\n
	*
	* @param	[In] HSMPSocket, socket FD number.
	* @return 	SMPVoid, none
	* @see
	* @remark	None
	*/
	virtual SMPVoid SMPStopSOAPResponsePacket(HSMPSocket hSocket) = 0;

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
//	virtual HSMPSocket SMPSendHTTPResponsePacket(HSMPSocket socket, SMPUint size, SMPString* packet) = 0;
	virtual HSMPSocket SMPSendHTTPResponsePacket(HSMPSocket socket, SMPUint size, BufferPtr* packet) = 0;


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
	//virtual HSMPSocket SMPSendHTTPRequestPacket(SMPString* addr, SMPUint port, SMPUint size, SMPString* packet) = 0;
	virtual HSMPSocket SMPSendHTTPRequestPacket(SMPString* addr, SMPUint port, SMPUint size, BufferPtr* packet) = 0;

	/*
	* This function helps to stop SOAP request packet.\n
	*
	* @param	[In] HSMPSocket, socket FD number.
	* @return 	SMPVoid, none
	* @see
	* @remark	None
	*/
	virtual SMPVoid SMPStopHTTPPacket( HSMPSocket hSocket ) = 0;

	/**
	*    This function helps to send Chunked HTTP response packet.
	*
	* @return		  HSMPSocket, If success socket fd number will return otherwise -1 or etc will return.
	* @see
	* @remark	None
	*/
	virtual HSMPSocket SMPSendChunkedHTTPResponsePacket(	eHTTPClientContentType eType,
		SMPString* pLocation,
		SMPAny* pBufferPointer,
		SMPUint64 nStartOffset,
		SMPUint64 nSize,
		HSMPSocket hSocket,
		SMPString* pHeader) = 0;

	/**
	*    This function helps to send Chunked HTTP Request packet.
	*
	* @return		  HSMPSocket, If success socket fd number will return otherwise -1 or etc will return.
	* @see
	* @remark	None
	*/
	virtual HSMPSocket SMPSendChunkedHTTPRequestPacket(	eHTTPClientContentType eType,
		SMPString* pLocation,
		SMPAny* pBufferPointer,
		SMPUint64 nStartOffset,
		SMPUint64 nSize,
		SMPString* pHeader,
		SMPString* pIPAddr,
		SMPPort nPort) = 0;

	/*
	* This function helps to stop Chunked HTTP packet.\n
	*
	* @param	[In] HSMPSocket, socket FD number.
	* @return 	SMPVoid, none
	* @see
	* @remark	None
	*/
	virtual SMPVoid SMPStopChunkedHTTPPacket( HSMPSocket hSocket ) = 0;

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
    virtual SMPUint SMPSetStateVariableValue(SMPString* pServiceType, SMPString* pStateVarName, SMPString* pStateVarValue) = 0;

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
    virtual SMPUint SMPSetStateVariableValueWithoutEvent(SMPString* pServiceType, SMPString* pStateVarName, SMPString* pStateVarValue) = 0;

	/**
	*    This function send a packet as chunked transfer method. So size argument is optional.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @param      [in] SMPString* pStateVarValue, State variable value
	* @return 	HSMPSocket, socket FD number.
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
    // Header for the chunked resposponse
    //## operation SMPStartChunkedHTTPClient(eHTTPClientContentType,SMPString*,SMPAny*,SMPUint,SMPUint,HSMPSocket,SMPString*,SMPNotifyChunkedStatusCallback)
    virtual HSMPSocket SMPStartChunkedHTTPClient(eHTTPClientContentType eType, SMPString* pLocation, SMPAny* pBufferPointer, SMPUint nStartOffset, SMPUint nSize, HSMPSocket hSocket, SMPString* pHeader) = 0;

	/**
	*    This function send a packet as chunked transfer method. So size argument is optional.
	*
	* @param      [in] SMPString* pServiceType, Service type
	* @param      [in] SMPString* pStateVarName, State variable name
	* @param      [in] SMPString* pStateVarValue, State variable value
	* @return 	HSMPSocket, socket FD number.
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
    virtual HSMPSocket SMPStartChunkedHTTPClient(eHTTPClientContentType eType, SMPString* pLocation, SMPAny* pBufferPointer, SMPUint nStartOffset, SMPUint nSize, SMPString* pHeader, SMPString* pIPAddr, SMPPort nPort) = 0;

	/*
	* This function helps to stop HTTP request packet.\n
	*
	* @param	[In] HSMPSocket, socket FD number.
	* @return 	SMPVoid, none
	* @see
	* @remark	None
	*/
	virtual SMPVoid SMPStopChunkedHTTPClient(HSMPSocket hSocket) = 0;

	virtual SMPUint SMPSetStateVariableModerated(SMPString* pServiceType,
											SMPString* pStateVarName,
											SMPInt pStateVarValue) = 0;
};


#endif

