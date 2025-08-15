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
  * @file		SMPMutex.h
  * @brief		This file defines interface functionality for SMPMutex.
  * @author	Hochul Shin ( darkblue@samsung.com )
  * @version	$1.0$
  */

/**
  * 	Author 					ChangeDescription
  *     ========                =================
  *  
  *  
  *  
  */
  
#ifndef SMPMUTEX_H
#define SMPMUTEX_H


#include "SMPType.h"
#include "SMPString.h"

typedef enum{
	SMP_MUTEX_FAIL = 0,
	SMP_MUTEX_SUCCESS
	}MutexErrorCode;

class SMPMutex
{

public:
	/**
	* This function creates mutex
	*/
	HSMPMutex CreatingMutex(void);
	
	/**
	* This function creates mutex with mutex name
	*/
	HSMPMutex 	CreatingMutex(SMPString *szMutexName);

	/**
	* This function creates mutex with mutex name
	*/
	HSMPMutex 	CreatingMutex1(SMPString *szMutexName);

	/**
	* This function deletes the mutex
	*/
	SMPBool		DeletingMutex(HSMPMutex hMutex);

	/**
	* This function deletes the mutex
	*/
	SMPBool		DeletingMutex1(HSMPMutex hMutex);

	/**
	* This function acquire the mutex, mentioned by the hMutex param
	*/
	SMPBool		AcquiringMutex(HSMPMutex hMutex);

	/**
	* This function acquire the mutex, mentioned by the hMutex param
	*/
	SMPBool		AcquiringMutex1(HSMPMutex hMutex);

	/**
	* This function release the mutex, mentioned by the hMutex param
	*/
	SMPBool		ReleasingMutex(HSMPMutex hMutex);

	/**
	* This function release the mutex, mentioned by the hMutex param
	*/
	SMPBool		ReleasingMutex1(HSMPMutex hMutex);

	/**
	* This function returns the instance of SMPMutex
	*/
	static SMPMutex* GetInstance( SMPVoid );

	/**
	* This function destroys the instance of this
	*/
	static SMPVoid DestroyInstance( SMPVoid );

	/**
	* SMPMutex destructor
	*/
	~SMPMutex() ;

private:
	/**
	* SMPMutex private constructor
	*/
	SMPMutex() ;

	static SMPMutex* m_pSMPMutex;
	
	pthread_mutexattr_t stMutexAttr;

} ;

#endif // SMPMUTEX_H

