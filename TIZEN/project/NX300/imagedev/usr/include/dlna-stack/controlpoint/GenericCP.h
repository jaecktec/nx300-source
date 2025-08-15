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
* @file		GenericCP.h
* @brief		This file has defines, class and function prototype of GenericCP.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef _GENERICCP_H
#define _GENERICCP_H

/* Header files included */
#include "SMPType.h"
#include "SMPString.h"
#include "SMPList.h"
#include "Generic.h"
#include "UPnPStructures.h"
#include "CoreErrorCode.h"
#include "ProfileClientCallback.h"
#include "UPnPSOAPRequest.h"


/**
  * @brief UPnPCPDevice Class
  *
  * This class manages the generic control point functionalities.
  */
class GenericCP : public Generic
{

	/* Public member functions for managing Generic CP. */
	public :

		/*
		  * This function returns the external device action information based on the given UDN value, service name and action name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pActionName - Action name.
    		  * @return 	stActionInfo - pointer of the action information structure.
    		  * @see		SMPGetExternalDeviceActionListMA ( )
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*		pUDN = GetCurrentDeviceUDN ();
  		  *	SMPString*		pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPString*		pActionName = new SMPString ( _T("Browse") );
  		  *	stActionInfo*	pstAction = NULL;
  		  *
  		  *	pstAction = SMPGetExternalDeviceActionInfoMA ( pUDN, pServiceType, pActionName );
  		  *
  		  *	....
  		  *	FreestActionInfo ( pstAction );
  		  *
  		  *	delete pUDN;
  		  *	delete pServiceType;
  		  *	delete pActionName;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stActionInfo* SMPGetExternalDeviceActionInfoMA (	SMPString* pUDN,
																						SMPString* pServiceType,
																						SMPString* pActionName ) = 0;


		/*
		  * This function returns the action list of the external device based on the given UDN value and service name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - list of the action information structure.
    		  * @see		SMPGetExternalDeviceActionInfoMA ( )
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*		pUDN = GetCurrentDeviceUDN ();
  		  *	SMPString*		pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPList*		pstActionList = NULL;
  		  *
  		  *	pstActionList = SMPGetExternalDeviceActionListMA ( pUDN, pServiceType );
  		  *
  		  *	....
  		  *	FreeActionList ( pstAction );
  		  *
  		  *	delete pUDN;
  		  *	delete pServiceType;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual SMPList* SMPGetExternalDeviceActionListMA ( SMPString* pUDN, SMPString* pServiceType ) = 0;

		/*
		  * This function returns the external device argument information based on the given UDN value, service name,\n
		  * action name and argument name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pActionName - Action name.
    		  * @param	[In] pArgumentName - Argument name.
    		  * @return 	stArgumentInfo - pointer of the argument information structure.
    		  * @see		SMPGetExternalDeviceActionListMA ( )
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*			pUDN = GetCurrentDeviceUDN ();
  		  *	SMPString*			pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPString*			pActionName = new SMPString ( _T("Browse") );
  		  *	SMPString*			pArgumentName = new SMPString ( _T("StartIndex") );
  		  *	stArgumentInfo*	pstArgumentInfo = NULL;
  		  *
  		  *	pstArgumentInfo = SMPGetExternalDeviceArgumentInfoMA ( pUDN, pServiceType, pActionName, pArgumentName );
  		  *
  		  *	....
  		  *	FreeArgumentInfo ( pstArgumentInfo );
  		  *
  		  *	delete pUDN;
  		  *	delete pServiceType;
  		  *	delete pActionName;
  		  *	delete pArgumentName;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stArgumentInfo* SMPGetExternalDeviceArgumentInfoMA (	SMPString* pUDN,
																								SMPString* pServiceType,
																								SMPString* pActionName,
																								SMPString* pArgumentName ) = 0;

		/*
		  * This function returns the detailed device information external device based on the given UDN value.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @return 	stDetailDeviceInfo - pointer of the detail device information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*				pUDN = GetCurrentDeviceUDN ();
  		  *	stDetailDeviceInfo*	pstDeviceInfo = NULL;
  		  *
  		  *	pstDeviceInfo = SMPGetExternalDeviceDetailInfoMA ( pUDN );
  		  *
  		  *	....
  		  *	FreeDetailDeviceInfo ( pstDeviceInfo );
  		  *
  		  *	delete pUDN;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stDetailDeviceInfo* SMPGetExternalDeviceDetailInfoMA ( SMPString* pUDN ) = 0;

		/*
		  * This function returns the detailed service  information of the external device based on the given UDN value and service name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	stDetailServiceInfo - pointer of the detail service information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*				pUDN = GetCurrentDeviceUDN ();
  		  *	SMPString*				pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	stDetailServiceInfo*	pstServiceInfo = NULL;
  		  *
  		  *	pstServiceInfo = SMPGetExternalDeviceDetailServiceInfoMA ( pUDN, pServiceType );
  		  *
  		  *	....
  		  *	FreeDetailServiceInfo ( pstServiceInfo );
  		  *
  		  *	delete pUDN;
  		  *	delete pServiceType;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stDetailServiceInfo* SMPGetExternalDeviceDetailServiceInfoMA ( SMPString* pUDN, SMPString* pServiceType ) = 0;

		/*
		  * This function returns the list of external device information.\n
		  *
    		  * @return 	SMPList - list of the device information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPList*	pstDeviceList = NULL;
  		  *
  		  *	pstDeviceList = SMPGetExternalDeviceInfoListMA (  );
  		  *
  		  *	....
  		  *	FreeDeviceList ( pstDeviceList );
  		  *
  		  * @endcode
  		  *
    		  */
		virtual SMPList* SMPGetExternalDeviceInfoListMA ( SMPVoid ) = 0;

