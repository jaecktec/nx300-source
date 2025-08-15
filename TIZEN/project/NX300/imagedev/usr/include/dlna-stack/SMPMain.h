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
* @file	SMPMain.h
* @brief	Main header file that contains all the main intialization, setup and termination fucntions.
* @author	
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef _SMPMAIN_H_
#define _SMPMAIN_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "SMPAppList.h"
#include "SMPStructure.h"

/**
  * @defgroup SMPStartUpUI SMP Main APIs
  */

/**
* This API initializes the SMP. GUI should invoke this API to start the SMP stack. 
* After calling this API, the PAL and Utiliti component will be created.
* SMPGetNicList() function can be called before calling this API to get the avialble Network Interfaces
*
* @return	This function returns the SMP_ERROR_CODE enum value.
* @param	pConfigFilePath 
*				[IN] Configuration File Path having ports values and profile list.
* @remark	StartUpUI
* 
* @ingroup	SMPStartUpUI
*
* <p><b>Example: </b></p>
*
* @code
*
* void InitConsoleDLNA(eUIProfileType initType)
* {
*	SMPChar*  pConfigFilePath = "../../deployment/linux/User/DLNA/UPnPConfig.xml";
*	
*	if(isSMPStarted==0)
*   {
*		SMPInitializeSMP(pConfigFilePath);
*		isSMPStarted = 1; 
*	}
*
*	...
*
* }
*
* @endcode
*/
SMP_ERROR_CODE SMPInitializeSMP( IN const SMPChar * pConfigFilePath); 

/**
* This API terminate the SMP. GUI should invoke this API to Terminate  the SMP stack. 
* After calling this API, the PAL and Utiliti component will be terminated.
* 
* @return	None
* @remark	
* @ingroup	SMPStartUpUI
*
* <p><b>Example: </b></p>
*
* @code
*
* int TerminateConsoleDLNA()
* {
*		...
*		if(isSMPStarted) 
*			SMPTerminateSMP();
*		printf("Terminated SMP \n");
*
*	return 0;
* }
* @endcode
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
* This API Get the current running configuration for the given configuration parameter.
*
* @return	Configuration value if it exists
* @param	pName 
*				[IN] Configuration parameter name
*
* @remark	
* @ingroup	SMPStartUpUI
*
* <p><b>Example: </b></p>
*
* @code
*
* void InitConsoleDLNA(eUIProfileType initType)
* {
*	SMPChar*  pConfigFilePath = "../../deployment/linux/User/DLNA/UPnPConfig.xml";
*	
*	if(isSMPStarted==0)
*   {
*		SMPInitializeSMP(pConfigFilePath);
*		isSMPStarted = 1; 
*	}
*
*	...
*
*	if ( startedDMS == 0 )
*	{
*		DMSConfig* pConfig = NULL; 
*		...
*		pConfig->pMediaDBPath = (SMPChar*)SMPGetConfigurationMA("MEDIA-DB-FILEPATH"); 
*		...
* 	}
*	...
* }
* @endcode
*/
SMPChar* SMPGetConfigurationMA( IN const SMPChar* pName);


/**
* This API Set the current running configuration for the given configuration parameter.
*
* @return	None
* @param	pName 
*				[IN] Configuration parameter name
* @param	pValue 
*				[IN] Configuration value 
* @remark	StartUpUI
* @ingroup	SMPStartUpUI
*
* <p><b>Example: </b></p>
*
* @code
*
* SMPVoid SMPSetDefaultContainer(SMPInt nImage, SMPInt nAudio, SMPInt nVideo )
* {
*	int nBit = 1;
*	int nValue = 0;

*	if(nImage >= 1)
*	{
*		nValue = nValue | (nBit);
*	}

*	if(nAudio >= 1)
*	{
*		nValue = nValue | (nBit<<1);
*	}
*
*	if(nVideo >= 1)
*	{
*		nValue = nValue | (nBit<<2);
*	}
*
*	DMSAppString* pVal = new DMSAppString();
*	pVal->Add(nValue) ;
*
*	SMPSetConfiguration(_T("DefaultContainer"), (SMPChar*)pVal->ReadString());
*	delete pVal ;
*
* }
* @endcode
*/
SMPVoid SMPSetConfiguration( IN const SMPChar* pName , IN const SMPChar* pValue);


