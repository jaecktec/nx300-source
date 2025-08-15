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
* @file		HTTPDatalink.h
* @brief		This file has declarations for HTTPDatalink class.
* @author	Hochul Shin (darkblue@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/



#ifndef HTTPDatalink_H 
#define HTTPDatalink_H 

#include "HTTP.h"
#include "HTTPData.h"
#include "SMPUncopyable.h"



/*
This class store incoming HTTPData and used in HTTPManager as a element of a linked list.
*/
class HTTPDatalink : private SMPUncopyable
{

public:
	
	/**
		* @brief	The default constrcutor for HTTPDatalink Class
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPDatalink
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    HTTPDatalink();

	/**
		* @brief	The constrcutor for HTTPDatalink Class
		*
		* @param	[in] sHTTPdata
		*
		* @return 	None
		*
		* @ingroup	HTTPDatalink
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

    HTTPDatalink(HTTPData *sHTTPdata);

	/**
		* @brief	Destructor for HTTPDatalink Class
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPDatalink
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
   
    ~HTTPDatalink();

public :
    
    HTTPDatalink * next;		//## attribute next 
    
    HTTPDatalink * previous;		//## attribute previous 
    
    HTTPData *sHTTPdata;		//## attribute sHTTPdata 
    

};


#endif  // HTTPDatalink_H

