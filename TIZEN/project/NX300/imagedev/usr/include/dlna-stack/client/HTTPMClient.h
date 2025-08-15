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
* @file		HTTPMClient.h
* @brief		This file contains the definition of the class which manages the Multicast Client functionalities
* @author  	Ashok Channa	 (ashok.channa@samsung.com)
* @version	$1.0$
*/
/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef _HTTPMCLIENT_H
#define _HTTPMCLIENT_H

#include "PacketSendQ.h"
#include "SMPSocket.h"

/*
* A Multicast Client - Singleton class
*/
class PacketSenderQ;


class HTTPMClient
{
	public :

		/**
		These 2 API's are used to test in WINDOWS by enabling(defining) WINSOCKDEF
		*/
		static SMPInt createMultiClientSocket();
		static SMPInt CloseMultiClientSocket(SMPInt socket);


		/**
		 * @param		[in]addr - Address to where the multicast message has to be sent - char *
		 * @param		[in]nPort - Port to where the multicast message has to be sent - int
		 * @param		[in]nSize - Size of the packet to be sent - int
		 * @param		[in]packet - The packet to be sent - char *
		 * @return		[int]TRUE on success, FALSE on failure
		 * @warning		The socket used for sending is not closed in this function.
		 * @exception	None
		 * @see			None
		 * @remark		This function creates the multicast socket if it is not created only.\n
		 *				If the socket is already created then that socket only will be used.\n
		 *				When the socket is ready, the packet is sent using SocketSend.\n
		 *
		 */
		HSMPSocket StartHTTPMClient(SMPString * addr, SMPPort nPort, SMPInt nSize, SMPString * packet, SMPString* pInterfaceIPAddr);

		/**
		* @param		[in]addr - Address to where the multicast message has to be sent - char *
		* @param		[in]nPort - Port to where the multicast message has to be sent - int
		* @param		[in]nSize - Size of the packet to be sent - int
		* @param		[in]packet - The packet to be sent - char *
		* @return		[int]TRUE on success, FALSE on failure
		* @warning		The socket used for sending is not closed in this function.
		* @exception	None
		* @see			None
		* @remark		This function creates the multicast socket if it is not created only.\n
		*				If the socket is already created then that socket only will be used.\n
		*				When the socket is ready, the packet is sent using SocketSend.\n
		*
		*/
		SMPBool StartImmediateHTTPMClient(SMPString* addr,SMPPort nPort,SMPInt nSize,SMPString * packet, SMPString* pInterfaceIPAddr);

		/**
		 * @param		[in]hSocket - Socket to send multicast message
		 * @param		[in]nSize - Size of the packet to be sent - int
		 * @param		[in]packet - The packet to be sent - char *
		 * @return		[int]TRUE on success, FALSE on failure
		 * @warning		The socket used for sending is not closed in this function.
		 */
		HSMPSocket StartHTTPMClient(HSMPSocket hSocket, SMPInt nSize, SMPString* packet, SMPString* pInterfaceIPAddr);


		/**
		@param	None
		@return An instance of this class.
		@Remark This function creates instance of HTTPMClient class and returns.
		*/
		static HTTPMClient* GetInstance();


		/**
		@param	None
		@return None
		@Remark This function deletes the instance of HTTPMClient instance
		*/
		static SMPVoid DestroyInstance();


		/**
		@param	None
		@return None
		@Remark This function will close the multicast client socket created.
		*/
		SMPVoid StopHTTPMClient ( HSMPSocket hSocket );

		/**
		@param [in] hSocket: socket descriptor ,Handle of the HTTP Multicast Client
		@param [in] type: Socket Type like Multicast, Unicast, HTTP
		@param [in] event1: Socket Event Type like SOCKET_READ, SOCKET_WRITE...
		@param [in] errorCode: error code if any thing error
		@return None
		@Remark This is a callback function to receive the socket event.
		*/
		static SMPVoid HTTPMClientCallback(HSMPSocket hSocket, SMPInt type, SMPInt event1, SMPInt errorCode);


	private:
		/**
		@param	None
		@return None
		@Remark This function will close the multicast client socket created.
		*/
		static SMPInt __SendPacketFromQ(HSMPSocket hSocket);

	private:

		/**
		* a constructor of GlobalHTTPMClient
		*/
		HTTPMClient();

		/**
		* a destructor of HTTPHandlerRegister
		*/
		~HTTPMClient();

		/*Packet que of the multicast packets*/
		static PacketSenderQ* mpMClientPQ;

		/*Multicast single ton instance holder */
		static HTTPMClient* mpThisInstance;

		/*attribute to store Interface address */
		 SMPString* InterfaceIPAddress;

};

#endif

