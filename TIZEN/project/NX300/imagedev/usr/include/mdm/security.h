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


#ifndef __MDM_CLIENT_LIB_SECURITY_H__
#define __MDM_CLIENT_LIB_SECURITY_H__

#include "mdm_client_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Device wipe type
 * @see
 */
typedef enum {
	MDM_WIPE_INTERNAL_MEMORY	= 0,
	MDM_WIPE_EXTERNAL_MEMORY,
	MDM_WIPE_INTERNAL_EXTERNAL_MEMORY
} mdm_wipe_t;

/**
 * Certificate type
 * @see
 */
typedef enum {
	MDM_CA_CERTIFICATE	= 0,
	MDM_USER_CERTIFICATE
} mdm_certificate_t;

/** @addtogroup mdm_security
 *	Provides policies for security control.
 *	@{
 */

/**
 * @par Description: API to lock device screen
 * This API can be used to lock immediately device screen as if the lock screen timeout has expired
 * at the point of this call.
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
	 mdm_result_t ret = mdm_lock_now();
	 if (ret == MDM_RESULT_SUCCESS){
	 	// success to lock device screen
	 }
	 else{
	 	// fail to lock device screen
	 }
 }
 * @endcode
 * @endcode
 */
mdm_result_t mdm_lock_now(void);

/**
 * @par Description: API to erase the device's external or internal storage
 * This API can be used to erase the device's external or internal storage.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] mdm_wipe_t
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
	 mdm_result_t ret = mdm_wipe_data(MDM_WIPE_INTERNAL_MEMORY);
	 if (ret == MDM_RESULT_SUCCESS){
	 	// success to wipe device storage
	 }
	 else{
	 	// fail to wipe device storage
	 }
 }
 * @endcode
 */
mdm_result_t mdm_wipe_data(mdm_wipe_t type);

/**
 * @par Description: API to reboot device
 * This API can be used to reboot the device.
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
	 mdm_result_t ret = mdm_reboot();
	 if (ret == MDM_RESULT_SUCCESS){
	 	// success to reboot
	 }
	 else{
	 	// fail to reboot
	 }
 }
 * @endcode
 */
mdm_result_t mdm_reboot(void);

/**
 * @par Description:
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
 * mdm_result_t ret = MDM_RESULT_SUCCESS;
 * ret = mdm_get_service();
 * if (ret == MDM_RESULT_SUCCESS) {
 * 	ret = mdm_install_certificate(MDM_CA_CERTIFICATE, "/tmp/mdm_cert.crt", "mdm_security_cert");
 * }
 * ret = mdm_release_service(); *
 *
 * @endcode
 */
mdm_result_t mdm_install_certificate(mdm_certificate_t type, const char * file_path, const char * location);

/**
 * @par Description: API to encrypts the device storage
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_TRUE: Encryption is required.
 *                  MDM_FALSE: Decryption is required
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
 * mdm_result_t ret = MDM_RESULT_SUCCESS;
 * ret = mdm_get_service();
 * if (ret == MDM_RESULT_SUCCESS) {
 * 	ret = mdm_set_internal_storage_encryption();
 * }
 * ret = mdm_release_service(); *
 *
 * @endcode
 */
mdm_result_t mdm_set_internal_storage_encryption(mdm_status_t value);

/**
 * @par Description: This API returns status of the internal storage encryption
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESULT_SUCCESS: Encrypted or encrypting.
 *                  MDM_RESULT_FAIL: False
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
 * mdm_result_t ret = MDM_RESULT_SUCCESS;
 * ret = mdm_get_service();
 * if (ret == MDM_RESULT_SUCCESS) {
 * 	ret = mdm_set_internal_storage_encryption();
 * }
 * ret = mdm_release_service(); *
 *
 * @endcode
 */
mdm_result_t mdm_get_internal_storage_encryption_status(void);

/**
 * @par Description: API to encrypts the device storage
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_TRUE: Encryption is required.
 *                  MDM_FALSE: Decryption is required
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
 * mdm_result_t ret = MDM_RESULT_SUCCESS;
 * ret = mdm_get_service();
 * if (ret == MDM_RESULT_SUCCESS) {
 * 	ret = mdm_set_external_storage_encryption();
 * }
 * ret = mdm_release_service(); *
 *
 * @endcode
 */
mdm_result_t mdm_set_external_storage_encryption(mdm_status_t value);

/**
 * @par Description: API to encrypts the device storage
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_TRUE: Encryption is required.
 *                  MDM_FALSE: Decryption is required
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
 * mdm_result_t ret = MDM_RESULT_SUCCESS;
 * ret = mdm_get_service();
 * if (ret == MDM_RESULT_SUCCESS) {
 * 	ret = mdm_set_external_storage_encryption();
 * }
 * ret = mdm_release_service(); *
 *
 * @endcode
 */
mdm_result_t mdm_get_external_storage_encryption_status(void);

/**
 * @par Description:
 * API to allow or restrict internet sharing
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables internet sharing, user cannot enable.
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
	ret = mdm_set_allow_internet_sharing(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_internet_sharing(mdm_status_t value);

/**
 * @par Description:
 * API to get internet sharing is allowed or restricted.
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
	status = mdm_get_allow_internet_sharing();
	if (status == MDM_RESTRICTED) {

	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_internet_sharing(void);

/**
 * @par Description:
 * API to allow or restrict desktop sync
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables desktop sync, user cannot enable.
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
	ret = mdm_set_allow_desktop_sync(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_desktop_sync(mdm_status_t value);

/**
 * @par Description:
 * API to get desktop sync is allowed or restricted.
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
	status = mdm_get_allow_desktop_sync();
	if (status == MDM_RESTRICTED) {

	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_desktop_sync(void);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __MDM_CLIENT_LIB_SECURITY_H__ */
