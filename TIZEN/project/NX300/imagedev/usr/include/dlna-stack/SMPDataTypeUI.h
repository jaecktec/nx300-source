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
* @file		SMPDataTypeUI.h
* @brief		This file has relative include paths for the smp's datatype header files based on the platform 
* @author		Bala ( bala.rajaram@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef SMPDATATYPEUI_H
#define SMPDATATYPEUI_H


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** 
  * Definition for SHP platform 
  */

#if ( defined(DLNA_SHP) )

#define SMPULongToPtr 
#define SMPPtrToUlong 

#include "Shp.h"
#include "filemgr.h"
#include "memmgr.h"
#include "OsAL.h"
#include "ProtoMgr.h"
#include "Socket.h"
#include "ShpConfig.h"
#include "TimeMgr.h"
#include "ProtoWLAN.h"
#include "ProtoPDG.h"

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

#ifndef SHPCONST
#define CONST const
#endif

#define	_T(x)	x


#define SocketEventCallback		SMPSocketEventCallback
#define BufferFree	free
#define BufferAlloc malloc
#define BufferSet	AcMemset
#define GetBufferLen	AcStrlen
#define BufferCpy	AcMemcpy


/* Typedefs */

typedef char 				Char;

typedef char 				BufferPtr;

/**
* Boolean Data type
* @ingroup SMPType
*/
typedef	BOOL						SMPBool;

/**
* Byte Data type
* @ingroup SMPType
*/
typedef	signed char						SMPByte;

/**
* Size Data type for getting size of a OS object
* @ingroup SMPType
*/
typedef	size_t					SMPSize;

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
typedef	long long						SMPInt64;

/**
* 64 bit unsigned integer
* @ingroup SMPType
*/
typedef	unsigned long long					SMPUint64;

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
typedef void						SMPVoid;

/**
* anything used for a argument of methods
* @ingroup SMPType
*/
typedef	void						SMPAny;

/**
* Unicode or Multibyte character
* @ingroup SMPType
*/
///TODO: BALA handling for multi byte?
typedef	char						SMPChar;

/**
* A handle to the mutex
* @ingroup Mutex
*/
typedef HMutex						HSMPMutex;

/**
* A handle to the mutex
* @ingroup Mutex
*/
typedef HSemaphore				HSMPSemaphore;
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

/**
* Socket Descriptor
* @ingroup SMPType
*/
typedef HSocket  HSMPSocket ;

/**
* The definition for Task handle
*/
typedef HTask HSMPTask;



#elif defined(_LINUX)
/** 
  * Definition for Linux platform 
  */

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
#endif 

#define	_T(x)	x

#define SocketEventCallback		SMPSocketEventCallback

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
// edward 2012.08.06 code fix for porting from D3 to linux
#ifndef BOOL
	#define BOOL bool
#endif

typedef	bool		SMPBool;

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
#define SMPVoid void

/**
* anything used for a argument of methods
* @ingroup SMPType
*/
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

/**
* Socket Descriptor
* @ingroup SMPType
*/
typedef SMPInt  HSMPSocket ;


#elif defined(SMP_PSOS)
/** 
  * Definition for PSOS Platform 
  */


#include <psos.h>
#include <pna.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys_conf.h>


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
#define SMPPtrToUlong 

#ifndef NULL
#define NULL 0
#endif /* NULL */

#define	_T(x)	x

#define SocketEventCallback		SMPSocketEventCallback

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
typedef	int		SMPBool;

/**
* Byte Data type
* @ingroup SMPType
*/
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
typedef	int						SMPInt64;

/**
* 64 bit unsigned integer
* @ingroup SMPType
*/
typedef	unsigned int					SMPUint64;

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
#define SMPVoid void

/**
* anything used for a argument of methods
* @ingroup SMPType
*/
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
typedef unsigned int					HSMPMutex;

/**
* A handle to the mutex
* @ingroup Mutex
*/
typedef unsigned int HSMPSemaphore;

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

/**
* Socket Descriptor
* @ingroup SMPType
*/
typedef SMPInt  HSMPSocket ;


#elif ( defined(_WIN32_WCE) || defined(WINCE) )

/** 
  * Definition for Windows Mobile 6 
  */

#include "windows.h"
#include "Winbase.h"
#include "Winsock2.h"
#include "Ws2tcpip.h "
#include "windef.h"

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
#define SMPPtrToUlong 
#define SocketEventCallback		SMPSocketEventCallback

typedef TCHAR 				Char;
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
typedef	BOOL						SMPBool;

/**
* Byte Data type
* @ingroup SMPType
*/
typedef	BYTE						SMPByte;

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
typedef	INT64						SMPInt64;

/**
* 64 bit unsigned integer
* @ingroup SMPType
*/
typedef	UINT64						SMPUint64;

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
typedef void						SMPVoid;

/**
* anything used for a argument of methods
* @ingroup SMPType
*/
typedef	void						SMPAny;

/**
* Unicode or Multibyte character
* @ingroup SMPType
*/
typedef	TCHAR						SMPChar;

/**
* A handle to the mutex
* @ingroup Mutex
*/
typedef HANDLE						HSMPMutex;

/**
* A handle to the mutex
* @ingroup Mutex
*/
typedef HANDLE				HSMPSemaphore;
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

/**
* Socket Descriptor
* @ingroup SMPType
*/
typedef HANDLE  HSMPSocket ;


#elif ( defined(_WIN32) || defined(WIN32) || defined(WINDOWS) )

/** 
  * Definition for Win XP 
  */


#define _WSPIAPI_COUNTOF(_Array) (sizeof(_Array) / sizeof(_Array[0]))

#include <WinSock2.h>
#include <ws2tcpip.h>
#include "Winbase.h"
#include "tchar.h"
#include "windef.h"

#ifndef INCONST
#define INCONST const										/**< Constant Input */
#endif

#ifndef IN
#define IN													/**< Input */
#endif

#ifndef OUT
#define OUT													/**< Output */
#endif

#ifndef INOUT
#define INOUT												/**< Input and Output both */
#endif

#define SMPULongToPtr ULongToPtr							/**< Unsigned Long to Pointer typecast */
#define SMPPtrToUlong PtrToUlong							/**< Pointer to Unsigned Long typecase */

#define SocketEventCallback		SMPSocketEventCallback		/**< Socket Event call back */

/**
* Wide character Data type
* @ingroup SMPType
*/
typedef TCHAR Char;

/**
* Buffer pointer Data type
* @ingroup SMPType
*/
typedef char 	BufferPtr;

#define BufferFree	free									/**< Memory FREE function */
#define BufferAlloc malloc									/**< Memory ALLOCATE function */
#define BufferSet	memset									/**< Memory SET function */
#define GetBufferLen	strlen								/**< String Length get function */
#define BufferCpy	memcpy									/**< Memory COPY function */

/* Typedefs */

/**
* Boolean Data type
* @ingroup SMPType
*/
typedef	BOOL						SMPBool;

/**
* Byte Data type
* @ingroup SMPType
*/
typedef	BYTE						SMPByte;

/**
* Size Data type for getting size of a OS object
* @ingroup SMPType
*/
typedef	signed int						SMPSize;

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
typedef	INT64						SMPInt64;

/**
* 64 bit unsigned integer
* @ingroup SMPType
*/
typedef	UINT64						SMPUint64;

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
typedef void						SMPVoid;

/**
* anything used for a argument of methods
* @ingroup SMPType
*/
typedef	void						SMPAny;

/**
* Unicode or Multibyte character
* @ingroup SMPType
*/
typedef	TCHAR						SMPChar;

/**
* A handle to the mutex
* @ingroup Mutex
*/
typedef HANDLE						HSMPMutex;

/**
* A handle to the mutex
* @ingroup Mutex
*/
typedef HANDLE				HSMPSemaphore;
/**
* A handle to the timer
* @ingroup Timer
*/
typedef SMPInt32						HSMPTimer;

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

/**
* Socket Descriptor
* @ingroup SMPType
*/
typedef SOCKET  HSMPSocket ;

#endif

#ifdef __cplusplus
}
#endif  /* __cplusplus */


#endif /* SMPDATATYPEUI_H */

