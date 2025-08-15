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
* @file		SMPGenericCPProfileUI.h
* @brief		This file has implementation of SMPGenericCPProfileUI.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/


/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/



#ifndef SMPGENERICCPPROFILEUI_H
#define SMPGENERICCPPROFILEUI_H

/* Header files included */
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "SMPAppList.h"


/**
* This function will send the Action requested through CP
*
* @param	nProfileId: Profile ID of the MRCP or DMC
*
* @param	pUdn
*					[IN] Udn value of the Renderer
*							   Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
* @param	pContext
*					[IN] Context from application. Application can map this with the command response.
*@param		pServiceType
*					[IN] Service type to which the action is requested.
*@param		pRequestList
*					[IN] This list contains the SOAP request. For example Action Name and any param for it.
*
* @return		This function returns error code.\n
*					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
*					DERR_NO_ERROR			- No errors\n
*
* @see		CommandResponseCallback
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericCPProfileUI
*
*/

SMP_ERROR_CODE SMPGenericCPProfileSendActionRequest (	SMPUint	nProfileId,
																					SMPAny*	nContext,
																					const SMPChar*	pUDN,
																					const SMPChar*	pServiceType,
																					SMPAppList* pRequestList );
#if 0 /* WSYOON 091201 */
SMP_ERROR_CODE SMPGenericCPProfileSendActionSyncRequest (	SMPUint	nProfileId,																					
																					SMPChar*	pUDN,
																					SMPChar*	pServiceType,
																					SMPAppList* pRequestList ,
																					SMPAppList** pResponseList);
#else

SMP_ERROR_CODE SMPGenericCPProfileSendActionSyncRequest (	SMPUint	nProfileId,																					
														  const SMPChar* pActionName,
														  SMPAppList* pRequestList ,
														  SMPAppList** pResponseList);
#endif /* WSYOON 091201 */



