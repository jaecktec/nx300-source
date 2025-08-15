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
* @brief 		This file provides the declaretion of functions to Multicast the ByeBye Message  for  DLNA Application
* @file		BYEBYEClient.h
* @author	Tarun Mittal   (tarun.mittal@samsung.com) , (tarunmittal.itbhu@gmail.com)
* @version 	$1.0$
**/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/



#ifndef BYEBYEClient_H
#define BYEBYEClient_H

#include "SMPString.h"
#include "SMPList.h"
#include <StatusNotifier.h>
#include "UPnPControlDevice.h"
#include <Service.h>

#define IN
#define OUT


/**
* @brief	 BYEBYEClient
* 
* BYEBYE_CLIENT class is an interface for DMS to multicast the ByeBye Messages on the network so that other  devices, active on the network could know that this device is leaving  the network.
* Whenever a alive device leaves the network it will send an ByeBye message on the network via this class  to inform other deivces.
*/
class BYEBYEClient	: public Service
{
public :

	/**
	* @brief   BYEBYEClient Constructor
	*	
	* @param      [in] StatusNotifier* pStatusNotifier, UPnPControlDevice instance
	* @param      [in] UPnPControlDevice* pUD, UPnPControlDevice instance
	* @return	None
	* @see
	* @remark	None
	*
	*/
	BYEBYEClient(IN StatusNotifier* pStatusNotifier, IN UPnPControlDevice* pUD);

	/**
	* @brief   BYEBYEClient Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
	~BYEBYEClient();

public :

	/**
	* @brief   	ProcessServiceEvent func Invoked by Service Manager whenever ByeBYe Message advertisement is needed.
	*
	* @param      [in] serviceEvent	:Service Event Type
	* @param      [in] pServiceNotifyInfo:	Service Notifier
	* @return     SMPVoid
	* @see        none
	* @remark	 none
	*/
	SMPVoid ProcessServiceEvent(IN NotifyEvent serviceEvent,IN SvcNotifyInfo* pServiceNotifyInfo);

	/**
	* @brief 	 This function retrieves the unique id information
	*
	* @param     SMPVoid
	* @return    Unique ID information
	* @see       none
	* @remark	 none
	*/

	SMPString* GetUniqueID( SMPVoid ) ;

	/**
	* @brief 	 This function retrieves the socket id information
	*
	* @param     SMPVoid
	* @return    Socket ID information
	* @see       none
	* @remark	 none
	*/
	
	HSMPSocket GetSocketID( SMPVoid ) ;

	/**
	* @brief	  This function retrieves the service id information
	*
	* @param     SMPVoid
	* @return    Service ID information
	* @see       none
	* @remark	 none
	*/

	SMPUint GetServiceID( SMPVoid ) ;

	/**
	* @brief	This function sets the service id information
	*
	* @param    [IN] Service ID
	* @return   SMPVoid
	* @see      none
	* @remark	none
	*/

	SMPVoid SetServiceID(SMPUint i) ;

	/**
	* @brief	This function sets the Socket id information
	*
	* @param    [IN] Socket ID
	* @return   SMPVoid
	* @see      none
	* @remark	none
	*/

	SMPVoid SetSocketID(HSMPSocket socket) ;

	/**
	* @brief  This function sets the unique id information
	*
	* @param  	[IN] unique ID
	* @return 	SMPVoid
	* @see      none
	* @remark	none
	*/
	
	SMPVoid SetUniqueID(SMPString* pUniqueID) ;


	/**
	* @brief	This function processes event coming from the application, Unused by this class
	* @param	[IN] Service Command 
	* @return   SMPVoid
	* @see      None
	* @remark	 
	*/
	SMPVoid ProcessApplicationEvent(IN Command* pSvcCom) ;

	/**
	* @brief 	This function processes socket close event, Unused by this class
	* @param	[IN] Socket Fd
	* @return   SMPVoid
	* @see      None
	* @remark	 
	*/
	
	SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd )  ;

	/**
	* @brief 	This function processes socket write event, Unused by this class
	* @param	[IN] pSocketWriteInfo
	* @return   SMPVoid
	* @see      None
	* @remark	 
	*/
	
	SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;


	/**
	* @brief	This function processes socket read event, Unused by this class
	* @param	[IN] socket Event
	* @param	[IN] pHTTPInfo
	* @return   SMPVoid
	* @see      None
	* @remark	 
	*/
	
	SMPVoid ProcessSocketReadEvent(IN HSMPSocket socketEvent,IN  HTTPInfo* pHTTPInfo) ;

	/**
	* @brief	This function processes the timer event, unused by this class
	* @param    [in] pTimerName :  TimerName
	* @return   SMPVoid
	* @see       
	* @remark	 
	*/

	SMPVoid	ProcessTimerEvent(IN SMPString* pTimerName) ;

	/**
	* @brief	This function sets the additional SSDP headers 
	* @param    [in] pList - List of SSDP headers
	* @return   SMPVoid
	* @see       
	* @remark	 
	*/
	SMPVoid SetAdditionalSSDPHeaders( SMPList* pList ) ;

	SMPString* toString(SMPVoid);

private :

	/**
	* @brief    __MulticastByeByepacket func checks out to whom ByeBye Advertisement MultiCast Message should be multicasted.
	*			Usually It sends to  all active devices available on the Network which were receiving the Alive MultiCast earlier
	*
	* @param      [in] strIP :  MultiCast IP
	* @param      [in] nPort :  MultiCast Port
	* @param      [out]      :None
	* @return     SMPVoid
	* @see        __SSDPByeByePacket
	* @remark	 Don't forget to send  ByeBye MultiCast Message to  UPnP Root devices and check for valid device and its services
	before sending the ByeBye MultiCast Message
	*/
	SMPVoid __MulticastByeByepacket(IN SMPString* pStrIP, IN SMPInt nPort, IN SMPString* pInterfaceIPAddr);

	/**
	* @brief   __SSDPByeByePacket function constructs BYEBYE Advertisement MultiCast Packet and multiCast it on the network before the
	*			device leaves the network.
	* @param      [in] pStrIP :  MultiCast IP
	* @param      [in] nPort :  MultiCast Port
	* @param      [in] pStrNT :  Notification Type value inside the ByeBye MultiCast Header
	* @param      [out]      :None
	* @return     SMPVoid
	* @see       SendMulticastMessage
	* @remark	 none
	*/
	SMPBool __SSDPByeByePacket(IN SMPString* pStrIP, IN SMPInt nPort, IN SMPString* pStrNT, IN SMPString* pInterfaceIPAddr);


private :
	/**
	* @brief  StatusNotifier instance
	*
	* @see
	* @remark	None
	*
	*/
	StatusNotifier* pByeByeStatusNotifier;
	
	/**
	* @brief   UPnPControlDevice instance
	*
	* @see
	* @remark	None
	*
	*/
	UPnPControlDevice* mpUPnPControlDevice;

	/**
	* @brief   Device UDN value
	*
	* @see
	* @remark	None
	*
	*/
	SMPString *pszUDN;

	/**
	* @brief   Service ID
	*
	* @see
	* @remark	None
	*
	*/
	SMPInt mServiceID;

	/**
	* @brief   Additional SSDP headers, used to send in the BYEBYE message.
	*
	* @see
	* @remark	None
	*
	*/
	SMPList* mpAdditionalSSDPHeaders ;	
};
#endif // BYEBYEClient_H

