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
* @file		HTTPUServer.h
* @brief		This file has declarations for HTTPUServer class.
* @author	Hochul Shin (darkblue@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPUServer_H
#define HTTPUServer_H

#include "HTTP.h"
#include "HTTPData.h"
#include "SMPSocket.h"
#include "SMPList.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"

/*
	an UDP HTTP Server
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPUServer   : private SMPUncopyable
class HTTPUServer
{
private:

	static HTTPUServer * _instance;

	/** 
	Constructor
	*/
	HTTPUServer();

	/** 
	Destructor
	*/
	~HTTPUServer();

	SMPList * _SocketList;

	static SMPInt __SIListItemFree ( SMPAny* pUserData );

	SMPVoid AddSocketInterface(HSMPSocket p_socket, SMPString* p_InterfaceAddr);

	SMPVoid DeleteSocektInterface(HSMPSocket p_socket);

public :

	SMPString *FindInterfaceAddress(HSMPSocket p_socket);

	/** 
	Create or Obtain the HTTPServer instance
	*/
	static HTTPUServer * GetInstance();

	/** 
	Destroy the HTTPServer instance
	*/
	static void DestroyInstance();

public :
	/*
	Start a UDP HTTP Server
	@param [in] addr - ip
	@param [in] nPort - port number
	@return HSMPSocket
	*/
	HSMPSocket StartHTTPUServer(SMPString *addr, SMPPort nPort);

	/*
	stop a UDP HTTP Server
	@param [in] hServerSockfd
	*/
	void StopHTTPUServer(HSMPSocket hServerSockfd);

	/*
	a UDP server callback
	@param [in] hSocket
	@param [in] type
	@param [in] event
	@param [in] errorCode
	@note - this is called by TCP/IP.
	*/
	static void HTTPUServerCallback(HSMPSocket hSocket, SMPInt type, SMPInt event, SMPInt errorCode);

};

#endif // HTTPUServer_H

