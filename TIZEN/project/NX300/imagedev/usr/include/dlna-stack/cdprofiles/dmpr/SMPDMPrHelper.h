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
* @file         SMPDMPrHelper.h
* @brief	A set of helper functions which allow the developer to extract parameters
* 		from the input arguments of the callback requests functions.
* @author     Jithu Arun Sreedhar (jithuarun.s@samsung.com)
* @version    $1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef SMPDMPRHELPER_H
#define SMPDMPRHELPER_H


#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h" 


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
  * @defgroup DMPrHelperFunctions Helper Functions for DMPr
  */
/** 
* HELPER FUNCTIONS to extract arguments from the argument list supplied in the callback functions 
* @ingroup DMPrHelperFunctions
*/


/**
  * Validates the correctness of the argList for a given Action Name.
  * @param actionName 
  *					[IN] Name of the action invoked.
  * @param argList
  *					[IN] The list of arguments recieved for the particular action.
  * @return Valid or not.
  *
  * @ingroup DMPrHelperFunctions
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
SMPBool  HSmpDMPrValidateCommand (IN SMPChar *actionName, IN SMPRequest argList);

/**
  * This function releases the Memory held up by argList and action name parameters.
  * @param argList
  *					[IN] The list that is to be removed.
  * @return Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */ 
SMP_ERROR_CODE  HSmpDMPrReleaseResources (IN SMPRequest argList);

/**
  * This function extracts the value of Job Name from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param jobName
  *					[OUT] Pointer to the value of JobName.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */ 
SMP_ERROR_CODE  HSmpDMPrGetValueOfJobName (IN SMPRequest argList, OUT SMPChar **jobName);

/**
  * This function extracts the value of Job Originating User Name from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param jobOriginatingUserName
  *					[OUT] Pointer to the value of JobOriginatingUserName.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */ 
SMP_ERROR_CODE  HSmpDMPrGetValueOfJobOriginatingUserName (IN SMPRequest argList, OUT SMPChar **jobOriginatingUserName);

/**
  * This function extracts the value of Document Format from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param GetDocumentFormat 
  *					[OUT] Pointer to the value of DocumentFormat.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */ 
SMP_ERROR_CODE  HSmpDMPrGetValueOfDocumentFormat (IN SMPRequest argList, OUT SMPChar **GetDocumentFormat);

/**
  * This function extracts the value of No of Copies from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param copies 
  *					[OUT] Pointer to the value of parameter Copies.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */
SMP_ERROR_CODE  HSmpDMPrGetValueOfCopies (IN SMPRequest argList, OUT SMPChar **copies);

/**
  * This function extracts the value of parameter Sides from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param sides
  *					[OUT] Pointer to the value of parameter Sides.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */
SMP_ERROR_CODE  HSmpDMPrGetValueOfSides (IN SMPRequest argList, OUT SMPChar **sides);

/**
  * This function extracts the value of parameter NumberUp from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param numberUp
  *					[OUT] Pointer to the value of NumberUp
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */ 
SMP_ERROR_CODE  HSmpDMPrGetValueOfNumberUp (IN SMPRequest argList, OUT SMPChar **numberUp);

/**
  * This function extracts the value of parameter OrientationRequested from the request argument list.
  * @param argList
  *				[IN] The List of the action arguments.
  * @param orientationRequested 
  *				[OUT] Pointer to the value of OrientationRequested.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */
SMP_ERROR_CODE  HSmpDMPrGetValueOfOrientationRequested (IN SMPRequest argList, OUT SMPChar **orientationRequested);

/**
  * This function extracts the value of parameter MediaSize from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param mediaSize
  *					[OUT] Pointer to the value of MediaSize.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */ 
SMP_ERROR_CODE  HSmpDMPrGetValueOfMediaSize (IN SMPRequest argList, OUT SMPChar **mediaSize);

/**
  * This function extracts the value of parameter MediaType from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param mediaType
  *					[OUT] Pointer to the value of MediaType.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */
SMP_ERROR_CODE  HSmpDMPrGetValueOfMediaType (IN SMPRequest argList, OUT SMPChar **mediaType);

/**
  * This function extracts the value of parameter PrintQuality from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param printQuality
  *					[OUT] Pointer to the value of PrintQuality.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */
SMP_ERROR_CODE  HSmpDMPrGetValueOfPrintQuality (IN SMPRequest argList, OUT SMPChar **printQuality);

/**
  * This function extracts the value of parameter CriticalAttributesList from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param criticalAttributesList
  *					[OUT] Pointer to the value of CriticalAttributesList.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrValidateCommand
  */ 
SMP_ERROR_CODE  HSmpDMPrGetValueOfCriticalAttributesList (IN SMPRequest argList, OUT SMPChar **criticalAttributesList);

/**
  * This function extracts the id value of Job from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param jobId 
  *					[OUT] Pointer to the value of JobId.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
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
SMP_ERROR_CODE  HSmpDMPrGetValueOfJobId (IN SMPRequest argList, OUT SMPChar **jobId);

/**
  * This function extracts the parameter XHTMLDocURI which is a pointer to the XHTML-Print Doc URI witch is 
  * used to get the XHTMLDoc for CreateJobURI.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param XHTMLDocURI
  *					[OUT] Pointer to the value of XHTMLDocURI
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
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
SMP_ERROR_CODE  HSmpDMPrGetValueOfXHTMLDocURI (IN SMPRequest argList, OUT SMPChar **XHTMLDocURI);

/**
  * This function extracts the name of the action from the request argument list.
  * @param argList
  *					[IN] The List of the action arguments.
  * @param ActionName
  *					[OUT] Pointer to the value of action name.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrGetValueOfJobId
  */
