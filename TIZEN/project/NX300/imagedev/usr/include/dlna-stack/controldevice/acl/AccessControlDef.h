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
* @file		AceessControlDef.h
* @brief		Definition of the key items that Access Control Mechanism USES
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

#ifndef ACCESS_CONTROL_DEF_H
#define ACCESS_CONTROL_DEF_H


#include "SMPAppList.h"
#include "BasicPAL.h"

#define UPNP_ACL_DEV_NAME_STR_LEN 31
typedef SMPList* SMPAclPermittedList;
typedef SMPList* SMPAclDeniedList;
typedef SMPList* SMPAclWaitList;

typedef enum 
{
	UPNP_ACL_P = 0, //Permitted
	UPNP_ACL_D,  //Denied 
	UPNP_ACL_W, 
	UPNP_ACL_UNKNOWN//WaitList
} SMPAclType ;

typedef enum 
{
	ACL_MODE_ALL_PERMIT=0, //Permit all CP
	ACL_MODE_NO_NEW_CP_PERMIT, //Not USed ??
	ACL_MODE_REJECT_AND_PERMIT, //Reject and then allow [depends on application callback],
	ACL_MODE_TURNOFF, //TURNOFF
	ACL_MODE_UNKNOWN //UNKNOWN initial Value
} SMPAclMode;


typedef struct 
{
	SMPString *ip_addr;
	SMPString *mac_addr;
	SMPString *device_name;
} SMPAclEntry;

#define SMP_ACL_UNKNOWNDEVICE_STRING _T("unknown device ")

typedef struct 
{
	SMPString * PATTERN;
	SMPInt b_include;
	SMPString * reject_chars;
} SMPAclDeviceNameFilter;



typedef enum 
{
	SMP_ACL_EVENT_ADD_CP=0,
	SMP_ACL_EVENT_MOD_CP_IP_ADDR,
	SMP_ACL_EVENT_MOD_CP_DEV_NAME
}SMPAclEventType;

typedef struct 
{
	SMPAclEventType event;
	SMPAclType acl_type;
	SMPString *ip_addr;
	SMPString *mac_addr;
	SMPString *device_name;
}SMPAclEventNotificationType;

#endif

