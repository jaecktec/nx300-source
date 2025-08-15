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

/*! @file		upnp_compatibility_layer_win32.h
*	@brief		Header file to deal with WIN32 compability definitions
*	@author		Christian Gran
*	@version	1.0
*	@date		10/2006
*/

#ifndef UPNP_COMPABTIBILITY_WIN32_H
#define UPNP_COMPABTIBILITY_WIN32_H

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0400 
#endif

//#include <Winsock2.h>	 // PPK commented to fix compilation errors. 19-06-2009
#include <Windows.h>
#include <winbase.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <sys/timeb.h>
#include "shellapi.h"
#include <direct.h> 
#include <signal.h>
#include <process.h>
#include <Iphlpapi.h>
//#include <Ws2tcpip.h>


#define PLATFORM "WIN32"
// no warning for "was declared deprecated"
#pragma warning( disable : 4996 )

// constants
#define PATH_DELIMITER '\\'
#define THREAD_EXIT 0
#define RECV_FLAGS	0

// types
typedef int socklen_t;
typedef HANDLE PROCESS_ID;

#define int64		__int64
#define uint64		unsigned __int64
#define upnp_time_t time_t


// functions
#define upnp_time time

#define upnp_srand	srand
#define upnp_rand	rand

#define upnp_atoi atoi
#define upnp_atol atol

#define upnp_malloc malloc
#define upnp_calloc calloc
#define upnp_free	free

#define snprintf  _snprintf
#define upnp_qsort	qsort
#define upnp_stringdup _strdup
#define sched_yield SwitchToThread
#define MIN min

typedef short UNICHAR;

#define upnp_strdup strdup


// prototypes

// file handling
typedef int seek_t;

// thread handling
#define THREAD_FUNCTION unsigned __stdcall
void upnp_start_thread(unsigned ( __stdcall *startProc) (void *),void *param,int nPriority);
HANDLE upnp_start_joinable_thread(unsigned ( __stdcall *startProc) (void *),void *param,int nPriority);

#endif

