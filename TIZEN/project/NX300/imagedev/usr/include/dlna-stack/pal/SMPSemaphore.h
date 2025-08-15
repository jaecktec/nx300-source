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
  * @file		SMPSemaphore.h
  * @brief		This file defines interface functionality for SMPSemaphore.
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

#ifndef SMPSEMPAPHORE_H
#define  SMPSEMPAPHORE_H

#include "SMPType.h"
#include "SMPString.h"

class SMPSemaphore
{
public:

	/**
		* This function creates the semaphore with semaphoreName and count
		*
		* @param	[IN] pszSemaphoreName
		* @param	[IN] count
		*
		* @return 	This function returns Semaphore Handle when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPSemaphore
		*
		* <p><b>Example:</b>
		* @code
		*
		*	SMPSemaphore* pInstance = SMPSemaphore::GetInstance();
		*	pInstance->SMPSemaphoreCreate((SMPString*)pszSemaphoreName, count);
		*
		* @endcode
		*/
	HSMPSemaphore SMPSemaphoreCreate(SMPString *pszSemaphoreName, SMPInt count );

	/**
		* This function deletes the semaphore for the given semaphore handle
		*
		* @param	[IN] semaphore handle
		*
		* @return 	This function returns TRUE when its succeed. Otherwise return FALSE.
		*
		* @ingroup	SMPSemaphore
		*
		* <p><b>Example:</b>
		* @code
		*
		*	SMPSemaphore* pInstance = SMPSemaphore::GetInstance();
		*	pInstance->SMPSemaphoreCreate((SMPString*)pszSemaphoreName, count);
		*
		* @endcode
		*/
	 SMPBool SMPDeleteSemaphore(HSMPSemaphore hSem);

	/**
		* This function release the semaphore for the given semaphore handle
		*
		* @param	[IN] semaphore handle
		*
		* @return 	This function returns TRUE when its succeed. Otherwise return FALSE.
		*
		* @ingroup	SMPSemaphore
		*
		* <p><b>Example:</b>
		* @code
		*
		*	SMPSemaphore* pInstance = SMPSemaphore::GetInstance();
		*	pInstance->SMPSemaphoreRelease(hSem);
		*
		* @endcode
		*/
	 SMPBool SMPSemaphoreRelease(HSMPSemaphore hSem);

	/**
		* This function wait for the semaphore mentioned by the param for time timeout
		*
		* @param	[IN] semaphore handle
		* @param	[IN] timeout	
		*
		* @return 	This function returns TRUE when its succeed. Otherwise return FALSE.
		*
		* @ingroup	SMPSemaphore
		*
		* <p><b>Example:</b>
		* @code
		*
		*	SMPSemaphore* pInstance = SMPSemaphore::GetInstance();
		*	pInstance->SMPWaitSemaphore(hSem, timeout);
		*
		* @endcode
		*/
	SMPBool SMPWaitSemaphore(HSMPSemaphore hSem, SMPUint32 timeout);

	/**
		* This function returns the instance of SMPSemaphore
		*
		* @param	SMPVoid
		*
		* @return 	This function returns SMPSemaphore object when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPSemaphore
		*
		* <p><b>Example:</b>
		* @code
		*
		*	SMPSemaphore* pInstance = SMPSemaphore::GetInstance();
		*	pInstance->SMPWaitSemaphore(hSem, timeout);
		*
		* @endcode
		*/
	static SMPSemaphore* GetInstance( SMPVoid );

	/**
		* This function destroy the instance of this object
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	SMPSemaphore
		*
		* <p><b>Example:</b>
		* @code
		*
		*		SMPSemaphore::DestroyInstance();
		*
		* @endcode
		*/
	static SMPVoid DestroyInstance( SMPVoid );

	/**
		*  SMPSemaphore destructor
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	SMPSemaphore
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	~SMPSemaphore() ;

private:


	/**
		*  SMPSemaphor private constructor
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	SMPSemaphore
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	SMPSemaphore() ;

	static SMPSemaphore* m_pSMPSemaphore ;

} ;

#endif //SMPSEMAPHORE_H

