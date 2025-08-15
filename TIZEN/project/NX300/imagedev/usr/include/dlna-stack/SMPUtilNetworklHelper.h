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
* @file		SMPUtilNetworkHelper.h
* @brief	This file has defines, class and function prototype of Helpfer functions for the network utilities of SMP stack.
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

#ifndef SMPUIGENERICUTILS_H
#define SMPUIGENERICUTILS_H

/* Header files included */
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "SMPGenericCommon.h"  


/**
  * @defgroup SMPUtilityHelper Helper Functions For SMPNetwork Utilities
  */

/**
* This function is used to get friendly name, IP address and netmask from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	nNetworkInterfaceIndex
*					[IN] NetworkInterfaceInfo position in the Response. The value must be >= 1. 
*
* @param	pFriendlyName
*					[OUT] NetworkInterface name from Response. If this parameter is NULL, no Friendly Name will be returned.
*
* @param	pIPaddress
*					[OUT] NetworkInterface IP address from Response. If this parameter is NULL, no IP Address will be returned.
*
* @param	pNetmask
*					[OUT] NetworkInterface netmask from Response. If this parameter is NULL, no Net Mask will be returned.
*
* @return		This function returns error code.\n
*				DERR_INVALID_PARAM	- Invalid parameter.\n
*				DERR_NO_ERROR	- Success.\n
*
* @see 		SMPGetNetworkInterfaceList HSMPFreeNetworkInterfaceListResponse HSMPCPGetNoOfNetworkInterfaceFromResponse
*
* @remark
*
* @ingroup 	SMPUtilityHelper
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
*/
SMP_ERROR_CODE HSMPGetNetworkInfoFromResponse(	IN SMPResponse	pResponse,
											  IN SMPInt	nNetworkInterfaceIndex,
											  OUT SMPChar**	pFriendlyName,
											  OUT SMPChar**	pIPaddress,
											  OUT SMPChar**	pNetmask);  

/**
* This function is used to get number of avaible network interface from the SMPResponse.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @param	nNoOfNetworkInterface 
*					[OUT] Number of Network Interface from Response.
*
* @return		This function returns error code.\n
*				DERR_INVALID_PARAM	- Invalid parameter.\n
*				DERR_NO_ERROR	- Success.\n
*
* @see 		SMPGetNetworkInterfaceList HSMPGetNetworkInfoFromResponse HSMPFreeNetworkInterfaceListResponse
*
* @remark
*
* @ingroup 	SMPUtilityHelper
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
*/
SMP_ERROR_CODE HSMPGetNoOfNetworkInterfaceFromResponse( IN SMPResponse pResponse, OUT SMPInt* nNoOfNetworkInterface );

/**
* This function is used to free the SMPResponse memory.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*				DERR_INVALID_PARAM	- Invalid parameter.\n
*				DERR_NO_ERROR	- Success.\n
*
* @see 		SMPGetNetworkInterfaceList
*
* @remark
*
* @ingroup 	SMPUtilityHelper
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
*/
SMP_ERROR_CODE HSMPFreeNetworkInterfaceListResponse ( IN SMPResponse pResponse );

#endif // SMPUIGENERICUTILS_H

