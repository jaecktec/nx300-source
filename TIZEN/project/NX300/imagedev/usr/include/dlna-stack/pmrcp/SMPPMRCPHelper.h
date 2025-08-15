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
* @file		SMPPMRCPHelper.h
* @brief	This file has declaration of all SMPMRCP Helper functions .
* @author	Hochul shin ( darkblue@samsung.com ) 	
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SMPPMRCPHELPER_H
#define SMPPMRCPHELPER_H

#include "SMPDataTypeUI.h"
#include "SMPAppList.h"
#include "SMPAppInterface.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef SMPAppList* SMPExceptionInfo;



/**
  * @defgroup PMRCPHelper	PMR Control Point Helper Functions
  * 
  */
  
/************************************************************************/
/*  Helper Functions                                                    */
/************************************************************************/

/** 
*    HELPER FUNCTIONS to extract arguments from the argument list supplied in the callback functions 
* @ingroup HelperFuct
*/


/**
* Allocate memory for the arglist
*
*
* @return	This function returns allocated SMPRequest			
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPReleaseResources  

*
* @ingroup PMRCPHelper
*
* <p><b>Example:</b>	See the example for AddMessage() ,HSmpPMRCPReleaseResources()
*/ 
SMPRequest  HSmpPMRCPAllocResources ();

/**
* Validates the correctness of the arglist for a given actionName
* actionName is one that the PMRCP can invoke on the Stack
*
* @param	actionName
*						[IN]  name of action (same as input of the callback command)
* @param	CPRequest
*						[IN]  argument list variable showing renderer StatusReasons
*				 	
*
* @return	This function returns TRUE or FALSE
*			if true, then the API implementor can extract the arguments in arglist and perform the callback function implementation
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPReleaseResources  
<br>&nbsp;-&nbsp;SMPPMRCPAddMessageResponseCallback   

*
* @ingroup PMRCPHelper
*
* <p><b>Example:</b>	See the example for  SMPPMRCPAddMessageResponseCallback()
* @code
*
void GetDeviceList()
{
	SMP_ERROR_CODE nErrorCode = DERR_UNKNOWN;
	SMPResponse CPResponse = NULL;

	nErrorCode = SMPPMRCPGetPMRDeviceList (globalConnectionID, &CPResponse);

	if(nErrorCode != DERR_NO_ERROR)
	{
		// Print out error message and error number.
		return;
	}

	TCHAR* pDeviceUDN = NULL;
	TCHAR* pDeviceName = NULL;
	TCHAR* Count =NULL;
	signed int deviceCount= 0;

	if( HSmpPMRCPValidateCommand(_T("GetDeviceList"), CPResponse) == FALSE)
	{
		printf(("GetDeviceList response not validated\n"));
		return;
	}
		if( DERR_NO_ERROR!=HSmpPMRCPReleaseResources(CPResponse))
	{
		printf(("GetDeviceList response not Released \n"));
		return;
	}
		printf(("GetDeviceList response validated\n"));
	HSmpPMRCPGetDeviceCount(CPResponse, &deviceCount);

	for (int index=0 ; index<deviceCount ; index++)
	{
		// retrieve the device information with these helper-function
		HSmpPMRCPGetDeviceUDNFromIndex (CPResponse, index, &pDeviceUDN) ;
		printf(("pDeviceUDN value = %s for index =%d \n"),pDeviceUDN,index );

		HSmpPMRCPGetDeviceNameFromIndex (CPResponse, index, &pDeviceName) ;
		printf(("pDeviceName value = %s for the index = %d\n"),pDeviceName, index);
	}

	if( DERR_NO_ERROR!=HSmpPMRCPReleaseResources(CPResponse))
	{
		printf(("GetDeviceList response not Released \n"));
		return;
	}
	printf(("GetDeviceList response Released \n"));

	return;
}
* @endcode
*/ 
SMPBool  HSmpPMRCPValidateCommand (IN SMPChar *actionName, IN SMPRequest CPRequest); 

