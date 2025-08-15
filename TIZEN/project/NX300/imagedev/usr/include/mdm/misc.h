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


#ifndef __MDM_CLIENT_LIB_MISC_H__
#define __MDM_CLIENT_LIB_MISC_H__

#include "mdm_client_type.h"


/**
 * SIM card status
 * @see
 */
typedef enum {
	MDM_SIM_STATUS_CARD_ERROR		= 0x00,	/* Bad card / On the fly SIM gone bad */
	MDM_SIM_STATUS_CARD_NOT_PRESENT		= 0x01,	/* Card not present */
	MDM_SIM_STATUS_SIM_INITIALIZING		= 0x02,	/* Sim is Initializing state */
	MDM_SIM_STATUS_SIM_INIT_COMPLETED	= 0x03,	/* Sim Initialization ok */
	MDM_SIM_STATUS_SIM_PIN_REQUIRED		= 0x04,	/* PIN  required state */
	MDM_SIM_STATUS_SIM_PUK_REQUIRED		= 0x05,	/* PUK required state */
	MDM_SIM_STATUS_CARD_BLOCKED		= 0x06, /* PIN/PUK blocked(permanently blocked- All the attempts for PIN/PUK failed) */
	MDM_SIM_STATUS_SIM_NCK_REQUIRED		= 0x07, /* Network Control Key required state */
	MDM_SIM_STATUS_SIM_NSCK_REQUIRED	= 0x08, /* Network Subset Control Key required state */
	MDM_SIM_STATUS_SIM_SPCK_REQUIRED	= 0x09, /* Service Provider Control Key required state */
	MDM_SIM_STATUS_SIM_CCK_REQUIRED		= 0x0a, /* Corporate Control Key required state */
	MDM_SIM_STATUS_CARD_REMOVED		= 0x0b,	/* Card removed */
	MDM_SIM_STATUS_SIM_LOCK_REQUIRED	= 0x0c 	/* PH-SIM (phone-sim) locked state */
} mdm_sim_status_t;

/**
 * SIM card type
 * @see
 */
typedef enum {
	MDM_PHONE_TYPE_UNKNOWN	= 0,
	MDM_PHONE_TYPE_GSM,
	MDM_PHONE_TYPE_USIM,
} mdm_phone_type_t;

/**
 * Network status
 * @see
 */
typedef enum {
	MDM_NETWORK_SERVICE_UNKNOWN,
	MDM_NETWORK_SERVICE_NO_SRV,			/* No Service available */
	MDM_NETWORK_SERVICE_EMERGENCY,		/* Network emergency */
	MDM_NETWORK_SERVICE_SEARCH,	/**< Network search 1900 */
	MDM_NETWORK_SERVICE_2G,			/**< Network 2G */
	MDM_NETWORK_SERVICE_2_5G,		/**< Network 2.5G */
	MDM_NETWORK_SERVICE_2_5G_EDGE,	/**< Network EDGE */
	MDM_NETWORK_SERVICE_3G,			/**< Network UMTS */
	MDM_NETWORK_SERVICE_HSDPA,	/**< Network HSDPA */
} mdm_network_service_type_t;


