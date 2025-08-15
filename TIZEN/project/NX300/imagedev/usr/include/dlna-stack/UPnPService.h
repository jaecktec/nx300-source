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
 * @file	UPnPService.h
 * @brief	Manage the information related to Services, i.e. service specs.
 * @author  Balasubramaniyan R
 * @version $1.0$
 */
 
/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/




#ifndef UPnPService_H
#define UPnPService_H

#include "UPnPSubscription.h"
#include "UPnPAction.h"
#include "StateVariable.h"
#include "XMLUtils.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



#define BACKSLASH _T("/")



/**
  * @brief	 This class serves as a main class for all upnp services. This class in turn creates upnp actions, arguments, and
  * state variables. the instance of this created for each service.
  *
  * @par Functions:
  * @par Interface:
  * @par Sequence:
  * @par Example
  * @code
  * @endcode
  * @see
  * @author Balasubramaniyan R
  */
// edward 2012.08.13 code fix for porting from D3 to linux
//class UPnPService : private SMPUncopyable
class UPnPService
{

////    Constructors and destructors    ////
public :

	/**
	 * @brief	This is the constructor
	 * @param   [in] None
	 * @return	SMPVoid
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService
	 *
	 */
	UPnPService(SMPVoid);

	/**
	 * @brief	This is the destructor
	 * @param   [in] None
	 * @return	SMPVoid
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 
	 *
	 */
	~UPnPService();


////    Operations    ////
public :

	/**
	 * @brief	This function returns the UPNPAction list. This list contains information about all the actions within this service
	 * @param   [in] None
	 * @return	SMPList*
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 
	 *
	 */
	SMPList* GetActionList( SMPVoid ) const;

	/**
	 * @brief 	This functions adds an UPNPAction into this service instance
	 * @param   [in] pAction -the action instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		RemoveAction
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid AddAction(UPnPAction* pAction);

	/**
	 * @brief	This functions removes an UPnP action.
	 * @param   [in] pAction -the action instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		AddAction
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid RemoveAction(UPnPAction* pAction);

	/**
	 * @brief	This deletes all the action instances within the service
	 * @param   [in] None
	 * @return	int
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPInt RemoveActionList( SMPVoid );

	/**
	 * @brief	This constructs the UPnPAction*
	 * @param   [in] None
	 * @return	UPnPAction*
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	UPnPAction* ConstructAction(SMPVoid);

	/**
	 * @brief	This returns UPnPAction* based on action name string from the actions of this service
	 * @param   [in] pszAction -the action name
	 * @return	UPnPAction*
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	UPnPAction* FindActionByName(SMPString* pszAction) const;

	/**
	 * @brief	This function returns the State variables list. This list contains information about all the state variables within this service
	 * @param   [in] None
	 * @return	SMPList*
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPList* GetStateVarList( SMPVoid ) const;

	/**
	 * @brief	This functions adds an StateVariable into this service instance
	 * @param   [in] pStateVar -the state variable instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		RemoveStateVar
	 * @remark	None
	 * @ingroup	UPnPService	 	 	 
	 *
	 */
	SMPVoid AddStateVar(StateVariable* pStateVar);

	/**
	 * @brief	This functions removes an state variable.
	 * @param   [in] pStateVar -the state variable instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		AddStateVar
	 * @remark	None
	 * @ingroup	UPnPService	 	 	 
	 *
	 */
	SMPVoid RemoveStateVar(StateVariable* pStateVar);

	/**
	 * @brief	Detes all the state variable instances within the service
	 * @param   [in] None
	 * @return	int
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 	 
	 *
	 */
	SMPInt RemoveStateVarList( SMPVoid );

	/**
	 * @brief	cotructs the StateVariable*
	 * @param   [in] None
	 * @return	StateVariable*
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 	 
	 *
	 */
	StateVariable* ConstructStateVar(SMPVoid);

	/**
	 * @brief	fins stateVariable* based on state variable name
	 * @param   [in] pszAction -the state variable name
	 * @return	StateVariable*
	 * @see		None
	 * @remark	None
	 *
	 */
	StateVariable* FindStateVarByName(SMPString* pszStateVar) const;

