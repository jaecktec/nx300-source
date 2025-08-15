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
* @file		MSEARCH.h
* @brief		This file provides the functions for MSearch Response  for  DLNA Application
* @author  	Tarun Mittal   (tarun.mittal@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef MSEARCH_H
#define MSEARCH_H

#include "HTTPInfo.h"
#include <Service.h>
#include <StatusNotifier.h>
#include "HTTPUClient.h"
#include "UPnPControlDevice.h"

#define IN
#define OUT


/**
* @brief	 MSEARCH
*
* Class responds to all The MSearch requests raised by DMC.
*/
class MSEARCH	: public Service
{
public :
	/**
		* @brief 	Constructor for MSearch class
		*
		* @param    [in] StatusNotifier* pStatusNotifier, UPnPControlDevice instance
		* @param    [in] UPnPControlDevice* pUD, UPnPControlDevice instance
		* @return	None
		* @see
		* @remark	None
		*
		*/
	MSEARCH(IN StatusNotifier* pStatusNotifier, IN UPnPControlDevice* pUD) ;

	/**
		* @brief    Destructor for MSearch class
		*
		* @return	None
		* @see
		* @remark	None
		*
	*/
	~MSEARCH();

public :

	/**
		* @brief    ProcessSocketEvent func Processes the MSearch Requests
		*
		* @param    [in] socketEvent:	MSearch Request Header Buffer
		* @param    [in] pHttpinfo :  HTTPInfo of the MSearch Request
		*
		* @return     SMPVoid
		*
		* @see        none
		*
		* @remark	  none
		*
		*/
		
	SMPVoid ProcessSocketReadEvent(IN HSMPSocket socketEvent, IN HTTPInfo* pHTTPInfo);

	/**
		* @brief    ProcessTimerEvent func Processes the Timer Event
		*
		* @param    [in] pTimerName
		*
		* @return   SMPVoid
		*
		* @see      none
		*
		* @remark	none
		*
		*/
		
	SMPVoid ProcessTimerEvent(IN SMPString* pTimerName);

	/**
		* @brief     This function retrieves the unique id information
		*
		* @param     SMPVoid
		*
		* @return    Unique ID information
		*
		* @see       none
		*
		* @remark	 none
		*
		*/
	SMPString* GetUniqueID( SMPVoid ) ;

	/**
		* @brief     This function retrieves the socket id information
		*
		* @param     SMPVoid
		*
		* @return    Socket ID information
		*
		* @see       none
		*
		* @remark	 none
		*
		*/
	HSMPSocket GetSocketID( SMPVoid );

	/**
		* @brief     This function retrieves the service id information
		*
		* @param     SMPVoid
		*
		* @return    Service ID information
		*
		* @see       none
		*
		* @remark	 none
		*
		*/
	SMPUint GetServiceID( SMPVoid );

	/**
		* @brief     This function sets the service id information
		*
		* @param     [In] Service ID information
		*
		* @return    SMPVoid
		*
		* @see       none
		*
		* @remark	 none
		*
		*/
		
	SMPVoid SetServiceID(SMPUint i) ;

	/**
		* @brief     This function sets the socket id information
		*
		* @param     [In] Socket ID information
		*
		* @return    SMPVoid
		*
		* @see       none
		*
		* @remark	 none
		*
		*/
		
	SMPVoid SetSocketID(HSMPSocket socket) ;

	/**
		* @brief     This function sets the unique id information
		*
		* @param     [In] Unique ID information
		*
		* @return    SMPVoid
		*
		* @see       none
		*
		* @remark	 none
		*
		*/
		
	SMPVoid SetUniqueID(SMPString* pUniqueID) ;

	/**
		* @brief    ProcessApplicationEvent func Processes the Application Event, Unused by this class
		*
		* @param    [in] Service Command
		*
		* @return   SMPVoid
		*
		* @see      none
		*
		* @remark	none
		*
		*/

	SMPVoid ProcessApplicationEvent(IN Command* pSvcCom) ;

	/**
		* @brief    ProcessServiceEvent func Processes the service Event, Unused by this class
		*
		* @param    [in] Service Event
		* @param    [in] Service Notify Info		
		*
		* @return   SMPVoid
		*
		* @see      none
		*
		* @remark	none
		*
		*/

	SMPVoid ProcessServiceEvent(IN NotifyEvent serviceEvent,IN SvcNotifyInfo* pServiceNotifyInfo) ;

	/**
		* @brief    ProcessSocketCloseEvent func Processes the socket close Event, Unused by this class
		*
		* @param    [in] Socket Descriptor
		*
		* @return   SMPVoid
		*
		* @see      none
		*
		* @remark	none
		*
		*/

	SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd ) ;

	/**
		* @brief    ProcessSocketWriteEvent func Processes the socket write Event, Unused by this class
		*
		* @param    [in] Socket write info
		*
		* @return   SMPVoid
		*
		* @see      none
		*
		* @remark	none
		*
		*/

	SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;

	SMPString* toString(SMPVoid);

private :

	/**
	* @brief     __MSearchValidateRequest function checks if MSearch Request Header is valid or not
	* @param 	[IN] pszStrReceiveBuffer:	MSearch Request Header Buffer
	* @return   BOOL
	* @see      none
	* @remark	none
	*/
	SMPBool
		__MSearchValidateRequest(IN SMPString* pszStrReceiveBuffer);

	/**
	* @brief     __MSearchResponse function checks if MSearch Request Header is valid or not
	* @param      [in] pStrIP :  Destination IP
	* @param      [in] nPort :  Destination Port
	* @param      [in] pStrST :  ST header value in the MSearch Request packet
	* @return     SMPVoid
	* @see       __MSearchPacketSend
	* @remark	 This func sends response to all devices if ST header value is ALL else only to that specific ST device
	*/
	SMPVoid
		__MSearchResponse(IN SMPString* pStrIP, IN SMPInt nPort, IN SMPString* pStrST);


	/**
	* @brief      __MSearchPacketSend function Construct MSearch Response Packet and send it to the target device
	* @param      [in] pStrIP :  Destination IP
	* @param      [in] nPort :  Destination Port
	* @param      [in] pStrNT :  Notification Type(NT) Header Value in the MSearch Response Packet
	i.e. ST header value in MSearch Request Packet
	* @return     SMPVoid
	* @see       sendHTTPUDP
	* @remark	 Construction fo MSearch Response Packet depends on the values got from UPnPDevice and SystemInformation Classes.
	InValid Values provided by these classes will lead to failure of Packet construction hence the function.
	*/
	SMPVoid
		__MSearchPacketSend(IN SMPString* pStrIP, IN SMPInt nPort, IN SMPString* pStrNT);

private :
	/**
	* @brief     Destination IP address
	*
	* @see
	* @remark	None
	*
	*/
	SMPString* pszdesIP;

	/**
	* @brief     Port number
	*
	* @see
	* @remark	None
	*
	*/
	SMPPort desPort;

	/**
	* @brief     StatusNotifier instance
	*
	* @see
	* @remark	None
	*
	*/
	StatusNotifier* pMSearchStatusNotifier;

	/**
	* @brief     UPnPControlDevice instance
	*
	* @see
	* @remark	None
	*
	*/
	UPnPControlDevice* mpUPnPControlDevice;

	/**
	* @brief     Device UDN value
	*
	* @see
	* @remark	None
	*
	*/
	SMPString *pszUDN;

	/**
	* @brief     Service ID
	*
	* @see
	* @remark	None
	*
	*/
	SMPInt mServiceID;

};
#endif // MSEARCH_H

