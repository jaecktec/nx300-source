/*
* Samsung UPnP Framework ver 1.1 developed by TNR&D, Multimedia Lab
* =========================================================
* Copyright
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information").  You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung.
*/

/**
* @file	DMSAppActionInfo.h
* @brief	This class will be use for arguments between UPnPServiceManager and UPnPServices(CDS,CMS)
* @author	ChulSeung Kim (charles0.kim@samsung.com)
* @version	$1.0$
*/


#ifndef CMS_ACTIONINFO_H
#define CMS_ACTIONINFO_H

#include "SMPString.h"
//#include "SMPDataType.h"
#include "SMPDataTypeUI.h"
//#include "SMPList.h"
#include "BasicPAL.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


//class DMSCDSList;
//class HTTPInfo;

/**
* @brief
*
* DMSAppActionInfo has information of SOAP message, UPnPService.
* SOAP message include action name, arguments list.
* UPnPService need to check whether arguments are correct or not.
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class CMSActionInfo : private SMPUncopyable
class CMSActionInfo
{

public :

	/**
	*    DMSAppActionInfo Constructor
	*
	* @param      [in] HSMPSocket hSocket, socket FD of control point
	* @param      [in] SMPString* pszIPAddress, IP address of control point
	* @param      [in] UPnPService* service, UPnP Service instance pointer
	* @param      [in] char *name, SOAP action name pointer
	* @param      [in] DLNAList& arguments, SOAP argument list
	* @return	None
	* @see
	* @remark	None
	*
	*/
    CMSActionInfo(IN SMPInt nConnectionID,
		IN SMPInt nActionID,
		IN SMPString* pServiceName,
		IN SMPString* pActionname,
		IN SMPString* pIPAddress,		
		IN SMPList* pArguments);

	/**
	*    DMSAppActionInfo Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
    ~CMSActionInfo();

	/**
	*    Store socket
	*
	* @param      [in] HSMPSocket hSocket, socket FD
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetConnectionID(IN SMPInt nConnectionID);

	/**
	*    Return socket FD
	*
	* @return	const HSMPSocket, socket FD
	* @see
	* @remark	None
	*
	*/
	const SMPInt GetConnectionID();

	/**
	*    Store Argument List
	*
	* @param      [in] char* args, SOAP Argument List
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetArgList(IN SMPList* args);

	/**
	*    Return pointer of Argument List
	*
	* @return	DLNAList*, SOAP Argument List
	* @see
	* @remark	None
	*
	*/
	SMPList*ReadArgList();

	/**
	*    Store IPAddress
	*
	* @param      [in] SMPString* pIPAddr, IPAddress
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetActionID(IN SMPInt nActionID);

	/**
	*    Return pointer of IPAddress
	*
	* @return	const SMPString*, IPAddress
	* @see
	* @remark	None
	*
	*/
	const SMPInt GetActionID();

	/**
	*    Store Service Name
	*
	* @param      [in] SMPString* name, Service Name
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetServiceName(IN SMPString* name);

	/**
	*    Return pointer of Service Name
	*
	* @return	const SMPString*, Service Name pointer
	* @see
	* @remark	None
	*
	*/
	const SMPString* ReadServiceName();


	/**
	*    Store Action Name
	*
	* @param      [in] char* name, SOAP Action Name
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetActionName(IN SMPString* name);

	/**
	*    Return pointer of Action Name
	*
	* @return	const char*, Action Name pointer
	* @see
	* @remark	None
	*
	*/
	const SMPString* ReadActionName();

	const SMPString* ReadIPAddress();	

	SMPInt SetIPAddress(SMPString* ipAddress);	

private :
	/**
	* @brief Socket FD of Request
	*
	* @see
	* @remark	None
	*/
	SMPInt mnConnectionID;
	
	/**
	* @brief IP address of control point
	*
	* @see
	* @remark	None
	*/
	SMPInt mnActionID;

	/**
	* @brief Reference of UPnPServcie class
	*
	* @see
	* @remark	None
	*/
	SMPString*  mpszUPnPServiceName;

	/**
	* @brief Argument list from SOAP message.
	* This will be implemented with Array or linked list.
	*
	* @see
	* @remark	None
	*/
    SMPList* mpArgumentList;

	/**
	* @brief Action name of SOAP message
	*
	* @see
	* @remark	None
	*/
    SMPString*	mpszActionName;

	SMPString* mpszIPAddress;


};


#endif

