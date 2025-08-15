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
* @file		SMPPrCPUI.h
* @brief	This file defines the SMP Printer Control Control User Interface Library
* @author	Tarun Mittal ( tarun.mittal@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SMPPrCP_UI_
#define SMPPrCP_UI_
 
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"  /* added for SMP_ERROR_CODE */



/**
  * @defgroup SMPPrCPUI PrCP API Functions
  * @{
  */

/**
  * @defgroup SMPPrCPCallbacks PrCP Callback Functions.
  */

/**
  * @defgroup PrCPRequest PrCP Request Functions.
  */

/**
  * @defgroup PrCPControl PrCP Control Functions.
  */
  
/**
  * @}
  */

/**
* A list of parameters to contain information on the Exception
* @ingroup SMPPrCPUI
*/
typedef SMPAppList* SMPExceptionInfo;

/**
* SMPResponse is a list which can be used to return arguments as a reply to a request.
* @ingroup SMPPrCPUI
*/
typedef SMPAppList* SMPResponse;

/**
* SMPRequestis a list which can be used to pass arguments for any request with multiple parameters.
* @ingroup SMPPrCPUI
*/
typedef SMPAppList* SMPRequest;

/**
  * SMPStateVarContainer structure.
  * This structure will be used to give the state variable values in the start time of the profile It includes state variable
  * name , state variable values. Helper functions will be used to store the information to the structure.
  * @ingroup SMPPrCPUI
  */
typedef SMPAppList* SMPStateVarContainer;

/**
* This callback is invoked when a response is recieved for a create job action invocation. 
* @param nConnectionId 
*			[IN] The unique connection id representing the PrCP's connection to the SMP Stack
* @param pContext
* 			[IN] Context info from application. Application can map this with the command response.
* @param CPResponse
*			[IN] The SMPAppList used to pass the Response parameters. 
* @param nErr
*			[IN] Contains the error code in case of error in invocation of the request.
* @return SMPVoid
*
* @ingroup SMPPrCPCallbacks
*
* @see Helper Functions:
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfJobId
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfActionName
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfDataSinkURI 
<br>&nbsp;-&nbsp; HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp; HSmpPrCPReleaseResources
*
* <p><b>Example:</b>
* @code

void CreateJobResponse(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)
{
	char* pactionName=NULL;
	char* pJobId=NULL;
	char* pDataSinkURI;


	if( HSmpPrCPValidateCommand("CreateJob",CPResponse) == FALSE)
	{
		// Print Error message
		return;
	}

	if( nErr != DERR_NO_ERROR )
	{
		// Check Error reason

		// Execute error handling routine

		return;
	}

	// Store JobID and DataSinkURI  by these functions
	HSmpPrCPGetValueOfJobId ( CPResponse, &pJobId);
	HSmpPrCPGetValueOfDataSinkURI ( CPRequest, &pDataSinkURI);

	// Send Document to DMPr using DataSinkURI
	...
	// Do something

	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}
* @endcode
*/
typedef SMPVoid (* SMPPrCPCreateJobResponseCallback ) ( IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPResponse CPResponse, IN SMP_ERROR_CODE nErr) ;

/**
* This callback is invoked when a response for a CreateURIJob action invocation is recieved.
* @param nConnectionId 
*			[IN] The unique connection id representing the PrCP's connection to the SMP Stack
* @param pContext
* 			[IN] Context info from application. Application can map this with the command response.
* @param CPResponse
*			[IN] The SMPAppList used to pass the Response parameters. 
* @param nErr
*			[IN] Contains the error code in case of error in invocation of the request.
* @return SMPVoid
*
* @see Helper Functions:
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfJobId
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfActionName
<br>&nbsp;-&nbsp; HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp; HSmpPrCPReleaseResources
*
* @ingroup SMPPrCPCallbacks
*
* <p><b>Example:</b>
* @code
// The following function is the sample callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// The PrCP call the function to response for the request "SMPPrCPCreateURIJob()".
void CreateURIJobResponse( SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)
{
	char* pJobId=NULL;

	if( HSmpPrCPValidateCommand("CreateURIJob",CPResponse) == FALSE)
	{
		// Print Error message
		return;
	}

	if( nErr != DERR_NO_ERROR )
	{
		// Check Error reason
		// Execute error handling routine
		return;
	}

	// Get JobID
	HSmpPrCPGetValueOfJobId (CPResponse,  &pJobId);

	...

	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}
* @endcode
*/
typedef SMPVoid (* SMPPrCPCreateURIJobResponseCallback ) ( IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;

/**
* This callback is invoked when an response is received for a Cancel job action invocation.
* @param nConnectionId 
*			[IN] The unique connection id representing the PrCP's connection to the SMP Stack
* @param pContext
* 			[IN] Context info from application. Application can map this with the command response.
* @param CPResponse
*			[IN] The SMPAppList used to pass the Response parameters. 
* @param nErr
*			[IN] Contains the error code in case of error in invocation of the request.
* @return SMPVoid
*
* @ingroup SMPPrCPCallbacks
*
* @see Helper Functions:
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfActionName
<br>&nbsp;-&nbsp; HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp; HSmpPrCPReleaseResources
*
* <p><b>Example:</b>
*
* @code
*
// The following function is the sample callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// The PrCP call the function to response for the request "SMPPrCPCancelJob()".
void CancelJobResponse ( SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)
{
	char* pJobId = NULL;

	if( HSmpPrCPValidateCommand("CancelJob",CPResponse) == FALSE)
	{
		// Print Error message
		return;
	}

	if( nErr != DERR_NO_ERROR )
	{
		// Check Error reason
		// Execute error handling routine
		return;
	}

	// Get JobID
	HSmpPrCPGetValueOfJobId(CPResponse,  &pJobId);

	// Cancel the job
	...

	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}
* @endcode
*/
typedef SMPVoid	(*  SMPPrCPCancelJobResponseCallback )			(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;

/**
* This callback is invoked when a response is received for a GetJobAttributes action invocation.
* @param nConnectionId 
*			[IN] The unique connection id representing the PrCP's connection to the SMP Stack
* @param pContext
* 			[IN] Context info from application. Application can map this with the command response.
* @param CPResponse
*			[IN] The SMPAppList used to pass the Response parameters. 
* @param nErr
*			[IN] Contains the error code in case of error in invocation of the request.
* @return SMPVoid
*
* @ingroup SMPPrCPCallbacks
*
* @see Helper Functions:
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfJobOriginatingUserName
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfActionName
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfJobMediaSheetsCompleted
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfJobName
<br>&nbsp;-&nbsp; HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp; HSmpPrCPReleaseResources
*
* <p><b>Example:</b>
*
* @code
*
// The following function is the sample callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// The PrCP call the function to response for the request "SMPPrCPGetJobAttributes()".
void GetJobAttributesResponse ( SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)
{
	char* pJobName = NULL;
	char* pJobOriginatingUserName = NULL;
	char* pJobMediaSheetsCompleted = NULL;

	if( nErr != DERR_NO_ERROR )
	{
		// Check Error reason
		// Execute error handling routine
		return;
	}

	if( HSmpPrCPValidateCommand("GetJobAttributes", CPResponse) == FALSE)
	{
		// Print Error message
		return;
	}

	// Get Output arguments value.
	HSmpPrCPGetValueOfJobName(CPResponse, &pJobName);
	HSmpPrCPGetValueOfJobOriginatingUserName(CPResponse, &pJobOriginatingUserName);
	HSmpPrCPGetValueOfJobMediaSheetsCompleted(CPResponse, &pJobMediaSheetsCompleted);

	// Do something


	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}

* @endcode
*/
typedef SMPVoid	(*  SMPPrCPGetJobAttributesResponseCallback )	(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;

/**
* This callback is invoked when a response is received for a GetMargins action invocation.
* @param nConnectionId 
*			[IN] The unique connection id representing the PrCP's connection to the SMP Stack
* @param pContext
* 			[IN] Context info from application. Application can map this with the command response.
* @param CPResponse
*			[IN] The SMPAppList used to pass the Response parameters. 
* @param nErr
*			[IN] Contains the error code in case of error in invocation of the request.
* @return SMPVoid
* 
* @ingroup SMPPrCPCallbacks
*
* @see Helper Functions:
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfMarginInfo
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfActionName
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfFullBleedSupportedInfo
<br>&nbsp;-&nbsp; HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp; HSmpPrCPReleaseResources
*
* <p><b>Example:</b>
*
*@code
*
// The following function is the sample callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// The PrCP call the function to response for the request "SMPPrCPGetMargins()".
void GetMarginsResponse(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)
{
	char* pPageMargins = NULL;
	char* pFullBleedSupported = NULL;

	if( nErr != DERR_NO_ERROR )
	{
		// Check Error reason
		// Execute error handling routine
		return;
	}

	if( HSmpPrCPValidateCommand("GetMargins", CPResponse) == FALSE)
	{
		// Print Error message
		return;
	}

	// Get Output arguments value.
	HSmpPrCPGetValueOfPageMargins(CPResponse, &pPageMargins);
	HSmpPrCPGetValueOfFullBleedSupportedInfo(CPResponse, &pFullBleedSupported);

	// Do something

	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}

* @endcode
*/
typedef SMPVoid (* SMPPrCPGetMarginsResponseCallback ) ( IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;

/**
* This callback is invoked when a response have been recieved for a GetMediaList action invocation.
* @param nConnectionId 
*			[IN] The unique connection id representing the PrCP's connection to the SMP Stack
* @param pContext
* 			[IN] Context info from application. Application can map this with the command response.
* @param CPResponse
*			[IN] The SMPAppList used to pass the Response parameters. 
* @param nErr
*			[IN] Contains the error code in case of error in invocation of the request.
*
* @return SMPVoid
*
* @ingroup SMPPrCPCallbacks
*
* @see Helper Functions:
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfMediaList
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfActionName
<br>&nbsp;-&nbsp; HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp; HSmpPrCPReleaseResources
*
* <p><b>Example:</b>
* @code
// The following function is the sample callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// The PrCP call the function to response for the request "SMPPrCPGetMediaList()".
void GetMediaListResponse(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)
{
	char* pMediaList = NULL;
	char* pactionName = NULL;

	if( nErr != DERR_NO_ERROR )
	{
		// Check Error reason
		// Execute error handling routine
		return;
	}

	if( HSmpPrCPValidateCommand("GetMediaList", CPResponse) == FALSE)
	{
		// Print Error message
		return;
	}

	// Get Output arguments value.
	SMPPrCPGetValueOfMediaList(CPResponse, &pMediaList);
	HSmpPPrCPGetValueOfActionName ( CPRequest, &actionName);
	// Do something

	// Extract information from MediaList to get MediaSize/MediaType pairs (please refer to HSmpPrCPGetValueOfMediaList( ))

	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}

* @endcode
*/
typedef SMPVoid	(*  SMPPrCPGetMediaListResponseCallback )		(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;

/**
* This callback is invoked when a response has been recieved for a GetPrinterAttributes action invocation.
* @param nConnectionId 
*			[IN] The unique connection id representing the PrCP's connection to the SMP Stack
* @param pContext
* 			[IN] Context info from application. Application can map this with the command response.
* @param CPResponse
*			[IN] The SMPAppList used to pass the Response parameters. 
* @param nErr
*			[IN] Contains the error code in case of error in invocation of the request.
*
* @return SMPVoid
*
* @ingroup SMPPrCPCallbacks
*
* @see Helper Functions:
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfPrinterState
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfPrinterStateReasons 
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfJobIdList
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfJobId 
<br>&nbsp;-&nbsp; HSmpPPrCPGetValueOfInternetConnectState 
<br>&nbsp;-&nbsp; HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp; HSmpPrCPReleaseResources
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfActionName
*
* <p><b>Example:</b>
*
* @code
// The following function is the sample callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// The PrCP call the function to response for the request "SMPPrCPGetPrinterAttributes()".
void GetPrinterAttributesResponse(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)
{
	char* pPrinterState = NULL;
	char* pPrinterStateReasons = NULL;
	char* pJobIdList = NULL;
	char* pJobId = NULL;
	char* pInternetConnectState = NULL;

	if( nErr != DERR_NO_ERROR )
	{
		// Check Error reason
		// Execute error handling routine
		return;
	}

	if( HSmpPrCPValidateCommand("GetPrinterAttributes", CPResponse) == TRUE)
	{
		// Get Output arguments value.
		SMPPrCPGetValueOfPrinterState(CPResponse, &pPrinterState);
		SMPPrCPGetValueOfPrinterStateReasons(CPResponse, &pPrinterStateReasons);
		SMPPrCPGetValueOfJobIdList(CPResponse, &pJobIdList);
		SMPPrCPGetValueOfJobId(CPResponse, &pJobId);
	}
	else if( HSmpPrCPValidateCommand("GetPrinterAttributesV2", CPResponse) == FALSE)
	{
		// Print Error message
		return;
	} 
	else 
	{ 
		// Get Output arguments value.
		SMPPrCPGetValueOfPrinterState(CPResponse, &pPrinterState);
		SMPPrCPGetValueOfPrinterStateReasons(CPResponse, &pPrinterStateReasons);
		SMPPrCPGetValueOfJobIdList(CPResponse, &pJobIdList);
		SMPPrCPGetValueOfJobId(CPResponse, &pJobId);
		SMPPrCPGetValueOfInternetConnectState(CPResponse, &pInternetConnectState);
	}

	// Do something

	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}

* @endcode
*/
typedef SMPVoid	(*  SMPPrCPGetPrinterAttributesResponseCallback )(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;


#if 0
/**
*
*This function sends the response to the request SMPPrCPGetDMPrStateVariableResponseCallback. It returns details on a particular state
variable of a given DMPr device. 
*
*@param [IN] 	nConnectionId : The unique connection id representing the PrCP's connection to the SMP Stack
*@param [IN]	pContext from application. Application can map this with the command response.
*@param [IN]  	CPResponse: The SMPAppList used to pass the Response parameters. 
*@param [IN] nErr : in case of error in invocation of the request, the error code is sent.
*
*
*@return SMPVoid
*
*
*@ingroup Response
*
*@see: Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPGetValueOfVariableName
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfVariable 
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfAllowedVariableValueList 
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfVariableDefaultValue
<br>&nbsp;-&nbsp; HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp; HSmpPrCPReleaseResources
<br>&nbsp;-&nbsp; HSmpPrCPGetValueOfActionName 
*
* <p><b>Example:</b>
* @code

// The following function is the sample callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// The PrCP call the function to response for the request "SMPPrCPGetDMPrStateVariable()".
void GetDMPrStateVariablesResponse(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)
{

	char* pVariableName  = NULL;
	char* pVariableValue = NULL;
	char* pAllowedVariableValue = NULL;  //csv list
	char* pDefaultValue = NULL;
	char* pactionName = NULL;

	if( nErr != DERR_NO_ERROR )
	{
		// Check Error reason

		// Execute error handling routine

		return;
	}

	if( HSmpPrCPValidateCommand("GetDMPrStateVariable", CPResponse) == FALSE)
	{
		// Print Error message
		return;
	}

	// Save state variable value with these function.
	HSmpPrCPGetValueOfVariableName (CPResponse, &pVariableName);
	HSmpPrCPGetValueOfVariable  (CPResponse, &pVariableValue);
	HSmpPrCPGetValueOfAllowedVariableValueList  (CPResponse, &pAllowedVariableValue);
	HSmpPrCPGetValueOfVariableDefaultValue (CPResponse, &pDefaultValue);
	
	
	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}
* @endcode
*/
typedef SMPVoid	(*  SMPPrCPGetDMPrStateVariableResponseCallback )(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
#endif

/**
* This callback is invoked when an exception occurs in the SMP PrCP stack. Information about the exception is provided.
* @param connectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack.
* @param exceptionInfo
*				[IN] List containing information on the exception
* @return  SMPPrCPUI
*
* @ingroup SMPPrCPCallbacks
*
* @see SMPPrCPInitialize
*
* <p><b>Example:</b>
*
* @code
// This function is the registered callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// It is called when the PrCP notify the "HandleException" with the fnHandleException pointer.
void HandleException(int nConnectionId, SMPExceptionInfo* exceptionInfo)
{
        char* exceptionName = NULL;

        HSmpPrCPGetValueOfExceptionName(exceptionInfo, &exceptionName);

        if( NULL != strstr(exceptionName, "NetworkInterfaceRemoved"))
        {
                // Do something....
        }
        else if( NULL != strstr(exceptionName, "IPAddressIsChanged")
        {
                // Do something....
        }
        else if( NULL != strstr(exceptionName, "XXXXXX")
        {
                // Do somethin....
        }
          ....

        // If you want to remain some retrieved values, please save it before releasing the arguments
        HSmpPrCPReleaseResources(exceptionInfo);        
}
* @endcode
*/
typedef SMPVoid (* SMPPrCPHandleExceptionCallback ) ( IN SMPInt nConnectionId, SMPExceptionInfo exceptionInfo) ;

/**
* This callback is invoked when the PrCP receives any DMPr device events to which the PrCP has subscribed to. 
*
* @param nConnectionId 
*			[IN] The unique connection id representing the PrCP's connection to the SMP Stack
* @param pUDN
* 			[IN] Unique id of the device which generated the event.
* @param CPResponse
*			[IN] The SMPAppList used to pass the Response parameters. 
*
* @return  Function returns SMPVoid
*
* @ingroup SMPPrCPCallbacks
*
* @see SMPPrCPInitialize
*
* <p><b>Example:</b>
* @code
// The following function is the sample callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// The PrCP call the function to notify the change in specific device.
void NotifyDMPrStatus(SMPInt nConnectionId, SMPChar *pUDN, SMPResponse CPResponse)
{
	char* stateVariableName = NULL;
	char* stateVariableValue = NULL;

	// Get variable name and value by these functions
	HSmpPrCPGetValueOfVariableName ( CPResponse,  &stateVariableName);
	HSmpPrCPGetValueOfVariable( CPResponse,  &stateVariableValue);	

	//Take Action depending on if stateVariableName = PrinterState, PrinterStateReasons, 
	//JobIdList, JobEndState, JobMediaSheetsCompleted, ContentCompleteList, JobAbortState

	if (strstr(stateVariableName,"PrinterStateReasons"))
	{
		//stateVariableValue can be "none" "attention-required" "media-jam"  "paused"  ; please see HSmpPrCPGetValueOfPrinterStateReasons() for all values
		//do somethings		
	} 
	else if (strstr(stateVariableName,"PrinterState")) 
	{
		//stateVariableValue can be "idle" "processing" "stopped"
		//do somethings 
	} 
	else if (strstr(stateVariableName,"JobIdList")) 
	{
		//stateVariableValue can be "1,4,56" 
		//do somethings 
	} 
	else if (strstr(stateVariableName,"JobEndState")) 
	{
		//stateVariableValue can be "JobId, JobName, JobOriginatingUserName, JobMediaSheetsCompleted, job-completion-state"  
		//stateVariableValue = "'20', 'birthdayAlbum', 'satish-pc', '6','canceled'"; 
		//do somethings 	
	} 
	else if (strstr(stateVariableName,"JobMediaSheetsCompleted")) 
	{
		//stateVariableValue can be "5" //number of pages printed
		//do somethings 
	}
	else if (strstr(stateVariableName,"ContentCompleteList"))
	{
		//stateVariableValue can be ""1,4,56" //list of JobIds
		//do somethings 
	}
	else if (strstr(stateVariableName,"JobAbortState")) 
	{
		//stateVariableValue can be "JobId, JobName, JobOriginatingUserName, JobMediaSheetsCompleted, job-abort-reason" 
		//see HSmpPrCPGetValueOfJobAbortState() for details
		//do somethings 
	}
	else
	{
		// print error message
	}

	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}
* @endcode
*/
typedef SMPVoid (*	SMPPrCPNotifyDMPrStatusCallback )			(IN SMPInt nConnectionId, IN SMPChar *pUDN, IN SMPResponse CPResponse) ;


/**
* This callback is invoked when an DMPr device enters or leaves the network. Little information about the device is also provided.
* @param nConnectionId
*			[IN] Connection Id for the CP which invoked this request
* @param pUDN 
*			[IN] UDN of device
* @param CPResponse
*			[IN] List containing information like event-type , device-name
*@return  Function returns SMPVoid
*
*@ingroup SMPPrCPCallbacks
*
*@see SMPPrCPInitialize
*
* <p><b>Example:</b>
*
* @code
*
// The following function is the sample callback-function which is registered with the GUI Application during the SMPPrCPInitialize() call.
// The PrCP call the function to notify the device event when device is added, deleted, or updated.
void DeviceInfoNotification(SMPInt nConnectionId, SMPChar *pUDN, SMPResponse CPResponse)
{
	char* eventType = NULL;
	char* deviceName = NULL;

	HSmpPrCPGetEventType (CPResponse, &eventType);
	HSmpPrCPGetValueOfDeviceName(CPResponse, &deviceName);

	if(strstr(eventType, "SMP_DMPr_ADDED"))
	{
		// add the device whose UDN is "pUDN" and name is "deviceName"
	}
	else if(strstr(eventType, "SMP_DMPr_REMOVED"))
	{
		// delete the device whose UDN is "pUDN"
	}
	else if(strstr(eventType, "SMP_DMPr_UPDATED"))
	{
		// update the device whose UDN is "pUDN"
	}
	else
	{
		// print error message
	}

	// If the arguments comes from the response-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPrCPReleaseResources(CPResponse);
}
* @endcode
*/
typedef SMPVoid (* SMPPrCPDeviceInfoNotificationCallback ) ( IN SMPInt nConnectionId, IN SMPChar *pUDN, IN SMPResponse CPResponse);


typedef SMPVoid	(*	SMPSendMultipleEventNotification)			(IN SMPInt nConnectionId, IN SMPStateVarContainer pState);


/**
* This Structure initializes a set of Function Pointers to callback functions 
* whose prototypes are defined below. The Application GUI developer must initialize this 
* structure. The Application GUI developer is responsible for implementing the callback functions. Once
* the callback functions are implemented, the GUI  developer must register them with the SMP PrCP
* stack for callbacks by the PrCP. When the functions are no longer required, the GUI developer
* should de-register the function pointers.
*
*  The callback functions pointed to by the structure members provide two roles. Firstly, they
*	provide response to requests like CreateJob and CancelJob. Secondly, they update the Printer Controller
* at the application GUI with event notifications about DMPr events and Printer Devices in the network.
* 
*	@see  Information on initialization: SMPPrCPInitialize()
* 
* @ingroup	SMPPrCPUI
*/
typedef struct stSMPPrCPInit 
{
		 /** 
		 *	 fnCreateJobResponse: Pointer to function with prototype 
		 *		typedef SMPVoid(* 	SMPPrCPCreateJobResponseCallback )(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr);  */
		 SMPPrCPCreateJobResponseCallback					fnCreateJobResponse;
		 /** 
		 *	fnCreateURIJobResponse: Pointer to function with prototype 
		 *		typedef SMPVoid(* 	SMPPrCPCreateURIJobResponseCallback )(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;  */
         SMPPrCPCreateURIJobResponseCallback				fnCreateURIJobResponse;
		 /** 
		 *	fnCancelJobResponse: Pointer to function with prototype 
		 *		typedef SMPVoid(* 	SMPPrCPCancelJobResponseCallback )(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;  */
         SMPPrCPCancelJobResponseCallback					fnCancelJobResponse;
		 /** 
		 *	fnGetJobAttributesResponse: Pointer to function with prototype 
		 *		typedef SMPVoid(* 	SMPPrCPGetJobAttributesResponseCallback )(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;  */
         SMPPrCPGetJobAttributesResponseCallback			fnGetJobAttributesResponse;
		 /** 
		 *	fnGetMarginsResponse: Pointer to function with prototype 
		 *		typedef SMPVoid(* 	SMPPrCPGetMarginsResponseCallback )(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;  */
         SMPPrCPGetMarginsResponseCallback				fnGetMarginsResponse;
		 /** 
		 *	fnGetMediaListResponse: Pointer to function with prototype 
		 *		typedef SMPVoid(* 	SMPPrCPGetMediaListResponseCallback )(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;  */
         SMPPrCPGetMediaListResponseCallback				fnGetMediaListResponse;
		 /** 
		 *	fnGetPrinterAttributesV2Response: Pointer to function with prototype 
		 *		typedef SMPVoid(* 	SMPPrCPPrinterAttributesV2ResponseCallback )(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;  */
         SMPPrCPGetPrinterAttributesResponseCallback			fnGetPrinterAttributesV2Response;
		 /** 
		 *	fnHandleException: Pointer to function with prototype 
		 *		 SMPVoid(*SMPPrCPHandleExceptionCallback )(IN SMPChar* exceptionName, IN SMPRequest argumentlist);*/
         SMPPrCPHandleExceptionCallback					fnHandleException;
		 /** 
		 *	fnGetDMPrStateVariableResponse: Pointer to function with prototype 
		 *		typedef SMPVoid 	(*SMPPrCPGetDMPrStateVariableResponseCallback)  (IN SMPInt nConnectionId, SMPResponse CPResponse, SMP_ERROR_CODE nErr);*/
#if 0
		 SMPPrCPGetDMPrStateVariableResponseCallback		fnGetDMPrStateVariableResponse;
		 /** 
		 *	fnNotifyDMPrStatus: Pointer to function with prototype 
		 *		typedef SMPVoid(* 	SMPPrCPDeviceStatusNotificationCallback )(IN SMPChar *statusNotification, SMPChar *connectionID, IN SMPResponse arglist);*/
#endif 
         SMPPrCPNotifyDMPrStatusCallback					fnNotifyDMPrStatus;
		 /** 
		 *	fnDeviceInfoNotification: Pointer to function with prototype 
		 *		SMPVoid(* 	SMPDeviceInfoNotificationCallback )(IN SMPInt nConnectionId, IN SMPChar *deviceName, IN SMPChar *UDN, IN SMPChar *deviceType);*/
         SMPPrCPDeviceInfoNotificationCallback 				fnDeviceInfoNotification;

}SMP_PrCP_INIT_T;


/* ********************************** */
/* *******Request Functions********** */
/* ********************************** */ 



/**
* SMPPrCPCreateJob can be used by the GUI Application to invoke the action "CreateJob" on the Printer Control Point (PrCP). 
* This action creates a new job with desired print configuration and returns two values. One is the print JobId and the other is the DataSinkURI where the XHTML-Print document must to sent to by HTTP-POST. The response is received by the GUI when the  PrCP invokes SMPPrCPCreateJobResponseCallback(). 
*
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pContext
*				[IN] Context value from application. Will be returned in the command response to map to the action.
* @param pServiceType
*				[IN] Type of the Print Service.
* @param pUDN
*				[IN] The id representing the DMPr Device  
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters. 
*
* @return	This function returns SMP_ERROR_CODE 
*
* @remark See SMPPrCPCreateJobResponseCallback() to see how the PrCP sends response to this request.
*
*@see Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources,
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfJobName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfJobOriginatingUserName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfDocumentFormat,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfCopies,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfNumberUp,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfOrientationRequested,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaSize,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaType,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfPrintQuality,
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
*
// This function example is called if the GUI want to print a document.
// The document is generated by XHTML Interpreter module or printable document.
// for value of gnConnectionID, please refer to function SMPInitializeSMP 
void DoCreateJob(char* pUDN, char* pDocFullPath, char* DocFormat, ...)
{	
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPRequest InputArgument = NULL;
	int nActionID = 0;

	if(pDocFullPath == NULL)
	{
		return;
	}

	// Generate new command ID
	nActionID = GetNewActionID(); //defined by the GUI application

	// Create Input argument for CreateJob
	InputArgument = HSmpPrCPAllocResources();
	if(InputArgument == NULL)
	{
		return;
	}

	// Set input arguments into SMPRequest.	
	HSmpPrCPSetValueOfActionName(InputArgument, "CreateJob");
	HSmpPrCPSetValueOfJobName(InputArgument, "BirthdayPics");
	HSmpPrCPSetValueOfJobOriginatingUserName(InputArgument, "satish-pc");
	HSmpPrCPSetValueOfDocumentFormat(InputArgument, "application/xhtml-print" );
	HSmpPrCPSetValueOfCopies(InputArgument, "2");
	HSmpPrCPSetValueOfSides(InputArgument, "one-sided" );	
	HSmpPrCPSetValueOfNumberUp(InputArgument, "device-setting" );
	HSmpPrCPSetValueOfOrientationRequested(InputArgument, "portrait" );
	HSmpPrCPSetValueOfMediaSize(InputArgument, "om_small-photo_100x150mm" );
	HSmpPrCPSetValueOfMediaType(InputArgument, "none" );
	HSmpPrCPSetValueOfPrintQuality(InputArgument, "high");
	
	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand("CreateJob",InputArgument) )  
	{ 
		// Set the InputParameter correctly
		return;
	}

	// Invoke CreateJob
	// InputArgument will be deallocated inside of SMP
	nErrorCode = SMPPrCPCreateJob(gnConnectionID, (void *)&nActionID, _T("PrintEnhanced:1"), pUDN, InputArgument);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPCreateJob (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar* pServiceType, IN SMPChar *pUDN, IN SMPRequest CPRequest) ;

/**
* SMPPrCPCreateJobV2 can be used by the GUI Application to invoke the action "CreateJobV2" on the Printer Control Point (PrCP). 
* This action creates a new job with desired print configuration and returns two values. One is the print JobId and the other is the 
* DataSinkURI where the XHTML-Print document must to sent to by HTTP-POST.
*
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pContext
*				[IN] Context info from application. Application can map this with the command response.
* @param pServiceType
*				[IN] Type of the Print Service.
* @param pUDN
*				[IN] The id representing the DMPr Device  
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters. 
*
* @return	This function returns SMP_ERROR_CODE 
*
* @remark See SMPPrCPCreateJobResponseCallback() to see how the PrCP sends response to this request.
*
* @see Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources,
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfJobName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfJobOriginatingUserName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfDocumentFormat,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfCopies,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfNumberUp,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfOrientationRequested,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaSize,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaType,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfPrintQuality,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfCriticalAttributesList
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
*
// This function example is called if the GUI want to print a document.
// The document is generated by XHTML Interpreter module or printable document.
// for value of gnConnectionID, please refer to function SMPInitializeSMP 
void DoCreateJob(char* pUDN, char* pDocFullPath, char* DocFormat, ...)
{	
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPRequest InputArgument = NULL;
	int nActionID = 0;

	if(pDocFullPath == NULL)
	{
		return;
	}

	// Generate new command ID
	nActionID = GetNewActionID(); //defined by the GUI application

	// Create Input argument for CreateJob
	InputArgument = HSmpPrCPAllocResources();
	if(InputArgument == NULL)
	{
		return;
	}

	// Set input arguments into SMPRequest.	
	HSmpPrCPSetValueOfActionName(InputArgument, "CreateJob");
	HSmpPrCPSetValueOfJobName(InputArgument, "BirthdayPics");
	HSmpPrCPSetValueOfJobOriginatingUserName(InputArgument, "satish-pc");
	HSmpPrCPSetValueOfDocumentFormat(InputArgument, "application/xhtml-print" );
	HSmpPrCPSetValueOfCopies(InputArgument, "2");
	HSmpPrCPSetValueOfSides(InputArgument, "one-sided" );	
	HSmpPrCPSetValueOfNumberUp(InputArgument, "device-setting" );
	HSmpPrCPSetValueOfOrientationRequested(InputArgument, "portrait" );
	HSmpPrCPSetValueOfMediaSize(InputArgument, "om_small-photo_100x150mm" );
	HSmpPrCPSetValueOfMediaType(InputArgument, "none" );
	HSmpPrCPSetValueOfPrintQuality(InputArgument, "high");
	HSmpPrCPSetValueOfCriticalAttributesList(InputArgument, "'font-size','10'");
	
	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand("CreateJobV2",InputArgument) )  
	{ 
		// Set the InputParameter correctly
		return;
	}

	// Invoke CreateJob
	// InputArgument will be deallocated inside of SMP
	nErrorCode = SMPPrCPCreateJobV2(gnConnectionID, (void *)&nActionID, _T("PrintEnhanced:1"), pUDN, InputArgument);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPCreateJobV2 (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar* pServiceType, IN SMPChar *pUDN, IN SMPRequest CPRequest) ;

/**
* SMPPrCPCreateURIJob can be used by the GUI Application to invoke the action "CreateURIJob" on the Printer Control Point (PrCP). This function
* specifies the URI/path of the XHTML-Print document which the DMPr client obtains using HTTP-Get.
*
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pContext
*				[IN] Context info from application. Application can map this with the command response.
* @param pServiceType
*				[IN] Type of the Print Service.
* @param pUDN
*				[IN] The id representing the DMPr Device.  
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters. 
*
* @return	SMP_ERROR_CODE 
*
* @remark See SMPPrCPCreateURIJobResponseCallback() to see how the PrCP sends response to this request.
*
* @see  Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfJobName
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfJobOriginatingUserName
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfDocumentFormat
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfCopies
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfNumberUp
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfSides
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfOrientationRequested
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaSize
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaType
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfPrintQuality
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfCriticalAttributesList
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfSourceURI
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
// This function example is called if the GUI want to print a document.
// The document is generated by XHTML Interpreter module or printable document.
//for value of gnConnectionID, please refer to function SMPInitializeSMP 
void DoCreateURIJob(char* pUDN, char* pDocFullPath, char* DocFormat, ... )
{	
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPRequest InputArgument = NULL;
	int nActionID = 0;

	if(pDocFullPath == NULL)
	{
		return;
	}

	// Generate new command ID
	nActionID = GetNewActionID(); //defined by the GUI application

	// Create Input argument for CreateJob
	InputArgument = HSmpPrCPAllocResources();
	if(InputArgument == NULL)
	{
		return;
	}

	// Set input arguments into SMPRequest.
	HSmpPrCPSetValueOfActionName(InputArgument, "CreateURIJob");
	HSmpPrCPSetValueOfJobName(InputArgument, "BirthdayPics");
	HSmpPrCPSetValueOfJobOriginatingUserName(InputArgument, "satish-pc");
	HSmpPrCPSetValueOfDocumentFormat(InputArgument, "application/xhtml-print" );
	HSmpPrCPSetValueOfCopies(InputArgument, "2");
	HSmpPrCPSetValueOfSides(InputArgument, "one-sided" );	
	HSmpPrCPSetValueOfNumberUp(InputArgument, "device-setting" );
	HSmpPrCPSetValueOfOrientationRequested(InputArgument, "portrait" );
	HSmpPrCPSetValueOfMediaSize(InputArgument, "om_small-photo_100x150mm" );
	HSmpPrCPSetValueOfMediaType(InputArgument, "none" );
	HSmpPrCPSetValueOfPrintQuality(InputArgument, "high");
	HSmpPrCPSetValueOfCriticalAttributesList(InputArgument, "'xxxx");  //Confusion at this point of time ??
	HSmpPrCPSetValueOfSourceURI(InputArgument, "http://192.168.1.1.:8080/folderA");

	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand("CreateURIJob",InputArgument) ) 
	{ 
		// Set the InputParameter correctly
		return;
	}

	// Invoke CreateURIJob
	// InputArgument will be deallocated inside of SMP
	nErrorCode = SMPPrCPCreateURIJob(gnConnectionID, (void *)&nActionID, _T("PrintEnhanced:1")pUDN, InputArgument);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPCreateURIJob (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar* pServiceType, IN SMPChar *pUDN, IN SMPRequest CPRequest) ;

/**
* SMPPrCPCancelJob can be used by the GUI Application to invoke the action "CancelJob " on the Printer Control Point (PrCP). The GUI 
* requests cancel job using the JobId of a particular job.
*
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pContext
*				[IN] Context info from application. Application can map this with the command response.
* @param pServiceType
*				[IN] Type of the Print Service.
* @param pUDN
*				[IN] The id representing the DMPr Device.  
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters.
*
* @return	SMP_ERROR_CODE 

* @remark See SMPPrCPCancelJobResponseCallback() to see how the PrCP sends response to this request.
*
*
* @see Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources,
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfJobId
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
*
//This function example is called if the GUI want to cancel printing job.
// Before invoke this function, GUI must know the ID of specific job.
//for value of gnConnectionID, please refer to function SMPInitializeSMP 
void DoCancelJob(char* pUDN, char* JobID)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	int nActionID = 0;

	if(pUDN == NULL || JobID == NULL)
	{
		// Print out error message and error number.
		return;
	}

	// Generate new command ID
	nActionID = GetNewActionID();//defined by the GUI application

	// Create Input argument for CreateJob
	InputArgument = HSmpPrCPAllocResources();
	if(InputArgument == NULL)
	{
		// Print out error message and error number.
		return;
	}

	// Set input arguments into SMPRequest. 
	HSmpPrCPSetValueOfActionName(InputArgument, "CancelJob");
	HSmpPrCPSetValueOfJobId(InputArgument, "17"); //cancel job with JobId 17

	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand("CancelJob",InputArgument) ) 
	{ 
		// Set the InputParameter correctly
		return;
	}


	// Invoke CancelJob
	// InputArgument will be deallocated inside of SMP
	nErrorCode = SMPPrCPCancelJob(gnConnectionID, (void *)&nActionID, _T("PrintEnhanced:1"),pUDN, InputArgument);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPCancelJob (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar* pServiceType, IN SMPChar *pUDN, IN SMPRequest CPRequest) ;

/**
*SMPPrCPGetJobAttributes can be used by the GUI Application to invoke the action "GetJobAttributes" on the Printer Control Point (PrCP). In response,
the DMPr informs the application of Job Attributes like Job Name, JobOriginatingUserName and JobMediaSheetsCompleted.
*
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pContext
*				[IN] Context info from application. Application can map this with the command response.
* @param pServiceType
*				[IN] Type of the Print Service.
* @param pUDN
*				[IN] The id representing the DMPr Device.  
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters.
*
* @return	SMP_ERROR_CODE 
*
* @remark See SMPPrCPGetJobAttributesResponseCallback() to see how the PrCP sends response to this request.
*
* @see Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources,
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfJobId
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
// This function example is called if the GUI want to get Job attributes.
//(Job Name, JobOriginatingUserName, JobMediaSheetsCompleted)
// The JobID is returned after SMPPrCPCreateJob() call, the GUI must remember JobID value.

void DoGetJobAttributes(char* pUDN, char* JobID)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	int nActionID = 0;

	if(JobID == NULL)
	{
		return;
	}

	// Generate new command ID
	nActionID = GetNewActionID();//defined by the GUI application

	// Set input arguments into SMPRequest. 
	HSmpPrCPSetValueOfActionName(InputArgument, "GetJobAttributes");
	HSmpPrCPSetValueOfJobId(InputArgument, "17");

	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand("GetJobAttributes",InputArgument) ) 
	{ 
		// Set the InputParameter correctly
		return;
	}

	// Invoke GetJobAttributes
	// InputArgument will be deallocated inside of SMP
	nErrorCode = SMPPrCPGetJobAttributes(gnConnectionID, (void *)&nActionID, _T("PrintEnhanced:1"), pUDN, InputArgument);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPGetJobAttributes (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar* pServiceType, IN SMPChar *pUDN, IN SMPRequest CPRequest) ;

/**
*SMPPrCPGetMargins can be used by the GUI Application to invoke the action "GetMargins " on the Printer Control Point (PrCP). The response of this function
is information about the pagemargins for the combination of MediaSize/MediaType concerned and where the Printer supports FullBleedPrinting or not for this
combination.
*
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pContext
*				[IN] Context info from application. Application can map this with the command response.
* @param pServiceType
*				[IN] Type of the Print Service.
* @param pUDN
*				[IN] The id representing the DMPr Device.  
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters.
*
* Mandatory Helper Functions: 
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand 
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaSize
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaType
*
* @return SMP_ERROR_CODE 
*
* @remark See SMPPrCPGetMarginsResponseCallback() to see how the PrCP sends response to this request.
*
* @see Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources,
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaSize,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaType
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
// This function example is called if the GUI want to get Media's margin values.
void DoGetMargins(char* pUDN, char* pMediaSize, char* pMediaType)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPRequest InputArgument = NULL;
	int nActionID = 0;

	// Generate new command ID
	nActionID = GetNewActionID();

	// Create Input argument for CreateJob
	InputArgument = HSmpPrCPAllocResources();
	if(InputArgument == NULL)
	{
		return;
	}

	// Set input arguments into SMPRequest.
	HSmpPrCPSetValueOfActionName(InputArgument, "GetMargins");
	HSmpPrCPSetValueOfMediaSize(InputArgument, "na_letter_8.5x11in" ); //pMediaSize = "na_letter_8.5x11in"
	HSmpPrCPSetValueOfMediaType(InputArgument, "stationery" ); //pMediaType = "stationery"

	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand("GetMargins",InputArgument) ) 
	{ 
		// Set the InputParameter correctly
		return;
	}

	// Invoke GetMargins
	// InputArgument will be deallocated inside of SMP
	nErrorCode = SMPPrCPGetMargins(gnConnectionID, (void*)&nActionID, _T("PrintEnhanced:1"),pUDN, InputArgument);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPGetMargins (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar* pServiceType, IN SMPChar *pUDN, IN SMPRequest CPRequest) ;

/**
* SMPPrCPGetMediaList can be used by the GUI Application to invoke the action "GetMediaList " on the Printer Control Point (PrCP). This function specifies
the MediaSize and MediaType and all supported MediaList combinations are returned.
*
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pContext
*				[IN] Context info from application. Application can map this with the command response.
* @param pServiceType
*				[IN] Type of the Print Service.
* @param pUDN
*				[IN] The id representing the DMPr Device.  
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters.
*
* @return	SMP_ERROR_CODE 
*
* @remark See SMPPrCPGetMediaListResponseCallback() to see how the PrCP sends response to this request.
*
* @see Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources,
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaSize,
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfMediaType,
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
*
// This function example is called if the GUI want to get MediaList is supported by a DMPr.
void DoGetMediaList (char* pUDN, char* pMediaSize, char* pMediaType)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPRequest InputArgument = NULL;
	int nActionID = 0;

	// Generate new command ID
	nActionID = GetNewActionID();

	// Create Input argument for CreateJob
	InputArgument = HSmpPrCPAllocResources();
	if(InputArgument == NULL)
	{
		return;
	}

	// Set input arguments into SMPRequest.
	HSmpPrCPSetValueOfActionName(InputArgument, "GetMediaList");
	HSmpPrCPSetValueOfMediaSize(InputArgument, "na_letter_8.5x11in" ); //pMediaSize = "na_letter_8.5x11in"
	HSmpPrCPSetValueOfMediaType(InputArgument, "none" ); //pMediaType = "none"

	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand("GetMediaList",InputArgument) ) 
	{ 
		// Set the InputParameter correctly
		return;
	}

	// Invoke GetMediaList
	// InputArgument will be deallocated inside of SMP
	nErrorCode = SMPPrCPGetMediaList(gnConnectionID, (void*)&nActionID, _T("PrintEnhanced:1"), pUDN, InputArgument);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPGetMediaList (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar* pServiceType, IN SMPChar *pUDN, IN SMPRequest CPRequest) ;


/**
* SMPPrCPGetPrinterAttributes can be used by the GUI Application to invoke the action "GetPrinterAttributes" on the Printer Control Point (PrCP).
* 
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pContext
*				[IN] Context info from application. Application can map this with the command response.
* @param pServiceType
*				[IN] Type of the Print Service.
* @param pUDN
*				[IN] The id representing the DMPr Device.  
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters.
*
* @return	SMP_ERROR_CODE 
*
* @remark See SMPPrCPGetPrinterAttributesResponseCallback() to see how the PrCP sends response to this request.
*
* @see Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources,
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
*
// This function example is called if the GUI want to get attributes of a DMPr.
void DoGetPrinterAttributes(char* pUDN)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	int nActionID = 0;

	// Generate new command ID
	nActionID = GetNewActionID();//defined by the GUI application

	// Create Input argument for CreateJob
	InputArgument = HSmpPrCPAllocResources();
	if(InputArgument == NULL)
	{
		return;
	}

	// Set input arguments into SMPRequest. 
	HSmpPrCPSetValueOfActionName(InputArgument, "GetPrinterAttribtues");

	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand("GetPrinterAttribtues",InputArgument) ) 
	{ 
		// Set the InputParameter correctly
		return;
	}

	// Invoke GetPrinterAttribtues
	// InputArgument will be deallocated inside of SMP
	nErrorCode = SMPPrCPGetPrinterAttributes(gnConnectionID, (void *)&nActionID, _T("PrintEnhanced:1"), pUDN, InputArgument);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	...

}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPGetPrinterAttributes (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar* pServiceType, IN SMPChar *pUDN, IN SMPRequest CPRequest) ;

/**
* SMPPrCPGetPrinterAttributesV2 can be used by the GUI Application to invoke the action "GetPrinterAttributesV2" on the Printer Control Point (PrCP).
* 
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pContext
*				[IN] Context info from application. Application can map this with the command response.
* @param pServiceType
*				[IN] Type of the Print Service.
* @param pUDN
*				[IN] The id representing the DMPr Device.  
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters.
*
* @return	SMP_ERROR_CODE 
*
* @remark See SMPPrCPGetPrinterAttributesResponseCallback() to see how the PrCP sends response to this request.
*
* @see Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources,
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
*
// This function example is called if the GUI want to get attributes of a DMPr.
void DoGetPrinterAttributes(char* pUDN)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	int nActionID = 0;

	// Generate new command ID
	nActionID = GetNewActionID();//defined by the GUI application

	// Create Input argument for CreateJob
	InputArgument = HSmpPrCPAllocResources();
	if(InputArgument == NULL)
	{
		return;
	}

	// Set input arguments into SMPRequest. 
	HSmpPrCPSetValueOfActionName(InputArgument, "GetPrinterAttribtuesV2");

	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand("GetPrinterAttribtuesV2",InputArgument) ) 
	{ 
		// Set the InputParameter correctly
		return;
	}

	// Invoke GetPrinterAttribtues
	// InputArgument will be deallocated inside of SMP
	nErrorCode = SMPPrCPGetPrinterAttributesV2(gnConnectionID, (void *)&nActionID, _T("PrintEnhanced:1"), pUDN, InputArgument);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	...

}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPGetPrinterAttributesV2 (IN SMPInt nConnectionId, IN SMPAny* pContext, IN const SMPChar* pServiceType, IN SMPChar *pUDN, IN SMPRequest CPRequest);

/**
* This function will get the device object information (detail information about a DMPr).
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pUDN
*				[IN] The id representing the DMPr Device.  
* @param pResponse
*				[OUT] List containing information about the DMPr device.
*
* @return	This function returns DERR_NO_ERROR if this function is succeed.\n
*					DERR_OUT_OF_MEMORY,				Memory is not available for allocating memory
*					DERR_NO_ERROR,						No errors	
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
*
// This function example is called if the GUI want to get detail information of device
// by this function the GUI can get information(company, model, IP address, etc) related with device.
SMPVoid GetDeviceInfo(SMPChar* pszUDN)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPResponse CPResponse = NULL;

	if(! pszUDN )
	{
		// Print out error message and error number.
		return;
	}

	nErrorCode = SMPPrCPGetDMPrDeviceInfo(globalConnectionID, pszUDN, &CPResponse);

	if(nErrorCode != DERR_NO_ERROR)
    {
		// Print out error message and error number.
		return;
    }

	SMPChar* pUDN =NULL;
	SMPChar* pDeviceName =NULL;
	SMPChar* pIPAddress =NULL;

	SMPChar* pszSerialNumber =NULL;
	SMPChar* pszManufacturerName =NULL;
	SMPChar* pszModelName =NULL;

	SMPChar* pszModelNumber =NULL;
	SMPChar* pszDeviceType =NULL;
	SMPChar* pmanURL =NULL;

 	if( HSmpPrCPValidateCommand(_T("GetDeviceInfo"), CPResponse) == FALSE)
      {
		  printf(("GetDeviceInfo response not validated\n"));
           return;
	}

	printf(("GetDeviceInfo response validated\n"));
	HSmpPrCPGetValueOfIPAddress (CPResponse,  &pIPAddress);
	printf(("pIPAddress value = %s\n"),pIPAddress );

	HSmpPrCPGetValueOfManufacturerURL (CPResponse,  &pmanURL);
	printf(("pmanURL value = %s\n"),pmanURL );

	HSmpPrCPGetValueOfSerialNumber (CPResponse, &pszSerialNumber);
	printf(("pszSerialNumber value = %s\n"),pszSerialNumber );

	HSmpPrCPGetValueOfManufacturerName(CPResponse,&pszManufacturerName);
	printf(("pszManufacturerName value = %s\n"),pszManufacturerName );

	HSmpPrCPGetValueOfModelName (CPResponse,  &pszModelName);
	printf(("pszModelName value = %s\n"),pszModelName );

	HSmpPrCPGetValueOfModelNumber (CPResponse, &pszModelNumber);
	printf(("pszModelNumber value = %s\n"),pszModelNumber );

	HSmpPrCPGetValueOfUDN (CPResponse, &pUDN);
	printf(("pUDN value = %s\n"),pUDN );

	HSmpPrCPGetValueOfDeviceName(CPResponse,&pDeviceName);
	printf(("pDeviceName value = %s\n"),pDeviceName );

	HSmpPrCPGetValueOfDeviceType(CPResponse,&pszDeviceType);
	printf(("pszDeviceType value = %s\n"),pszDeviceType );

	if( DERR_NO_ERROR!=HSmpPrCPReleaseResources(CPResponse))
	{
		printf(("GetDeviceInfo response not Released \n"));
		return;
	}
	printf(("GetDeviceInfo response Released \n"));

	return;
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPGetDMPrDeviceInfo ( IN SMPInt nConnectionId, IN SMPChar *pUDN, OUT SMPResponse *pResponse);

/**
* This function will get list of DMPr devices  which are all available in the network. The response is a list of devices
* where each list item stores information about name and udn of a particular DMPr.
*
* @param nConnectionId
*				[IN] Connection Id for the CP which invoked this request
* @param pResponse
*				[OUT] List containing all the DMPr devices.
* @return	This function returns SMP_ERROR_CODE		
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
*
// This function example is called if the GUI want to get a list of all found device 
void GetDeviceList()
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPResponse CPResponse = NULL;

	nErrorCode = SMPPrCPGetDMPrDeviceList (globalConnectionID, &CPResponse);

    if(nErrorCode != DERR_NO_ERROR)
    {
        printf("No found device !!!\n");
        return;
    }

	SMPChar* pDeviceUDN = NULL;
    SMPChar* pDeviceName = NULL;
	char* tempName = NULL;
    SMPChar* Count =NULL;
	SMPInt deviceCount= 0;

    if( HSmpPrCPValidateCommand(_T("GetDeviceList"), CPResponse) == FALSE)
    {
            printf(("GetDeviceList response not validated\n"));
            return;
    }

    HSmpPrCPGetDeviceCount(CPResponse, &deviceCount);

	if(deviceCount > 0)
		printf("Number of devices : %d\n", deviceCount);
	else
		printf("No device\n");


    for (int index=0 ; index<deviceCount ; index++)
    {
           HSmpPrCPGetDeviceNameFromIndex (CPResponse, index, &pDeviceName) ;
			tempName = Unicode2Ansi(pDeviceName);
			printf(("[%d] %s \n"),index, tempName);
			free(tempName);
    }

    if( DERR_NO_ERROR!=HSmpPrCPReleaseResources(CPResponse))
	{
		printf(("GetDeviceList response not Released \n"));
		return;
	}
	return;
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPGetDMPrDeviceList ( IN SMPInt nConnectionId, OUT SMPResponse *pResponse);

/**
* SMPPrCPGetDMPrStateVariable can be used by the GUI Application to invoke the action "GetDMPrStateVariable" on the Printer Control Point (PrCP). This
function gets detailed information about a specific state variable at a given DMPr (specified by UDN). This function returns the value of the 
variable, its allowed values as a csv file, the default value.
*
* @param nConnectionId
*				[IN] The unique connection id representing the PrCP's connection to the SMP Stack 
* @param pUDN
*				[IN] The id representing the DMPr Device 
* @param CPRequest
*				[IN] The SMPAppList used to pass the request parameters.
* @param CPResponse
*				[IN] The SMPAppList used to pass the response parameters.  
*
* @see Helper Functions:
<br>&nbsp;-&nbsp;HSmpPrCPAllocResources
<br>&nbsp;-&nbsp;HSmpPrCPValidateCommand
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfActionName
<br>&nbsp;-&nbsp;HSmpPrCPSetValueOfVariableName 
*
* @return	SMP_ERROR_CODE 
*
* @ingroup PrCPRequest
* <p><b>Example:</b>
* @code
*
// This function example is called if the GUI want to get statevariable value of specific device.
// by this function the GUI can get default value or state variable's range value.
void  GetDMPrStateVariable(SMPChar* pUDN, IN SMPChar* pStateVariableName)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPInt nActionID = 0;
	SMPRequest InputArgument = NULL;
	SMPResponse CPResponse = NULL;

	if(!pUDN || ! pStateVariableName)
		{
			// Print out error message and error number.
			return;
		}


	nActionID = GetNewActionID();//defined by the GUI application

	InputArgument = HSmpPrCPAllocResources();
	if(!InputArgument )
	{
		// Print out error message and error number.
		return;
	}

	HSmpPrCPSetValueOfActionName (InputArgument, _T("GetDMPrStateVariable"));
	HSmpPrCPSetValueOfVariableName ( InputArgument,  pStateVariableName );

	//Validate Command before invoking the action
	if (! HSmpPrCPValidateCommand(_T("GetDMPrStateVariable"),InputArgument) )
	{
		// Set the InputParameter correctly
		return;
	}

	nErrorCode = SMPPrCPGetDMPrStateVariable (globalConnectionID, pUDN, InputArgument, &CPResponse);
	SMPChar *pStateVariableValue = NULL;
	HSmpPrCPGetStateVariableValue  (CPResponse,  &pStateVariableValue);
	if( DERR_NO_ERROR!=HSmpPrCPReleaseResources(CPResponse))
	{
		printf(("Create Job response not Released \n"));
		//delete strActionName;
		return;
	}
	return;
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPGetDMPrStateVariable (IN SMPInt nConnectionId, IN SMPChar *pUDN, IN SMPRequest CPRequest, OUT SMPResponse *CPResponse) ;

/**
* This function will send the rescan the network for DMPr devices.
*
* @param nConnectionId
*				[IN] Unique connection id to identify the Control Point (PrCP) 
* @return	This function returns SMP_ERROR_CODE	
* @remark Scans the network for newer devices and updates the status of current devices
* @ingroup PrCPRequest
*
* <p><b>Example:</b>
* @code
*
// This function example is called if the GUI want to get detail information of device
// by this function the GUI can get information(company, model, IP address, etc) related with device.
void RescanNetwork(char* pUDN)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;

	// "gnConnectionId" is the pre-saved value which is got from SMPPrCPInitialize().
	nErrorCode = SMPPrCPRescanNetwork(gnConnectionID);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}
	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPRescanNetwork  ( IN SMPInt  nConnectionId   );

/**
* This function initializes the PrCP and obtains a unique connection ID from the SMP Stack. This function also
* registers the Callback functions that the PrCP provides to issue responses and events to the GUI.
*
* @param stSMPPrCPInit
*				[IN] Structure for callback functions
* @param pnConnectionId
*				[OUT] Unique connectionID for the PrCP
* @param pDeviceDescripPath
*				[IN] The path of the description file for the PrCP.	
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PrCPControl
*
* @see		SMPPrCPStart, SMPPrCPTerminate
* <p><b>Example:</b>
* @code
*
// Commmon statevariable
unsigned int gnProfileID;
int gnConnectionID;

// Define the name of the configuration file with full path.
#define CONFIG_FILE_PATH "c:\DLNA\PrCP\UPnPConfig.xml"
// Define the location of the folder which include the description files for the PrCP
#define DESCRIPTION_FILE_PATH "c:\DLNA\PrCP\xml"

#define SERVICETYPE_PRINTENHANCED_1	"urn:schemas-upnp-org:service:PrintEnhanced:1"

// Command Response Callbacks
void fnSMPPrCPCreateJobResponseCallback(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr);
void fnSMPPrCPCreateURIJobResponseCallback(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr); 
void fnSMPPrCPCancelJobResponseCallback(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr); 
void fnSMPPrCPGetJobAttributesResponseCallback(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr); 
void fnSMPPrCPGetMarginsResponseCallback(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr); 
void fnSMPPrCPGetMediaListResponseCallback(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr); 
void fnSMPPrCPGetPrinterAttributesResponseCallback(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr); 
void fnSMPPrCPGetPrinterAttributesV2ResponseCallback(SMPInt nConnectionId, SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr); 

// Event Notification Callbacks
void fnSMPPrCPDeviceInfoNotificationCallback(SMPInt nConnectionId, SMP_EVENT nEvent, SMPChar *deviceName, SMPChar *UDN, SMPChar *deviceType);
void fnSMPPrCPNotifyDMPrStatusCallback(SMPInt nConnectionId, SMPChar *pUDN, SMPResponse CPResponse);

// Initialization 
void PrCPInitialization()
{
	// Set the callback-functions
	SMP_PRCP_INIT_T stSMPPrCPInit	= { 
		fnSMPPrCPCreateJobResponseCallback,
		fnSMPPrCPCreateURIJobResponseCallback,
		fnSMPPrCPCancelJobResponseCallback,
		fnSMPPrCPGetJobAttributesResponseCallback,
		fnSMPPrCPGetMarginsResponseCallback,
		fnSMPPrCPGetMediaListResponseCallback,
		fnSMPPrCPGetPrinterAttributesResponseCallback,
		fnSMPPrCPDeviceInfoNotificationCallback,
		fnSMPPrCPNotifyDMPrStatusCallback
	};
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;

    // Inintialize the SMP Stack..
	SMPPrCPInitializeSMP(CONFIG_FILE_PATH);

	// Initialize the PrCP Profile
	nErrorCode = SMPPrCPInitialize(DESCRIPTION_FILE_PATH, &stSMPPrCPInit, &gnConnectionID);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	// Start PrCP Profile
	nErrorCode = SMPPrCPStart(gnConnectionID);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}


	// Do another steps
	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPInitialize (SMP_PrCP_INIT_T* stSMPPrCPInit, OUT SMPInt* pnConnectionId, SMPChar* pDeviceDescripPath);

/**
* This function deregisters the Callback functions and Terminates the PrCP profile.
* @param nConnectionID
*				[IN] Unique connectionID for the PrCP	
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PrCPControl
*
* @see	SMPPrCPStop, SMPPrCPInitialize
* <p><b>Example:</b>
* @code
//PrCP Termination
void PrCPTermination()
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;

	// Stop PrCP Profile
	nErrorCode = SMPPrCPStop(gnConnectionID);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
	}

	// Terminate PrCP
	SMPPrCPDeregisterCallbacks();
	nErrorCode = SMPPrCPTerminate(nConnectionId);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
	}

	// Terminate the SMP stack
	SMPTerminateSMP();
	...
}
* @endcode
*/
SMP_ERROR_CODE SMPPrCPTerminate(IN SMPInt nConnectionID);

/**
* This function starts the PrCP activities on the network and finds all the DMPr devices on the network.
*
* @param nConnectionID
*				[IN] Unique connectionID for the PrCP	
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PrCPControl
* @see SMPPrCPStop
* <p><b>Example:</b> See example for SMPPrCPInitialize
*/
SMP_ERROR_CODE SMPPrCPStart(IN SMPInt nConnectionID);

/**
* This function stops the PrCP and no more actions can be performed from it.
*
* @param nConnectionID
*				[IN] Unique connectionID for the PrCP	
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PrCPControl
*
* @see SMPPrCPStart
* <p><b>Example:</b> See example for SMPPrCPTerminate
*/
SMP_ERROR_CODE SMPPrCPStop(IN SMPInt nConnectionID);


/**
* This function registers the callback functions which is used to notify an event or to provide reponse for actions.
* @param stPrCPInit
*				[IN] Structure for callback functions	
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PrCPControl
*
* @see SMPPrCPDeregisterCallbacks
* <p><b>Example:</b>
* @code
// Initialization 
void PrCPInitialization()
{
	// Set the callback-functions
	SMP_PRCP_INIT_T stSMPPrCPInit	= { 
		fnSMPPrCPCreateJobResponseCallback,
		fnSMPPrCPCreateURIJobResponseCallback,
		fnSMPPrCPCancelJobResponseCallback,
		fnSMPPrCPGetJobAttributesResponseCallback,
		fnSMPPrCPGetMarginsResponseCallback,
		fnSMPPrCPGetMediaListResponseCallback,
		fnSMPPrCPGetPrinterAttributesResponseCallback,
		fnSMPPrCPDeviceInfoNotificationCallback,
		fnSMPPrCPNotifyDMPrStatusCallback
	};
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;

    // Inintialize the SMP Stack..
	SMPPrCPInitializeSMP(CONFIG_FILE_PATH);

	// Initialize the PrCP Profile
	nErrorCode = SMPPrCPInitialize(DESCRIPTION_FILE_PATH, NULL, &gnConnectionID);
	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}
	
	...
	
	SMPPrCPRegisterCallbacks( &stSMPPrCPInit );
	
	...
	
}
* @endcode
*/
SMPBool  SMPPrCPRegisterCallbacks(SMP_PrCP_INIT_T *stPrCPInit);

/**
* This function unregisters the callback functions which is used to notify an event or to provide reponse for actions.
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PrCPControl
* @see		SMPPrCPRegisterCallbacks
* <p><b>Example:</b> See example for SMPPrCPTerminate
*/
SMPBool  SMPPrCPDeregisterCallbacks( SMPVoid);

/*End of Request functions*/

#endif //SMPPrCP_UI_

