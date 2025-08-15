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
* @file		SMPPMRUI.h
* @brief	SMP PMR UI File .This File exposes API used by PMR Profile on SMP
* @author	hochul shin ( darkblue@samsung.com ) 	
* @version	$1.0$
*/
/**
	This File Explain the API's used for PMR Prfoiles by SMP. Please follow the examples for better understanding
*/
/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SMPPMRUI_H
#define SMPPMRUI_H

#ifdef __cplusplus
extern "C" {
#endif
/*
* Generic Common Header - Containes SMPType.h SMPStructure.h SMPAppList.h
* Required for SMPRequest datatype declaration
*/
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"  

/************************************************************************/
/*  REQUEST CALLBACKS                                                   */
/************************************************************************/
/**
  * @defgroup PMRDevice	PMR Control Device Profile
  * 
  */
/**
* @brief SMPRequest callback structure for PMR Device
*
* This structure will be used to pass parameters the callback request from the PMR to the TV Renderer. 
* It will be used to extract the information form the response structure. 

*@ingroup PMRDevice
*/


/**
* This action specifies the URI of the resource to be controlled by the specified AVTransport instance. 
* It is recommended that the AVTransport service checks the MIME-type of the specified resource when executing this action. 
* A control point can supply meta data associated with the specified resource, 
* using a DIDL-Lite XML fragment (defined in the ContentDirectory service template), in parameter CurrentURIMetaData. 
* If supported by the AVTransport, this meta data is stored in a state variable, and returned as output parameter as part of action GetMediaInfo. 
* If a control point does not want to use this feature it can supply NULL (empty string) for the CurrentURIMetaData parameter.\n\n
* Depending on the URI, the number of tracks available on this instance may have changed. For example, if the URI points to a single audio file, state variable NumberOfTracks changes to 1. 
* However, if the URI points to an audio playlist, state variable NumberOfTracks changes to the number of entries in the playlist.
* If the renderer fails to locate or download the resource at the URI the TransportState should change to "STOPPED". 
* If the current transport state is "PLAYING", and it would take a noticable amount of time before a human user would actually 
* see or hear the media at the new URI playing, the AVTransport is allowed to temporarily go to the "TRANSITIONING" state 
* before going back to "PLAYING". This might be appropriate, for example, for devices that need to start buffering 
* or completely download the media before playback can start. 
* If the current transport state is "NO MEDIA PRESENT" the transport state changes to "STOPPED". 
* In all other cases, this action does not change the transport state of the specified instance.\n

* @param	nConnectionId
*						[IN] The unique connection id representing the PMR's connection  with the SMP STACK
* @param	nActionID
*						[IN] The actionId to identify this particular request
*						
* @param	argList
*						[IN] The value-list needed for the "SetAVTransportURI" action. \n
It includes InstanceID, CurrentURI, CurrentURIMetaData\n
Each argument value can be acquired with the helper functions which are supported by the action (Refer to "See also")
*							 	
*
* @return	This function returns SMPVoid. 
*
* @ingroup	PMRDevice
* <p><b>Example:</b>
* @code
void AddMessageDisplay(int nConnectionId, int nActionId, SMPRequest argList)
{

	//argList can have upto 13 parameters
	//IN PARAM

	SMPChar* PMRMessageID = NULL; 
	SMPChar* PMRMessageType = NULL;
	SMPChar* PMRMessage = NULL;
	SMPChar* PMRCategory = NULL;
	SMPChar* PMRDisplayType = NULL;

	SMPChar* PMRRecDate;
	SMPChar* PMRRecTime;
	SMPChar* PMRRecNum;
	SMPChar* PMRSenNum;
	SMPChar* PMRBody;
	SMPChar* PMRCallDate;
	SMPChar* PMRCallTime;
	SMPChar* PMRCalleeNum;
	SMPChar* PMRCallerNum;
	SMPChar* PMRStartDate;
	SMPChar* PMRStartTime;
	SMPChar* PMROwnerNum;
	SMPChar* PMREndDate;
	SMPChar* PMREndTime;

	// Check whether the Action name is valid for the argList or not
	if (TRUE == HSmpPMRValidateCommand(_T("AddMessage"), argList)) 
	{
	//In the case of the action name is "AddMessage"
	//extract parameters 
	if(TRUE == PMRMBSValidateMessageID(_T("MessageID"), argList))
		HSmpPMRGetMessageID(argList, &PMRMessageID);
	else
		SMPPMRResponseAddMessage(nConnectionId, nActionId, SMP_PMR_COMMANDVALIDATION_ERROR);
	if(TRUE == PMRMBSValidateMessageType(_T("MessageType"), argList))
		HSmpPMRGetMessageType(argList, &PMRMessageType);
	else
		SMPPMRResponseAddMessage(nConnectionId, nActionId, SMP_PMR_COMMANDVALIDATION_ERROR);

	HSmpPMRGetMessage(argList, &PMRMessage);
	PMRCreatMsgList(argList, PMRMessage);

	HSmpPMRGetCategory(argList, &PMRCategory);
	if(NULL == PMRCategory)
	{
		SMPPMRResponseAddMessage(nConnectionId, nActionId, SMP_PMR_COMMANDVALIDATION_ERROR); 
		HSmpPMRReleaseResources(argList);
		return;
	}
	HSmpPMRGetDisplayType(argList, &PMRDisplayType);

	CString tempMsg(PMRCategory);
	tempMsg.Append(_T("\n"));

	if(!(wcscmp(_T("SMS"), (const SMPChar* )PMRCategory)))
	{
		HSmpPMRGetRecDate (argList, &PMRRecDate);
		HSmpPMRGetRecTime (argList, &PMRRecTime);
		HSmpPMRGetRecNum (argList, &PMRRecNum);

		tempMsg.Append(_T("Receive Date: "));
		tempMsg.Append(PMRRecDate);
		tempMsg.Append(_T("\nReceive Time: "));
		tempMsg.Append(PMRRecTime);
		tempMsg.Append(_T("\nReceiver Number: "));
		tempMsg.Append(PMRRecNum);

		if(!(wcscmp(_T("Maximum"), (const SMPChar* )PMRDisplayType)))
		{
			HSmpPMRGetSenNum (argList, &PMRSenNum);
			HSmpPMRGetBody (argList, &PMRBody);

			tempMsg.Append(_T("\nSender Number: "));
			tempMsg.Append(PMRSenNum);
			tempMsg.Append(_T("\nMessage: "));
			tempMsg.Append(PMRBody);
		}
	}
	else if(!(wcscmp(_T("Incoming Call"), (const SMPChar* )PMRCategory)))
	{
		HSmpPMRGetCallDate (argList, &PMRCallDate);
		HSmpPMRGetCallTime (argList, &PMRCallTime);
		HSmpPMRGetCalleeNum (argList, &PMRCalleeNum);

		tempMsg.Append(_T("Incoming Call Date: "));
		tempMsg.Append(PMRCallDate);
		tempMsg.Append(_T("\nIncoming Call Time: "));
		tempMsg.Append(PMRCallTime);
		tempMsg.Append(_T("\nCallee Number: "));
		tempMsg.Append(PMRCalleeNum);

		if(!(wcscmp(_T("Maximum"), (const SMPChar* )PMRDisplayType)))
		{
			HSmpPMRGetCallerNum (argList, &PMRCallerNum);

			tempMsg.Append(_T("\nCaller Number: "));
			tempMsg.Append(PMRCallerNum);
		}
	}
	else if(!(wcscmp(_T("Schedule Reminder"), (const SMPChar* )PMRCategory)))
	{
		HSmpPMRGetStartDate (argList, &PMRStartDate);
		HSmpPMRGetStartTime (argList, &PMRStartTime);
		HSmpPMRGetOwnerNum (argList, &PMROwnerNum);

		tempMsg.Append(_T("Schedule Start Date: "));
		tempMsg.Append(PMRStartDate);
		tempMsg.Append(_T("\nSchedule Start Time: "));
		tempMsg.Append(PMRStartTime);
		tempMsg.Append(_T("\nOwner Number: "));
		tempMsg.Append(PMROwnerNum);

		if(!(wcscmp(_T("Maximum"), (const SMPChar* )PMRDisplayType)))
		{
			HSmpPMRGetEndDate (argList, &PMREndDate);
			HSmpPMRGetEndTime (argList, &PMREndTime);
			HSmpPMRGetBody (argList, &PMRBody);

			tempMsg.Append(_T("\nSchedule End Date: "));
			tempMsg.Append(PMREndDate);
			tempMsg.Append(_T("\nSchedule End Time: "));
			tempMsg.Append(PMREndTime);
			tempMsg.Append(_T("\nContents: "));
			tempMsg.Append(PMRBody);
		}
	}
	else
	{
		HSmpPMRReleaseResources(argList);
		return;
	}

		gPMRdlg->showMessageCtl.SetWindowText(tempMsg);

		PMRprintf(_T("Message ID is %s"), PMRMessageID);
		PMRprintf(_T("Message Type is %s"), PMRMessageType);
		PMRprintf(_T("Message is %s"), PMRMessage);

		SMPPMRResponseAddMessage(nConnectionId, nActionId, SMP_PMR_NOERROR);
	}
	else 
	{
		//RETURN ERROR of type SMP_PMR_ERROR_CODE 
		//send response'
		SMPPMRResponseAddMessage(nConnectionId, nActionId, SMP_PMR_COMMANDVALIDATION_ERROR); 
	}

	// If the arguments comes from the request-callback is not needed any more, it should be released to prevent memory-leakages.
	// If you want to remain some retrieved values, please save it before releasing the arguments
	HSmpPMRReleaseResources(argList);
}

* @endcode
* @see		
After receiving the request "SMPPMRAddMessageCallback" from the PMR, TV Renderer should respond with SMPPMRResponseAddMessage.\n
The arguments for the response APIs can be acquired from following supported helper functions for "AddMessage": \n
<br>&nbsp;-&nbsp;HSmpPMRGetMessageID,
<br>&nbsp;-&nbsp;HSmpPMRGetMessageType, 
<br>&nbsp;-&nbsp;HSmpPMRGetMessage\n
In addition, other functions to note are: 
<br>&nbsp;-&nbsp;AddMessageDisplay is used to set Message to the real player.
<br>&nbsp;-&nbsp;SMPPMRResponseAddMessage
<br>&nbsp;-&nbsp;SMP_PMR_ERROR_CODE  for Error CODES for the TV Renderer Device 
*/
typedef SMPVoid  (*SMPPMRAddMessageCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
* This is Exception callback
*
* @ingroup	PMRDevice 
*/

/**
* This function is used to convey to the UI Developer any exception that happened in the SMP PMR Stack. The UI developer must handle the exception with appropriate reaction. \n
*
* @param	nConnectionId
*						[IN] The unique connection id representing the DMR's connection  with the SMP STACKexceptionInfo.
* @param	nEvent
*						[IN]  One of the possible notification events. 
* @param	nErr
*						[IN] One of the possible SMP_PMRCP_ERROR_CODE for SMP stack to use.
* @param	pResponse
*						[IN] Exception information.  \n 
* @return	This function returns SMPVoid. 
*
* @ingroup	PMRDevice
* <p><b>Example:</b>
* @code
*
*	SMPVoid PMRGenericEventHandler ( SMPInt nConnectionID,SMP_EVENT nEvent, SMP_ERROR_CODE nErr,SMPAppList* pResponse)
*	{
*		if ( nErr == DERR_NETWORK_DOWN )
*		{
*			gpstSMPPMRFromRenderCallbacks->fnAclNotification(nConnectionID,pResponse);
*		}
*	}
*
* @endcode
*/
typedef SMPVoid  (*SMPPMRHandleExceptionCallback)(IN SMPInt nConnectionId, IN SMPExceptionInfo exceptionInfo);

/**
* This function is used to convey to the UI Developer any exception that happened in the SMP ACL Stack. The UI developer must handle the exception with appropriate reaction. \n
*
* @param	nConnectionId
*						[IN] The unique connection id representing the DMR's connection  with the SMP STACKexceptionInfo.
* @param	devRequest
*						[IN] Exception information.  \n 
* @return	This function returns SMPVoid. 
*
* @ingroup	PMRDevice
* <p><b>Example:</b>
* @code
*
*	SMPVoid PMRGenericEventHandler ( SMPInt nConnectionID,SMP_EVENT nEvent, SMP_ERROR_CODE nErr,SMPAppList* pResponse)
*	{
*		if ( nErr == DERR_NETWORK_DOWN )
*		{
*			gpstSMPPMRFromRenderCallbacks->fnAclNotification(nConnectionID,pResponse);
*		}
*	}
*
* @endcode
*/
typedef SMPVoid  (*SMPPMRAclNotificationCallback)(IN SMPInt nConnectionId,IN SMPRequest devRequest);

/**
* This Structure initializes a set of Function Pointers to callback  request functions 
* whose prototypes are defined below. The PMR TV Renderer developer must initialize this 
* structure. The developer is responsible for implementing the callback functions. Once
* the callback functions are implemented, the developer must register them with the SMP PMR
* stack for action callbacks by the PMR. When the functions are no longer required, the developer
* should de-register the function pointers.
* 
*	@see  SMPInitializeSMP(), SMPTerminateSMP()
* 
* @ingroup	PMRDevice
*/
/**
* @brief SMP PMR API init structure
*
* This structure will be used to give the callback function pointer to the SMP stack.
*/
typedef struct stSMPPMRInit {
 
	/** This is the pointer to action request callback function. */ 
	SMPPMRAddMessageCallback   fnAddMessage;
	 /** This is the pointer to the exception callback function. */ 
	SMPPMRHandleExceptionCallback	fnHandleException;
	 /** This is the pointer to the acl ( Access control list) callback function. */ 
	SMPPMRAclNotificationCallback fnAclNotification;
} SMP_PMR_INIT_T;

/************************************************************************/
/* Response                                                             */
/************************************************************************/

/**
*This structure defines the error conditions that the TV Renderer may encounter and should return to the PMR in form of Error Response
* 
* @ingroup PMRDevice
*/ 
typedef enum {
		/**
		*Error in Command Validation, Something wrong with the input parameters in SMPRequest 
		*
		*/
         SMP_PMR_COMMANDVALIDATION_ERROR = 402,
		 /**
		 * The action is successful and TV Renderer returns no error to SMP Stack
		 *
		 */
         SMP_PMR_NOERROR,
		 /**
		*Error in Command Validation, NOT Found particular service
		*
		*/
         SMP_PMR_ERROR_NOT_FOUND = 716,
        /**
		*Error for document format not supported . see the spec for detailed description, 
		*
		*/
		 SMP_PMR_DOCUMENT_FORMAT_NOT_SUPPORTED = 720,
        /**
		*Error for attribute input values are  not supported . see the spec for detailed description, 
		*
		*/
		 SMP_PMR_ATTRIBUTES_OR_VALUE_NOT_SUPPORTED = 721,
            /**
		*Error for confilcting input attributess. see the spec for detailed description, 
		*
		*/
		 SMP_PMR_CONFLICTING_ATTRIBUTES_ERROR = 724,
            /**
		*Error for internal smp error. see the spec for detailed description, 
		*
		*/
		 SMP_PMR_INTERNAL_ERROR = 760, 
        /**
		*temporary error from SMP. see the spec for detailed description, 
		*
		*/
		 SMP_PMR_TEMPORARY_ERROR = 765,

		 //OTHER ERROR CONDITIONS CAN BE ADDED
} SMP_PMR_ERROR_CODE;


/********************************************
*      Action Response Functions (TV --> PMR)         *
*********************************************/

/**
* The TV Renderer System invokes SMPPMRResponseAddMessage on the SMP Stack in response to SMP Stack's invocation
* of AddMessageDisplay(...) [implemented by TV Renderer Developer using the callback template SMPPMRAddMessageCallback (...)]
*
* @param	nConnectionId
*						[IN] Connection Identifier which comes in the SMPReuest from the PMRCP SIDE
* @param	nActionId
*						[IN] Command ID for the command invoked by the callback	
* @param  nErr 
*						[IN] one of the possible SMP_PMR_ERROR_CODE for SMP stack to use
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		SMPPMRAddMessageCallback
*
* @ingroup PMRDevice
* <p><b>Example:</b>	See the example for SMPPMRAddMessageCallback()
*/
SMP_ERROR_CODE  SMPPMRResponseAddMessage (IN SMPInt nConnectionId, IN SMPInt nActionId,IN SMP_PMR_ERROR_CODE nErr);


/************************************************************************/
/*  INITIALIZE, TERMINATE                                               */
/************************************************************************/


/**
* This function takes in a pointer to the structure containing the  
* function pointers to the callback function implementations defined by the API.
*
* @param	stSMPPMRInit
*				[IN] Specifies pointer to the structure containing function pointers to callback function implementations. 
* @param	pnConnectionId
*				[OUT] Connection id that the PMR uses to identify itself to the SMP stack
* @param	pDeviceDescripPath
*				[IN] The path of the target device class's description file for the PMR.

*
* @return	This function returns SMP_ERROR_CODE 
*
* @ingroup	PMRDevice
* <p><b>Example:</b>
* @code


// Declaration of the implementation functions which are corresponding to registered callback functions.
void AddMessageDisplay(int nConnectionId, int nActionId, SMPRequest argList)

void main(void)
{
// Set the callback-functions
SMP_PMR_INIT_T  stCallbacks = {
AddMessageDisplay,
HandleExceptionDisplay,
};

// Inintialize the SMP Stack..
SMPInitializeSMP (UPNP_CONFIG_FILE_PATH);


// Initialize the PMR profile and register callback-function structure.
SMPPMRInitialize ( &stCallbacks, &gConnectionID);


//start the network activity of the PMR
SMPPMRStart (gConnectionID);

...
...


//stop the network activity of the PMR
SMPPMRStop(gConnectionID);

// Release the PMR profile and registered callback-structure.
SMPPMRTerminate( gConnectionID);
...

// Terminate the SMP stack
SMPTerminateSMP( );
}

*
* @endcode
*@see SMPPMRTerminate  ,  SMPPMRStart 		
*/
SMP_ERROR_CODE SMPPMRInitialize (IN SMP_PMR_INIT_T *stSMPPMRInit, OUT SMPInt *pnConnectionId,IN SMPChar* pDeviceDescripPath);

/**
* This function unregisters the callback function pointer and stops the PMR Profile.
* It MUST be called at the End of the Application Code 
*
* @param	nConnectionId
*				[IN] Connection id that the PMR uses to identify itself to the SMP stack
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PMRDevice
*
* <p><b>Example:</b>	See the example for SMPPMRInitialize 
*
* @see		SMPPMRInitialize 
*/
SMP_ERROR_CODE SMPPMRTerminate(IN SMPInt nConnectionId);

/**
* This function starts the PMR Network Activity. 
*
* @param	nConnectionId
*				[IN] Connection id that the PMR uses to identify itself to the SMP stack
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PMRDevice
*
* <p><b>Example:</b>	See the example for SMPPMRInitialize
*

* @see		SMPPMRInitialize ,SMPPMRStop  
*/
SMP_ERROR_CODE SMPPMRStart(IN SMPInt nConnectionId);

/**
* This function stops the PMR Network Activity. 
*
* @param	nConnectionId
*				[IN] Connection id that the PMR uses to identify itself to the SMP stack
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PMRDevice
*
* <p><b>Example:</b>	See the example for SMPPMRInitialize
*
* @see		SMPPMRInitialize, SMPPMRStop for registering callbacks
*/
SMP_ERROR_CODE SMPPMRStop(IN SMPInt nConnectionId);



#if defined(ENABLE_ACL) //ENABLE_ACL
/**
  * This function is used initialize the ACL behaviour for the device.
  *
* @param	nConnectionId
*				[IN] Connection id that the PMR uses to identify itself to the SMP stack
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPACLTerminate
  *
  * @remark
  *
  * @ingroup PMRDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  *	SMPInt TestCode()
  * {	
  * 	SMPInt pnConnectionId;
		SMP_ERROR_CODE smpIntializeErr;
		SMP_ERROR_CODE smpConnectErr;
		
		smpIntializeErr = SMPPMRInitialize ( &stGenericProfileCallback, (SMPChar*)(descPath),
    	                    SMP_PROFILE_GenericDevice, &pnConnectionId);
    	smpConnectErr = SMPPMRStart (&pnConnectionId);
		SMPACLInitialize(pnConnectionId);
    	 ...
  * }
  @endcode
  */
SMP_ERROR_CODE SMPACLInitialize(SMPInt nConnectionId);
/**
  * This function is used to set the default mode (accept/deny/..) for the ACL entries for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_mode
  *					[IN] The mode of ACL acceptance.ACL_MODE_ALL_PERMIT/ACL_MODE_NO_NEW_CP_PERMIT/ACL_MODE_REJECT_AND_PERMIT
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLGetMode
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt nTestCode()
  * {	
  *		SMPInt pnConnectionId;
		SMP_ERROR_CODE smpIntializeErr;
		SMP_ERROR_CODE smpConnectErr;
		
		smpIntializeErr = SMPPMRInitialize ( &stGenericProfileCallback, (SMPChar*)(descPath),
    	                    SMP_PROFILE_GenericDevice, &pnConnectionId);
    	smpConnectErr = SMPPMRStart (&pnConnectionId);
		SMPACLInitialize(pnConnectionId);
		SMPACLSetMode(pnConnectionId ,ACL_MODE_ALL_PERMIT);
		 ...etc
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLSetMode(SMPInt nConnectionId,SMPInt aclMode);

/**
  * This function is used initialize the ACL behaviour for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPACLTerminate
  *
  * @remark
  *
  * @ingroup PMRDevice
  *
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode()
  * {	
  *		SMPPMRStop(connectionID);//connectionID is received by start profile
  *
  *		disconnectErr = SMPPMRTerminate(connectionID);
  *		SMPACLTerminate(connectionID);
  *		...
  * }
  *	@endcode
  */
SMP_ERROR_CODE SMPACLTerminate(SMPInt nConnectionId);
/**
  * This function is used to add a device name filter rule to the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pattern
  *					[IN] Pattern for the device name filter.
  *  
  * @param	b_include
  *					[IN] If the pattern is included or not.
  *
  * @param	reject_chars
  *					[IN] Characters to be rejected in device name.
  *
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLRemoveDevNameFilterRule
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle, )
  * {	
  *		SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);
		SMPChar * pattern = "Samsung";
		SMPInt b_include = 0 ;
		SMPChar* reject_chars = "/";
		err = SMPDeviceACLAddDevNameFilterRule(nConnectionId, pattern, b_include, reject_chars );

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLAddDevNameFilterRule(SMPInt nConnectionId,SMPChar* pattern , SMPInt b_include, SMPChar* reject_chars );
/**
  * This function is used to remove a device name filter rule from the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	pattern
  *					[IN] Pattern for the device name filter.
  *
  * @param	reject_chars
  *					[IN] Characters to be rejected in device name.
  *
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLAddDevNameFilterRule
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(IN SMPChar* pattern, IN SMPChar* reject_chars )
  * {	
		SMPInt err;

		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);
		SMPChar * pattern = "Samsung";
		SMPInt b_include = 0 ;
		SMPChar* reject_chars = "/";
		err = SMPDeviceACLRemoveAllDevNameFilterRule(nConnectionId,pattern,reject_chars);

		return err;
  * }
 *  @endcode
 */
SMP_ERROR_CODE SMPACLRemoveDevNameFilterRule(SMPInt nConnectionId,SMPChar* pattern, SMPChar* reject_chars );
/**
  * This function is used to remove all device name filters from the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLRemoveDevNameFilterRule
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle)
  * {	
	  SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPACLRemoveAllDevNameFilterRule(nConnectionId);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLRemoveAllDevNameFilterRule ( SMPInt nConnectionId );
/**
  * This function is used to get the no of device name filters in the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *  
  * @param	nFilterCount
  *					[OUT] The Number of device name filters.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLGetDevNameFilters
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle ,SMPInt* nFilterCount)
  * {	
	  SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPACLGetDevNameFilterCount(nConnectionId,nFilterCount);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLGetDevNameFilterCount( SMPInt nConnectionId, SMPInt* nFilterCount );
/**
  * This function is used to get all the device name filters in the device's DevNameFilter list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *  
  * @param	pDevNameFilters
  *					[OUT] The device name filters used by the device.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLGetDevNameFilterCount
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  SMPInt TestCode(SMPInt handle ,SMPResponse* pDevNameFilters)
  * {	
	  SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPACLGetDevNameFilters(nConnectionId,pDevNameFilters);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLGetDevNameFilters( SMPInt nConnectionId, SMPResponse* pDevNameFilters );
/**
  * This function is used to get the default mode (accept/deny/..) for the ACL entries for the device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_mode
  *					[OUT] The mode of ACL acceptance.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPACLGetMode
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle)
  * {	
	    SMPInt err;
		SMPInt acl_mode	;
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPACLGetMode(nConnectionId, &acl_mode);
		
		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLGetMode(IN SMPInt nConnectionId,OUT SMPInt*acl_mode);
/**
  * This function is used to get all the ACL entries of a particular type for a device.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_type
  *					[IN] Type of the ACL Entry.
  *  
  * @param	entry_num
  *					[OUT] Number of entries for the particular type .
  *
  * @param	entry
  *					[OUT] List of entries for the particular type.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLAddEntry
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt nTestCode(SMPInt handle)
  * {	
		SMPAppList *entryList = NULL;
		SMPInt entryNum;
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);
  *		SMPACLGetEntries(nConnectionId, UPNP_ACL_P, &entryNum, &entryList);
		tmpEntryList = entryList;
		for(i=0;i<entryNum;i++)
		{
			pAclEntry = (stAclEntry*) tmpEntryList->pvData;

			aclEntry[i] = (upnp_acl_entry_t*) SMPMemAllocMA(sizeof(upnp_acl_entry_t)*1);

			SMPMemSet( aclEntry[i], 0, (sizeof(upnp_acl_entry_t)*1) );

			SMPMemSet(aclEntry[i]->dev_name, 0, UPNP_ACL_IP_ADDR_STR_LEN);
			SMPMemSet(aclEntry[i]->mac_addr, 0 , UPNP_ACL_MAC_ADDR_STR_LEN);
			SMPMemSet(aclEntry[i]->ip_addr, 0, (UPNP_ACL_DEV_NAME_STR_LEN + 1));

			

			SMPMemCpy(aclEntry[i]->dev_name, pAclEntry->device_name , SMPConversions::SMPGetANSILength(pAclEntry->device_name));
			printf("SMPACLGetEntries - Device Name %s  " ,aclEntry[i]->dev_name);
			SMPMemCpy(aclEntry[i]->ip_addr, pAclEntry->ip_addr, SMPConversions::SMPGetANSILength(pAclEntry->ip_addr));
			printf("SMPACLGetEntries - IP Addresse %s  " ,aclEntry[i]->ip_addr);
			SMPMemCpy(aclEntry[i]->mac_addr, pAclEntry->mac_addr , SMPConversions::SMPGetANSILength(pAclEntry->mac_addr));
			printf("SMPACLGetEntries -MAC Address %s  \n" ,aclEntry[i]->mac_addr);

			
			tmpEntryList = tmpEntryList->pNext;
			
	  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLGetEntries(IN SMPInt nConnectionId,IN SMPInt acl_type,OUT SMPInt* entry_num ,OUT SMPResponse *entry);
/**
  * This function is used to save the list of ACL entries used by the device to a file.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_conf_path
  *					[IN]Path where the entries are to be saved
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLLoadFromFile
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
   * SMPInt TestCode(SMPInt handle, SMPChar* acl_conf_path)
  * {	
	  *	SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPACLSaveToFile(nConnectionId, acl_conf_path);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLSaveToFile(IN SMPInt nConnectionId,IN SMPChar* acl_conf_path);
/**
  * This function is used to add an acl entry to the device ACL list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_type
  *					[IN] Type of the ACL Entry.
  *  
  * @param	mac_addr
  *					[IN] Mac address associated with the ACL entry.
  *
  * @param	ip_addr
  *					[IN] IP address associated with the ACL entry.
  *
  * @param	dev_name
  *					[IN] Friendly name of device associated with the ACL entry.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLDelEntry
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  *
  * SMPInt TestCode(SMPInt handle, upnp_acl_t acl_type, SMPChar* mac_addr, SMPChar* ip_addr, SMPChar* dev_name)
  * {	
  *		SMPInt err;
	 
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPACLAddEntry(nConnectionId, (SMPInt)acl_type,  mac_addr, ip_addr, dev_name);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLAddEntry(IN SMPInt nConnectionId,IN SMPInt acl_type,IN SMPChar* mac_addr,
									IN SMPChar* ip_addr, IN SMPChar* dev_name);
/**
  * This function is used to delete an acl entry from the device ACL list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_type
  *					[IN] Type of the ACL Entry.
  *  
  * @param	mac_addr
  *					[IN] Mac address associated with the ACL entry.
  *
  * @param	ip_addr
  *					[IN] IP address associated with the ACL entry.
  *
  * @param	dev_name
  *					[IN] Friendly name of device associated with the ACL entry.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLAddEntry
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode(SMPInt handle, upnp_acl_t acl_type, SMPChar* mac_addr, SMPChar* iip_addr, SMPChar* dev_name)
  * {	
  *		SMPInt err;
	
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPACLDelEntry(nConnectionId, (SMPInt)acl_type, mac_addr, iip_addr, dev_name);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLDelEntry(IN SMPInt nConnectionId,IN SMPInt acl_type,IN SMPChar* mac_addr,
									IN SMPChar* ip_addr, IN SMPChar* dev_name);
/**
  * This function is used to swap an acl entry from one type to another in the device ACL list.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_type
  *					[IN] New type of the ACL Entry.
  *  
  * @param	mac_addr
  *					[IN] Mac address associated with the ACL entry.
  *
  * @param	ip_addr
  *					[IN] IP address associated with the ACL entry.
  *
  * @param	dev_name
  *					[IN] Friendly name of device associated with the ACL entry.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLAddEntry
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt TestCode( SMPInt handle, upnp_acl_t acl_type,  const SMPChar*  mac_addr, const SMPChar*  ip_addr,const SMPChar*  dev_name)
  * {	
	  SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLSwpEntry(nConnectionId, (SMPInt)acl_type, (SMPChar*)mac_addr,(SMPChar*) ip_addr, (SMPChar*)dev_name);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLSwpEntry(IN SMPInt nConnectionId,IN SMPInt acl_type,IN SMPChar* mac_addr,IN SMPChar* ip_addr, IN SMPChar* dev_name);

/**
  * This function is used to load the acl entries for a device from a file.
  *
  * @param	nConnectionId
  *					[IN] Connection Id returned by SMPConnect.
  *
  * @param	acl_conf_path
  *					[IN] Path to the file containing the ACL entries.
  *
  * @return		This function returns error code.\n
  *					DERR_UNKNOWN	- Unknown error\n
  *					DERR_NO_ERROR	- No errors\n
  *
  * @see SMPDeviceACLSaveToFile
  *
  * @remark
  *
  * @ingroup PMRDevice
  * <p><b>Example: </b></p>
  *
  * @code
  * SMPInt nTestCode(SMPInt handle, SMPChar* acl_conf_path)
  * {	
  **	SMPInt err;
		
		SMPInt nConnectionId = ASMPHGetConnectionIdFromHandle(handle);

		err = SMPDeviceACLSaveToFile(nConnectionId, acl_conf_path);

		return err;
  * }
  *  @endcode
  */
SMP_ERROR_CODE SMPACLLoadFromFile(IN SMPInt nConnectionId, IN SMPChar* acl_conf_path);

#endif // ENABLE_ACL


#ifdef __cplusplus
	}
#endif

#endif // __SMPPMRUI_H


