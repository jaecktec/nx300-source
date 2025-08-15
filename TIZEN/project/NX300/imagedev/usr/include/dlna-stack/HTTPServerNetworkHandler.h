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
* @file		HTTPServerNetworkHandler.h
* @brief		This file has declarations for HTTPServerNetworkHandler Class
* @author	Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef HTTPSERVERNETWORKHANDLER_H 
#define HTTPSERVERNETWORKHANDLER_H


#include "BasicPAL.h"
#include "Generic.h"
#include "ProfileNetworkNotificationCallback.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



/**
the type definition of an SMPServerHandler's ID
*/
typedef SMPUint64 SMPServerHandlerID;


/**
* HTTPHandler is a storage class for handler of HTTPServer, HTTPUServer, and HTTPMUServer.
*/ 
// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPServerNetworkHandler  : private SMPUncopyable  
class HTTPServerNetworkHandler
{
public :
     
	/**
	* @brief   	HTTPServerNetworkHandler Constructor
	*
	* @param 	SMPUint nID, Handler ID value
	* @param 	ProfileNetworkNotificationCallback pCallback, Notification receiver callback
	* @return	None
	* @see
	* @remark	None
	* @ingroup	HTTPServerNetworkHandler
	*
	*/
    HTTPServerNetworkHandler(SMPUint nID, ProfileNetworkNotificationCallback* pCallback);
        
	/**
	* @brief	HTTPServerNetworkHandler Destructor
	*
	* @return	None
	* @see
	* @remark	None
	* @ingroup	HTTPServerNetworkHandler	
	*
	*/
    ~HTTPServerNetworkHandler();

public :
    
	/**
	* @brief	This API will return Server Handler ID value
	*
	* @param    none
	* @return	SMPServerHandlerID
	* @see
	* @remark	None
	* @ingroup	HTTPServerNetworkHandler	
	*
	*/
	SMPServerHandlerID GetID( SMPVoid ) const;

	/**
	* @brief	This API will set Server Handler ID value
	*
	* @param    [in] SMPServerHandlerID nID, Server handler ID value
	* @return	none
	* @see
	* @remark	None
	* @ingroup	HTTPServerNetworkHandler	
	*
	*/
	SMPVoid SetID(SMPServerHandlerID nID);
    
	/**
	* @brief	This API will return ProfileNetworkNotificationCallback pointer
	*
	* @param    none
	* @return	ProfileNetworkNotificationCallback, pointer of callback
	* @see
	* @remark	None
	* @ingroup	HTTPServerNetworkHandler	
	*
	*/
    ProfileNetworkNotificationCallback* GetCallback( SMPVoid ) const;
    
	/**
	* @brief	This API will set ProfileNetworkNotificationCallback pointer
	*
	* @param    [in] ProfileNetworkNotificationCallback* pCallback, pointer of callback
	* @return	none
	* @see
	* @remark	None
	* @ingroup	HTTPServerNetworkHandler	
	*
	*/
    SMPVoid SetCallback(ProfileNetworkNotificationCallback* pCallback);

private:
    
	/**
	*@brief	Server handler ID
	*
	* 		ID will be generated when a handler registered.
	* 		The profile get a ID for each handler and when terminatation time, the profile removed the handler by the ID.
	* 		typedef SMPServerHandlerID SMPUInt64
	* @see
	* @remark	None
	*
	*/
    SMPServerHandlerID mID;

	/**
	*    Flag for Persistent connection
	*
	* Network notification handler function of profiles.
	* typedef enum
	* {
	*   NET_NOTIFICATION_SOCKET_CLOSE,
	*   NET_NOTIFICATION_NIC_CHANGE,
	* } eNetworkNotificationEvent;
	* 
	* SMPVoid (ProfileNetworkNotificationCallback*)(eNetworkNotificationEvent nEvent,HSocket hSocket);
	* @see
	* @remark	None
	*
	*/
    // 
    ProfileNetworkNotificationCallback* mpCallback;		//## attribute pCallback 
};

#endif  // HTTPSERVERNETWORKHANDLER_H

