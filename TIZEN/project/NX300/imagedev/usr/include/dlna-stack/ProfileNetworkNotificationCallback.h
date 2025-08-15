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
* @file		ProfileNetworkNotificationCallback.h
* @brief		UPnP DA Main class for device.
* @author
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/



#ifndef _PROFILENETWORKNOTIFICATIONCALLBACK_H_
#define _PROFILENETWORKNOTIFICATIONCALLBACK_H_


typedef enum
{
	NET_NOTIFICATION_SOCKET_CLOSE = 0,
	NET_NOTIFICATION_NIC_CHANGE,
	NET_NOTIFICATION_NIC_CONNECTED,
	NET_NOTIFICATION_NIC_DISCONNECTED,
	NET_NOTIFICATION_NETWORK_DOWN  // praveen added.
} eNetworkNotificationEvent;

class Generic;

class cNetworkNotificationCallback
{
public:
	virtual SMPVoid Execute(eNetworkNotificationEvent nEvent,HSMPSocket hSocket) const =0;
};



class ProfileNetworkNotificationCallback : public cNetworkNotificationCallback
{
public:
	ProfileNetworkNotificationCallback()    // constructor
	{
		pFunction = 0;
		cInst = NULL;
	}

	typedef SMPVoid (Generic::*tNetFunction)(eNetworkNotificationEvent nEvent,HSMPSocket hSocket);

	SMPVoid Execute(eNetworkNotificationEvent nEvent,HSMPSocket hSocket) const;
	

	SMPVoid SetCallback (Generic  *cInstancePointer,
		tNetFunction   pFunctionPointer);
	
private:
	Generic  *cInst;
	tNetFunction  pFunction;
};

#endif //_PROFILENETWORKNOTIFICATIONCALLBACK_H_

