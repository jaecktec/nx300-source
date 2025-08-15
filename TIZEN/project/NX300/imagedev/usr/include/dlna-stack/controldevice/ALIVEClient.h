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
* @file		ALIVEClient.h
* @brief	. 	Discovery (DMS) with in DLNA Application
* @author	Tarun Mittal (tarun.mittal@samsung.com) 
* @version 	$1.0$
**/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/



#ifndef ALIVEClient_H
#define ALIVEClient_H

#include "SMPString.h"
#include "SMPList.h"

#include <Service.h>
#include <StatusNotifier.h>
#include"UPnPControlDevice.h"
#include "UPnPService.h"


/**
* @brief	 ALIVEClient
* 
* ALIVE CLIENT class is an interface for DMS to multicast the Alive Messages on the network so that other  devices, active on the network could know the current status of this device if it is alive on the network or not.
* Whenever a new device will be active on the network, it will send an alive message on the network via this class  to inform other deivces.
*/
class ALIVEClient : public Service
{
public :

	/**
	*    ALIVEClient Constructor
	*	
	* @param      [in] StatusNotifier* pStatusNotifier, UPnPControlDevice instance
	* @param      [in] UPnPControlDevice* pUD, UPnPControlDevice instance
	* @return	None
	* @see
	* @remark	None
	*
	*/
	ALIVEClient(IN StatusNotifier* pStatusNotifier, IN UPnPControlDevice* pUD);

	/**
	*   ALIVEClient Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
	~ALIVEClient();

	SMPString* toString(SMPVoid);

public :

	/**
	*    ProcessServiceEvent func Invoked by Service Manager whenever Alive Message advertisement is needed.
	*
	* @param      [in] serviceEvent	:Service Event Type
	* @param      [in] pServiceNotifyInfo:	Service Notifier
	* @return     SMPVoid
	* @see        __SendAliveMessage
	* @remark	 none
	*/
	SMPVoid
	ProcessServiceEvent(IN NotifyEvent serviceEvent,IN SvcNotifyInfo* pServiceNotifyInfo);

	/**
	* ProcessTimerEvent function Invokes the __SendAliveMessage func to send MultiCast The Alive Messages again on the network
	as Timer Value mentioned in the NotifyServiceStatus reaches to its expiration .
	* @param      [in] pTimerName :  TimerName
	* @return     SMPVoid
	* @see       __SendAliveMessage function
	* @remark	 After being called this function checks if given Target Name is same as was in NotifyServiceStatus or not before 
	invoking the MultiCast process of Alive Advertisement Messages again
	*/
	SMPVoid 
	ProcessTimerEvent(IN SMPString* pTimerName);

	/**
	* This function retrieves the Unique ID information
	* @param      SMPVoid 
	* @return     Unique ID
	* @see       None
	* @remark	 
	*/
	SMPString* GetUniqueID( SMPVoid );

	/**
	* This function retrieves the socket ID information
	* @param      SMPVoid 
	* @return     Socket ID
	* @see       None
	* @remark	 
	*/
	HSMPSocket GetSocketID( SMPVoid ) ;

	/**
	* This function retrieves the service ID information
	* @param      SMPVoid 
	* @return     Service ID
	* @see       None
	* @remark	 
	*/
	SMPUint GetServiceID( SMPVoid ) ;

	/**
	* This function sets the service ID information
	* @param	SMPVoid 
	* @return   Service ID
	* @see      None
	* @remark	 
	*/
	SMPVoid SetServiceID(SMPUint i);

	/**
	* This function sets the socket ID information
	* @param	SMPVoid 
	* @return   Socket ID
	* @see      None
	* @remark	 
	*/
	
	SMPVoid SetSocketID(HSMPSocket socket) ;

	/**
	* This function sets the unique ID information
	* @param	SMPVoid 
	* @return   Unique ID
	* @see      None
	* @remark	 
	*/
	
