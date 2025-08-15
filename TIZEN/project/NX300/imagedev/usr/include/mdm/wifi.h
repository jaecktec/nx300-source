/*
 * MDM client library
 *
 * Copyright (c) 2012 Samsung Electronics Co., Ltd All Rights Reserved
 *
 * Contact: Insung Cho <in.sung.cho@samsung.com>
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


#ifndef __MDM_CLIENT_LIB_WIFI_H__
#define __MDM_CLIENT_LIB_WIFI_H__

#include "mdm_client_type.h"

/**
 * Application Information
 * @see
 */
struct  _dhcp_info_t{
	char *dns1;
	char *dns2;
	char *gateway;
	char *ipAddress;
	char *netmask;
};
typedef struct _dhcp_info_t dhcp_info_t;

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup mdm_wifi
 *	Provides policies for wifi control.
 *	@{
 */

/**
 * @par Description:
 * API to allow or restrict WiFi
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables Wifi, user cannot enable.
 *                  MDM_ALLOWED: user control restored but will not enable it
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
	ret = mdm_set_allow_wifi(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_wifi(mdm_status_t value);

/**
 * @par Description:
 * API to get WiFi is allowed or restricted.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]
 * @param[out]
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
	status = mdm_get_allow_wifi();
	if (status == MDM_RESTRICTED) {

	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_wifi(void);

/**
 * @par Description:
 * API to get Wifi network SSID
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * On success, copied string shall be returned.
 * It should be freed by caller when reaches the end of its life.
 *
 * @param[in]
 * @param[out]
 *
 * @return Memory address on success, NULL pointer on error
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
	 char * lp_ssid = NULL;
	 lp_ssid = mdm_get_wifi_ssid();
	 if (lp_ssid != NULL) {

	 }
 *
 * @endcode
 */
char * mdm_get_wifi_ssid(void);

/**
 * @par Description:
 * API to check Wifi network SSID is hidden or not
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]
 * @param[out]
 *
 * @return MDM_TRUE on hidden SSID, MDM_FALSE on public SSID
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
	mdm_status_t status = MDM_FALSE;
	status = mdm_get_wifi_hidden_ssid();
	if (status == MDM_TRUE) {

	}
 *
 * @endcode
 */
mdm_status_t mdm_get_wifi_hidden_ssid(void);

/**
 * @par Description:
 * API to connect wifi network
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]
 * @param[out]
 *
 * @return mdm_result_t MDM_RESULT_SUCCESS on success, MDM_RESULT_FAIL on fail.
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
 *	mdm_result_t ret = mdm_set_wifi_network();
 *  if(ret != MDM_RESULT_SUCCESS) {
 *
 *	}
 *
 * @endcode
 */

mdm_result_t mdm_set_wifi_network(void);
/**
 * @par Description:
 * API to get IP Address
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * On success, copied string shall be returned.
 * It should be freed by caller when reaches the end of its life.
 *
 * @param[in]
 * @param[out]
 *
 * @return IP Address of the device if WiFi is enabled. Returns Null if no WiFi is enabled on the device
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
	char * lp_ip = NULL;
	lp_ip = mdm_get_device_ip();
	if (lp_ip != NULL) {

	}
 *
 * @endcode
 */
char * mdm_get_device_ip(void);

/**
 * @par Description:
 * API to enable or disable WiFi
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_ENABLED enables WiFi.
 *                  MDM_DISABLED disable WiFi.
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
	ret = mdm_set_wifi_state(MDM_ENABLED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_wifi_state(mdm_status_t value);

/**
 * @par Description:
 * API to get WiFi enabled or disabled
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]
 * @param[out]
 *
 * @return MDM_ENABLED on WiFi enabled, MDM_DISABLED on WiFi disabled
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
	 mdm_status_t status = MDM_DISABLED;
	 status = mdm_get_wifi_state();
	 if (status == MDM_ENABLED) {

	 }
 *
 * @endcode
 */
mdm_status_t mdm_get_wifi_state(void);

/**
 * @par Description:
 * API to get Wifi MAC address
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * On success, copied string shall be returned.
 * It should be freed by caller when reaches the end of its life.
 *
 * @param[in]
 * @param[out]
 *
 * @return MAC address on success, NULL pointer on error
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
	 char *lp_ssid = NULL;
	 lp_ssid = mdm_get_wifi_mac_address();
	 if (lp_ssid != NULL) {

	 }
 *
 * @endcode
 */
char *mdm_get_wifi_mac_address(void);

mdm_data_t *mdm_get_wifi_dhcpinfo(void);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __MDM_CLIENT_LIB_WIFI_H__ */

