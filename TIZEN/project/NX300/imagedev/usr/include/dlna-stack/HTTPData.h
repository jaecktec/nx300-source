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
* @file		HTTPData.h
* @brief		This file has declarations for HTTPData class.
* @author	Hochul Shin (darkblue@samsung.com)
* @version	$1.0$
*/


/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPData_H
#define HTTPData_H

#include "HTTP.h"
#include "Packetlink.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



//----------------------------------------------------------------------------
// HTTPData.h
//----------------------------------------------------------------------------

/*
	This class manages incoming HTTP packets.
	To support chunked encoding and partial packets, this class uses a linked list for each socket.
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPData   : private SMPUncopyable
class HTTPData
{


public :


	/**
		* @brief	The constrcutor for HTTPData Class
		*
		* @param	[in] hsd socket id.
		*
		* @return 	None
		*
		* @ingroup	HTTPData
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPData(IN HSMPSocket hsd);

	/**
		* @brief	Constrcutor for HTTPData Class
		*
		* @param 	[in] clientSocket : socket id.
		* @param 	[in] uIP : counter-part's an ip address
		* @param 	[in] nPort: counter-part's a port number
		*
		* @return 	None
		*
		* @ingroup	HTTPData
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPData(IN HSMPSocket clientSocket, stSMPAddress uIP, SMPPort nPort);

	/**
		* @brief	Destructor for HTTPData Class
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPData
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	~HTTPData();

	/**
		* @brief	add partial packet.
		*
		* @param    [in] partialPacket : data
		* @param    [in] receiveLen : the length of data
		* @param    [in] isBody : if 0 - header, 1 - body
		*
		* @return 	BOOL, If success, TRUE
		*
		* @ingroup	HTTPData
		*
		* @see 		Packetlink		
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPBool addPacketLink(IN BufferPtr *partialPacket,SMPInt receiveLen, SMPBool isBody);

	/**
		* @brief	remove all packet links
		*
		* @param    SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPData
		*
		* @see 		Packetlink		
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid deleteAllpacketlinks( SMPVoid );

	/**
		* @brief	remove packet links for a header.
		*
		* @param    SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPData
		*
		* @see 		Packetlink		
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid deleteHeaderpacketlinks( SMPVoid );

	/**
		* @brief	Extracts header.
		*
		* @param    SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPData
		*
		* @see 		Packetlink		
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid  extractHeader( SMPVoid );

	/**
		* @brief	Extracts Body.
		*
		* @param    SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPData
		*
		* @see 		Packetlink		
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid  extractBody( SMPVoid );

public:

    SMPString * body;		//## attribute body

    HSMPSocket hsd;		//## attribute clientSocket

    SMPString * header;		//## attribute header

    Packetlink * phead;		//## attribute phead

    Packetlink * ptail;		//## attribute ptail

    HTTPRMode rMode;		//## attribute rMode

    HTTPRState rState;		//## attribute rState

    SMPInt32 receivedBodySize;		//## attribute receivedBodySize

    SMPInt32 receivedHeaderSize;		//## attribute receivedHeaderSize

    SMPInt32 receivedPacketSize;		//## attribute receivedPacketSize

	stSMPAddress	uIPaddr;

	SMPPort	nPortNum;

	SMPUint64 nContentLength;

	SMPInt chunkedState;

	SMPInt nHeaderEndState;

	HTTPTransportType nHTTPType;

};

#endif // HTTPData_H