		/*
		  * This function returns the external device service information as a list based on the given UDN value.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - list of the service information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*		pUDN = GetCurrentDeviceUDN ();
  		  *	SMPList*		pstServiceList = NULL;
  		  *
  		  *	pstServiceList = SMPGetExternalDeviceServiceInfoListMA ( pUDN );
  		  *
  		  *	....
  		  *	FreeServiceList ( pstServiceList );
  		  *
  		  *	delete pUDN;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual SMPList* SMPGetExternalDeviceServiceInfoListMA ( SMPString* pUDN ) = 0;

		/*
		  * This function returns the list of state variable of the external device based on the given UDN value, and service name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - list of the state variable information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*		pUDN = GetCurrentDeviceUDN ();
  		  *	SMPString*		pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPList*		pStateVariableInfoList = NULL;
  		  *
  		  *	pStateVariableInfoList = SMPGetExternalDeviceStateVariableInfoListMA ( pUDN, pServiceType );
  		  *
  		  *	....
  		  *	FreeStateVariableInfoList ( pStateVariableInfoList );
  		  *
  		  *	delete pUDN;
  		  *	delete pServiceType;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual SMPList* SMPGetExternalDeviceStateVariableInfoListMA ( SMPString* pUDN, SMPString* pServiceType ) = 0;

		/*
		  * This function returns the details state variable information of the external device based on the UDN value,\n
		  * service name and state variable name.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pStateVarName - State variable name.
    		  * @return 	stDetailStateVariableInfo - pointer of the detail state variable information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*						pUDN = GetCurrentDeviceUDN ();
  		  *	SMPString*						pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPString*						pStateVarName = new SMPString ( _T("UpdateID") );
  		  *	stDetailStateVariableInfo*		pStateVariableInfo = NULL;
  		  *
  		  *	pStateVariableInfo = SMPGetExternalDeviceDetailStateVariableInfoMA ( pUDN, pServiceType, pStateVarName );
  		  *
  		  *	....
  		  *	FreeStateVariableInfo ( pStateVariableInfo );
  		  *
  		  *	delete pUDN;
  		  *	delete pServiceType;
  		  *	delete pStateVarName;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stDetailStateVariableInfo* SMPGetExternalDeviceDetailStateVariableInfoMA (	SMPString* pUDN,
																														SMPString* pServiceType,
																														SMPString* pStateVarName ) = 0;

		/*
		* This function returns UDN of the external device which has subscription matched with given SID value.\n
		*
		* @param	[In] SMPString* pSID, Subscription ID value
		* @return 	stSubscriberInfo*, subscriber information
		* @see
		* @remark	None
		*/
		virtual stSubscriberInfo* SMPGetExternalDeviceUDNBySIDMA(SMPString* pSID) = 0;

