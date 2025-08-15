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
* @file		GenericDeviceProfile.h
* @brief		GenericDevice Profile class.
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef GENERICDEVICEPROFILE_H
#define GENERICDEVICEPROFILE_H

#include "DeviceProfile.h"
#include "BasicPAL.h"
#include "GenericDevice.h"
#include "SMPAppInterface.h"
#include "SMPStructure.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


//satish
#include "AccessControlDef.h"

//#if defined(ENABLE_ACL)
#include "AccessControlDef.h"
//#endif

typedef struct
{
	SMPUint		actionID;
	HSMPSocket	socketfd;

}stSocketMappingStruct;

/**
* @brief GenericDeviceProfile
*
* This class provides the handling of the Generic Device Profile.
*
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class GenericDeviceProfile : public DeviceProfile, private SMPUncopyable
class GenericDeviceProfile : public DeviceProfile
{
public:
    /**
	*    GenericDeviceProfile Constructor
	*
	* @param	path
	*				[INCONST] GenericDeviceProfile's device profile file path.
	*
	* @param	callback
	*				[INCONST] Application's notification/request receive callback.
	*
	* @return	None
	* @see
	* @remark	None
	*
	* @ingroup GenericDeviceProfile
	*
	*/
	GenericDeviceProfile ();

	SMPUint InitGenericDeviceProfile( INCONST SMPString* path, INCONST SMP_INIT_T* callback );

    /**
	*    GenericDeviceProfile Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	* @ingroup GenericDeviceProfile
	*
	*/
	~GenericDeviceProfile ( SMPVoid );

