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
* @file		UPnPStructures.h
* @brief		This file has defines, structure and function prototype of UPnPStructures.
* @author		Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/
 
/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef UPNPSTRUCTURES_H
#define UPNPSTRUCTURES_H

/* Header files included */
#include "SMPType.h"
#include "SMPString.h"
#include "SMPList.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


#define UPNP_SSDP_ADDR _T("239.255.255.250")	/**< Multicast IP address to send/recieve ALIVE/BYEBYE messages */
#define UPNP_SSDP_PORT 1900						/**< Multicast port to send/recieve ALIVE/BYEBYE messages */
#define UPNP_SSDP_ALL _T("ssdp:all")			/**< Catagory ALL - Devices and Services */
#define UPNP_SSDP_ROOT _T("upnp:rootdevice")	/**< Root Device */


/**
  * @brief This enum defines the type of the m-search message being sent.
  */
typedef enum
{
	MULTICAST_MSEARCH,					/**< Multicast search */
	UNICAST_MSEARCH						/**< Unicast search */
}MSEARCHTYPE;


/**
  *  @brief This enum defines the current state of the rescan process.
  */
typedef enum
{
	NO_RESCAN,							/**< NO rescan */
	RESCAN_QUEUE,						/**< Rescan is in Queue */
	RESCAN_PROGRESS						/**< Rescan is in Progress */
}
SMP_RESCAN_STATE;

/**
  *  @brief This enum the direction of the argument. 
  */
typedef enum
{
	SMPARG_DIRECTION_OUT = 0,			/**< Argument direction is OUT */
	SMPARG_DIRECTION_IN					/**< Argument direction is IN */
}SMPArgDirection;


/**
  * @brief DLNA Detail device information structure
  *
  * This structure will be used to get the detailed device information from the DLNA stack.
  */
typedef struct
{
	SMPString*	pszDeviceName;			/**<  Device name */
	SMPString*	pszUDN;					/**<  Unique Device Number */
	SMPString*	pszIPAddress;			/**<  Device IP address. */
	SMPString*	pszUrlBase;				/**<  Device IP address. */
	SMPPort	nPort;						/**<  Device Port number*/
	SMPString*	pszLocation;			/**<  Device Location*/
	SMPString*	pszSerialNumber;		/**<  Device  serial number. */
	SMPString*	pszManufacturerName;	/**<  Device  manufacturer name */
	SMPString*	pszModelName;			/**<  Device  model name */
	SMPString*	pszModelNumber;			/**<  Device  model number */
	SMPString*	pszDeviceType;			/**<  Device  Type */
	SMPList* pIconInfoList;				/**< Device Icon Info. */
}stDetailDeviceInfo;


/**
* @brief DLNA device icon information structure
*
* This structure will be used to get the device icon information from the DLNA stack.
*/
typedef struct
{
	SMPString* pMimeType;				/**<  Mime Type of icon*/
	SMPString* pURL;					/**<  URL of icon */
	SMPString* pWidth;					/**<  Width of icon in pixels */
	SMPString* pHeight;					/**<  Height of icon in pixels */
	SMPString* pDepth;					/**<  Depth of icon in pixels */
}stDeviceIconfInfo;


/**
  * @brief DLNA device information structure
  *
  * This structure will be used to get the device information from the DLNA stack.
  */
typedef struct
{
	SMPString*	pszDeviceName;			/**<  Device name */
	SMPString*	pszUDN;					/**<  Unique Device Number */
	SMPString*	pszDeviceType;			/**<  Device  Type */
	SMPInt		DeviceValidated;		/**<  Status of device validation */
}stDeviceInfo;


/**
  * @brief Detailed service information structure
  *
  * This structure will be used to get the detailed service information.
  */
typedef struct
{
	SMPString*	pszServiceType;			/**<  Service Type */
	SMPString*	pszServiceID;			/**<  Service ID */
	SMPString*	pszServiceVersion;		/**<  Service Version. */
	SMPString*	pszSerDescURL;			/**<  Service description URL. */
	SMPString*	pszControlCbURL;		/**<  Service Control Callback URL */
	SMPString*	pszEventSubURL;			/**<  Service Event subscription URL */
}stDetailServiceInfo;


/**
  * @brief Service information structure
  *
  * This structure will be used to get the service information.
  */
typedef struct
{
	SMPString*	pszServiceType;			/**<  Service Type */
	SMPString*	pszServiceID;			/**<  Service ID */
	SMPString*	pszServiceVersion;		/**<  Service Version. */
}stServiceInfo;


/**
  * @brief Action information structure
  *
  * This structure will be used to get the action information.
  */
typedef struct
{
	SMPString*	pszActionName;			/**<  Action Name */
	SMPList*	pArgumentList;			/**<  Argument List  */
}stActionInfo;


/**
  * @brief Action information structure
  *
  * This structure will be used to get the action information.
  */
typedef struct
{
	SMPString*		pszArgumentName;			/**<  Argument Name */
	SMPArgDirection	eDirection;					/**<  Argument direction ( IN/OUT) */
	SMPString*		pszRelatedStateVarName;		/**<  Related State variable Name */
	SMPBool		bRetVal;						/**<  This argument is first one or not. */
}stArgumentInfo;


/**
  * @brief State variable information structure
  *
  * This structure will be used to get the State variable information.
  */
typedef struct
{
	SMPString*				pszStateVarName;	/**<  State variable Name */
	SMPBool				bEventable;				/**<  Eventable state  */
	SMPString*			pszDataType;			/**<  State variable Data type */
}stStateVariableInfo;


/**
  * @brief Detailed State variable information structure
  *
  * This structure will be used to get the detailed State variable information.
  */
typedef struct
{
	SMPString*				pszStateVarName;		/**<  State variable Name */
	SMPBool				bEventable;					/**<  Eventable state  */
	SMPString*			pszDataType;				/**<  State variable Data type */
	SMPString* 			pszVariableValue;			/**<  State variable value */
	SMPList*				pAllowedVariableValue;	/**<  Allowed State variable value list */
	SMPInt					nAllowedMaxRange;		/**<  State variable value maximum range  */
	SMPInt					nAllowedMinRange;		/**<  State variable value minimum range  */
	SMPInt					nStepRange;				/**<  State variable value step range  */
}stDetailStateVariableInfo;


/**
* @brief Subscriber information structure
*
* This structure will be used to get the Subscriber information.
*/
typedef struct
{
	SMPString*			pszSID;					/**<  SID */	
	SMPString*			pszUDN;					/**<  Device UDN */	
	SMPString*			pszServiceName;			/**<  ServiceName */
}stSubscriberInfo;


/**
* @brief This class has action's arguments name and value.
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class ArgumentList : private SMPUncopyable
class ArgumentList
{
public :
	ArgumentList()
	{
		pszName = NULL;
		pszValue = NULL;
	}
	~ArgumentList()
	{
		if(pszName)	delete (pszName);
		if(pszValue)	delete (pszValue);
	};
public :
	SMPString *pszName;							/**<  Argument Name */
	SMPString *pszValue;						/**<  Argument Value */
};


/**
	@brief This is additional unknown SSDP headers list.
*/
typedef struct
{
	SMPString* pHedearTag;						/**<  Header Tag Name */
	SMPString* pHedearVal;						/**<  Header Tag Value */
}UnknownSSDPHeaders; 


#endif // UPNPSTRUCTURES_H

