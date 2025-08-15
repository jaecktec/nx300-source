/**
* This program is subject to copyright protection in
* accordance with the applicable law. It must not, except
* where allowed by law, by any means or in any form be
* reproduced, distributed or lent. Moreover, no part
* of the program may be used, viewed, printed, disassembled
* or otherwise interfered with in any form, except where
* allowed by law, without the express written consent
* of the copyright holder.
*
* Copyright (C) 2006 Samsung Elec
* All Rights Reserved.
*/

/*! @file		upnp_compatibility_layer_wince.h
*	@brief		Header file for WINCE compability definitions
*	@author		Christian Gran
*	@version	1.0
*	@date		10/2006
*/

#ifndef UPNP_COMPABTIBILITY_WINCE_H
#define UPNP_COMPABTIBILITY_WINCE_H

#include <Windows.h>
#include <winbase.h>
#include <Winsock2.h>
#include <Iptypes.h>
#include <Iphlpapi.h>
#include <stdio.h>
#include <string.h>




#define upnp_time_t time_t

#include "wce/time_wce.h"
#include "shellapi.h"
//#include <sys/types.h>
//#include <sys/timeb.h>
//#include <signal.h>


#define PLATFORM "WINCE"
#undef UNIX
#undef WIN32
#undef APPLE
#undef OSCL

// constants
#define THREAD_EXIT 0
#define RECV_FLAGS	0
#define STARTF_USESHOWWINDOW    0x00000001
#define PATH_DELIMITER '\\'
#define _A_NORMAL       0x00    /* Normal file - No read/write restrictions */
#define _A_RDONLY       0x01    /* Read only file */
#define _A_HIDDEN       0x02    /* Hidden file */
#define _A_SYSTEM       0x04    /* System file */
#define _A_SUBDIR       0x10    /* Subdirectory */
#define _A_ARCH         0x20    /* Archive file */
#define S_IFDIR        0040000         /* directory */
#define S_IFCHR        0020000         /* character special */
#define S_IFIFO        0010000         /* pipe */
#define S_IFREG        0100000         /* regular */


#undef NEWLINE
#define NEWLINE "\r\n"

// types

typedef int socklen_t;
typedef HANDLE PROCESS_ID;

#define int64		__int64

typedef __int64				longlong;
typedef unsigned __int64	uint64;
//typedef unsigned __stdcall	THREAD_FUNCTION;


// functions
#define upnp_time time

#define upnp_srand	srand
#define upnp_rand	rand

#define upnp_qsort	qsort

#define upnp_malloc malloc
#define upnp_calloc calloc
#define upnp_free	free
#define upnp_atoi	atoi
#define	upnp_atol	atol
#define _beginthreadex CreateThread
#define snprintf  _snprintf
#define strdup _strdup
#define stricmp _stricmp
#define strnicmp _strnicmp

//#define perror(__X__)  printf("%s\n",__X__)
//#define _tzset() printf("tzset\n")
#define perror(__X__)
#define _tzset()

#define sched_yield SwitchToThread
#define MIN	min

typedef short UNICHAR;

// prototypes
// thread handling
#define THREAD_FUNCTION unsigned __stdcall
void upnp_start_thread(unsigned int ( __stdcall *startProc) (void *),void *param,int nPriority);
HANDLE upnp_start_joinable_thread(unsigned int ( __stdcall *startProc) (void *),void *param,int nPriority);

// fileio
typedef int seek_t;

#define upnp_strdup strdup


DWORD GetEnvironmentVariable(LPCSTR name, LPSTR value, DWORD size);
BOOL SetEnvironmentVariable(LPCSTR name, LPCSTR value);
#define SwitchToThread()	Sleep(0)

#endif

