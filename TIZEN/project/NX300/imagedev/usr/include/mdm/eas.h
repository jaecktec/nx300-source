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


#ifndef __MDM_CLIENT_LIB_EAS_H__
#define __MDM_CLIENT_LIB_EAS_H__

#include "mdm_client_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * EAS policy
 * @see
 */
typedef struct _account_info_t{
	int account_id;
	int sync_range;
	int sync_interval;
	int is_default;
	int use_SSL;
	int use_TLS;
	int accept_all_certificates;

	char *p_display_name;
	char *p_email_address;
	char *p_user_id;
	char *p_domain;
	char *p_sender_name;
	char *p_signature;
	char *p_server_url;
} account_info_t;

/** @addtogroup mdm_exchange_account
 *	Provides policies for exchange active sync control.
 *	@{
 */

/**
 * @par Description: Get the eas accounts information
 * API to get all eas account information as list.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @return	 Account object array filled with all account details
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

	mdm_data_t *lp_data = mdm_eas_get_all_accounts();

	if (lp_data) {
		GList *current = (GList *)lp_data->data;
		while (current && current->data) {
				account_info_t *lp_account_info = (account_info_t *)current->data;

				// Add code to check account info
			}
			current = g_list_next(current);
		}
		lp_data->mem_header.free_func(lp_data);
	} else {
		// Fail
	}
 * @endcode */
mdm_data_t *mdm_eas_get_all_accounts(void);

/**
 * @par Description: Get the account details of exchange account
 * API to get the account details.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id  Id of account whose details are to be queried
 *
 * @return	 Account object filled with all account details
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);
	if (n_acc_id > 0) {
		// Successed
		mdm_data_t *lp_data = mdm_eas_get_account_details(n_acc_id);
		if (lp_data) {
			account_info_t *lp_account_info = (account_info_t *)lp_data->data;

			if (lp_account_info != null) {
				// Account Details is not Null/Account exists!!!

				// Allocated memory free
				lp_data->mem_header.free_func(lp_account_info);

			} else {
				// Account Details is Null/Account does not exists!!!
			}

		} else {
			// Fail
		}
	} else {
		// failed
	}

 * @endcode */

mdm_data_t *mdm_eas_get_account_details(int n_acc_id);

/**
 * @par Description:
 * API to be called to notify the exchange(Exchange active sync) account changes(add/modify/update).
 *
 * @par Purpose: This API is to be called whenever any changes are made to any Exchange active sync account. This enables all other applications which depend on the Exchange active sync account to be informed if any changes are made to the account parameters.
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);
	if (n_acc_id > 0) {
		char *p_host = (char *)"admin";

		ret = mdm_eas_delete_account(n_acc_id);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// Deleting account is Success !!!
			// Admin need to call mdm_eas_send_accounts_changed_broadcast() API
			// to notify the exchange(EAS) account deletion.
			mdm_eas_send_accounts_changed_broadcast();
		} else {
			// Deleting account is Failure !!!
		}
	} else {
		// failed
	}
 * @endcode */

int mdm_eas_send_accounts_changed_broadcast(void);

/**
 * @par Description: Get the id of exchange account
 * API to get the account id of an account with the given account details.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		p_domain Domain string
 * @param[in]		p_user User string
 * @param[in]		p_host Server Url string
 *
 * @return	 id of the already maked account(int n_acc_id >= 0), an error code on error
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);
	if (n_acc_id < 0) {
		// failed
	} else {
		// Successed
	}
 * @endcode */
int mdm_eas_get_account_id(char *p_user_id, char *p_domain, char *p_server_url);

/**
 * @par Description: set the hostname of exchange account
 * API to change the hostname of exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_host Hostname string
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_host = (char *)"hostname";

		ret = mdm_eas_set_host(n_acc_id, p_host);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode */
mdm_result_t mdm_eas_set_host(int n_acc_id, char *p_host);

