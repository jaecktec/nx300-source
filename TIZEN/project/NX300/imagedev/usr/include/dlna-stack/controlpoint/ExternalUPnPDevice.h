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
  * @file		ExternalUPnPDevice.h
  * @brief		This file has defines, class and function prototype of ExternalUPnPDevice.
  * @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
  * @version	$1.0$
  */

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef EXTERNALUPNPDEVICE_H
#define EXTERNALUPNPDEVICE_H

/* Header files included */
#include "UPnPDevice.h"


/**
  * @brief ExternalUPnPDevice Class
  *
  * This class used from UPnPCPDevice to store external device's information.
  */
class ExternalUPnPDevice : public UPnPDevice
{
	/* Constructors and destructors */
	public :

		/**
			* This is dafault constructor for ExternalUPnPDevice
			*
			* @param	None
			*
			* @return 	None
			*
			* @ingroup	ExternalUPnPDevice
			*
			* <p><b>Example:</b>
			* @code
			*
			*
			* @endcode
			*/
			
		ExternalUPnPDevice ( SMPVoid )
		{
		
		};

		/**
			* This is a destructor for ExternalUPnPDevice
			*
			* @param	None
			*
			* @return 	None
			*
			* @ingroup	ExternalUPnPDevice
			*
			* <p><b>Example:</b>
			* @code
			*
			*
			* @endcode
			*/
			
		~ExternalUPnPDevice ( SMPVoid )
		{
		
		};
};


#endif // EXTERNALUPNPDEVICE_H

