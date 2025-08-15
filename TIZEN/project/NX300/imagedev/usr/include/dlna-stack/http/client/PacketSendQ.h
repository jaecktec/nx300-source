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
* @file		PacketSenderQ.h
* @brief	Manage the all of SOAP request from CP
* @author   Ashok Channa	ashok.channa@samsung.com	
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef _1CnC_PacketSenderQ_H
#define _1CnC_PacketSenderQ_H


#include "SMPList.h"
#include "SMPString.h"
#include "SendPacket.h"

class PacketSenderQ
{

public:

	/**
	@param	None
	@return An instance of this class.
	@Remark This is a Singleton class.
	*/
	static PacketSenderQ* GetInstance( SMPVoid );


	/**
	@param	None
	@return None
	@Remark Delete the unique instance of the class created
	*/
	static void DestroyInstance( SMPVoid );


	/**
	* @return	None
	* @see
	* @remark	None
	*
	*/
	PacketSenderQ();

	/**
	* @return	None
	* @see
	* @remark	None
	*
	*/
	~PacketSenderQ();

	/**
	* To get the size of the list
	* @return	the size of the PacketSendQ
	* @remark	None
	*
	*/
	SMPInt Size( SMPVoid )	
	{ 
		return pPktMessageQueue->Size(); 
	};

	/**
	* To get the status of the list
	* @return	the status of the PacketSendQ
	* @remark	None
	*
	*/
	SMPInt Empty( SMPVoid ) 
	{ 
		return (SMPInt)(pPktMessageQueue->Size() == 0); 
	};


	/**
	* To add the sendque packet to the list
	* @param [in] hsd : socket
	* @param [in] packet : data to send
	* @param [in] iSize : the length of data
	* @return	SUCESS or FAILURE
	* @remark	None
	*
	*/

	SMPInt AddSendPacket(HSMPSocket hSocket, SMPString* SendPacket, SMPInt nTotalPacketSize,stSMPSocket *destAddress);

	/**
	* @param [in] hsd : socket
	* @return	SendPacket or NULL 
	* @see
	* @remark	None
	*
	*/
	SendPacket* FindSendPacket(HSMPSocket hsd);

	
	/**
	* @param [in] hSocket : socket
	* @return	SUCCESS or FAILURE
	* @see
	* @remark	None
	*
	*/
	SMPUint RemoveSendPacket(HSMPSocket hSocket);

	
	/**
	* @return	void
	* @see
	* @remark	None
	*
	*/
	static SMPVoid RemoveAllSendPacket( SMPVoid );

private:

	static PacketSenderQ* pInstance;

	static SMPList* pPktMessageQueue;
};

#endif