	/**
	 * @brief	This function returns the subscriber  list. This list contains information about all the subscriptions for this service
	 * @param   [in] None
	 * @return	SMPList*
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 	 
	 *
	 */
	SMPList* GetSubscriberList( SMPVoid ) const;

	/**
	 * @brief 	This functions adds an UPnPSubscription into this service instance
	 * @param   [in] pSubscription -the subscriber instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		RemoveSubscriber
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid AddSubscriber(UPnPSubscription* pSubscription);

	/**
	 * @brief	This functions removes an UPnPSubscription
	 * @param   [in] pSubscription -the subscriber instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		AddSubscriber
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid RemoveSubscriber(UPnPSubscription* pSubscription);

	/**
	 * @brief	This deletes all the subscriber instances within the service
	 * @param   [in] None
	 * @return	int
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPInt RemoveSubscriberList( SMPVoid );

	/**
	 * @brief	This constructs the UPnPSubscription*
	 * @param   [in] None
	 * @return	UPnPSubscription*
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	UPnPSubscription* ConstructSubscriber(SMPVoid);

	/**
	 * @brief	Removes additional fields list
	 * @param   [in] None
	 * @return	UPnPSubscription*
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */

	SMPInt RemoveAdditionalFieldsList( SMPVoid );
	
	/**
	 * @brief	This returns UPnPSubscription* based on subscriber ID
	 * @param   [in] pszSID -the subscriber ID
	 * @return	UPnPSubscription*
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	  
	 *
	 */
	UPnPSubscription* FindSubscriberBySID(SMPString* pszSID) const;

	/**
	 * @brief	This returns the description file base path of the service xml. This path is used to construct the physical
	 * 			path of service description file for DMS.
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetDescFileBasePath
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPString* GetDescFileBasePath( SMPVoid ) const;

	/**
	 * @brief	This sets the description file base path of the service xml
	 * @param   [in] pszDescFilePath - the description file path
	 * @return	SMPVoid
	 * @see		GetDescFileBasePath
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid SetDescFileBasePath(SMPString* pszDescFilePath);

	/**
	 * @brief	This returns the control callback URL of the service
	 * @param   [in] None
	 * @return	char* - NULL on failure
	 * @see		SetControlCbURL
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPString* GetControlCbURL( SMPVoid ) const;

	/**
	 * @brief	This sets the control callback URL of the service
	 * @param   [in] pszControlURL
	 * @return	SMPVoid
	 * @see		GetControlCbURL
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid SetControlCbURL(SMPString* pszControlURL);

	/**
	 * @brief	This returns the URL of the service description file
	 * @param   [in] None
	 * @return	char* - NULL on failure
	 * @see		SetServDescURL
	 * @remark	This is used in serving the description file
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPString* GetServDescURL( SMPVoid ) const;

	/**
	 * @brief	This sets the URL of the service description file
	 * @param   [in] pszDescURL
	 * @return	SMPVoid
	 * @see		GetServDescURL
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid SetServDescURL(SMPString* pszDescURL);

	/**
	 * @brief	This returns the service description file as a buffer
	 * @param   [in] None
	 * @return	char* - NULL on failure
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPString* GetServDescXML( SMPVoid );

	/**
	 * @brief	This returns the size of the service description file
	 * @param   [in] None
	 * @return	int
	 * @see		None
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPInt GetServDescXMLSize( SMPVoid ) const;

	/**
	 * @brief	This returns the Event Callback URL of the service
	 * @param   [in] None
	 * @return	char* - NULL on failure
	 * @see		SetEventCbURL
	 * @remark	None
	 *
	 *
	 */
	SMPString* GetEventCbURL( SMPVoid ) const;

	/**
	 * @brief	This sets the Event Callback URL of the service
	 * @param   [in] pszEventURL
	 * @return	SMPVoid
	 * @see		GetEventCbURL
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid SetEventCbURL(SMPString* pszEventURL);

	/**
	* @brief	Getter for service name
	* @param  	[in] SMPVoid
	* @return	Service Name
	* @warning	None
	* @exception  None
	* @see		None
	* @remark	None
    * @ingroup	UPnPService	 	
	*
	*/
	SMPString* GetServiceName( SMPVoid ) const;

