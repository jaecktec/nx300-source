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
* @file		SMPArp.h
* @brief		This file has defines and prototypes of Abtract Data Types and others.
* @author	Bharadwaj J ( bharadwaj.j@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef _SMPARP_H_
#define _SMPARP_H_

#include "SMPType.h"
#include "SMPString.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"

typedef struct 
{

	/** IP Address */
	SMPIPV4Addr	ip;
	
	/** MAC Address */
	SMPString 	*szMacAddr;
	
	/** MAC Address length */
	SMPUint		nMacAddrlen;
	
}stSMPArpCbkInfo;

typedef SMPVoid(*SMPArpResponseCallback )(SMPInt nType, stSMPArpCbkInfo* pArpCbkInfo) ;


// edward 2012.08.13 code fix for porting from D3 to linux
//class SMPGetMacAddress : private SMPUncopyable
class SMPGetMacAddress
{

public:

	/**
	* SMPGetMACAddress constructor
	*/
	SMPGetMacAddress( );  //Empty constructor for synchronous call to GetUpNetTable , SATISH

	/**
	* SMPGetMACAddress constructor
	*/
	SMPGetMacAddress(INCONST HSMPProtocol hProtocol, IN SMPArpResponseCallback fnCallback);

	/**
	* SMPGetMACAddress destructor
	*/
	~SMPGetMacAddress();


	/**
	* This function return this MAC Address
	* @return SMPString* pointer to the MAC Address string
	*/
	SMPString* GetThisMACAdress();
	/**
	*	This function returns the MAC Address from the ARP cache for the peer ip
	* @param peer_ip  pointer to the string that contains the peer ip address
	* @param OUT peer_mac pointer to the string that contains the peer MAC Address
	* @ return SMPInt
	*/	
	SMPInt GetMacAddrFromARPCache(SMPString* peer_ip,SMPString* peer_mac);


private:

	HSMPProtocol PassedProtocol;

	SMPArpResponseCallback CbkFunction;

	SMPString* MacAddr;

	SMPUint32 MacAddrLen;

};

#endif //_SMPARP_H_

