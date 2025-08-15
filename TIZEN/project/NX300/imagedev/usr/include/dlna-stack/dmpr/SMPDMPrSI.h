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
* A set of helper functions which allow the developer to extract parameters 
* from the input arguments of the callback requests functions.
*
* @file		SMPDMPrSI.h
* @brief	This file contains the functions to be used by the PSS to start the DMPr Stack
* @author	Jithu Arun Sreedhar (jithuarun.s@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/



#ifndef __SMPDMPRSI_H
#define __SMPDMPRSI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"  

/**
  * @defgroup SMPDMPrSI DMPr API Functions
  */

/**
  * @brief This callback will be invoked when a CreateJob action has been recieved by the SMP DMPr layer.  
  * This is implemented by the PSS.
  * @param nConnectionId
  *					[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *					[IN] Action id for the particular action invocation.
  * @param pServiceType
  *					[IN] Service Type of the action.
  * @param devRequest
  * 				[IN] The list of argument for the action.
  * @return None
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p> See example for SMPDMPrResponseCreateJob
  */
typedef SMPVoid (*SMPDMPrCreateJobCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPChar* pServiceType, IN SMPRequest devRequest);

/**
  * @brief This callback will be invoked when a CreateURIJob action has been recieved by the SMP DMPr layer. 
  * This is implemented by the PSS.
  * @param nConnectionId
  *					[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *					[IN] Action id for the particular action invocation.
  * @param pServiceType 
  *					[IN] Service Type of the action.
  * @param devRequest
  *					[IN] The list of argument for the action.
  * @return None
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p> See example for SMPDMPrResponseCreateURIJob
  */
typedef SMPVoid (*SMPDMPrCreateURIJobCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPChar* pServiceType, IN SMPRequest devRequest);

/**
  * @brief This callback will be invoked when a CancelJob action has been recieved by the SMP DMPr layer. 
  * This is implemented by the PSS.
  * @param nConnectionId
  *					[IN] Connection id of the DMPr profile.
  * @param ActionId
  *					[IN] Action id for the particular action invocation.
  * @param pServiceType
  *					[IN] Service Type of the action.
  * @param devRequest
  *					[IN] The list of argument for the action.
  * @return None
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p> See example for SMPDMPrResponseCancelJob
  */
typedef SMPVoid  (*SMPDMPrCancelJobCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPChar* pServiceType, IN SMPRequest devRequest);

/**
  * @brief This callback will be invoked when a GetJobAttributes action has been recieved by the SMP DMPr layer. 
  * This is implemented by the PSS.
  * @param nConnectionId 
  *					[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *					[IN] Action id for the particular action invocation.
  * @param pServiceType
  *					[IN] Service Type of the action.
  * @param devRequest  
  *					[IN] The list of argument for the action.
  * @return None
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p> See example for SMPDMPrResponseGetJobAttributes
  */
typedef SMPVoid  (*SMPDMPrGetJobAttributesCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPChar* pServiceType, IN SMPRequest devRequest);

/**
  * @brief This callback will be invoked when a GetMargins action has been recieved by the SMP DMPr layer.
  * This is implemented by the PSS.
  * @param nConnectionId
  *					[IN] Connection id of the DMPr profile.
  * @param ActionId
  *					[IN] Action id for the particular action invocation.
  * @param pServiceType
  *					[IN] Service Type of the action.
  * @param devRequest
  *					[IN] The list of argument for the action.
  * @return None
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p> See example for SMPDMPrResponseGetMargins
  */
typedef SMPVoid  (*SMPDMPrGetMarginsCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPChar* pServiceType, IN SMPRequest devRequest);

/**
  * @brief This callback will be invoked when a GetMediaList action has been recieved by the SMP DMPr layer.
  * This is implemented by the PSS.
  *
  * @param nConnectionId
  *					[IN] Connection id of the DMPr profile.
  * @param ActionId
  *					[IN] Action id for the particular action invocation.
  * @param pServiceType
  *					[IN] Service Type of the action.
  * @param devRequest
  *					[IN] The list of argument for the action.
  * @return None
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p> See example for SMPDMPrResponseGetMediaList
  */
typedef SMPVoid  (*SMPDMPrGetMediaListCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPChar* pServiceType, IN SMPRequest devRequest);

/**
  * @brief This callback will be invoked when a GetPrinterAttributes/GetPrinterAttributesV2 action has been recieved by the SMP DMPr layer.
  * This is implemented by the PSS.
  * @param nConnectionId
  *					[IN] Connection id of the DMPr profile.
  * @param ActionId
  *					[IN] Action id for the particular action invocation.
  * @param pServiceType
  *					[IN] Service Type of the action.
  * @param devRequest
  *					[IN] The list of argument for the action.
  * @return None
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p> See example for SMPDMPrResponseGetPrinterAttributes
  */
typedef SMPVoid  (*SMPDMPrGetPrinterAttributesCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPChar* pServiceType, IN SMPRequest devRequest);

/**
  * @brief This callback will be invoked when a exception is generated by the SMP DMPr layer.
  * This is implemented by the PSS.
  * @param pCpResponse 
  *					[IN] Exception info generated by the stack.
  * @param nConnectionId
  *					[IN] Connection id of the DMPr profile.
  * @return None
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p>
  *
  * @code
  * 
  * // This function is the registered callback-function which is registered with the GUI Application during the SMPDMPRInitialize() call.
  * // It is called when the DMPR requests the "HandleException" with the fnHandleException pointer.
  * void PSSHandleException( SMPAppList* pCpResponse, SMPInt nConnectionID)
  * { 
  *		SMPChar* exceptionName = NULL;
  *		...
  *		HSmpDMPrGetValueOfExceptionName(pCpResponse, &exceptionName)	  
  *		//Code to Handle the Exception
  *	}
  *
  * @endcode
  */
typedef SMPVoid  (*SMPDMPrHandleExceptionCallback)(SMPAppList* pCpResponse, SMPInt nConnectionID);


/**
  * @brief This structure is used to set the callbacks used by the SMP DMPr stack.
  * @ingroup SMPDMPrSI
  */
typedef struct {
	SMPDMPrCreateJobCallback				fnCreateJob;			/**< CreateJob Action Callback */
	SMPDMPrCreateURIJobCallback				fnCreateURIJob;			/**< CreateURIJob Action Callback */
	SMPDMPrCancelJobCallback				fnCancelJob;			/**< CancelJob Action Callback */
	SMPDMPrGetJobAttributesCallback			fnGetJobAttribute;		/**< GetJobAttributes Action Callback */
	SMPDMPrGetMarginsCallback				fnGetMargins;			/**< GetMargins Action Callback */
	SMPDMPrGetMediaListCallback				fnGetMediaList;			/**< GetMediaList Action Callback */
	SMPDMPrGetPrinterAttributesCallback	    fnGetPrinterAtrributes;	/**< GetPrinterAttributes Action Callback */
	SMPDMPrHandleExceptionCallback			fnHandleException;		/**< Exception Callback */
} SMP_DMPr_INIT_T;


/**
  * @brief This enum defines the various errors generated by the SMP DMPr stack.
  * @ingroup SMPDMPrSI
  */
typedef enum {
         SMP_DMPR_COMMANDVALIDATION_ERROR = 402,
         SMP_DMPR_NOERROR,
         SMP_DMPR_ERROR_NOT_FOUND = 716,
         SMP_DMPR_DOCUMENT_FORMAT_NOT_SUPPORTED = 720,
         SMP_DMPR_ATTRIBUTES_OR_VALUE_NOT_SUPPORTED = 721,
         SMP_DMPR_CONFLICTING_ATTRIBUTES_ERROR = 724,
         SMP_DMPR_INTERNAL_ERROR = 760, 
         SMP_DMPR_TEMPORARY_ERROR = 765,
         //OTHER ERROR CONDITIONS CAN BE DEFINED BY THE PRINTER DIVISION 
         //to RESPOND TO ACTIONS INVOKED BY DMPR
} SMP_DMPR_ERROR_CODE;




/********************************************************
*      Event Notification Functions (PSS-->DMPr)        *
********************************************************/

/**
  * This function notifies the DMPr stack the status of the Printer Subsystem.
  * @param nConnectionId 
  *					[IN] Connection id of the DMPr profile.
  * @param pStateVariableVal 
  *					[IN] Updated value of the PrinterStatus variable.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * char* printerStatus = NULL;
  *
  * // if Printer is stopped, it should notify the status to the DMPR with "stopped"
  * printerStatus= "stopped";
  * // Set the connection Id which comes from the DMPR stack when "SMPDMPRInitialize" API is called.
  * nConnectionId = conId;
  *
  * SMPNotifyPrinterState(nConnectionId, pState);
  *
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrUpdatePrinterStatusValue(SMPInt nConnectionId, SMPChar *pStateVariableVal);

/**
  * This function notifies the stack the reason for the status of the Printer Subsystem. 
  * @param nConnectionId 
  *					[IN] Connection id of the DMPr profile.
  * @param pStateVariableVal 
  *					[IN] Updated value of the PrinterStateReasons variable. Possible Vales : None, Media-jam,
  *										Paused, door-open, media-low, media-empty, marker-supply-low, marker-supply-empty etc.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * char* printerStatusReason = NULL;
  *
  * ...
  * // Get the information for the printer status. 
  * // if the printer is in jammed-state,
  * printerStatusReason = "door-jammed";
  * // Set the connection Id which comes from the DMPR stack when "SMPDMPRInitialize" API is called.
  * nConnectionId = conId;
  *
  * SMPNotifyPrinterState(nConnectionID, printerStatusReason);
  *
  * ...
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrUpdatePrinterStateReasonsValue(SMPInt nConnectionId,  SMPChar *pStateVariableVal);

/**
  * This function notifies the stack the value of JobIdList (csv list of all active and queued jobs). 
  * @param nConnectionId 
  *					[IN] Connection id of the DMPr profile.
  * @param pStateVariableVal 
  *					[IN] Updated value of the JobIDList variable.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * char* jobIDList = NULL;
  *
  * ...
  *
  * // If job ID-list is changed and current job ID list include 1, 2, 5, and 7, PSS notify the list..
  *
  * jobIDList = "1,2,5,7";
  *
  * // Set the connection Id which comes from the DMPR stack when "SMPDMPRInitialize" API is called.
  *
  * nConnectionId = conId;
  *
  * SMPNotifyJobIdList(nConnectionId, jobIDList);
  *
  * ...
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrUpdateJobIdListValue(SMPInt nConnectionId,  SMPChar *pStateVariableVal);

/**
  * This function notifies the stack the value of ContentCompleteList. 
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @param pStateVariableVal 
  *				[IN] Updated value of the ContentCompleteList variable.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * char* completedJobIdList = NULL;
  * ...
  *
  * // When the content is completed for specific job, it should notify to the DMPR
  * // If complted job id is 4 and pre-completed job IDs are 1, 2.
  * completedJobIdList = "1,2,4" 
  *
  * // Set the connection Id which comes from the DMPR stack when "SMPDMPRInitialize" API is called.
  * nConnectionId = conId;
  *
  * SMPNotifyJobIdList(nConnectionId, completedJobIdList);
  *
  * ...
  *
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrUpdateContentCompleteListValue(SMPInt nConnectionId, SMPChar *pStateVariableVal);

/**
  * This function notifies the stack the status of the info of the last job that was removed from the JobIDList.
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @param JobId 
  *				[IN] Id of the particular job.
  * @param JobName
  *				[IN] Name of the particular job.
  * @param JobOriginatingUserName
  *				[IN] User who created the particular job.
  * @param JobMediaSheetsCompleted
  *				[IN] No of Sheets that have been printed.
  * @param JobCompletionState
  *				[IN] State of the job on completion.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI 
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * char* jobID = NULL;
  * char* jobName = NULL;
  * char* jobUserName = NULL;
  * char* jobSheetsCompleted = NULL;
  * char* jobCompletionState = NULL;
  *
  * // if the job whose JobId is 10 is ended, it should notify to the DMPR. 
  * jobID = "10";
  * // Get th correspondig JobName, JobUserName, JobMediaSheetsCompleted, and JobCompletionState and set the argument valuse.
  * jobName = "PPT_PRINT";
  * jobUserName = "Satish";
  * jobSheetsCompleted = "6";
  * jobCompletionState = "successful";
  * // Set the connection Id which comes from the DMPR stack when "SMPDMPRInitialize" API is called.
  * nConnectionId = conId;
  *
  * SMPNotifyJobEndState(nConnectionId, jobID, jobName, jobUserName, jobSheetsCompleted, jobCompletionState);
  *
  * ...
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrUpdateJobEndStateValue(SMPInt nConnectionId, IN SMPChar* JobId, IN SMPChar* JobName, IN SMPChar* JobOriginatingUserName , IN SMPChar*JobMediaSheetsCompleted,IN  SMPChar* JobCompletionState);

/**
  * This function notifies the stack the status of the number of media sheets completed.
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @param JobId
  *				[IN] Id of the particular job.
  * @param JobMediaSheetsCompleted 
  *				[IN] No of Sheets that have been printed.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * char* jobID = NULL;
  * char* jobSheetsCompleted = NULL;
  *
  * ...
  *
  * // at max once per every 5 seconds, the PSS should notify the status
  * // if The number of media sheets completed for the job so far is 6 for the job-id is 11,
  * jobID = "10";
  * jobSheetsCompleted = "successful"; 
  *
  * // Set the connection Id which comes from the DMPR stack when "SMPDMPRInitialize" API is called.
  * nConnectionId = conId;
  *
  * SMPNotifyJobMediaSheetsCompleted(nConnectionId, jobID, jobSheetsCompleted);
  *
  * ...
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrUpdateJobMediaSheetsCompletedValue(SMPInt nConnectionId, IN SMPChar* JobId, IN SMPChar* JobMediaSheetsCompleted );

/**
  * This function notifies the stack the status of the most recently Aborted Job. 
  * @param nConnectionId
  *				[IN] Connection id of the DMPr profile.
  * @param JobId 
  *				[IN] Id of the particular job.
  * @param JobName 
  *				[IN] Name of the particular job.
  * @param JobOriginatingUserName
  *				[IN] User who created the particular job.
  * @param JobMediaSheetsCompleted 
  *				[IN] No of Sheets that have been printed.
  * @param JobAbortReason 
  *				[IN] Reason for aborting the Job.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  *		char* jobID = NULL;
  *		char* jobName = NULL;
  *		char* jobUserName = NULL;
  *		char* jobSheetsCompleted = NULL;
  *		char* jobAbortReason = NULL;
  *
  *		// if the job id "10" is aborted, get the corresponding information and set the argument valuse.
  *		jobID = "10";
  *		jobName = "PPT_PRINT";
  *		jobUserName = "Satish";
  *		jobSheetsCompleted = "5";
  *		jobAbortReason = "hardware-error";
  *
  *		// Set the connection Id which comes from the DMPR stack when "SMPDMPRInitialize" API is called.
  *		nConnectionId = conId;
  *
  *		SMPNotifyJobAbortState(nConnectionId, jobID, jobName, jobUserName, jobSheetsCompleted, jobCompletionState, jobAbortReason);
  *
  *		...
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrUpdateJobAbortStateValue(SMPInt nConnectionId,  IN SMPChar* JobId, IN SMPChar* JobName, IN SMPChar* JobOriginatingUserName , IN SMPChar*JobMediaSheetsCompleted, IN SMPChar* JobAbortReason);

/**
  * This function notifies the stack the status of the multiple evented variables.
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @param pStateContainer 
  *				[IN] Container of all the state variables.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
void UpdateAllStateVariabes( int nConnectionId )
{
	SMPStateVarContainer pStateContainer = NULL;
	
	SMChar* pJobAbortStateValue = NULL;
	SMPChar* pJobEndStateValue = NULL;
	SMPChar* pJobMediaSheetsCompletedValue = NULL;
	
	HSmpDMPrCreateStateVarContainer ( &pStateContainer );
	
	HSmpDMPrCreateJobAbortStateValue( "0" , "Default", "OwnUser", "0", "None", &pJobAbortStateValue );
	HSmpDMPrCreateJobEndStateValue ( "0" , "Default", "OwnUser", "0", "Complete", &pJobEndStateValue );
	HSmpDMPrCreateJobMediaSheetsCompletedValue ( "0", "0", &pJobMediaSheetsCompletedValue );

	HSmpDMPrSetValueOfStateVariable ( pStateContainer, "JobAbortState", pJobAbortStateValue );
	HSmpDMPrSetValueOfStateVariable ( pStateContainer, "JobEndState", pJobEndStateValue);
	HSmpDMPrSetValueOfStateVariable ( pStateContainer, "JobMediaSheetsCompleted", pJobMediaSheetsCompletedValue);
	
	SMPDMPrUpdateMultipleEventedVariableValues ( nConnectionId, pStateContainer );

	HSmpDMPrClearSMPStateVarContainer ( pStateContainer );

}
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrUpdateMultipleEventedVariableValues(IN SMPInt nConnectionId, IN SMPStateVarContainer  pStateContainer);




/*****************************************************
*      Action Response Functions (PSS-->DMPr)        *
*****************************************************/

/**
  * This function is called to send the response of a CreateJob action invocation. 
  * @param nConnectionId
  *				[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *				[IN] Action id assigned for the particular action invocation.
  * @param pServiceType
  *				[IN] Service type of the action.
  * @param JobId 
  *				[IN] Id for the particular job.
  * @param DocSinkURI 
  *				[IN] Uri where the document to be printed should be sent to.
  * @param ActionName 
  *				[IN] Name of the action ( CreateJob / CreateJobV2 ).
  * @param nErr 
  *				[IN] Error code for the particular action invocation.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI
  *
  * <p><b> Example: </b></p>
  *
  * @code
  *
  * // This function is the registered callback-function which is registered with the GUI Application during the SMPDMPRInitialize() call.
  * // It is called when the DMPR requests the createJob-action with the SMPCreateJobCallback pointer. 
  * void PSSCreateJob(int nConnectionId, int nActionId, SMPPRequest* devRequest)
  * {
  * 	char* ActionName = NULL; //mandatory in our implementation
  *		char* JobName = NULL;
  *	  	char* JobOriginatingUserName = NULL;
  *		char* DocumentFormat = NULL;
  *		char* Copies = NULL;
  *		char* Sides = NULL;
  *		char* NumberUp= NULL; 
  *		char* OrientationRequested = NULL;
  *		char* MediaSize = NULL;  
  *		char* MediaType = NULL;  
  *		char* PrintQuality = NULL;
  *		char* CriticalAttibutesList = NULL;
  *		char* DataSinkURI = NULL;
  *		char* JobId = NULL;
  *
  *		// Check whether the Action name is valid for the devRequest or not
  *		BOOL isValid = HSmpDMPRValidateCommand("CreateJob", devRequest);
  *
  *		if (isValid ==TRUE) 
  *		{
  *			//In the case of the action name is "CreateJob"
  *  		//extract parameters 
  * 		HSmpDMPRGetValueOfJobName(devRequest, &JobName);
  *			HSmpDMPRGetValueOfActionName(devRequest, &ActionName);
  *			HSmpDMPRGetValueOfJobOriginatingUserName(devRequest, &JobOriginatingUserName);
  *			HSmpDMPRGetValueOfDocumentFormat(devRequest, &DocumentFormat);
  *			HSmpDMPRGetValueOfCopies(devRequest, &Copies);
  *			HSmpDMPRGetValueOfSides(devRequest, &Sides);
  *			HSmpDMPRGetValueOfNumberUp(devRequest, &NumberUp);
  *			HSmpDMPRGetValueOfOrientationRequested(devRequest, &OrientationRequested);
  *			HSmpDMPRGetValueOfMediaSize(devRequest, &MediaSize);
  *			HSmpDMPRGetValueOfMediaType(devRequest, &MediaType);
  *			HSmpDMPRGetValueOfPrintQuality(devRequest, &PrintQuality);
  * 
  *			//create new job and set parameters JobId and DataSinkURI and set the isSuccessful boolean to the value of action success/failure
  *			...
  *			// check whether the job is created successfully or not, and set the "isSuccessful" value.
  *			if(isSuccessful)
  *			{
  *				//send response
  *				SMPDMPRResponseCreateJob(nConnectionId, nActionId,JobID,DataSinkURI,_T("CreateJob"), SMP_DMPR_NOERROR);
  *			}
  *			else
  *			{
  *				...
  *				// set the error-number and send the error response with the number
  *				SMPDMPRResponseCreateJob( nConnectionId, nActionId, NULL, NULL, _T("CreateJob"), SMP_DMPR_ERROR);
  *			}
  *		}
  *		else
  *		{
  *			isValid = HSmpDMPRValidateCommand("CreateJobV2", devRequest);
  *			if (isValid == TRUE) 
  *			{
  *				//In the case of the action name is "CreateJobV2"
  *				//extract parameters
  *				HSmpDMPRGetValueOfJobName(devRequest, &JobName);
  *				HSmpDMPRGetValueOfActionName(devRequest, &ActionName);
  *				HSmpDMPRGetValueOfJobOriginatingUserName(devRequest, &JobOriginatingUserName);
  *				HSmpDMPRGetValueOfDocumentFormat(devRequest, &DocumentFormat);
  *				HSmpDMPRGetValueOfCopies(devRequest, &Copies);
  *				HSmpDMPRGetValueOfSides(devRequest, &Sides);
  *				HSmpDMPRGetValueOfNumberUp(devRequest, &NumberUp);
  *				HSmpDMPRGetValueOfOrientationRequested(devRequest, &OrientationRequested);
  *				HSmpDMPRGetValueOfMediaSize(devRequest, &MediaSize);
  *				HSmpDMPRGetValueOfMediaType(devRequest, &MediaType);
  *				
  *				HSmpDMPRGetValueOfPrintQuality(devRequest, &PrintQuality);
  *				HSmpDMPRGetValueOfCriticalAttributesList(devRequest, &CriticalAttibutesList);
  *				
  *				//create new job and set parameters JobId and DataSinkURI
  *				// check whether the job is created successfully or not, and set the "isSuccessful" value.
  *				if(isSuccessful)
  *				{
  *					//send response
  *					SMPDMPRResponseCreateJob(nConnectionId, nActionId, JobID, DataSinkURI, _T("CreateJobV2"), SMP_DMPR_NOERROR);
  *				}
  *				else
  *				{
  *					...
  *					// set the error-number and send the error response with the number
  *					SMPDMPRResponseCreateJob(nConnectionId, nActionId, NULL, NULL, _T("CreateJobV2"), SMP_DMPR_ERROR);
  *				}
  *			}
  *			else
  *			{
  *				//neither CreateJob nor CreateJobV2, RETURN ERROR of type SMP_DMPR_ERROR_CODE 
  *				//send response
  *				SMPDMPRResponseCreateJob(nConnectionId, nActionId, NULL, ActionName, SMP_DMPR_COMMANDVALIDATION_ERROR); 
  *			}
  *		}
  *		// If the arguments comes from the request-callback is not needed any more, it should be released to prevent memory-leakages.
  *		// If you want to remain some retrieved values, please save it before releasing the arguments
  *		HSmpDMPRReleaseResources(devRequest);
  *
  * }
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrResponseCreateJob(IN SMPInt nConnectionId, IN SMPInt ActionId, IN SMPChar* pServiceType, IN SMPChar* JobId,IN SMPChar* DocSinkURI, IN SMPChar* ActionName, SMP_DMPR_ERROR_CODE nErr);

/**
  * This function is called to send the response of a CreateURIJob action invocation. 
  *
  * @param nConnectionId
  *				[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *				[IN] Action id assigned for the particular action invocation.
  * @param pServiceType
  *				[IN] Service type of the action.
  * @param JobId 
  *				[IN] Id for the particular job.
  * @param nErr 
  *				[IN] Error code for the particular action invocation.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b> Example: </b></p>
  *
  * @code
  *
  * // This function is the registered callback-function which is registered with the GUI Application during the SMPDMPRInitialize() call.
  * // It is called when the DMPR requests the createJob-action with the SMPCreateJobCallback pointer. 
  * void PSSCreateURIJob(int nConnectionId, int nActionId, SMPPRequest* devRequest)
  * {
  * 	char* ActionName = NULL; //mandatory in our implementation
  *		char* JobName = NULL;
  *	  	char* JobOriginatingUserName = NULL;
  *		char* DocumentFormat = NULL;
  *		char* Copies = NULL;
  *		char* Sides = NULL;
  *		char* NumberUp= NULL; 
  *		char* OrientationRequested = NULL;
  *		char* MediaSize = NULL;  
  *		char* MediaType = NULL;  
  *		char* PrintQuality = NULL;
  *		char* CriticalAttibutesList = NULL;
  *		char* DataSinkURI = NULL;
  *		char* JobId = NULL;
  *		char* XHTMLDocURI= NULL;  
  *
  *		// Check whether the Action name is valid for the devRequest or not
  *		BOOL isValid = HSmpDMPRValidateCommand("CreateURIJob", devRequest);
  *
  *		if (isValid ==TRUE) 
  *		{
  *			//In the case of the action name is "CreateURIJob"
  *  		//extract parameters 
  * 		HSmpDMPRGetValueOfJobName(devRequest, &JobName);
  *			HSmpDMPRGetValueOfActionName(devRequest, &ActionName);
  *			HSmpDMPRGetValueOfJobOriginatingUserName(devRequest, &JobOriginatingUserName);
  *			HSmpDMPRGetValueOfDocumentFormat(devRequest, &DocumentFormat);
  *			HSmpDMPRGetValueOfCopies(devRequest, &Copies);
  *			HSmpDMPRGetValueOfSides(devRequest, &Sides);
  *			HSmpDMPRGetValueOfNumberUp(devRequest, &NumberUp);
  *			HSmpDMPRGetValueOfOrientationRequested(devRequest, &OrientationRequested);
  *			HSmpDMPRGetValueOfMediaSize(devRequest, &MediaSize);
  *			HSmpDMPRGetValueOfMediaType(devRequest, &MediaType);
  *			HSmpDMPRGetValueOfPrintQuality(devRequest, &PrintQuality);
  *			HSmpDMPRGetValueOfXHTMLDocURI(devRequest, &XHTMLDocURI);
  * 
  *			...
  *			// check whether the job is created successfully or not, and set the "isSuccessful" value.
  *			if(isSuccessful)
  *			{
  *				//send response
  *				SMPDMPRResponseCreateJob(nConnectionId, nActionId, JobID, SMP_DMPR_NOERROR);
  *			}
  *			else
  *			{
  *				...
  *				// set the error-number and send the error response with the number
  *				SMPDMPRResponseCreateJob( nConnectionId, nActionId, NULL, SMP_DMPR_ERROR);
  *			}
  *		}
  *		
  *		// If the arguments comes from the request-callback is not needed any more, it should be released to prevent memory-leakages.
  *		// If you want to remain some retrieved values, please save it before releasing the arguments
  *		HSmpDMPRReleaseResources(devRequest);
  *
  * }
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrResponseCreateURIJob(IN SMPInt nConnectionId, IN SMPInt ActionId,IN SMPChar* pServiceType, IN SMPChar* JobId, SMP_DMPR_ERROR_CODE nErr);

/**
  * This function is called to send the response of a CreateJob action invocation. 
  * @param nConnectionId
  *				[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *				[IN] Action id assigned for the particular action invocation.
  * @param pServiceType
  *				[IN] Service type of the action.
  * @param nErr 
  *				[IN] Error code for the particular action invocation.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * // This function is the registered callback-function which is registered with the GUI Application during the SMPDMPRInitialize() call.
  * // It is called when the DMPR requests the CancelJob-action with the SMPDMPRCancelJobCallback pointer.
  * void PSSCancelJob(int nConnectionId, int nActionId, SMPPRequest* devRequest)
  * {
  *		char* ActionName = NULL;
  *		char* JobID = NULL;
  *      
  *		// Check whether the Action name is valid for the devRequest or not
  *		BOOL isValid = HSmpDMPRValidateCommand("CancelJob", devRequest);
  *		if(isValid == FALSE)
  *		{
  *			// set the error-number and send the error response with the number
  *			SMPDMPRResponseCancelJob(nConnectionId, nActionId, SMP_DMPR_COMMANDVALIDATION_ERROR);
  *			// release the resource 
  *			HSmpDMPRReleaseResources(devRequest);
  *			return;
  *		}
  *
  *		// Get the required information from the request
  *		HSmpDMPRGetValueOfJobId(devRequest, &JobID);
  *		HSmpDMPRGetValueOfActionName(devRequest, &ActionName);
  *
  *		// Do something which is related to the job-cancel.
  *
  *		// check whether the job is canceled successfully or not, and set the "isSuccessful" value.
  *		if(isSuccessful)
  *		{
  *			SMPDMPRResponseCancelJob(nConnectionId, nActionId, SMP_DMPR_NOERROR);;
  *		}
  *		else
  *		{
  *			...
  *			// set the error-number and send the error response with the number
  *			SMPDMPRResponseCancelJob(nConnectionId, nActionId, SMP_DMPR_ERROR); // what error code if action FAILS
  *		}
  *		// If the arguments comes from the request-callback is not needed any more, it should be released to prevent memory-leakages.
  *		// If you want to remain some retrieved values, please save it before releasing the arguments
  *		HSmpDMPRReleaseResources(devRequest);
  *	}
  * @endcode
  */  
SMP_ERROR_CODE SMPDMPrResponseCancelJob(IN SMPInt nConnectionId, IN SMPInt ActionId, IN SMPChar* pServiceType, SMP_DMPR_ERROR_CODE nErr);

/**
  * This function is called to send the response of a GetJobAttributes action invocation. 
  * @param nConnectionId
  *				[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *				[IN] Action id assigned for the particular action invocation.
  * @param pServiceType
  *				[IN] Service type of the action.
  * @param JobName 
  *				[IN] Name for the particular job.
  * @param JobOriginatingUserName 
  *				[IN] User who created the particular job.
  * @param JobMediaSheetsCompleted 
  *				[IN] No of sheets that have completed printing.
  * @param nErr 
  *				[IN] Error code for the particular action invocation.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * // This function is the registered callback-function which is registered with the GUI Application during the SMPDMPRInitialize() call.
  * // It is called when the DMPR requests the getJobAttributes-action with the SMPDMPRGetJobAttributesCallback pointer.
  * void PSSGetJobAttributes(int nConnectionId, int nActionId, SMPPRequest* devRequest)
  * {
  *		char* JobName = NULL;
  *		char* JobUserName = NULL; 
  *		char* JobSheetsCompleted = NULL;
  *		char* ActionName = NULL;
  *		...
  *		// Check whether the Action name is valid for the devRequest or not
  *		BOOL isValid = HSmpDMPRValidateCommand("GetJobAttributes", devRequest);
  *		if(isValid == FALSE)
  *		{
  *			// set the error number and send the error-response
  *			...
  *			SMPDMPRResponseGetJobAttributes(nConnectionId, nActionId, NULL, NULL, NULL, SMP_DMPR_COMMANDVALIDATION_ERROR);
  *			return;
  *		}
  *
  *		// Get the required information from the request
  *		HSmpDMPRGetValueOfJobId(devRequest, &jobID);
  *		HSmpDMPRGetValueOfActionName(devRequest, &ActionName);
  *
  *		// Get the needed information for the request and set the values of the arguments for the response
  *		JobUserName = jobUserNameFormPSS;
  *		JobSheetsCompleted = sheetCompletedStateFromPSS;
  *		JobName = jobNamefromPSS;
  *
  *		//set isSuccessful depending on the result of the action
  *		if(isSuccessful)
  *		{
  *			SMPDMPRResponseGetJobAttributes(nConnectionId, nActionId, JobName, JobUserName, JobSheetCompleted, SMP_DMPR_NOERROR);
  *		}
  *		else
  *		{
  *			// set the error number and send the error-response
  *			...
  *			SMPDMPRResponseGetJobAttributes(nConnectionId, nActionId, NULL, NULL, NULL,SMP_DMPR_ERROR);
  *		}
  *
  *		// If the arguments comes from the request-callback is not needed any more, it should be released to prevent memory-leakages.
  *		// If you want to remain some retrieved values, please save it before releasing the arguments
  *		HSmpDMPRReleaseResources(devRequest);
  *	}
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrResponseGetJobAttributes(IN SMPInt nConnectionId, IN SMPInt ActionId, IN SMPChar* pServiceType, IN SMPChar* JobName, IN SMPChar* JobOriginatingUserName, IN SMPChar* JobMediaSheetsCompleted,SMP_DMPR_ERROR_CODE nErr);

/**
  * This function is called to send the response of a GetMargins action invocation. 
  * @param nConnectionId
  *				[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *				[IN] Action id assigned for the particular action invocation.
  * @param pServiceType
  *				[IN] Service type of the action.
  * @param PageMargins 
  *				[IN] Information about the current page margins used.
  * @param FullBleedSupported 
  *				[IN] Full bleed mode is supported or not.
  * @param nErr 
  *				[IN] Error code for the particular action invocation.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * // This function is the registered callback-function which is registered with the GUI Application during the SMPDMPRInitialize() call.
  * // It is called when the DMPR requests the getMargins-action with the SMPDMPRGetMarginsCallback pointer.
  * void PSSGetMargins(int nConnectionId, int nActionId, SMPPRequest* devRequest)
  * {
  *		char* MediaSize = NULL;
  *		char* MediaType = NULL;
  *		char* PageMargins = NULL;
  *		char* FullBleedSuported = NULL;
  *		char* ActionName = NULL;
  *
  *		// Check whether the Action name is valid for the devRequest or not
  *		BOOL isValid = HSmpDMPRValidateCommand("GetMargins", devRequest);
  *		if(isValid == FALSE)
  *		{
  *			// set the error number and send the error-response
  *			SMPDMPRResponseGetMargins(nConnectionId, nActionId, NULL, NULL,  SMP_DMPR_COMMANDVALIDATION_ERROR);
  *			return;
  *		}
  *
  *		// Get the required information from the request
  *		HSmpDMPRGetValueOfMediaSize(devRequest, &MediaSize);
  *		HSmpDMPRGetValueOfMediaType(devRequest, &MediaType);
  *		...
  *
  *		// Get the needed information from the PSS and set the values of the arguments for the response
  *		PageMargins = pageMarginInfoFromPSS;
  *		FullBleedSuported = fullBleedSuportedInfoFromPSS;
  *
  *		if(isSuccessful)
  *		{
  *			SMPDMPRResponseGetMargins(nConnectionId, nActionId, PageMargins, FullBleedSuported, SMP_DMPR_NOERROR);
  *		}
  *		else
  *		{
  *			// set the error number and send the error-response
  *			SMPDMPRResponseGetMargins(nConnectionId, nActionId, NULL, NULL, SMP_DMPR_ERROR);
  *		}
  *	
  *		// If the arguments comes from the request-callback is not needed any more, it should be released to prevent memory-leakages.
  *		// If you want to remain some retrieved values, please save it before releasing the arguments
  *
  *		HSmpDMPRReleaseResources(devRequest);
  *	}
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrResponseGetMargins(IN SMPInt nConnectionId, IN SMPInt ActionId, IN SMPChar* pServiceType, IN SMPChar* PageMargins, IN SMPChar*      FullBleedSupported, SMP_DMPR_ERROR_CODE nErr);

/**
  * This function is called to send the response of a GetMediaList action invocation. 
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *				[IN] Action id assigned for the particular action invocation.
  * @param pServiceType
  *				[IN] Service type of the action.
  * @param IsMediaTypeList 
  *				[IN] If the List of the media conatins type of the media too.
  * @param MediaList 
  *				[IN] List of Media Avialable.
  * @param nErr 
  *				[IN] Error code for the particular action invocation.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * // This function is the registered callback-function which is registered with the GUI Application during the SMPDMPRInitialize() call.
  * // It is called when the DMPR requests the getMediaList-action with the SMPDMPRGetMediaListCallback pointer.
  * void PSSGetMediaList(int nConnectionId, int nActionId, SMPPRequest* devRequest)
  * {
  *		char* MediaSize = NULL; 
  *		char* MediaType = NULL; 
  *		char* ActionName = NULL;
  *		char* MediaList = NULL;
  *
  *		// Check whether the Action name is valid for the devRequest or not
  *		BOOL isValid = HSmpDMPRValidateCommand("GetMediaList", devRequest);
  *
  *		if(isValid == FALSE)
  *		{
  *			// set the error number and send the error-response
  *			SMPDMPRResponseGetMediaList(nConnectionId, nActionId, NULL, NULL,SMP_DMPR_COMMANDVALIDATION_ERROR);
  *			HSmpDMPRReleaseResources(devRequest);
  *			return;
  *		}
  *
  *		// Get the required information from the request
  *		HSmpDMPRGetValueOfMediaSize(devRequest, &MediaSize);
  *		HSmpDMPRGetValueOfMediaType(devRequest, &MediaType);
  *		HSmpDMPRGetValueOfActionName(devRequest, &ActionName);
  *
  *		// Get the needed information from the PSS and set the values of the arguments for the response
  *		// Let's assume thate the MediaSize is "none" and the MediaType is "photographic-grossy".
  *		// if supported MediaSize for the type is "na_index-4x6_4x6in", "na_5x5_5x7in", "na-8x10" and "na_letter_8.5x11in"
  *
  *		MediaList = "photographic-grossy,na_index-4x6_4x6in;photographic-grossy,na_5x5_5x7in;photographic-grossy,na-8x10;photographic-grossy,
  na_letter_8.5x11in";
  *		if(isSuccessful)
  *		{
  *			SMPDMPRResponseGetMediaList(nConnectionId, nActionId, MediaList,SMP_DMPR_NOERROR);
  *		}
  *		else
  *		{
  *			// set the error number and send the error-response
  *			SMPDMPRResponseGetMediaList(nConnectionId, nActionId, NULL,SMP_DMPR_ERROR);// what error code if action FAILS
  *		}
  *
  *		// If the arguments comes from the request-callback is not needed any more, it should be released to prevent memory-leakages.
  *		// If you want to remain some retrieved values, please save it before releasing the arguments
  *		HSmpDMPRReleaseResources(devRequest);
  * }
  *
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrResponseGetMediaList(IN SMPInt nConnectionId, IN SMPInt ActionId, IN SMPChar* pServiceType, IN SMPBool IsMediaTypeList, IN SMPChar* MediaList, SMP_DMPR_ERROR_CODE nErr);

/**
  * This function is called to send the response of a GetPrinterAttributes action invocation. 
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @param ActionId 
  *				[IN] Action id assigned for the particular action invocation.
  * @param pServiceType
  *				[IN] Service type of the action.
  * @param printerState
  *				[IN] Current state of the printer.
  * @param printerStateReasons
  *				[IN] Reason for current printer state.
  * @param JobIdList 
  *				[IN] List of the enqueued job ids.
  * @param JobId 
  *				[IN] Id of the current printing job.
  * @param InternetConnectState
  *				[IN] Printer is connected to the internet or not.
  * @param nErr 
  *				[IN] Error code for the particular action invocation.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * // This function is the registered callback-function which is registered with the GUI Application during the SMPDMPRInitialize() call.
  * // It is called when the DMPR requests the getPrinterAttributes-action with the SMPDMPRGetPrinterAttributesCallback pointer.
  * void PSSGetMediaList(int nConnectionId, int nActionId, SMPPRequest* devRequest)
  * {
  *		char* PrinterState = NULL;
  *		char* PrinterStateReasons = NULL;
  *		char* JobIdList = NULL;
  *		char* JobID = NULL;
  *		char* InternetConnectState = NULL; 
  *		char* ActionName=NULL;
  *
  *		// Check whether the Action name is valid for the devRequest or not
  *		BOOL isValid = HSmpDMPRValidateCommand("GetPrinterAttibutes", devRequest);
  *		if (isValid ==TRUE) 
  *		{
  *			//In the case of the action name is "GetPrinterAttibutes"
  *			//extract parameters 
  *			HSmpDMPRGetValueOfActionName(devRequest, &ActionName);
  *
  *			// Get the needed information from the PSS and set the values of the arguments for the response
  *			PrinterState = printerStateFromPSS;
  *			PrinterStateReasons = printerStateReasonsFromPSS;
  *			JobIdList = jobIdListFromPSS;
  *			JobID = jobIDFromPSS;
  *
  *			// check whether the operation is successful or not, and set the "isSuccessful" value.
  *			if(isSuccessful)
  *			{
  *				//send response
  *				SMPDMPRResponseGetPrinterAttributes(nConnectionId, nActionId, PrinterState, PrinterStateReasons, JobIdList, JobID, NULL, SMP_DMPR_NOERROR);
  *			}
  *			else
  *			{
  *				...
  *				// set the error-number and send the error response with the number
  *				SMPDMPRResponseGetPrinterAttributes(nConnectionId, nActionId, NULL, NULL, NULL, NULL, NULL, SMP_DMPR_ERROR);
  *			}
  *		} 
  *		else 
  *		{
  *			isValid = HSmpDMPRValidateCommand("GetPrinterAttibutesV2", devRequest);
  *			if (isValid == TRUE) 
  *			{
  *				//In the case of the action name is "GetPrinterAttibutesV2"
  *				//extract parameters
  *				HSmpDMPRGetValueOfActionName(devRequest, &ActionName);
  *				PrinterState = printerStateFromPSS;
  *				PrinterStateReasons = printerStateReasonsFromPSS;
  *				JobIdList = jobIdListFromPSS;
  *				JobID = jobIDFromPSS;
  *				InternetConnectedState = internetConnectedStateFromPSS;
  *
  *				// check whether the operation is successful or not, and set the "isSuccessful" value.
  *				if(isSuccessful)
  *				{
  *					//send response
  *					SMPDMPRResponseGetPrinterAttributes(nConnectionId, nActionId, PrinterState, PrinterStateReasons,
  *									JobIdList, JobID,InternetConnectedState, SMP_DMPR_NOERROR);
  *				}
  *				else
  *				{
  *					...
  *					// set the error-number and send the error response with the number
  *					SMPDMPRResponseGetPrinterAttributes(nConnectionId, nActionId, NULL, NULL, NULL, NULL, NULL, SMP_DMPR_ERROR);
  *				}
  *			}
  *			else 
  *			{
  *				//neither  GetPrinterAttributes nor  GetPrinterAttributesV2, RETURN ERROR of type SMP_DMPR_ERROR_CODE 
  *				//send response'
  *				SMPDMPRResponseGetPrinterAttributes(nConnectionId, nActionId, NULL, NULL, NULL, NULL, NULL, SMP_DMPR_COMMANDVALIDATION_ERROR); 
  *			}
  *		}
  *
  *		// If the arguments comes from the request-callback is not needed any more, it should be released to prevent memory-leakages.
  *		// If you want to remain some retrieved values, please save it before releasing the arguments
  *		HSmpDMPRReleaseResources(devRequest);
  *	}
  *
  * @endcode
  */ 
SMP_ERROR_CODE SMPDMPrResponseGetPrinterAttributes( IN SMPInt nConnectionId,IN SMPInt ActionId, IN SMPChar* pServiceType, IN SMPChar* printerState, IN SMPChar* printerStateReasons,   IN SMPChar* JobIdList, IN SMPChar* JobId, IN SMPChar* InternetConnectState, SMP_DMPR_ERROR_CODE nErr);




/**********************************************
*      Initaliztion and Stopping Functions    *
**********************************************/

/**
  * This function is called to create and initialize the DMPr profile. 
  * @param stSMPDMPrInit 
  *				[IN] List of the callbacks to be registered with the SMP DMPr Stack.
  * @param pnConnectionId 
  *				[OUT] Connection id of the DMPr profile.
  * @param path 
  *				[IN] Path to the device description file for DMPr.
  * @return Success or Error Code.
  * @ingroup SMPDMPrSI
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * // Declaration of the implementation functions which are corresponding to registered callback functions.
  * void PSSCreateJob(int nConnectionId, int nActionId, SMPPRequest* argList);
  * void PSSCreateURIJob(int nConnectionId, int nActionId, SMPPRequest* argList);
  * void PSSCancelJob(int nConnectionId, int nActionId, SMPPRequest* argList);
  * void PSSGetJobAttributes(int nConnectionId, int nActionId, SMPPRequest* argList);
  * void PSSGetMargins(int nConnectionId, int nActionId, SMPPRequest* argList);
  * void PSSGetMediaList(int nConnectionId, int nActionId, SMPPRequest* argList);
  * void PSSGetPrinterAttributes(int nConnectionId, int nActionId, SMPPRequest* argList);
  * void PSSHandleException(SMPInt nConnectionId, SMPExceptionInfo exceptionInfo);
  *
  * void main(void)
  * {
  *		// Set the callback-functions
  *		SMP_DMPR_INIT_T  stCallbacks = {
  *								PSSCreateJob,
  *								PSSCreateURIJob,
  *								PSSCancelJob,
  *								PSSGetJobAttribute,
  *								PSSGetMargins,
  *								PSSGetMediaList,
  *								PSSGetPrinterAtrributes,
  *								PSSHandleException,
  *		};
  *
  *		int nConnectionId;
  *
  *		...
  *
  *		// Initialize the DMPR Stack and register callback-function structure.
  *		SMPDMPRInitialize (stCallbacks, &nConnectionId);
  *
  *		//initialize all eventable variables values at the stack with latest values
  *		SMPDMPRUpdatePrinterStatusValue ( nConnectionId, "idle");
  *		SMPDMPRUpdatePrinterStateReasonsValue ( nConnectionId, "None");
  *		SMPDMPRUpdateJobIdListValue ( nConnectionId, "");
  *
  *		//start the network activity of the DMPR
  *		SMPDMPRStart (nConnectionId);
  *
  *
  *		...
  *		...
  *
  *
  *		//stop the network activity of the DMPR
  *		SMPDMPRStop(nConnectionId);
  *
  *		// Release the registered callback-structure.
  *		SMPDMPRTerminate( nConnectionId);
  *
  *		...
  *
  *	}
  * @endcode
  */
SMP_ERROR_CODE SMPDMPrInitialize (SMP_DMPr_INIT_T *stSMPDMPrInit, OUT SMPInt *pnConnectionId, SMPChar* path);

/**
  * This function is called to terminate the DMPr profile and remove the device from the stack.
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  *  <p><b>Example: </b></p> See example for SMPDMPrInitialize
  */
SMP_ERROR_CODE SMPDMPrTerminate(SMPInt nConnectionId);

/**
  * This function is called to start the network activity for the DMPr device.
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI 
  *
  *  <p><b>Example: </b></p> See example for SMPDMPrInitialize
  */
SMP_ERROR_CODE SMPDMPrStart(SMPInt nConnectionId);

/**
  * This function is called to stop the netowrk acitivity for the DMPr device.
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI  
  *
  *  <p><b>Example: </b></p> See example for SMPDMPrInitialize
  */
SMP_ERROR_CODE SMPDMPrStop(SMPInt nConnectionId);

SMPVoid SMPDMPrNotifyChangIP ( SMPVoid );

/**********************************************
*      Command to get device information    *
**********************************************/

/**
  * This function is called to get the list of device icons for the DMPr device. 
  * @param nConnectionId 
  *				[IN] Connection id of the DMPr profile.
  * @param pResponse
  *				[OUT] The list of device icons
  * @return Success or Error Code.
  *
  * @ingroup SMPDMPrSI 
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * void PSSDisplayDeviceIconInfo ( int nConnectionId )
  * {
  *		SMPRequest pResponse = NULL;
  *		SMPInt pCount = 0;
  *     SMPChar* pMimeType = NULL; 
  *		SMPChar* pIconWidth = NULL;
  *		SMPChar* pIconHeight = NULL;
  *		SMPChar* pIconDepth = NULL;
  *		SMPChar* pIconUrl = NULL;
  *		
  *		SMPDMPrGetDeviceIconList( nConnectionId, &pResponse )
  *		
  *		if ( pResponse )
  *		{
  *			HSmpDMPrGetNoOfDeviceIconFromResponse( pResponse, pCount );
  *			//Get the icon info from response
  *			for ( int i = 0; i < pCount; i++ )
  *			{
  *				HSmpDMPrGetDeviceIconInfoFromResponse(pResponse, i, pMimeType, pIconWidth, pIconHeight, pIconDepth, pIconUrl );
  *				//Store info locally
  *			}
  *			...
  *			// Do something with the info the display the icons
  *
  *			HSmpDMPrFreeIconListResponse ( pResponse );
  *		}
  *		else
  *		{
  *			...
  *			// Show some error disply to the user 
  *		}
  *	}
  * @endcode  
  */
SMP_ERROR_CODE SMPDMPrGetDeviceIconList( IN SMPInt nConnectionId, OUT SMPRequest* pResponse);

#ifdef __cplusplus
	}
#endif

#endif // __SMPDMPRSI_H

