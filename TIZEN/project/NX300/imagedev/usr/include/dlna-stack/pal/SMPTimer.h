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
* @file		SMPTimer.h
* @brief	This file has the declarations for SMPTimer class
* @author   Manjunath	( Manjunath.D@samsung.com )
* @version	$1.0$
*/
 
/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

/**
 * This file redefines standard library functions by simple macros or a new
 * implementation. Wrapping a standard library function with a macro helps us to
 * replace the function with a new one without modifying other parts of source codes.
 * The main reason for replacing them is the case that a standard library function
 * is mal-functioned at some targets or we want to improve its performance.
 *
 * @author	Manjunath.D
 */

#ifndef _SMP_TIMER_H_
#define _SMP_TIMER_H_


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "SMPType.h"
#include "SMPString.h"
#include "SMPList.h"
#include "SMPType.h"
#include "SMPMutex.h"


#define SMP_TIMEOUT_INVALID 0xffff
#define SMPVoid void
#define CALLBACK 

typedef struct stSMPTimerInfo
{
	SMPUint				TimerID;
	SMPString*				pTimerName;
//	SMPUint				hTimerHandle;
	timer_t				hTimerHandle;
	SMPAny*				pSockSendRetry;
	SMPTimerCallback		timerCallback;
	SMPUint32			ClassIdentifier;
	SMPBool				bIsStarted;
}SMPTimerInfo;

class SMPTimer
{
public:

	/**
	* This function created timer
	*
	* @param	szTmName
	*			[IN] Timer Name
	*
	* @return 	This function returns Timer Handle when its succeed. Otherwise return SMP_INVALID_INDEX.
	*
	* @ingroup	SMPTimer
	*
	* <p><b>Example:</b>
	* @code
	*
	*	SMPTimer*	pTimerInstance = SMPTimer::GetInstance();
	*	pTimerInstance->SMPCreateTimer( szTmName );
	*
	* @endcode
	*/
	HSMPTimer	SMPCreateTimer(SMPString* szTmName);

	/**
		* This function starts Timer
		*
		* @param	hTimer
		*			[IN] Timer Handle
		* @param	timeout
		*			[IN] timeout
		* @param	timerCallback
		*			[IN] timerCallback
		* @param	param
		*			[IN] params to the timer callback
		*
		* @return 	This function returns TRUE when its succeed. Otherwise return FALSE.
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SMPTimer*	pTimerInstance = SMPTimer::GetInstance();
		*	pTimerInstance->SMPStartTimer( hTimer, timeout, timerCallback, param );
		*
		* @endcode
		*/	
	SMPBool	SMPStartTimer(HSMPTimer hTimer, SMPUint32 timeout, SMPTimerCallback timerCallback, SMPAny* param);

	/**
		* This function deletes the timer
		*
		* @param	hTimer
		*			[IN] Handle to the timer
		*
		* @return 	This function returns TRUE when its succeed. Otherwise return FALSE.
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	SMPTimer*	pTimerInstance = SMPTimer::GetInstance();
		*	pTimerInstance->SMPDeleteTimer( hTimer );
		*
		* @endcode
		*/
	SMPBool	SMPDeleteTimer(HSMPTimer hTimer);

	/**
		* This function gets the timer information
		*
		* @param	None
		*
		* @return 	This function returns pointer of the data when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*
		*	pTimerInfo = __GetTimerInfo ( nTimerHandle );
		*	if ( pTimerInfo )
		*	{
		*		pTimerName = new SMPString ( pTimerInfo->pTimerName );
		*	}
		*
		* @endcode
		*/
	SMPTimerInfo*	__GetTimerInfo ( HSMPTimer nTimerHandle );

	/**
		* This function gets the timer name from the given timer Handle.
		*
		* @param	nTimerHandle
		*			[IN]	Timer Handle
		*
		* @return 	This function returns pointer of the timer name when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*
		*	SMPTimer*	pTimerInstance = SMPTimer::GetInstance();
		*	pTimerInstance->SMPGetTimerNameFromHandle ( TimerID );
		*
		* @endcode
		*/
	SMPString*	SMPGetTimerNameFromHandle(HSMPTimer nTimerHandle);