/**
* This function will get the device information which is available in the network.
*
* @param	nProfileId: Profile ID of the MRCP or DMC
*
* @param	pUdn
*					[IN] Udn value of the Renderer
*							   Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
* @param	nActionID
*					[IN] ID for the given command. Application can map this with the command response.
*@param		CPRequest
*					[IN] This list contains the details of the request. For example, here it will contain the Action Name.
* @return		
*
* @see		MRCPGetDeviceList ( ), CommandResponseCallback
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileGetDeviceInfo (	IN SMPInt			nProfileId,
																IN SMPChar*		pUDN,
																OUT SMPAppList** CPResponse );

/**
* This function will get the device description data which comes from external device
*
* @param	nProfileId: Profile ID of the MRCP or DMC
*
* @param	nProfileID
*					[IN] ID for the given command. Application can map this with the command response.
* @param	pUdn
*					[IN] Udn value of the Device
*							   Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
*@param		CPResponse
*					[IN] This list contains the details of the Response. For example, here it will contain the Action Name.
* @return		
*
* @see		SMPGenericCPProfileGetDeviceDescriptionXML ( ), CommandResponseCallback
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileGetDeviceDescriptionXML ( IN SMPInt nProfileId,
														   IN SMPChar* pUDN,
														   OUT SMPAppList** CPResponse );

/**
* This function will get the service description data which comes from external device
*
* @param	nProfileId: Profile ID of the MRCP or DMC
*
* @param	nProfileID
*					[IN] ID for the given command. Application can map this with the command response.
* @param	pUdn
*					[IN] Udn value of the Device
*							   Ex) uuid:7076436f-6e65-1063-8074-00e04c1151ad
* @param	pServiceType
*					[IN] ServiceType value of the Device
*							   Ex) urn:schemas-upnp-org:service:ContentDirectory
*@param		CPResponse
*					[IN] This list contains the details of the Response. For example, here it will contain the Action Name.
* @return		
*
* @see		SMPGenericCPProfileGetDeviceDescriptionXML ( ), CommandResponseCallback
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE
SMPGenericCPProfileGetServiceDescriptionXML ( IN SMPInt nProfileId, 
											 IN SMPChar* pUDN, 
											 IN SMPChar* pServiceType, 
											 OUT SMPAppList** CPResponse );

/**
* This function will get the available device list from the network.
*
* @param	nProfileId: Profile ID of the MRCP or DMC
*
* @param	nActionID
*					[IN] ID for the given command. Application can map this with the command response.
*@param 	CPRequest
*					[IN] This list contains the details of the request. For example, here it will contain the Action Name.
* @return		
*
* @see		MRCPGetDeviceList ( ), CommandResponseCallback
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileGetDeviceList (	IN SMPInt			nProfileId,
																OUT SMPAppList** CPResponse );

/**
* This function will get the the Icon information list for a specific device
*
* @param	nProfileId: Profile ID 
*
* @param 	CPResponse
*					[IN] This list contains the details of the response. It includes the list of Icon-information.
* @return		
*
* @see		CommandResponseCallback
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileGetDeviceIconList (	IN SMPInt			nProfileId, IN SMPChar* deviceUDN,
													 OUT SMPAppList** CPResponse );

/**
* This function will rescan the network for the devices.
*
* @param	nProfileId: Profile ID of the MRCP or DMC
*
* @return		
*
* @see
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileRescanNetwork ( SMPUint  nProfileId );

/**
* This function will Scan the network for the devices.
*
* @param	nProfileId: Profile ID of the MRCP or DMC
*
* @return		
*
* @see
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileScanNetwork ( SMPUint  nProfileId, SMPUint nMX );


SMP_ERROR_CODE SMPGenericCPProfileCheckDevice ( SMPUint  nProfileId,  SMPChar* pUDN );
/**
* This function will cancel the very recent action performed from control point.
*
* @param	nProfileId: Profile ID of the MRCP or DMC
* @param	pContext: Context of the action that has to be canceled.
*
* @return		
*
* @see
*
* @remark
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPCancelAction(SMPUint nProfileId, SMPAny* pContext);

/**
* This function will subscribe to all services for the given device 
*
* @param	nProfileId: Profile ID of the MRCP or DMC
* @param	pUDN: UDN info
*
* @return		
*
* @see
*
* @remark
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileSubscribeDevice ( SMPUint nProfileId, SMPChar* pUDN );

/**
* This function will subscribe to the given service in the given device
*
* @param	nProfileId: Profile ID of the MRCP or DMC
* @param	pUDN: UDN info
* @param	pServiceID: service ID
*
* @return		
*
* @see
*
* @remark
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileSubscribeService ( IN SMPUint nProfileId, IN SMPChar* pUDN, IN SMPChar* pServiceID );

/**
* This function will unsubscribe to all services for the given device 
*
* @param	nProfileId: Profile ID of the MRCP or DMC
* @param	pUDN: UDN info
*
* @return		
*
* @see
*
* @remark
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileUnSubscribeDevice ( IN SMPUint nProfileId, IN SMPChar* pUDN );

/**
* This function will un-subscribe to the given service in the given device
*
* @param	nProfileId: Profile ID of the MRCP or DMC
* @param	pUDN: UDN info
* @param	pServiceID: service ID
*
* @return		
*
* @see
*
* @remark
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPProfileUnSubscribeService ( IN SMPUint nProfileId, IN SMPChar* pUDN, IN SMPChar* pServiceID );

/**
* This function will retrieves the description field 
*
* @param	nProfileId: Profile ID of the MRCP or DMC
* @param	pUDN: UDN info
* @param	pServiceName: service Name
* @param	pTagName: Tag Name
* @param	pTagValue: Tag Value
*
* @return		
*
* @see
*
* @remark
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPGetDescriptionFieldMA(SMPUint nProfileId, SMPChar* pUDN, SMPChar* pServiceName, SMPChar* pTagName, SMPChar** pTagValue);

/**
* This function will retrieves the description field 
*
* @param	nProfileId: Profile ID of the MRCP or DMC
* @param	pUDN: UDN info
* @param	pTagName: Tag Name
* @param	pTagValue: Tag Value
*
* @return		
*
* @see
*
* @remark
*
* @ingroup SMPGenericCPProfileUI
*
*/
SMP_ERROR_CODE SMPGenericCPGetDescriptionFieldMA(SMPUint nProfileId, SMPChar* pUDN, SMPChar* pTagName, SMPChar** pTagValue);
 
#endif // SMPGENERICCPPROFILEUI_H

