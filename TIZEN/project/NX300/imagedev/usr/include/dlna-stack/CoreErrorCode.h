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
 * @file		CoreErrorcode.h
 * @brief 		This file manages the error code of the CORE. 
 * @author	Ganesh
 * @version	$1.0$
 */

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef COREERRORCODE_H
#define COREERRORCODE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TRUE
 #define  	TRUE	(1)
#endif

#ifndef FALSE
 #define	FALSE	(0)
#endif

/* CORE Error code */
typedef enum
{
	CORE_SUCCESS,										/* Success */
	CORE_FAILED,										/* Failed */
	CORE_INVALID_PARAM,								/* Invalid function argument */
	CORE_MEMORY_NOT_AVAILABLE,						/* Memory allocation failed */
	CORE_INVALID_DEVICETYPE,							/* Wrong device type. */
	CORE_INVALID_SERVICETYPE,							/* Wrong service type. */

	/* Device List related errors */
	CORE_DEVICE_NOT_FOUND,							/* Device is not found in the device list */
	CORE_DEVICE_ALREADY_EXISTS,						/* Device is already exists in the device list */

	/* Description related errors */
	CORE_DESC_NO_XML_DATA,							/* No XML data for parse the description. */
	CORE_DESC_INVALID_XML,							/* Invalid XML data. */
	CORE_DESC_FILE_READ_ONLY,

	CORE_CANNOT_SEND_DATA,
	CORE_CANNOT_PARSE_HEADER,
	CORE_INVALID_DATA,
	CORE_CANNOT_ADD_SUBSCRIPTION,
	CORE_CANNOT_CREATE_MAPPING_LIST,
	CORE_CANNOT_FIND_SUBSCRIBER,
	CORE_NETWORK_INTERFACE_NOT_FOUND,				/**< No network interface found. */	
	CORE_BAD_REQUEST  = 400,

	/* UPnP errors */
	CORE_UPNP_INVALID_ACTION = 401,					/* Invalid Action */
	CORE_UPNP_INVALID_ARGS = 402,						/* Invalid SOAP argument */
	CORE_UPNP_INVALID_VAR = 404,						/* No state variable by that name at this service*/
	CORE_UPNP_PRECONDITION_FAILED = 412	,			/* precondition failed */
	CORE_UPNP_ACTION_FAILED = 501,					/* Action Failed */

	// Common Action Errors
	CORE_UPNP_ARGUMENT_VALUE_INVALID = 600,							/* Argument Value Invalid */
	CORE_UPNP_ARGUMENT_VALUE_OUT_OF_RANGE = 601,				/* Argument Value Out of Range */
	CORE_UPNP_OPTIONAL_ACTION_NOT_IMPLEMENTED = 602,			/* Optional Action Not implemented */
	CORE_UPNP_OUT_OF_MEMORY = 603,											/* Out of Memory */
	CORE_UPNP_HUMAN_INTERVENTION_REQUIRED = 604,					/* Human Intervention Required  */
	CORE_UPNP_STRING_ARGUMENT_TOO_LONG = 605,						/* String Argument Too Long */
	CORE_UPNP_ACTION_NOT_AUTHORIZED = 606,								/* Action not authorized */
	CORE_UPNP_SIGNATURE_FAILURE = 607,										/* Signature failure */
	CORE_UPNP_SIGNATURE_MISSING = 608,										/* Signature missing */
	CORE_UPNP_NOT_ENCRYPTED = 609,												/* Not encrypted */
	CORE_UPNP_INVALID_SEQUENCE = 610,										/* Invalid Sequence */
	CORE_UPNP_INVALID_CONTROL_URL = 611,									/* Invalid control URL */
	CORE_UPNP_NO_SUCH_SESSION = 612,										/* No such session */

	// Action-specific Errors
	CORE_UPNP_TRANSITION_NOT_AVAILABLE = 701,							/* Transition not available */		// For Renderer, CP
	CORE_UPNP_NO_SUCH_OBJECT = 701,											/* No such object */						// For DMS
	CORE_UPNP_NO_CONTENTS = 702,												/* No contents  */
	CORE_UPNP_READ_ERROR = 703,													/* Read error */
	CORE_UPNP_FORMAT_NOT_SUPPORTED_FOR_PLAYBACK = 704,	/* Format not supported for playback */
	CORE_UPNP_TRANSPORT_IS_LOCKED = 705,									/* Transport is locked */
	CORE_UPNP_INVALID_CONNECTION_REFERENCE = 706,				/* Invalid connection reference */
	CORE_UPNP_UNSUPPORT_SEARCH_CRITERIA = 708,						/* Unsupported search criteria */
	CORE_UPNP_UNSUPPORT_SORT_CRITERIA = 709,							/* Unsupported sort criteria */
	CORE_UPNP_SEEK_MODE_NOT_SUPPORTED = 710,						/* Seek mode not supported */		// For Renderer, CP
	CORE_UPNP_NO_SUCH_CONTAINER = 710,									/* No Such Container */					// For DMS
	CORE_UPNP_ILLEGAL_SEEK_TARGET = 711,									/* Illegal seek target */
	CORE_UPNP_BAD_METADATA = 712,												/* Bad metadata */
	CORE_UPNP_RESTRICTED_PARENT_OBJECT = 713,							/* Restricted parent object */
	CORE_UPNP_ILLEGAL_MIME_TYPE = 714,										/* Illegal MIME-type */
	CORE_UPNP_CONTENT_BUSY = 715,												/* Content BUSY */
	CORE_UPNP_RESOURCE_NOT_FOUND = 716,									/* Resource not found */
	CORE_UPNP_PLAY_SPEED_NOT_SUPPORTED = 717,						/* Play speed not supported */
	CORE_UPNP_INVALID_INSTANCEID = 718,										/* Invalid InstanceID */
	CORE_UPNP_CANNOT_PROCESS = 720,											/* Cannot process the request */
	CORE_UPNP_FINISH_SEARCH,															/* Only for Contents Manager */
	CORE_UPNP_DUPLICATE_SSDP,											/**< Duplicate SSDP headers is added. */
	CORE_UNKNOWN_ERROR = -1,											/* Unknow error occur */
	CORE_INVALID_INDEX = CORE_UNKNOWN_ERROR	  			/* Invalid index value */

}CORE_ERROR_CODE;

typedef enum
{
		CORE_CPINIT_FAILED  = 300,						/** Instance creation Failure */
		CORE_SERVICE_NOT_FOUND,
		CORE_CPINIT_SUCCESS								/** Init successfull */
} CORE_INIT_ERROR_CODE;

#ifdef __cplusplus
	}
#endif

#endif /* COREERRORCODE_H */

