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
 * @file	UPnPSubscription.h
 * @brief	Manage the information related to a single subscriber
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

#ifndef Subscription_H
#define Subscription_H

#include "SMPString.h"
#include "SMPList.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



///TODO: include header files

/**
  * @brief	 This class manages the information related to a single subscriber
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
//class UPnPSubscription : private SMPUncopyable
class UPnPSubscription
{

////    Constructors and destructors    ////
public :

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	UPnPSubscription();

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	~UPnPSubscription();

////    Operations    ////
public :

	///TODO: This function has to be revisited.
	//int SendNotifyEvent(char* notifyMsgBody);

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPString* GetSID() const;

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	void SetSID(SMPString* pszSID);

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPString* GetSubsIp() const;

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	void SetSubsIp(SMPString* pszSubsIp);

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPList* GetEventCbURLList() const;

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	void AddEventCbURL(SMPString* pszUrl);

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	void RemoveEventCbURL(SMPString* pszUrl);

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt RemoveEventCbURLList();

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt AddEventCbURLList(SMPList* pList);

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPUint32 GetSeqNum() const;

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	void SetSeqNum(SMPUint32 SeqNum);

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt GetSubsPort() const;

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	void SetSubsPort(SMPInt SubsPort);

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt GetSubsTimeout() const;

	/**
	 * @param      [in]
	 * @return
	 * @see		None
	 * @remark	None
	 *
	 */
	void SetSubsTimeout(SMPInt SubsTimeout);

////    Attributes    ////
private:
	/**
	* @brief
	*/
	SMPString* mpszSID;

	/**
	* @brief
	*/
	SMPList* mpEventCbURLList;

	/**
	* @brief
	*/
	SMPString* mpszHostIp;

	/**
	* @brief
	*/
	SMPInt mHostPort;

	/**
	* @brief
	*/
	SMPInt mSubsTimeout;

	/**
	* @brief
	*/
	SMPUint32 mSeqNum;

};

#endif

