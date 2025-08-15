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
* @file		Packetlink.h
* @brief	This file has declarations for Packetlink class.
* @author	Hochul Shin (darkblue@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/



#ifndef Packetlink_H
#define Packetlink_H

#include "HTTP.h"

/*
This class store incoming packet for each sockets.
*/
class Packetlink  
{

public:
	
	/**
		* @brief	The default constrcutor for Packetlink Class
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	Packetlink
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    Packetlink();

	/**
		* @brief	Constrcutor for Packetlink Class
		*
		* @param	[in] packet : data
		* @param    [in] size : the length of data
		* @param    [in] isBody : if 0 - header, 1 - body
		*
		* @return 	None
		*
		* @ingroup	Packetlink
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	Packetlink(BufferPtr *packet, SMPInt size, SMPBool isBody);

	/**
		* @brief	Destructor for Packetlink Class
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	Packetlink
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	~Packetlink();

public :

    SMPBool isBody;		//## attribute isBody

    Packetlink * next;		//## attribute next

    Packetlink * previous;		//## attribute previous

    SMPInt size;		//## attribute size

    BufferPtr * partialPacket;		//## attribute partialPacket

};


#endif // Packetlink_H

