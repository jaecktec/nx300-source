/*
 * Samsung UPnP Framework ver 1.1
 * Copyright (c) 2008 TNR&D, Multimedia Lab, Samsung Electronics, Inc.
 * All right reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Electronics, Inc. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung Electronics.
 */

/**
 * This file manages the error code of the DMS.
 * @name		Errorcode.h
 * @author		Ganesh
 * @version	$1.0$
 */

#ifndef DMSERRORCODE_H
#define DMSERRORCODE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TRUE
 #define	TRUE		1
#endif

#ifndef FALSE
 #define	FALSE		0
#endif

/* DMS Error code */
typedef enum
{
	DMS_SUCCESS,										/* Success */
	DMS_FAILED,										/* Failed */
	DMS_INVALID_PARAM,								/* Invalid function argument */
	DMS_MEMORY_NOT_AVAILABLE,						/* Memory allocation failed */
	DMS_INVALID_DEVICETYPE,							/* Wrong device type. */
	DMS_INVALID_SERVICETYPE,							/* Wrong service type. */

	/* Device List related errors */
	DMS_DEVICE_NOT_FOUND,							/* Device is not found in the device list */
	DMS_DEVICE_ALREADY_EXISTS,						/* Device is already exists in the device list */

	/* Description related errors */
	DMS_DESC_NO_XML_DATA,							/* No XML data for parse the description. */
	DMS_DESC_INVALID_XML,							/* Invalid XML data. */
	DMS_DESC_FILE_READ_ONLY,

	DMS_CANNOT_SEND_DATA,
	DMS_CANNOT_PARSE_HEADER,
	DMS_INVALID_DATA,
	DMS_CANNOT_ADD_SUBSCRIPTION,
	DMS_CANNOT_CREATE_MAPPING_LIST,
	DMS_CANNOT_FIND_SUBSCRIBER,
	DMS_NETWORK_INTERFACE_NOT_FOUND,				/**< No network interface found. */	
	DMS_BAD_REQUEST  = 400,

	/* UPnP errors */
	DMS_UPNP_INVALID_ACTION = 401,					/* Invalid Action */
	DMS_UPNP_INVALID_ARGS = 402,						/* Invalid SOAP argument */
	DMS_UPNP_INVALID_VAR = 404,						/* No state variable by that name at this service*/
	DMS_UPNP_PRECONDITION_FAILED = 412	,			/* precondition failed */
	DMS_UPNP_ACTION_FAILED = 501,					/* Action Failed */

	// Common Action Errors
	DMS_UPNP_ARGUMENT_VALUE_INVALID = 600,							/* Argument Value Invalid */
	DMS_UPNP_ARGUMENT_VALUE_OUT_OF_RANGE = 601,				/* Argument Value Out of Range */
	DMS_UPNP_OPTIONAL_ACTION_NOT_IMPLEMENTED = 602,			/* Optional Action Not implemented */
	DMS_UPNP_OUT_OF_MEMORY = 603,											/* Out of Memory */
	DMS_UPNP_HUMAN_INTERVENTION_REQUIRED = 604,					/* Human Intervention Required  */
	DMS_UPNP_STRING_ARGUMENT_TOO_LONG = 605,						/* String Argument Too Long */
	DMS_UPNP_ACTION_NOT_AUTHORIZED = 606,								/* Action not authorized */
	DMS_UPNP_SIGNATURE_FAILURE = 607,										/* Signature failure */
	DMS_UPNP_SIGNATURE_MISSING = 608,										/* Signature missing */
	DMS_UPNP_NOT_ENCRYPTED = 609,												/* Not encrypted */
	DMS_UPNP_INVALID_SEQUENCE = 610,										/* Invalid Sequence */
	DMS_UPNP_INVALID_CONTROL_URL = 611,									/* Invalid control URL */
	DMS_UPNP_NO_SUCH_SESSION = 612,										/* No such session */

	// Action-specific Errors
	DMS_UPNP_TRANSITION_NOT_AVAILABLE = 701,							/* Transition not available */		// For Renderer, CP
	DMS_UPNP_NO_SUCH_OBJECT = 701,											/* No such object */						// For DMS
	DMS_UPNP_NO_CONTENTS = 702,												/* No contents  */
	DMS_UPNP_READ_ERROR = 703,													/* Read error */
	DMS_UPNP_FORMAT_NOT_SUPPORTED_FOR_PLAYBACK = 704,	/* Format not supported for playback */
	DMS_UPNP_TRANSPORT_IS_LOCKED = 705,									/* Transport is locked */
	DMS_UPNP_INVALID_CONNECTION_REFERENCE = 706,				/* Invalid connection reference */
	DMS_UPNP_UNSUPPORT_SEARCH_CRITERIA = 708,						/* Unsupported search criteria */
	DMS_UPNP_UNSUPPORT_SORT_CRITERIA = 709,							/* Unsupported sort criteria */
	DMS_UPNP_SEEK_MODE_NOT_SUPPORTED = 710,						/* Seek mode not supported */		// For Renderer, CP
	DMS_UPNP_NO_SUCH_CONTAINER = 710,									/* No Such Container */					// For DMS
	DMS_UPNP_ILLEGAL_SEEK_TARGET = 711,									/* Illegal seek target */
	DMS_UPNP_BAD_METADATA = 712,												/* Bad metadata */
	DMS_UPNP_RESTRICTED_PARENT_OBJECT = 713,							/* Restricted parent object */
	DMS_UPNP_ILLEGAL_MIME_TYPE = 714,										/* Illegal MIME-type */
	DMS_UPNP_CONTENT_BUSY = 715,												/* Content BUSY */
	DMS_UPNP_RESOURCE_NOT_FOUND = 716,									/* Resource not found */
	DMS_UPNP_PLAY_SPEED_NOT_SUPPORTED = 717,						/* Play speed not supported */
	DMS_UPNP_INVALID_INSTANCEID = 718,										/* Invalid InstanceID */
	DMS_UPNP_CANNOT_PROCESS = 720,											/* Cannot process the request */
	DMS_UPNP_FINISH_SEARCH,															/* Only for Contents Manager */
	DMS_UPNP_DUPLICATE_SSDP,											/**< Duplicate SSDP headers is added. */
	DMS_UNKNOWN_ERROR = -1,											/* Unknow error occur */
	DMS_INVALID_INDEX = -1	  			/* Invalid index value */

}DMS_ERROR_CODE;

#ifdef __cplusplus
	}
#endif

#endif /* DMSERRORCODE_H */