	/**
		* This function gets an instance of the Timer Object.
		*
		* @param	void
		*
		* @return 	This function returns SMPTimer object instance.
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*
		*	SMPTimer*	pTimerInstance = SMPTimer::GetInstance();
		*	pTimerInstance->SMPGetTimerNameFromHandle ( TimerID );
		*
		* @endcode
		*/
	static SMPTimer* GetInstance( SMPVoid );

	/**
		* This function destroys the SMPTimer instance.
		*
		* @param	Void
		*
		* @return 	Void
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*
		*	SMPTimer*	pTimerInstance = SMPTimer::GetInstance();
		*	pTimerInstance->SMPGetTimerNameFromHandle ( TimerID );
		*	
		*	SMPTimer::DestroyInstance();
		* @endcode
		*/
	static SMPVoid	DestroyInstance( SMPVoid );

	/**
		* This function destroys the SMPTimer instance.
		*
		* @param	SMPBool
		*
		* @return 	TRUE / FALSE
		*
		* @ingroup	StopThread
		*
		* <p><b>Example:</b>
		* @code
		*
		*	pthread_join(TimerTask, NULL);
		*
		*	SMPTimer::StopThread();
		* @endcode
		*/
    static SMPBool StopThread();

	/**
		* This function frees the timer info structure.
		*
		* @param	[IN] SMPTimerInfo
		*
		* @return 	Success / Failure
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*
		*	if ( m_pTimerList )
		*	{
		*		m_pTimerList->RemoveAllListItem(SMPTimer :: FreeTimerInfoStructData) ;
		*		delete m_pTimerList;
		*		m_pTimerList = NULL;
		*	}
		* @endcode
		*/
	static SMPInt 	FreeTimerInfoStructData(SMPAny* pData);

	/**
		* This function retrieves the timer handle from timer name.
		*
		* @param	pName
		*			[IN] Timer Name
		*
		* @return 	Handle to the timer.
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*
		*	SMPTimer*	pTimerInstance = SMPTimer::GetInstance();
		*	pTimerInstance->GetTimerHandleFromTimerName(pTimerName);
		*
		* @endcode
		*/
	HSMPTimer GetTimerHandleFromTimerName ( SMPString* pName );
private:

	/**
		* This is a default constructor for SMPTimer Class.
		*
		* @param	void
		*
		* @return 	none
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*
		*	m_pSMPTimer = new SMPTimer ( );
		*
		*	if ( ! m_pSMPTimer )
		*	{
		*		return NULL ;
		*	}
		*
		* @endcode
		*/	
	SMPTimer() ;

	/**
		* This function is destructor for SMPTimer
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		* @endcode
		*/	
	~SMPTimer() ;

	/**
		* This function is used for Timer Manipulation
		*
		* @param	[IN] idEvent
		*
		* @return 	SMPBool
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		* @endcode
		*/
	static SMPBool  TimerManipulation( unsigned int idEvent ) ;
//	static SMPVoid CALLBACK TimerProcess(HWND hwnd,UINT uMsg,UINT idEvent, DWORD dwTime );

	/**
		* This function does the required functionality in Timer Cancellation.
		*
		* @param	hTimer
		*			[IN] Timer Handle
		*		
		* @return 	This function returns TRUE when its succeed. Otherwise return FALSE.
		*
		* @ingroup	SMPTimer
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	TimerManipulationOnTimerCancel( hTimer );
		*
		* @endcode
		*/
	SMPBool TimerManipulationOnTimerCancel( HSMPTimer hTimer ) ;

	static SMPTimer*		m_pSMPTimer;
	static HSMPTimer		mTimerHandle;
};

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif //_SMP_TIMER_H_

