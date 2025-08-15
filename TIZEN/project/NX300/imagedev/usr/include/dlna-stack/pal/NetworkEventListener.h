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
  * @file		NetworkEventListener.h
  * @brief		This file defines the base class for a network event listener class.
  * @author		Hochul Shin (darkblue@samsung.com)
  * @version	$1.0$
  */

/**
  * 	Author 					ChangeDescription
  *     ========                =================
  *  
  *  
  *  
  */


#ifndef NetworkEventListener_H
#define NetworkEventListener_H

#include "SMPType.h"
#include "SMPString.h"

class NetworkEventListener 
{
protected:
	SMPUint nNetworkEventListenerID;

public:
	virtual SMPVoid Notify(SMPNetIfType nInterface, SMPNetIfEventType nSubType, SMPString* InterfaceName)=0;
};

#endif // NetworkEventListener_H