	SMPVoid SetUniqueID(SMPString* pUniqueID);

	/**
	* This function processes event coming from the application, Unused by this class
	* @param	[IN] Service Command 
	* @return   SMPVoid
	* @see      None
	* @remark	 
	*/
	
	SMPVoid ProcessApplicationEvent(IN Command* pSvcCom) ;

	/**
	* This function processes socket close event, Unused by this class
	* @param	[IN] Socket Fd
	* @return   SMPVoid
	* @see      None
	* @remark	 
	*/
	
	SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd )  ;

	/**
	* This function processes socket write event, Unused by this class
	* @param	[IN] pSocketWriteInfo
	* @return   SMPVoid
	* @see      None
	* @remark	 
	*/
	
	SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;

	/**
	* This function processes socket read event, Unused by this class
	* @param	[IN] socket Event
	* @param	[IN] pHTTPInfo
	* @return   SMPVoid
	* @see      None
	* @remark	 
	*/
	SMPVoid ProcessSocketReadEvent(IN HSMPSocket socketEvent, IN HTTPInfo* pHTTPInfo) ;

private :
	/**
	*    __SendAliveMessage func invokes __MultiCastAlivePacket function(DUE_TO_UNRELIABLE_UDP times due to unreliability of UDP)
	and It sends a Timer Notification on Success & SERVICE FAIL on failure.
	*
	* @param      [in]		 :None
	* @param      [out]      :None
	* @return     SMPVoid
	* @see        __MultiCastByeByePacket
	* @remark	 This function assigns Timer value of expiration and its name for the further continuation of Alive Advertisements
	on the network and it continues until and unless device leaves the network.
	*/
	SMPVoid
	__SendAliveMessage(SMPBool IsFirst);


	/**
	*    __MultiCastAlivePacket func checks out to whom Alive Advertisement MultiCast Message should be multicasted.
	Usually It sends to all active devices available on the Network
	*
	* @param      [in] strIP :  MultiCast IP
	* @param      [in] nPort :  MultiCast Port
	* @param      [out]      :None
	* @return     SMPVoid
	* @see        __SSDPAlivePacket
	* @remark	 Don't forget to send  Alive MultiCast Message to  UPnP Root devices and check for valid device and its services
	before sending the Alive MultiCast Message
	*/
	SMPVoid
	__MultiCastAlivePacket(IN SMPString* pStrIp, IN SMPInt nPort);


	/**
	*    __SSDPAlivePacket function constructs ALIVE Advertisement MultiCast Packet and multiCast it on the network.
	* @param      [in] pStrIP :  MultiCast IP
	* @param      [in] nPort :  MultiCast Port
	* @param      [in] pStrNT :  Notification Type value inside the Alive MultiCast Header
	* @param      [out]      :None
	* @return     SMPBool
	* @see       SendMulticastMessage
	* @remark	 Construction fo Alive Packet depends on the values got from UPnPDevice and SystemInformation Classes.
	InValid Values provided by these classes will lead to failure of This function.
	*/
	SMPBool
	__SSDPAlivePacket(IN SMPString* pStrIP, IN SMPInt nPort , IN SMPString* pStrNT);

private :
	/**
	*    StatusNotifier instance
	*
	* @see
	* @remark	None
	*
	*/
	StatusNotifier* pAliveStatusNotifier;	

	/**
	*    UPnPControlDevice instance
	*
	* @see
	* @remark	None
	*
	*/
	UPnPControlDevice* mpUPnPControlDevice;

	/**
	*    Device UDN value
	*
	* @see
	* @remark	None
	*
	*/
	SMPString *pszUDN;

	/**
	*    Service ID
	*
	* @see
	* @remark	None
	*
	*/
	SMPInt mServiceID; 

	/**
	*    Timer ID
	*
	* @see
	* @remark	None
	*
	*/
	HSMPTimer mhTimerId;


	SMPString* pInterfaceIPAddress;
};

#endif // ALIVEClient_H

