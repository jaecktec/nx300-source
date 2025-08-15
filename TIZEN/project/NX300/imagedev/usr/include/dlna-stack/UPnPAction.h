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
 * @file	UPnPAction.h
 * @brief	Manage the information related to UPnP Action
 * @author   Balasubramaniyan R
 * @version $1.0$
 */


/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef Action_H
#define Action_H

#include "SMPList.h"
#include "UPnPArgument.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



/**
  * @brief	 This class serves as a main class for storing UPnP action information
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
//class UPnPAction : private SMPUncopyable
class UPnPAction
{
////    Constructors and destructors    ////
public :

	/**
	 * This is the constructor
	 * @param      [in] None
	 * @return	void
	 * @see		None
	 * @remark	None
	 *
	 */
	UPnPAction();

	/**
	 * This is the destructor
	 * @param      [in] None
	 * @return	void
	 * @see		None
	 * @remark	None
	 *
	 */
	~UPnPAction();


////    Additional operations    ////
public :
	/**
	 * This function returns the argument list. This list contains information about all the arguments within this action
	 * @param      [in] None
	 * @return	DLNAList*
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPList* GetArgumentList() const;

	/**
	 * This functions adds an argument into this action instance
	 * @param      [in] pArgument -the argument instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		RemoveArgument
	 * @remark	None
	 *
	 */
	void AddArgument(UPnPArgument* pArgument);

	/**
	 * This functions removes an UPnP argument instance.
	 * @param      [in] pArgument -the argument instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		AddArgument
	 * @remark	None
	 *
	 */
	void RemoveArgument(UPnPArgument* pArgument);

	/**
	 * This deletes all the argment instances within the service
	 * @param      [in] None
	 * @return	int
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt RemoveArgumentList();

	/**
	 * This constructs the UPnPArgument*
	 * @param      [in] None
	 * @return	UPnPArgument*
	 * @see		None
	 * @remark	None
	 *
	 */
	UPnPArgument* ConstructArgument(void);

	/**
	 * This returns UPnPArgument* based on argument name string
	 * @param      [in] pszArgName -the argument name
	 * @return	UPnPArgument*
	 * @see		None
	 * @remark	None
	 *
	 */
	UPnPArgument* FindArgumentByName(SMPString* pszArgName) const;

	/**
	 * This returns the Action Name
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetActionName
	 * @remark	None
	 *
	 */
	SMPString* GetActionName() const;

	/**
	 * This sets the Action Name
	 * @param      [in] pActionName
	 * @return	void
	 * @see		GetActionName
	 * @remark	None
	 *
	 */
	void SetActionName(SMPString* pszActionName);


////    Attributes    ////
private:
	/**
	* @brief
	*/
	SMPString* mpszActionName;

	/**
	* @brief
	*/
	SMPList* mpArgumentList;

};


#endif // Action_H

