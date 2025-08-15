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
* @file		HTTPTCP.cpp
* @brief		This file has the declaration for HTTPTCP class
* @author	Hochul shin ( darkblue@samsung.com ) 
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPTCP_H
#define HTTPTCP_H

#include "HTTP.h"
#include "HTTPData.h"
#include "HTTPInfo.h"
#include "SMPSocket.h"

/*
	HTTPTCP utility class
*/
class HTTPTCP
{

public:

	/*@
	Receive and handle incoming packet. This function deals with partial packets and chunked encoding.
	@param	[in] gSocketId : a client socket
	*/
	static void ProcessChunkedBody(HTTPData * phttpdata);

	/** 
	Extract HTTPData from the socket
	@param gSocketId Socket
	@param IsClient a flag to indicate whether if a caller is a client or not.
	@param phttpdata HTTPData
	*/
	static SMPBool ExtractHTTPDataMA(IN HSMPSocket gSocketId, IN SMPBool IsClient, OUT HTTPData ** phttpdata, SMPInt* nSocketError);

	static SMPBool ReceivePacket( HSMPSocket gSocketId, BufferPtr **_RcvBuffer, SMPInt *receiveLen, SMPInt* nSocketError);

	static HTTPData *ImmediateCloseMode( HSMPSocket gSocketId );
	
	/** 
	Extract HTTPInfo from the httpdata
	@param phttpdata httpdata
	@see HTTPData
	@see HTTPInfo
	*/
	static HTTPInfo *ExtractHTTPInfoMA( HTTPData * phttpdata );

private:
	static BufferPtr* CheckFor100Continue(BufferPtr* ptr);
};

#endif // HTTPTCP_H