		/*
		  * This function set device state variable value.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pStateVarName - State variable name.
    		  * @param	[In] pStateVarValue - State variable value.
    		  * @return 	SMPUint - Error code.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*						pUDN = GetCurrentDeviceUDN ();
  		  *	SMPString*						pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPString*						pStateVarName = new SMPString ( _T("UpdateID") );
  		  *	SMPString*						pStateVarVal = new SMPString ( _T("10") );
  		  *
  		  *	SMPSetStateVariableValue ( pUDN, pServiceType, pStateVarName, pStateVarVal );
  		  *
  		  *	delete pUDN;
  		  *	delete pServiceType;
  		  *	delete pStateVarName;
  		  *	delete pStateVarVal;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual SMPUint SMPSetStateVariableValue (	SMPString* pDeviceUDN,
																	SMPString* pServiceType,
																	SMPString* pStateVarName,
																	SMPString* pStateVarValue ) = 0;

		/*
		  * This function returns the taget device action information based on the given service name and action name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pActionName - Action name.
    		  * @return 	stActionInfo - pointer of the action information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*		pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPString*		pActionName = new SMPString ( _T("Browse") );
  		  *	stActionInfo*	pstAction = NULL;
  		  *
  		  *	pstAction = SMPGetTargetDeviceActionInfoMA ( pServiceType, pActionName );
  		  *
  		  *	....
  		  *	FreestActionInfo ( pstAction );
  		  *
  		  *	delete pServiceType;
  		  *	delete pActionName;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stActionInfo* SMPGetTargetDeviceActionInfoMA ( SMPString* pServiceType, SMPString* pActionName ) = 0;

		/*
		  * This function returns the action list of the target device based on the given service name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - List of the action information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*		pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPList*		pstActionList = NULL;
  		  *
  		  *	pstActionList = SMPGetTargetDeviceActionListMA ( pServiceType );
  		  *
  		  *	....
  		  *	FreeActionList ( pstAction );
  		  *
  		  *	delete pServiceType;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual SMPList* SMPGetTargetDeviceActionListMA ( SMPString* pServiceType ) = 0;

		/*
		  * This function returns the argument information of the given argument name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pActionName - Action name.
    		  * @param	[In] pArgumentName - Argument Name.
    		  * @return 	stArgumentInfo - Pointer of the argument information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*			pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPString*			pActionName = new SMPString ( _T("Browse") );
  		  *	SMPString*			pArgumentName = new SMPString ( _T("StartIndex") );
  		  *	stArgumentInfo*	pstArgumentInfo = NULL;
  		  *
  		  *	pstArgumentInfo = SMPGetTargetDeviceArgumentInfoMA ( pServiceType, pActionName, pArgumentName );
  		  *
  		  *	....
  		  *	FreeArgumentInfo ( pstArgumentInfo );
  		  *
  		  *	delete pServiceType;
  		  *	delete pActionName;
  		  *	delete pArgumentName;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stArgumentInfo* SMPGetTargetDeviceArgumentInfoMA (	SMPString* pServiceType,
																							SMPString* pActionName,
																							SMPString* pArgumentName ) = 0;

		/*
		  * This function returns the detailed service  information of the target device based on the given service name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	stDetailServiceInfo - Pointer of the detailed service information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*				pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	stDetailServiceInfo*	pstServiceInfo = NULL;
  		  *
  		  *	pstServiceInfo = SMPGetTargetDeviceDetailServiceInfoMA ( pServiceType );
  		  *
  		  *	....
  		  *	FreeDetailServiceInfo ( pstServiceInfo );
  		  *
  		  *	delete pServiceType;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stDetailServiceInfo* SMPGetTargetDeviceDetailServiceInfoMA ( SMPString* pServiceType ) = 0;

		/*
		  * This function returns the detailed state variable information of the given service name and state variable name.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @param	[In] pStateVarName - State variable name.
    		  * @return 	stDetailStateVariableInfo - Pointer of the detailed state varaible information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*						pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPString*						pStateVarName = new SMPString ( _T("UpdateID") );
  		  *	stDetailStateVariableInfo*		pStateVariableInfo = NULL;
  		  *
  		  *	pStateVariableInfo = SMPGetTargetDeviceDetailStateVariableInfoMA ( pServiceType, pStateVarName );
  		  *
  		  *	....
  		  *	FreeStateVariableInfo ( pStateVariableInfo );
  		  *
  		  *	delete pServiceType;
  		  *	delete pStateVarName;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stDetailStateVariableInfo* SMPGetTargetDeviceDetailStateVariableInfoMA (	SMPString* pServiceType,
																													SMPString* pStateVarName ) = 0;

		/*
		  * This function returns the detailed device information of the target device.\n
		  *
    		  * @return 	stDetailDeviceInfo - Pointer of the detailed device information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	stDetailDeviceInfo*	pstDeviceInfo = NULL;
  		  *
  		  *	pstDeviceInfo = SMPGetTargetDeviceInfoMA ( );
  		  *
  		  *	....
  		  *	FreeDetailDeviceInfo ( pstDeviceInfo );
  		  *
  		  * @endcode
  		  *
    		  */
		virtual stDetailDeviceInfo* SMPGetTargetDeviceInfoMA ( SMPVoid ) = 0;

