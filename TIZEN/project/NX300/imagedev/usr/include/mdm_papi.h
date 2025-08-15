/*
 *  MDM client library for Platform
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
* @brief	This file serves as interface between Platform and MDM server daemon.
*/


#ifndef __MDM_PLATFORM_API_H__
#define __MDM_PLATFORM_API_H__

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup mdm_admin
 *	Provides APIs for mdm service control.
 *	@{
 */

/**
 * @par Description:
 * API to connect to MDM server daemon, and get caller information.
 *
 * @par Purpose:
 * To verify caller is authorized or not and
 * get MDM client information for communication with MDM server daemon
 *
 * @par Typical use case:
 * Calling this function is the first step to call MDM APIs.
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * After receiving response from MDM server daemon, MDM APIs are open to caller.
 * This API is for only Test mode.
 *
 * @param[in] pkg_name caller's package name.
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
 * int ret = MDM_RESULT_SUCCESS;
 * ret = mdm_get_service_ext("com.samsung.mdm_test_tool");
 *
 * @endcode
 */
int mdm_get_service_ext(const char * pkg_name);

/**
 * @par Description:
 * API to register MDM client
 *
 * @par Purpose:
 * Only client already registered can get service from MDM server daemon
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] pkg_name Client package name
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
 * int ret = MDM_RESULT_SUCCESS;
 * ret = mdm_register_client("com.3rdparty.mdm_client");
 *
 * @endcode
 */
int mdm_register_client(const char * pkg_name);

/**
 * @par Description:
 * API to deregister MDM client
 *
 * @par Purpose:
 * Unregistered client can not get service from MDM server daemon
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] pkg_name Client package name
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
 * int ret = MDM_RESULT_SUCCESS;
 * ret = mdm_deregister_client("com.3rdparty.mdm_client");
 *
 * @endcode
 */
int mdm_deregister_client(const char * pkg_name);

/**
 * @par Description:
 * API to enable MDM client get service
 *
 * @par Purpose:
 * User client can enable or disable clients get service
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] pkg_name Client package name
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
 * int ret = MDM_RESULT_SUCCESS;
 * ret = mdm_enable_client("com.3rdparty.mdm_client");
 *
 * @endcode
 */
int mdm_enable_client(const char * pkg_name);

/**
 * @par Description:
 * API to disable MDM client get service
 *
 * @par Purpose:
 * User client can enable or disable clients get service
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] pkg_name Client package name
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
 * int ret = MDM_RESULT_SUCCESS;
 * ret = mdm_disable_client("com.3rdparty.mdm_client");
 *
 * @endcode
 */
int mdm_disable_client(const char * pkg_name);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __MDM_PLATFORM_API_H__ */