/**
 * @par Description: set the username of exchange account
 * API to change the username of exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_user Username string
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_user = (char *)"user name";

		ret = mdm_eas_set_user(n_acc_id, p_user);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_user(int n_acc_id, char *p_user);

/**
 * @par Description: set the email of exchange account
 * API to change the email of exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_user email string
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_email = (char *)"samsung@gmail.com";

		ret = mdm_eas_set_email(n_acc_id, p_email);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_email(int n_acc_id, char *p_email);

/**
 * @par Description: set the SSL setting of the exchange account
 * API to enable or disable the SSL setting of the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		ssl true to enable, false to disable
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		int ssl = TRUE;

		ret = mdm_eas_set_ssl(n_acc_id, ssl);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_ssl(int n_acc_id, int ssl);

/**
 * @par Description: set the domain name of the exchange account
 * API to change the domain name of the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_domain domain name string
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_domain = (char *)"domain";

		ret = mdm_eas_set_domain(n_acc_id, p_domain);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_domain(int n_acc_id, char *p_domain);

/**
 * @par Description: set the password of the exchange account
 * API to change the password of the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_password password name string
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_password = (char *)"password";

		ret = mdm_eas_set_password(n_acc_id, p_password);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_password(int n_acc_id, char *p_password);

/**
 * @par Description: set the number of previous days to sync of the exchange account
 * API to change the number of previous days to sync of the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		n_past_to_day_sync 1 day (int value 0), 3 days(int value 1), 1 week (int value 2), 2 weeks (int value 3), 1 month (int value 4)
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		int n_past_to_day_sync = 0;

		ret = mdm_eas_set_past_days_to_sync(n_acc_id, n_past_to_day_sync);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_past_days_to_sync(int n_acc_id, int n_past_to_day_sync);

/**
 * @par Description: set the sender name of the exchange account
 * API to change the sender name of the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_sender_name sender name string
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

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_sender_name = (char *)"sender name";

		ret = mdm_eas_set_sender_name(n_acc_id, p_sender_name);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_sender_name(int n_acc_id, char *p_sender_name);

/**
 * @par Description: create a new exchange account
 * API to add a new exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		 p_displayName String to be used for display purposes for the exchange account
 * @param[in]		 p_emailAddress Email Address of the exchange account
 * @param[in]		 p_easUser User name of the exchange account
 * @param[in]		 p_easDomain Domain name of the exchange account
 * @param[in]		 p_senderName String to be used for the sender name e.g. 'SenderName<myemail@myserver.com>' here 'SenderName' is the sender name
 * @param[in]		 p_protocolVersion e.g "2.5"
 * @param[in]		 p_signature String to be used as the signature of the sender
 * @param[in]		 p_serverAddress Address of the exchange server e.g "mail.xyz.com"
 * @param[in]		 p_serverPassword Password of the exchange account
 * @param[in]		 p_serverPathPrefix Prefix to be added to server path, optional
 * @param[in]		 syncLookback number of previous days to sync - 1 day (int value 0), 3 days(int value 1), 1 week (int value 2), 2 weeks (int value 3), 1 month (int value 4)
 * @param[in]		 syncInterval frequency of sync - push(int value '0') it is only for exchange where push is supported, 5min(int value '1'), 15min(int value '2'), 1hour(int value '3'), 4hour(int value '4'), 12hour(int value '5'), manual(int value '6'),
 * @param[in]		 isDefault true to make this account default
 * @param[in]		 emailNotificationVibrateAlways true to always vibrate on email notification
 * @param[in]		 emailNotificationVibrateWhenSilent true to vibrate only when silent on email notification
 * @param[in]		 useSSL true to use SSL
 * @param[in]		 useTLS true to use TLS
 * @param[in]		 acceptAllCertificates true to accept all certificates sent by server
 *
 * @return	 account id of the newly created account(int value >= 0), an error code on error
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

 int id = -1;
 int syncLookback = 0;
 int syncInterval = 0;
 int isDefault = 0;
 int useSSL = 0;
 int useTLS = 0;
 int acceptAllCertificate s= 0;

 id = mdm_eas_add_new_account((char *)"test@gmail.com",
                             (char *)"test",
                             (char *)"domain",
                             (char *)"m.google.com",
                             (char *)"password",
                             useSSL,
                             acceptAllCertificate);
 * @endcode
 */
int mdm_eas_add_new_account( char *p_emailAddress,
			     char *p_easUserId,
			     char *p_easDomain,
			     char *p_server_url,
			     char *p_easUserPassword,
			     int useSSL,
			     int acceptAllCertificates);

/**
 * @par Description: set the account name of the exchange account
 * API to change the account name of the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_acc_name account name string
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see mdm_eas_add_new_account
 * @remarks None.
 *
 * @par Sample code:
 * @code
	mdm_result_t ret = MDM_RESULT_SUCCESS;

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_acc_name = (char *)"account name";

		ret = mdm_eas_set_account_name(n_acc_id, p_acc_name);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_account_name(int n_acc_id, char *p_acc_name);

/**
 * @par Description: set the number of previous days to sync of the exchange account
 * API to change the number of previous days to sync of the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		syncInterval push(int value '0') it is only for exchange where push is supported,
 *                  5min(int value '1'), 15min(int value '2'), 1hour(int value '3'),
 *                  4hour(int value '4'), 12hour(int value '5'), manual(int value '6'),
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see mdm_eas_add_new_account
 * @remarks None.
 *
 * @par Sample code:
 * @code
	mdm_result_t ret = MDM_RESULT_SUCCESS;

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		int n_sync_interval = 0;

		ret = mdm_eas_set_sync_interval(n_acc_id, n_sync_interval);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */

