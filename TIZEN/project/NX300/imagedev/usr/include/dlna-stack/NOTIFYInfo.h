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
* @file		NOTIFYInfo.h
* @brief	This file has the class which helps to send info between NOTIFYClient Service and other service.
* @author	Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef NOTFYINFO_H
#define NOTFYINFO_H

/**
* @brief	NotifyInfo class helps to send info between NOTIFYClient Service and other service.
*/
class NotifyInfo
{
public:
	 /**
	 * @brief	Constructor which initialises the fields Attributes used in NotifyInfo class.
	 *
	 * @param      none.
	 * @return	   No return type   
	 * @remark	   None
	 *
	 */
	NotifyInfo()
		:mStateVariable(NULL)
		,mSubscription(NULL)
		,mUPnPService(NULL)
	{
	}

	/**
	 * @brief		SetStateVariable helps to set the state variable which has to be notified
	 *
	 * @param      [in]  StateVariable* pStateVariable - points to the state variable which has to be notified
	 * @return	   SMPVoid
	 * @remark	   Used in State varible State change
	 */
	SMPVoid SetStateVariable(StateVariable* pStateVariable)
	{
		mStateVariable = pStateVariable;
	}
	
	/**
	 * @brief	SetSubscription helps to set the subscribtion which has to be notified
	 *
	 * @param   [in]  UPnPSubscription* pSubscription - points to the subscribtion which has to be notified
	 * @return	SMPVoid
	 * @remark	Used in initial notification message
	 */
	SMPVoid SetSubscription(UPnPSubscription* pSubscription)
	{
		mSubscription = pSubscription;
	}
	/**
	 * @brief	SetServiceType helps to set the UPnPService which has to be notified.
	 *
	 * @param   [in] UPnPService* szServiceType - points to the service to <br>
	 *				which the state varible belongs or to the subscribtion belongs
	 * @return	   SMPVoid   
	 * @remark	   
	 */
	SMPVoid SetServiceType(UPnPService* szServiceType)
	{
		mUPnPService = szServiceType;
	}
	/**
	 * @brief	GetStateVariable helps to get the statevarible stored
	 *
	 * @param   [in]  SMPVoid
	 * @return	StateVariable* - points to the state varible.	   
	 * @remark	   
	 */
	StateVariable* GetStateVariable(SMPVoid)
	{
		return mStateVariable;
	}
	/**
	 * @brief		GetSubscription helps to get the subscribtion stored
	 *
	 * @param      [in]  SMPVoid
	 * @return	   UPnPSubscription* - points to the subscribtion stored.	   
	 * @remark	   
	 */
	UPnPSubscription*  GetSubscription(SMPVoid)
	{
		return mSubscription;
	}
	/**
	 * @brief	GetServiceType helps to get the subscribtion stored
	 *
	 * @param   [in]  SMPVoid
	 * @return	UPnPService* - points to the service which is stored.	   
	 * @remark	  
	 */
	UPnPService*  GetServiceType(SMPVoid)
	{
		return mUPnPService;
	}

	/**
	 *@brief		Destrctor deletes the field attributes used in the class
	 *
	 * @param      [in]  none
	 * @param      [out] none
	 * @return	   No return type
	 * @see		   
	 * @remark	   None
	 *
	 */
	~NotifyInfo()
	{
	}
	
private:
	/**
	 * @brief	Points to the state varible which has to be notified
	 */
	 StateVariable* mStateVariable;
	 /**
	 * @brief Points to the subscribtion which has to be notified
	 */
	 UPnPSubscription* mSubscription;
	 /**
	 * @brief Points to the service which has the above mentioned state varible or Subscribtion
	 */
	 UPnPService* mUPnPService;
};

#endif // NOTFYINFO_H

