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
* @file		HTTPTServer.h
* @brief		This file has declarations for HTTPTServer class.
* @author	Hochul Shin (darkblue@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPTServer_H
#define HTTPTServer_H

#include "HTTP.h"
#include "HTTPData.h"
#include "HTTPUtility.h"
#include "HTTPInfo.h"
#include <HTTPServerPacketHandler.h>
#include "SMPSocket.h"
#include "HTTPServerPacketHandlerManager.h"
#include "HTTPServerNetworkHandler.h"
#include "SMPUncopyable.h"



/*
	HTTP Server
*/
class HTTPTServer   : private SMPUncopyable
{

private:

	SMPList* mpWriteSocketList;

	static HTTPTServer * _instance;

	SMPList* mpNetworkNotificationHandlerList;

	SMPServerHandlerID mNetworkHandlerID;

	SMPList * _SocketList;

	static SMPInt __SIListItemFree ( SMPAny* pUserData );

	/** 
	Constructor
	*/
	HTTPTServer();

	/** 
	Destructor
	*/
	~HTTPTServer();

	SMPVoid AddSocketInterface(HSMPSocket p_socket, SMPString* p_InterfaceAddr);

	SMPVoid DeleteSocektInterface(HSMPSocket p_socket);

public :
	/** 
		Create or Obtain the HTTPTServer instance
	*/
	static HTTPTServer * GetInstance();

	/** 
		Destroy the HTTPTServer instance
	*/
	static SMPVoid DestroyInstance();

public :
	/*
	Start a HTTP Server
	@param [in] addr - ip
	@param [in] nPort - port number
	@return HSMPSocket
	*/
	HSMPSocket StartHTTPTServer(SMPString* addr, SMPPort nPort);

	/*
	stop a HTTP Server
	@param [in] hServerSockfd
	*/
	SMPVoid StopHTTPTServer(HSMPSocket hServerSockfd);

	/*
	a server callback
	@param [in] hSocket
	@param [in] type
	@param [in] event
	@param [in] errorCode
	@note - this is called by TCP/IP for an acceptance
	*/
	static SMPVoid HTTPTServerCallback(HSMPSocket hSocket, SMPInt type, SMPInt event, SMPInt errorCode);

	/*
	To deal with acceptance, this register an HTTPServerAcceptCallback function.
	@param [in] gSocketId
	@return Success - TRUE
	@see HTTPServerAcceptCallback
	*/
	SMPBool ProcessHTTPTAcceptHandler(HSMPSocket gSocketId);
	
	/*
	To deal with acceptance
	@param [in] gSocketId
	@return Success - TRUE
	@see ProcessHTTPTAcceptHandler
	*/
	static SMPVoid HTTPServerAcceptCallback(HSMPSocket hSocket, SMPInt type, SMPInt event, SMPInt errorCode);

	/*
	After the authorization, the result will be delivered to this function
	@param pHTTPInfo
	@param pServerHandler
	@param bResult, TRUE authorized 
	*/
	SMPVoid AuthResponseCallback(HTTPInfo* pHTTPInfo, HTTPServerPacketHandler* pServerHandler, SMPBool bResult);

	/*
	Send the error response to the client during receiving packets.
	@param pHTTPInfo
	*/
	SMPVoid _SendHTTPErrorResponse( HTTPInfo* pHTTPInfo, SMPUint nErrorCode );


	/*@
	Receive and handle incoming packet. This function deals with partial packets and chunked encoding.
	@param	[in] gSocketId : a client socket
	@return BOOL if success, TRUE
	@see	HTTPManager
	@see	HTTPUtility
	@see	HTTPData
	@see	Packetlink
	*/
	SMPBool ProcessHTTPTPacket(HSMPSocket gSocketId);

	/*@
	This function is called by ProcessHTTPTPacket() to call a Service Manager
	@param [in] *phttpdata : data storing a incoming packet.
	@return BOOL if success, TRUE
	@see HTTPData
	@see ProcessHTTPTPacket
	@see HTTPInfo
	@see ServiceManager
	*/
	SMPBool HandlePacket(	HTTPData *phttpdata);

	/*@
	This function removes all resources related to a specific socket ID.
	@param [in] acceptID : socket ID.
	@see HTTPData
	@see HTTPInfo
	@see ServiceManager
	*/
	SMPVoid ClearResourcesBySocket(HSMPSocket acceptID);

	/**
	* @brief
	*
	*/
	SMPInt RemoveWriteSocketFromList(HSMPSocket socketFd);

	/**
	* @brief
	*
	*/
	SMPServerHandlerID AddNetworkNotificationHandler(HTTPServerNetworkHandler* pHandler);

	/**
	* @brief
	*
	*/
	SMPVoid RemoveNetworkNotificationHandler(SMPServerHandlerID nID);

	private:

	/**
	* @brief
	*
	*/
	HTTPSocketWriteInfo* __GetSocketWriteInfo(HSMPSocket socketFd);


	/**
	* @brief
	*
	*/
	SMPServerHandlerID __GetServerHandlerID();

	SMPString *FindInterfaceAddress(HSMPSocket p_socket);
};

#endif // HTTPTServer_H