mdm_result_t mdm_eas_set_sync_interval(int n_acc_id, int n_sync_interval);

/**
 * @par Description: set the Protocol Version of the exchange account
 * API to change the Protocol Version of the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_protocol_version protocol Version string
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see mdm_eas_add_new_account
 * @remarks None.
 *
 * @par Sample code:
 * @code
	mdm_result_t ret = MDM_RESULT_SUCCESS;

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_protocol_version = (char *)"protocol version";

		ret = mdm_eas_set_protocol_version(n_acc_id, p_protocol_version);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_protocol_version(int n_acc_id, char *p_protocol_version);

/**
 * @par Description: set the Protocol Version of the exchange account
 * API to change the signature of user in the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_signature signature string
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see mdm_eas_add_new_account
 * @remarks None.
 *
 * @par Sample code:
 * @code
	mdm_result_t ret = MDM_RESULT_SUCCESS;

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_signature = (char *)"signature";

		ret = mdm_eas_set_signature(n_acc_id, p_signature);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_signature(int n_acc_id, char *p_signature);

/**
 * @par Description: set the acceptAllCertificates setting of the exchange account
 * API to enable or disable the acceptAllCertificates setting of the exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		n_all_certi true to enable, false to disable
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see mdm_eas_add_new_account
 * @remarks None.
 *
 * @par Sample code:
 * @code
	mdm_result_t ret = MDM_RESULT_SUCCESS;

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		int n_all_certi = TRUE;

		ret = mdm_eas_set_accept_all_certificates(n_acc_id, n_all_certi);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_accept_all_certificates(int n_acc_id, int n_all_certi);

/**
 * @par Description: set the acceptAllCertificates setting of the exchange account
 * API sets the certifivate for the account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be changed
 * @param[in]		p_certificate_data true to enable, false to disable
 * @param[in]		p_certificate_password true to enable, false to disable
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see mdm_eas_add_new_account
 * @remarks None.
 *
 * @par Sample code:
 * @code
	mdm_result_t ret = MDM_RESULT_SUCCESS;

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		char *p_certificate_data = "certificate bynary";
		char *p_certificate_password = "password";

		ret = mdm_eas_set_certificate(n_acc_id, p_certificate_data, p_certificate_password);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 * @endcode
 */
mdm_result_t mdm_eas_set_certificate(int n_acc_id, char *p_certData, char *p_certPassword);

/**
 * @par Description: delete an exchange account
 * API to delete an exchange account
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in]		n_acc_id Id of account to be deleted
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see mdm_eas_add_new_account
 * @remarks None.
 *
 * @par Sample code:
 * @code
	mdm_result_t ret = MDM_RESULT_SUCCESS;

	char *p_user_name = (char *)"test_user";
	char *p_domain = (char *)"domain";
	char *p_host = (char *)"m.google.com";

	int n_acc_id = mdm_eas_get_account_id(p_user_name, p_domain, p_host);

	if (n_acc_id > 0) {

		ret = mdm_eas_delete_account(n_acc_id);
		if (ret == MDM_RESULT_SUCCESS)
		{
			// setting success
		}
		else
		{
			// setting fail
		}
	}
 mdm_result_t ret = MDM_RESULT_SUCCESS;
 int n_acc_id = mdm_eas_add_new_account(....);

 ret = mdm_eas_delete_account(n_acc_id);
 * @endcode
 */
mdm_result_t mdm_eas_delete_account(int n_acc_id);

/**
 * @par Description:
 * API to set exchange account setting to always vibrate on email notification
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
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see mdm_eas_add_new_account
 * @remarks None.
 *
 * @par Sample code:
 * @code

 mdm_result_t ret = MDM_RESULT_SUCCESS;
 int n_acc_id = mdm_eas_add_new_account(....);

 ret = mdm_eas_set_always_vibrate_on_email_notification(n_acc_id, MDM_ALLOWED);
 * @endcode
 */
mdm_result_t mdm_eas_set_always_vibrate_on_email_notification(int n_acc_id, mdm_status_t value);

/**
 * @par Description:
 * API to set exchange account setting to vibrate when silent only on email notification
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
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors:
 *
 * @pre None.
 * @post
 * @see mdm_eas_add_new_account
 * @remarks None.
 *
 * @par Sample code:
 * @code

 mdm_result_t ret = MDM_RESULT_SUCCESS;
 int n_acc_id = mdm_eas_add_new_account(....);

 ret = mdm_eas_set_silent_vibrate_on_email_notification(n_acc_id, MDM_ALLOWED);
 * @endcode
 */
mdm_result_t mdm_eas_set_silent_vibrate_on_email_notification(int n_acc_id, mdm_status_t value);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif


#endif	/* __MDM_CLIENT_LIB_EAS_H__ */
