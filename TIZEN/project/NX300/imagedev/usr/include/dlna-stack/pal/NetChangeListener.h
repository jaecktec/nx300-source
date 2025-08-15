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
  * @file		NetChangeListener.h
  * @brief		This file implements the class that acts as the listener for changes in Network Interfaces.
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


#ifndef NetChangeListener_H
#define NetChangeListener_H

#include "NetworkEventListener.h"

class NetChangeListener
{
public:

	/**
		* This function is a constructor for NetChangeListener
		*
		* @param	[IN] NetworkInterface identifier
		* @param	[IN] NetworkEventListener Object		
		*
		* @return 	None
		*
		* @ingroup	HTTPSocketInterface
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	NetChangeListener(SMPUint ID, NetworkEventListener *Obj);


	/**
		* This function is a destructor for NetChangeListener
		*
		* @param	[IN] NetworkInterface identifier
		* @param	[IN] NetworkEventListener Object		
		*
		* @return 	None
		*
		* @ingroup	HTTPSocketInterface
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	~NetChangeListener();

	/**
		* This functions returns this NetChangeListener ID
		*
		* @param	SMPVoid
		*
		* @return 	NetworkInterface identifier
		*
		* @ingroup	HTTPSocketInterface
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPUint GetID( SMPVoid );

	/**
		* This function returns this NetworkEventListener object
		*
		* @param	SMPVoid
		*
		* @return 	Pointer to the Nework Event Listener object
		*
		* @ingroup	HTTPSocketInterface
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	 NetworkEventListener *GetOBJ( SMPVoid );

private:
	SMPUint ID;
	NetworkEventListener *Object;
};

#endif // NetChangeListener_H

