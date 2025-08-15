/*
 *  MDM client library
 *
 * Copyright (c) 2011 Samsung Electronics Co., Ltd All Rights Reserved
 *
 * Contact: Pilsik Choi <pilsik.choi@samsung.com>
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


#ifndef __MDM_CLIENT_LIB_H__
#define __MDM_CLIENT_LIB_H__

#include "mdm/application.h"
#include "mdm/bluetooth.h"
#include "mdm/eas.h"
#include "mdm/misc.h"
#include "mdm/password.h"
#include "mdm/roaming.h"
#include "mdm/security.h"
#include "mdm/wifi.h"

/**
 * Policy change notification type
 * @see
 */
typedef enum {
	MDM_POLICY_ON_PASSWORD,		/* Password status changed, refer to the mdm_password_status_t */
	MDM_POLICY_ON_WIFI,			/* WiFi not allowed */
	MDM_POLICY_ON_BT,				/* Bluetooth not allowed */
	MDM_POLICY_ON_CAMERA,			/* Camera not allowed */
	MDM_POLICY_ON_ROAMING_SYNC,	/* Roaming sync not allowed */
	MDM_POLICY_ON_LOCATION,		/* Location service not allowed */
	MDM_POLICY_ON_MIC,			/* Microphone not allowed */
	MDM_POLICY_ON_MOBILE_AP,		/* Mobile AP not allowed */
	MDM_POLICY_ON_KIES,			/* Kies not allowed */
	MDM_POLICY_ON_MESSAGE,
	MDM_POLICY_ON_EMAIL,
	MDM_POLICY_ON_BROWSER,
	MDM_POLICY_NOTI_MAX
} mdm_policy_noti_t;

#ifdef __cplusplus
extern "C" {
#endif

typedef int policy_receiver_handle;

/**
 * Policy receiver callback
 * @see
 */
typedef void (*on_policy_receiver_callback)(int status, void * p_user_data);

/** @addtogroup mdm_admin
 *	Provides APIs for mdm service control.
 *	@{
 */

/**
 * @par Description:
 * API to connect to MDM server daemon, and get caller information.
 *
 * @par Purpose:
 * To verify whether caller is authorized or not and
 * get MDM client information for communication with MDM server daemon
 *
 * @par Typical use case:
 * Calling this function is the first step to call MDM APIs.
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * After receiving response from MDM server daemon, MDM APIs are open to caller.
 * this is singleton.
 *
 * @param[in]
 * @param[out]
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
	mdm_result_t ret = MDM_RESULT_SUCCESS;
	ret = mdm_get_service();
	if (ret == MDM_RESULT_SUCCESS) {
		call MDM APIs
	}
 *
 * @endcode
 */
mdm_result_t mdm_get_service(void);

/**
 * @par Description:
 * Closes the connection, and release the resources
 *
 * @par Purpose:
 * To close the connection
 *
 * @par Typical use case:
 * Call this function when caller finishes calling MDM APIs
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]
 * @param[out]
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
	mdm_result_t ret = MDM_RESULT_SUCCESS;
	ret = mdm_get_service();
	if (ret == MDM_RESULT_SUCCESS) {
		call MDM APIs
	}
	ret = mdm_release_service();
 *
 * @endcode
 */
mdm_result_t mdm_release_service(void);

/**
 * @par Description:
 * API to register callback to be called when policy is changed.
 *
 * @par Purpose:
 * while any applications are running using platform resources controlled by MDM,
 * they should handle the error case that using platform resources are not allowed by MDM policy changed.
 *
 * @par Typical use case:
 * Security policy is arrived while using Camera
 * 1) Camera app is running on foreground
 *    - Display notification pop-up and close application.
 *    - Closing camera in capture mode : cancel taking photo
 *    - Closing camera while recording : Auto-save recording file
 * 2) Camera app is running on background
 *    - If a user access to Camera app, display notification pop-up and
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] policy_noti Policy change notification type
 * @param[in] p_user_data Caller's user data
 * @param[in] fp_callback Caller's callback is called when policy is changed.
 * @param[out]
 *
 * @return the policy receiver handle on success, -1 on error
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
	policy_receiver_handle handle = -1;
	handle = mdm_register_policy_receiver(MDM_POLICY_ON_CAMERA, p_user_data, _receiver_callback);
	if (handle != -1) {

	}
 *
 * @endcode
 */
policy_receiver_handle mdm_register_policy_receiver(mdm_policy_noti_t policy_noti, void * p_user_data, on_policy_receiver_callback fp_callback);

/**
 * @par Description:
 * API to deregister callback which is called when policy is changed.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] handle: the policy receiver handle, as returned by mdm_register_policy_receiver
 * @param[out]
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
 * mdm_result_t ret = MDM_RESULT_SUCCESS;
 * policy_receiver_handle handle = -1;
 * handle = mdm_register_policy_receiver(MDM_POLICY_ON_CAMERA, p_user_data, _receiver_callback);
 * if (handle != -1) {
 *	ret = mdm_deregister_policy_receiver(handle);
 * }
 *
 * @endcode
 */
mdm_result_t mdm_deregister_policy_receiver(policy_receiver_handle handle);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __MDM_CLIENT_LIB_H__ */
