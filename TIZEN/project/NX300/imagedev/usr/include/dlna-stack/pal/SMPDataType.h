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
* @file		SMPDataType.h
* @brief		This file has defines and prototypes of Abtract Data Types and others.
* @author		Ashok Babu Channa ( ashok.channa@samsung.com )
* @version	$1.0$
*/
 
/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef SMPDATATYPE_H
#define SMPDATATYPE_H

/* Header files included */


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <semaphore.h>
#include <signal.h>
#include <errno.h>


#ifndef INCONST
#define INCONST const
#endif

#ifndef IN
#define IN
#endif

#ifndef OUT
#define OUT
#endif

#ifndef INOUT
#define INOUT
#endif

#define SMPULongToPtr 
#define SMPPtrToUlong intptr_t

#ifndef NULL
#define NULL 0
#endif /* NULL */

#define	_T(x)	x

#define SocketEventCallback		SMPSocketEventCallback

//	typedef TCHAR 				Char;
typedef char                           Char;
 
	typedef char 				BufferPtr;
#define BufferFree	free
#define BufferAlloc malloc
#define BufferSet	memset
#define GetBufferLen	strlen
#define BufferCpy	memcpy

/* Typedefs */

/**
* Boolean Data type
* @ingroup SMPType
*/
//typedef	BOOL						SMPBool;
typedef	bool						SMPBool;

/**
* Byte Data type
* @ingroup SMPType
*/
//typedef	BYTE						SMPByte;
typedef	unsigned char						SMPByte;

/**
* Size Data type for getting size of a OS object
* @ingroup SMPType
*/
typedef	size_t						SMPSize;

/**
* 8 bit signed integer
* @ingroup SMPType
*/
typedef	signed char					SMPInt8;

/**
* 8 bit unsigned integer
* @ingroup SMPType
*/
typedef	unsigned char				SMPUint8;

/**
* 16 bit signed integer
* @ingroup SMPType
*/
typedef	signed short				SMPInt16;

/**
* 16 bit unsigned integer
* @ingroup SMPType
*/
typedef	unsigned short				SMPUint16;

/**
* signed integer
* @ingroup SMPType
*/
typedef	signed int					SMPInt;

/**
* unsigned integer
* @ingroup SMPType
*/
typedef	unsigned int				SMPUint;

/**
* 32 bit signed integer
* @ingroup SMPType
*/
typedef	signed long					SMPInt32;

/**
* 32 bit unsigned integer
* @ingroup SMPType
*/
typedef	unsigned long				SMPUint32;

/**
* 64 bit signed integer
* @ingroup SMPType
*/
typedef	signed long long			SMPInt64;

/**
* 64 bit unsigned integer
* @ingroup SMPType
*/
typedef	unsigned long long			SMPUint64;

///**
//* signed integer
//* @ingroup SMPType
//*/
//typedef	SMPInt32					SMPInt;
//
///**
//* unsigned integer
//* @ingroup SMPType
//*/
//typedef	SMPUint32					SMPUint;

/**
* Float datatype
* @ingroup SMPType
*/
typedef	float						SMPFloat;

/**
* Double datatype
* @ingroup SMPType
*/
typedef	double						SMPDouble;

/**
* nothing used for a return of methods
* @ingroup SMPType
*/
//typedef void						SMPVoid;
#define SMPVoid void
/**
* anything used for a argument of methods
* @ingroup SMPType
*/
//typedef	void						SMPAny;
#define SMPAny void
/**
* Unicode or Multibyte character
* @ingroup SMPType
*/
typedef	char						SMPChar;

/**
* A handle to the mutex
* @ingroup Mutex
*/
typedef pthread_mutex_t*					HSMPMutex;

/**
* A handle to the mutex
* @ingroup Mutex
*/
typedef sem_t* HSMPSemaphore;
/**
* A handle to the timer
* @ingroup Timer
*/
typedef SMPUint32						HSMPTimer;

/**
* Milli-second
* @ingroup	Time
*/
typedef SMPUint64					SMPTimeMilliSec;

/**
* Second
* @ingroup	Time
*/
typedef SMPUint64					SMPTimeSec;

#ifdef __cplusplus
}
#endif  /* __cplusplus */


#endif /* SMPDATATYPE_H */

