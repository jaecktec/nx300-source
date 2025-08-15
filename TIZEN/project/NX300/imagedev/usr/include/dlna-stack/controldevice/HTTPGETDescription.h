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
* @file		HTTPGETDescription.h
* @brief		This file provides the functions for HTTPGETDescription class
* @author   	Tarun Mittal   (tarun.mittal@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef HTTPGETDescription_H
#define HTTPGETDescription_H


#include "SMPString.h"
#include <Service.h>
#include "UPnPControlDevice.h"


class HTTPInfo;
class UPnPDevice;

class HTTPGETDescription	: public Service
{
public :

	/**
		* @brief	Constructor for HTTPGETDescription
		*	
		* @param    [in] StatusNotifier* pStatusNotifier
		* @param    [in] UPnPControlDevice* pUD, UPnPControlDevice instance
		*
		* @return	None
		*
		* @ingroup	HTTPGETDescription
		*
		* @see
		*
		* @remark	None
		*
		*/
	
	HTTPGETDescription(IN StatusNotifier* pStatusNotifier, IN UPnPControlDevice* pUD);

	/**
		* @brief	Destructor for HTTPGETDescription
		*	
		* @param    None
		*
		* @return	None
		*
		* @ingroup	HTTPGETDescription
		*
		* @see
		*
		* @remark	None
		*
		*/
		
	~HTTPGETDescription();

public :

	/**
		* @brief   	ProcessSocketEvent function Processes the socket read events
		*
		* @param 	[IN] socketEvent
		* @param 	[IN] pHttpinfo 
		*
		* @return   SMPVoid
		*
		* @ingroup	HTTPGETDescription
		*
		* @see      none
		*
		* @remark   none
		*/
	
	SMPVoid ProcessSocketReadEvent(IN HSMPSocket socketEvent, OUT HTTPInfo* pHTTPInfo);

	/**
		* @brief   	ProcessServiceEvent function Processes the service events, closes the socket and notified service status to service manager
		*
		* @param 	[IN] service Event
		* @param 	[IN] Pointer to the Service Notify Info
		*
		* @return   SMPVoid
		*
		* @ingroup	HTTPGETDescription
		*
		* @see      none
		*
		* @remark   none
		*/

	SMPVoid ProcessServiceEvent(IN NotifyEvent serviceEvent,IN SvcNotifyInfo* pServiceNotifyInfo);

	/**
		* @brief   	ProcessSocketCloseEvent function closes the socket and notifies the status to the service manager
		*
		* @param 	[IN] Socket descriptor
		*
		* @return   SMPVoid
		*
		* @ingroup	HTTPGETDescription
		*
		* @see      none
		*
		* @remark   none
		*/
		
	SMPVoid ProcessSocketCloseEvent( HSMPSocket SocketFd );

	/**
		 * @brief 	GetUniqueID gets the unique id used in the service
		 *
		 * @param   SMPVoid 
		 *
		 * @return	char* - Unique ID
		 *
		 * @ingroup	HTTPGETDescription
		 *
		 * @see
		 *
		 * @remark	   None
		 */
		
	SMPString* GetUniqueID( SMPVoid ) ;

	/**
		 * @brief 	GetSocketID gets the socket id used in the service
		 *
		 * @param   SMPVoid 
		 *
		 * @return	Socket ID
		 *
		 * @ingroup	HTTPGETDescription
		 *
		 * @see
		 *
		 * @remark	   None
		 */
	 
	HSMPSocket GetSocketID( SMPVoid ) ;

	/**
		 * @brief 	GetServiceID gets the service id used in the service
		 *
		 * @param   SMPVoid 
		 *
		 * @return	Service ID
		 *
		 * @ingroup	HTTPGETDescription
		 *
		 * @see
		 *
		 * @remark	   None
		 */
	 
	SMPUint GetServiceID( SMPVoid );

	/**
		 * @brief 	SetServiceID set the Service ID of the service
		 *
		 * @param   Service ID 
		 *
		 * @return	SMPVoid
		 *
		 * @ingroup	HTTPGETDescription
		 *
		 * @see
		 *
		 * @remark	  None
		 */
	 
	SMPVoid SetServiceID(SMPUint i) ;

	/**
		 * @brief 	SetSocketID set the Socket ID of the service
		 *
		 * @param   Socket ID 
		 *
		 * @return	SMPVoid
		 *
		 * @ingroup	HTTPGETDescription
		 *
		 * @see
		 *
		 * @remark	  None
		 */
		 
	SMPVoid SetSocketID(HSMPSocket socket) ;

	/**
		 * @brief 	SetUniqueID set the Unique ID of the service
		 *
		 * @param   Unique ID 
		 *
		 * @return	SMPVoid
		 *
		 * @ingroup	HTTPGETDescription
		 *
		 * @see
		 *
		 * @remark	  None
		 */
		 
	SMPVoid SetUniqueID(SMPString* pUniqueID);

	/**
		 * @brief 	ProcessApplicationEvent To Process the global event
		 *
		 * @param	[in]  pCommand- Command object, which holds the input
		 *
		 * @return	SMPVoid
		 *
		 * @ingroup	HTTPGETDescription
		 *		 
		 * @see
		 *
		 * @remark	   None
		 */
		 
	SMPVoid ProcessApplicationEvent(IN Command* pSvcCom) ;

	/**
		 * @brief 	ProcessSocketWriteEvent To Process socket write event
		 *
		 * @param      [in]  pSocketWriteInfo- Socket write info
		 *
		 * @return	SMPVoid
		 *
		 * @ingroup	HTTPGETDescription
		 *		 
		 * @see
		 *
		 * @remark	   None
		 */
		 
	SMPVoid ProcessSocketWriteEvent(HTTPSocketWriteInfo* pSocketWriteInfo) ;

	/**
		 * @brief 	ProcessTimerEvent To Process timer event
		 *
		 * @param      [in]  pTimerName- Timer Name
		 *
		 * @return	SMPVoid
		 *
		 * @ingroup	HTTPGETDescription
		 *		 
		 * @see
		 *
		 * @remark	   None
		 */

	SMPVoid ProcessTimerEvent(IN SMPString* pTimerName) ;

	SMPString* toString(SMPVoid);

private :

	/**
		* @brief    __HTTPSendResponse function creates HTTPGET Description Packet and send it
		*
		* @param 	[IN] pHTTPInfo:	HTTPInfo of HTTPGETDescription Request
		* @param 	[IN] pBodybuffer :  HTTPGET Descrition Response Body Buffer
		* @param 	[IN] LengthBodyBuffer : Lenght of HTTPGET Descrition Response Body Buffer
		*
		* @return   SMPInt
		*
		* @ingroup	HTTPGETDescription
		*
		* @see      none
		*
		* @remark	This function deals with HTTP HEAD and HTTP GET Request Types
		*/
		
	SMPInt __HTTPSendResponse( IN HTTPInfo * pHTTPInfo,IN SMPString* pBodybuffer,IN SMPInt LengthBodyBuffer);

private :
	/**
	* @brief   StatusNotifier instance
	*
	* @see
	* @remark	None
	*
	*/
	StatusNotifier* pHttpGetDesStatusNotifier;	

	/**
	* @brief    UPnPControlDevice instance
	*
	* @see
	* @remark	None
	*
	*/
	UPnPControlDevice* mpUPnPControlDevice;

	/**
	* @brief    Service ID
	*
	* @see
	* @remark	None
	*
	*/
	SMPInt mServiceID; 

	/**
	* @brief    Socket ID
	*
	* @see
	* @remark	None
	*
	*/
	HSMPSocket socketID;

	/**
	* @brief    Socket Close flag from HTTPInfo
	*
	* @see
	* @remark	None
	*
	*/
	SMPBool socketClose;

};

#endif // HTTPGETDescription_H

