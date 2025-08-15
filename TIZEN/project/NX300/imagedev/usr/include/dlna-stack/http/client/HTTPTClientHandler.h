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
* @file		HTTPTClientHandler.h
* @brief		This file has declarations for HTTPTClientHandler class.
* @author	Ashok Channa (ashok.channa@samsung.com)
* @author	Hochul Shin	(darkblue@samsung.com)	
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPTCLIENTHANDLER_H
#define HTTPTCLIENTHANDLER_H

#include "HTTP.h"
#include "HTTPInfo.h"
#include "Generic.h"
#include "ProfileServerCallback.h"
#include "ProfileClientCallback.h"

/*
This class manages http Client sockets and call registered client handlers.
*/
class HTTPTClientHandler  
{

public :

	/**
		* @brief	Constructor of HTTPTClientHandler
		*
		* @param 	[in] hsd : socket
		* @param 	[in] iSize : the length of data
		* @param 	[in] packet : data to send
		* @param 	[in] hcs : a client service that contains the handler. The handler will be called when a packet arrives from a server.
		*
		* @return 	None
		*
		* @ingroup	HTTPTClientHandler
		*
		* @see 		HTTPClientService
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPTClientHandler(HSMPSocket hsd, SMPInt iSize, BufferPtr * packet, ProfileServerCallback* pResCallback,ProfileClientCallback* pNotifyCallback);

	/**
		* @brief	Constructor of HTTPTClientHandler
		*
		* @param [in] hsd : socket
		* @param [in] iSize : the length of data
		* @param [in] packet : data to send
		* @param [in] hcs : a client service that contains the handler. The handler will be called when a packet arrives from a server.
		* @param [in] location : File location
		* @param [in] Bchunked  :Chunked?		
		*
		* @return 	None
		*
		* @ingroup	HTTPTClientHandler
		*
		* @see 		HTTPClientService
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPTClientHandler(HSMPSocket hsd, SMPInt iSize, BufferPtr * packet, ProfileServerCallback* pResCallback,ProfileClientCallback* pNotifyCallback, 
		SMPString* location, SMPUint64 nStartOffset, SMPUint64 nDataSize, SMPBool Bchunked);

	/**
		* @brief	Destructor of HTTPTClientHandler
		*
		* @param 	None
		*
		* @return 	None
		*
		* @ingroup	HTTPTClientHandler
		*
		* @see 		HTTPClientService
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	~HTTPTClientHandler();

	/**
		* @brief	When a network interface is ready for sending a packet, this API will be called.
		*
		* @param 	SMPVoid
		*
		* @return 	SMPBool - if success, TRUE
		*
		* @ingroup	HTTPTClientHandler
		*
		* @see 		HTTPClientService
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPBool sendhandler( SMPVoid );

	/**
		* @brief	Setting the location for the http handler
		*
		* @param 	[in] location
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientHandler
		*
		* @see 		HTTPClientService
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetLocation(SMPString * location);

	/**
		* @brief	Setting the chunked encoding boolean value to true.
		*
		* @param 	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientHandler
		*
		* @see 		HTTPClientService
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetBoolChunkedEncodingTrue( SMPVoid );

	/**
		* @brief	Setting the offset of the packet. from which the packet has to be sent
		*
		* @param 	[in] nOffSet
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientHandler
		*
		* @see 		HTTPClientService
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetOffset(SMPUint nOffSet);

	/**
		* @brief	This method is to send the chunked data
		*
		* @param 	SMPVoid
		*
		* @return 	SMPBool
		*
		* @ingroup	HTTPTClientHandler
		*
		* @see 		HTTPClientService
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPBool SendChunkData( SMPVoid );

	////    Attributes    ////
public :
	/*Socket of the Client Handler. From which data to be sent*/
	HSMPSocket hSocket;

	/* This callback called when StartChunkedHTTPClient is finished.*/
	ProfileClientCallback* pNotifyResponseCallback;

	/* This callback called when Response of counterpart is received. */
	ProfileServerCallback* pResponseCallback;

	/*Boolean to check the current status of the handler*/
	SMPBool bValid;		//## attribute bValid

	/* Packet Len of the packet stored
	    If the mode is for ChunkedTransfer, nPacketLen is for Header */
	SMPUint nPacketLen;		//## attribute nPacketLen

	/* next starting offset of a content*/
	SMPUint nSentSize;		//## attribute nSentSize

	/* The packet will be stored here that is requested by StartHTTPClient()*/
	BufferPtr* pSendPacket;		//## attribute pSendPacket

	/* This attribute indicate whether this handler is generated by StartChunkedHTTPClient or not.
	If this flag is TRUE, the source content is indicated by pLocation attrubute.*/
	SMPBool bChunkedHTTPClient;		//## attribute bChunkedHTTPClient

	 /* The file location. This attribute is used for StartChunkedHTTPClient()*/
	 SMPString* pLocation;		//## attribute pLocation

	 /* The Chunked Data Starting offset */
	 SMPUint64 nChunkedStartingOffset;

	 /* The Chunked Data size (buffer size or file size) */
	 SMPUint64 nChunkedDataSize;

	 /* Boolean to check packet sending status (Finished=True, Progress=False) */
	 SMPBool bFinished;

private:
	
	 BufferPtr* mpLineFeed;
	 SMPUint mnLineFeedLen;
	 BufferPtr* mpEndPacket;
	 SMPUint mnEndPacketLen;
	 
};


#endif // HTTPTCLIENTHANDLER_H

