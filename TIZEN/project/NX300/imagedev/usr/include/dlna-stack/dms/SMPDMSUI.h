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
*
* @file		SMPDMSUI.h		
* @brief	       
* @author	 Ashok Channa (ashok.channa@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef SMPDMSUI_H
#define SMPDMSUI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"

/**
*
* @defgroup SMPDMSUIAPI SMPDMSUI APIs
*	@{
*/

/**
* @defgroup DMSRequestCallback DMS Request Callback
*
*
*/

/**
* @defgroup DMSEventNotification Event Notification Functions
*
*
*/

/**
* @defgroup DMSMiscFunc Miscelleneous Functions
*
*
*/

/**
* @defgroup DMSResponse DMS Response API Functions
*
*
*/

/**
* @defgroup DMSControl DMS Control Functions
*
*
*/

/**
* @defgroup SMPDMSAPI DMS UI API Functions
*
*
*/

/**
* @}
*/

 /**
   * This is the prototype of the callback given by DMS application to the DMS Stack. This callback is invoked in case of any CDS action request on the DMS Stack.\n
   *
   * @param	nConnectionID:
   *				[IN] The connection ID of this particular profile Connection 
   *
   * @param	ActionId:
   *				[IN] The Unique Action ID of this particular action. 
   *   
   * @param 	devRequest:
   *				[IN]	The input argument list. This contains the ipaddress,action name, action's input parameters
   *
   * @return 	This function returns void \n
   *
   * @see
   * @remark	The flow is explained in example section
   * @ingroup DMSRequestCallback
   *
   * <p><b>Example:</b>
   * @code
   SMPvoid CDSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest)
   {
	/// Validate the request here
	SMPChar* actionName = NULL; 
	HSmpDMSGetActionName(devRequest,&actionName);
	pszActionName = new DMSAppString(actionName);

	SMPChar* ipAddress = NULL; 
	HSmpDMSGetCPIPAddress(devRequest,&ipAddress);
	pszIPAddress = new DMSAppString(ipAddress);

	stArgument* pArgFromStack = NULL;
	AppArgumentList* pArgForApp = NULL;
	DMSCDSList* pListForApp = NULL;
	DMSActionArguments pIterator = NULL;

	HSmpDMSGetActionArgumentList(devRequest,&pIterator); /// Returns the action input argument as a list
	pArgFromStack = (stArgument*)SMPListGetCurrentItemData(pIterator);
	while( pArgFromStack != NULL )
	{
		pArgForApp = new AppArgumentList();
		pArgForApp->pszName = new SMPString(pArgFromStack->pArgumentName);
		pArgForApp->pszValue = new SMPSString(pArgFromStack->pArgumentVal);

		pListForApp->AddItem(pArgForApp);
		pIterator = SMPListGetNextItem(pIterator);	
		pArgFromStack = (stArgument*)SMPListGetCurrentItemData(pIterator);
	}

	HSmpDMSReleaseUIRequestData(devRequest); 

	/// Processes the action

	delete pszIPAddress;
	delete pszActionName;     
      		
   }
   * @endcode   
   */
typedef SMPVoid (*DMSHandleCDSActionRequest)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);


 /**
   * This is the prototype of the callback given by DMS application to the DMS Stack. This callback is invoked in case of any CMS action request on the DMS Stack.\n
   *
   * @param	nConnectionID:
   *				[IN] The connection ID of this particular profile Connection 
   *
   * @param	ActionId:
   *				[IN] The Unique Action ID of this particular action. 
   *   
   * @param 	devRequest:
   *				[IN]	The input argument list. This contains the ipaddress,action name, action's input parameters
   *
   * @return 	This function returns void \n
   *
   * @see
   * @remark	The flow is explained in example section
   * @ingroup DMSRequestCallback
   *
   * <p><b>Example:</b>
   * @code
   SMPvoid CMSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest)
   {
	/// Validate the request here
	SMPChar* actionName = NULL; 
	HSmpDMSGetActionName(devRequest,&actionName);
	pszActionName = new DMSAppString(actionName);

	SMPChar* ipAddress = NULL; 
	HSmpDMSGetCPIPAddress(devRequest,&ipAddress);
	pszIPAddress = new DMSAppString(ipAddress);

	stArgument* pArgFromStack = NULL;
	AppArgumentList* pArgForApp = NULL;
	DMSCDSList* pListForApp = NULL;
	DMSActionArguments pIterator = NULL;

	HSmpDMSGetActionArgumentList(devRequest,&pIterator); /// Returns the action input argument as a list
	pArgFromStack = (stArgument*)SMPListGetCurrentItemData(pIterator);
	while( pArgFromStack != NULL )
	{
		pArgForApp = new AppArgumentList();
		pArgForApp->pszName = new SMPString(pArgFromStack->pArgumentName);
		pArgForApp->pszValue = new SMPSString(pArgFromStack->pArgumentVal);

		pListForApp->AddItem(pArgForApp);
		pIterator = SMPListGetNextItem(pIterator);	
		pArgFromStack = (stArgument*)SMPListGetCurrentItemData(pIterator);
	}

	HSmpDMSReleaseUIRequestData(devRequest); 

	/// Processes the action

	delete pszIPAddress;
	delete pszActionName;     
      		
   }
   * @endcode   
   */
