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
  * @file		NetworkInterface.h
  * @brief		This file defines the all the actions related to network interface for use by the stack.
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

#ifndef NETWORKINTERFACE_H
#define NETWORKINTERFACE_H

#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <netinet/ether.h>

#include "SMPType.h"
#include "BasicPAL.h"
#include "CommPAL.h"
#include "NetInfo.h"
#include "NetChangeListener.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"

/**
* A IP address in integer
* @ingroup Network_Interface
*/
typedef SMPUint32			SMPIPV4Addr;

/**
* A port number in integer
* @ingroup Network_Interface
*/
typedef SMPUint				SMPPort;

typedef HSMPProtocol		HSMPProtocol;

/**
* The structure of network information
* @ingroup	 Network_Interface
*/
typedef struct 
{
	/** Friendly name of the network interface */
	SMPString* 		strFriendlyName;
	/** IP Address */
	SMPString* 		strIPAddress;
	/** MAC Address */
	SMPString* 		strMacAddress;
	/** Status of the network interface */
	SMPNetIfStatus	eNetIfStatus;
	/** The signature type which is defined by configuration file. */
	SMPInt 	nInterfaceType;
	/** Porotocol Handle that is active **/
	HSMPProtocol hActiveProtocol;
	/** LocalAddress **/
	stSMPAddress LocalAddress;

} SMPNetIfInfo;

// edward 2012.08.13 code fix for porting from D3 to linux
//class NetworkInterface : private SMPUncopyable
class NetworkInterface
{
private:
	
	/**
	* NetworkInterface constructor
	*/
	NetworkInterface();
	/**
	* NetworkInterface destructor
	*/
	~NetworkInterface();
	
	//SMPNetIfInfo *pnetIfInfo;
	static NetworkInterface* m_pNetworkInterface;
	
	SMPList *AvailableNetworkInterface;
	
	SMPList *SelectedNetworkInterface;
	
	SMPList *NICEventListeners;
	
	SMPUint nListenerID;

	/**
	*	This function checks the available network interface
	*/
	SMPUint __CheckAvailableNetworkInterfaces(INCONST SMPString *InterfaceName, INCONST SMPString *IPaddr);
	/**
	*	This function checks the Network interface existence
	*/
	SMPUint __CheckNetworkInterfaceExistence(SMPList *Target, INCONST SMPString *InterfaceName);
	/**
	*	This functions remove the available Network interface
	*/
	SMPBool __RemoveAvailableNetworkInterface(INCONST SMPString *InterfaceName);
	/**
	*	This function update ip address of avaialable network interface
	*/
	SMPUint __UpdateIPAddrOfAvailableNetworkInterface(INCONST SMPString *InterfaceName, INCONST SMPString *IPaddr);

	/**	
	*	This function remove selected interface
	*/
	SMPBool __RemoveSelectedNetworkInterface(INCONST SMPString *InterfaceName);

	/**
	*	This function update ip address of selected Network interface
	*/
	SMPUint __UpdateIPAddrOfSelectedNetworkInterface(INCONST SMPString *InterfaceName, INCONST SMPString *IPaddr);

	/**
	*	This function frees the Network List Item
	*/
	static SMPInt __NWListItemFree ( SMPAny* pUserData );

	/**
	*	This function scans for the available Network Interface
	*/
	SMPBool __ScanAvailableNetworkInterface(SMPList *netInterfaces);
	SMPBool  __ScanAndGetNetworkInterface( SMPList* tempList ) ;
#ifndef _TV

	/**
	*	This is handler function for Network Interface monitor
	*/
	static SMPVoid NetIfMonitorTimerHandler ( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm );

#endif

	
public:


#ifndef _TV	

	/**
	*	This function starts the Network Interface monitoring
	*/
	SMPVoid StartNetIfMonitorTimer(SMPVoid);
	
	/**
	*	This function Stops Network interface monitoring
	*/
	SMPVoid StopNetIfMonitorTimer(SMPVoid);
#endif	


	/**
	*	This function scans the Network
	*/
	SMPVoid Scan(SMPVoid);
	/**
	*	This function start scanning the Network Interface
	*/
	SMPVoid StartScanNetworkInterface(SMPVoid);

	SMPVoid ScanNetworkInterface( SMPList *netInterfaces ) ;

	/**
	*	This function returns the instance of the Network Interface
	*/
	static NetworkInterface* GetInstance( SMPVoid );
	
	/**
	*	This function destroys the instance
	*/
	static SMPVoid DestroyInstance( SMPVoid );

	/** 
	Register a Network Event Listener 
	*/
	SMPUint addNetIfListener(NetworkEventListener *Obj);

	/** 
	Deregister a Network Event Listener 
	*/
	SMPVoid deleteNetIfListener(SMPUint ID);

	/** 
	*	This function notifies the Network Interface Event
	*/
	SMPVoid NotifyNICIfEvent(SMPNetIfType nInterface, SMPNetIfEventType nSubType, SMPString* InterfaceName);

	/** 
	Obtain all network interfaces including local host
	*/
	SMPBool getAvailableNetworkInterfaces(SMPList *netInterfaces);

	/** 
	Obtain the number of network interfaces including local host
	*/
	SMPUint getNumOfAvailableNetworkInterfaces(SMPVoid);

	/** 
	Select Network Interface by IP address
	*/
	SMPBool selectNetworkInterface(SMPString *FriendlyName);

	/** 
	Unselect Network Interface by IP address
	*/
	SMPBool unselectNetworkInterface(SMPString *FriendlyName);

	/** 
	Obtain the information of the network interface
	*/
	NetInfo *GetNetworkInformationMA(SMPString *FriendlyName);

	/** 
	Change  the information of the network interface
	*/
	SMPBool UpdateNetworkInformation(SMPString *FriendlyName ,SMPNetIfStatus nStatus) ;
	/** 
	Obtain selected network interfaces
	*/
	SMPBool getSelectedNetworkInterfaces(SMPList *netInterfaces);

	/** 
	*	This function frees the Network Interface List
	*/
	SMPVoid freeNetworkInterfaceList(SMPAny* netInterfaceInfo);


	/** 
	Obtain the number of selected network interfaces
	*/
	SMPUint getNumOfSelectedNetworkInterfaces(SMPVoid);


	/*** Return Interface Information****/
	const NetInfo* readSelectedNetworkInterfaceInfo(SMPString *interfaceAddr);

	/*** Return MAC Information****/
	SMPString* GetMacAddress() ;

};

#endif // NETWORKINTERFACE_H


