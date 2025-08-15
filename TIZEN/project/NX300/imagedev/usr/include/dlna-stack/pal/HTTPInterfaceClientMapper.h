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
  * @file		HTTPInterfaceClientMapper.h
  * @brief		This file contains the structure which defines the mapping between interface and client addresses.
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

#ifndef HTTPInterfaceClientMapper_H
#define HTTPInterfaceClientMapper_H

#include "SMPString.h"
#include "SMPList.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPInterfaceClientMapper : private SMPUncopyable 
class HTTPInterfaceClientMapper
{
private :

	/**
		* This API is default constructor for HTTPInterfaceClientMapper
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	HTTPInterfaceClientMapper();

	/**
		* This API is destructor for HTTPInterfaceClientMapper
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	~HTTPInterfaceClientMapper();


	/**
		* This API frees the Socket Interface List
		*
		* @param	[IN] pUserData pointer to the userData that contains the List Item
		*
		* @return 	0 if success else failure
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	static HTTPInterfaceClientMapper * _instance;

	SMPList * _Clients;

	static SMPInt __SIListItemFree ( SMPAny* pUserData );

public :

	/**
		* This API returns the Instance of HTTPInterfaceClientMapper
		*
		* @param	SMPVoid
		*
		* @return 	Pointer to HTTPInterfaceClientMapper
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	static HTTPInterfaceClientMapper * GetInstance( SMPVoid );

	/**
		* This API destroys the instance of HTTPInterfaceClientMapper
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	static SMPVoid DestroyInstance( SMPVoid );

	
	/**
		* This API adds new Client Interface address and Client Address
		*
		* @param	[IN] p_ClientAddr
		* @param	[IN] p_InterfaceAddr		
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	SMPVoid AddSocketInterface(SMPString*p_ClientAddr, SMPString* p_InterfaceAddr);

	/**
		* This API delete the Socket Interface from the SocketInterface List that match the client address parameter
		*
		* @param	[IN] p_ClientAddr - Client Address of the Interface that need to be removed
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	SMPVoid DeleteSocektInterfaceByClientAddr(SMPString*p_ClientAddr);

	/**
		* This function delete the Socket Interface from the SocketInterface List that matches the p_InterfaceAddr
		*
		* @param	[IN] p_InterfaceAddr
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	SMPVoid DeleteSocektInterfaceByInterfaceAddr(SMPString*p_InterfaceAddr);

	/**
		* This function finds the interface address of the client provided the client address
		*
		* @param	[IN] p_ClientAddr - Client address whose Interface address required.
		*
		* @return 	pointer to the Interface Address
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	SMPString *FindInterfaceAddress(SMPString*p_ClientAddr);
	/**
		* This function check  the interface address of the client provided the client address
		*
		* @param	[IN] p_ClientAddr - Client address whose Interface address required.
		*
		* @param	[IN]  SMPString* pInteface - Interface Address 
		*
		* @return 	pointer to the Interface Address
		*
		* @ingroup	HTTPInterfaceClientMapper
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPBool CheckClientInterfaceMap(SMPString*p_ClientAddr ,SMPString* pInteface) ;
};
#endif //HTTPInterfaceClientMapper_H