typedef SMPVoid (*DMSHandleCMSActionRequest)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

 /**
	* This is the prototype of the callback given by DMS application to the DMS Stack. This callback is invoked in case of any exceptions in the SMP DMS Stack. \n
	*
	* @param 	ExepttionResp:
	*				[IN]	The exception list.
	*
	* @param	nConnectionID:
	*				[IN] The connection ID of this profile 
	*
	* @return 	This function returns void \n
	*
	* @see
	* @remark	None
	* @ingroup DMSNotification
	* @see
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ExceptionCallback(SMPExceptionInfo ExepttionResp, SMPInt nConnectionID)
	{

		SMPExceptionInfo ExceptionInfo=ExepttionResp;
		eExceptionEvents pExceptionType ;

		if( !ExceptionInfo)
			return;

		HSmpGetTypeOfException( ExceptionInfo,&pExceptionType);

		if(pExceptionType == SMP_NET_NOTIFICATION_NIC_DISCONNECTED)
		{
			//Handle NIC Exception...
			
		}
		else if (pExceptionType == SMP_NET_NOTIFICATION_NIC_CONNECTED)
		{
			//Handle NIC Exception...
		}
		
		....
		
		HSmpReleaseExceptionResource(ExepttionResp);	

		
	}
	* @endcode
	*
	*/
typedef SMPVoid (*DMSSMPExceptionCallback)(IN SMPExceptionInfo ExepttionResp,IN SMPInt nConnectionID);


// edward 2012.08.21 merge from D3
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
//Apply ACL for DMS.. add by jaekyung on 2012/07/11
typedef SMPVoid  (*DMSSMPAclNotificationCallback)(IN SMPInt nConnectionId,IN SMPRequest devRequest);





 /**
	* @brief SMP HTTP API init structure
	* This is the structure that contains the callbacks of the DMS application. This structure is passed while initialising the DMS profile. 
	*
	*/ 
typedef struct stSMPDMSInit 
{
 	DMSHandleCDSActionRequest   fnCDSActionRequest;				/**<  This is the pointer to action request callback function. */

	 DMSHandleCMSActionRequest  fnCMSActionRequest;				/**<  If this variable is set as NULL then this service is handled within the profile itself. */

	DMSSMPExceptionCallback	fnCDSExceptionCallback;				/**<  This is the pointer to the exception callback function. */

// edward 2012.08.21 merge from D3
	//Apply ACL for DMS.. add by jaekyung on 2012/07/11
	DMSSMPAclNotificationCallback fnAclNotification;  /** This is the pointer to the acl ( Access control list) callback function. */ 
} SMP_DMS_INIT_T;


 /**
	* This function updates the state variable of DMS. \n
	*
	* @param 	nConnectionID:
	*				[IN]	The connection ID
	*
	* @param	pServiceType:
	*				[IN] The service type of the state variable 
	*
	* @param	pStateVariableName:
	*				[IN] The state variable name 
	*
	* @param	pStateVariableVal:
	*				[IN] The state variable value 
	*
	* @return 	SMP_ERROR_CODE - returns the error code.\n
	*
	* @see SMPDMSGetStateVariableValue
	* @remark	This function can be used to event the state variables to the CP
	* @ingroup DMSEventNotification
	* @see
	*
	* <p><b>Example:</b>
	* @code
	*
	Following example shows how to update the TransferIds state variable:
	SMPBool SendTransferIDEvent( DMSAppString* pszTransferIDCSVList  )
	{
		const SMPChar* pTIDVarName 	= _T("TransferIDs") ;
		const SMPChar* pServiceType	= _T("urn:schemas-upnp-org:service:ContentDirectory");	

		if ( NULL == pszTransferIDCSVList )
		{
			return FALSE ;
		}

		SMPDMSUpdateStateVariableValue(gnCDSConnectionID,pServiceType, pTIDVarName,(SMPChar*)pszTransferIDCSVList->ReadString());
		return TRUE ;
	}
	* @endcode
	*
	*/
