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
* @file		GlobalEventHandleLock.h
* @brief	This file defines GlobalEventHandleLock class
* @author	Hochul Shin
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/



#ifndef GlobalEventHandleLock_H
#define GlobalEventHandleLock_H

#include "BasicPAL.h"

class GlobalEventHandleLock 
{
public : 
	/*
	* As a singleton pattern, use this method to get the object of this class.
	@return the unique object of this class.
	*/
	static GlobalEventHandleLock* GetInstance( SMPVoid );


	/*
	To destroy the unique object of this class
	*/
	static SMPVoid DestroyInstance( SMPVoid );

	/**
	*	Acquire Lock on the GlobalEventHandleLock Instance
	*/
	SMPVoid AcquireLock( SMPVoid );
	/**
	*	Release Lock on the GlobalEventHandleLock Instance
	*/
	SMPVoid ReleaseLock( SMPVoid );

private :
	/**
	*	Global Event Handle Lock constructor
	*/
	GlobalEventHandleLock();

	/**
	*	Global Event Handle Lock destructor
	*/
	~GlobalEventHandleLock();

	static GlobalEventHandleLock * _instance;

	HSMPMutex ServiceLock;
};

#endif //GlobalEventHandleLock_H

