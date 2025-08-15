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
* @file		SMPDVCPUI.h
* @brief	Doc Viewer CP API
* @author	Satish Verma  ( satish.verma@samsung.com )
* @version	$1.0$
*/

/**
  * 	   Author				ChangeDescription
  *   
  *  
  *  
  *  
  */



#ifndef SMPDVCP_UI_
#define SMPDVCP_UI_



#include "SMPDataType.h"
#include "SMPAppInterface.h"  /* added for SMP_ERROR_CODE */


typedef SMPAppList* SMPExceptionInfo;
typedef SMPAppList* SMPResponse;
typedef SMPAppList* SMPRequest;
typedef SMPAppList* SMPStateVarContainer;


/* Response Function LIST*/
typedef SMPVoid	(*  SMPDVCPGetDownloadingProgressResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPLoadDocumentResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPGetThumbResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPZoomResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPHandResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPNextResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPPreviousResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPGetPageNumberResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPPageJumpResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPGetCurrentDocumentStateResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPCloseDocumentResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;

typedef SMPVoid	(*  SMPDVCPGetDVWStateVariableResponseCallback )(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPGetDeviceInfoResponseCallback )	(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
typedef SMPVoid	(*  SMPDVCPGetDeviceListResponseCallback )(IN SMPInt nConnectionId, IN SMPInt nActionID, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;

typedef SMPVoid (*	SMPDVCPHandleExceptionCallback )(IN SMPInt nConnectionId, SMPExceptionInfo exceptionInfo) ;
typedef SMPVoid (*	SMPDVCPNotifyDVWStatusCallback )			(IN SMPInt nConnectionId, IN SMPChar *pUDN, IN SMPResponse CPResponse) ;
typedef SMPVoid (*	SMPDVCPDeviceInfoNotificationCallback)			(IN SMPInt nConnectionId, IN SMPChar *pUDN, IN SMPResponse CPResponse);
/* Response Function LIST*/


/* Response Function LIST*/
typedef struct stSMPDVCPInit
{
	SMPDVCPGetDownloadingProgressResponseCallback	fnGetDownloadingProgress; 
	SMPDVCPLoadDocumentResponseCallback			    fnLoadDocument; 
	SMPDVCPGetThumbResponseCallback					fnThumb; 
	SMPDVCPZoomResponseCallback						fnZoom; 
	SMPDVCPHandResponseCallback						fnHand; 
	SMPDVCPNextResponseCallback						fnNext; 
	SMPDVCPPreviousResponseCallback					fnPrevious; 
	SMPDVCPGetPageNumberResponseCallback			fnGetPageNumber; 
	SMPDVCPPageJumpResponseCallback					fnPageJump; 
	SMPDVCPGetCurrentDocumentStateResponseCallback	fnGetCurrentDocumentState; 
	SMPDVCPCloseDocumentResponseCallback			fnCloseDocument; 
	SMPDVCPGetDVWStateVariableResponseCallback		fnGetDVWStateVariableResponse;
	SMPDVCPGetDeviceInfoResponseCallback  fnGetDeviceInfoResponse ;
	SMPDVCPGetDeviceListResponseCallback  fnGetDeviceListResponse ;
	SMPDVCPHandleExceptionCallback					fnHandleException;
	SMPDVCPNotifyDVWStatusCallback					fnNotifyDVWStatus; //Event
	SMPDVCPDeviceInfoNotificationCallback 			fnDeviceInfoNotification; //Event
}SMP_DVCP_INIT_T;
/* Response Function LIST*/






/*Request Functions List Begins [11 DV Functions + 4 SMP Functions]*/
SMP_ERROR_CODE SMPDVCPGetDownloadingProgress(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPLoadDocument(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPGetThumb(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPZoom(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPHand(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPNext(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPPrevious(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPGetPageNumber(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPPageJump(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPGetCurrentDocumentState(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);
SMP_ERROR_CODE SMPDVCPCloseDocument(IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN,  IN SMPRequest CPRequest);

SMP_ERROR_CODE SMPDVCPGetDVWDeviceInfo ( IN SMPInt nConnectionId, IN SMPChar *pUDN, OUT SMPResponse *pResponse);
SMP_ERROR_CODE SMPDVCPGetDVWDeviceList ( IN SMPInt nConnectionId, OUT SMPResponse *pResponse);
SMP_ERROR_CODE SMPDVCPGetDVWStateVariable (IN SMPInt nConnectionId, IN SMPInt nActionID, IN SMPChar *pUDN, IN SMPRequest CPRequest, OUT SMPResponse *CPResponse) ;
SMP_ERROR_CODE SMPDVCPRescanNetwork  ( IN SMPInt  nConnectionId   );
/*Request Functions List Ends*/


/*Initialization and Control Functions*/
SMP_ERROR_CODE SMPDVCPInitialize (SMP_DVCP_INIT_T* stSMPDMPrInit, OUT SMPInt* pnConnectionId, SMPChar* pDeviceDescripPath);
SMP_ERROR_CODE SMPDVCPTerminate(IN SMPInt nConnectionID);
SMP_ERROR_CODE SMPDVCPStart(IN SMPInt nConnectionID);
SMP_ERROR_CODE SMPDVCPStop(IN SMPInt nConnectionID);
SMPBool  SMPDVCPRegisterCallbacks(SMP_DVCP_INIT_T *stPrCPInit);
SMPBool  SMPDVCPDeregisterCallbacks( SMPVoid); 
/*Initialization and Control Functions*/

#endif

