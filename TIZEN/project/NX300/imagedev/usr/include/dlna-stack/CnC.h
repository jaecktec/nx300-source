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
* @file		CnC.h
* @brief	CnC layer wrapper class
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



#ifndef CnC_H
#define CnC_H


#include "BasicPAL.h"
#include "CommPAL.h"
#include "CnCErrorCode.h"
#include "Generic.h"
#include "HTTPServerPacketHandler.h"
#include "HTTPServerNetworkHandler.h"
#include "ProfileServerCallback.h"
#include "ProfileClientCallback.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



class HTTPServerPacketHandler;


/**
* @brief Control and Communication layer wrapper class
*
* This class provides utility functions to core layer and wrapping layer.
*/
class CnC
{
public :
	/**
	* @brief	This API get the configuration for given name if exists.
	*
	* @return	None.
	* @param 	[in] pName - configuration field name
	* @remark	None
	* @ingroup	CnC	
	*
	*/
	static SMPString* SMPSUGetConfigurationMA(SMPString* pName);

	/**
	* @brief	This API Set the current running configuration for the given configuration parameter.
	*
	* @return	SMPVoid
	* @param 	[in] pName : Configuration parameter name
	* @param 	[in] pValue : Configuration value
	* @remark
	* @ingroup	CnC	
	*/

	static SMPVoid SMPSUSetConfiguration(SMPString* pName , SMPString* pValue);


