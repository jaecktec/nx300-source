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
* @file		SMPPMRHelper.h
* @brief	Helper functions to be used / used while programing the PMR Device Profile
* @author	hochul shin ( darkblue@samsung.com ) 	
* @version	$1.0$
*/
/**
	This file gives the helper functions to be used by PMR Device in SMP
*/
/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SMPPMRHELPER_H
#define SMPPMRHELPER_H


#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"  

/**
  * @defgroup PMRDeviceHelper	PMR Control Device Helper function
  * 
  */
  
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/** 
*    HELPER FUNCTIONS to extract arguments from the argument list supplied in the callback functions 
* @ingroup HelperFuct
*/

	/**
	* Validates the correctness of the argList for a given actionName
	* actionName is one that the PMR can invoke on the TV renderer
	*
	* @param	actionName
	*						[IN]  name of action (same as input of the callback command)
	* @param	argList
	*						[IN]  string variable showing renderer StatusReasons
	*				 	
	*
	* @return	This function returns TRUE or FALSE
	*			if true, then the TV Device can extract the arguments in argList and perform the callback function implementation
	*
	* @see		
	<br>&nbsp;-&nbsp;HSmpPMRReleaseResources  
	<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

	*
	* @ingroup PMRDeviceHelper
	*
	* <p><b>Example:</b>	See the example for SMPPMRAddMessageCallback()
	*/ 
SMPBool  HSmpPMRValidateCommand (IN SMPChar *actionName, IN SMPRequest argList);

/**
*This function releases the Memory held up by argList and action name parameters
*
*  @param	argList
*						[IN]  argument list provided by the callback request(action)
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see	HSmpPMRValidateCommand 
*			
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()
*/ 
SMP_ERROR_CODE HSmpPMRReleaseResources (IN SMPRequest argList);

/**
*This function gets the MessageID from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRMessageID
*						[OUT] value of the parameter MessageID
*				 	
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*			
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*
* @ingroup PMRDeviceHelper
* <p><b>Example:</b> See the example for SMPPMRAddMessageCallback()
*/ 
SMP_ERROR_CODE HSmpPMRGetMessageID (IN SMPRequest argList, OUT SMPChar **PMRMessageID);

/**
* This function extracts the MessageType from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRMessageType
*						[OUT] value of parameter MessageType
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback
*
* @ingroup PMRDeviceHelper
* <p><b>Example:</b> See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetMessageType (IN SMPRequest argList, OUT SMPChar **PMRMessageType);

/**
* This function extracts the Message from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRMessage
*						[IN] value of parameter Message
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback
*
* @ingroup PMRDeviceHelper
* <p><b>Example:</b> See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetMessage (IN SMPRequest argList, OUT SMPChar **PMRMessage);

/**
* This function extracts the ActionName PresetName from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	ActionName
*						[OUT] value of the parameter ActionName
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetValueOfActionName(IN SMPRequest argList, OUT SMPChar **  ActionName);

/**
* This function extracts the Category from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Category
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()
*
*/ 
SMP_ERROR_CODE HSmpPMRGetCategory (IN SMPRequest argList, OUT SMPChar **PMRCate);


