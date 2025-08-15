/*
* Copyright (c) 2008 TN R&D center, Samsung Electronics, Inc.
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*/

/**
*/

#ifndef DMS_SUPPORT_H
#define DMS_SUPPORT_H

#include "SMPGenericCommon.h"
#include "SMPString.h"

class SMPList;


/* Service Name */
#define  CDS_SERVICESTRING	_T("urn:schemas-upnp-org:service:ContentDirectory")
#define  CMS_SERVICESTRING 	_T("urn:schemas-upnp-org:service:ConnectionManager")


/*********************************************************************************************************
*	 									Support FUNCTIONS FOR implementing the DMS Profile										 *
*********************************************************************************************************/

stArgument* DMSCreateArgument ( IN const SMPChar* pArgName, IN SMPChar* pArgVal );

SMPBool DMSArgListAddItem ( SMPRequest pList, SMPVoid* pvListData );

SMPBool DMSArgListFreeAllItem ( SMPRequest pList );

//SMPBool DMSStateVarContainerFreeAllItem ( SMPStateVarContainer pList );

SMPString* DMSGenerateErrorSOAPBody(IN SMPInt errorCode, IN const SMPString* pServiceType);

SMPVoid DMSFreestArgument ( SMPAny* pArgument );

SMPString* DMSConstructSOAPBody(IN SMPString* pServiceType,IN SMPString* pActionName,IN SMPList* pArgOut);

#endif // DMSSUPPORT_H