		/*
		  * This function returns the available traget device service information as a list.\n
		  *
    		  * @return 	SMPList - List of the service information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPList*		pstServiceList = NULL;
  		  *
  		  *	pstServiceList = SMPGetExternalDeviceServiceInfoListMA ( );
  		  *
  		  *	....
  		  *	FreeServiceList ( pstServiceList );
  		  *
  		  * @endcode
  		  *
    		  */
		virtual SMPList* SMPGetTargetDeviceServiceInfoListMA ( SMPVoid ) = 0;

		/*
		  * This function return the list of target device state variables.\n
		  *
    		  * @param	[In] pServiceType - Service type.
    		  * @return 	SMPList - Pointer of the state varaible information structure.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  *	SMPString*		pServiceType = new SMPString ( _T("ContentDirectory") );
  		  *	SMPList*		pStateVariableInfoList = NULL;
  		  *
  		  *	pStateVariableInfoList = SMPGetTargetDeviceStateVariableInfoListMA ( pServiceType );
  		  *
  		  *	....
  		  *	FreeStateVariableInfoList ( pStateVariableInfoList );
  		  *
  		  *	delete pServiceType;
  		  *
  		  * @endcode
  		  *
    		  */
		virtual SMPList* SMPGetTargetDeviceStateVariableInfoListMA ( SMPString* pServiceType ) = 0;

		/*
		  * This function helps to send HTTP request packet.\n
		  *
    		  * @param	[In] pSOAPRequest - SOAP request structure.
    		  * @return 	HSMPSocket, socket FD number.
    		  * @see
    		  * @remark	None
  		  * @ingroup GenericCP
  		  * @code
  		  *
  		  * 	pUPnPSoapReq = new UPnPSOAPRequest (	pstDeviceinfo->pszIPAddress,
		  *											pstDeviceinfo->nPort,
		  *											strServiceType,
		  *											pstServiceInfo->pszServiceVersion,
		  *											strActionName,
		  *											strSoapRequest );
		  *
		  * pUPnPSoapReq->setAbsolutePath ( pstDeviceinfo->pszLocation, pstDeviceinfo->pszUrlBase, pstServiceInfo->pszControlCbURL );
		  *
		  * iClientSocket =  pGenericCP->SMPSendSOAPRequestPacket ( pUPnPSoapReq );
  		  *
  		  * @endcode
  		  *
    		  */
		virtual HSMPSocket SMPSendSOAPRequestPacket ( UPnPSOAPRequest* pSOAPRequest ) = 0;

		/*
		* This function helps to stop HTTP request packet.\n
		*
		* @param	[In] HSMPSocket, socket FD number.
		* @return 	SMPVoid, none
		* @see
		* @remark	None
	      * @ingroup GenericCP
  		* @code
  		*
  		* if ( iClientSocket >= 0 )
  		* {
  		* 	GenericCP*	pGenericCP = mpMyMRCP->GetGenericCPInstance ( );
  		*
  		* 	pGenericCP->SMPStopSOAPRequestPacket ( iClientSocket );
  		* 	iClientSocket = SMP_INVALID_HANDLE;
  		* }
  		* @endcode
  		*
		*/
		virtual SMPVoid SMPStopSOAPRequestPacket(HSMPSocket hSocket) = 0;

