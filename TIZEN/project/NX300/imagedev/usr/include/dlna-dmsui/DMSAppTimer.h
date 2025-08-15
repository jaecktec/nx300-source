/*
 * Samsung Handset Platform
 * Copyright (c) 2000 Software Center, Samsung Electronics, Inc.
 * All rights reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Electronics, Inc. ("Confidential Information").  You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung Electronics.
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

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"
#include "DMSCDSList.h"
//#include "SMPType.h"
#include "DMSAppMutex.h"


#define SMP_TIMEOUT_INVALID 0xffff
#define SMPVoid void
#define CALLBACK 

/**
* ProtoType of  timer callback function
* @ingroup Timer
*/
typedef SMPVoid(*  DMSAppTimerCallback )(HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm);

typedef struct stDMSAppTimerInfo
{
	SMPUint				TimerID;
	DMSAppString*				pTimerName;
	timer_t				hTimerHandle;
	SMPAny*				pSockSendRetry;
	DMSAppTimerCallback		timerCallback;
	SMPUint32				ClassIdentifier;
	SMPBool					bIsStarted;
}DMSAppTimerInfo;

class DMSAppTimer
{
public:
	HSMPTimer			SMPCreateTimer(DMSAppString* szTmName);
	SMPBool			SMPStartTimer(HSMPTimer hTimer, SMPUint32 timeout, DMSAppTimerCallback timerCallback, SMPAny* param);
	SMPBool			SMPDeleteTimer(HSMPTimer hTimer);
	DMSAppTimerInfo*	__GetTimerInfo ( HSMPTimer nTimerHandle );
	DMSAppString*			SMPGetTimerNameFromHandle(HSMPTimer nTimerHandle);
	static DMSAppTimer* GetInstance();
	static SMPVoid		DestroyInstance();
    static SMPBool      StopThread();
	static SMPInt 		FreeTimerInfoStructData(SMPAny* pData);
	HSMPTimer GetTimerHandleFromTimerName ( DMSAppString* pName );
private:

	DMSAppTimer() ;
	~DMSAppTimer() ;

	static DMSAppTimer*		m_pDMSAppTimer;
//	static SMPList*			m_pTimerList;
	static HSMPTimer		mTimerHandle;
	static DMSAppTimerInfo*	mpRunningTimer;

	static SMPBool  TimerManipulation( unsigned int idEvent ) ;
//	static SMPVoid CALLBACK TimerProcess(HWND hwnd,UINT uMsg,UINT idEvent, DWORD dwTime );
	SMPBool TimerManipulationOnTimerCancel( HSMPTimer hTimer ) ;
};

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif //_SMP_TIMER_H_