SMP_ERROR_CODE SMPDMSUpdateStateVariableValue (	IN SMPUint nConnectionID , INCONST SMPChar*	pServiceType,
																				IN const SMPChar*	pStateVariableName,
																				IN SMPChar*	pStateVariableVal );

 /**
	* This function gets the state variable value of DMS. \n
	*
	* @param 	nConnectionID:
	*				[IN]	The connection ID
	*
	* @param	pServiceType:
	*				[IN] The service type of the state variable 
	*
	* @param	pStateVariableName:
	*				[IN] The state variable name 
	*
	* @param	pStateVariableVal:
	*				[OUT] The state variable value 
	*
	* @return 	SMP_ERROR_CODE - returns the error code.\n
	*
	* @see SMPDMSUpdateStateVariableValue
	* @remark	None
	* @ingroup DMSEventNotification
	* @see
	*
	* <p><b>Example:</b>
	* @code
	*
	GetStateVariableValue(INCONST SMPChar*	pServiceType, INCONST SMPChar*	pStateVariableName)
	{
		if( pServiceType == NULL || pStateVariableName == NULL)
		{
			return NULL;
		}

		SMP_ERROR_CODE eError = DERR_NO_ERROR ;
		SMPChar* pSVValue = NULL;

		eError = SMPDMSGetStateVariableValue(gnCDSConnectionID, (SMPChar*)pServiceType, (SMPChar*)pStateVariableName, &pSVValue);

		if(eError == DERR_NO_ERROR)
		{
			DMSAppString* pOutStr = NULL ;
			pOutStr = new DMSAppString(pSVValue) ;
			DMSAppMemFree(pSVValue) ;
			return pOutStr ;
		}
		else
		{
			return NULL;
		}
	}
	* @endcode
	*
	*/
SMP_ERROR_CODE SMPDMSGetStateVariableValue (	IN SMPUint nConnectionID , INCONST SMPChar*	pServiceType,
																				IN const SMPChar*	pStateVariableName,
																				OUT SMPChar**	pStateVariableVal );

 /**
	* This function gets the tag value from the device decription file. \n
	* Currently this routine supports changing the Friendly name only.
	*
	* @param 	nConnectionID:
	*				[IN]	The Connection ID
	*
	* @param	pTagName:
	*				[IN] The tag name in the description file 
	*
	* @param	pTagValue:
	*				[OUT] The tag value 
	*
	* @return 	SMP_ERROR_CODE - returns the error code.\n
	*
	* @see SMPDMSGetDescFieldValue
	* @remark	This function is used to change the values such as friendly name, device UDN etc in the device description file. 
	* @ingroup DMSMiscFunc
	* @see
	*
	* <p><b>Example:</b>
	* @code
	*
	Following example shows how to use this API to Set/Change the friendly name of the device.
	SetDeviceName(char *dmsName)
	{
		SMPInt ConnectionId = gDMSConnectionID;//Connection Id of the Device's profile
		return SMPDMSSetDescFieldValue(ConnectionId, "friendlyName", (SMPChar*)dmsName) ;
	}
	* @endcode
	*
	*/
SMP_ERROR_CODE SMPDMSSetDescFieldValue(IN SMPUint nConnectionID, IN SMPChar* pTagName,  IN SMPChar* pTagValue);

	/**
	* This function sets the tag value in the decription file. \n
	*
	* @param 	nConnectionID:
	*				[IN]	The Connection ID
	*
	* @param	pTagName:
	*				[IN] The tag name in the description file 
	*
	* @param	pTagValue:
	*				[IN] The tag value 
	*
	* @return 	SMP_ERROR_CODE - returns the error code.\n
	*
	* @see SMPDMSSetDescFieldValue
	* @remark	None
	* @ingroup DMSMiscFunc
	* @see
	*
	* <p><b>Example:</b>
	* @code
	*
	Following example shows how to use this API to Get the UDN of the device.
	SMPChar* GetDeviceUDN()
	{
		SMPChar *pDeviceUDN = NULL;
		SMPInt ConnectionId = gDMSConnectionID;//Connection Id of the Device's profile
		return SMPDMSGetDescFieldValue(ConnectionId,"UDN", &pDeviceUDN);
	}

	* @endcode
	*
	*/
