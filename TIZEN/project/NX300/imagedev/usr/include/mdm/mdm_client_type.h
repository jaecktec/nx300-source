/*
 *  MDM client library
 *
 * Copyright (c) 2011 Samsung Electronics Co., Ltd All Rights Reserved
 *
 * Contact: Seokey Jeong <seokey.jeong@samsung.com>
 *
 * PROPRIETARY/CONFIDENTIAL
 *
 * This software is the confidential and proprietary information of
 * SAMSUNG ELECTRONICS ("Confidential Information"). You agree and acknowledge that this software is
 * owned by Samsung and you shall not disclose such Confidential Information and shall
 * use it only in accordance with the terms of the license agreement
 * you entered into with SAMSUNG ELECTRONICS.  SAMSUNG make no
 * representations or warranties about the suitability
 * of the software, either express or implied, including but not
 * limited to the implied warranties of merchantability, fitness for a particular purpose, or non-infringement.
 * SAMSUNG shall not be liable for any damages suffered by licensee arising out of or related to this software.
 */

 /*
* @brief	This file serves as interface between the Application and MDM server daemon.
*/

#ifndef __MDM_CLIENT_LIB_TYPE_H__
#define __MDM_CLIENT_LIB_TYPE_H__

#include <glib.h>

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * MDM API result
 * @see
 */
typedef enum _mdm_result {
	MDM_RESULT_INVALID_PARAM = -3,
	MDM_RESULT_NOT_SUPPORTED = -2,
	MDM_RESULT_FAIL		 = -1,
	MDM_RESULT_SUCCESS	 = 0,
} mdm_result_t;

/**
 * MDM Policy status
 * @see
 */
typedef enum _mdm_status {
	MDM_STATUS_ERROR	= -1,

	MDM_ALLOWED		= 0,
	MDM_RESTRICTED		= 1,

	MDM_ENABLED		= 0,
	MDM_DISABLED		= 1,

	MDM_FALSE		= 0,
	MDM_TRUE		= 1,
} mdm_status_t;


/**
 * Place at the front of any structure or block of memory that is intended to
 * be disowned by the allocator, to be discarded by a subsequent owner.
 * @see
 */
typedef struct _mem_header {
	int id;					/* Internal id */
	void (* free_func)(void * block);	/* Pointer to function used to free this block of memory */
} mem_header_t;

/**
 * This structure is used to store GList
 * @see
 */
typedef struct _mdm_data {
	mem_header_t mem_header;
	void * data;			/* Pointer to the GList */
} mdm_data_t;

#ifdef __cplusplus
}
#endif


#endif
