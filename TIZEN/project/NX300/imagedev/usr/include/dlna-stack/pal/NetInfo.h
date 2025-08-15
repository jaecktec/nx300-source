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
  * @file		NetInfo.h
  * @brief		This file defines the class that hold information about network interfaces.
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

#ifndef NetInfo_H
#define NetInfo_H

#include "SMPType.h"
#include "SMPString.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



// edward 2012.08.13 code fix for porting from D3 to linux
//class NetInfo : private SMPUncopyable
class NetInfo
{
private :
	SMPString* 		FriendlyName;
	/** IP Address */
	SMPString* 		IPAddress;
	/** SubNet */
	SMPString* 		NetMask;
	/** MAC Address */
	SMPString* 		MacAddress;
	/** Status of the network interface */
	SMPNetIfStatus	eNetIfStatus;
	/** The signature type which is defined by configuration file. */
	SMPInt 	nInterfaceType;
	/** Porotocol Handle that is active **/
	HSMPProtocol hActiveProtocol;

public:

	/**
		* This function is a constructor for NetInfo
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	NetInfo();

	/**
		* This function is a destructor for NetInfo
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	~NetInfo();

	/**
		* This function Stores the friendly Name
		*
		* @param	[IN] p_FriendlyName
		*
		* @return 	SMPVoid
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPVoid StoreFriendlyName(INCONST SMPString * p_FriendlyName);

	/**
		* This function return the Friendly Name of the interface
		*
		* @param	SMPVoid
		*
		* @return 	pointer to the Friendly Name
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPString* ReadFriendlyName( SMPVoid ) INCONST;

	/**
		* This function stores the IP Address of the Network Interface
		*
		* @param	[IN] p_IPAddress
		*
		* @return 	pointer to the IP Address of the Interface
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPVoid StoreIPAddress(INCONST SMPString * p_IPAddress);

	/**
		* This function returns the Network Interface IP Address
		*
		* @param	SMPVoid
		*
		* @return 	pointer to the IP Address string
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPString* ReadIPAddress(SMPVoid) INCONST;

	/**
		* This function stores the Net Mask of the Network Interface
		*
		* @param	[IN]p_NetMask
		*
		* @return 	SMPVoid
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	
	SMPVoid StoreNetMask(INCONST SMPString * p_NetMask);

	/**
		* This function returns the Net Mask of the Network Interface
		*
		* @param	SMPVoid
		*
		* @return 	pointer to the Net Mask String
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPString* ReadNetMask(SMPVoid) INCONST;


	/**
		* This function stores the MAC Address of the Network Interface
		*
		* @param	[IN] pointer to the MAC Address String
		*
		* @return 	SMPVoid
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPVoid StoreMacAddress(INCONST SMPString * p_MacAddress);

	/**
		* This function retruns the MAC Address stored
		*
		* @param	SMPVoid
		*
		* @return 	pointer to the MAC Address string
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPString* ReadMacAddress( SMPVoid ) INCONST;

	/**
		* This function set the Network Interface status
		*
		* @param	[IN]pointer to the SMPNetIfStatus structure
		*
		* @return 	SMPVoid
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPVoid SetNetIfStatus(INCONST SMPNetIfStatus pNetIfStatus);

	/**
		* This function returns the Network Interface status
		*
		* @param	SMPVoid
		*
		* @return 	SMPNetIfStatus structure that contains the Network Interface status
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPNetIfStatus GetNetIfStatus(SMPVoid) INCONST;

	/**
		* This function sets the Active protocol of Network Interface
		*
		* @param	[IN] protocol info of type HSMPProtocol
		*
		* @return 	SMPVoid
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPVoid SetActiveProtocol(INCONST HSMPProtocol pActiveProtocol);

	/**
		* This function gets the active protocol info of the Network Interface
		*
		* @param	[IN] protocol info of this strucutre
		*
		* @return 	HSMPProtocol protocol info of this strucutre
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	HSMPProtocol GetActiveProtocol(SMPVoid) INCONST;

	/**
		* This function set the Interface type
		*
		* @param	[IN] Interface type
		*
		* @return 	SMPVoid
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPVoid SetInterfaceType(INCONST SMPInt pInterfaceType);

	/**
		* This function retreives the Interface type
		*
		* @param	SMPVoid
		*
		* @return 	 interface type
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPInt GetInterfaceType(SMPVoid ) INCONST;

	/**
		* This funciton Copy the NetInfo from the source to this
		*
		* @param	Pointer to Network information of type NetInfoMPVoid
		*
		* @return 	TRUE in case of success. FALSE otherwise.
		*
		* @ingroup	NetInfo
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/

	SMPBool Copy(NetInfo* source);

};

#endif //NetInfo_H