SMP_ERROR_CODE SMPDMSGetDescFieldValue(IN SMPUint nConnectionID, IN SMPChar* pTagName, OUT SMPChar** pTagValue);

 /**
   * This function send the response to the DMS action. The complete soap body is sent as a buffer and the DMS Stack constructs the response 
   * message with the required HTTP headers and sends the response. The DMS UI Application receives the action request through the action request 
   * callback, processes the action constructs the soap body and sends the soap response using this function. This function is used to send the action 
   * response in case of success and also error
   *
   * @param 	nConnectionID:
   *				[IN]	The Connection ID of this particular connection. 
   *
   * @param	actionID:
   *				[IN] The action ID of this particular response. The Action ID is given by the Stack using the callback. 
   *
   * @param	soapBody:
   *				[OUT] The soap body of the response. 
   *
   * @return 	SMP_ERROR_CODE - returns the error code.\n
   *
   * @see DMSHandleCDSActionRequest
   * @remark	The payload is the complete action response packet including the HTTP header and the soap body
   * @ingroup DMSResponse
   * @see
	*
	* <p><b>Example:</b>
	* @code
	*
	SendResponsePacket(SMPInt nConnectionId,SMPInt ActionId, SOAPAppMessage* pSOAPBody)
	{

		if ( pSOAPBody != NULL )
		{
			DMSAppString* pSoap = DMSAppConversions::DMSAppConvertUTF8ToDMSAppStringMA(pSOAPBody->ReadSOAPBody());

			if(pSoap == NULL)
			{
				DMSAppPrintfA("[UPnPAppCDS::__SendResponsePacket] No SOAPBody!!! \n");
				return FALSE;
			}

			SMPChar* pSoapMsg = pSoap->GetString();

			SMPDMSSendResponse(nConnectionId, ActionId, pSoapMsg);	

			delete pSoap; pSoap = NULL; 

			return TRUE;
		}

		return FALSE;		

	}


	* @endcode
	*
	*/
SMP_ERROR_CODE SMPDMSSendResponse( IN SMPInt nConnectionID, IN SMPUint actionID, IN SMPChar* soapBody );

