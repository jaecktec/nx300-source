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
* @file		DescriptionClientManager.h
* @brief		This file implements the description client request to get the device and service descriptions.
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



#ifndef DescriptionClientManager_H
#define DescriptionClientManager_H

#include "StatusNotifier.h"
#include "SMPType.h"
#include "ExternalUPnPDevice.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



// edward 2012.08.13 code fix for porting from D3 to linux
//class DescriptionClientManager : private SMPUncopyable
class DescriptionClientManager
{

public:
	
	/**
		* This is a constructor for DescriptionClientManager
		*
		* @param	[IN] p_pAttStatusNotifier
		*
		* @return 	None
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	DescriptionClientManager(StatusNotifier* p_pAttStatusNotifier);


	/**
		* This is a destructor for DescriptionClientManager
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	~DescriptionClientManager();

	/**
		* This function handles device description request
		*
		* @param	[IN] devicetype
		* @param	[IN] Pointer to External device object
		*
		* @return 	SMPVoid
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid HandleDeviceDescriptionRequest(SMPString *devicetype, ExternalUPnPDevice *device);
	
	/**
		* This function handles device description request
		*
		* @param	[IN] Pointer to External device object
		*
		* @return 	SMPVoid
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid HandleDeviceDescriptionResponse(ExternalUPnPDevice *p_device);

	/**
		* This function handles service description response
		*
		* @param	[IN] Service URL
		* @param	[IN] Pointer to External device object
		*
		* @return 	SMPVoid
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid HandleServiceDescriptionResponse(SMPString *ServiceURL, ExternalUPnPDevice *p_device);

	/**
		* This function handles error response
		*
		* @param	[IN] Description URL
		* @param	[IN] Pointer to External device object
		*
		* @return 	SMPVoid
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid HandleErrorResponse(SMPString *DescriptionURL, ExternalUPnPDevice *p_device);

	/**
		* This function retrieves the device UDN information
		*
		* @param	SMPVoid
		*
		* @return 	Device UDN information
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPString *ReadDeviceUDN(SMPVoid);

	/**
		* This function retrieves device location information
		*
		* @param	SMPVoid
		*
		* @return 	Returns device location information
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPString *ReadDeviceLocation(SMPVoid);	

private:
	
	/**
		* This function sends error notification to service manager
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid __SendError(SMPVoid);

	/**
		* This function sends success notification to service manager
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	DescriptionClientManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid SendDone(SMPVoid);

	SMPString *deviceUDN;

	SMPString *pDeviceURL;	

	SMPString *targetDeviceType;

	ExternalUPnPDevice *p_extDevice; 

   	StatusNotifier* pAttStatusNotifier;

	/** Service List */
	SMPList* ServiceList;
	
	unsigned int NumOfService;
	
	unsigned int NumOfServiceOK;
	
};

#endif //DescriptionClientManager_H

