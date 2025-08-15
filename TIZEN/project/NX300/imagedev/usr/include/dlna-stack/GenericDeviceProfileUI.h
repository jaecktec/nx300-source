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
* @file		GenericDeviceProfileUI.h
* @brief		This file has class declaration, defines and typedefs of GenericDeviceProfileUI.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef _GenericDeviceProfileUI_H
#define _GenericDeviceProfileUI_H

/* Header files included */
#include "GenericDeviceProfile.h"

/**
  * @brief GenericDeviceProfileUI Class
  *
  * This class manages the Media Renderer control point UI functionalities.
  */
class GenericDeviceProfileUI
{

/* Constructors and destructors */
public :

    	/**
	  * GenericDeviceProfileUI Constructor
	  *
	  * @return		None
	  *
	  * @see		~GenericDeviceProfileUI ( )
	  *
	  * @remark	None
	  *
	  * @ingroup GenericDeviceProfileUI
	  *
	  */
	GenericDeviceProfileUI ( SMPVoid );

    	/**
	  * GenericDeviceProfileUI Destructor
	  *
	  * @return		None
	  *
	  * @see		GenericDeviceProfileUI ( )
	  *
	  * @remark	None
	  *
	  * @ingroup GenericDeviceProfileUI
	  *
	  */
	~GenericDeviceProfileUI ( SMPVoid );

/* Public member functions for handling GenericDeviceProfile action. */
public :

    	/**
	  * This is a function to initialize the GenericDeviceProfileUI
	  *
	  * @param	pGenericDeviceProfile
	  *				[inconst] GenericDeviceProfile instace for the given GenericDeviceProfileUI to send differnt GenericDeviceProfile requests
	  *
	  * @return		None
	  *
	  * @see		SMPGenericDeviceProfileTerminate ( )
	  *
	  * @remark	None
	  *
	  * @ingroup GenericDeviceProfileUI
	  *
	  */
	SMPVoid SMPGenericDeviceProfileInit ( GenericDeviceProfile* pGenericDeviceProfile );

	/**
	  * This is a function to terminate the GenericDeviceProfileUI
	  *
	  * @return
	  *
	  * @see		SMPGenericDeviceProfileInit ( )
	  *
	  * @remark	None
	  *
	  * @ingroup GenericDeviceProfileUI
	  *
	  */
	SMPVoid SMPGenericDeviceProfileTerminate ( SMPVoid );

    	/**
  	  * This function will get the renderer device information list which are all available in the network.
  	  *
  	  * @param	nID
  	  *					[IN] ID for the given command. Application can map this with the command response.
  	  *
  	  * @return		This function returns error code.\n
  	  *					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
  	  *					DERR_NO_ERROR			- No errors\n
  	  *
  	  * @see		GenericDeviceProfileGetDeviceInfo ( ), CommandResponseCallback
  	  *
  	  * @remark  Response will be returned with CommandResponseCallback callback function.
  	  *
  	  * @ingroup GenericDeviceProfileUI
  	  *
  	  */
	SMP_ERROR_CODE GDPSendActionResponse (	SMPInt		nActionID,
																	SMPInt		nResponseHTTPCode,
																	SMPAppList* pResponseList );

    	/**
  	  * This function will get the renderer device information list which are all available in the network.
  	  *
  	  * @param	nID
  	  *					[IN] ID for the given command. Application can map this with the command response.
  	  *
  	  * @return		This function returns error code.\n
  	  *					DERR_OUT_OF_MEMORY	- Memory is not available for allocating memory\n
  	  *					DERR_NO_ERROR			- No errors\n
  	  *
  	  * @see		GenericDeviceProfileGetDeviceInfo ( ), CommandResponseCallback
  	  *
  	  * @remark  Response will be returned with CommandResponseCallback callback function.
  	  *
  	  * @ingroup GenericDeviceProfileUI
  	  *
  	  */
	SMP_ERROR_CODE GDPSendEventNotification ( const SMPChar* pServiceType, const SMPChar* pStateVariableName, SMPChar* pStateVariableVal );

	SMP_ERROR_CODE GDPSendMultipleEventNotification ( SMPAppList* pEventList );
	
	SMP_ERROR_CODE GDPSendMulticastEventNotification ( SMPAppList* pEventList );


	SMPChar* GetDescFieldValue(SMPChar* pTagName);
	SMPUint GDPSetStateVariableModerated(const SMPChar* pServiceType,
											const SMPChar* pStateVarName,
											SMPInt pStateVarValue);

	SMPChar* GetDescFieldValue(SMPChar* pServiceName, SMPChar* pTagName);
	SMPChar* GDPGetFriendlyName();
	SMPInt GDPSetFriendlyName(SMPChar* pFriendlyName);
	SMPChar* GDPGetDeviceUDN();
	SMPInt GDPSetDeviceUDN(SMPChar* pDeviceUDN);

	SMPChar* GetStateVariableValue( const SMPChar* pServiceType, const SMPChar* pStateVariableName );
	
	/**
	* This function will get icon list of the device.
	*
	* @return	This function returns icon list
	*
	* @ingroup GenericDeviceProfileUI
	*
	*/
	SMPList* GDPGetIconList();

	SMPList* GDPGetServiceInfoList();
	
	SMPList* GDPGetStateVarInfoList(const SMPChar *pServiceType);

	SMPVoid GDPSendByeByeAndAlive( SMPVoid );

	//ACL
	#if defined(ENABLE_ACL) //ENABLE_ACL
	SMPInt GDPACLInitialize( );
	SMPInt GDPACLTerminate();

	SMPInt GDPACLAddEntry(SMPInt acl_type,SMPChar*mac_addr,SMPChar*ip_addr, SMPChar* dev_name);
	SMPInt GDPACLDelEntry(SMPInt acl_type,SMPChar*mac_addr,SMPChar*ip_addr, SMPChar* dev_name);
	SMPInt GDPACLSwpEntry(SMPInt acl_type,SMPChar*mac_addr,SMPChar*ip_addr, SMPChar* dev_name);

	SMPInt GDPACLAddDevNameFilterRule( SMPChar* pattern , SMPInt b_include, SMPChar* reject_chars );
	SMPInt GDPACLRemoveDevNameFilterRule( SMPChar* pattern , SMPChar* reject_chars);
	SMPInt GDPACLRemoveAllDevNameFilterRule(  SMPVoid );
	SMPInt GDPACLGetDevNameFilterCount( SMPInt* nFilterCount );
	SMPInt GDPACLGetDevNameFilterRule( SMPResponse* pDevNameFilters );
	
	
	SMPInt GDPACLSaveToFile(SMPChar*  acl_conf_path);
	SMPInt GDPACLLoadFromFile(SMPChar*  acl_conf_path);

	SMPInt GDPACLSetMode(SMPInt acl_mode);
	SMPInt GDPACLGetMode(SMPInt*acl_mode);
	SMPInt GDPACLGetEntries(SMPInt acl_type,SMPInt *entry_num,SMPResponse *entry);
	SMPInt GDPACLGetEntryByIP(IN SMPInt acl_type,IN const SMPChar* keyIPAddr, OUT SMPResponse* entryResponse);
	#endif

// edward 2012.08.21 merge from D3
/**
	Addtional Feature
	Send Alive Packet only one time via All NICs
	add by jaekyung on 2012/05/25
*/
	SMPVoid GDPSendAliveTemporary( SMPVoid );
public:
	GenericDeviceProfile* mpMyGenericDeviceProfile;

};

#endif

