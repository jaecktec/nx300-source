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
* @file		Profile.h
* @brief		Profile class. The super class of CPProfile and DeviceProfile
* @author	ChulSeung Kim (charles0.kim@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/



#ifndef DeviceProfile_H 
#define DeviceProfile_H 


#include "Profile.h"
#include "SMPString.h"
#include "SMPList.h"


class AVServiceAggregator;
class HTTPInfo;
class UPnPControlDevice;


/**
* @brief	 DeviceProfile class
*
* This class .
*/

class DeviceProfile : public Profile //, public AVStatusNotifier 
{
public:
    
	/**
	* This is virtual function to Dispatch a SOAP request of client
	* Implementation of this function will be available in child class.
	*
	* @param	[in] HSMPSocket hSocket, Socket descriptor value
	* @param	[in] SMPString* pIPAddress, Client IP address, this value is need to generate CDS items's URI
	* @param	[in] SMPString* pServiceType, Service Type of action request
	* @param	[in] SMPString* pActionName, Action name of action request
	* @param	[in] SMPList* pArgumentList, Input Argument list of action request
	* @param	[in] SMPUint nRequestID, Request ID value that using to match between WL and remote module
	* @return		None
	* @see			None
	* @remark	None
	* @ingroup Profile
	*
	*/
    virtual SMPVoid HandleAction(HSMPSocket hSocket, SMPString* pIPAddress, SMPString* pServiceType, SMPString* pActionName, SMPList* pArgumentList, SMPUint nRequestID) = 0;
    
    /**
	* This function is to handle the multicast event notification. 3rd party notifications will be
    * intimated to the profile through this call back.
	* Implementation of this function will be available in child class.
	*
	* @param	pPropertyList
	*				[inconst] Property List, this list include stEventProperty structure.
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,								// Success\n
	*					CORE_FAILED,								// Failed\n
	*					CORE_INVALID_PARAM,							// Invalid function argument\n
	* @see
	* @remark	None
	* @see			stEventProperty
	* @ingroup CPProfile
	* @code
	* class XXCP
	* {
	*	SMPString *pSId = GetSIDFromXmlOutputString(Unexcapedxmlstring);
	*	SMPString *pSeq = GetSeqNoFromXmlOutPutString(Unexcapedxmlstring);
	*	SMPList* pPropertyList = new SMPList();
	*	
	*	pPropertyList = GetTheListOfAru(Unexcapedxmlstring);
	*	
	*	CPProfile *pProfile = GetProfile();
	*	return pProfile->HandleMultiCastEventNotification(pPropertyList);
	*		
	* }
	* @endcode
	*
	*/
    virtual SMPUint HandleMultiCastEventNotification(INCONST SMPList* pPropertyList, IN SMPString* pUDN , IN SMPString* pServiceType) = 0;


#if defined(ENABLE_ACL) //ENABLE_ACL
	virtual SMPInt HandleACLNotification(SMPString* aclType,SMPString*eventType ,SMPString* macAddr,SMPString*ipAddr,SMPString*devName)=0;
#endif // ENABLE_ACL
	/**
	* This is virtual function to Handle streaming request of client
	* Implementation of this function will be available in child class.
	*
	* @param	[in] HTTPInfo* pHTTPInfo
	* @param	[in] SMPUint nRequestID, Request ID value that using to match between WL and remote module
	* @return		None
	* @see			None
	* @remark	None
	* @ingroup Profile
	*
	*/
//	virtual SMPVoid HandleStreaming(HTTPInfo* pHTTPInfo, SMPUint nRequestID) = 0;


	virtual SMPInt HandleEventing ( SMPString* pServiceType, SMPList* pStateVariableList ) = 0;
};


#endif // DeviceProfile_H

