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
* @file		PMRSupport.h
* @brief		
* @author	
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef PMRSUPPORT_H
#define PMRSUPPORT_H

#include "SMPGenericCommon.h"
#include "SMPString.h"

/* Service Name */
#define  PMR_SERVICETYPE 					_T("urn:samsung.com:service:MessageBoxService:1")

/* Action Names */
#define ADD_MESSAGE 						_T("AddMessage")

/* Outgoing Attribute Names */
#define MESSAGE_ID							_T("MessageID")
#define MESSAGE_TYPE						_T("MessageType")
#define MESSAGE								_T("Message")

#define SIZE_APPLIST (sizeof(SMPAppList))

#define NO_VAL                                       0
#define ATTRIBUTES_ADD_MESSAGE			             1

typedef struct
{
	SMPInt		valCode;
	SMPInt		noOfAttribs;
	const SMPChar *	pValAttribList[15];
} stValInfo ;


typedef struct
{
	SMPInt nCode;
	const SMPChar* strErr;
} DMError;

typedef struct
{
	SMPInt nCode;
	SMPChar* strErr;
} DMRParameterLiSt;


typedef struct
{
	SMPChar*		pArgumentName;
	SMPChar*		pArgumentVal;
}SMPStArgument;


typedef struct
{
	SMPChar*	pServiceType;			/**<  Service Type  */
	SMPRequest	pStateVarList;			/**<  State variable List */
}SMPDMRStateVarInfo;


/*********************************************************************************************************
*	 									HELPER FUNCTIONS FOR DMR										 *
*********************************************************************************************************/

SMPStArgument* PMRCreateArgument ( IN const SMPChar* pArgName, IN SMPChar* pArgVal );

const SMPChar* PMRgetExceptionDesc (SMP_ERROR_CODE nErr );

SMPBool PMRArgListAddItem ( SMPRequest pList, SMPVoid* pvListData );

SMPBool PMRArgListFreeAllItem ( SMPRequest pList );

SMPBool PMRStateVarContainerFreeAllItem ( SMPStateVarContainer pList );

SMPChar* PMRGenerateErrorSOAPBody(IN SMPInt errorCode);

SMPChar* PMRGenerateSOAPBody (IN const SMPChar* servicetype, IN const SMPChar* actionname);

SMPVoid PMRFreestArgument ( SMPAny* pArgument );

#endif // DMRSUPPORT_H

