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
 * @file		Errorcode.h
 * @brief		This file manages the error code of the DLNA.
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



#ifndef CNCERRORCODE_H
#define CNCERRORCODE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TRUE
 #define	TRUE		1
#endif

#ifndef FALSE
 #define	FALSE		0
#endif

/* DLNA Error code */
typedef enum
{
	CNC_SUCCESS,												/* Success */
	CNC_FAILED,													/* Failed */
	CNC_INVALID_PARAM,										/* Invalid function argument */
	CNC_MEMORY_NOT_AVAILABLE,						/* Memory is not available to allocation */
	CNC_CANNOT_SEND_DATA,
	CNC_CANNOT_PARSE_HEADER,
	CNC_INVALID_DATA,
	CNC_REGISTER_FOR_READ,

	CNC_INVALID_INDEX = -1								/* Invalid index */
}CNC_ERROR_CODE;

#ifdef __cplusplus
	}
#endif

#endif /* CNCERRORCODE_H */