SMP_ERROR_CODE  HSmpDMPrGetValueOfActionName (IN SMPRequest argList, OUT SMPChar **ActionName);

/**
  * This function extracts the name of the exception from the Exception Info.
  * @param exceptionInfo
  *					[IN] Information about the exception.
  * @param exceptionName 
  *					[OUT] Pointer to the value of Exception name.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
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
SMP_ERROR_CODE  HSmpDMPrGetValueOfExceptionName (IN SMPExceptionInfo exceptionInfo, OUT SMPChar **exceptionName);

/**
  * This function is used to create a new state variable container.
  * @param pStateContainer
  *					[OUT] Pointer to the state variable container.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b>Example: </b></p>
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
SMP_ERROR_CODE HSmpDMPrCreateStateVarContainer ( OUT SMPStateVarContainer *pStateContainer);

/**
  * This function is used to set a state variable and its value into a state variable container.
  * @param pStateContainer
  *				[OUT] Pointer to the state variable container.
  * @param pStateVarible
  *				[IN] Name of the state variable.
  * @param pStateVariableValue
  *				[IN] Value of the state variable.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b>Example: </b></p> See example for HSmpDMPrCreateStateVarContainer
  */
SMP_ERROR_CODE HSmpDMPrSetValueOfStateVariable ( INOUT SMPStateVarContainer pStateContainer, IN SMPChar* pStateVarible, IN SMPChar* pStateVariableValue );

/**
  * This function is used to create the value of the JobAbortState state variable. 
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
  * @param pStateVariableValue
  *				[OUT] Pointer to the value of JobAbortState.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b>Example: </b></p> See example for HSmpDMPrCreateStateVarContainer
  */
SMP_ERROR_CODE HSmpDMPrCreateJobAbortStateValue ( IN SMPChar* JobId, IN SMPChar* JobName, IN SMPChar* JobOriginatingUserName , IN SMPChar* JobMediaSheetsCompleted, IN SMPChar* JobAbortReason, OUT SMPChar* pStateVariableValue );

/**
  * This function is used to create the value of the JobEndState state variable. 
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
  * @param pStateVariableValue
  *				[OUT] Pointer to the value of JobEndState.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b>Example: </b></p> See example for HSmpDMPrCreateStateVarContainer
  */
SMP_ERROR_CODE HSmpDMPrCreateJobEndStateValue ( IN SMPChar* JobId, IN SMPChar* JobName, IN SMPChar* JobOriginatingUserName , IN SMPChar*JobMediaSheetsCompleted, IN SMPChar* JobCompletionState, OUT SMPChar* pStateVariableValue );

/**
  * This fucntion is used to create the value of the JobMediaSheetsCompleted state variable.
  * @param JobId
  *				[IN] Id of the particular job.
  * @param JobMediaSheetsCompleted
  *				[IN] No of Sheets that have been printed.
  * @param pStateVariableValue
  *				[OUT] Pointer to the value of JobMediaSheetsCompleted.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b>Example: </b></p> See example for HSmpDMPrCreateStateVarContainer
  */
SMP_ERROR_CODE HSmpDMPrCreateJobMediaSheetsCompletedValue( IN SMPChar* JobId, IN SMPChar* JobMediaSheetsCompleted, OUT SMPChar* pStateVariableValue);

/**
  * This fucntion is used to delete a state variable container.
  * @param pStateContainer
  *				[IN] State variable container to be deleted.
  * @return  Success or Error Code
  * @ingroup DMPrHelperFunctions
  * <p><b>Example: </b></p> See example for HSmpDMPrCreateStateVarContainer
  */
SMP_ERROR_CODE HSmpDMPrClearSMPStateVarContainer( IN SMPStateVarContainer pStateContainer );

/** 
  * This function is used to get the number of device icons from the Device icon list.
  * @param pIconList
  *					[IN] List of icons.
  * @param pCount
  *					[OUT] No of icons in the list.
  * @return  Success or Error Code 
  *
  * @ingroup DMPrHelperFunctions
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
SMP_ERROR_CODE HSmpDMPrGetNoOfDeviceIconFromResponse(IN SMPResponse pIconList, OUT SMPInt* pCount);

/**
  * This function is used to get the detailed of a device icon from the Device icon list.
  * @param pIconList
  *					[IN] List of icons.
  * @param nIndex
  *					[IN] Index of the icon in the list.
  * @param pMimeType 
  *					[OUT] Mime Type of the icon.
  * @param pIconWidth 
  *					[OUT] Width of the icon.
  * @param pIconHeight 
  *					[OUT] Height of the icon.
  * @param pIconDepth
  *					[OUT] Depth of the icon.
  * @param pIconUrl
  *					[OUT] Url to retrieve the icon.
  * @return  Success or Error Code 
  *
  * @ingroup DMPrHelperFunctions
  *
  * <p><b> Example: </b></p> See the example for HSmpDMPrGetNoOfDeviceIconFromResponse
  */
SMP_ERROR_CODE HSmpDMPrGetDeviceIconInfoFromResponse(IN SMPResponse pIconList, IN SMPInt nIndex, 
													OUT SMPChar**	pMimeType, 
													OUT SMPChar**	pIconWidth,
													OUT SMPChar**	pIconHeight,
													OUT SMPChar**	pIconDepth,
													OUT SMPChar**	pIconUrl
													);

/**
  * This function is used to free device icon list.
  * @param pIconList 
  *					[IN] List of icons.
  * @return  Success or Error Code 
  * @ingroup DMPrHelperFunctions
  * <p><b> Example: </b></p> See the example for HSmpDMPrGetNoOfDeviceIconFromResponse
  */
SMP_ERROR_CODE HSmpDMPrFreeIconListResponse(IN SMPResponse pIconList);


#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif // SMPDMPRHELPER_H

