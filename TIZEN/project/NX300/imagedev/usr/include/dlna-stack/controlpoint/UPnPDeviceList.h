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
* @file		UPnPDeviceList.h
* @brief	UPnPDeviceList Class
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



#ifndef UPnPDeviceList_H
#define UPnPDeviceList_H

#include "SMPList.h"
#include "BasicPAL.h"
#include "ExternalUPnPDevice.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// edward 2012.08.13 code fix for porting from D3 to linux
//class UPnPDeviceList : private SMPUncopyable
class UPnPDeviceList
{

public:

	/**
		* This API is a default constructor for UPnPDeviceList
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	mpDeviceList = new UPnPDeviceList ( );
		*
		* @endcode
		*/
	UPnPDeviceList();

	/**
		* This API is a destructor for UPnPDeviceList
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*	
		*
		* @endcode
		*/
	~UPnPDeviceList();

	/**
		* This API adds a new device to the device list.
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->AddDevice( ( ExternalUPnPDevice * ) pstDeviceInfo );
		*
		* @endcode
		*/
	SMPVoid AddDevice(ExternalUPnPDevice *deviceInfo);

	/**
		* This API removes the device when it goes out of the network from the device list based on device info
		*
		* @param	[IN] deviceInfo
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->RemoveDevice ( pDeviceInfo );
		*
		* @endcode
		*/
	SMPVoid RemoveDevice(ExternalUPnPDevice *deviceInfo);

	/**
		* This API removes the device when it goes out of the network from the device list based on UDN Info
		*
		* @param	[IN] pszUDN
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->RemoveDevice ( pUniqueID );
		*
		* @endcode
		*/
	SMPVoid RemoveDevice(SMPString* pszUDN);

	/**
		* This API removes the device when it goes out of the network from the device list based on UDN Info
		*
		* @param	[IN] pszUDN
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->RemoveDevice ( pUniqueID );
		*
		* @endcode
		*/
	SMPVoid RemoveAllDevices(SMPVoid);

	/**
		* This API gets the device information based on UDN information
		*
		* @param	[IN] pszUDN
		*
		* @return 	ExternalUPnPDevice
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->GetDevice(pszUDN);
		*
		* @endcode
		*/
	ExternalUPnPDevice *GetDevice(SMPString* pszUDN);

	/**
		* This API gets the device information of the device present first in the device list
		*
		* @param	SMPVoid
		*
		* @return 	ExternalUPnPDevice
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->GetFirstDevice();
		*
		* @endcode
		*/
	ExternalUPnPDevice *GetFirstDevice(SMPVoid);

	/**
		* This API gets the device information of the device pointed to current pointer in the device list
		*
		* @param	SMPVoid
		*
		* @return 	ExternalUPnPDevice
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->GetFirstDevice();
		*
		* @endcode
		*/
	ExternalUPnPDevice *GetCurrentDevice(SMPVoid);
	
	/**
		* This API gets the device information of the device present next in the device list
		*
		* @param	SMPVoid
		*
		* @return 	ExternalUPnPDevice
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->GetNextDevice();
		*
		* @endcode
		*/
	ExternalUPnPDevice *GetNextDevice(SMPVoid);

	/**
		* This API gets the number of devices present in the device list.
		*
		* @param	SMPVoid
		*
		* @return 	SMPUint - Number of external devices
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->GetNumOfExternalDevice();
		*
		* @endcode
		*/
	SMPUint GetNumOfExternalDevice(SMPVoid);

	/**
		* This API frees the device information.
		*
		* @param	SMPVoid
		*
		* @return 	Success / Failure
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	static SMPInt ListItemFree ( SMPAny* pUserData );

	/**
		* This API gets the number of devices present in the device list.
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPDeviceList
		*
		* <p><b>Example:</b>
		* @code
		*
		*	mpDeviceList->InvalidateAllDevices();
		*
		* @endcode
		*/
	SMPVoid InvalidateAllDevices( SMPVoid );
	
private:

	SMPList *_deviceList;

};

#endif // UPnPDeviceList_H

