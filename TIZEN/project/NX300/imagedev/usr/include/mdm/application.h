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


#ifndef __MDM_CLIENT_LIB_APPLICATION_H__
#define __MDM_CLIENT_LIB_APPLICATION_H__

#include "mdm_client_type.h"

typedef enum _mdm_app_status {
	MDM_APP_ENABLE		= 1,
	MDM_APP_DISABLE		= 0,
	MDM_APP_KEEP_DATA_TRUE		= 1,
	MDM_APP_KEEP_DATA_FALSE	= 0,
} mdm_app_status_t;


/**
 * Application Information
 * @see
 */
struct  _app_info_t{
	char *pkg_name;				/* application name */
	char *desc_path;			/* descriptor path(for java application) */
	char *pkg_path;				/* application package file path */
	int app_disabled;			/* app disable state. MDM_TRUE is disable, MDM_FALSE is enable */
	int app_installation_disabled;		/* app installation disable state. MDM_TRUE is disable, MDM_FALSE is enable */
	int app_uninstallation_disabled;	/* app uninstallation disable state. MDM_TRUE is disable, MDM_FALSE is enable */
	int is_enterprise_app;			/* MDM_TRUE is enterprise app, MDM_FALSE is not. */
	int is_install_source_MDM;		/* means that application is installed by MDM, MDM_FALSE is not. */
	int client_id;
};
typedef struct _app_info_t app_info_t;

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup mdm_application
 *	Provides policies for application control.
 *	@{
 */

/**
 * @par Description: API to install an enterprise application.
 * Admin can silently install any enterprise application without any user interaction.
 * The location where the application is to be installed (sdcard/device memory) can be specified.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] desc_path : descriptor path. can be NULL if not necessary
 * @param[in] app_name : application name(ex. com.samsung.ebook
 * @param[in] app_path : application package file path
 * @param[out]
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors: MDM_ERR_UNKNOWN on fail.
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
	mdm_result_t ret = 0;
	ret = mdm_install_managed_application(NULL, "com.samsung.ebook", "/opt/apps/com.samsung.ebook/");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// installation success
	}
	else
	{
		// installation fail
	}
}
 * @endcode
 */
mdm_result_t mdm_install_managed_application(const char *desc_path, const char *app_name, const char *pkg_path);

/**
 * @par Description: API to update an application.
 * Admin can silently update any enterprise application without any user interaction.
 * The existing data of the application will not be removed.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] pkg_path : application package file path
 * @param[out]
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors: MDM_ERR_UNKNOWN on fail.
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
	mdm_result_t ret = 0;
	ret = mdm_update_application("/opt/apps/application.deb");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// update success
	}
	else
	{
		// update fail
	}
}
 * @endcode
 */
mdm_result_t mdm_update_application(const char *pkg_path);

/**
 * @par Description: API to disable a package without uninstallation.
 * Admin can silently disable any application without any user interaction.
 * Can be used to disable malware, unauthorized applications or system applications not required by enterprises.
 * The disabled applications cannot be used by the user of the device.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] const char *app_name : application name to be disabled
 * @param[out]
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors: MDM_ERR_UNKNOWN on fail.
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
	mdm_result_t ret = 0;
	ret = mdm_disable_application("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// disable success
	}
	else
	{
		// disable fail
	}
}
 * @endcode
 */
mdm_result_t mdm_disable_application(const char *app_name);

/**
 * @par Description: API to enable a package without uninstallation.
 * Admin can silently disable any application without any user interaction.
 * Can be used to enable malware, unauthorized applications or system applications not required by enterprises.
 * The enable applications can be used by the user of the device.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] const char *app_name : application name to be enabled
 * @param[out]
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors: MDM_ERR_UNKNOWN on fail.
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
	mdm_result_t ret = 0;
	ret = mdm_enable_application("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// enable success
	}
	else
	{
		// enable fail
	}
}
 * @endcode
 */
mdm_result_t mdm_enable_application(const char *app_name);

/**
 * @par Description: API to remove a list of enterprise application.
 * Admin can perform bulk silent removal of a collection of enterprise applications from the device,
 * the application cache and data is also removed.
 * The uninstallation of applications will take place in the background with no user interaction.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : name of an application to be removed, keep_data : Admin can specify whether the data and cache of the application need to be removed or retained.(MDM_APP_KEEP_DATA_TRUE/MDM_APP_KEEP_DATA_FALSE)
 * @param[out]
 *
 * @return MDM_RESULT_SUCCESS on success, an error code on error
 *
 * @par Errors: MDM_ERR_UNKNOWN on fail.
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
	mdm_result_t ret = 0;
	ret = mdm_remove_managed_application("com.samsung.ebook", MDM_APP_KEEP_DATA_TRUE);
	if (ret == MDM_RESULT_SUCCESS)
	{
		// uninstallation success
	}
	else
	{
		// uninstallation fail
	}
}
 * @endcode
 */
mdm_result_t mdm_remove_managed_application(const char *pkg_name, mdm_app_status_t keep_data);

/**
 * @par Description: API to get Managed Application information associated with a managed package.
 * Used by the Admin to get an application control status info of a particular application.
 * return type is app_info_t *.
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
 * @param[in] app_name : name of an applicaion to get an application control status info.
 * @param[out]
 *
 * @return app_info *.
 *
 * @par Errors: NULL will be returned in error case.
 *
 * @pre None.
 * @post
 * @see
 * @remarks None.
 *
 * @par Sample code:
 * @code
	mdm_data_t * lp_data = NULL;
	app_info_t *app_info = NULL;
	lp_data = mdm_get_managed_application_status("com.samsung.ebook");
	if (lp_data != NULL) {
		app_info = (app_info_t *)lp_data->data;
		// mdm_get_managed_application_status success
		lp_data->mem_header.free_func(lp_data);
	} else {
		// mdm_get_managed_application_status fail
	}
 * @endcode
 */
mdm_data_t *mdm_get_managed_application_status(const char *app_name);

/**
 * @par Description:
 * API to get status of application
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
 * @return  MDM_RESTRICTED: The application was disabled,
 *          MDM_ALLOWED: user can launch this application.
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
	ret = mdm_get_application_state(app_name);
	if (ret == MDM_ALLOWED) {
		// user can launch this application.
	}
	else if (ret == MDM_RESTRICTED) {
		// Disabled application.
	}
 *
 * @endcode
 */
mdm_status_t mdm_get_application_state(const char *app_name);

/**
 * @par Description: API to enable the Samsung apps application.
 * Admin can enable the Samsung apps to enable user to install applications from the Samsung apps.
 * Used when user leaves the enterprise.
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
 int main()
{
	mdm_result_t ret = 0;
	ret = mdm_set_samsungapps_activate();
	if (ret == MDM_RESULT_SUCCESS)
	{
		// activation success
	}
	else
	{
		// activation fail
	}
}
* @endcode
 */
mdm_result_t mdm_set_samsungapps_activate(void);

/**
 * @par Description: API to enable the Samsung apps application.
 * Admin can enable the Samsung apps to enable user to install applications from the Samsung apps.
 * Used when user leaves the enterprise.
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
 int main()
{
	mdm_result_t ret = 0;
	ret = mdm_set_samsungapps_deactivate();
	if (ret == MDM_RESULT_SUCCESS)
	{
		// activation success
	}
	else
	{
		// activation fail
	}
}
* @endcode
 */
mdm_result_t mdm_set_samsungapps_deactivate(void);

/**
 * @par Description: API to remove a list of enterprise application.
 * Admin can perform bulk silent removal of a collection of enterprise applications from the device,
 * the application cache and data is also removed.
 * The uninstallation of applications will take place in the background with no user interaction.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] pkg_list : it consists of application list to be removed.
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
 int main()
{
	int ret = 0;
	GList *pkg_list = NULL;
	//add application list into pkg_list
	ret = mdm_remove_managed_applications(pkg_list);
	if (ret == MDM_RESULT_SUCCESS)
	{
		// remove success
	}
	else
	{
		// remove fail
	}
}
* @endcode
 */
mdm_result_t mdm_remove_managed_applications(GList *pkg_list);

/**
 * @par Description: API to delete the management information associated with a managed package.
 * Whenever application control APIs are invoked management information like application control information is stored.
 * This API can be used to delete this data.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : application name.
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
 int main()
{
	mdm_result_t ret = 0;
	ret = mdm_remove_managed_app_info("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// remove app_info success
	}
	else
	{
		// remove app_info fail
	}
}
 * @endcode
 */
mdm_result_t mdm_remove_managed_app_info(const char *app_name);

/**
 * @par Description: API to disable the installation of a package.
 * Admin can silently disable the installation of an application without any user interaction.
 * Can be used to disable installation of malware or unauthorized applications forbidden by enterprises.
 * The blacklisted applications cannot be installed by the user of the device through AndroidMarket, side-loading, or any other way.
 * By default all applications are in the whitelist, this API can be used to create a blacklist.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : application package file path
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
int main()
{
	mdm_result_t ret = 0;
	ret = mdm_set_application_installation_disabled("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// disable success
	}
	else
	{
		// disable app_info fail
	}
}
 * @endcode
 */
mdm_result_t mdm_set_application_installation_disabled(const char *app_name);

/**
 * @par Description: API to enable the installation of a package which was previously disabled.
 * Admin can silently enable the installation any application which were previously
 * disabled using mdm_set_application_installation_disabled(const char *app_name).
 * Can be used to whitelist, previously blacklisted applications when user leaves the enterprise.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : application package file path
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
int main()
{
	mdm_result_t ret = 0;
	ret = mdm_set_application_installation_enabled("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// enable success
	}
	else
	{
		// enable app_info fail
	}
}
 * @endcode
 */
mdm_result_t mdm_set_application_installation_enabled(const char *app_name);

/**
 * @par Description: API to get status of application installation.
 * disabled using mdm_set_application_installation_disabled(const char *app_name).
 * Can be used to check blacklist. pkgmgr should check this api before every app installation.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : application package name
 * @param[out]
 *
 * @return mdm_status_t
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
	mdm_status_t ret = 0;
	ret = mdm_get_application_installation_disabled("com.samsung.ebook");
	if (ret == MDM_DISABLED)
	{
		// app installation is disabled
	}
	else
	{
		// app installation is enabled
	}
}
 * @endcode
 */
mdm_status_t mdm_get_application_installation_disabled(const char *app_name);

/**
 * @par Description: API to enable the installation of a package which was previously disabled.
 * Admin can silently enable the installation any application which were previously
 * disabled using mdm_set_application_installation_disabled(const char *app_name).
 * Can be used to whitelist, previously blacklisted applications when user leaves the enterprise.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : application package file path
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
int main()
{
	mdm_result_t ret = 0;
	ret = mdm_set_application_installation_enabled("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// enable success
	}
	else
	{
		// enable app_info fail
	}
}
 * @endcode
 */
mdm_result_t mdm_set_application_uninstallation_disabled(const char *app_name);

/**
 * @par Description: API to disable the uninstallation of a package.
 * By default all applications can be uninstalled by the user.
 * Admin can silently disable the uninstallation of an application without any user interaction.
 * Can be used to disable uninstallation of essential enterprise applications including the Admin application
 * itself which are required for proper functioning and management of the device in in the enterprises.
 * These applications cannot be uninstalled by the user of the device.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : application package file path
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
int main()
{
	mdm_result_t ret = 0;
	ret = mdm_set_application_uninstallation_enabled("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// enable success
	}
	else
	{
		// enable app_info fail
	}
}
 * @endcode
 */
mdm_result_t mdm_set_application_uninstallation_enabled(const char *app_name);

/**
 * @par Description: API to get status of application uninstallation.
 * disabled using mdm_set_application_uninstallation_disabled(const char *app_name).
 * Can be used to check uninstallation blacklist. pkgmgr should check this api before every app uninstallation.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : application package name
 * @param[out]
 *
 * @return mdm_status_t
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
	mdm_status_t ret = 0;
	ret = mdm_get_application_uninstallation_disabled("com.samsung.ebook");
	if (ret == MDM_DISABLED)
	{
		// app uninstallation is disabled
	}
	else
	{
		// app uninstallation is enabled
	}
}
 * @endcode
 */
mdm_status_t mdm_get_application_uninstallation_disabled(const char *app_name);

/**
 * @par Description: API to wipe the data of an application.
 * Admin can clear the data of an application to reset the the application to its initial state or free up memory.
 * The application will be wiped silently in the background with no user interaction.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] pkg_name : application name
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
int main()
{
	mdm_result_t ret = 0;
	ret = mdm_wipe_application_data("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// wipe success
	}
	else
	{
		// wipe fail
	}
}
 * @endcode
 */
mdm_result_t mdm_wipe_application_data(const char *pkg_name);
/**
 * @par Description: API to enable/disable a package without uninstallation.
 * Admin can silently enable/disable any application without any user interaction.
 * Can be used to disable malware, unauthorized applications or system applications not required by enterprises.
 * Can be used to enable, previously disabled applications when user leaves the enterprise.
 * The enable/disabled applications can or cannot be used by the user of the device.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] pkg_name : application name
 * @param[in] state : MDM_APP_ENABLE for enable, MDM_APP_DISABLE for disable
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
int main()
{
	mdm_result_t ret = 0;
	ret = mdm_set_application_state("com.samsung.ebook", MDM_APP_DISABLE);
	if (ret == MDM_RESULT_SUCCESS)
	{
		// disable success
	}
	else
	{
		// disable fail
	}
}
 * @endcode
 */
mdm_result_t mdm_set_application_state(const char *pkg_name, mdm_app_status_t state);

/**
 * @par Description: API to check if an application is installed.
 * Check if a particular application is currently installed on the device.
 * This does not indicate if the application is currently active or running for this use mdm_is_application_running(String)
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : application package file path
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
int main()
{
	mdm_result_t ret = 0;
	ret = mdm_is_application_installed("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// "com.samsung.ebook" is installed.
	}
	else
	{
		// "com.samsung.ebook" is not installed.
	}
}
 * @endcode
 */
mdm_result_t mdm_is_application_installed(const char *app_name);

/**
 * @par Description: API to check if an application is currently running.
 * Check if a particular application process is currently active or running on the device.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] app_name : application package file path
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
int main()
{
	mdm_result_t ret = 0;
	ret = mdm_is_application_running("com.samsung.ebook");
	if (ret == MDM_RESULT_SUCCESS)
	{
		// "com.samsung.ebook" is running.
	}
	else
	{
		// "com.samsung.ebook" is not running.
	}
}
 * @endcode
 */
mdm_result_t mdm_is_application_running(const char *app_name);

/**
 * @par Description: Used to get the user-readable string of the application, which is displayed in the application info is viewed.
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
 * @param[in] app_name : application package file path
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
int main()
{
	char *dsp_name = NULL;
	dsp_name = mdm_get_application_name("com.samsung.ebook");
	if (name)
	{
		printf("com.samsung.ebook application's display name : %s\n", dsp_name);
	}
	else
	{
		// mdm_get_application_name fail.
	}
}
 * @endcode
 */
char * mdm_get_application_name(const char *app_name);

/**
 * @par Description: API to get the application version of an application
 * Used to get the user-readable string of the application version,
 * which is displayed in the application info is viewed.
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
 * @param[in] app_name : application package file path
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
int main()
{
	char *version = NULL;
	version = mdm_get_application_version("com.samsung.ebook");
	if (name)
	{
		printf("com.samsung.ebook application's version : %s\n", version);
	}
	else
	{
		// mdm_get_application_version fail.
	}
}
 * @endcode
 */
char * mdm_get_application_version(const char *pkg_name);

/**
 * @par Description: API to return list of installed managed applications name.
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
 * @param[in]
 * @param[out]
 *
 * @return mdm_data_t type, list has enterprise application name.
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
	mdm_data_t *lp_data = mdm_get_installed_managed_applications_list();
	GList *current = (GList *)lp_data->data;
	while (current && current->data) {
			char *pkg = (char *)current->data;
		}
		current = g_list_next(current);
	}
	lp_data->mem_header.free_func(lp_data);
 * @endcode
 */
mdm_data_t * mdm_get_installed_managed_applications_list(void);

/**
 * @par Description: API to return list of installed applications name.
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
 * @param[in]
 * @param[out]
 *
 * @return mdm_data_t type, list has application name.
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
	mdm_data_t *lp_data = mdm_get_installed_applications_list();
	GList *current = (GList *)lp_data->data;
	while (current && current->data) {
			char *pkg = (char *)current->data;
		}
		current = g_list_next(current);
	}
	lp_data->mem_header.free_func(lp_data);
 * @endcode
 */
mdm_data_t * mdm_get_installed_applications_list(void);

/**
 * @par Description: API to returns UID of the application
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
 * @param[in] app_name : application package file path
 * @param[out]
 *
 * @return application UID on success, NULL on error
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
	char * app_uid = NULL;

	app_uid = mdm_get_application_uid("com.samsung.ebook");
}
 * @endcode
 */
char *mdm_get_application_uid(const char *app_name);

/**
 * @par Description: API to permit any application to be treated as a managed application.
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
 * @param[in] app_name : application name
 * @param[out]
 *
 * @return mdm_result_t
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
	mdm_result_t ret = mdm_set_as_managed_application("com.samsung.ebook");
}
 * @endcode
 */
mdm_result_t mdm_set_as_managed_application(const char *pkg_name);

mdm_result_t mdm_start_application(const char *pkg_name);
mdm_result_t mdm_stop_application(const char *pkg_name);

/**
 * @par Description: API to enable/disable packages without uninstallation.
 * Admin can silently enable/disable applications without any user interaction.
 * Can be used to disable malware, unauthorized applications or system applications not required by enterprises.
 * Can be used to enable, previously disabled applications when user leaves the enterprise.
 * The enable/disabled applications can or cannot be used by the user of the device.
 *
 * @par Purpose:
 *
 * @par Typical use case:
 *
 * @par Method of function operation:
 *
 * @par Important notes:
 *
 * @param[in] pkg_list : a list of application name
 * @param[in] state : MDM_APP_ENABLE for enable, MDM_APP_DISABLE for disable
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
int main()
{
	mdm_result_t ret = 0;
	GList *pkg_list = NULL;
	pkg_list = g_list_append(pkg_list, "com.samsung.ebook");
	pkg_list = g_list_append(pkg_list, "com.samsung.contact");
	ret = mdm_set_application_state_list(pkg_list, MDM_APP_DISABLE);
	if (ret == MDM_RESULT_SUCCESS)
	{
		// disable success
	}
	else
	{
		// disable fail
	}
}
 * @endcode
 */
mdm_result_t mdm_set_application_state_list(GList *pkg_list, mdm_status_t value);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __MDM_CLIENT_LIB_APPLICATION_H__ */
