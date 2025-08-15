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
* @file	ActionInfo.h
* @brief	This class will be use for arguments between UPnPServiceManager and UPnPServices(CDS,CMS)
* @author	ChulSeung Kim (charles0.kim@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef ACTIONINFO_H
#define ACTIONINFO_H

#include "SMPString.h"

class SMPList;
class HTTPInfo;

/**
* @brief
*
* ActionInfo has information of SOAP message, UPnPService.
* SOAP message include action name, arguments list.
* UPnPService need to check whether arguments are correct or not.
*/
class ActionInfo
{

public :

	/**
	*    ActionInfo Constructor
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
    ActionInfo(IN HSMPSocket hSocket,
		IN SMPString* pszIPAddress,
		IN SMPString* pServiceName,
		IN SMPString* pActionname,
		IN SMPList* pArguments);

	/**
	*    ActionInfo Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
    ~ActionInfo();

	/**
	*    Store socket
	*
	* @param      [in] HSMPSocket hSocket, socket FD
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetSocketFD(IN HSMPSocket hSocket);

	/**
	*    Return socket FD
	*
	* @return	const HSMPSocket, socket FD
	* @see
	* @remark	None
	*
	*/
	const HSMPSocket ReadSocketFD();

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
	SMPInt SetIPAddress(IN SMPString* pIPAddr);

	/**
	*    Return pointer of IPAddress
	*
	* @return	const SMPString*, IPAddress
	* @see
	* @remark	None
	*
	*/
	const SMPString* ReadIPAddress();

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

private :
	/**
	* @brief Socket FD of Request
	*
	* @see
	* @remark	None
	*/
	HSMPSocket mhSocket;
	
	/**
	* @brief IP address of control point
	*
	* @see
	* @remark	None
	*/
	SMPString* mpszIPAddress;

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


};


#endif

