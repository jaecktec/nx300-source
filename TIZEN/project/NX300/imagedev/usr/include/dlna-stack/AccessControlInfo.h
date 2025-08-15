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
  * @file		AceessControlInfo.h
  * @brief		Definition of the AccessControl Mechanism for a given CONTROL DEVICE
  * @author	Satish
  * @version	$1.0$
  */

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/


//#define ENABLE_ACL
#if defined(ENABLE_ACL) // praveen added 14th nov 2009

#ifndef _ACCESS_CONTROL_INFO_H_
#define _ACCESS_CONTROL_INFO_H_

#include "AccessControlDef.h"
#include "Xmldef.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


typedef SMPVoid(*SMPACLCallback )(SMPInt mesgType, SMPVoid* cookie, SMPVoid* userData) ;



// edward 2012.08.13 code fix for porting from D3 to linux
//class AccessControlInfo : SMPUncopyable {
class AccessControlInfo
{
private:

	SMPAclPermittedList pList; //List containing Permitted ACL Entries
	SMPAclDeniedList dList; //List containing Denied ACL Entries
	SMPAclWaitList wList;  //List containing Wait List 
	SMPAclMode ACL_Mode; // ACL_MODE_ALL_PERMIT, ACL_MODE_REJECT_AND_PERMIT or ACL_MODE_NO_NEW_CP_PERMIT, ACL_MODE_TURNOFF
	SMPACLCallback  CbkFunction; //Function to call the Application 
	SMPList* ACL_DeviceFilter; 
	SMPInt ACL_DeviceFilterCount; 
	SMPAclEventNotificationType *ACL_NotifyMesg;
	SMPInt nDevIndex ;
	 HSMPMutex hMutex ;

public:
	
	 AccessControlInfo(); //constructor 
	 //AccessControlInfo(IN SMPACLCallback fnCallback); //constructor 
	~AccessControlInfo(); //destructor

	/* This is used for basic validation for the ACL input values */
	SMPInt ValidateACLInput( const SMPString* mac_addr, const SMPString* ip_addr, const SMPString* dev_name  );
	
	/*
	This function allows a new entry to be added. Depending on the acl_type value, its put in the
	right list 
	*/
	
	SMPVoid ACLGetNewDeviceIndex( SMPInt*  pNewDeviceIdx );
	SMPBool ACLFindEntry( SMPAclType nAclType, const SMPString* pStrMAC ) ;
	SMPInt ACLAddEntry(SMPAclType acl_type, const SMPString* mac_addr, const SMPString* ip_addr, const SMPString* dev_name );
	SMPInt ACLDeleteEntry(SMPAclType acl_type, const SMPString* mac_addr, const SMPString* ip_addr, const SMPString* dev_name );
	SMPInt	ACLAddEntryWithOutLock(SMPAclType acl_type, const SMPString* mac_addr, const SMPString* ip_addr, const SMPString* dev_name );
	SMPInt ACLDeleteEntryWithOutLock(SMPAclType acl_type, const SMPString* mac_addr, const SMPString* ip_addr, const SMPString* dev_name );

	SMPInt ACLSwapEntry(SMPAclType acl_type, const SMPString* mac_addr, const SMPString* ip_addr, const SMPString* dev_name );

	//storing/retrieving ACL Lists to File
	SMPInt ACLSavetoFile(const SMPString* acl_conf_path);
	SMPInt ACLLoadFromFile(const SMPString* acl_conf_path);

	//Update Mode Value 
	SMPInt AclSetMode(SMPAclMode acl_mode); //default all CPs are permitted
	SMPAclMode AclGetMode(SMPVoid); 

	//Get Entries of a given type 
	SMPInt ACLGetEntries(SMPAclType acl_type,SMPInt* entry_num, SMPAppList** entry);

	SMPInt ACLAddDevNameFilterRule(const SMPString* pPattern, const SMPInt b_include, const SMPString* pRejectChars);
	SMPInt ACLRemoveDevNameFilterRule( const SMPString* pattern, const SMPString* reject_chars);
	SMPInt ACLRemoveAllDevNameFilterRule( SMPVoid );
	SMPInt ACLGetDevNameFilterCount( SMPInt* nsFilterCount );
	SMPInt ACLGetDevNameFilterRule( SMPAppList** pDevNameFilters );
	SMPList* ACLGetDevNameFilterRuleList( SMPVoid );

	SMPInt ACLGetEntryByIP(IN SMPAclType acl_type,IN const SMPChar* keyIPAddr, OUT SMPAppList** entryResponse);
//	SMPInt ACLGetEntryByDevName(IN SMPAclType acl_type,IN const SMPString* keyDevName, OUT SMPAclEntry** entryResponse);
//	SMPInt ACLGetEntryByMac(IN SMPAclType acl_type,IN const SMPString* keyMacAddr, OUT SMPAclEntry** entry);
	
//	SMPInt ACLSearchEntryByIP(IN SMPAclType acl_type,IN const SMPString* keyIPAddr);
//	SMPInt ACLSearchEntryByDevName(IN SMPAclType acl_type,IN const SMPString* keyDevName);
//	SMPInt ACLSearchEntryByMac(IN SMPAclType acl_type,IN const SMPString* keyMacAddr);

	SMPAclEventNotificationType* ACLGetEventNotificationType() ;

	SMPVoid TerminateACL();

};
//AccessControl Class 

#endif 

#endif // ENABLE_ACL

