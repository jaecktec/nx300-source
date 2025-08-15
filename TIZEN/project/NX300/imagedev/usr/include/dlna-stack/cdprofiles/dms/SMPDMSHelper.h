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
* @file		SMPDMSHelper.h
* @brief	       
* @author	
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef SMPDMSHELPER_H
#define SMPDMSHELPER_H


#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"  


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/**
*
* @defgroup SMPDMSUI SMPDMSUI APIs
*	@{
*/

/**
* @defgroup SMPDMSHelperValidation Request Validation Functions
*
*
*/

/**
* @defgroup SMPDMSHelperRelease Request Resource Release Functions
*
*
*/

/**
* @defgroup DMSHelperFunc SMP DMS Helper Functions
*
*
*/

/**
* @}
*/

	/** 
	*    To extract arguments from the argument list supplied in the callback functions 
	*/

	typedef SMPAppList* SMPRequest;

	/** 
	*    To extract action's arguments list from the SMP Request list 
	*/
	typedef SMPAppList* DMSActionArguments;


	/************************************************************************************
	*****************************Command Reponse related APIs****************************
	************************************************************************************/

	/**
	* This function releases the UI request list provided by the stack.
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup SMPDMSHelperRelease
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/
	SMP_ERROR_CODE HSmpDMSReleaseUIRequestData(IN SMPRequest pUIRequest);

	
	/**
	* This function validates the correctness of the arglist for a particular action
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup SMPDMSHelperValidation
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		HSmpDMSValidateUIRequest(devRequest);
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/
	SMP_ERROR_CODE HSmpDMSValidateUIRequest(IN SMPRequest pUIRequest);

	
	/**
	* This function returns the action request's argument list. This returned list contains teh input arguments of a particular action in the order specified in the Service specification. 
	* Each list node contains the "stArgument" pointer. 
	*
	* @param	pUIRequest
	*						[IN]request list from stack to UI
	* @param	pArgumentList
	*						[OUT] The UPnP action argument list
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		HSmpDMSValidateUIRequest(devRequest);
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		....
		//process the Action request..
		stArgument* pArgFromStack = NULL;
		AppArgumentList* pArgForApp = NULL;
		DMSCDSList* pListForApp = NULL;
		DMSActionArguments pIterator = NULL;
		pArgFromStack = (stArgument*)SMPListGetCurrentItemData(pIterator);
		while( pArgFromStack != NULL )
		{
			//process the arguments...
		}
		HSmpDMSGetActionArgumentList(devRequest,&pIterator);
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/
	SMP_ERROR_CODE HSmpDMSGetActionArgumentList(IN SMPRequest pUIRequest, OUT DMSActionArguments* pArgumentList);

	
	/**
	* This function returns the DMS action name
	*
	* @param	pUIRequest
	*						[IN]request list from stack to UI
	* @param	pActionName
	*						[OUT] The Action name
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		DMSCDSList* pListForApp = NULL;
		
		/// Validate the request here
		HSmpDMSValidateUIRequest(devRequest);
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		pszActionName = new DMSAppString(actionName);
		if(pszActionName == NULL)
		{
			//ERROR!
			return;
		}
		....
		//process the Action request..
		ProcessHTTPSOAPRequest(nConnectionId,ActionId,pszActionName, pszIPAddress,pListForApp);
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/
	SMP_ERROR_CODE HSmpDMSGetActionName(IN SMPRequest pUIRequest, OUT SMPChar** pActionName);

	/**
	* This function gets the IP address of the CP from which the action is invoked
	*
	* @param	pUIRequest
	*						[IN]request list from stack to UI
	* @param	pIPAddress
	*						[OUT] The IP Address
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		DMSCDSList* pListForApp = NULL;
		
		/// Validate the request here
		HSmpDMSValidateUIRequest(devRequest);
		SMPChar* ipAddress = NULL; 
		HSmpDMSGetCPIPAddress(devRequest,&ipAddress);
		pszIPAddress = new DMSAppString(ipAddress);
		if(pszIPAddress == NULL)
		{
			//ERROR!
		}
		....
		//process the Action request..
		ProcessHTTPSOAPRequest(nConnectionId,ActionId,pszActionName, pszIPAddress,pListForApp);
		HSmpDMSReleaseUIRequestData(devRequest); 
		}
	* @endcode
	*
	*/
	SMP_ERROR_CODE HSmpDMSGetCPIPAddress(IN SMPRequest pUIRequest, OUT SMPChar** pIPAddress);	

	
	/**
	* This function gets the browse request object ID from the request list
	*
	* @param	pUIRequest
	*						[IN]request list from stack to UI
	* @param	pObjectID
	*						[OUT] value of the browse request object ID
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Browse")) == 0)
		{
			SMPChar* pObjectID = NULL;
			HSmpDMSGetBrowseReqObjectID(devRequest, &pObjectID);
			//Process the browse request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/
	SMP_ERROR_CODE HSmpDMSGetBrowseReqObjectID(IN SMPRequest pUIRequest, OUT SMPChar** pObjectID);

	/**
	* This function gets the browse request flag from the request list
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pBrowseFlag
	*						[OUT] The browse flag
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Browse")) == 0)
		{
			SMPChar* pBrowseFlag = NULL;
			HSmpDMSGetBrowseReqFlag(devRequest, &pBrowseFlag);
			//Process the browse request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/
	SMP_ERROR_CODE HSmpDMSGetBrowseReqFlag(IN SMPRequest pUIRequest, OUT SMPChar** pBrowseFlag);

	/**
	* This function gets the browse request filter from the request list
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pReqFilter
	*						[OUT] The browse filter value
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Browse")) == 0)
		{
			SMPChar* pReqFilter = NULL;
			HSmpDMSGetBrowseReqFilter(devRequest, &pReqFilter);
			//Process the browse request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/ 
	SMP_ERROR_CODE HSmpDMSGetBrowseReqFilter(IN SMPRequest pUIRequest, OUT SMPChar** pReqFilter);

	/**
	* This function gets the starting index in the browse request 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	nStartIndex
	*						[OUT] The starting index value
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Browse")) == 0)
		{
			SMPInt nStartIndex = -1;
			HSmpDMSGetBrowseReqStartIndex(devRequest, &nStartIndex);
			//Process the browse request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetBrowseReqStartIndex(IN SMPRequest pUIRequest, OUT SMPInt* nStartIndex);

	/**
	* This function gets the requested count value from the browse action 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	nReqCount
	*						[OUT] value of the request count 
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Browse")) == 0)
		{
			SMPInt nReqCount = -1;
			HSmpDMSGetBrowseReqCount(devRequest, &nReqCount);
			//Process the browse request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetBrowseReqCount(IN SMPRequest pUIRequest, OUT SMPInt* nReqCount);

	/**
	* This function gets the sort criteria from the browse action 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pSortCriteria
	*						[OUT] value of the sort criteria 
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Browse")) == 0)
		{
			SMPChar* pSortCriteria = NULL;
			HSmpDMSGetBrowseSortCriteria(devRequest, &pSortCriteria);
			//Process the browse request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/   
	SMP_ERROR_CODE HSmpDMSGetBrowseSortCriteria(IN SMPRequest pUIRequest, OUT SMPChar** pSortCriteria);


	/**
	* This function gets the search request container ID from the request list
	*
	* @param	pUIRequest
	*						[IN]request list from stack to UI
	* @param	pContainerID
	*						[OUT] value of the browse request container ID
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Search")) == 0)
		{
			SMPChar* pContainerID = NULL;
			HSmpDMSGetSearchReqContainerID(devRequest, &pContainerID);
			//Process the Search request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetSearchReqContainerID(IN SMPRequest pUIRequest, OUT SMPChar** pContainerID);

	
	/**
	* This function gets the search request criteria from the request list
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pSearchCriteria
	*						[OUT] The search criteria
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Search")) == 0)
		{
			SMPChar* pSearchCriteria = NULL;
			HSmpDMSGetSearchReqCriteria(devRequest, &pSearchCriteria);
			//Process the Search request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetSearchReqCriteria(IN SMPRequest pUIRequest, OUT SMPChar** pSearchCriteria);

	/**
	* This function gets the search request filter from the request list
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pReqFilter
	*						[OUT] The search filter value
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Search")) == 0)
		{
			SMPChar* pReqFilter = NULL;
			HSmpDMSGetSearchReqFilter(devRequest, &pReqFilter);
			//Process the Search request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/   
	SMP_ERROR_CODE HSmpDMSGetSearchReqFilter(IN SMPRequest pUIRequest, OUT SMPChar** pReqFilter);

	/**
	* This function gets the starting index in the search request 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	nStartIndex
	*						[OUT] The starting index value
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Search")) == 0)
		{
			SMPInt* nStartIndex = -1;
			HSmpDMSGetSearchReqStartIndex(devRequest, &nStartIndex);
			//Process the Search request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/   
	SMP_ERROR_CODE HSmpDMSGetSearchReqStartIndex(IN SMPRequest pUIRequest, OUT SMPInt* nStartIndex);

	/**
	* This function gets the requested count value from the search action 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	nReqCount
	*						[OUT] value of the request count 
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Search")) == 0)
		{
			SMPInt* nReqCount = -1;
			HSmpDMSGetSearchReqCount(devRequest, &nReqCount);
			//Process the Search request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/ 
	SMP_ERROR_CODE HSmpDMSGetSearchReqCount(IN SMPRequest pUIRequest, OUT SMPInt* nReqCount);

	/**
	* This function gets the sort criteria from the search action 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pSortCriteria
	*						[OUT] value of the sort criteria 
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("Search")) == 0)
		{
			SMPChar* pSortCriteria = NULL;
			HSmpDMSGetSearchSortCriteria(devRequest, &pSortCriteria);
			//Process the Search request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetSearchSortCriteria(IN SMPRequest pUIRequest, OUT SMPChar** pSortCriteria);

	/**
	* This function gets the container ID from the create object action
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pContainerID
	*						[OUT] value of the container ID 
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("CreateObject")) == 0)
		{
			SMPChar* pContainerID = NULL;
			HSmpDMSGetCreateObjectContainerID(devRequest, &pContainerID);
			//Process the CreateObject request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetCreateObjectContainerID(IN SMPRequest pUIRequest, OUT SMPChar** pContainerID);

	/**
	* This function gets the elements field of the create object action 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pElements
	*						[OUT] value of the elements field
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("CreateObject")) == 0)
		{
			SMPChar* pElements = NULL;
			HSmpDMSGetCreateObjectElements(devRequest, &pElements);
			//Process the CreateObject request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetCreateObjectElements(IN SMPRequest pUIRequest, OUT SMPChar** pElements);

	
	/**
	* This function gets the object ID from the destroy object action 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pObjectID
	*						[IN] value of the object ID
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("DestroyObject")) == 0)
		{
			SMPChar* pObjectID = NULL;
			HSmpDMSGetDestroyObjectID(devRequest, &pObjectID);
			//Process the DestroyObject request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetDestroyObjectID(IN SMPRequest pUIRequest, OUT SMPChar** pObjectID);

	/**
	* This function gets the transfer ID for "GetTransferProgress" and "StopTransfer" actions 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pTransferID
	*						[OUT] value of the transfer ID
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("GetTransferProgress")) == 0)
		{
			SMPChar* pTransferID = NULL;
			HSmpDMSGetTransferID(devRequest, &pTransferID);
			//Process the GetTransferProgress request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetTransferID(IN SMPRequest pUIRequest, OUT SMPChar** pTransferID);

	/**
	* This function gets the source URI from import resource action 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pSourceURI
	*						[OUT] value of the Source URI 
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("ImportResource")) == 0)
		{
			SMPChar* pSourceURI = NULL;
			HSmpDMSGetImportResSourceURI(devRequest, &pSourceURI);
			//Process the ImportResource request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/  
	SMP_ERROR_CODE HSmpDMSGetImportResSourceURI(IN SMPRequest pUIRequest, OUT SMPChar** pSourceURI);

	/**
	* This function gets the destination URI from import resource action 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	nDestURI
	*						[OUT] value of the destination URI
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("ImportResource")) == 0)
		{
			SMPChar* nDestURI = NULL;
			HSmpDMSGetImportResDestURI(devRequest, &nDestURI);
			//Process the ImportResource request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/   
	SMP_ERROR_CODE HSmpDMSGetImportResDestURI(IN SMPRequest pUIRequest, OUT SMPChar** nDestURI);

	/**
	* This function gets the connection ID field of "GetConnectionInfo" action 
	*
	* @param	pUIRequest
	*						[IN] request list from stack to UI
	* @param	pConnectionID
	*						[OUT] value of the connection ID 
	*				 	
	*
	* @return	This function returns SMP_ERROR_CODE for use by DMS Stack
	* @ingroup DMSHelperFunc
	* @see
	*
	*
	* <p><b>Example:</b>
	* @code
	*
	SMPVoid ActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest)
	{
		DMSAppString* pszActionName = NULL;
		DMSAppString* pszIPAddress = NULL;
		
		/// Validate the request here
		SMPChar* actionName = NULL; 
		HSmpDMSGetActionName(devRequest,&actionName);
		if(actionName->CompareI(_T("GetCurrentConnectionIDs")) == 0)
		{
			SMPChar* pConnectionID = NULL;
			HSmpDMSGetConnectionID(devRequest, &pConnectionID);
			//Process the GetCurrentConnectionIDs request...
		}
		....
		//process the Action request..
		HSmpDMSReleaseUIRequestData(devRequest); 
	}
	* @endcode
	*
	*/    
	SMP_ERROR_CODE HSmpDMSGetConnectionID(IN SMPRequest pUIRequest, OUT SMPChar** pConnectionID);

// edward 2012.08.21 merge from D3
//ACL feature... add by jaekyung on 2012/07/14
//#if defined(ENABLE_ACL) //ENABLE_ACL
SMP_ERROR_CODE
HSmpDMSGetACLDeviceName (IN SMPRequest argList, OUT SMPChar **DeviceName);
SMP_ERROR_CODE
HSmpDMSGetACLIPAddr (IN SMPRequest argList, OUT SMPChar **IPAddr);
SMP_ERROR_CODE
HSmpDMSGetACLMacADDR (IN SMPRequest argList, OUT SMPChar **ACLMacAddr);
SMP_ERROR_CODE
HSmpDMSGetACLEventType (IN SMPRequest argList, OUT SMPInt *ACLEventType);
SMP_ERROR_CODE
HSmpDMSGetACLTYPE (IN SMPRequest argList, OUT SMPInt *ACLTYPE);
//#endif // ENABLE_ACL


#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif // SMPDMSHELPER_H

