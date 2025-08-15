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
* @file		SMPUtilNetwork.h
* @brief	This file contains a set of network utilities provided by the SMP stack.
* @author	Wonshik Yoon ( wonshik.yoon@samsung.com )
* @version	$1.0$
*/


/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef _SMPUTILSNETWORK_H
#define _SMPUTILSNETWORK_H


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"

/**
  * @defgroup SMPNetworkUtility SMP Network Utilities
  */

/**
* This function can be used to obtain the IP address of the interface which is connected to specific device.
*
* @param	pDeviceIPAddress
*					[IN] IP address of the device which is connected to the interface.
*
* @return	If it is success, it returns the IP address of the interface which is connected to the device.
*           If it fails, it return NULL.
*
*
* @remark
*
* @ingroup 	SMPNetworkUtility
*
* <p><b>Example: </b></p>
*
* @code
*
* bool ValidateIPaddressForPlayback(int nMRCPProfileID, SMPChar* pRendererUDN, SMPChar*	pServerUDN)
* {
*	SMPAppList* pParamList = NULL ;
*	SMPChar* pRendererIPAddr = NULL ;
*	SMPChar* pServerIPAddr = NULL ;
*
*	...
*
*	SMPChar* pNICIPforServer = SMPUtilGetInterfaceIPAddress(pServerIPAddr);
*	SMPChar* pNICIPforRenderer = SMPUtilGetInterfaceIPAddress(pRendererIPAddr);
*	
*	...
*	
*	if(strcmp(pNICIPforRenderer, pNICIPforServer) == 0)
*	{
*		free(pNICIPforRenderer);
*		free(pNICIPforServer);
*		return TRUE;
*	}	
* 	...
* }
* @endcode
*/
SMPChar* SMPUtilGetInterfaceIPAddress ( IN SMPChar* pDeviceIPAddress);

/**
* This function will get the Network Interface information list which are all available.
*
*
* @param	CPResponse
*					[OUT] Response of Network Interface information list.
*
*
* @return	This function returns error code.\n
*					DERR_INVALID_PARAM		- Invalid parameter.\n
*					DERR_NETWORK_INTERFACE_NOT_FOUND - No network interface found.\n
*					DERR_OUT_OF_MEMORY	- Memory allocation failed. \n
*					DERR_NO_ERROR			- No errors.\n
*
* @see		HSMPCPGetNoOfNetworkInterfaceFromResponse, HSMPGetNetworkInfoFromResponse, HSMPFreeNetworkInterfaceListResponse
*
* @remark
*
* @ingroup 	SMPNetworkUtility
*
* <p><b>Example: </b></p>
*
* @code
*
*	SMPInt GetNetworkList()
*	{
*		SMPInt			nErrorCode = DERR_NO_ERROR;
*	  	SMPInt			nNoOfNetworkInterface = 0;
*	  	SMPInt			nCount = 0;
*		SMPResponse		pReponse = NULL;
*		SMPChar*		pFriendlyName= NULL;
*		SMPChar*		pNetmask = NULL;
*		SMPChar*		pIPaddress = NULL;
*
*		nErrorCode = SMPGetNetworkInterfaceList( &pReponse );
*		if(nErrorCode != DERR_NO_ERROR)
*			return nErrorCode;
*
*		HSMPCPGetNoOfNetworkInterfaceFromResponse ( pReponse, &nNoOfNetworkInterface  );
*
*		for( nCount = 1; nCount <= nNoOfNetworkInterface ; nCount++ )
*		{
*			HSMPGetNetworkInfoFromResponse( pReponse, nCount, &pFriendlyName, &pIPaddress, &pNetmask );
*		}
*
*		HSMPFreeNetworkInterfaceListResponse ( pReponse );
*
*		return nErrorCode;
*	}
*
*  @endcode
*
*/

SMP_ERROR_CODE SMPGetNetworkInterfaceList ( OUT SMPResponse* CPResponse );


#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /* _SMPUTILSNETWORK_H */

