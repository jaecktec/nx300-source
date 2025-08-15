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
* @file		HTTPTClientManager.h
* @brief		This file has declarations for HTTPTClientManager class.
* @author	Ashok Channa (ashok.channa@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPTCLIENTMANGER_H
#define HTTPTCLIENTMANGER_H


#include "HTTP.h"
#include "HTTPTClientHandler.h"
#include "HTTPManager.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


/*
This class is used to register http client handlers and manage them.
*/

// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPTClientManager : private SMPUncopyable
class HTTPTClientManager
{

public :

	/**
		* @brief	As a singleton pattern, use this method to get the object of this class.
		*
		* @param	SMPVoid
		*
		* @return 	The unique object of this class.
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

    static HTTPTClientManager * GetInstance( SMPVoid );

	/**
		* @brief	To destroy the unique object of this class
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid DestroyInstance( SMPVoid );


	/**
		* @brief	To call the registered handler of a client.
		*
		* @param	[in] hsd : socket
	 	* @param 	[in] sHTTPInfo : a received packet.
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid CallReceiveHandler(HSMPSocket hsd, HTTPInfo *sHTTPInfo);

	/**
		* @brief	To call the send handler of a client.
		*
		* @param	[in] hsd : socket
		*
		* @return 	CNC_SUCCESS if success, error otherwise
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt CallSendHandler(HSMPSocket hsd);

	
	/**
		* @brief	To handle a sudden socket close event.
		*
		* @param	[in] hsd : socket
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid HandleCloseEvent(HSMPSocket hsd);

	/**
		* @brief	To register HTTP client socket
		*
		* @param 	[in] hsd : socket
		* @param 	[in] iSize : the length of data
		* @param 	[in] packet : data to send
		* @param 	[in] pCallback : a client service callback . The callback will be called when a packet arrives from a server.
		*
		* @return 	SMPVoid
		*
		* @see 		HTTPClientService
		*		
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid RegisterHandler(HSMPSocket hsd, SMPInt nSize, BufferPtr* packet, ProfileServerCallback* pResCallback,ProfileClientCallback* pNotifyCallback);

	/**
		* @brief	To register HTTP client socket
		*
		* @param 	[in] hsd : socket
		* @param 	[in] iSize : the length of data
		* @param 	[in] packet : data to send
		* @param 	[in] pCallback : profile service callback
		* @param 	[in] pNotifyCallback : Notify callback		
		* @param 	[in] location
		* @param 	[in] nStartOffset
		* @param 	[in] nDataSize
		* @param 	[in] bChunked
		*
		* @return 	SMPVoid
		*
		* @see 		HTTPClientService
		*		
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/	
	
	SMPVoid RegisterHandler(HSMPSocket hsd, SMPInt nSize, BufferPtr* packet, ProfileServerCallback* pResCallback,ProfileClientCallback* pNotifyCallback, 
		SMPString *location, SMPUint64 nStartOffset, SMPUint64 nDataSize, SMPBool bChunked);

	/**
		* @brief	To UnregisterHandler a HTTP client socket.
		*
		* @param	[in] hsd : socket
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid UnregisterHandler(HSMPSocket socketid);


private:

	/**
		* @brief	Constructor of HTTPClientManager
		*
		* @param	[in] hsd : socket
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPTClientManager();

	/**
		* @brief	Destructor of HTTPClientManager
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	~HTTPTClientManager();

	/**
		* @brief	To UnregisterHandler all HTTP client sockets.
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid __UnregisterAllHandlers( SMPVoid );

	/**
		* @brief	To remove the client handler
		*
		* @param	[in] handler : HTTPHandler
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid __RemoveHandler(HSMPSocket socketid);

	/**
		* @brief	To remove all client handlers
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid __RemoveAllHandlers( SMPVoid );

	/**
		* @brief	To find a client handler has HDlnaSocket.
		*
		* @param	[in] hsd : socket
		*
		* @return 	Pointer to HTTP TCP Client Handler
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPTClientHandler * __FindClientHTTPHandler(IN HSMPSocket hsd);

	/**
		* @brief	To add the client handler
		*
		* @param	[in] HTTPTClientHandler
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPTClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid __AddHandler(HTTPTClientHandler *handler);

	/*Instance variable to store the singleton of the client mangager class*/
    static HTTPTClientManager * _instance;

protected :
    
	/*SMP Lis to store the HTTPClientHanlders*/
    SMPList* pHandlerList;		

};


#endif // HTTPTCLIENTMANGER_H

