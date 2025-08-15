/*
* Product: Samsung Multimedia Platform (SMP)
* Version: 1.0
* 
* Copyright (C) 2008-2010 DMC, Samsung Electronics, Inc.
*
* All right reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*
*/

/**
* @file		GenericCPProfileUI.h
* @brief		This file has class declaration, defines and typedefs of GenericCPProfileUI.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef GenericCPProfileUI_H
#define GenericCPProfileUI_H

/* Header files included */
#include "GenericCPProfile.h"

/**
  * @brief GenericCPProfileUI Class
  *
  * This class manages the Media Renderer control point UI functionalities.
  */
class GenericCPProfileUI
{

/* Constructors and destructors */
public :

    /**
	  * GenericCPProfileUI Constructor
	  *
	  * @return		None
	  *
	  * @see		~GenericCPProfileUI ( )
	  *
	  * @remark	None
	  *
	  * @ingroup GenericCPProfileUI
	  *
	  */
	GenericCPProfileUI ( SMPVoid );

    /**
	  * GenericCPProfileUI Destructor
	  *
	  * @return		None
	  *
	  * @see		GenericCPProfileUI ( )
	  *
	  * @remark	None
	  *
	  * @ingroup GenericCPProfileUI
	  *
	  */
	~GenericCPProfileUI ( SMPVoid );

/* Public member functions for handling GenericCPProfile action. */
public :

    /**
	  * This is a function to initialize the GenericCPProfileUI
	  *
	  * @param	pGenericCPProfile
	  *				[inconst] GenericCPProfile instace for the given GenericCPProfileUI to send differnt GenericCPProfile requests
	  *
	  * @return		None
	  *
	  * @see		SMPGenericCPProfileTerminate ( )
	  *
	  * @remark	None
	  *
	  * @ingroup GenericCPProfileUI
	  *
	  */
	SMPVoid SMPGenericCPProfileInit ( GenericCPProfile* pGenericCPProfile );

	/**
	  * This is a function to terminate the GenericCPProfileUI
	  *
	  * @return
	  *
	  * @see		SMPGenericCPProfileInit ( )
	  *
	  * @remark	None
	  *
	  * @ingroup GenericCPProfileUI
	  *
	  */
	SMPVoid SMPGenericCPProfileTerminate ( SMPVoid );

	/**
	  * This function will get the device information which is available in the network.
	  *
	  * @param	pUdn
	  *					[IN] Udn value of the Renderer
	  *                              Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
	  * @param	nID
	  *					[IN] ID for the given command. Application can map this with the command response.
	  *
	  * @return		This function returns error code.\n
	  * 					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
	  *					DERR_NO_ERROR			- No errors\n
	  *
	  * @see		GenericCPProfileGetDeviceList ( ), CommandResponseCallback
	  *
	  * @remark	Response will be returned with CommandResponseCallback callback function.
  	  *
  	  * @ingroup GenericCPProfileUI
  	  *
  	  */
	SMP_ERROR_CODE GenericCPProfileGetDeviceInfo ( SMPChar* pUdn, SMPAppList** CPResponse );

	/**
		* This function will get the device description XML data which comes from external device.
		*
		* @param	pUdn
		*					[IN] Udn value of the Device
		*                              Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
		*
		* @return		This function returns error code.\n
		* 					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
		*					DERR_NO_ERROR			- No errors\n
		*
		* @see		GenericCPProfileGetDeviceDescription ( ), CommandResponseCallback
		*
		* @remark	Response will be returned with CommandResponseCallback callback function.
		*
		* @ingroup GenericCPProfileUI
		*
		*/
	SMP_ERROR_CODE GenericCPProfileGetDeviceDescription ( SMPChar* pUDN, SMPAppList** CPResponse );

	/**
		* This function will get the service description XML data which comes from external device.
		*
		* @param	pUdn
		*					[IN] Udn value of the Device
		*                              Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
		* @param	pServiceType
		*					[IN] service type value of the Device
		*                              Ex) urn:schemas-upnp-org:service:ContentDirectory
		*
		* @return		This function returns error code.\n
		* 					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
		*					DERR_NO_ERROR			- No errors\n
		*
		* @see		GenericCPProfileGetDeviceDescription ( ), CommandResponseCallback
		*
		* @remark	Response will be returned with CommandResponseCallback callback function.
		*
		* @ingroup GenericCPProfileUI
		*
		*/
	SMP_ERROR_CODE GenericCPProfileGetServiceDescription ( SMPChar* pUDN, SMPChar* pServiceType, SMPAppList** CPResponse );

   	/**
  	  * This function will get the device information list which are all available in the network.
  	  *
  	  * @param	nID
  	  *					[IN] ID for the given command. Application can map this with the command response.
  	  *
  	  * @return		This function returns error code.\n
  	  *					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
  	  *					DERR_NO_ERROR			- No errors\n
  	  *
  	  * @see		GenericCPProfileGetDeviceInfo ( ), CommandResponseCallback
  	  *
  	  * @remark  Response will be returned with CommandResponseCallback callback function.
  	  *
  	  * @ingroup GenericCPProfileUI
  	  *
  	  */
	SMP_ERROR_CODE GenericCPProfileGetDeviceList ( SMPAppList** CPResponse );

   	/**
  	  * This function will send the MSearch.
	  *
  	  * @see
  	  *
  	  * @remark
  	  *
  	  * @ingroup GenericCPProfileUI
  	  *
  	  */
	SMP_ERROR_CODE GenericCPProfileScanNetwork ( SMPUint nMX );