	/**
	* @brief	Setter for Service Name
	* @param    [in] Service Name
	* @return	SMPVoid
	* @warning	None
	* @exception  None
	* @see		None
	* @remark	None
    * @ingroup	UPnPService	 	
	*
	*/
	SMPVoid SetServiceName(SMPString* pszServiceName);

	/**
	 * @brief	This returns the service type of the service
	 * @param   [in] None
	 * @return	char* - NULL on failure
	 * @see		SetServiceType
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPString* GetServiceType( SMPVoid ) const;

	/**
	 * @brief	 This sets the service type of the service
	 * @param   [in] pszServiceType
	 * @return	SMPVoid
	 * @see		GetServiceType
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid SetServiceType(SMPString* pszServiceType);

	/**
	* @brief	This returns the service version of the service
	* @param    [in] None
	* @return	SMPString* - NULL on failure
	* @see		SetServiceType
	* @remark	None
	* @ingroup	UPnPService	 	
	*
	*/
	SMPString* GetServiceVersion( SMPVoid ) const;

	/**
	* @brief	This sets the service version of the service
	* @param    [in] pszServiceType
	* @return	SMPVoid
	* @see		GetServiceType
	* @remark	None
	* @ingroup	UPnPService	 	
	*
	*/
	SMPVoid SetServiceVersion(SMPString* pszServiceVersion);

	/**
	 * @brief	This returns the Service ID of the service
	 * @param   [in] None
	 * @return	char* - NULL on failure
	 * @see		SetServiceID
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPString* GetServiceID( SMPVoid ) const;

	/**
	 * @brief	This sets the Service ID of the service
	 * @param   [in] pszServiceID
	 * @return	SMPVoid
	 * @see		GetServiceID
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid SetServiceID(SMPString* pszServiceID);

	/**
	 * @brief	This returns the specification minor version of the service
	 * @param   [in] None
	 * @return	char* - NULL on failure
	 * @see		SetSpecMinorVer
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPString* GetSpecMinorVer( SMPVoid ) const;

	/**
	 * @brief	This sets the specification minor version of the service
	 * @param   [in] pszSpecMinorVer
	 * @return	SMPVoid
	 * @see		GetSpecMinorVer
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid SetSpecMinorVer(SMPString* pszSpecMinorVer);

	/**
	 * @brief	This returns the specification major version of the service
	 * @param   [in] None
	 * @return	char* - NULL on failure
	 * @see		SetSpecMajorVer
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPString* GetSpecMajorVer( SMPVoid ) const;

	/**
	 * @brief	This sets the specification major version of the service
	 * @param   [in] pszSpecMajorVer
	 * @return	SMPVoid
	 * @see		GetSpecMajorVer
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid SetSpecMajorVer(SMPString* pszSpecMajorVer);

	/**
	 * @brief	This is used to find whether the service description file for this particular service is received and parsed. 
	 * @return	SMPBool
	 * @see		SetServDescFileReceived
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPBool IsServDescFileReceived( SMPVoid ) const;

	/**
	 * @brief	This function sets the boolean variable indicating that the service description file is received 
	 * @return	SMPVoid
	 * @see		IsServDescFileReceived
	 * @remark	None
	 * @ingroup	UPnPService	 	 
	 *
	 */
	SMPVoid SetServDescFileReceived( SMPVoid );	

	/**
	 * @brief	This function parses the service description file, populates the service, action, state variable information
	 * @param   [in] pszDescBuffer - the xml buffer
	 * @return	int error value
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt ParseServiceDescFile(SMPString* pszDescBuffer);

	/**
	* @brief	This function parses and sets the state variable information
	* @param    [in] Parser dom node
	* @return	int error value
	* @seeNone
	* @remark	None
	* @ingroup	UPnPService	 	
	*
	*/
	SMPInt __ParseStateVariable( SMPXmlParser * xp );

    /**
     * @brief	Retrieves the sequence number for the multi cast notification  
     * @param   SMPVoid
     * @return	Sequence number
     * @seeNone
     * @remark	None
	 * @ingroup	UPnPService	      
     *
     */
    SMPUint32 GetMNotifySeqNum( SMPVoid ) const;

