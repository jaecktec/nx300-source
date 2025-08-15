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
* @file		HTTPMServer.h
* @brief		
* @author	Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPMServer_H
#define HTTPMServer_H

#include "HTTP.h"
#include "HTTPData.h"
#include "SMPSocket.h"
#include "SMPList.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


/*
	Multicast HTTP Server
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPMServer  : private SMPUncopyable 
class HTTPMServer
{

	private:

		static HTTPMServer * _instance;

		/** 
		Constructor
		*/
		HTTPMServer();

		/** 
		Destructor
		*/
		~HTTPMServer();

		SMPList * _SocketList;

		static SMPInt __SIListItemFree ( SMPAny* pUserData );

		SMPVoid AddSocketInterface(HSMPSocket p_socket, SMPString* p_InterfaceAddr);

		SMPVoid DeleteSocektInterface(HSMPSocket p_socket);

	public :
		/** 
		Create or Obtain the HTTPServer instance
		*/
		static HTTPMServer * GetInstance( SMPVoid );

		/** 
		Destroy the HTTPServer instance
		*/
		static void DestroyInstance( SMPVoid );


public :

		SMPString *FindInterfaceAddress(HSMPSocket p_socket);

		/*
		Start a Multicast HTTP Server
		@param [in] addr - ip
		@param [in] nPort - port number
		@return HSMPSocket
		*/
		HSMPSocket StartHTTPMUServer(SMPString *addr, SMPPort nPort);

		/*
		stop a Multicast HTTP Server
		@param [in] hServerSockfd
		*/
		void StopHTTPMUServer(HSMPSocket hServerSockfd);


		/*
		a UDP server callback
		@param [in] hSocket
		@param [in] type
		@param [in] event
		@param [in] errorCode
		@note - this is called by TCP/IP.
		*/
		static void HTTPMUServerCallback(HSMPSocket hSocket, SMPInt type, SMPInt event, SMPInt errorCode);

};

#endif