		/*
		  * This function send a packet as chunked transfer mehod. So size argument is optional.
		  *
    		  * @param	[In] eType - HTTPClient content type.
    		  * @param	[In] pLocation - File path of the content.
    		  * @param	[In] pBufferPointer - Pointer of the buffer content.
    		  * @param	[In] nStartOffset - Start offset of file and memory (bytes).
    		  * @param	[In] nSize - File size, buffer size, memory size.
    		  * @param	[In] hSocket - Accepted socket.
    		  * @param	[In] pHeader - Header for the chunked resposponse.
    		  * @param	[In] pCallback - Callback instance for notify.
    		  * @return 	HSMPSocket, socket FD number.
    		  * @see
    		  * @remark	None
    		  */
		virtual HSMPSocket SMPStartChunkedHTTPClient (	eHTTPClientContentType eType,
																		SMPString* pLocation,
																		SMPAny* pBufferPointer,
																		SMPUint nStartOffset,
																		SMPUint nSize,
																		HSMPSocket hSocket,
																		SMPString* pHeader) = 0;

		/*
		  * This function send a packet as chunked transfer mehod. So size argument is optional.
		  *
    		  * @param	[In] eType - HTTPClient content type.
    		  * @param	[In] pLocation - File path of the content.
    		  * @param	[In] pBufferPointer - Pointer of the buffer content.
    		  * @param	[In] nStartOffset - Start offset of file and memory (bytes).
    		  * @param	[In] nSize - File size, buffer size, memory size.
    		  * @param	[In] pIPAddr - IP address.
    		  * @param	[In] nPort - Port number.
    		  * @param	[In] pHeader - Header for the chunked resposponse.
    		  * @param	[In] pCallback - Callback instance for notify.
    		 * @return 	HSMPSocket, socket FD number.
    		  * @see
    		  * @remark	None
    		  */
		virtual HSMPSocket SMPStartChunkedHTTPClient (	eHTTPClientContentType eType,
																		SMPString* pLocation,
																		SMPAny* pBufferPointer,
																		SMPUint nStartOffset,
																		SMPUint nSize,
																		SMPString* pHeader,
																		SMPString* pIPAddr,
																		SMPPort nPort) = 0;

		/*
		  * This function helps to stop HTTP request packet.\n
		  *
		  * @param	[In] HSMPSocket, socket FD number.
		  * @return 	SMPVoid, none
		  * @see
		  * @remark	None
		  */
		virtual SMPVoid SMPStopChunkedHTTPClient(HSMPSocket hSocket) = 0;

		/*
		* This function helps to send the MSearch packet.\n
		*
		* @return 	SMPVoid, none
		* @see
		* @remark	None
		*/
		virtual SMPVoid SMPDiscoverDevice ( SMPVoid ) = 0;

		/*
		  * This function used to subscribe the event for the given device UDN.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @return 	SMPUint - Error Code.\n
    		  *					1. CORE_SUCCESS - No Error.\n
    		  *					2. CORE_INVALID_PARAM - Invalid input parameter.\n
    		  *					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
    		  * @see
    		  * @remark	None
    		  */
		virtual SMPUint SMPSubscribeDevice ( SMPString*	pUDN ) = 0;

		/*
		  * This function used to subscribe the event for a particular Service of the given device UDN.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceID - Service ID of the external device.
    		  *
    		  * @return 	SMPUint - Error Code.\n
    		  *					1. CORE_SUCCESS - No Error.\n
    		  *					2. CORE_INVALID_PARAM - Invalid input parameter.\n
    		  *					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
    		  * @see
    		  * @remark	None
    		  */
		virtual SMPUint SMPSubscribeService ( SMPString* pUDN, SMPString* pServiceID ) = 0;

		/*
		  * This function used to unsubscribe the event for the given device UDN.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @return 	SMPUint - Error Code.\n
    		  *					1. CORE_SUCCESS - No Error.\n
    		  *					2. CORE_INVALID_PARAM - Invalid input parameter.\n
    		  *					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
    		  * @see
    		  * @remark	None
    		  */
		virtual SMPUint SMPUnSubscribeDevice ( SMPString*	pUDN ) = 0;

		/*
		  * This function used to unsubscribe the event for a particular Service of the given device UDN.\n
		  *
    		  * @param	[In] pUDN - UDN value of the external device.
    		  * @param	[In] pServiceID - Service ID of the external device.
		  *
    		  * @return 	SMPUint - Error Code.\n
    		  *					1. CORE_SUCCESS - No Error.\n
    		  *					2. CORE_INVALID_PARAM - Invalid input parameter.\n
    		  *					3. CORE_DEVICE_NOT_FOUND - Device is not found for the given UDN.\n
    		  * @see
    		  * @remark	None
    		  */
		virtual SMPUint SMPUnSubscribeService ( SMPString*	pUDN, SMPString* pServiceID  ) = 0;

	};

#endif

