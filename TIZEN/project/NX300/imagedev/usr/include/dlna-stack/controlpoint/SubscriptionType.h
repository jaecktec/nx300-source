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
* @file		SubscriptionType.h
* @brief	This file implements the description client request to get the device and service descriptions.
* @author	hochul shin ( darkblue@samsung.com ) 
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/


#ifndef SubscriptionType_H
#define SubscriptionType_H

#include "SMPString.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// edward 2012.08.13 code fix for porting from D3 to linux
//class SubscriptionType : private SMPUncopyable
class SubscriptionType
{
public:

	/**
		* This function is a constructor for SubscriptionType class.
		* 
		* @param   	[IN] ServiceType
		* @param   	[IN] Event URL	
		*
		* @return 	None
		*
		* @ingroup	SubscriptionType
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SubscriptionType *tType = new SubscriptionType(tServiceType, tEventURL);
		*
		* @endcode
		*/
	SubscriptionType(SMPString *type, SMPString *eventURL);

	/**
		* his function is destructor for SubscriptionType class.
		* 
		* @param   	None
		*
		* @return 	None
		*
		* @ingroup	SubscriptionType
		*
		* <p><b>Example:</b>
		* @code
		*	
		*
		* @endcode
		*/
	~SubscriptionType();

	/**
		* This function retrieves the service Type information
		* 
		* @param   	SMPVoid
		*
		* @return 	Service Type
		*
		* @ingroup	SubscriptionType
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	pType = tmpServiceType->ReadType();
		*
		* @endcode
		*/
	SMPString *ReadType(SMPVoid);

	/**
		* This function retrieves the Event URL
		* 
		* @param   	SMPVoid
		*
		* @return 	Event URL
		*
		* @ingroup	SubscriptionType
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	tmpServiceType->ReadEventURL();
		*
		* @endcode
		*/
	SMPString *ReadEventURL(SMPVoid);
	
private:
	
	SMPString *type;
	
	SMPString *eventURL;
	
};

#endif //SubscriptionType_H