	/**
	* @brief   This API initializes the SMP.
	*
	* 			GUI should invoke this API to start the SMP stack. After calling this API, the PAL and Utiliti component will be created.
	*
	* @return	SMPInt, If success, CNC_SUCCESS will return otherwise CNC_FAILED or etc will return.
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static SMPUint SMPSUInitializeSMP( SMPVoid );

	/**
	* @brief   This API terminates the SMP stack.
	*
	* @return	None
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static SMPVoid SMPSUTerminateSMP( SMPVoid );

	/**
	* @brief   This API helps to send HTTP-MU packet.
	*
	* @param    [in] SMPString* addr, IP address format : X.X.X.X, ex) 192.168.1.11, 165.213.224.112
	* @param    [in] SMPInt port, port number
	* @param    [in] SMPInt size, Actual size of the packet in bytes.
	* @param    [in] SMPString * packet, contents of packet
	* @return	HSMPSocket, socket descriptor number, If failed return -1
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static HSMPSocket SMPSendHttpMUPacket(SMPString* addr, SMPInt port, SMPInt size, SMPString * packet, SMPString* pInterfaceIPAddr);

	/**
	* @brief   This API helps to send Immediate HTTP-MU packet.
	*
	* @param    [in] SMPString* addr, IP address format : X.X.X.X, ex) 192.168.1.11, 165.213.224.112
	* @param    [in] SMPInt port, port number
	* @param    [in] SMPInt size, Actual size of the packet in bytes.
	* @param    [in] SMPString * packet, contents of packet
	* @return	HSMPSocket, socket descriptor number, If failed return -1
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static SMPBool SMPSendImmediateHttpMUPacket(SMPString* addr, SMPInt port, SMPInt size, SMPString * packet, SMPString* pInterfaceIPAddr);

	/**
	* @brief   This API helps to send HTTP-MU packet.
	*
	* @param    [in] SMPSocket socket, Socket of the destination device
	* @param    [in] SMPInt size, Actual size of the packet in bytes.
	* @param    [in] SMPString * packet, contents of packet
	* @return	HSMPSocket, socket descriptor number, If failed return -1
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static HSMPSocket SMPSendHttpMUPacket(HSMPSocket hSocket, SMPInt size, SMPString * packet, SMPString* pInterfaceIPAddr);

	/**
	* @brief   This function helps to stop HTTP-MU packet seding.
	*
	* @param    [in] SMPSocket socket, Socket of the destination device
	* @return	None
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static SMPVoid SMPStopHTTPMUClient ( HSMPSocket hSocket );

    /**
	* @brief   This function helps to send HTTP request packet.
	*
	* @param    [in] SMPString* addr, IP address format : X.X.X.X, ex) 192.168.1.11, 165.213.224.112
	* @param    [in] SMPInt port, port number
	* @param    [in] SMPInt size, Actual size of the packet in bytes.
	* @param    [in] SMPString * packet, contents of packet
	* @param    [in] ProfileServerCallback<Generic>* pResponseReceiverCallback, The callback will handle response of request.
	* @param    [in] ProfileClientCallback<Generic>* pStatusNotificationCallback, The result of packet sending will be delivered to sender by callback.
	* @return	HSMPSocket, socket descriptor number, If failed return -1
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static HSMPSocket SMPSendHttpRequestPacket(SMPString* addr,
		SMPUint port,
		SMPUint size,
		BufferPtr* packet,
		ProfileServerCallback* pResponseReceiverCallback,
		ProfileClientCallback* pStatusNotificationCallback );

    /**
	* @brief 	This function helps to send HTTP response packet.
	*
	* @param    [in] SMPSocket socket, Socket of the destination device
	* @param    [in] SMPInt size, Actual size of the packet in bytes.
	* @param    [in] SMPString * packet, contents of packet
	* @param    [in] ProfileClientCallback<Generic>* pStatusNotificationCallback, The result of packet sending will be delivered to sender by callback.
	* @return	HSMPSocket, socket descriptor number, If failed return -1
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static HSMPSocket SMPSendHttpResponsePacket(HSMPSocket socket,
		SMPUint size,
		BufferPtr* packet,
		ProfileClientCallback* pStatusNotificationCallback );

	/**
	* @brief	This function helps to stop HTTP packet seding.
	*
	* @param    [in] SMPSocket socket, Socket of the destination device
	* @return	None
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
    static SMPVoid SMPStopHTTPClient ( HSMPSocket hSocket );

    /**
	* @brief	This function helps to send HTTP-U packet.
	*
	* @param    [in] SMPString* addr, IP address format : X.X.X.X, ex) 192.168.1.11, 165.213.224.112
	* @param    [in] SMPInt port, port number
	* @param    [in] SMPInt size, Actual size of the packet in bytes.
	* @param    [in] SMPString * packet, contents of packet
	* @return	HSMPSocket, socket descriptor number, If failed return -1
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static HSMPSocket SMPSendHttpUPacket(SMPString* addr, SMPUint port, SMPUint size, SMPString* packet);

	/**
	* @brief	This function helps to send HTTP-U packet.
	*
	* @param    [in] SMPString* addr, IP address format : X.X.X.X, ex) 192.168.1.11, 165.213.224.112
	* @param    [in] SMPInt port, port number
	* @param    [in] SMPInt size, Actual size of the packet in bytes.
	* @param    [in] SMPString * packet, contents of packet
	* @return	HSMPSocket, socket descriptor number, If failed return -1
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static SMPBool SMPSendImmediateHttpUPacket(SMPString* addr, SMPUint port, SMPUint size, SMPString* packet);


	/**
	* @brief    This function Finds the HTTPServerPacketHandler for the given Handle
	*
	*
	* @param    [in] SMPServerHandlerID
	* @return	Pointer to HTTPServerPacketHandler
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static HTTPServerPacketHandler* SMPServerFindHttpHandler( SMPServerHandlerID handle );

	/**
	* @brief    This function helps to register handler that charge of packet handle for specific URL.
	*
	* 			The server will find handler with incoming URL matching.
	* 			Additionally, the pDescription is used to inform about URL information to user.
	* 			At authorization process, the description of URL is need to notify the new client with  request item.
	*
	* @param    [in] HTTPServerPacketHandler* pHTTPServerPacketHandler, For TCP, the URL of ServerHandler will be filled with new URL from ServerHandlerManager.
	* @return	SMPServerHandlerID, server handler id number, If failed, return 0
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static SMPServerHandlerID SMPServerAddHttpHandler(HTTPServerPacketHandler* pHTTPServerPacketHandler);

	/**
	* @brief    This API helps to register handler that charge of packet handle for specific URL.
	*
	* 			The server will find handler with incoming URL matching.
	* 			Additionally, the pDescription is used to inform about URL information to user. At authorization process, the description of URL is need to notify the new client with  request item.
	*
	* @param    [in] HTTPServerPacketHandler* pHTTPServerPacketHandler, For TCP, the URL of ServerHandler will be filled with new URL from ServerHandlerManager.
	* @return	SMPServerHandlerID, server handler id number, If failed, return 0
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static SMPServerHandlerID SMPServerAddHttpMUHandler(HTTPServerPacketHandler* pHTTPServerPacketHandler);

	/**
	* @brief   This function helps to register handler that charge of packet handle for specific URL.
	*
	* 			The server will find handler with incoming URL matching.
	* 			Additionally, the pDescription is used to inform about URL information to user. At authorization process, the description of URL is need to notify the new client with  request item.
	*
	* @param    [in] HTTPServerPacketHandler* pHTTPServerPacketHandler, For TCP, the URL of ServerHandler will be filled with new URL from ServerHandlerManager.
	* @return	SMPServerHandlerID, server handler id number, If failed, return 0
	* @see
	* @remark	None
	* @ingroup	CnC		
	*/
	static SMPServerHandlerID SMPServerAddHttpUHandler(HTTPServerPacketHandler* pHTTPServerPacketHandler);

	/**
	* @brief    This function helps to remove handler.
	*
	* @param    [in] SMPServerHandlerID handle, Handle of the added server.
	* @return	None
	* @see
	* @remark	None
	* @ingroup	CnC		
	*
	*/
	static SMPVoid SMPServerRemoveHandler(SMPServerHandlerID handle);

	/**
	* @brief     This function helps to register network notification handler
	*
	* @param    [in] Pointer to pHTTPServerNetworkHandler
	* @return	SMP Serve rHandler ID
	* @see
	* @remark	None
	* @ingroup	CnC		
	*
	*/
	
	static SMPServerHandlerID SMPServerAddHttpNetworkHandler(HTTPServerNetworkHandler* pHTTPServerNetworkHandler);