public:

	/**
	* This function initializes GenericDeviceProfile classe.
	*
	* @param None
	* @return		SMPUint : CORE_SUCCESS or Error code
	* @remark	None
	* @ingroup GenericDeviceProfile
	* @code
	* @endcode
	*
	*/
	SMPUint Initialize ( SMPVoid );

	/**
	* This function terminate GenericDeviceProfile classe.
	*
	* @param None
	* @return		SMPUint : CORE_SUCCESS or Error code
	* @remark	None
	* @ingroup GenericDeviceProfile
	* @code
	* @endcode
	*
	*/
	SMPVoid Terminate ( SMPVoid );

    /**
	*  This function returns the decription of the GenericDeviceProfile profile.
	*
	* @return	Pointer of SMPString which contains description.
	* @see
	* @remark	None
	*
	* @ingroup GenericDeviceProfile
	*
	*/
	SMPString*	GetDescriptionMA ( SMPVoid );

    /**
	* This is a function to get the type of the device.
	*
	* @return		This function returns the profile type (PROFILE_GenericDeviceProfile).
	* @see			eProfileType
	* @remark	None
	*
	* @ingroup GenericDeviceProfile
	*
	*/
	eProfileType GetType ( SMPVoid );

    /**
	* This is function to set ID of the device
	*
	* @param	nID
	*				ID of profile, this function should be called from StatUp module in CnC
	* @return	None
	* @see		None
	* @remark	None
	*
	* @ingroup GenericDeviceProfile
	*
	*/
	SMPVoid SetProfileID ( SMPUint nID );

    /**
	* This is function to get the profile ID of the device.
	*
	* @return	This function returns the device's profile ID.
	* @see		None
	* @remark	None
	*
	* @ingroup GenericDeviceProfile
	*
	*/
	SMPUint GetProfileID ( SMPVoid );

   	/**
	* This function is used to invoke actions using HTTP. UI uses this function of the profile to send the requests to the client.
	*
	* @param	pUdn
	*				[inconst] Device UDN value
	*				ex ) uuid:8c1ba600-004e-1000-9306-000e35c6028e
	* @param	pServiceType
	*				[inconst] Service type that specified in UPnP specification to get the action
	*				ex )	"urn:schemas-upnp-org:service:ContentDirectory"
	*						"urn:schemas-upnp-org:service:ConnectionManager"
	*						"urn:schemas-upnp-org:service:AVTransport"
	* @param	pActionName
	*				[inconst] Action name in UPnP specification
	* @param	pArgumentList
	*				[inconst] Action argument list, the list include stArgument structure.
	* @param	nID
	*				[inout] action invoke ID, identifier for response.
	* @return	This function returns CORE_SUCCESS if this function is succeed.\n
	*					CORE_SUCCESS,												// Success\n
	*					CORE_FAILED,													// Failed\n
	*					CORE_INVALID_PARAM,									// Invalid function argument\n
	* @see			stArgument
	* @remark	None
	* @ingroup GenericDeviceProfile
	* <p><b>Example:</b>
	* @code
	* class XXCP
	* {
	* 	SMPString* udn = "uuid:8c1ba600-004e-1000-9306-000e35c6028e";
	* 	SMPString* serviceType = "urn:schemas-upnp-org:service:ConnectionManager";
	* 	SMPString* actionName = "PrepareForConnection";
	* 	SMPUint actionID;
	*
	*	 stArgument *RemoteProtocolInfo = (stArgument*) SMPMemAlloc( sizeof(stArgument) );
	*	 stArgument *PeerConnectionManager = (stArgument*) SMPMemAlloc( sizeof(stArgument) );
	* 	tArgument *PeerConnectionID = (stArgument*) SMPMemAlloc( sizeof(stArgument) );
	* 	stArgument *Direction = (stArgument*) SMPMemAlloc( sizeof(stArgument) );
	*
	*	 SMPList* argument = new SMPList*;
	* 	argument->AddItem((SMPAny*)RemoteProtocolInfo);
	* 	argument->AddItem((SMPAny*)PeerConnectionManager);
	* 	argument->AddItem((SMPAny*)PeerConnectionID);
	* 	argument->AddItem((SMPAny*)Direction);
	*
	* 	mpCPProfile->HandleActionInvoke(udn, serviceType, actionName, argument, &actionID);
	*}
	* @endcode
	*
	*/
	SMPVoid HandleAction ( HSMPSocket hSocket, SMPString* pIPAddress, SMPString* pServiceType, SMPString* pActionName, SMPList* pArgumentList, SMPUint nRequestID );

	SMPVoid HandleStreaming ( HTTPInfo* pHTTPInfo, SMPUint nRequestID );

	SMPInt HandleResponse ( SMPUint actionID, SMPInt responseHTTPCode, SMPString* pSoapMsg );

	SMPInt HandleEventing ( SMPString* pServiceType, SMPList* pStateVariableList );

	SMPInt HandleMulticastEventing ( SMPString* pServiceType, SMPList* pStateVariableList );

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
    SMPUint HandleMultiCastEventNotification(INCONST SMPList* pPropertyList, IN SMPString* pUDN, IN SMPString* pServiceType);

    /**
	* This function is used to notify the service status to MRCP.
	*
	* @param	eEventType
	*				Service notification event type like AVEVENT_AVTS_PLAY, AVEVENT_AVTS_STOP...
	*
	* @param	iServiceId
	*				Service Id of the calling service.
	*
	* @param	pSVCNotifyInfo
	*				AV service notification class instance. It will used to pass the data from service to MRCP.
	*
	* @return	None
	* @see		AVNotifyEvent, AVSvcNotifyInfo
	* @remark	This function is used inside the MRCP and MRCP's services.
	*
	*/