/**
* This function extracts the Display Type from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Display Type
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetDisplayType (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Received Date from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Received Date
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetRecDate (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Received Time from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Received Time
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetRecTime (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Receiver Number from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Receiver Number
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetRecNum (IN SMPRequest argList, OUT SMPChar **PMRCate);
/**
* This function extracts the Receiver Name from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Receiver Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 

SMP_ERROR_CODE HSmpPMRGetRecName (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Sender Number from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Sender Number
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetSenNum (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Sender Name from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Sender Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetSenName (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Body from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Body
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetBody (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Subject from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Subject
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetSubject (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Location from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Location
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetLocation (IN SMPRequest argList, OUT SMPChar **PMRCate);



/**
* This function extracts the Call Date from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Call Date
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetCallDate (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Call Time from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Call Time
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetCallTime (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Callee Number from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Callee Number
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetCalleeNum (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Callee Name from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Callee Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetCalleeName (IN SMPRequest argList, OUT SMPChar **PMRCate);



/**
* This function extracts the Caller Number from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Caller Number
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetCallerNum (IN SMPRequest argList, OUT SMPChar **PMRCate);


/**
* This function extracts the Caller Name from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Caller Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetCallerName (IN SMPRequest argList, OUT SMPChar **PMRCate);



/**
* This function extracts the Start Date from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Start Date
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetStartDate (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Start Time from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Start Time
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetStartTime (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the End Date from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the End Date
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()
*/ 
SMP_ERROR_CODE HSmpPMRGetEndDate (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the End Time from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the End Time
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetEndTime (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Owner Number from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Owner Number
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetOwnerNum (IN SMPRequest argList, OUT SMPChar **PMRCate);

/**
* This function extracts the Owner Name from the argList
*
* @param	argList
*						[IN]  argument list provided by the callback request(action)
* @param	PMRCate
*						[OUT] value of the Owner Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE HSmpPMRGetOwnerName(IN SMPRequest argList, OUT SMPChar **PMRCate);

//ACL
#if defined(ENABLE_ACL) //ENABLE_ACL
SMP_ERROR_CODE
HSmpPMRGetACLDeviceName (IN SMPRequest argList, OUT SMPChar **DeviceName);
SMP_ERROR_CODE
HSmpPMRGetACLIPAddr (IN SMPRequest argList, OUT SMPChar **IPAddr);
SMP_ERROR_CODE
HSmpPMRGetACLMacADDR (IN SMPRequest argList, OUT SMPChar **ACLMacAddr);
SMP_ERROR_CODE
HSmpPMRGetACLEventType (IN SMPRequest argList, OUT SMPInt *ACLEventType);
SMP_ERROR_CODE
HSmpPMRGetACLTYPE (IN SMPRequest argList, OUT SMPInt *ACLTYPE);
#endif // ENABLE_ACL


/**
* This function validates the action from the argList
*
* @param	argList
*						[IN]  argument  list
* @param	actionName
*						[IN] action name 
*				 	
*
* @return	This function returns SMPBool(TRUE/FALSE) for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMPBool HSmpPMRMBSValidateMessageID (IN SMPChar *actionName, IN SMPRequest argList);
/**
* This function validate the arglist by the PMRMessage ID
*
* @param	PMRMsgID
*						[IN] Message ID of the Message
* @param	argList
*						[IN]  Argument list recevied in the call back
*				 	
*
* @return	This function returns SMPBool(TRUE/FALSE) for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMPBool HSmpPMRMBSValidateMessageType (IN SMPChar *PMRMsgID, IN SMPRequest argList);
/**
* This function returns the xml argument value from the given parameters
*
* @param	OutTag
*						[IN]  Parent Tag 
* @param	InTag
*						[IN] child tag if any
* @param	PMRMsg
*						[IN] xml message 			 	
*
* @return	This function returns NULL or value for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>
* @code
*	SMPint TestCode(SMPChar* PMRMsg)
	{
			PMRCategory = HSmpPMRGetXMLTagValue(_T("Category"), NULL, PMRMsg);
			SMPString* pTempCate = new SMPString(PMRCategory);
			if(!(pTempCate->Compare(_T("SMS"))))
			{
				...
			}
	
	}
* @endcode
*/ 
SMPChar* HSmpPMRGetXMLTagValue (IN const SMPChar *OutTag, IN const SMPChar *InTag, IN SMPChar *PMRMsg);
/**
* This function creates the argument list from the PMR Message
*
* @param	argList
*						[IN]  argument list to be created
* @param	PMRMsg
*						[OUT] pmr msage to from which argment list to be created
*				 	
*
* @return	This function returns void
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMPVoid HSmpPMRCreatMsgList(SMPRequest argList, SMPChar* PMRMsg);




/**
* This function extracts the Exception Name  from the argList
*
* @param	exceptionInfo
*						[IN]  Exception list
* @param	exceptionName
*						[OUT] value of the Exception Name
*				 	
*
* @return	This function returns SMP_ERROR_CODE for use by PMR Stack
*
* @see		
<br>&nbsp;-&nbsp;SMPPMRAddMessageCallback   

*	
* @ingroup PMRDeviceHelper
*
* <p><b>Example:</b>See the example for SMPPMRAddMessageCallback()

*/ 
SMP_ERROR_CODE  HSmpPMRGetValueOfExceptionName (IN SMPExceptionInfo exceptionInfo, OUT SMPChar **exceptionName);

#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif // SMPPMRHELPER_H


