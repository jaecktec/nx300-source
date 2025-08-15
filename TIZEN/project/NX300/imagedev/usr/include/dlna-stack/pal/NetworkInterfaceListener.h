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
* @file		NetworkInterfaceListener.h	
* @brief	This file defines NetworkInterfaceListener class
* @author	vins ( vinoth.s@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef NetworkInterfaceListener_H
#define NetworkInterfaceListener_H

#include "NetworkInterface.h"

#define TRACK_TIMER_INTERVAL 10
#define NI_CALLBK -1

#define NETSTATUS_UP 1
#define NETSTATUS_DOWN 0


class NetworkInterfaceListener
{
private:

		HSMPTimer hTimer;
		SMPString *timerName;

public:

	SMPNetIfInfo *pNetIfInfo;
	SMPNetIfMonitorCallback fnCallBack;
	SMPUint cnctCallbkCount ;

	NetworkInterfaceListener(SMPNetIfInfo *adapterInfo, SMPNetIfMonitorCallback fnCallbk);

	~NetworkInterfaceListener();
	
	SMPVoid trackAdapter( SMPVoid );

	static SMPVoid timerCallback(HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm);

};

#endif // NetworkInterfaceListener_H