   	/**
  	  * This function will send the MSearch.
	  *
  	  * @see
  	  *
  	  * @remark
  	  *
  	  * @ingroup GenericCPProfileUI
  	  *
  	  */
	SMP_ERROR_CODE GenericCPProfileRescanNetwork ( SMPVoid );

   	/**
  	  * This function will get the renderer device information list which are all available in the network.
  	  *
  	  * @param	pContext
  	  *					[IN] Context (from upper layer) to match the response data.
  	  *
  	  * @return		This function returns error code.\n
  	  *					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
  	  *					DERR_NO_ERROR			- No errors\n
  	  *
  	  * @see		GenericCPProfileGetDeviceInfo ( ), CommandResponseCallback
  	  *
  	  * @remark  Response will be returned with CommandResponseCallback callback function.
  	  *
  	  * @ingroup GenericCPProfileUI
  	  *
  	  */
	SMP_ERROR_CODE GenericCPProfileSendActionRequest (	SMPAny* pContext,
																const SMPChar* pUDN,
																const SMPChar* pServiceType,
																SMPAppList* pRequestList );

    /**
		* This function used to subscribe the event for the given device UDN.\n
		*
		* @param	[In] pUDN - UDN value of the external device.
		* @return 	SMP_ERROR_CODE - Error Code.\n
		*					1. DERR_NO_ERROR - No Error.\n
		*					2. DERR_INVALID_PARAM - Invalid input parameter.\n
		* @see
		* @remark	None
		*/
	SMP_ERROR_CODE GenericCPProfileSubscribeDevice ( SMPChar* pUDN );

    /**
     	* This function used to subscribe the event for a particular Service of the given device UDN.\n
     	*
     	* @param	[In] pUDN - UDN value of the external device.
     	* @param	[In] pServiceID - Service ID of the external device.
     	*
     	* @return 	SMPUint - Error Code.\n
     	*					1. CORE_SUCCESS - No Error.\n
     	*					2. CORE_INVALID_PARAM - Invalid input parameter.\n
     	*					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
     	* @see
     	* @remark	None
     	*/
	SMP_ERROR_CODE GenericCPProfileSubscribeService ( SMPChar* pUDN, SMPChar* pServiceID );

    /**
	   	* This function used to unsubscribe the event for the given device UDN.\n
	   	*
	   	* @param	[In] pUDN - UDN value of the external device.
	   	* @return 	SMPUint - Error Code.\n
	   	*					1. CORE_SUCCESS - No Error.\n
	   	*					2. CORE_INVALID_PARAM - Invalid input parameter.\n
	   	*					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
	   	* @see
	   	* @remark	None
	   	*/
	SMP_ERROR_CODE GenericCPProfileUnSubscribeDevice ( SMPChar*	pUDN );

	/**
		* This function used to unsubscribe the event for a particular Service of the given device UDN.\n
		*
		* @param	[In] pUDN - UDN value of the external device.
		* @param	[In] pServiceID - Service ID of the external device.
		*
		* @return 	SMPUint - Error Code.\n
		*					1. CORE_SUCCESS - No Error.\n
		*					2. CORE_INVALID_PARAM - Invalid input parameter.\n
		*					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
		* @see
		* @remark	None
		*/
	SMP_ERROR_CODE GenericCPProfileUnSubscribeService ( SMPChar*	pUDN, SMPChar* pServiceID  );

	SMP_ERROR_CODE GenericCPProfileCheckDevice ( SMPChar* pUDN );

#if 0 /* WSYOON 091201 */
	SMP_ERROR_CODE GenericCPProfileSendActionSyncRequest (SMPChar* pUDN, 
																				SMPChar* pServiceType,
																				SMPAppList* pRequestList,
																				SMPAppList** pResponseList)	;
#else

	/**
		* This function used to unsubscribe the event for a particular Service of the given device UDN.\n
		*
		* @param	[In] pUDN - UDN value of the external device.
		* @param	[In] pServiceID - Service ID of the external device.
		*
		* @return 	SMPUint - Error Code.\n
		*					1. CORE_SUCCESS - No Error.\n
		*					2. CORE_INVALID_PARAM - Invalid input parameter.\n
		*					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
		* @see
		* @remark	None
		*/
	SMP_ERROR_CODE GenericCPProfileSendActionSyncRequest (const SMPChar* pActionName,
															SMPAppList* pRequestList,
															SMPAppList** pResponseList);
#endif /* WSYOON 091201 */

	/**
		* This function used retrieve the desription field information
		*
		* @param	[In] pUDN - UDN value of the external device.
		* @param	[In] pTagName - Tag Name
		*
		* @return 	Tag Value
		* @see
		* @remark	None
		*/
	SMPString* GenericCPGetDescriptionFieldMA(SMPChar* pUDN, SMPChar* pTagName);

	/**
		* This function used retrieve the desription field information
		*
		* @param	[In] pUDN - UDN value of the external device.
		* @param	[In] pServiceName - Service Name.
		* @param	[In] pTagName - Tag Name		
		*
		* @return 	Tag Value
		* @see
		* @remark	None
		*/
	SMPString* GenericCPGetDescriptionFieldMA(SMPChar* pUDN, SMPChar* pServiceName, SMPChar* pTagName);

	/**
		* This function used cancel the action
		*
		* @param	[In] pContext - Context information
		*
		* @return 	SMPUint - Error Code.\n
		*					1. CORE_SUCCESS - No Error.\n
		*					2. CORE_INVALID_PARAM - Invalid input parameter.\n
		* @see
		* @remark	None
		*/
	SMPUint GenericCPCancelAction(SMPAny* pContext);
	
public:
	
	GenericCPProfile* mpMyGenericCPProfile;

};

#endif // GenericCPProfileUI_H

