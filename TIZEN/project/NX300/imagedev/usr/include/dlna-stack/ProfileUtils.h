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
* @file		ProfileUtils.h
* @brief		This file has class declaration, defines and typedefs of ProfileUtils.
* @author		Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef PROFILEUTILS_H
#define PROFILEUTILS_H

/* Header files included */
#include "SMPType.h"
#include "SMPString.h"
#include "CommPAL.h"
#include "SMPAppInterface.h"
#include "SMPStructure.h"
#include "UPnPStructures.h"
#include "UPnPIcon.h"

typedef enum
{
	PARAM_INT,
	PARAM_CHAR,
	PARAM_STRUCTURE
}eDataType;


#define	PARAM_NAME_COMMAND	_T("Command")
#define	PARAM_NAME_ID			_T("ID")
#define PARAM_NAME_CONTEXT	_T("Context")

/**
* @brief ProfileUtils Device
*
* This class provides the handling of the media server control point.
*
*/

class ProfileUtils
{
public:

	/**
		* @brief	Creates and fills param info strcture
		*
		* @param	[in] pParamName - Name of the parameter
		* @param	[in] pParamData - Value of the parameter		
		* @param	[in] nDataType - Data type of the parameter				
		*
		* @return 	Return PARAM_INFO_T structure
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static PARAM_INFO_T* CreateParamInfoStruct ( const SMPChar* pParamName, SMPAny* pParamData, eDataType nDataType );

	/**
		* @brief	Frees Detail Device Info Strcture
		*
		* @param	[in] pstDetailDeviceInfo - Detailed device info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid FreestDetailDeviceInfoStrcture ( stDetailDeviceInfo* pstDetailDeviceInfo );

	/**
		* @brief	Frees Detail Service Info Strcture
		*
		* @param	[in] pstDetailServiceInfo - Detailed service info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid FreestDetailServiceInfoStrcture ( stDetailServiceInfo* pstDetailServiceInfo );

	/**
		* @brief	Frees Device Icon Info Strcture
		*
		* @param	[in] pUserData - Device Icon info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPInt FreeDeviceIconInfoStructure ( SMPAny* pUserData); // WSYOON 091109

	/**
		* @brief	Frees Device Icon Info List
		*
		* @param	[in] pDeviceInforList - Device icon info List
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid FreestDeviceInfoList ( SMPList* pDeviceInforList );

	/**
		* @brief	Frees Device Info Strcture
		*
		* @param	[in] pDeviceInfo - Device info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPInt FreestDeviceInfo ( SMPAny* pDeviceInfo );

	/**
		* @brief	Frees Service Info List
		*
		* @param	[in] pServiceInfoList - Service Info List
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid FreestServiceInfoList( SMPList* pServiceInfoList );

	/**
		* @brief	Frees Service Info Strcture
		*
		* @param	[in] pServiceInfo - Service info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPInt FreestServiceInfo ( SMPAny* pServiceInfo );

	/**
		* @brief	Frees ParamInfo structure
		*
		* @param	[in] pParamInfo - Param Info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPUint FreeStringParamInfo ( PARAM_INFO_T* pParamInfo );

	/**
		* @brief	Frees Strcture having interger datatype
		*
		* @param	[in] pParamInfo - Param Info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPUint FreeIntParamInfo ( PARAM_INFO_T* pParamInfo );

	static DETAIL_DEVICE_INFO_T* CreateUIDetailDeviceInfo ( stDetailDeviceInfo* pstExtDetailDeviceInfo );

#if 0

	/**
		* @brief	Frees UI Detail Device Info Strcture
		*
		* @param	[in] pDevInfo - Detailed device info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid FreeUIDetailDeviceInfo(DETAIL_DEVICE_INFO_T* pDevInfo);

#endif

	/**
		* @brief	Frees Detail Object Info Strcture
		*
		* @param	[in] ObjectInfo - Object info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid FreeUIDetailObjectInfo(DETAIL_OBJECT_INFO_T* ObjectInfo);

	/**
		* @brief	Frees SMPString List
		*
		* @param	[in] pUserData - String List
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPInt FreeListSMPString ( SMPAny* pUserData );

	/**
		* @brief	Frees Detail State Variable Info
		*
		* @param	[in] pstDetailStateVariable - Detailed State Variable Info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid FreestDetailStateVariableInfo ( stDetailStateVariableInfo* pstDetailStateVariable );

	/**
		* @brief	Creates SMPAppList for Argument List from SMPList
		*
		* @param	[in] pArgumentList - Argument List
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPAppList* CreatestArgumentList ( SMPList* pArgumentList );

	/**
		* @brief	Frees Argument structure
		*
		* @param	[in] pArgument - Pointer to Argument structure
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid FreestArgument ( SMPAny* pArgument );

	/**
		* @brief	Create action Request info from the given input params
		*
		* @param	[in] pIPAddress - IP Address
		* @param	[in] pServiceType - Service Type
		* @param	[in] pActionName - Action Name
		* @param	[in] pArgumentList - Argument List
		*
		* @return 	returns ActionRequestInfo structure
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static stActionRequestInfo* CreatestActionRequestInfo ( SMPString*		pIPAddress,
																			SMPString*		pServiceType,
																			SMPString*		pActionName,
																			SMPList*		pArgumentList );
	/**
		* @brief	Frees Action Request Info Structure
		*
		* @param	[in] pActionInfo - Action Request Info
		*
		* @return 	SMPVoid
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid FreestActionRequestInfo ( SMPAny* pActionInfo );

	/**
		* @brief	Creates Additional SSDP Headers List from SMPList to SMPAppList
		*
		* @param	[in] pSSDPList - SSDP Headers List in SMPList format
		*
		* @return 	SMPAppList - SSDP Headers List in SMPAAList format
		*
		* @ingroup	ProfileUtils
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPAppList* CreateSSDPHeadersList( SMPList* pSSDPList ) ;

};

#endif // PROFILEUTILS_H