/**********************************************
*      Initialization and Stopping Functions    *
**********************************************/

 /**
   * This function is used to initialize the DMS profile.\n
   *
   * @param 	dmsInitCallback:
   *				[IN]	The callback given by the DMS application.
   *
   * @param 	pszConfigPath:
   *				[IN]	The description file path of DMS xml files. 
  *
   * @param	nConnectionID:
   *				[OUT] The connection ID for this particular profile.
  *			
   * @return 	SMP_ERROR_CODE - returns the error code.\n
  *
   * @see SMPDMSTerminate,SMPDMSStart, SMPDMSStop
   * @remark	None
   * @ingroup DMSControl
   * <p><b>Example:</b>
   * @code
   
   // Declaration of the implementation functions which are corresponding to registered callback functions.
   static SMPVoid DMSCDSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);  
   static SMPVoid DMSCMSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);    
   static SMPVoid ExceptionCallback( SMPExceptionInfo ExepttionResp, SMPInt nConnectionID);   
   
   void main(void)
   {
   
   	// Set the callback-functions
	SMP_DMS_INIT_T stCallbacks = {
		DMSCDSActionRequest,
		DMSCMSActionRequest,
		ExceptionCallback
	};   	
   
   
   	SMPInt nConnectionID;
   
   	...
   
   	// Initialize the SMP Stack..
   	SMPInitializeSMP (_T("D:\\DLNA\\UPnPConfig.xml"));
   
   	// Initialize DMS Profile
   	SMPDMSInitialize (&stCallbacks, "D:\DLNA\DMS\xml", &nConnectionId );
   
   	//start the network activity of the DMS
   	SMPDMSStart (nConnectionId);
   
   	...
   	...
   
   
   	// Stop the DMS operation
   	SMPDMSStop(nConnectionId);
   	
   	// Release the DMS profile and registered callback-structure.
   	SMPDMSTerminate(nConnectionId);
   	...
   
   	// Terminate the SMP stack
   	SMPTerminateSMP( );
   }
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPDMSInitialize (IN SMP_DMS_INIT_T* dmsInitCallback,IN SMPChar* pszConfigPath,IN SMPInt *nConnectionID);

 /**
   * This function is used to terminate the DMS profile.\n
   *
   * @param	nConnectionID:  
   *				[IN] The connection ID of this DMS profile.
   *
   * @return 	SMP_ERROR_CODE - returns the error code.\n
   *
   * @see SMPDMSInitialize,SMPDMSStart, SMPDMSStop
   * @remark	None
   * @ingroup DMSControl
   * @code
   
   // Declaration of the implementation functions which are corresponding to registered callback functions.
   static SMPVoid DMSCDSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);  
   static SMPVoid DMSCMSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);    
   static SMPVoid ExceptionCallback( SMPExceptionInfo ExepttionResp, SMPInt nConnectionID);   
   
   void main(void)
   {
   
   	// Set the callback-functions
	SMP_DMS_INIT_T stCallbacks = {
		DMSCDSActionRequest,
		DMSCMSActionRequest,
		ExceptionCallback
	};   	
   
   
   	SMPInt nConnectionID;
   
   	...
   
   	// Initialize the SMP Stack..
   	SMPInitializeSMP (_T("D:\\DLNA\\UPnPConfig.xml"));
   
   	// Initialize DMS Profile
   	SMPDMSInitialize (&stCallbacks, "D:\DLNA\DMS\xml", &nConnectionId );
   
   	//start the network activity of the DMS
   	SMPDMSStart (nConnectionId);
   
   	...
   	...
   
   
   	// Stop the DMS operation
   	SMPDMSStop(nConnectionId);
   	
   	// Release the DMS profile and registered callback-structure.
   	SMPDMSTerminate(nConnectionId);
   	...
   
   	// Terminate the SMP stack
   	SMPTerminateSMP( );
   }
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPDMSTerminate(IN SMPInt nConnectionID);

 /**
   * This function is used to start the DMS profile.\n
   *
   * @param	nConnectionID:
   *				[IN] The Connection ID of this DMS profile.
   *
   * @return 	SMP_ERROR_CODE - returns the error code.\n
   *
   * @see SMPDMSTerminate,SMPDMSInitialize, SMPDMSStop
   * @remark	None
   * @ingroup DMSControl
   * @code
   
   // Declaration of the implementation functions which are corresponding to registered callback functions.
   static SMPVoid DMSCDSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);  
   static SMPVoid DMSCMSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);    
   static SMPVoid ExceptionCallback( SMPExceptionInfo ExepttionResp, SMPInt nConnectionID);   
   
   void main(void)
   {
   
   	// Set the callback-functions
	SMP_DMS_INIT_T stCallbacks = {
		DMSCDSActionRequest,
		DMSCMSActionRequest,
		ExceptionCallback
	};   	
   
   
   	SMPInt nConnectionID;
   
   	...
   
   	// Initialize the SMP Stack..
   	SMPInitializeSMP (_T("D:\\DLNA\\UPnPConfig.xml"));
   
   	// Initialize DMS Profile
   	SMPDMSInitialize (&stCallbacks, "D:\DLNA\DMS\xml", &nConnectionId );
   
   	//start the network activity of the DMS
   	SMPDMSStart (nConnectionId);
   
   	...
   	...
   
   
   	// Stop the DMS operation
   	SMPDMSStop(nConnectionId);
   	
   	// Release the DMS profile and registered callback-structure.
   	SMPDMSTerminate(nConnectionId);
   	...
   
   	// Terminate the SMP stack
   	SMPTerminateSMP( );
   }
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPDMSStart(IN SMPInt nConnectionID);

 /**
   * This function is used to stop the DMS profile.\n
   *
   * @param	nConnectionID:
   *				[IN] The Connection ID of this DMS profile.
   *
   * @return 	SMP_ERROR_CODE - returns the error code.\n
   *
   * @see SMPDMSTerminate,SMPDMSStart, SMPDMSStart
   * @remark	None
   * @ingroup DMSControl
   * @code
   
   // Declaration of the implementation functions which are corresponding to registered callback functions.
   static SMPVoid DMSCDSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);  
   static SMPVoid DMSCMSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);    
   static SMPVoid ExceptionCallback( SMPExceptionInfo ExepttionResp, SMPInt nConnectionID);   
   
   void main(void)
   {
   
   	// Set the callback-functions
	SMP_DMS_INIT_T stCallbacks = {
		DMSCDSActionRequest,
		DMSCMSActionRequest,
		ExceptionCallback
	};   	
   
   
   	SMPInt nConnectionID;
   
   	...
   
   	// Initialize the SMP Stack..
   	SMPInitializeSMP (_T("D:\\DLNA\\UPnPConfig.xml"));
   
   	// Initialize DMS Profile
   	SMPDMSInitialize (&stCallbacks, "D:\DLNA\DMS\xml", &nConnectionId );
   
   	//start the network activity of the DMS
   	SMPDMSStart (nConnectionId);
   
   	...
   	...
   
   
   	// Stop the DMS operation
   	SMPDMSStop(nConnectionId);
   	
   	// Release the DMS profile and registered callback-structure.
   	SMPDMSTerminate(nConnectionId);
   	...
   
   	// Terminate the SMP stack
   	SMPTerminateSMP( );
   }
  *  @endcode
  *
  */