/**
* This API Get the description file path of the device or control point from configuration file (UPnPConfig.xml)
*
* @return   Description file path corresponding with the profile and the device type.
* @param	pConfigFilePath 
*				[IN] Path of the configuration file (UPnPConfig.xml)
* @param	pProfileType 
*				[IN] Type of the profile. It can be "Device" or "CP"
* @param	pDeviceType 
*				[IN] Type of the device such as "MediaServer:1" and "MediaRenderer:1"
* @remark	StartUpUI
* @ingroup	SMPStartUpUI
*
* <p><b>Example: </b></p>
*
* @code
*
* void StartDevice(eUIProfileType initType)
* {
*	SMPChar*  pConfigFilePath = "../../deployment/linux/User/DLNA/UPnPConfig.xml";
*		
*	...
*
*	if ( startedDMS == 0 )
*	{
*		DMSConfig* pConfig = NULL; 
*		...
*		SMPGetDescFilePathMA( pConfigFilePath, _T("ControlDevice"),_T("MediaServer:1"));
*		...
* 	}
*	...
* }
* @endcode
*
*/
SMPChar* SMPGetDescFilePathMA( IN SMPChar* pConfigFilePath, IN SMPChar* pProfileType , IN SMPChar* pDeviceType);


/**
* This API is used to set the friendly name of the UPnP device, when its not running.
* It should be called only after SMPInitializeSMP and before starting any other SMP Profiles.
* This function will change the Device description file information for the given friendly name.
* But this will not send the ALIVE and BYEBYE NOTIFY message.
*
* @return	SMP_ERROR_CODE
*			DERR_INVALID_PARAM - Invalid parameters.
*			DERR_DESC_FILE_READ_ONLY - File is readonly.
*			DERR_UNKNOWN_ERROR - unknown error.
*			DERR_NO_ERROR on success.
*
* @param	pConfigFilePath 
*				[IN] Configuration file path of the UPnP Device. (DeviceDescription.xml).
*				
* @param	pDeviceName
*				[IN] Name of the device to be set.
*
* @remark	Ex: SMPSetDeviceName(_T("./config/DMS/xml/DeviceDescription.xml"), _T("I am God. God is Great")) ; 
* @see		SMPInitializeSMP
* @ingroup	SMPStartUpUI
*
* <p><b>Example: </b></p>
*
* @code
*
* void StartDevice(eUIProfileType initType)
* {
*	SMPChar*  pConfigFilePath = "../../deployment/linux/User/DLNA/UPnPConfig.xml";
*		
*	...
*
*	if ( startedDMS == 0 )
*	{
*		DMSConfig* pConfig = NULL; 
*		...
*		SMPSetDeviceName( pConfigFilePath, _T("SMPMobile"));
*		...
* 	}
*	...
* }
* @endcode
*/
SMP_ERROR_CODE SMPSetDeviceName(IN const SMPChar* pConfigFilePath, IN const SMPChar* pDeviceName ) ;


/**
* This API is used to get the friendly name of the UPnP device.
* This method should be called only after SMPInitializeSMP is invoked.
*
* @return	SMP_ERROR_CODE
*			DERR_INVALID_PARAM - Invalid parameters.
*			DERR_DESC_FILE_READ_ONLY - File is readonly.
*			DERR_UNKNOWN_ERROR - unknown error.
*			DERR_NO_ERROR on success.
*
* @param	pConfigFilePath 
*				[IN] Configuration file path of the UPnP Device. (DeviceDescription.xml).
*			
* @param	pDeviceName
*				[OUT]Name of the device in the configuration file.
*
* @remark	Ex: SMPGetDeviceName(_T("./config/DMS/xml/DeviceDescription.xml"), &pName )
* @see		SMPInitializeSMP
* @ingroup	SMPStartUpUI
*
* <p><b>Example: </b></p>
*
* @code
*
* void StartDevice(eUIProfileType initType)
* {
*	SMPChar*  pConfigFilePath = "../../deployment/linux/User/DLNA/UPnPConfig.xml";
*		
*	...
*
*	if ( startedDMS == 0 )
*	{
*		DMSConfig* pConfig = NULL;
*		SMPChar* pDeviceName = NULL;
*		...
*		SMPGetDeviceName( pConfigFilePath, &pDeviceName));
*		UIPrint( pDeviceName );
*		...
* 	}
*	...
* }
* @endcode
*/
SMP_ERROR_CODE SMPGetDeviceName(IN const SMPChar* pConfigFilePath, OUT SMPChar** pDeviceName ) ;