#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup mdm_misc
 *	Provides policies for miscellaneous control.
 *	@{
 */

/**
 * @par Description:
 * API to get the unique device ID, for example, the IMEI for GSM and the MEID or ESN for CDMA phones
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
 * @return Device ID on success, NULL on error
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
	char * lp_id = NULL;
	lp_id = mdm_get_device_id();
	if (lp_id != NULL) {

	}
 *
 * @endcode
 */
char * mdm_get_device_id(void);

/**
 * @par Description:
 * API to get ICC ID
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
 * @return ICC ID on success, NULL on error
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
	 char * lp_icc = NULL;
	 lp_icc = mdm_get_sim_serial_number();
	 if (lp_icc != NULL) {

	 }
 *
 * @endcode
 */
char * mdm_get_sim_serial_number(void);

/**
 * @par Description:
 * Returns the numeric name (MCC+MNC) of current registered operator.
 * Availability: Only when user is registered to a network. Result may be unreliable on CDMA networks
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
 * @return Operator on success, NULL on error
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
	 char *lp_operator = NULL;
	 lp_operator = mdm_get_network_operator();
	 if (lp_operator != NULL) {

	 }
 *
 * @endcode
 */

char *mdm_get_network_operator(void);

/**
 * @par Description:
 * Returns the alphabetic name of current registered operator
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
 * @return Operator on success, NULL on error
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
	 char * lp_operator = NULL;
	 lp_operator = mdm_get_network_operator_name();
	 if (lp_operator != NULL) {

	 }
 *
 * @endcode
 */
char * mdm_get_network_operator_name(void);

/**
 * @par Description:
 * API to get the Service Provider Name (SPN) if SIM is available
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
 * @return SPN on success, NULL on error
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
	 char *lp_spn = NULL;
	 lp_spn = mdm_get_sim_operator_name();
	 if (lp_spn != NULL) {

	 }
 *
 * @endcode
 */
char * mdm_get_sim_operator_name(void);

/**
 * @par Description:
 * API to get phone number of the device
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
 * @return Phone Number on success, NULL on error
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
	 char * lp_phone_number = NULL;
	 lp_phone_number = mdm_get_subscriber_number();
	 if (lp_phone_number != NULL) {

	 }
 *
 * @endcode
 */
char * mdm_get_subscriber_number(void);

/**
 * @par Description:
 *  API to get a constant indicating the device phone type.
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
 * @return MDM_PHONE_TYPE_GSM or MDM_PHONE_TYPE_USIM on success, MDM_PHONE_TYPE_UNKNOWN on error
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
	 mdm_phone_type_t phone_type = MDM_PHONE_TYPE_UNKNOWN;
	 phone_type = mdm_get_phone_type();
	 if (phone_type != MDM_PHONE_TYPE_UNKNOWN) {

	 }
 *
 * @endcode
 */
mdm_phone_type_t mdm_get_phone_type(void);

/**
 * @par Description:
 *  API to get a constant indicating the radio technology(network type) currently in use on the device.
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
 * @return MDM_NETWORK_SERVICE_NO_SRV or other network types on success, MDM_NETWORK_SERVICE_UNKNOWN on error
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
	mdm_network_service_type_t network_type = MDM_NETWORK_SERVICE_UNKNOWN;
	network_type = mdm_get_network_type();
	if (network_type != MDM_NETWORK_SERVICE_UNKNOWN) {

	}
 *
 * @endcode
 */
mdm_network_service_type_t mdm_get_network_type(void);

/**
 * @par Description:
 * API to get the MCC(Mobile Country Code) + MNC(Mobile Network Code) of the provider of the SIM. 5 or 6 decimal digits.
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
 * @return MCC + MNC on success, NULL on error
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
	char * lp_operator = NULL;
	lp_operator = mdm_get_sim_operator();
	if (lp_operator != NULL) {

	}
 *
 * @endcode
 */
char * mdm_get_sim_operator(void);

/**
 * @par Description:
 * API to get the ISO country code equivalent for the SIM provider's country code.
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
 * @return Country code on success, NULL on error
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
	char * lp_country = NULL;
	lp_country = mdm_get_sim_country_iso();
	if (lp_operator != NULL) {

	}
 *
 * @endcode
 */
char * mdm_get_sim_country_iso(void);

/**
 * @par Description:
 *  API to get a constant indicating the state of the device SIM card.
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
 * @return MDM_SIM_STATUS_CARD_NOT_PRESENT or other sim status on success, MDM_SIM_STATUS_CARD_ERROR on error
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
	mdm_sim_status_t sim_status = MDM_SIM_STATUS_CARD_ERROR;
	sim_status = mdm_get_sim_state();
	if (sim_status != MDM_SIM_STATUS_CARD_ERROR) {

	}
 *
 * @endcode
 */
mdm_sim_status_t mdm_get_sim_state(void);

/**
 * @par Description:
 * API to allow or restrict camera
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables camera, user cannot enable.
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
	ret = mdm_set_allow_camera(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_camera(mdm_status_t value);

/**
 * @par Description:
 * API to get camera is allowed or restricted.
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
	status = mdm_get_allow_camera();
	if (status == MDM_RESTRICTED) {

	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_camera(void);

/**
 * @par Description:
 * API to allow or restrict microphone
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables microphone, user cannot enable.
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
	ret = mdm_set_allow_microphone(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_microphone(mdm_status_t value);

/**
 * @par Description:
 * API to get microphone is allowed or restricted.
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
	status = mdm_get_allow_microphone();
	if (status == MDM_RESTRICTED) {

	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_microphone(void);

/**
 * @par Description:
 * API to allow or restrict microphone
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables microphone, user cannot enable.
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
	ret = mdm_set_allow_location(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_location(mdm_status_t value);

/**
 * @par Description:
 * API to get location service is allowed or restricted.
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
	status = mdm_get_allow_location();
	if (status == MDM_RESTRICTED) {

	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_location(void);

/**
 * @par Description:
 * API to allow or restrict SD card
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables SD card mount, user cannot enable.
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
	ret = mdm_set_allow_sd_card(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_sd_card(mdm_status_t value);

/**
 * @par Description:
 * API to get SD card is allowed or restricted.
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
	status = mdm_get_allow_sd_card();
	if (status == MDM_RESTRICTED) {

	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_sd_card(void);

/**
 * @par Description:
 * API to allow or restrict text messaging
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables sending text message, user cannot enable.
 *                  MDM_ALLOWED: user can send text message.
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
	ret = mdm_set_allow_text_messaging(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_text_messaging(mdm_status_t state);

/**
 * @par Description:
 * API to get status of text messaging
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
 * @return  MDM_RESTRICTED: Disables sending text message,
 *          MDM_ALLOWED: user can send text message.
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
	mdm_status_t ret;
	ret = mdm_get_allow_text_messaging();
	if (ret == MDM_ALLOWED) {
		// user can send text message.
	}
	else if (ret == MDM_RESTRICTED) {
		// Disabled sending text message
	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_text_messaging(void);

/**
 * @par Description:
 * API to allow pop or imap email
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables sending pop/imap email.
 *                  MDM_ALLOWED: user can send pop/imap email.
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
	ret = mdm_set_allow_popimap_email(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_popimap_email(mdm_status_t state);

/**
 * @par Description:
 * API to get status of pop/imap email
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
 * @return  MDM_RESTRICTED: Disables sending pop/imap email,
 *          MDM_ALLOWED: user can send pop/imap email.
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
	mdm_status_t ret;
	ret = mdm_get_allow_popimap_email();
	if (ret == MDM_ALLOWED) {
		// user can send pop/imap email.
	}
	else if (ret == MDM_RESTRICTED) {
		// Disabled sending pop/imap email
	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_popimap_email(void);

/**
 * @par Description:
 * API to allow browser
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] value MDM_RESTRICTED: Disables browser
 *                  MDM_ALLOWED: user can launch browser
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
	ret = mdm_set_allow_browser(MDM_RESTRICTED);
	if (ret == MDM_RESULT_SUCCESS) {

	}
 *
 * @endcode
 */
mdm_result_t mdm_set_allow_browser(mdm_status_t state);

/**
 * @par Description:
 * API to get status of browser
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
 * @return  MDM_RESTRICTED: Disables browser,
 *          MDM_ALLOWED: user can launch browser.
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
	mdm_status_t ret;
	ret = mdm_get_allow_browser();
	if (ret == MDM_ALLOWED) {
		// user can launch browser.
	}
	else if (ret == MDM_RESTRICTED) {
		// Disabled browser.
	}
 *
 * @endcode
 */
mdm_status_t mdm_get_allow_browser(void);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __MDM_CLIENT_LIB_MISC_H__ */

