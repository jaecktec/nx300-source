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
* @file		SMPPMRCPUI.h
* @brief		This file has implementation of Action Request functions.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/
/**
	PMR Control Point functions are documented in this file
*/
/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SMPPMRCP_UI_
#define SMPPMRCP_UI_
 
#ifdef __cplusplus
extern "C" {
#endif

#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"  /* added for SMP_ERROR_CODE */

/**
  * @defgroup PMRCPProfile	PMR Control Point Profile
  * 
  */
  
/**
* @brief SMPDeviceRequest structure
*
* This structure will be used to send the exeception info from the SMP Stack.Helper funcitons are need to extract the data
*@ingroup PMRCPProfile
*/

typedef SMPAppList* SMPExceptionInfo;
/**
* @brief SMPDeviceRequest structure
*
* This structure will be used to send the initial state variable values of the upnp device before starting the PMR using SMPPMRStart().
*@ingroup PMRCPProfile
*/

typedef SMPAppList* SMPStateVarContainer;

/**
* This structure will be used to pass parameters the callback response from the PMRCP Stack to the UI. 
* It will be used to extract the information form the response structure. 

*@ingroup PMRCPProfile
*/
typedef SMPAppList* SMPResponse;

/**
*
* This structure will be used to pass parameters the Request from the UI to the PMRCP Stack. 

*@ingroup PMRCPProfile
*/
typedef SMPAppList* SMPRequest;


/**
*
* This fucntion pointer  will be used to define the add message response call back from SMP . 

*@ingroup PMRCPProfile
* @code

void  fnSMPPMRCPAddMessageResponseCallback (IN signed int nConnectionId, IN void* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)
{
	TCHAR* actionname = NULL;
	TCHAR* pMessageID=NULL;
	TCHAR* pMessageType=NULL;
	TCHAR* pMessage=NULL;


	if( DERR_NO_ERROR!=nErr  )
	{
		printf ( ("Action [%s] Error [%d]\n"), actionname, nErr);
		return;
	}

	if(pContext == NULL)
		printf("Context is NULL\n");
	else
		unsigned int tempActionID = *(unsigned int *)pContext;

	unsigned int* nActionID = NULL;
	HSmpPMRCPGetValueOfContext(CPResponse, (SMPAny**)&nActionID);

	HSmpPMRCPGetValueOfActionName(CPResponse, &actionname);
	if(!actionname)
	{
		printf(("Invalid ActionName\n"));
		return;
	}
	printf ( (" Actionname Received- %s\n"), actionname );


	if( FALSE ==HSmpPMRCPValidateCommand(actionname,CPResponse) )
	{
		printf(("%s Add Message response validation Failed \n"),actionname);
		return;
	}
	printf(("%s response validated \n"),actionname);

	// Store values  by these functions
	if( DERR_NO_ERROR!= HSmpPMRCPGetValueOfMessageID (CPResponse,   &pMessageID))
		return;
	printf(("Message ID = %s \n"),pMessageID);
	if( DERR_NO_ERROR!= HSmpPMRCPGetValueOfMessageType (CPResponse,  &pMessageType))
		return;
	printf(("Message Type = %s\n"),pMessageType);
	if( DERR_NO_ERROR!= HSmpPMRCPGetValueOfMessage (CPResponse,  &pMessage))
		return;
	printf(("pMessage = %s\n"),pMessage);

	if( DERR_NO_ERROR!=HSmpPMRCPReleaseResources(CPResponse))
	{
		printf(("Add Message response not Released \n"));
		return;
	}
	return;
}

* @endcode
*/
typedef SMPVoid	(*  SMPPMRCPAddMessageResponseCallback )		(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
/**
*
* This fucntion pointer  will be used to define the remove message response call back from SMP . 

*@ingroup PMRCPProfile
* @code


void fnSMPPMRCPRemoveMessageResponseCallback (IN signed int nConnectionId, IN void* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr)  
{
	TCHAR* actionname = NULL;
	TCHAR* pMessageID=NULL;
	TCHAR* pMessageType=NULL;
	TCHAR* pMessage=NULL;

	if( DERR_NO_ERROR != nErr  )
	{
		return;
	}

	HSmpPMRCPGetValueOfActionName(CPResponse, &actionname);
	if(!actionname)
	{
		printf(("Invalid ActionName\n"));
		return;
	}
	printf ( (" Action name Received- %s\n"), actionname );

	if( FALSE ==HSmpPMRCPValidateCommand(actionname, CPResponse) )
	{
		printf(("Remove Message response validation failed \n"));
		return;
	}
	printf(("Remove Message response validated \n"));

	// Store values  by these functions
	if( DERR_NO_ERROR!= HSmpPMRCPGetValueOfMessageID (CPResponse,   &pMessageID))
		return;
	printf(("Message ID = %s \n"),pMessageID);
	if( DERR_NO_ERROR!= HSmpPMRCPGetValueOfMessageType (CPResponse,  &pMessageType))
		return;
	printf(("Message Type = %s\n"),pMessageType);
	if( DERR_NO_ERROR!= HSmpPMRCPGetValueOfMessage (CPResponse,  &pMessage))
		return;
	printf(("pMessage = %s\n"),pMessage);

	if( DERR_NO_ERROR!=HSmpPMRCPReleaseResources(CPResponse))
	{
		printf(("Remove Message response not Released \n"));
		return;
	}
	printf(("Remove Message response Released \n"));
	return;

}

* @endcode
*/
typedef SMPVoid	(*  SMPPMRCPRemoveMessageResponseCallback )		(IN SMPInt nConnectionId, IN SMPAny* pContext, SMPResponse CPResponse, SMP_ERROR_CODE nErr) ;
/**
*
* This fucntion pointer  will be used to define the exception information call back from SMP . 

*@ingroup PMRCPProfile
* @code


SMPVoid SMPPMRCPHandleExceptionCallback(SMPExceptionInfo ExepttionResp, SMPInt nConnectionID)
{

	SMPExceptionInfo ExceptionInfo=ExepttionResp;
	eExceptionEvents pExceptionType ;

	if( !ExceptionInfo)
		return;

	HSmpGetTypeOfException( ExceptionInfo,&pExceptionType);

	if(pExceptionType == SMP_NET_NOTIFICATION_NIC_DISCONNECTED)
	{
		SMPChar* pszIpAddress = NULL ;
		DMSAppString* pIpAddress = NULL ;
		HSmpGetNICExceptionInfo(ExceptionInfo ,&pszIpAddress);

		pIpAddress = new DMSAppString(pszIpAddress);
		StopHTTPServer(pIpAddress);	
		delete pIpAddress;
		
	}
	else if (pExceptionType == SMP_NET_NOTIFICATION_NIC_CONNECTED)
	{
		SMPChar* pszIpAddress = NULL ;
		DMSAppString* pIpAddress = NULL ;
		SMPInt nPort= 0 ;

		nPort = DMSAppGetHTTPStreamingPort();
		if ( nPort < 0  )
			return ;
	
		HSmpGetNICExceptionInfo(ExceptionInfo ,&pszIpAddress);

		pIpAddress = new DMSAppString(pszIpAddress);
		StartHTTPServer(DMSAppGetDMSConnectionID()  , pIpAddress,nPort );	
		delete pIpAddress;
	}
	HSmpReleaseExceptionResource(ExepttionResp);	

	
}

* @endcode
*/
typedef SMPVoid (*	SMPPMRCPHandleExceptionCallback )			(IN SMPInt nConnectionId, SMPExceptionInfo exceptionInfo);
/**
*
* This fucntion pointer  will be used to define notification call back of pmr devvice . 

*@ingroup PMRCPProfile
* @code

void  fnSMPPMRCPNotifyPMRStatusCallback (IN signed int nConnectionId, IN TCHAR *gpUDN, IN SMPResponse CPResponse)
{

	TCHAR* VariableName=NULL;
	TCHAR* VariableValue =NULL;
	printf(("we are in PMRCPNotifyPMRStatus \n"));


	HSmpPMRCPGetValueOfVariableName ( CPResponse,  &VariableName);
	printf(("VariableName value = %s\n"),VariableName );

	HSmpPMRCPGetValueOfVariable ( CPResponse,  &VariableValue);
	printf(("VariableValue value = %s\n"),VariableValue );
	TCHAR* pszUDN =NULL;

	HSmpPMRCPGetValueOfUDN(CPResponse,&pszUDN);
	printf(("pszUDN value = %s\n"),pszUDN );


	if( DERR_NO_ERROR!=HSmpPMRCPReleaseResources(CPResponse))
	{
		printf(("StatusNotify  response not Released \n"));
		return;
	}
	printf(("StatusNotify response Released \n"));

}

* @endcode
*/
typedef SMPVoid (*	SMPPMRCPNotifyPMRStatusCallback )			(IN SMPInt nConnectionId, IN SMPChar *pUDN, IN SMPResponse CPResponse);
/**
*
* This fucntion pointer  will be used to define device infromation of of pmr devvice . 

*@ingroup PMRCPProfile
* @code

void  fnSMPPMRCPDeviceInfoNotificationCallback (signed int nConnectionId, TCHAR *deviceUDN, SMPResponse CPResponse)
{
	TCHAR *deviceName;
	TCHAR *deviceType = NULL;
	TCHAR* eventType =NULL;
	signed int nStringLength = NULL;
	signed int nBufferLength = NULL;

	printf(("we are in PMRCPDeviceInfoNotification \n"));

	HSmpPMRCPGetEventType (CPResponse, &eventType);
	printf(("eventType value = %s\n"),eventType );

	if(wcscmp((const wchar_t*)eventType, _T("SMP_PMR_REMOVED")))
	{
		HSmpPMRCPGetValueOfDeviceName(CPResponse, &deviceName);
		printf(("deviceName value = %s\n"),deviceName );

		CString* pName = new CString(deviceName);
		CString* pUDN = new CString(deviceUDN);
		pmrDlg->AddPMR(pName, pUDN);

		delete pName;
		delete pUDN;
	}
	else
	{
		CString* pUDN = new CString(deviceUDN);
		pmrDlg->DeletePMR(pUDN);

		delete pUDN;
	}
	HSmpPMRCPGetValueOfDeviceType(CPResponse, &deviceType);
	printf(("deviceType value = %s\n"),deviceType );

	nStringLength = (SMPSize) wcslen ( deviceUDN );
	nBufferLength = nStringLength + 1;

	gpUDN = (TCHAR*) malloc ((sizeof(TCHAR)) * nBufferLength);
	wmemset(gpUDN, 0, nBufferLength);
	wmemcpy(gpUDN, deviceUDN,nStringLength);

	if( DERR_NO_ERROR!=HSmpPMRCPReleaseResources(CPResponse))
	{
		printf("DeviceNotify  response not Released \n");
		return;
	}
	printf("DeviceNotify response Released \n");
}

* @endcode
*/
typedef SMPVoid (*	SMPPMRCPDeviceInfoNotificationCallback )	(IN SMPInt nConnectionId, IN SMPChar *pUDN, IN SMPResponse CPResponse);

/**
* This Structure initializes a set of Function Pointers to callback response functions 
* whose prototypes are defined below. The UI developer must initialize this 
* structure. The developer is responsible for implementing the callback functions. Once
* the callback functions are implemented, the developer must register them with the SMP PMRCP
* stack for action callbacks by the PMRCP. When the functions are no longer required, the developer
* should de-register the function pointers.
* 
*	@see  SMPInitializeSMP(), SMPTerminateSMP()
* 
* @ingroup	PMRCPProfile
*/


/**
*@brief SMP API init structure.
* This Strcture is For registering the call backs to SMP
*/
typedef struct stSMPPMRCPInit 
{
		/**
			AddMessage call back function to be assigned to this variable for SMP Intialization
		*/
         SMPPMRCPAddMessageResponseCallback					fnAddMessageResponse;
         /**
			Remove call back function to be assigned to this variable for SMP Intialization
		*/
		SMPPMRCPRemoveMessageResponseCallback				fnRemoveMessageResponse;
         /**
			Exception call back function to be assigned to this variable for SMP Intialization
		*/
		SMPPMRCPHandleExceptionCallback					fnHandleException;
		/**
			Notify Status call back function to be assigned to this variable for SMP Intialization
		*/
		SMPPMRCPNotifyPMRStatusCallback					fnNotifyPMRStatus;
		/**
			Device Notificaiton call back function to be assigned to this variable for SMP Intialization
		*/
		SMPPMRCPDeviceInfoNotificationCallback 			fnDeviceInfoNotification;

}SMP_PMRCP_INIT_T;



/**
* The MessageID argument is unique string used to identify each message at the PMR device. 
* The MessageType argument always has ¡°text/xml;charset=&quot;utf-8&quot¡±. 
* It means the character encoding of the Message argument is UTF-8. 
* The Message argument should have XML formatted value. 
* It may contains message category, sender information, receiver information, etc.
* In In PMRCP it does not support SMPPMRCPRemoveMessageResponseCallback and SMPPMRCPNotifyPMRStatusCallback function .\n

* @param	nConnectionId
*						[IN] The unique connection id representing the PMR's connection  with the SMP STACK
* @param	pContext
*						[IN] context for the remove message 
* @param	pUDN
*						[IN] udn value of the PMR device
* @param	CPRequest
*						[IN] request to be initiated \n
It includes MessageID, MessageType, Message\n
Each argument value can be acquired with the helper functions which are supported by the action (Refer to "See also")
*							 	
*
* @return	This function returns SMP_ERROR_CODE. 
*
* @ingroup	PMRCPProfile
* <p><b>Example:</b>
* @code
void AddMessage (const TCHAR* gPMRudn, IN TCHAR* pmrCate, IN signed int DisplayType, IN signed int Year, IN signed int Month, IN signed int Day, IN signed int Hour, IN signed int Minute, IN signed int Second, IN const TCHAR* pReceiverNumber, IN const TCHAR* pSenderNumber, IN const TCHAR* pBody)
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	int nActionID = 0;
	SMPRequest InputArgument = NULL;
	TCHAR* pmrDisplayType = NULL;
	TCHAR* pmrDate = NULL;
	TCHAR* pmrYear = NULL;
	TCHAR* pmrMonth = NULL;
	TCHAR* pmrDay = NULL;
	TCHAR* pmrTime = NULL;
	TCHAR* pmrHour = NULL;
	TCHAR* pmrMinute = NULL;
	TCHAR* pmrSecond = NULL;
	TCHAR *pmrMessage =NULL;

	TCHAR* EndTimeDate = _T("2010-10-25");
	TCHAR* EndTimeTime = _T("12:30:00");

	gpUDN = (TCHAR*)gPMRudn;

	nActionID = GetNewActionID();//defined by the GUI application

	InputArgument = HSmpPMRCPAllocResources();
	if(!InputArgument )
	{
		printf("Input Argument is null\n");
		return;
	}

	pmrDisplayType = (TCHAR*) malloc ((sizeof(TCHAR)) * 8);
	pmrDate = (TCHAR*) malloc ((sizeof(TCHAR)) * 11);
	pmrYear = (TCHAR*) malloc ((sizeof(TCHAR)) * 5);
	pmrMonth = (TCHAR*) malloc ((sizeof(TCHAR)) * 3);
	pmrDay = (TCHAR*) malloc ((sizeof(TCHAR)) * 3);
	pmrTime = (TCHAR*) malloc ((sizeof(TCHAR)) * 9);
	pmrHour = (TCHAR*) malloc ((sizeof(TCHAR)) * 3);
	pmrMinute = (TCHAR*) malloc ((sizeof(TCHAR)) * 3);
	pmrSecond = (TCHAR*) malloc ((sizeof(TCHAR)) * 3);

	wmemset(pmrDisplayType, 0, 8);
	wmemset(pmrDate, 0, 11);
	wmemset(pmrYear, 0, 5);
	wmemset(pmrMonth, 0, 3);
	wmemset(pmrDay, 0, 3);
	wmemset(pmrTime, 0, 9);
	wmemset(pmrHour, 0, 3);
	wmemset(pmrMinute, 0, 3);
	wmemset(pmrSecond, 0, 3);

	if(DisplayType == 0)
		wmemcpy(pmrDisplayType,_T("Minimum"),8-1);
	else
		wmemcpy(pmrDisplayType,_T("Maximum"),8-1);

	_itow_s(Year, pmrYear, 5, 10);
	_itow_s(Month, pmrMonth, 3, 10);
	_itow_s(Day, pmrDay, 3, 10);
	wcscat(pmrDate, pmrYear);
	wcscat(pmrDate, _T("-"));
	wcscat(pmrDate, pmrMonth);
	wcscat(pmrDate, _T("-"));
	wcscat(pmrDate, pmrDay);

	_itow_s(Hour, pmrHour, 3, 10);
	_itow_s(Minute, pmrMinute, 3, 10);
	_itow_s(Second, pmrSecond, 3, 10);
	wcscat(pmrTime, pmrHour);
	wcscat(pmrTime, _T(":"));
	wcscat(pmrTime, pmrMinute);
	wcscat(pmrTime, _T(":"));
	wcscat(pmrTime, pmrSecond);

	HSmpPMRCPSetValueOfActionName(InputArgument, _T("AddMessage"));
	HSmpPMRCPSetValueOfMessageCategory(InputArgument, pmrCate);
	HSmpPMRCPSetValueOfMessageDisplayType(InputArgument, pmrDisplayType);
	HSmpPMRCPSetValueOfMessageReceivedDate(InputArgument, pmrDate);
	HSmpPMRCPSetValueOfMessageReceivedTime(InputArgument, pmrTime);
	HSmpPMRCPSetValueOfMessageReceiverNum(InputArgument, pReceiverNumber);

	if((wcscmp(pmrCate, _T("Schedule Reminder"))))
	{
		HSmpPMRCPSetValueOfMessageSenderNum(InputArgument, pSenderNumber);
		HSmpPMRCPSetValueOfMessageEndTimeDate(InputArgument, EndTimeDate);
		HSmpPMRCPSetValueOfMessageEndTimeTime(InputArgument, EndTimeTime);

	}
	if((wcscmp(pmrCate, _T("Incoming Call"))))
		HSmpPMRCPSetValueOfMessageBody(InputArgument, pBody);

	if (! HSmpPMRCPValidateCommand(_T("AddMessage"), InputArgument) )
		goto _RETURN;


	nErrorCode = SMPPMRCPAddMessage(globalConnectionID, (void*)&ActionID, gpUDN, InputArgument);

	if(DERR_NO_ERROR!=nErrorCode )
	{	
		printf("AddMessage error\n");
		goto _RETURN;
	}

	_RETURN:
		...
	
	return;	
	}

* @endcode
* @see		
After receiving the response "SMPPMRCPAddMessageResponseCallback" from the PMRCP stack, UI should show the result if it is needed.\n
The arguments for the response APIs can be acquired from following supported helper functions for "AddMessage": \n
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageID,
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageType, 
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessage\n
In addition, other functions to note are: 
<br>&nbsp;-&nbsp;AddMessage
<br>&nbsp;-&nbsp;SMP_PMR_ERROR_CODE  for Error CODES for the PMRCP 
*/
SMP_ERROR_CODE SMPPMRCPAddMessage (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar *pUDN, IN SMPRequest CPRequest) ;


/**
* The MessageID argument is unique string used to identify each message at the PMR device. 
* The MessageType argument always has ¡°text/xml;charset=&quot;utf-8&quot¡±. 
* It means the character encoding of the Message argument is UTF-8. 
* The Message argument should have XML formatted value. 
* It may contains message category, sender information, receiver information, etc.
* In In PMRCP it does not support SMPPMRCPRemoveMessageResponseCallback and SMPPMRCPNotifyPMRStatusCallback function .\n

* @param	nConnectionId
*						[IN] The unique connection id representing the PMR's connection  with the SMP STACK
* @param	pContext
*						[IN] context for the remove message 
* @param	pUDN
*						[IN] udn value of the PMR device
* @param	CPRequest
*						[IN] request to be initiated \n
It includes MessageID, MessageType, Message\n
Each argument value can be acquired with the helper functions which are supported by the action (Refer to "See also")
*							 	
*
* @return	This function returns SMP_ERROR_CODE. 
*
* @ingroup	PMRCPProfile
* @see		SMPPMRCPAddMessage
*/

SMP_ERROR_CODE SMPPMRCPRemoveMessage (IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar *pUDN, IN SMPRequest CPRequest);

/**
* This function will get PMR device list.
*
* @param 	nConnectionId:
*				[IN] connection ID of the MRCP or DMC
* @param	pResponse
*				[OUT] The value-list.
* @see
*
* @return	This function returns SMP_ERROR_CODE . 
* @remark
* <p><b>Example: </b></p>
* @code
SMP_ERROR_CODE SMPPMRCPGetPMRDeviceList ( IN SMPInt nConnectionId, OUT SMPResponse *pResponse)
{
	return SMPGetDeviceList ( nConnectionId, pResponse );
}

* @endcode
* @ingroup PMRCPProfile
*
*/

SMP_ERROR_CODE SMPPMRCPGetPMRDeviceList ( IN SMPInt nConnectionId, OUT SMPResponse *pResponse);

/**
* This function will send the MSearch for rescanning the network for the PMR.
*
* @param 	nConnectionId:
*				[IN] connection ID of the MRCP or DMC
*
* @see
* @return	This function returns SMP_ERROR_CODE. 
* @remark
* <p><b>Example: </b></p>
* @code
SMP_ERROR_CODE SMPPMRCPRescanNetwork ( IN SMPInt  nConnectionId   )
{
	SMPPMRCPRescanNetwork(nProfileId);
}
* @endcode
* @ingroup PMRCPProfile
*
*/
SMP_ERROR_CODE SMPPMRCPRescanNetwork  ( IN SMPInt  nConnectionId   );



/************************************************************************/
/*  INITIALIZE, TERMINATE, AND CONTROL..                                                                     */
/************************************************************************/


/**
* This function takes in a pointer to the structure containing the  
* function pointers to the callback function implementations defined by the API.
*
* @param	stSMPPMRInit
*				[IN] Specifies pointer to the structure containing function pointers to callback function implementations. 
* @param	pnConnectionId
*				[OUT] Connection id that the PMRCP uses to identify itself to the SMP stack
* @param	pDeviceDescripPath
*				[IN] The path of the description file for the PMRCP.
*
* @return	This function returns SMP_ERROR_CODE 
*
* @ingroup	PMRCPProfile
* <p><b>Example:</b>
* @code

void PMRCPInitialize(void)
{

// Set the callback-functions
SMP_PMRCP_INIT_T  stSMPPMRCPInit =
{
fnSMPPMRCPAddMessageResponseCallback,
fnSMPPMRCPRemoveMessageResponseCallback,
fnSMPPMRCPHandleExceptionCallback,
fnSMPPMRCPNotifyPMRStatusCallback,
fnSMPPMRCPDeviceInfoNotificationCallback
};

SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;

// Inintialize the SMP Stack..
SMPInitializeSMP (UPNP_CONFIG_FILE_PATH);

// Initialize the PMRCP Profile and register callback-function structure.
nErrorCode = SMPPMRCPInitialize(&stSMPPMRCPInit, &globalConnectionID, path);

if(nErrorCode != DERR_NO_ERROR)
{
// Print out error message and error number.
return;
}

// Start the network activity of PMRCP Profile
SMPPMRCPStart(globalConnectionID);

...
...
...


//stop the network activity of the PMR
SMPPMRStop(globalConnectionID);

// Release the PMR profile and registered callback-structure.
SMPPMRTerminate( globalConnectionID);
...
...

// Terminate the SMP stack
SMPTerminateSMP( );
}

*
* @endcode
*@see SMPPMRCPTerminate  ,  SMPPMRCPStart 		
*/
SMP_ERROR_CODE SMPPMRCPInitialize (IN SMP_PMRCP_INIT_T* stSMPPMRInit, OUT SMPInt* pnConnectionId,IN SMPChar* pDeviceDescripPath);

/**
* This function unregisters the callback function pointer and stops the PMRCP Profile.
* It MUST be called at the End of the Application Code 
*
* @param	nConnectionID: unique connection id for the PMRCP
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PMRCPProfile
*
* <p><b>Example:</b>	See the example for SMPPMRCPInitialize 
*
* @see		SMPPMRCPInitialize 
*/
SMP_ERROR_CODE SMPPMRCPTerminate(IN SMPInt nConnectionID);

/**
* This function starts the PMRCP Network Activity. 
*
* @param	nConnectionID: unique connection id for the PMRCP
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PMRCPProfile
*
* <p><b>Example:</b>	See the example for SMPPMRCPInitialize
*

* @see		SMPPMRCPInitialize ,SMPPMRCPStop  
*/
SMP_ERROR_CODE SMPPMRCPStart(IN SMPInt nConnectionID);

/**
* This function stops the PMRCP Network Activity. 
*
* @param	nConnectionID: unique connection id for the PMRCP
*
* @return	This function returns SMP_ERROR_CODE
* @ingroup	PMRCPProfile
*
* <p><b>Example:</b>	See the example for SMPPMRCPInitialize
*
* @see		SMPPMRCPInitialize, SMPPMRCPStop for registering callbacks
*/
SMP_ERROR_CODE SMPPMRCPStop(IN SMPInt nConnectionID);

/**
* This function is to register the call back information to SMP
*
* @param	stPMRCPInit
				[IN] PMR CP structure for which have call back information
*
* @return	This function returns SMPBOOL value ( TRUE/FALSE)
* @ingroup	PMRCPProfile
*
* <p><b>Example:</b>	See the example for SMPPMRCPInitialize
*
* @see		SMPPMRCPInitialize, SMPPMRCPStop for registering callbacks
*/
SMPBool  SMPPMRCPRegisterCallbacks(IN SMP_PMRCP_INIT_T *stPMRCPInit);

/**
* This function un register the call back to SMP. 
*
* @return	This function returns SMPBOOL value ( TRUE/FALSE)
* @ingroup	PMRCPProfile
*
* <p><b>Example:</b>	See the example for SMPPMRCPInitialize
*
* @see		SMPPMRCPInitialize, SMPPMRCPStop for registering callbacks
*/
SMPBool  SMPPMRCPDeregisterCallbacks( SMPVoid);

/*End of Request functions*/
#ifdef __cplusplus
	}
#endif

#endif //SMPPMRCP_UI_