/**
* This API is used to set any platform specific values. As of now this is used only for SHP to set the protocol handle value
*
* @return	SMP_ERROR_CODE
*			DERR_UNKNOWN_ERROR - unknown error.
*			DERR_NO_ERROR on success.
*
* @param	platformValue 
*				[IN] The platform specific value 
*
* @ingroup	SMPStartUpUI
*
*/
SMP_ERROR_CODE SMPSetPlatformValue( IN SMPAny* platformValue) ;


/** 
  * @brief This enum enumerates the value for the Network events Generated
  */
typedef enum
{
	SMP_NETWORK_INTERFACE_ADDED,			/**< New network interface has become available for the device */
	SMP_NETWORK_INTERFACE_REMOVED,			/**< A network interface has become unavailable to use for the device */
	SMP_NETWORK_INTERFACE_IPCHANGED			/**< IP address of a network interface being used by the device, has changed */
} SMPNetworkEventType;


/**
* @brief This callback is used to inform the Ui of any network interface changes that occur.
* 
* @param eNetworkEventType
*					[OUT] The Type of the network event that has occured
*
* @param pInterfaceName
*					[OUT] The Name of the interface associated with the event.
*
* @param pIPAddress
*					[OUT] IP address of the interface that generated the event.
*
* @ingroup SMPStartUpUI
*/
typedef SMPVoid(*SMPNetworkMonitorCallback )(OUT SMPNetworkEventType eNetworkEventType, OUT const SMPChar* pInterfaceName, OUT const SMPChar* pIPAddress ); 


/**
* This API is used to set application callback on network change events.
*
* @return	SMP_ERROR_CODE
*			DERR_NO_ERROR on success.
*
* @param	pApplicationNICCallback 
*				[IN] ApplicationNICCallback
*
* @ingroup	SMPStartUpUI
*
* <p><b>Example: </b></p>
*
* @code
*
* void pApplicationNICCallback (  SMPNetworkEventType eNetworkEventType, const SMPChar* pInterfaceName, const SMPChar* pIPAddress)
* {
*	...
* }
*
* 
* void InitConsoleDLNA(eUIProfileType initType)
* {
*	SMPChar*  pConfigFilePath = "../../deployment/linux/User/DLNA/UPnPConfig.xml";
*	
*	if(isSMPStarted==0)
*   {
*		SMPInitializeSMP(pConfigFilePath);
*		isSMPStarted = 1; 
*	}
*
*	SMPRegisterNetworkNotifyCallback ( pApplicationNICCallback );
*	...
*	
* }
*
* @endcode
*/
SMP_ERROR_CODE SMPRegisterNetworkNotifyCallback(IN SMPNetworkMonitorCallback pApplicationNICCallback );


/**
* This API is used to set application callback on network change events.
*
* @return	SMP_ERROR_CODE
*			DERR_NO_ERROR on success.
*
* @param	nLevel (DebugLevel type) 
*				[IN] nLevel
*
* @ingroup	SMPStartUpUI
*
* <p><b>Example: </b></p>
*
* @code
*
* 
* void InitConsoleDLNA(eUIProfileType initType)
* {
	
*
*	SMPSetDebugLevel ( SMP_INFO_LVELVEL );
*	...
*	
* }
*
* @endcode
*/
SMP_ERROR_CODE SMPSetDebugLevel(SMPInt nLevel) ;


/**
* This API Checks weather the given profile is running or not
* @return		Staus of the profile.
* @param [in] nProfileID :	profile id of the profile
* @remark	StartUpUI
* @ingroup SMPStartUpUI
*
*/
SMPBool SMPIsProfileRunning(SMPUint nProfileID) ;


#ifdef __cplusplus
	}
#endif


#endif

