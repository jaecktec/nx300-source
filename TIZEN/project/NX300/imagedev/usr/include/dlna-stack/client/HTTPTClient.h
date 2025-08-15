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
* @file		HTTPTClient.h
* @brief		This file has the declarations for HTTPTClient class
* @author	Hochul shin ( darkblue@samsung.com ) 
* @version	$1.0$
*/


/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef _HTTPTCLIENT_H
#define _HTTPTCLIENT_H 


#include "CommPAL.h"
#include "HTTP.h"
#include "HTTPData.h"
#include "HTTPInfo.h"
//#include "HTTPClientService.h"
////#include "DlnaDef.h"
#include "SMPString.h"
#include "HTTPTClientHandler.h"
#include "Generic.h"
#include "ProfileServerCallback.h"
#include "ProfileClientCallback.h"

class HTTPClientManager;
class HTTPData;

// This class manages with HTTP Client.

class HTTPTClient  {


private :
    
	/*@	
	* a constructor of HTTPClient
	@see HTTPClientService
	*/
    HTTPTClient();
    
    /*
	* a destructor of HTTPClient
	@see HTTPClientService
	*/
    ~HTTPTClient();

public :

	/*@
	GetInstance
	This method get the HTTP Client instance.If will create if it is not created already
	*/
    static HTTPTClient* GetInstance( SMPVoid );
    
	/*@
	DestroyInstance
	This method destroy the HTTP Client instance.
	*/
    static SMPVoid DestroyInstance( SMPVoid );

	/*@
	HTTPClientCallback
	This method is the callback function for read, write and close of client socket registration and called by a TCP/IP protocol stack.
	@param	[in] hSocket : a client socket Handle of the socket
	@param  [in] SocketType : Socket type like Multicast, Unicast, HTTP...
	@param  [in] nEvent : Socket event type SOCKET_READ, SOCKET_WRITE...
	@param  [in] errorcode
	*/
    static SMPVoid HTTPClientCallback(HSMPSocket hSocket, SMPInt SocketType, SMPInt nEvent, SMPInt nErrorCode);
    
	/*@
	HandlePacket
	This function parses the header and call the corresponding handler.
	@param	[in] HTTPData* : HTTPData class instance which is having header and body content
	*/
    static SMPUint HandlePacket(HTTPData* pHttpData);
    
	/*@
	ProcessChunkedBody
	This function parses the Chunked body data.
	@param	[in] HTTPData* : HTTPData class instance which is having header and body content
	*/

    static SMPUint ProcessChunkedBody(HTTPData * pHttpData);
    
	/*@
	Receive and handle incoming packet. This function deals with partial packets and chunked encoding.
	@param	[in] gSocketId : a client socket
	@return BOOL if success, TRUE
	@see	HTTPManager
	@see	HTTPUtility
	@see	HTTPData
	@see	Packetlink
	*/
    static SMPUint ProcessHTTPClientPacket(HSMPSocket hSocket);
    
  	/*@
	StartChunkedHTTPClient
	This method is to send the http data using chunked encoding.Differnt types of services can use the call with different arguments.
		typedef enum enum_HTTPClientContentType
		{
			HTTPCLIENT_CONTENT_TYPE_BUFFER,
			HTTPCLIENT_CONTENT_TYPE_FILE,
		} eHTTPClientContentType
	@param	[in] eType : eHTTPClientContentType type
	@param  [in] pLocation : Location of the file
	@param  [in] pBufferPointer : buffer to send if location is invalid
	@param  [in] nStartOffset : offset to start in the buffer if memory
	@param  [in] nDataSize : sizeof the data if >0 -> boundary for file or memory  else default to chunked encoding
	@param  [in] hSocket : socket 
	@param  [in] pHeader : heade to send 
	@param  [in] pCallback : callback to notify about the status of request
	*/
    HSMPSocket  StartChunkedHTTPClient(
		eHTTPClientContentType eType, 
		SMPString* pLocation, 
		SMPAny* pBufferPointer, 
		SMPUint64 nStartOffset, 
		SMPUint64 nDataSize, 
		HSMPSocket hSocket, 
		SMPString* pHeader, 
		ProfileClientCallback* pNotifyCallback);
    