//	SMPVoid NotifyServiceStatus ( AVNotifyEvent eEventType, SMPUint iServiceId, AVSvcNotifyInfo * pSVCNotifyInfo ) { };

	/**
	* This is function to handle Network Notification.Network changes are intimated thorgh this function to the profile
	*
	* @param	eNetworkNotificationEvent eType, Eventy type
	* @param	HSMPSocket hSocket, Socket Number
	* @return		None
	* @see			None
	* @remark	None
	* @ingroup Profile
	*
	*/
	SMPVoid HandleNetworkNotification ( eNetworkNotificationEvent eType, HSMPSocket hSocket );

	SMPVoid HandleNICNotification ( eNetworkNotificationEvent eType, SMPString* IPAddr );


    /**
	* This function is used to get the Generic CP intance.
	*
	* @return	Retruns instance of GenericCP.
	*
	* @see		None
	*
	* @remark	This function is used inside the GenericDeviceProfile and GenericDeviceProfile's services.
	*
	*/
	GenericDevice* GetGenericDeviceInterface ( SMPVoid );

	SMPString* GetDescriptionField(SMPString* pTagName);

	SMPUint SetStateVariableModerated(SMPString* pServiceType,
											SMPString* pStateVarName,
											SMPInt pStateVarValue);
	SMPString* GetDescriptionField(SMPString* pServiceName, SMPString* pTagName);
	SMPString* GetFriendlyName();
	
	SMPInt SetFriendlyName(SMPString* pFriendlyName);
	
	SMPString* GetDeviceUDN();
	
	SMPInt SetDeviceUDN(SMPString* pDeviceUDN);

	SMPList* GetIconList();
	SMPString*  GetStateVariableValue( SMPString* pServiceType, SMPString* pStateVariableName ); 	

	SMPVoid SetAdditionalSSDPHeaders( SMPList* pList );

	SMPList* GetServiceInfoList();

	SMPList* GetStateVariableInfoList(SMPString *pServiceType);

	SMPVoid SendByeByeAndAlive( SMPVoid );

	//ACL Related Functions 
	#if defined(ENABLE_ACL)
	SMPInt ACLInitialize();
	SMPInt ACLTerminate();
	SMPInt ACLAddEntry(SMPAclType aclType,SMPString*  pstrMacAddr,SMPString* pstrIPAddr,SMPString* pstrDevName);
	SMPInt ACLDelEntry(SMPAclType aclType,SMPString*  pstrMacAddr,SMPString* pstrIPAddr,SMPString* pstrDevName);
	SMPInt ACLSwpEntry(SMPAclType aclType,SMPString*  pstrMacAddr,SMPString* pstrIPAddr,SMPString* pstrDevName);
	
	SMPInt ACLAddDevNameFilter ( SMPString* pPattern, SMPInt b_include,SMPString* pRejectChars);
	SMPInt ACLRemoveDevNameFilter ( SMPString* pattern, SMPString* reject_chars);
	SMPInt ACLRemoveAllDevNameFilter ( SMPVoid );
	SMPInt ACLGetDevNameFilterCount ( SMPInt* nsFilterCount );
	SMPInt ACLGetDevNameFilterRule ( SMPResponse* pDevNameFilters );

	SMPInt ACLSaveToFile(SMPString*  pstrFilePath);
	SMPInt ACLLoadFromFile(SMPString*  pstrFilePath);
	SMPInt ACLSetMode(SMPAclMode aclMode);
	SMPAclMode ACLGetMode(SMPInt* aclMode);
	SMPInt ACLGetEntryByIP(IN SMPAclType acl_type,IN const SMPChar* keyIPAddr, OUT SMPResponse* entryResponse);
	SMPInt ACLGetEntries(SMPAclType aclType,SMPInt* entry_num,SMPResponse* entry);
	SMPInt HandleACLNotification(SMPString* aclType,SMPString*eventType ,SMPString* macAddr,SMPString*ipAddr,SMPString*devName);
	#endif //ENABLE_ACL

// edward 2012.08.21 merge from D3
    /**
    	Addtional Feature
    	Send Alive Packet only one time via All NICs
    	add by jaekyung on 2012/05/25
    */
    SMPVoid SendAliveOnlyTemporary ( SMPVoid );
    
	//ACL Related Functions 

private:

	/**
	*    Send Error SOAP message (header+body)
	*
	* @param      [in] HTTPInfo* pHTTPInfo, Request HTTP information
	* @param      [in] int HTTPErrorCode, HTTP Error code value
	* @param      [in] int upnpErrorCode, UPnP Error code value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt __SendErrorSOAPMessage ( HSMPSocket hSocket, SMPInt HTTPErrorCode, SMPInt upnpErrorCode );

	HSMPSocket __MapActionIDToSocketFD ( SMPUint actionID );

	SMPInt __RemoveSocketFDFromMappingList ( HSMPSocket hSocket );

	SMPInt __AddToMappingList ( SMPUint mActionID, HSMPSocket hSocket );

private:

	/*
	Profile description
	*/
	SMPString* mpDescription;


	/**
	*    Generic Device
	*
	* @see
	* @remark	None
	*
	*/
	UPnPControlDevice* mpGenericDevice;


	/**
	* @brief	Profile ID
	*
	* @see
	* @remark	None
	*
	*/
	SMPUint mProfileID;


	/**
	* @brief	Profile ID
	*
	* @see
	* @remark	None
	*
	*/
	SMPString* mpDescPath;


	SMPList* mpSocketMappingList;

	SMP_INIT_T*			mpUICallbackInit;			/**<  To Store the UI callback function. */
};

#endif

