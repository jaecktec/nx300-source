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
 * This file manages the error code of the CORE.
 * @name		Errorcode.h
 * @author		Ganesh
 * @version	$1.0$
 */

#ifndef ERRORCODE_H
#define ERRORCODE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TRUE
 #define	TRUE		1
#endif

#ifndef FALSE
 #define	FALSE		0
#endif

/* CORE Error code */
typedef enum
{
	DMSAPP_SUCCESS,											/* Success */
	DMSAPP_FAILED,											/* Failed */
	DMSAPP_INVALID_PARAM,									/* Invalid function argument */
	DMSAPP_MEMORY_NOT_AVAILABLE,						/* Memory allocation failed */
	DMSAPP_INVALID_DEVICETYPE,							/* Wrong device type. */
	DMSAPP_INVALID_SERVICETYPE,							/* Wrong service type. */

	/* Device List related errors */
	DMSAPP_DEVICE_NOT_FOUND,							/* Device is not found in the device list */
	DMSAPP_DEVICE_ALREADY_EXISTS,						/* Device is already exists in the device list */

	/* Description related errors */
	DMSAPP_DESC_NO_XML_DATA,							/* No XML data for parse the description. */
	DMSAPP_DESC_INVALID_XML,								/* Invalid XML data. */

	DMSAPP_CANNOT_SEND_DATA,
	DMSAPP_CANNOT_PARSE_HEADER,
	DMSAPP_INVALID_DATA,
	DMSAPP_CANNOT_ADD_SUBSCRIPTION,
	DMSAPP_CANNOT_CREATE_MAPPING_LIST,
	DMSAPP_CANNOT_FIND_SUBSCRIBER,
	DMSAPP_NETWORK_INTERFACE_NOT_FOUND,				/**< No network interface found. */	
	DMSAPP_BAD_REQUEST  = 400,

	/* UPnP errors */
	DMSAPP_UPNP_INVALID_ACTION = 401,												/* Invalid Action */
	DMSAPP_UPNP_INVALID_ARGS = 402,													/* Invalid SOAP argument */
	DMSAPP_UPNP_INVALID_VAR = 404,													/* No state variable by that name at this service*/
	DMSAPP_UPNP_PRECONDITION_FAILED = 412	,								/* precondition failed */
	DMSAPP_UPNP_ACTION_FAILED = 501,												/* Action Failed */

	// Common Action Errors
	DMSAPP_UPNP_ARGUMENT_VALUE_INVALID = 600,							/* Argument Value Invalid */
	DMSAPP_UPNP_ARGUMENT_VALUE_OUT_OF_RANGE = 601,				/* Argument Value Out of Range */
	DMSAPP_UPNP_OPTIONAL_ACTION_NOT_IMPLEMENTED = 602,			/* Optional Action Not implemented */
	DMSAPP_UPNP_OUT_OF_MEMORY = 603,											/* Out of Memory */
	DMSAPP_UPNP_HUMAN_INTERVENTION_REQUIRED = 604,					/* Human Intervention Required  */
	DMSAPP_UPNP_STRING_ARGUMENT_TOO_LONG = 605,						/* String Argument Too Long */
	DMSAPP_UPNP_ACTION_NOT_AUTHORIZED = 606,								/* Action not authorized */
	DMSAPP_UPNP_SIGNATURE_FAILURE = 607,										/* Signature failure */
	DMSAPP_UPNP_SIGNATURE_MISSING = 608,										/* Signature missing */
	DMSAPP_UPNP_NOT_ENCRYPTED = 609,												/* Not encrypted */
	DMSAPP_UPNP_INVALID_SEQUENCE = 610,										/* Invalid Sequence */
	DMSAPP_UPNP_INVALID_CONTROL_URL = 611,									/* Invalid control URL */
	DMSAPP_UPNP_NO_SUCH_SESSION = 612,										/* No such session */

	// Action-specific Errors
	DMSAPP_UPNP_TRANSITION_NOT_AVAILABLE = 701,							/* Transition not available */		// For Renderer, CP
	DMSAPP_UPNP_NO_SUCH_OBJECT = 701,											/* No such object */						// For DMS
	DMSAPP_UPNP_NO_CONTENTS = 702,												/* No contents  */
	DMSAPP_UPNP_READ_ERROR = 703,													/* Read error */
	DMSAPP_UPNP_FORMAT_NOT_SUPPORTED_FOR_PLAYBACK = 704,	/* Format not supported for playback */
	DMSAPP_UPNP_TRANSPORT_IS_LOCKED = 705,									/* Transport is locked */
	DMSAPP_UPNP_INVALID_CONNECTION_REFERENCE = 706,				/* Invalid connection reference */
	DMSAPP_UPNP_UNSUPPORT_SEARCH_CRITERIA = 708,						/* Unsupported search criteria */
	DMSAPP_UPNP_UNSUPPORT_SORT_CRITERIA = 709,							/* Unsupported sort criteria */
	DMSAPP_UPNP_SEEK_MODE_NOT_SUPPORTED = 710,						/* Seek mode not supported */		// For Renderer, CP
	DMSAPP_UPNP_NO_SUCH_CONTAINER = 710,									/* No Such Container */					// For DMS
	DMSAPP_UPNP_ILLEGAL_SEEK_TARGET = 711,									/* Illegal seek target */
	DMSAPP_UPNP_BAD_METADATA = 712,												/* Bad metadata */
	DMSAPP_UPNP_RESTRICTED_PARENT_OBJECT = 713,							/* Restricted parent object */
	DMSAPP_UPNP_ILLEGAL_MIME_TYPE = 714,										/* Illegal MIME-type */
	DMSAPP_UPNP_NO_SUCH_SOURCE_RESOURCE = 714,										/* No such source resource */
	DMSAPP_UPNP_CONTENT_BUSY = 715,												/* Content BUSY */
	DMSAPP_UPNP_RESOURCE_NOT_FOUND = 716,									/* Resource not found */
	DMSAPP_UPNP_PLAY_SPEED_NOT_SUPPORTED = 717,						/* Play speed not supported */
	DMSAPP_UPNP_NO_SUCH_FILE_TRANSFER = 717,						/* No such file tranfer */
	DMSAPP_UPNP_INVALID_INSTANCEID = 718,										/* Invalid InstanceID */
	DMSAPP_UPNP_NO_SUCH_DESTINATION_RESOURCE = 718,										/* Invalid InstanceID */
	DMSAPP_UPNP_CANNOT_PROCESS = 720,											/* Cannot process the request */
	DMSAPP_UPNP_FINISH_SEARCH,															/* Only for Contents Manager */
	DMSAPP_UPNP_DUPLICATE_SSDP,				/**< Duplicate SSDP headers is added. */
	
	DMSAPP_UPNP_OPEN_THE_POPUP_FLASH_ERROR = 801,     
	DMSAPP_UPNP_FLASH_ERROR = 802,  
    DMSAPP_UPNP_SHOT_FAIL_ERROR = 803,                                   /* Shot Fail Error */
    DMSAPP_UPNP_TOUCH_AF_SET_ERROR = 804, 

	DMSAPP_UNKNOWN_ERROR = -1,											/* Unknow error occur */
	DMSAPP_ERROR_INVALID_INDEX = DMSAPP_UNKNOWN_ERROR	  			/* Invalid index value */

}DMSAPP_ERROR_CODE;

#ifdef __cplusplus
	}
#endif

#endif /* COREERRORCODE_H */