/**
*This function releases the Memory held up by arglist and action name parameters
*
*  @param	CPRequest
*						[IN]  argument list provided by the callback request(action)
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see	HSmpPMRCPValidateCommand 
*			
* @ingroup PMRCPHelper
*
* <p><b>Example:</b>See the example for HSmpPMRCPValidateCommand()
*/ 
SMP_ERROR_CODE  HSmpPMRCPReleaseResources (IN SMPRequest CPRequest);


/**
*This function sets the Action Name from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	actionName
*						[IN] value of the action name
*				 	
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*			
* @see		
<br>&nbsp;-&nbsp; SMPPMRCPAddMessage   

*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfActionName (IN SMPRequest CPRequest, IN SMPChar *actionName);

/**
*This function sets the MessageID from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[IN] value of the parameter MessageID
*				 	
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*			
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage   

*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageID (IN SMPRequest CPRequest, IN const SMPChar *PMRMessageID);

/**
* This function set the MessageType from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageType
*						[IN] value of parameter MessageType
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageType (IN SMPRequest CPRequest, IN const SMPChar *PMRMessageType);

/**
* This function sets the Message from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessage
*						[IN] value of parameter Message
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessage (IN SMPRequest CPRequest, IN const SMPChar *PMRMessage);

/**
* This function sets the Message Category from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessage
*						[IN] value of Message Category
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageCategory (IN SMPRequest CPRequest, IN SMPChar *PMRMessage);

/**
* This function sets the Message Display Type from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessage
*						[IN] value of Message Display Type
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageDisplayType (IN SMPRequest CPRequest, IN SMPChar *PMRMessage);

/**
* This function sets the Message Received Date from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessage
*						[IN] value of Message Received Date
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageReceivedDate (IN SMPRequest CPRequest, IN SMPChar *PMRMessage);

/**
* This function sets the Message Received Time from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message Received Time
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageReceivedTime (IN SMPRequest CPRequest, IN SMPChar *VarValue);

/**
* This function sets the Message Received Name from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message Received Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageReceiverName (IN SMPRequest CPRequest, IN const SMPChar *VarValue);

/**
* This function sets the Message Received Number from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message Received Number
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageReceiverNum (IN SMPRequest CPRequest, IN const SMPChar *VarValue);

/**
* This function sets the Message Sender Name from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message Sender Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageSenderName (IN SMPRequest CPRequest, IN const SMPChar *VarValue);

/**
* This function sets the Message Sender Number from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message Sender Number
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageSenderNum (IN SMPRequest CPRequest, IN const SMPChar *VarValue);

/**
* This function sets the Message EndTime Date from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message EndTime Date
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageEndTimeDate (IN SMPRequest CPRequest, IN const SMPChar *VarValue);

/**
* This function sets the Message EndTime Time from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message EndTime Time
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageEndTimeTime (IN SMPRequest CPRequest, IN const SMPChar *VarValue);

/**
* This function sets the Message Subject from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message Subject
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageSubject (IN SMPRequest CPRequest, IN const SMPChar *VarValue);

/**
* This function sets the Message Location from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message Location
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageLocation (IN SMPRequest CPRequest, IN const SMPChar *VarValue);

/**
* This function sets the Message Body from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	VarValue
*						[IN] value of Message Body
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPSetValueOfMessageBody (IN SMPRequest CPRequest, IN const SMPChar *VarValue);

/**
* This function sets the Message Body from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	pEvent
*						[IN]  Events
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/
SMP_ERROR_CODE  HSmpPMRCPSetEventType (IN SMPRequest CPRequest,IN const SMPChar* pEvent);

/**
* This function sets the Message Body from the CPRequest
*
* @param	arglist
*						[IN]  arglist will be listed by the following argument
* @param	pUDN
*						[IN]  udn value
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/
SMP_ERROR_CODE  HSmpPMRCPSetValueOfUDN (IN SMPResponse arglist, IN SMPChar *pUDN);


/**
* This function gets the Message Category from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Category
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>
* @code
*	SMP_ERROR_CODE PMRCPSendAction(IN SMPInt nConnectionId, IN SMPAny* pContext, IN SMPChar *pUDN, IN SMPRequest CPRequest ,IN SMPChar* ServiceType, SMPChar* ActionName)
{
	SMP_ERROR_CODE	nErrorCode = DERR_UNKNOWN;
	SMPRequest 			pRequest = NULL;

	SMPChar* PMRMessageID = _T("18800");
	SMPChar* PMRMessageType = _T("text/xml; charset=&quot;utf-8&quot;");

	if(!ActionName || !ServiceType)
	{
		SMPPrintf("PMR Action name or Service Type is not wrong!!");
		return DERR_INVALID_PARAM;
	}

	HSmpPMRCPSetValueOfMessageID(CPRequest, PMRMessageID);
	HSmpPMRCPSetValueOfMessageType(CPRequest, PMRMessageType);
	HSmpPMRCPSetValueOfMessage(CPRequest, _T(""));

	SMPChar* pmrCate = NULL;
	SMPChar* pmrDisplayType = NULL;
	SMPChar* pmrDate = NULL;
	SMPChar* pmrTime = NULL;
	SMPChar* pReceiverNumber = NULL;
	SMPChar* pSenderNumber = NULL;
	SMPChar* EndTimeDate = NULL;
	SMPChar* EndTimeTime = NULL;
	SMPChar* pBody = NULL;
		

	HSmpPMRCPGetValueOfMessageCategory (pArgumentList, &pmrCate);
	HSmpPMRCPGetValueOfMessageDisplayType (pArgumentList, &pmrDisplayType);
	HSmpPMRCPGetValueOfMessageReceivedDate (pArgumentList, &pmrDate);
	HSmpPMRCPGetValueOfMessageReceivedTime (pArgumentList, &pmrTime);
	HSmpPMRCPGetValueOfMessageReceiverNum (pArgumentList, &pReceiverNumber);
	HSmpPMRCPGetValueOfMessageSenderNum (pArgumentList, &pSenderNumber);
	HSmpPMRCPGetValueOfMessageEndTimeDate (pArgumentList, &EndTimeDate);
	HSmpPMRCPGetValueOfMessageEndTimeTime (pArgumentList, &EndTimeTime);
	HSmpPMRCPGetValueOfMessageBody (pArgumentList, &pBody);

}

* @endcode
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageCategory (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Display Type from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Display Type
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageDisplayType (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Received Date from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Received Date
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageReceivedDate (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Received Time from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Received Time
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageReceivedTime (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Receiver Name from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Receiver Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageReceiverName (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Receiver Number from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Receiver Number
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageReceiverNum (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Sender Name from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Sender Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageSenderName (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Sender Number from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Sender Number
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageSenderNum (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message EndTime Date from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message EndTime Date
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageEndTimeDate (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message EndTime Time from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message EndTime Time
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageEndTimeTime (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Subject from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Subject
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageSubject (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Location from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Location
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageLocation(IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Body from the CPRequest
*
* @param	CPRequest
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message Body
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetValueOfMessageCategory
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageBody (IN SMPRequest CPRequest, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message ID from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageID
*						[OUT] value of Message ID
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessageResponseCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageID (IN SMPResponse CPResponse, OUT SMPChar **PMRMessageID);

/**
* This function gets the Message Type from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessageType
*						[OUT] value of Message Type
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessageResponseCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPGetValueOfMessageCategory() ,SMPPMRCPAddMessage
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessageType (IN SMPResponse CPResponse, OUT SMPChar **PMRMessageType);

/**
* This function gets the Message from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	PMRMessage
*						[OUT] value of Message
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessageResponseCallback ,SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessageResponseCallback() ,SMPPMRCPAddMessage
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfMessage (IN SMPResponse CPResponse, OUT SMPChar **PMRMessage);

/**
* This function gets the Value Of UDN Time from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	pUDN
*						[OUT]  Value Of UDN
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPNotifyPMRStatusCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPNotifyPMRStatusCallback() ,SMPPMRCPAddMessage
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfUDN (IN SMPResponse CPResponse, OUT SMPChar **pUDN);

/**
* This function gets the value of Device Name from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	DeviceName
*						[OUT] value of Device Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPNotifyPMRStatusCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPNotifyPMRStatusCallback() ,SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfDeviceName (IN SMPResponse CPResponse, OUT SMPChar **DeviceName);

/**
* This function gets the Value Of Variable Name from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	pStateVariableName
*						[OUT] Value Of Variable Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPNotifyPMRStatusCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPNotifyPMRStatusCallback() ,SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfVariableName (IN SMPResponse CPResponse, OUT SMPChar **pStateVariableName);

/**
* This function gets the Value Of Device Type from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	DeviceType
*						[OUT] Value Of Device Type
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPNotifyPMRStatusCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPNotifyPMRStatusCallback() ,SMPPMRCPAddMessage()*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfDeviceType (IN SMPResponse CPResponse, OUT SMPChar **DeviceType);

/**
* This function gets the Value Of Variable from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	pStateVariableValue
*						[OUT] Value Of Variable
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPNotifyPMRStatusCallback
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPNotifyPMRStatusCallback() 
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfVariable  (IN SMPResponse CPResponse, OUT SMPChar **pStateVariableValue);

/**
* This function gets the State Variable Value from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	pStateVariableValue
*						[OUT] value of State Variable
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPGetStateVariableValue , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPNotifyPMRStatusCallback() SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetStateVariableValue  (IN SMPResponse CPResponse, OUT SMPChar **pStateVariableValue);

/**
* This function gets the Value Of Variable Default Value from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	VariableDefaultValue
*						[OUT] Value Of Variable Default Value
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfVariableDefaultValue  ( IN SMPResponse  CPResponse,    OUT SMPChar **  VariableDefaultValue  );

/**
* This function gets the Device Count from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	DeviceCount
*						[OUT] value of Device Count
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetDeviceCount  (SMPResponse CPResponse, OUT SMPInt*  DeviceCount);

/**
* This function gets Device UDN From Index from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	iDeviceIndex
*						[IN] value of Device Index
* @param	pDeviceUDN
*						[OUT] value of Device UDN
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPValidateCommand , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPValidateCommand() SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetDeviceUDNFromIndex (SMPResponse CPResponse, IN SMPInt iDeviceIndex, OUT SMPChar **pDeviceUDN); 

/**
* This function gets Device Name From Index from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	iDeviceIndex
*						[IN] value of Device Index
* @param	eDeviceName
*						[OUT] value of Device name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;HSmpPMRCPValidateCommand , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPValidateCommand() SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetDeviceNameFromIndex (SMPResponse CPResponse, IN SMPInt iDeviceIndex, OUT SMPChar **eDeviceName);

/**
* This function gets the Event Type from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	Event
*						[OUT] value of Event Type
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPDeviceInfoNotificationCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPValidateCommand() SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetEventType (SMPResponse CPResponse, OUT SMPChar **Event);

/**
* This function gets the Value Of ActionName from the CPResponse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	actionName
*						[OUT] Value Of ActionName
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessageResponseCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPValidateCommand() SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfActionName (IN SMPResponse CPResponse, OUT SMPChar **actionName);

/**
* This function gets the Value Of Context from the CPResonse
*
* @param	CPResponse
*						[IN]  arglist will be listed by the following argument
* @param	pContext
*						[OUT] Value Of Context
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessageResponseCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPValidateCommand() SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetValueOfContext(IN SMPResponse CPResponse ,OUT SMPAny** pContext);

/**
* This function gets Action ID from the CPRequest
*
* @param	exceptionInfo
*						[IN]  exception list
* @param	nActionID
*						[OUT] value of Action ID
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMRCP Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRCPAddMessageResponseCallback , SMPPMRCPAddMessage
*
* @ingroup PMRCPHelper
* <p><b>Example:</b>See the example for HSmpPMRCPValidateCommand() SMPPMRCPAddMessage()
*/ 
SMP_ERROR_CODE  HSmpPMRCPGetActionId(IN SMPExceptionInfo exceptionInfo,OUT SMPInt* nActionID);
#ifdef __cplusplus
}
#endif
#endif //SMPPMRCPHELPER_H