	/**
	* @brief	Retrieves additional fields in service description file.
	* @param    SMPVoid
	* @return	Returns list of additional description fields
	* @see		None
	* @remark	None
	* @ingroup	UPnPService	    	
	*
	*/
	SMPList* GetServiceDescTagList( SMPVoid );

    /**
     * @brief	Sets the Sequence number for multi cast notifications
     * @param   [in] Sequence number
     * @return	SMPVoid
     * @see		None
     * @remark	None
	 * @ingroup	UPnPService	         
     *
     */
    SMPVoid SetMNotifySeqNum(SMPUint32 SeqNum);

	/**
	* @brief 	Retrieves service description tag value
	* @param    [in] Field Name
	* @return	Field Value
	* @see		None
	* @remark	None
	* @ingroup	UPnPService	    	
	*
	*/
	SMPString* GetServiceDescriptionTagValue(SMPString* pFieldName);

	/**
	* @brief	Retrieves Description XML data
	* @param    SMPVoid
	* @return	
	* @see		None
	* @remark	None
	* @ingroup	UPnPService	    	
	*
	*/
	SMPChar* GetDescriptionXMLDataMA( SMPVoid );
	
	SMPVoid ClearVolatileData();

private:
	/**
	* @brief	This function parses the spec version and populates it.
	* @param    [in] xp
	* @return	SMPVoid
	* @see		None
	* @remark	None
	* @ingroup	UPnPService	    	
	*
	*/
	SMPVoid __ParseSpecVersion( SMPXmlParser * xp );

	/**
	* @brief	This function parses the argumnet list and populates it.
	* @param    [in] xp
	* @param    [in] pAction
	* @param    [in] pListChildNode	
	* @return	CORE_SUCCESS in case of success, error otherwise.
	* @see		None
	* @remark	None
	* @ingroup	UPnPService	    		
	*
	*/
	SMPInt __ParseArgumentList( SMPXmlParser * xp, UPnPAction* pAction, SMPNodeXml *pListChildNode);

	/**
	* @brief	This function parses the allowed value list and populates it.
	* @param    [in] xp
	* @param    [in] pStateVariable	
	* @return	SMPVoid
	* @see		None
	* @remark	None
	* @ingroup	UPnPService	    		
	*
	*/
	SMPVoid __ParseAllowedValueList( SMPXmlParser * xp, StateVariable* pStateVariable );

	/**
	* @brief	This function parses the action list and populates it.
	* @param    [in] xp
	* @return	CORE_SUCCESS in case of success, error otherwise.
	* @see		None
	* @remark	None
	* @ingroup	UPnPService	    		
	*
	*/
	SMPInt __ParseActionList( SMPXmlParser * xp );

	////    Attributes    ////
private:

	/**
	* @brief
	*/
	SMPString* mpszControlCbURL;

	/**
	* @brief
	*/
	SMPString* mpszSerDescURL;

	/**
	* @brief
	*/
	SMPString* mpszEventSubURL;

	/**
	* @brief
	*/
	SMPString* mpszServiceName;

	/**
	* @brief
	*/
	SMPString* mpszServiceType;

	/**
	* @brief
	*/
	SMPString* mpszServiceVersion;

	/**
	* @brief
	*/
	SMPString* mpszServiceID;

	/**
	* @brief
	*/
	SMPString* mpszSpecMajorVersion;

	/**
	* @brief
	*/
	SMPString* mpszSpecMinorVersion;

	/**
	* @brief
	*/
	SMPString* mpszServDesc;

	/**
	* @brief
	*/
	SMPString* mpszDescFileBasePath;

	/**
	* @brief
	*/
	SMPList* mpActionList;

	/**
	* @brief
	*/
	SMPList* mpSubscriberList;

	/**
	* @brief
	*/
	SMPList* mpStateVarList;

	/**
	* @brief
	*/
	SMPUint32 mpMNotifySeqNum;

	/**
	* @brief
	*/
	SMPBool mDescFileReceived;	

	/**
	* @brief
	*/
	SMPList* mpAdditionalFiledsInServiceDescFile;

	/**
	* @brief Full description file 
	*/
	SMPString *mFullDescriptionFile;

};


#endif // UPnPService_H

