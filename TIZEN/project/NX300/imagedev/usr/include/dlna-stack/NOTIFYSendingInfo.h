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
* @file		NOTIFYSendingInfo.h
* @brief	This file has the class which helps to send the service's subscription notifies.
* @author	TN R&D
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef NOTFYSENDINGINFO_H
#define NOTFYSENDINGINFO_H

// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


/**
* @brief	NotifySendingInfo class helps to send info between NOTIFYClient Service and other service.
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class NotifySendingInfo : private SMPUncopyable
class NotifySendingInfo
{
public:
	 /**
	 * @brief	Constructor which initialises the fields Attributes used in NotifySendingInfo class.
	 *
	 * @param   [in] pszIP - IP Address
	 * @param   [in] Port - Port Number
	 * @param   [in] pszBuffer -Buffer
	 * @param   [in] BufferLength - Buffer Length
	 * @return	None
	 * @remark	None
	 * @ingroup	NotifySendingInfo
	 *
	 */
	NotifySendingInfo(SMPString* pszIP, 
		SMPInt Port, 
		BufferPtr* pszBuffer, 
		SMPInt BufferLength)
		:mpszIP(NULL)
		,mPort(0)
		,mpszBuffer(NULL)
		,mBufferLength(0)
	{
		mpszIP = new SMPString(pszIP);
		mPort = Port;
		mpszBuffer = (BufferPtr*)SMPMemAllocMA(sizeof(BufferPtr) * (BufferLength + 1));
		SMPMemSet(mpszBuffer, 0, sizeof(BufferPtr) * (BufferLength + 1));
		SMPMemCpy(mpszBuffer, pszBuffer, BufferLength);		
		mBufferLength = BufferLength;	
	}

	/**
	* @brief	Destrctor deletes the field attributes used in the class
	*
	* @param    [in]  none
	* @param    [out] none
	* @return	No return type
	* @see		   
	* @remark	None
    * @ingroup	NotifySendingInfo	
	*
	*/
	~NotifySendingInfo()
	{
		if(mpszIP)
		{
			delete mpszIP;
			mpszIP = NULL;
		}		
		if(mpszBuffer)
		{
			SMPMemFree(mpszBuffer);
			mpszBuffer = NULL;
		}
		mPort = 0;
		mBufferLength = 0;
	}

	/**
	 * @brief	SetIPAddress
	 *
	 * @param   [in]  SMPString* pszIP
	 * @return	SMPVoid	   
	 * @remark	   
     * @ingroup	NotifySendingInfo		 
	 */
	SMPVoid SetIPAddress(SMPString* pszIP)
	{
		mpszIP = pszIP;
	}

	/**
	 * @brief	SetPortNumber
	 *
	 * @param   [in]  SMPInt nPort
	 * @return	SMPVoid
	 * @remark	
	 * @ingroup	NotifySendingInfo		 
	 */
	SMPVoid SetPortNumber(SMPInt nPort)
	{
		mPort = nPort;
	}

#if 0
	/**
	 * SetNotifyBuffer
	 *
	 * @param      [in]  BufferPtr* pszBuffer
	 * @return	   void   
	 * @remark	   
	 */
	void SetNotifyBuffer(BufferPtr* pszBuffer)
	{
		mpszBuffer = pszBuffer;
	}

	/**
	* SetBufferLength
	*
	* @param      [in]  SMPInt nPort
	* @return	   void
	* @remark	   
	*/
	void SetBufferLength(SMPInt nBufferLength)
	{
		mBufferLength = nBufferLength;
	}
#endif

	/**
	 * @brief	GetIPAddress
	 *
	 * @param   [in]  SMPVoid
	 * @return	SMPString* mpszIP
	 * @remark	
	 * @ingroup	NotifySendingInfo		 
	 */
	const SMPString* ReadIPAddress(SMPVoid)
	{
		return mpszIP;
	}

	/**
	 * @brief	GetPortNumber
	 *
	 * @param   [in]  SMPVoid
	 * @return	SMPInt mPort
	 * @remark	   
	 * @ingroup	NotifySendingInfo		 
	 */
	SMPInt GetPortNumber(SMPVoid)
	{
		return mPort;
	}

	/**
	 * @brief	GetNotifyBuffer
	 *
	 * @param   [in]  SMPVoid
	 * @return	BufferPtr* mpszBuffer
	 * @remark	  
	 * @ingroup	NotifySendingInfo		 
	 */
	const BufferPtr* ReadNotifyBuffer(SMPVoid)
	{
		return mpszBuffer;
	}
	
	/**
	* @brief	GetPortNumber
	*
	* @param    [in]  SMPVoid
	* @return	SMPInt mBufferLength
	* @remark	   
	* @ingroup	NotifySendingInfo		
	*/
	SMPInt GetBufferLength(SMPVoid)
	{
		return mBufferLength;
	}

private:
	/**
	 * @brief	IP address of subscriber
	 */
	 SMPString* mpszIP;

	 /**
	 * @brief	Port of subscriber
	 */
	 SMPInt mPort;

	 /**
	 * @brief	Buffer of notify message
	 */
	 BufferPtr* mpszBuffer;

	 /**
	 * @brief	Buffer length of buffer
	 */
	 SMPInt mBufferLength;

};

#endif // NOTFYSENDINGINFO_H

