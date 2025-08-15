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
* @file		SMPStructure.h
* @brief		This file implements the dapi APIs to interact with SMP stack.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SMPSTRUCTURE_H
#define SMPSTRUCTURE_H


#ifdef __cplusplus
extern "C" {
#endif

#include "SMPDataTypeUI.h"
#include "SMPAppList.h"

/**
  * @brief SMP Error code enum
  *
  * This enum will have all error code related to SMP stack.
  */
typedef struct
{
	SMPChar* name;             /**< parameter name */
	SMPInt   intParam;         /**< parameter value for integer */
	SMPChar* stringParam;      /**< parameter value for string */
	SMPAny* structParam;	   /**< parameter value for structure or anything */
}PARAM_INFO_T ;


/**
  * @brief SMP Detail device information structure
  *
  * This structure will be used to get the detailed device information from the SMP stack.
  */
typedef struct
{
	SMPChar*			pszDeviceName;			/**<  Device name */
	SMPChar*			pszUDN;					/**<  Unique Device Number */
	SMPChar*			pszIPAddress;			/**<  Device IP address. */
	SMPChar*			pszSerialNumber;		/**<  Device serial number. */
	SMPChar*			pszManufacturerName;	/**<  Device manufacturer name */
	SMPChar*			pszModelName;			/**<  Device model name */
	SMPChar*			pszModelNumber;			/**<  Device model number */
	SMPChar*			pszDeviceType;			/**<  Device Type */
	SMPInt				nPort;					/**<  Device Port */
	SMPAppList*			pDeviceIconList;		/**<  Device Icon Info. */
}DETAIL_DEVICE_INFO_T;

/**
  * @brief SMP Detail device service information structure
  *
  * This structure will be used to get the detailed device service information from the SMP stack.
  */

typedef struct
{

	SMPChar*	pszServiceType;			/**<  Service Type */
	SMPChar*	pszServiceID;			/**<  Service ID */
	SMPChar*	pszServiceVersion;		/**<  Service Version. */
	SMPChar*	pszSerDescURL;			/**<  Service description URL. */
	SMPChar*	pszControlCbURL;		/**<  Service Control Callback URL */
	SMPChar*	pszEventSubURL;			/**<  Service Event subscription URL */
	
}DETAIL_SERVICE_INFO_T;

/**
  * @brief SMP device information structure
  *
  * This structure will be used to get the device information from the SMP stack.
  */
typedef struct
{
	SMPChar*			pszDeviceName;			/**<  Device name */
	SMPChar*			pszUDN;					/**<  Unique Device Number */
	SMPChar*			pszDeviceType;			/**<  Device Type */
}DEVICE_INFO_T;

#if 1

/**
* @brief SMP device icon information structure
*
* This structure will be used to get the device icon information from the SMP stack.
*/
typedef struct
{
	SMPChar* pMimeType;					/**<  Mime Type of icon*/
	SMPChar* pURL;						/**<  URL of icon */
	SMPChar* pWidth;					/**<  Width of icon in pixels */
	SMPChar* pHeight;					/**<  Height of icon in pixels */
	SMPChar* pDepth;					/**<  Depth of icon in pixels */
}DEVICE_ICON_INFO_T;
#endif

/**
  * @brief Service information structure
  *
  * This structure will be used to get the service information.
  */
typedef struct
{
	SMPChar*	pServiceType;			/**<  Service Type */
	SMPChar*	pServiceID;				/**<  Service ID */
	SMPChar*	pServiceVersion;		/**<  Service Version. */
}DEVICE_SERVICE_INFO_T;

/**
  * @brief State variable information structure
  *
  * This structure will be used to get the State variable information.
  */
typedef struct
{
	SMPChar*			pStateVarName;		/**<  State variable Name */
	SMPInt				isEventable;		/**<  Eventable state  */
	SMPChar*			pDataType;			/**<  State variable Data type */
}DEVICE_SERVICE_STATE_VAR_INFO_T;

/**
  * @brief SMP detail object information structure
  *
  * This structure will be used to get the detailed object information from the SMP stack.
  */
typedef struct
{
	SMPInt				bIsContainer;		/**<  "0":not folder, "1":folder */
	SMPChar*			pObjectId;			/**<  Object unique Id */
	SMPChar*			pTitle;				/**<  Object title */
	SMPChar*			pMime;				/**<  Brief object mime - "audio", "video", "image" */
	SMPChar*			pDate;				/**<  Object created date */
	SMPChar*			pThumbnailUri;		/**<  Thumbnail resource URI */
	SMPUint				duration;			/**<  Play time in seconds */
	SMPChar*			pFileSize;			/**<  File size in bytes */
	SMPAppList*			pObjectURI;			/**<  Object Resource URI */
	SMPChar*			pMetaData;			/**<  Object Metadata */
	SMPAppList*			pProtocolInfo;		/**<  Protocol Info */
}DETAIL_OBJECT_INFO_T;

/**
  * @brief SMP object information structure
  *
  * This structure will be used to get the object information from the SMP stack.
  */
typedef struct
{
	SMPChar*			pObjectId;			/**<  Object unique Id */
	SMPChar*			pTitle;				/**<  Object title */
	SMPInt				nObjectType;		/**<  '0'-> Container, '1'-> Image, '2'->Video, '3'->Music */
	SMPUint				duration;			/**<  Play time in seconds */
	SMPInt				nChildCount;		/**<  Child count of this object. */
}OBJECT_INFO_T;


/**
  * @brief Device Name Filter Structure
  *
  * This structure will be used to store the device name filters to be used.
  */
typedef struct
{
	SMPChar* PATTERN;						/**< Pattern of the Filter */
	SMPInt b_include;						/**< Include flag */
	SMPChar* reject_chars;					/**< Characters to be rejected */
} ACL_DEVICENAME_FILTER;


/**
  * @brief SMP Argument structure
  *
  * This structure will be used to store the argument name and value.
  */
typedef struct
{
	SMPChar*		pArgumentName;			/**<  Argument Name */
	SMPChar*		pArgumentVal;			/**<  Argument Value */
}stArgument;


/**
* @brief SMP Extended Argument structure
*
* This structure will be used to store the argument name and value.
*/

typedef struct
{
	SMPChar*		pArgumentName;			/**<  Argument Name */
	SMPChar*		pArgumentVal;			/**<  Argument Value */
	SMPVoid*		pArgumentValEx;			/**<  Extra Argument Value - For void data types */
}stArgumentEx;

/**
* @brief SMP Action Info structure
*
* This structure will be used to store the action request information.
*/


typedef struct
{
	SMPChar*		pIPAddress;			/**<  IP address */
	SMPChar*		pServiceType;		/**<  Service Type  */
	SMPChar*		pActionName;		/**<  Action name */
	SMPAppList*	pArgumentList;			/**<  Argument List */
}stActionRequestInfo;


/**
  * @brief SMP Action Info structure
  *
  * This structure will be used to store the action request information.
  */
typedef struct
{
	SMPChar*		pServiceType;		/**<  Service Type  */
	SMPAppList*	pStateVarList;			/**<  State variable List */
}stStateVarInfo;


/**
  * @brief SMP Device Name Filter Structure
  *
  * This structure will be used to store the action request information.
  */
typedef struct
{
	SMPChar * PATTERN;					/**< Pattern of the Filter */
	SMPInt b_include;					/**< Include flag */
	SMPChar  * reject_chars;			/**< Characters to be rejected */
} stAclDeviceNameFilter;


/**
  * @brief SMP Access Control List Entry Structure
  *
  * This structure will be used to store an access control list.
  */
typedef struct
{
	SMPChar *ip_addr;					/**< IP Address */
	SMPChar *mac_addr;					/**< MAC Address */
	SMPChar *device_name;				/**< Name of the Device */
} stAclEntry;


#ifdef __cplusplus
	}
#endif

#endif /* SMPSTRUCTURE_H */

