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


#ifndef __MDM_CLIENT_LIB_PASSWORD_H__
#define __MDM_CLIENT_LIB_PASSWORD_H__

#include "mdm_client_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * PASSWORD QUALITY
 * @see
 */
typedef enum {
	MDM_PASSWORD_QUALITY_UNSPECIFIED,	/* No requirements for password. */
	MDM_PASSWORD_QUALITY_SOMETHING,		/* Some kind password is required, but doesn't care what it is */
	MDM_PASSWORD_QUALITY_NUMERIC,		/* Containing at least numeric characters */
	MDM_PASSWORD_QUALITY_ALPHABETIC,	/* Containing at least alphabetic (or other symbol) characters */
	MDM_PASSWORD_QUALITY_ALPHANUMERIC,	/* Containing at least numeric and alphabetic characters */
} mdm_password_quality_t;

/**
 * Password change status
 * @see
 */
typedef enum {
	MDM_PASSWORD_CHANGED,			/* Password successfully set or changed */
	MDM_PASSWORD_FAILED,			/* Device unlock failed */
	MDM_PASSWORD_SUCCEEDED,			/* Device unlock succeeded */
	MDM_PASSWORD_EXPIRED,			/* Password expired */

	MDM_RECOVERY_PASSWORD_FAILED,		/* Device unlock failed by Password recovery */
	MDM_RECOVERY_PASSWORD_SUCCEEDED,	/* Device unlock succeeded by Password recovery */

	MDM_PASSWORD_QUALITY_CHANGED,       /* Password quality successfully changed */
	MDM_PASSWORD_MIN_LENGTH_CHANGED,    /* Password min_length successfully changed */
	MDM_PASSWORD_COMPLEX_CHAR_CHANGED,  /* Password complex_char successfully changed */
	MDM_PASSWORD_PATTERN_CHANGED,       /* Password pattern successfully changed */

	MDM_PASSWORD_STATUS_MAX
} mdm_password_status_t;

/**
 * Password policy
 * @see
 */
struct _password_policy {
	int quality;		/* pwd quailty passwd length , refer to mdm_password_quality_t */
	int min_length;		/* minimum passwd length */
	int max_num_wipe;	/* maximum fail for wipe */
	int expire;		/* expire time */
	int min_complex;	/* minimum complex */
	int history_cnt;	/* history count */
	int recoverable;	/* password recovery enabled */
	char * pattern;		/* Required password pattern with regular expression */
};
typedef struct _password_policy mdm_password_policy_t;

/** @addtogroup mdm_password
 *	Provides policies for password control.
 *	@{
 */

/**
 * @par Description:
 * API to set password quality
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * mdm_enforce_password_change API is required to enforce password policy.
 *
 * @param[in] mdm_password_quality_t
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
 * @code:
	 mdm_result_t ret = 0;
	 ret = mdm_set_password_quality(MDM_PASSWORD_QUALITY_ALPHABETIC);
	 if (ret == MDM_RESULT_SUCCESS) {
		ret = mdm_enforce_password_change();
		if(ret == MDM_RESULT_SUCCESS) {
			// set password policy success
		}
	 } else {
	 	 // set password policy  fail
	 }
 * @endcode
 */
mdm_result_t mdm_set_password_quality (mdm_password_quality_t pwd_quality);

/**
 * @par Description:
 * API to set password minimum length
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * mdm_enforce_password_change API is required to enforce password policy.
 *
 * @param[in] int type , allowed minimum password length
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
 	 mdm_result_t ret = 0;
	 ret = mdm_set_password_minimum_length(4);
	 if (ret == MDM_RESULT_SUCCESS) {
	 	ret = mdm_enforce_password_change();
	 	if (ret == MDM_RESULT_SUCCESS) {
	 		// set password policy success
	 	}
	 } else {
		 // set password policy  fail
	 }
 * @endcode
 */
mdm_result_t mdm_set_password_minimum_length(int value);

/**
 * @par Description:
 * API to set minimum complex char in password
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * mdm_enforce_password_change API is required to enforce password policy.
 *
 * @param[in]  int type, Num of minimum complex char in password.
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
	 mdm_result_t ret = 0;
	 ret = mdm_set_min_password_complex_chars(1);
	 if (ret == MDM_RESULT_SUCCESS) {
	 	ret = mdm_enforce_password_change();
	 	if (ret == MDM_RESULT_SUCCESS) {
	 		// set password policy success
	 	}
	 } else {
		 // set password policy  fail
	 }
 * @endcode
 */
mdm_result_t mdm_set_min_password_complex_chars(int value);

/**
 * @par Description:
 * API to set maximum number of failed attempts before device is wiped.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * If user fails the last attempt, device will be wiped.
 *
 * @param[in] int type , maximum count for fail passwords.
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
 	 mdm_result_t ret = 0;
	 ret = mdm_set_maximum_failed_password_for_wipe(4);
	 if (ret == MDM_RESULT_SUCCESS) {
 		// set password policy success
	 } else {
		 // set password policy  fail
	 }
 *
 * @endcode
 */
mdm_result_t mdm_set_maximum_failed_password_for_wipe(int value);

