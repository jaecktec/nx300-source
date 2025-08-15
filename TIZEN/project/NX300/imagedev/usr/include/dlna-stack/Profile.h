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
* @brief 	This file provides the declaretion of functions for Profile Class
* @file		Profile.h
* @author	Hochul Shin ( darkblue@samsung.com )
* @version 	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef _PROFILE_H_ 
#define _PROFILE_H_ 


#include "SMPString.h"


class SMPString;


/**
* Profile Type
*
* @ingroup Profile
*/
#if 0
typedef enum enum_ProfileType
{
	PROFILE_GenericCP = 90,	/* Generic Device */
	PROFILE_GenericDevice,		/* Generic Control Point */
	PROFILE_UNKOWN
}eProfileType;
#endif

/**
* @brief Profile Interface
*
* This is parent class for all the profile related classes like DeviceProfile, CPProfile, etc..,
* This class should not call directly. This class is having the virtual function. The actual implementation
* of those function will be available in the child class.
* 
*/ 
class Profile  
{
public :

	/**
	* This function initializes Profile.
	*
	* @param None
	* @return		SMPUint : CORE_SUCCESS or Error code	
	* @remark	None
	* @ingroup Profile
	* @code
	* @endcode
	*	
	*/
	virtual SMPUint Initialize ( SMPVoid ) = 0;

	/**
	* This function terminate Profile.
	*
	* @param None
	* @return		SMPUint : CORE_SUCCESS or Error code	
	* @remark	None
	* @ingroup Profile
	* @code
	* @endcode
	*	
	*/
	virtual SMPVoid Terminate ( SMPVoid ) = 0;

	/**
	* This is virtual function to get the Description of a device.
	* Implementation of this function will be available in child class.
	*
	* @return		This function returns description data if the function succeed. Otherwise NULL.
	* @see		None
	* @remark	None
	* @ingroup Profile
	*
	*/
	virtual SMPString* GetDescriptionMA() = 0;

	/**
	* This is virtual function to get the type of the device.
	* Implementation of this function will be available in child class.
	*
	* @return		This function returns the device type (eProfileType).
	* @see			eProfileType
	* @remark	None
	* @ingroup Profile
	*
	*/
	virtual eProfileType GetType() = 0;

	/**
	* This is virtual function to set profile ID of the device
	* Implementation of this function will be available in child class.
	*
	* @param	SMPUint nID, ID of profile, this function should be called from StatUp module in CnC
	* @return		None
	* @see			None
	* @remark	None
	* @ingroup Profile
	*
	*/
	virtual SMPVoid SetProfileID(SMPUint nID) = 0;

	/**
	* This is virtual function to get the IDof the device.
	* Implementation of this function will be available in child class.
	*
	* @return		This function returns the device's profile ID.
	* @see			None
	* @remark	None
	* @ingroup Profile
	*
	*/
	virtual SMPUint GetProfileID() = 0;

	/**
	* This is virtual function to handle Network Notification.Network changes are intimated thorgh this function to the profile
	* Implementation of this function will be available in child class.
	*
	* @param	eNetworkNotificationEvent eType, Eventy type
	* @param	HSMPSocket hSocket, Socket Number
	* @return		None
	* @see			None
	* @remark	None
	* @ingroup Profile
	*
	*/
	virtual SMPVoid HandleNetworkNotification(eNetworkNotificationEvent eType, HSMPSocket hSocket) = 0;

	virtual SMPVoid HandleNICNotification(eNetworkNotificationEvent eType, SMPString* IPAddr) = 0;

	virtual ~Profile()	{}
};
#endif