   /*@
	StartChunkedHTTPClient
	This method is to send the http data using chunked encoding.Differnt types of services can use the call with different arguments.
		typedef enum enum_HTTPClientContentType
		{
			HTTPCLIENT_CONTENT_TYPE_BUFFER,
			HTTPCLIENT_CONTENT_TYPE_FILE,
		} eHTTPClientContentType
	@param	[in] eType : eHTTPClientContentType type
	@param  [in] pLocation : Location of the file
	@param  [in] pBufferPointer : buffer to send if location is invalid
	@param  [in] nStartOffset : offset to start in the buffer if memory
	@param  [in] nDataSize : sizeof the data if >0 -> boundary for file or memory  else default to chunked encoding
	@param  [in] pIPAddr : IpAddress of the server
	@param  [in] nPort	 : port of to send the data
	@param  [in] pHeader : heade to send 
	@param  [in] pCallback : callback to notify about the status of request
	*/
    HSMPSocket  StartChunkedHTTPClient(
		eHTTPClientContentType eType, 
		SMPString* pLocation, 
		SMPAny* pBufferPointer, 
		SMPUint64 nStartOffset, 
		SMPUint64 nDataSize, 
		SMPString* pHeader, 
		SMPString* pIPAddr, 
		SMPPort nPort, 
		ProfileClientCallback* pNotifyCallback);

	/*@
	StartHTTPClient
	This method creates client socket, send packet to a server, receive packets from a server, and call registered handlers.
	@param      [in] pIPAddr : A server's IP address
	@param      [in] nPort	: a server port number
	@param      [in] nSize	: The length of packet to send
	@param      [in] packet	: packet. After this method, this packet should be released.
	@param      [in] pCallback		: Service reference that requests sending and receiving.				  
	@param      [in] pStatusNotifyCallback : HTTPTClient notifies status of transfer by this callback
	@return 	HSMPSocket socketID. If failed, -1 will return
	*/
	HSMPSocket StartHTTPClient(SMPString* pIPAddr, SMPInt nPort, SMPSize nSize, BufferPtr* pPacket, ProfileServerCallback* pResCallback, ProfileClientCallback* pStatusNotifyCallback );
	
	/*@
	StartHTTPClient
	This function sends the response data and this is called from device side that need to send reponse.
	@param      [in] hSocket : Handle of the Socket
	@param      [in] nSize	: The length of packet to send
	@param      [in] packet	: packet. After this method, this packet should be released.
	@param      [in] pStatusNotifyCallback : HTTPTClient notifies status of transfer by this callback
	*/
    HSMPSocket StartHTTPClient(HSMPSocket hSocket, SMPSize nSize, BufferPtr* pPacket, ProfileClientCallback* pStatusNotifyCallback );
    
	/*@
	StopChunkedHTTPClient
	This function stops the ongoing chunked encoding msg for the given socket.
	@param      [in] hSocket : Handle of the Socket
	*/
    SMPUint StopChunkedHTTPClient(HSMPSocket hSocket);
    
    /*@
	StopHTTPClient
	This function stops the on going client request for the given socket.
	@param      [in] hSocket : Handle of the Socket
	*/
    static SMPUint StopHTTPClient(HSMPSocket hSocket);

	/*@
	This function removes all resources related to a specific socket ID.
	@param [in] hSocket : socket ID.
	@see HTTPData
	@see HTTPInfo 
	@see ServiceManager
	*/
	static SMPVoid ClearResourcesBySocket(HSMPSocket hSocket);

	static SMPUint HandleImmediateCloseModeConnection(HSMPSocket hSocket);

private :
	SMPUint __StopHTTPClient(HSMPSocket hSocket);

	SMPUint __StopChunkedHTTPClient(HSMPSocket hSocket);

    /*Instatnce Varible to store the HTTP Client singletone instance*/
	static HTTPTClient * _instance;

	/*Static interger which is used to generate uniqueid which will be appended o file name when memory 
	is sent using chunked encoding */
	static SMPUint nFileNo;
};


#endif  

