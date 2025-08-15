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


#ifndef DMSAPPACTIONINFO_H
#define DMSAPPACTIONINFO_H

#include "DMSAppString.h"
#include "DMSAppHelper.h"

class DMSCDSList;
class HTTPInfo;

/**
* @brief
*
* DMSAppActionInfo has information of SOAP message, UPnPService.
* SOAP message include action name, arguments list.
* UPnPService need to check whether arguments are correct or not.
*/
class DMSAppActionInfo
{

public :

	/**
	*    DMSAppActionInfo Constructor
	*
	* @param      [in] HSMPSocket hSocket, socket FD of control point
	* @param      [in] DMSAppString* pszIPAddress, IP address of control point
	* @param      [in] UPnPService* service, UPnP Service instance pointer
	* @param      [in] char *name, SOAP action name pointer
	* @param      [in] DLNAList& arguments, SOAP argument list
	* @return	None
	* @see
	* @remark	None
	*
	*/
    DMSAppActionInfo(IN SMPInt nConnectionID,
		IN SMPInt nActionID,
		IN DMSAppString* pServiceName,
		IN DMSAppString* pActionname,
		IN DMSAppString* pIPAddress,		
		IN DMSCDSList* pArguments);

	/**
	*    DMSAppActionInfo Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
    ~DMSAppActionInfo();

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
	SMPInt SetArgList(IN DMSCDSList* args);

	/**
	*    Return pointer of Argument List
	*
	* @return	DLNAList*, SOAP Argument List
	* @see
	* @remark	None
	*
	*/
	DMSCDSList*ReadArgList();

	/**
	*    Store IPAddress
	*
	* @param      [in] DMSAppString* pIPAddr, IPAddress
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetActionID(IN SMPInt nActionID);

	/**
	*    Return pointer of IPAddress
	*
	* @return	const DMSAppString*, IPAddress
	* @see
	* @remark	None
	*
	*/
	const SMPInt GetActionID();

	/**
	*    Store Service Name
	*
	* @param      [in] DMSAppString* name, Service Name
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetServiceName(IN DMSAppString* name);

	/**
	*    Return pointer of Service Name
	*
	* @return	const DMSAppString*, Service Name pointer
	* @see
	* @remark	None
	*
	*/
	const DMSAppString* ReadServiceName();


	/**
	*    Store Action Name
	*
	* @param      [in] char* name, SOAP Action Name
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetActionName(IN DMSAppString* name);

	/**
	*    Return pointer of Action Name
	*
	* @return	const char*, Action Name pointer
	* @see
	* @remark	None
	*
	*/
	const DMSAppString* ReadActionName();

	const DMSAppString* ReadIPAddress();	

	SMPInt SetIPAddress(DMSAppString* ipAddress);	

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
	DMSAppString*  mpszUPnPServiceName;

	/**
	* @brief Argument list from SOAP message.
	* This will be implemented with Array or linked list.
	*
	* @see
	* @remark	None
	*/
    
	/**
	* @brief Action name of SOAP message
	*
	* @see
	* @remark	None
	*/
    DMSAppString*	mpszActionName;

	DMSAppString* mpszIPAddress;

   DMSCDSList* mpArgumentList;

};


#endif //DMSAPPACTIONINFO_H