	/**
	* @brief    This function helps to remove Network notification handler
	*
	* @param    [in] SMPServerHandlerID handle
	* @return	SMPVoid
	* @see
	* @remark	None
	* @ingroup	CnC		
	*
	*/
	static SMPVoid SMPServerRemoveNetworkHandler(SMPServerHandlerID handle);

    /**
	* @brief   This function provides response sending method for file and memory buffer
	*
	* @param    [in] eHTTPClientContentType eType :
	*						typedef enum enum_HTTPClientContentType
	*						{
	*							HTTPCLIENT_CONTENT_TYPE_BUFFER,
	*							HTTPCLIENT_CONTENT_TYPE_FILE,
	*						} eHTTPClientContentType
	* @param    [in] SMPString* pLocation, file path
	* @param    [in] SMPAny* pBufferPointer, for buffer or memory
	* @param    [in] SMPUint64 nStartOffset, Start offset of file and memory (bytes)
	* @param    [in] SMPUint64 nDataSize, file size, buffer size, memory size
	* @param    [in] SMPString* pHeader, Header for the chunked resposponse
	* @param    [in] SMPNotifyChunkedStatusCallback pCallback,
	*						(SMPNotifyChunkedStatusCallback*)(eHTTPClientErrorCode error, HSocket socket, eHTTPClientContentType eType, SMPString* pLocation)
	* @return	HSMPSocket, socket descriptor number, If failed return -1
	* @see
	* @remark	None
	* @ingroup	CnC			
	*/
    static HSMPSocket SMPStartChunkedHTTPClient (	eHTTPClientContentType eType,
    															SMPString* pLocation,
    															SMPAny* pBufferPointer,
    															SMPUint64 nStartOffset,
    															SMPUint64 nDataSize,
    															HSMPSocket hSocket,
    															SMPString* pHeader,
    															ProfileClientCallback* pCallback );

	/**
	* @brief   This function provides sending request(POST) method for file and memory buffer
	*
	* @param    [in] eHTTPClientContentType eType :
	*						typedef enum enum_HTTPClientContentType
	*						{
	*							HTTPCLIENT_CONTENT_TYPE_BUFFER,
	*							HTTPCLIENT_CONTENT_TYPE_FILE,
	*						} eHTTPClientContentType
	* @param    [in] SMPString* pLocation, file path
	* @param    [in] SMPAny* pBufferPointer, for buffer or memory
	* @param    [in] SMPUint64 nStartOffset, Start offset of file and memory (bytes)
	* @param    [in] SMPUint64 nDataSize, file size, buffer size, memory size
	* @param    [in] SMPString* pHeader, Header for the chunked resposponse
	* @param    [in] SMPString* pIPAddr, IP address of target
	* @param    [in] SMPPort nPort, port number of target
	* @param    [in] SMPNotifyChunkedStatusCallback pCallback,
	*						(SMPNotifyChunkedStatusCallback*)(eHTTPClientErrorCode error, HSocket socket, eHTTPClientContentType eType, SMPString* pLocation)
	* @return	HSMPSocket, socket descriptor number, If failed return -1
	* @see
	* @remark	None
	* @ingroup	CnC			
	*/
    static HSMPSocket SMPStartChunkedHTTPClient (	eHTTPClientContentType eType,
    															SMPString* pLocation,
    															SMPAny* pBufferPointer,
    															SMPUint64 nStartOffset,
    															SMPUint64 nSize,
    															SMPString* pHeader,
    															SMPString* pIPAddr,
    															SMPPort nPort,
    															ProfileClientCallback* pCallback );

	/**
	* @brief   Stop Chunked transfer
	*
	* @param    [in] HSMPSocket hSocket, socket descriptor number
	* @return	None
	* @see
	* @remark	None
	* @ingroup	CnC			
	*/
	static SMPVoid SMPStopChunkedHTTPClient ( HSMPSocket hSocket );

	static HSMPSocket SMPCheckServerForBind( SMPString* pszIPAddr, SMPPort nPort, SMPString* pszServerType ) ;
	
	static SMPBool SMPStopServerForBind( HSMPSocket nSocket ) ;
private:
	static HSMPSocket SMPStartTServerForBind( SMPString* pszIPAddr, SMPPort nPort ) ;

	static HSMPSocket SMPStartUServerForBind( SMPString* pszIPAddr, SMPPort nPort ) ;

	static HSMPSocket SMPStartStreamingServerForBind( SMPString* pszIPAddr, SMPPort nPort ) ;



};

// edward 2012.08.13 code fix for porting from D3 to linux
//class Argument : private SMPUncopyable
class Argument
{
public:

	/**
	* @brief   Constructor for Argument Class
	*
	* @return	None
	* @see
	* @remark	None
	* @ingroup	Argument		
	*/
	Argument()
	{
		pszName = NULL;
		pszValue = NULL;
	}

	/**
	* @brief   Destructor for Argument Class
	*
	* @return	None
	* @see
	* @remark	None
	* @ingroup	Argument		
	*/
	
	~Argument()
	{
		if (pszName) delete (pszName);
		if (pszValue) delete (pszValue);
	};
	
public :
	SMPString *pszName;
	SMPString *pszValue;
};

#endif // CnC_H

