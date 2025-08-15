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
* @file		HTTPUClient.h
* @brief		This file has the declarations for HTTPUClient class
* @author   	Ashok Channa	( ashok.channa@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef	HTTPUCLIENT_H
#define HTTPUCLIENT_H

#include "HTTP.h"
#include "HTTPData.h"
#include "HTTPInfo.h"
#include "PacketSendQ.h"

/**
* To create HTTP/UDP client socket and send a packet.
*/
class HTTPUClient
{

public :
	/**  
	@param	None
	@return None
	@Remark Constructor of HTTP UDP client
	*/
	HTTPUClient();

	/** 
	@param	None
	@return None
	@Remark Destructor of HTTP UDP client
	*/
	~HTTPUClient();

	/** DestroyInstance
	@param	None
	@return None
	@Remark This function deletes the instance of the HTTPUClient.
	*/
	static SMPVoid DestroyInstance( SMPVoid );

	/**
	@param	None
	@return None
	@Remark This function creates instance of the HTTPUClient class and returns..
	*/
	static HTTPUClient* GetInstance( SMPVoid );

	/**
	 * @param		[in]hSocket - socket to send the data
	 * @param		[in]SocketType - type of the socket
	 * @param		[in]nEvent - event like WRITE OR READ
	 * @param		[in]nErrorCode - error if any thing wrong :)
	 * @return		[int]TRUE on success, FALSE on failure
	 * @warning		The socket used for sending is not closed in this function.
	 * @exception	None
	 * @see			None
	 * @remark		This function creates the udp socket if it is not created only.\n
	 *				If the socket is already created then that socket only will be used.\n
	 *				When the socket is ready, the packet is sent using SocketSend.\n
	 *
	 */

	static SMPVoid HTTPUClientCallback(HSMPSocket hSocket, SMPInt SocketType, SMPInt nEvent, SMPInt nErrorCode);

	/**
	 * @param		[in]pIPAddr - Address to where the multicast message has to be sent - char *
	 * @param		[in]nPort - Port to where the multicast message has to be sent - int
	 * @param		[in]nSize - Size of the packet to be sent - int
	 * @param		[in]packet - The packet to be sent - char *
	 * @return		[int]TRUE on success, FALSE on failure
	 * @warning		The socket used for sending is not closed in this function.
	 * @exception	None
	 * @see			None
	 * @remark		This function creates the socket and send the data.
	 *
	 */
	HSMPSocket StartHTTPUClient(SMPString* pIPAddr, SMPPort nPort, SMPInt nSize, SMPString* packet);

	/**
	* @param		[in]pIPAddr - Address to where the multicast message has to be sent - char *
	* @param		[in]nPort - Port to where the multicast message has to be sent - int
	* @param		[in]nSize - Size of the packet to be sent - int
	* @param		[in]packet - The packet to be sent - char *
	* @return		[int]TRUE on success, FALSE on failure
	* @warning		The socket used for sending is not closed in this function.
	* @exception	None
	* @see			None
	* @remark		This function creates the socket and send the data.
	*
	*/
	SMPBool StartImmediateHTTPUClient(SMPString* pIPAddr, SMPPort nPort, SMPInt nSize, SMPString* packet);

	/**
	 * @param		[in]hSocket - Port to where the multicast message has to be sent - int
	 * @param		[in]nSize - Size of the packet to be sent - int
	 * @param		[in]packet - The packet to be sent - char *
	 * @return		[int]TRUE on success, FALSE on failure
	 * @warning		The socket used for sending is not closed in this function.
	 * @exception	None
	 * @see			None
	 * @remark		This function creates the socket and send the data.
	 *
	 */
	HSMPSocket StartHTTPUClient(HSMPSocket hSocket, SMPInt nSize, SMPString* packet);

	/**
	 * @param		[in]hSocket - Port to where the multicast message has to be sent - int
	 * @exception	None
	 * @see			None
	 * @remark		This function stops the HTTP Unicast client sending.
	 *
	 */
	SMPUint StopHTTPUClient( SMPVoid );


private:

	/**
	@param	None
	@return None
	@Remark
	*/
	static SMPInt __SendPacketFromQ(HSMPSocket hSocket);

private:
	/*Sockfd socket file descriptor to send data*/
	HSMPSocket sockId;

	/*Atrribute to store destination port*/
	SMPPort desPort;
	
	/*Packet Send Q of the HTTP Udp Client*/
	static PacketSenderQ* pUClientPQ;

	/*Instance variable to store the singleton*/
	static HTTPUClient* pThisInstance;
};

#endif //HTTPUCLIENT_H

