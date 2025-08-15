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
* @file		SMPStartUpUI.h
* @brief		This file has declarations for startupui functionality
* @author		Ashok Channa ( ashok.channa@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/


  
#ifndef SMPSTARTUPUI_H
#define SMPSTARTUPUI_H

#ifdef __cplusplus
extern "C" {
#endif
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"

/**
* Profile Type
*
* @ingroup Profile
*/
typedef enum enum_UIProfileType
{
	UIPROFILE_GenericCP = 0,	/* Generic Device */
	UIPROFILE_GenericDevice,	/* Generic Control Point */
	UIPROFILE_UNKOWN
}eUIProfileType;

typedef struct
{
	SMPChar* pFriendlyName;
	SMPChar* pIPAddress;
} stStartUpUINetworkInfo;


/**
* This API initializes the SMP. GUI should invoke this API to start the SMP stack. 
* After calling this API, the PAL and Utiliti component will be created.
* SMPGetNicList() function can be called before calling this API to get the avialble Network Interfaces
*
* @return		This function returns the SMP_ERROR_CODE enum value.
* @param [in] pConfigFilePath : Configuration File Path having ports values and profile list.
* @param [in] pNICList : NicList interfaces on which HTTP servers listen
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMP_ERROR_CODE SMPInitializeSMP(const SMPChar * pConfigFilePath); 

/**
* This API terminate the SMP. GUI should invoke this API to Terminate  the SMP stack. 
* After calling this API, the PAL and Utiliti component will be terminated.
* 
* @return		None.
 * @param 		None
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPVoid  SMPTerminateSMP() ;

/**
* This API stop the SMP Timer Thread
*
* @return		TRUE / FALSE.
 * @param 		None
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPBool  SMPStopTimerThreadSMP();

/**
* This API retrieves SMP Status information - to check whether SMPInitialization was done or not.
* 
* @return	SMPBool
* @param 	None
* @remark	StartUpUI
* @ingroup	SMPStartUpUI
*
*/

SMPBool SMPGetSMPStatus();

/**
* This API get the running profile list in SMPApplist Format. Each node is of structure UiProfileInfo.
*  
* @return		None.
 * @param 	[out]	SMPAppList* format list
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPAppList* SMPGetRunningProfileList() ;

/**
* This API get the supported profile list in SMPApplist Format. 
*	Each node is of structure UiProfileInfo(nProfileId does not have importance).
*  
* @return		None.
 * @param 	[out]	SMPAppList* format list
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPAppList* SMPGetSupportedProfileList() ;


/**
* This API Checks weather the given profile is running or not
* @return		Staus of the profile.
* @param [in] nProfileID :	profile id of the profile
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/
SMPBool SMPIsProfileRunning(SMPUint nProfileID) ;



/**
* 
* This API Starts a new profile in	the SMP. GUI should invoke this API when It wants to start a new profile.
* UI should give the call back functions to call for differnt request and response .
*
*
* @return		profile ID value.
* @param [in] pCallback : call back function pointers to return values for the requests
* @param [in] eType : profile enum value
* typedef enum enum_UIProfileType
* {
* UIPROFILE_GenericCP = 90,		// Generic Device 
* UIPROFILE_GenericDevice,		// Generic Control Point
* UIPROFILE_UNKOWN
* }eUIProfileType;
* @param [in] pPath : path for the profile. If path is null , SMP will get the profile path from the configuration file
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPUint SMPInitProfile ( SMP_INIT_T* pCallback, eUIProfileType eType, SMPChar* pPath );

/**
*
* This profile will terminate the profile.
*
* @return SMPUint - CORE_SUCCESS - On Success.
*				- CORE_FAILED - On Failure.
*				- CORE_INVALID_PARAMETER - Invalid parameter.
* @param [in] nProfileID value returned bye SMPInitProfile function
* @param [in] eType : profile enum value
* @param [in] pPath : path for the profile. If path is null , SMP will get the profile path from the configuration file
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/
SMPUint SMPExitProfile(SMPUint nProfileID) ;

/**
*
* This API Starts a new profile in	the SMP. GUI should invoke this API when It wants to start a new profile.
* UI should give the call back functions to call for differnt request and response .
*
*
* @return		profile ID value.
* @param [in] pCallback : call back function pointers to return values for the requests
* @param [in] eType : profile enum value
* @param [in] pPath : path for the profile. If path is null , SMP will get the profile path from the configuration file
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPUint SMPStartProfile ( SMPUint nProfileID, SMPAppList* pStateVarContainer );

/**
* This API terminate the given profile.
*
* @return SMPUint - CORE_SUCCESS - On Success.
*				- CORE_FAILED - On Failure.
*				- CORE_INVALID_PARAMETER - Invalid parameter.
* @param [in] nProfileID :	profile id of the profile
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPUint SMPStopProfile ( SMPUint nProfileID );


/**
* This API Get the currnet running configuration of SMP.
* configuarion is returned in SMPApplist Format . Each node is of Argument Strucutre.
*
* @return		None.
* @param [out] SMPAppList : SMPAppList* list
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPAppList* SMPGetAllConfigurationMA();
/**
* This API Get the current running configuration for the given configuration parameter.
*
* @return		None.
* @param [in] pName : Configuration parameter name
* @param [out] Value : Configuration value if it exists
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPChar* SMPGetConfigurationMA(const SMPChar* pName);

/**
* This API Set the current running configuration for the given configuration parameter.
*
* @return		None.
* @param [in] pName : Configuration parameter name
* @param [in] pValue : Configuration value 
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPVoid SMPSetConfiguration(const SMPChar* pName , const SMPChar* pValue);


/**
* This API Get the description file path of the device or control point from configuration file (UPnPConfig.xml)
*
* @return     Description file path corresponding with the profile and the device type.
* @param [in] pConfigFilePath : Path of the configuration file (UPnPConfig.xml)
* @param [in] pProfileType : Type of the profile. It can be "Device" or "CP"
* @param [in] pDeviceType : Type of the device such as "MediaServer:1" and "MediaRenderer:1"
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPChar* SMPGetDescFilePathMA(SMPChar* pConfigFilePath, SMPChar* pProfileType , SMPChar* pDeviceType);

/**
* This API Get the current running interfaces in the system.
* It return in SMPApplist format and each node of structure stUINetworkInfo.
*
* @return		None.
* @param [in] pName : Configuration parameter name
* @param [in] pValue : Configuration value 
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPAppList* SMPGetNicList();

/**
* This API Slect the given interface for the SMP.It will stop all the http servers running on the system and 
* start the HTTP servers on the given Network Interface. Choose SMPSelectNetworkInterfaces if Http Server 
* is needed on multiple interfaces
*
* @return		None.
* @param [in] pNIC : Network Interface Strcture
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/

SMPVoid SMPSelectNetworkInterface(stStartUpUINetworkInfo * pNIC);


/**
  * This function is used to add new SSDP headers to byebye messages. The generic profle will send only the standard UPnP SSDP headers in the BYEBYE message.
  * This method allows the profile to define profile specific headers to be added in the BYEBYE message. This function must be called after initializing the profle. 
  * The headers set by this functions will affect the GDPSetDeviceUDN, GDPSetFriendlyName, SMPStartProfile, SMPStopProfile features. 
  * These 4 functions sends BYEBYE messages internally. So the new headers will be added along with the startndard BYEBYE messages.
  *
  * @param	nProfileId
  *			[IN] Profile ID of the profile.
 *
  * @param	pHeaderTag
  *			[IN] New header tag to be added to the BYEBYE message.
  *
  * @param	pHeaderVal
  *			[IN] New header value for the header tag to be added to the BYEBYE message.
  *
  * @return	DERR_NO_ERROR - Success. 
  *			DERR_UNKNOWN_ERROR - Unknown Error.
  *			DERR_INVALID_PARAM - Invalid parameter.
  *			DERR_UPNP_DUPLICATE_SSDP  - Duplicate SSDP header tag.
  *
  * @see		GDPSetDeviceUDN, GDPSetFriendlyName, SMPStartProfile, SMPStopProfile RemoveNewSSDPHeader.
  *
  * @remark   Profile must call this API before calling the above 4 API's to send the additional headers.
  *
  * @ingroup GenericDeviceProfileUI
  *
  */
SMP_ERROR_CODE SMPAddNewSSDPHeader(IN SMPInt nProfileId, IN SMPChar* pHeaderTag, IN SMPChar* pHeaderVal );

/**
  * This function is used to remove previously added new SSDP headers by AddNewSSDPHeader functions. 
  * The headers removed by this functions will affect the GDPSetDeviceUDN, GDPSetFriendlyName, SMPStartProfile, SMPStopProfile features. 
  * These 4 functions sends BYEBYE messages. So the new headers will be added in the BYEBYE messages.
  *
  * @param	nProfileId
  *			[IN] Profile ID of the profile.
 *
  * @param	pHeaderTag
  *			[IN] Header tag to be removed from the BYEBYE message.
  *
  * @return	DERR_NO_ERROR - Success. 
  *			DERR_UNKNOWN_ERROR - Unknown Error.
  *			DERR_INVALID_PARAM - Invalid parameter.
  *
  * @see		GDPSetDeviceUDN, GDPSetFriendlyName, SMPStartProfile, SMPStopProfile AddNewSSDPHeader.
  *
  * @remark  Profile must call this API before calling the above 4 API's to send the additional headers.
  *
  * @ingroup GenericDeviceProfileUI
  *
  */
SMP_ERROR_CODE SMPRemoveNewSSDPHeader(IN SMPInt nProfileId, IN SMPChar* pHeaderTag );


SMP_ERROR_CODE SMPSetDeviceName(IN const SMPChar* pConfigFilePath, IN const SMPChar* pDeviceName );

SMP_ERROR_CODE SMPGetDeviceName(IN const SMPChar* pConfigFilePath, OUT SMPChar** pDeviceName ) ;

/**
* This API is used to set any platform specific values. As of now this is used only for SHP to set the protocol handle value
* @return	SMP_ERROR_CODE
*			DERR_UNKNOWN_ERROR - unknown error.
*			DERR_NO_ERROR on success.
*
* @param [in] value - the platform specific value 
* @ingroup SMPStartUpUI
*
*/
SMP_ERROR_CODE SMPSetPlatformValue(IN SMPAny* platformValue) ;

// edward 2012.08.07 code fix for porting from D3 to linux
#if defined(_LINUX)
	void SMPCreateDirectoryStructure(IN const SMPChar* pPath );
#endif

// edward 2012.08.21 merge from D3
/**
	Addtional Feature
	Send Alive Packet only one time via All NICs
	add by jaekyung on 2012/05/25
*/
SMPUint SMPSendAliveTemporary ( SMPUint nProfileID );

#ifdef __cplusplus
	}
#endif

#endif // SMPSTARTUPUI_H