/**
 * @par Description:
 * API to set the number of days password expires.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * When password is expired, password change is required.
 *
 * @param[in] int type, Num of days after which the password expires.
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
	 mdm_result_t ret = 0;
	 ret = mdm_set_password_expires(4);
	 if (ret == MDM_RESULT_SUCCESS) {
 		// set password policy success
	 } else {
		 // set password policy  fail
	 }
 * @endcode
 */
mdm_result_t mdm_set_password_expires(int value);

/**
 * @par Description:
 * API to set number of min password histroy to avoid previous password
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] int type, Num of previous passwords which cannot be used when settings a new psssowrd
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
	 mdm_result_t ret = 0;
	 ret = mdm_set_password_history(1);
	 if (ret == MDM_RESULT_SUCCESS) {
 		// set password policy success
	 } else {
		 // set password policy  fail
	 }
 * @endcode
 */
mdm_result_t mdm_set_password_history(int value);

/**
 * @par Description:
 * API to enable password recovery
 *
 * @par Purpose:
 * If user fails the last attempt, password recovery is enabled instead of device wiped.
 *
 * @par Typical use case:
 * Device is locked after mdm_set_maximum_failed_password_for_wipe() is called.
 * If user fails the last attempt, device will be wiped, however
 * if password recovery is enabled, device will ask recovery password.
 * recovery password is set by mdm_reset_password().
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] MDM_TRUE or MDM_FALSE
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
	 mdm_result_t ret = 0;
	 ret = mdm_set_password_recovery(MDM_TRUE);
	 if (ret == MDM_RESULT_SUCCESS) {
 		// set password policy success
	 } else {
		 // set password policy  fail
	 }
 * @endcode
 */
mdm_result_t mdm_set_password_recovery(mdm_status_t value);

/**
 * @par Description:
 * API to set the required password pattern.
 *
 * @par Purpose:
 * Force User to enter password based on a regular expression.
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] p_pattern if regular expression is [a-zA-Z]{4}[0-9]{4},
 *            we can force user to enter a 8 character password with first 4 alphabetic characters and
 *            next 4 numeric characters. Admin must take care when setting this pattern.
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
	 mdm_result_t ret = mdm_set_password_pattern("[a-zA-Z]{4}[0-9]{4}");
	 if (ret == MDM_RESULT_SUCCESS){

	 } else {

	 }
 * @endcode
 */
mdm_result_t mdm_set_password_pattern(char * p_pattern);

/**
 * @par Description:
 * API to reset password
 *
 * @par Purpose:
 * This takes effect immediately and password .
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
	 mdm_result_t ret = mdm_reset_password(NULL);
	 if (ret == MDM_RESULT_SUCCESS){
	 	// success to reset password
	 } else {
	 	// fail to reset password
	 }
 * @endcode
 */
mdm_result_t mdm_reset_password(char * p_password);

/**
 * @par Description:
 * API to enforce password changed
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
 	 mdm_result_t ret = 0;
	 ret = mdm_set_password_quality(MDM_PASSWORD_QUALITY_ALPHABETIC);
	 if (ret == MDM_RESULT_SUCCESS) {
	 	ret = mdm_enforce_password_change();
	 	if(ret == MDM_RESULT_SUCCESS) {
	 		// set password policy success
	 	}
	 } else {
		 // set password policy  fail
	 }
 * @endcode
 */
mdm_result_t mdm_enforce_password_change(void);

/**
 * @par Description:
 * API to set the number of minutes of inactivity before the security timeout occurs and a device user must type the password to unlock the device.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 * locks the device after a timeout period, securing the device with a password in cases when user is not attending the device.
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] int value(seconds), Specifies how soon the device can be unlocked again after use, without reprompting for the passcode.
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
	 mdm_result_t ret = 0;
	 ret = mdm_set_max_inactivity_time_device_lock(30);
	 if (ret == MDM_RESULT_SUCCESS) {

	 } else {

	 }
 * @endcode
 */
mdm_result_t mdm_set_max_inactivity_time_device_lock(int value);

/**
 * @par Description:
 * API to get password policy
 * The policy includes all password policy such as minimum length or expire time or password quality.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 * On success, mdm_data_t structure shall be returned.
 * It should be freed by caller when reaches the end of its life.
 *
 * @param[in]
 * @param[out]
 *
 * @return mdm_password_policy_t on success, NULL code on error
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
 	 mdm_data_t * lp_data = NULL;
 	 mdm_password_policy_t *pwd_info = NULL;
	 lp_data = mdm_get_password_policy();
	 if (lp_data != NULL) {
	 	 pwd_info = (mdm_password_policy_t *)lp_data->data;

	 	 lp_data->mem_header.free_func(lp_data);
	 } else {
		 // set password policy  fail
	 }
 * @endcode
 */
mdm_data_t * mdm_get_password_policy(void);

/**
 * @par Description:
 * API to notify password status to MDM
 *
 * @par Purpose:
 * MDM should know password status to notify it to Clients.
 *
 * @par Typical use case:
 * User has to set or change password by enforce password change policy.
 * Its result should be notified by Settings.
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] status: mdm_password_status_t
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
 * ret = mdm_set_password_status(MDM_PASSWORD_CHANGED, p_user_data);
 *
 * @endcode
 */
mdm_result_t mdm_set_password_status(mdm_password_status_t status);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __MDM_CLIENT_LIB_PASSWORD_H__ */

