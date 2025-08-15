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
 * @file		HTTPSubscription.h
 * @brief 		This file has declarations for HTTPSubscription Class.
 * @author	Vimal ( vimal.bastin@samsung.com )
 * @version	$1.0$ 
 */

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef HTTPSubscription_H
#define HTTPSubscription_H


// class HTTPSubscription
#include "Service.h"
//## package Default

//----------------------------------------------------------------------------
// HTTPSubscription.h
//----------------------------------------------------------------------------
class UPnPDevice;


// HTTPSubscription handles the HTTP message for all the Notify and subscription related message
//## class HTTPSubscription
class HTTPSubscription : public Service 
{

////    Constructors and destructors    ////
public:

	/**
		* @brief  Default constructor for HTTPSubscription
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPSubscription
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    HTTPSubscription();

	/**
		* @brief   	Destructor for HTTPSubscription
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPSubscription
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	~HTTPSubscription();


////    Operations    ////
public:

	/**
		* @brief 	Validates the Http Subscription Message
		*
		* @param	Http Header Message
		*
		* @return 	CORE_SUCCESS in case of success, HTTP_BAD_REQUEST otherwise.
		*
		* @ingroup	HTTPSubscription
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    SMPInt  ValidateHttpSubscriptionMsg(SMPString* szHeader);
	
	// int SendSubscribeErrResponse(HDlnaSocket hSockFD,int errNo);
	
};


#endif // HTTPSubscription_H


