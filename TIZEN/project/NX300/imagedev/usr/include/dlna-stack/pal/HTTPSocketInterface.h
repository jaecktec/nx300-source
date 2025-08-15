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
  * @file		HTTPSocketInterface.h
  * @brief		This file defines the class that acts as the interface between the stack and socket api's.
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


#ifndef HTTPSocketInterface_H
#define HTTPSocketInterface_H

#include "SMPType.h"
#include "SMPString.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPSocketInterface : private SMPUncopyable
class HTTPSocketInterface
{
private :
	SMPString* InterfaceAddr;

	SMPString* ClientAddr;

	HSMPSocket hSocket; //For TCP Server

public :

	/**
		* This function is a constructor for HTTPSocketInterface
		*
		* @param	[IN] p_socket
		* @param	[IN] p_InterfaceAddr		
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
	HTTPSocketInterface(HSMPSocket p_socket, SMPString* p_InterfaceAddr);

	/**
		* This function is a constructor for HTTPSocketInterface
		*
		* @param	[IN] p_ClientAddr
		* @param	[IN] p_InterfaceAddr		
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

	HTTPSocketInterface(SMPString* p_ClientAddr, SMPString* p_InterfaceAddr);

	/**
		* This function is a destructor for HTTPSocketInterface
		*
		* @param	[IN] p_ClientAddr
		* @param	[IN] p_InterfaceAddr		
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

	~HTTPSocketInterface();

	/**
		* This function returns this Socket 
		*
		* @param	SMPVoid
		*
		* @return 	HSMPSocket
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

	HSMPSocket GetSocket( SMPVoid );

	/**
		* This function returns this Interface Address
		*
		* @param	SMPVoid
		*
		* @return 	Interface Address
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

	SMPString* ReadInterfaceAddress( SMPVoid );

	/**
		* This function returns this Client Address
		*
		* @param	SMPVoid
		*
		* @return 	Client Address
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

	SMPString* ReadClientAddress( SMPVoid );

};

#endif //HTTPSocketInterface_H

