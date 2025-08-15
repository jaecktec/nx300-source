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


#ifndef __MDM_CLIENT_LIB_ROAMING_H__
#define __MDM_CLIENT_LIB_ROAMING_H__

#include "mdm_client_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup mdm_roaming
 *	Provides policies for roaming control.
 *	@{
 */

/**
 * @par Description:
 * API to get sync roaming is allowed or restricted.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @return MDM_ALLOWED: allowed, MDM_RESTRICTED: restricted
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see
 * @remarks None.
 *
 * @par Sample code:
 * @code

 mdm_status_t status = MDM_ALLOWED;
 status = mdm_get_allow_roaming_sync();
 if (status == MDM_STATUS_ERROR) {
 	// function error
 } else {
 	// function success
 }
 * @endcode
 */
mdm_status_t mdm_get_allow_roaming_sync(void);

/**
 * @par Description:
 * API to get data roaming is allowed or restricted.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @return MDM_ALLOWED: allowed, MDM_RESTRICTED: restricted
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see
 * @remarks None.
 *
 * @par Sample code:
 * @code

 mdm_status_t status = MDM_ALLOWED;
 status = mdm_get_allow_roaming_data();
 if (status == MDM_STATUS_ERROR) {
 	// function error
 } else {
 	// function success
 }
 * @endcode
 */
mdm_status_t mdm_get_allow_roaming_data(void);

/**
 * @par Description:
 * API to get push roaming is allowed or restricted.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @return MDM_ALLOWED: allowed, MDM_RESTRICTED: restricted
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see
 * @remarks None.
 *
 * @par Sample code:
 * @code

 mdm_status_t status = MDM_ALLOWED;
 status = mdm_get_allow_roaming_push();
 if (status == MDM_STATUS_ERROR) {
 	// function error
 } else {
 	// function success
 }
 * @endcode
 */
mdm_status_t mdm_get_allow_roaming_push(void);

/**
 * @par Description:
 * API to allow or restrict sync during Roaming
 *
 * @par Purpose:

 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *

 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disable sync during Roaming, user cannot enable.
 *                  MDM_ALLOWED: user control restored but will not enable it
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see
 * @remarks None.
 *
 * @par Sample code:
 * @code

 mdm_result_t ret = 0;
 mdm_status_t n_status = MDM_RESTRICTED;

 ret = mdm_set_allow_roaming_sync(n_status);
 * @endcode
 */
mdm_result_t mdm_set_allow_roaming_sync(mdm_status_t n_status);

/**
 * @par Description:
 * API to allow or restrict data during Roaming
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disable data during Roaming, user cannot enable.
 *                  MDM_ALLOWED: user control restored but will not enable it
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see
 * @remarks None.
 *
 * @par Sample code:
 * @code

 mdm_result_t ret = 0;
 int n_status = MDM_RESTRICTED;

 ret = mdm_set_allow_roaming_data(n_status);
 * @endcode
 */
mdm_result_t mdm_set_allow_roaming_data(mdm_status_t n_status);

/**
 * @par Description: set push during Roaming
 * API to allow or restrict push during Roaming
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disable push during Roaming, user cannot enable.
 *                  MDM_ALLOWED: user control restored but will not enable it
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see
 * @remarks None.
 *
 * @par Sample code:
 * @code

 mdm_result_t ret = 0;
 int n_status = MDM_RESTRICTED;

 ret = mdm_set_allow_roaming_push(n_status);
 * @endcode
 */
mdm_result_t mdm_set_allow_roaming_push(mdm_status_t n_status);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __MDM_CLIENT_LIB_ROAMING_H__ */
