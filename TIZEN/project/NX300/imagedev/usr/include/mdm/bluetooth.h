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


#ifndef __MDM_CLIENT_LIB_BLUETOOTH_H__
#define __MDM_CLIENT_LIB_BLUETOOTH_H__

#include "mdm_client_type.h"

typedef enum {
	MDM_BT_ALLOWED,
	MDM_BT_HANDSFREE_ONLY,
	MDM_BT_RESTRICTED,
} mdm_bt_allow_t;

/**
 * Paired Bluetooth device information
 * @see
 */
typedef struct {
	char *device_name;
	int major_class;
} mdm_bt_bonded_device_info_t;


#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup mdm_bluetooth
 *	Provides policies for bluetooth control.
 *	@{
 */

/**
 * @par Description: API to get info about bluetooth supported or not
 * This API can be used to get the device info that bluetooth is supported or not.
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
 * @param[out] mdm_status_t
 *
 * @return MDM_ENABLED on success, MDM_DISABLED code on error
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
  int main()
  {
	 mdm_result_t ret = mdm_is_bluetooth_supported();
	 if (ret == MDM_ENABLED){
	 	// bluetooth support
	 }
	 else{
	 	// bluetooth not support
	 }
 }
 * @endcode
 */

mdm_status_t mdm_is_bluetooth_supported(void);

/**
 * @par Description: API to start discover bluetooth device
 * This API can be used to scan the near devices that can be communicate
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
 * @return mdm_result_t MDM_RESULT_SUCCESS on success, MDM_RESULT_FAIL on error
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
  int main()
  {
	 mdm_result_t ret = mdm_start_bluetooth_discovery();
	 if (ret == MDM_ENABLED){
	 	// success
	 }
	 else{
	 	// fail to start bluetooth discovery
	 }
 }
 * @endcode
 */
mdm_result_t mdm_start_bluetooth_discovery(void);

/**
 * @par Description: API to cancel discover bluetooth device
 * This API can be used to stop discovery bt devices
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
 * @return mdm_result_t MDM_RESULT_SUCCESS on success, MDM_RESULT_FAIL on error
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
  int main()
  {
	 mdm_result_t ret = mdm_cancel_bluetooth_discovery();
	 if (ret == MDM_ENABLED){
	 	// success
	 }
	 else{
	 	// fail to cancel bluetooth discovery
	 }
 }
 * @endcode
 */

mdm_result_t mdm_cancel_bluetooth_discovery(void);

/**
 * @par Description: API to get bonded device list
 * This API can be used to get all bonded device list.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * On success, mdm_data_t shall be returned.
 * It should be freed by caller when reaches the end of its life.
 *
 * @param[in] GList type, list has mdm_bt_bonded_device_info_t structure .
 * char *device_name; device name
 * int major_class;   bt major class ( type of bluetooth : computer, audio etc)
 * @param[out]
 *
 * @return GList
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
	int i;
	mdm_data_t * lp_data = NULL;
	GList * lp_list = NULL;
	lp_data = mdm_get_bluetooth_bonded_device_list();
	lp_list = (GList *)lp_data->data;

	if(lp_list ) {
		lp_list = g_list_first((GList *)lp_list);
	}

	while(lp_list){
		if(lp_list->data) {
			mdm_bt_bonded_device_info_t	*lp_bt_info = lp_list->data;
			printf("bt name [%s]", bt_info->device_name);
			printf("major class [%d]", bt_info->major_class);
		}
		lp_list = g_list_next(lp_list);
	}

	lp_data->mem_header.free_func(lp_data);
 * @endcode
 */
mdm_data_t * mdm_get_bluetooth_bonded_device_list(void);

/**
 * @par Description: API to get bluetooth status
 * This API can be used get bluetooth staus(enable or disable).
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] int type, MDM_ENABLED   : set to enable, MDM_DISABLED  : set to disable
 * @param[out]
 *
 * @return MDM_ERR_NONE on success, an error code on error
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
 int main()
  {

	 mdm_result_t ret = mdm_get_bluetooth_mode_status();
	 if (ret == MDM_ENABLED){
	 	// bluetooth enable
	 }
	 else{
	 	// bluetooth disable	 }
 }

 * @endcode
 */
mdm_status_t mdm_get_bluetooth_mode_status(void);


/**
 * @par Description: API to get allow bluetooth only MDM setting
 * This API can be used to get allow bluetooth only MDM setting.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] mdm_status_t , MDM_ALLOWED on allow bt , MDM_RESTRICTED on not allow bt
 * @param[out]
 *
 * @return MDM_ENABLED : set to enable, MDM_DISABLED  : set to disable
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
 int main()
  {

	 mdm_result_t ret = mdm_set_allow_bluetooth_mode(MDM_ENABLED);
	 if (ret == MDM_ENABLED){
	 	// bt enable set by mdm
	 }
	 else{
	 	// bt disable set by mdm
	 }
 }

 * @endcode
 */


mdm_result_t mdm_set_allow_bluetooth_mode(mdm_bt_allow_t value);

/**
 * @par Description: API to get bluetooth allowance status by MDM
 * This API can be used to get bluetooth allowance status by MDM.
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
 * @return mdm_bt_allow_t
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
 int main()
  {

	mdm_bt_allow_t ret = mdm_get_allow_bluetooth_mode();
	if (ret == MDM_BT_ALLOWED){
		// bluetooth enable
	 }
	else if {ret == MDM_BT_RESTRICTED) {
		// bluetooth disable	 }
	 else{
		// MDM_BT_HANDSFREE_ONLY
	 }
 }
 * @endcode
 */
mdm_bt_allow_t mdm_get_allow_bluetooth_mode(void);

/**
 * @par Description: API to get bluetooth local address
 * This API can be used to get bluetooth local address by MDM.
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
 * @return char *(BT local address. NULL if failed)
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
 int main()
  {

	mdm_data_t *lp_data = mdm_get_bluetooth_address();
	if (lp_data){
		// mdm_get_bluetooth_address success
		char *addr = (char *)lp_data->data;
		//you should free lp_data after use
		lp_data->mem_header.free_func(lp_data);
	} else {
		// mdm_get_bluetooth_address failed
	 }
 }
 * @endcode
 */
mdm_data_t *mdm_get_bluetooth_address(void);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __MDM_CLIENT_LIB_BLUETOOTH_H__ */
