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
* @file	 	SendPacket.h
* @brief 	Manage the all of SOAP request from CP
* @author 	Ashok Channa ( ashok.channa@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef _1CnC_SendPacket_H 
#define _1CnC_SendPacket_H 

#include "CommPAL.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// edward 2012.08.13 code fix for porting from D3 to linux
//class SendPacket : private SMPUncopyable 
class SendPacket
{

public:

	/**
		* @brief	Constructor of SendPacket
		*
		* @param 	[in] hsd : socket
		* @param 	[in] sendPacket : data to send
		* @param 	[in] nTotalSize : the length of data
		* @param 	[in] destAddress : Destination Address
		*
		* @return 	None
		*
		* @ingroup	SendPacket
		*
		* @see PacketSenderQ		
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/	
    
    SendPacket(HSMPSocket hSocket, SMPString* sendPacket, SMPInt nTotalSize,stSMPSocket *destAddress);
    
	/**
		* @brief	Default Constructor of SendPacket
		*
		* @param 	None
		*
		* @return 	None
		*
		* @ingroup	SendPacket
		*
		* @see PacketSenderQ		
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

    SendPacket();

	/**
		* @brief	Destructor of SendPacket
		*
		* @param 	None
		*
		* @return 	None
		*
		* @ingroup	SendPacket
		*
		* @see PacketSenderQ		
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    ~SendPacket();


public:
    
    /* Handle of the socket.*/
    HSMPSocket hSocket;		
    
     /*Sent packet size.*/
//    SMPInt nSentPacketSize;		
    
     /* Total size of the packet..*/
    SMPInt nTotalPacketSize;		

     /*Sending packet..*/
    SMPString* sendPacket;

	/*Destination Address*/
	stSMPSocket *destAddr;
    
};

#endif // _1CnC_SendPacket_H