SMP_ERROR_CODE SMPDMSStop(IN SMPInt nConnectionID);

/***************************************************************************
// edward 2012.08.21 merge from D3
***************************************************************************/
 /**
	Addtional Feature
	Send Alive Packet only one time via All NICs
	add by jaekyung on 2012/05/25
*/
SMP_ERROR_CODE SMPDMSSendAliveTemporary(SMPInt nConnectionID);



//Apply ACL for DMS. (followed by SMPPMRUI.h) add by jaekyung on 2012/07/11
// #if defined(ENABLE_ACL) //ENABLE_ACL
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
SMP_ERROR_CODE SMPDmsACLInitialize(SMPInt nConnectionId);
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
SMP_ERROR_CODE SMPDmsACLSetMode(SMPInt nConnectionId,SMPInt aclMode);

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
SMP_ERROR_CODE SMPDmsACLTerminate(SMPInt nConnectionId);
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
SMP_ERROR_CODE SMPDmsACLAddDevNameFilterRule(SMPInt nConnectionId,SMPChar* pattern , SMPInt b_include, SMPChar* reject_chars );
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
SMP_ERROR_CODE SMPDmsACLRemoveDevNameFilterRule(SMPInt nConnectionId,SMPChar* pattern, SMPChar* reject_chars );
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
SMP_ERROR_CODE SMPDmsACLRemoveAllDevNameFilterRule ( SMPInt nConnectionId );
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
SMP_ERROR_CODE SMPDmsACLGetDevNameFilterCount( SMPInt nConnectionId, SMPInt* nFilterCount );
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
SMP_ERROR_CODE SMPDmsACLGetDevNameFilters( SMPInt nConnectionId, SMPResponse* pDevNameFilters );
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
SMP_ERROR_CODE SMPDmsACLGetMode(IN SMPInt nConnectionId,OUT SMPInt*acl_mode);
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
SMP_ERROR_CODE SMPDmsACLGetEntries(IN SMPInt nConnectionId,IN SMPInt acl_type,OUT SMPInt* entry_num ,OUT SMPResponse *entry);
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
SMP_ERROR_CODE SMPDmsACLSaveToFile(IN SMPInt nConnectionId,IN SMPChar* acl_conf_path);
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
SMP_ERROR_CODE SMPDmsACLAddEntry(IN SMPInt nConnectionId,IN SMPInt acl_type,IN SMPChar* mac_addr,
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
SMP_ERROR_CODE SMPDmsACLDelEntry(IN SMPInt nConnectionId,IN SMPInt acl_type,IN SMPChar* mac_addr,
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
SMP_ERROR_CODE SMPDmsACLSwpEntry(IN SMPInt nConnectionId,IN SMPInt acl_type,IN SMPChar* mac_addr,IN SMPChar* ip_addr, IN SMPChar* dev_name);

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
SMP_ERROR_CODE SMPDmsACLLoadFromFile(IN SMPInt nConnectionId, IN SMPChar* acl_conf_path);

//#endif // ENABLE_ACL


#ifdef __cplusplus
	}
#endif

#endif

