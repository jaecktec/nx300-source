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
* @file		HTTPUDP.h
* @brief		This file has the declarations for HTTPUDP class
* @author	Hochul shin ( darkblue@samsung.com ) 
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPUDP_H
#define HTTPUDP_H

#include "HTTP.h"
#include "HTTPData.h"

#include "SMPSocket.h"

/*
	HTTPUDP utility class
*/
	class HTTPUDP  {

	public:

		/*
		handle UDP packets
		@param [in] gSocketId
		@param [in] SMPBool 
		*/
		static SMPBool ProcessHTTPUDPPacket(HSMPSocket gSocketId, SMPBool bIsMulticast, SMPString* InterfaceAddr);

		/*@
		This function is to call a Service Manager
		@param [in] *phttpdata : data storing a incoming packet.
		@return BOOL if success, TRUE
		@see HTTPData
		@see processReceivedHTTPPacket
		@see HTTPInfo
		@see ServiceManager
		*/
		static SMPBool HandlePacket(HTTPData *phttpdata);

	};

#endif

