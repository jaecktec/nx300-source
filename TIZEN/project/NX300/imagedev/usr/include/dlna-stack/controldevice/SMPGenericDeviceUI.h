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
* @file		SMPGenericDeviceUI.h
* @brief		This file has implementation of SMPGenericDeviceUI.
* @author		Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SMPGENERICDEVICEUI_H
#define SMPGENERICDEVICEUI_H

/* Header files included */
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"

#include "SMPAppList.h"


/**
* This function will get the device information which is available in the network.
*
* @param 	nProfileId: Profile ID of the MRCP or DMC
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
* @see		MRCPGetDeviceList ( ), CommandResponseCallback
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericDeviceUI
*
*/
SMP_ERROR_CODE SMPGenericDeviceSendActionResponse (	SMPUint	nProfileId,
																					SMPInt		nActionID,
																					SMPInt		nResponseHTTPCode,
																					SMPAppList* pResponseList );

/**
* This function will get the device information which is available in the network.
*
* @param 	nProfileId: Profile ID of the MRCP or DMC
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
* @see		MRCPGetDeviceList ( ), CommandResponseCallback
*
* @remark	Response will be returned with CommandResponseCallback callback function.
*
* @ingroup SMPGenericDeviceUI
*
*/
SMP_ERROR_CODE SMPGenericDeviceSendEventNotification (	SMPUint	nProfileId,
																					const SMPChar* pServiceType,
																					const SMPChar* pStateVariableName,
																					SMPChar* pStateVariableVal );


SMP_ERROR_CODE SMPGenericDeviceSendMultipleEventNotification (	IN SMPInt  nProfileId, IN SMPAppList* pState );

SMP_ERROR_CODE SMPGenericDeviceSendMulticastEventNotification (	IN SMPInt  nProfileId, IN SMPAppList* pState );

SMP_ERROR_CODE SMPGenericDeviceGetDescFieldValue(IN SMPUint nProfileId, SMPChar* pTagName, SMPChar** pTagValue);

SMP_ERROR_CODE SMPGenericDeviceSetStateVariableModerated(IN SMPUint nProfileId,
											INCONST SMPChar* pServiceType,
											INCONST SMPChar* pStateVarName,
											IN SMPInt pStateVarValue);
SMP_ERROR_CODE SMPGenericDeviceGetDescFieldValue(IN SMPUint nProfileId, IN SMPChar* pServiceName, SMPChar* pTagName, SMPChar** pTagValue);
SMP_ERROR_CODE SMPGenericDeviceGetFriendlyName(IN SMPInt		nProfileId, OUT SMPChar** pFriendlyName);
SMP_ERROR_CODE SMPGenericDeviceSetFriendlyName(IN SMPInt		nProfileId, IN SMPChar* pFriendlyName);
SMP_ERROR_CODE SMPGenericDeviceGetGetDeviceUDN(IN SMPInt		nProfileId, OUT SMPChar** pDeviceUDN);
SMP_ERROR_CODE SMPGenericDeviceSetDeviceUDN(IN SMPInt		nProfileId, IN SMPChar* pDeviceUDN);
SMP_ERROR_CODE SMPGenericDeviceGetStateVariableValue(IN SMPUint nProfileId, const SMPChar* pServiceType, const SMPChar*	pStateVariableName, SMPChar**	pStateVariableVal);

/**
* This function will get the icon information list of the device which is corresponding to the profile.
*
* @param 	nProfileId
*					[IN] Profile ID of the device
*
* @param 	pIconList
*					[OUT] Icon-info list
*
* @return		This function returns error code.\n
* 					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
*					DERR_NO_ERROR			- No errors\n
*
* @ingroup SMPGenericDeviceUI
*
*/
//SMP_ERROR_CODE SMPGenericDeviceGetIconList(IN SMPInt		nProfileId, OUT SMPList** pIconList);
SMP_ERROR_CODE SMPGenericDeviceGetIconList(IN SMPInt		nProfileId, OUT SMPAppList** pIconList);

