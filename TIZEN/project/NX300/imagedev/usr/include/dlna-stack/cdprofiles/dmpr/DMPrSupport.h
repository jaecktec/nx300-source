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
* A set of helper functions which allow the developer to extract parameters
* from the input arguments of the callback requests functions.
*
* @file         DMPrSupport.h
* @author    Jithu Arun Sreedhar (jithuarun.s@samsung.com)
* @version   $1.0$
*/

#ifndef DMPRSUPPORT_H
#define DMPRSUPPORT_H

#include "SMPGenericCommon.h"
#include "SMPString.h"

/* Service Name */
#define PRINT_SERVICE 				_T("urn:schemas-upnp-org:service:PrintEnhanced")
#define PRINT_SERVICE_FULL_NAME		_T("urn:schemas-upnp-org:service:PrintEnhanced:1")   //WSYOON 090805

/* Action Names */
#define CREATE_JOB 					_T("CreateJob")
#define CREATE_JOB_V2 				_T("CreateJobV2")
#define CREATE_URI_JOB 				_T("CreateURIJob")
#define CANCEL_JOB 					_T("CancelJob")
#define GET_JOB_ATTRIBUTES 			_T("GetJobAttributes")
#define GET_MARGINS 				_T("GetMargins")
#define GET_MEDIA_LIST 				_T("GetMediaList")
#define GET_PRINTER_ATTRIBUTES		_T("GetPrinterAttributes")
#define GET_PRINTER_ATTRIBUTES_V2	_T("GetPrinterAttributesV2")

/* Outgoing Attribute Names */
#define JOB_ID						_T("JobId")
#define JOB_ID_LIST					_T("JobIdList")
#define DATA_SINK 					_T("DataSink")
#define JOB_NAME					_T("JobName")
#define JOB_ORIGIN_USER				_T("JobOriginatingUserName")
#define JOB_SHEETS_DONE				_T("JobMediaSheetsCompleted")
#define PAGE_MARGINS				_T("PageMargins")
#define FULL_BLEED					_T("FullBleedSupported")
#define MEDIA_LIST					_T("MediaList")
#define PRINTER_STATE				_T("PrinterState")
#define STATE_REASONS				_T("PrinterStateReasons")
#define INTERNET_STATE				_T("InternetConnectState")
#define COMPLETE_LIST				_T("ContentCompleteList")
#define COMPLETION_STATE			_T("JobCompletionState")
#define JOB_END_STATE                 _T("JobEndState")
#define ABORT_REASON                _T("JobAbortReason")


#define SIZE_APPLIST (sizeof(SMPAppList))


#define NO_VAL                                      0
#define ATTRIBUTES_CREATE_JOB               1
#define ATTRIBUTES_CREATE_JOBV2             2
#define ATTRIBUTES_CREATE_JOB_URI           3
#define ATTRIBUTES_CANCEL_JOB               4
#define ATTRIBUTES_GET_JOB_ATTB             5
#define ATTRIBUTES_GET_MARGINS              6
#define ATTRIBUTES_GET_MEDIA_LIST           7
#define ATTRIBUTES_GET_PRINTER_ATTB     8
#define ATTRIBUTES_GET_PRINTER_ATTBv2   9


typedef struct
{
	SMPInt		valCode;
	SMPInt		noOfAttribs;
	const SMPChar*	pValAttribList[15];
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
} DMPrParameterLiSt;


typedef struct
{
	SMPChar*		pArgumentName;
	SMPChar*		pArgumentVal;
}SMPStArgument;


typedef struct
{
	SMPChar*	pServiceType;			/**<  Service Type  */
	SMPRequest	pStateVarList;			/**<  State variable List */
}SMPDMPrStateVarInfo;


/*********************************************************************************************************
*	 									HELPER FUNCTIONS FOR DMPr										 *
*********************************************************************************************************/

SMPStArgument* CreateArgument ( IN const SMPChar* pArgName, IN const SMPChar* pArgVal );

const SMPChar* getExceptionDesc (SMP_ERROR_CODE nErr );

SMPBool DMPrArgListAddItem ( SMPRequest pList, SMPVoid* pvListData );

SMPBool DMPrArgListFreeAllItem ( SMPRequest pList );

SMPBool DMPrStateVarContainerFreeAllItem ( SMPStateVarContainer pList );

SMPChar* GenerateErrorSOAPBody(IN SMPInt errorCode);

SMPChar* GenerateSOAPBody (IN SMPChar* servicetype, IN const SMPChar* actionname, IN SMPResponse pArgumentList );

SMPVoid DMPrFreestArgument ( SMPAny* pArgument );

#endif // DMPRSUPPORT_H