SMP_ERROR_CODE SMPGenericDeviceGetServiceList(IN SMPInt nProfileId, OUT SMPAppList** pServiceList);

SMP_ERROR_CODE SMPGenericDeviceGetStateVarList(IN SMPInt nProfileId, const SMPChar *pServiceType, OUT SMPAppList** pStateVarList);

SMP_ERROR_CODE SMPGenericDeviceSendByeByeAndAlive(IN SMPInt nProfileId);



//ACL
//ACL RELATED FUNCTIONS 

//SMP_ERROR_CODE SMPDeviceSetDeviceUDN(IN SMPInt		nConnectionId, IN SMPChar* pDeviceUDN);
#if defined(ENABLE_ACL) //ENABLE_ACL


SMP_ERROR_CODE SMPGenericDeviceACLInitialize(SMPInt nProfileId);

SMP_ERROR_CODE SMPGenericDeviceACLTerminate(SMPInt nProfileId);

SMP_ERROR_CODE SMPGenericDeviceACLAddEntry(SMPInt nProfileId,IN SMPInt acl_type,IN SMPChar* mac_addr,
										   IN SMPChar* ip_addr, IN SMPChar* dev_name);

SMP_ERROR_CODE SMPGenericDeviceACLDelEntry(SMPInt nProfileId,IN SMPInt acl_type,IN SMPChar* mac_addr,
										   IN SMPChar* ip_addr, IN SMPChar* dev_name);

SMP_ERROR_CODE SMPGenericDeviceACLSwpEntry(SMPInt nProfileId,IN SMPInt acl_type,IN SMPChar* mac_addr,
										   IN SMPChar* ip_addr, IN SMPChar* dev_name);

SMP_ERROR_CODE	SMPGenericDeviceACLAddDevNameFilterRule(SMPInt nProfileId,SMPChar* pattern , SMPInt b_include, SMPChar* reject_chars );

SMP_ERROR_CODE	SMPGenericDeviceACLRemoveDevNameFilterRule(SMPInt nProfileId,SMPChar* pattern , SMPChar* reject_chars );

SMP_ERROR_CODE	SMPGenericDeviceACLRemoveAllDevNameFilterRule ( SMPInt nProfileId );

SMP_ERROR_CODE	SMPGenericDeviceACLGetDevNameFilterCount(SMPInt nProfileId,SMPInt* nFilterCount );

SMP_ERROR_CODE	SMPGenericDeviceACLGetDevNameFilters(SMPInt nProfileId,SMPResponse* pDevNameFilters );

SMP_ERROR_CODE SMPGenericDeviceACLSaveToFile(SMPInt nProfileId,SMPChar* acl_conf_path);

SMP_ERROR_CODE SMPGenericDeviceACLLoadFromFile(SMPInt nProfileId,SMPChar* acl_conf_path);

SMP_ERROR_CODE SMPGenericDeviceACLSetMode(SMPInt nProfileId,SMPInt acl_mode);

SMP_ERROR_CODE SMPGenericDeviceACLGetMode(SMPInt nProfileId,SMPInt *acl_mode);

SMP_ERROR_CODE SMPGenericDeviceACLGetEntries(SMPInt nProfileId,IN SMPInt acl_type, SMPInt*entry_num,SMPResponse *entry);

SMP_ERROR_CODE SMPGenericDeviceACLGetEntryByIP(SMPInt nProfileId, IN SMPInt acl_type, IN const SMPChar* keyIPAddr, OUT SMPResponse* entryResponse);

//ACL RELATED FUNCTIONS

#endif // ENABLE_ACL

// edward 2012.08.21 merge from D3
/**
	Addtional Feature
	Send Alive Packet only one time via All NICs
	add by jaekyung on 2012/05/25
*/
SMP_ERROR_CODE SMPGenericDeviceSendAliveTemporary(IN SMPInt nProfileId);

#endif // SMPGENERICDEVICEUI_H

