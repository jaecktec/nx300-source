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

#ifndef UPNP_COMPABTIBILITY_UNIX_H
#define UPNP_COMPABTIBILITY_UNIX_H

#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <stdarg.h>
#include <sys/ioctl.h>
#include <net/if.h>

#define upnp_time_t time_t

//#include <sys/types.h>
//#include <sys/timeb.h>
//#include <signal.h>


#define PLATFORM "LINUX"
#undef UNIX
#undef WIN32
#undef APPLE
#undef OSCL
#define UNICHAR char

#ifndef TRUE
#define TRUE 1
#endif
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
//#define S_IFDIR        0040000         /* directory */
//#define S_IFCHR        0020000         /* character special */
//#define S_IFIFO        0010000         /* pipe */
//#define S_IFREG        0100000         /* regular */


#undef NEWLINE
#define NEWLINE "\r\n"

// types


//#define int64		__int64

#define  __int64				long long
#define SOCKET int
#if !defined(boolean)
//#define boolean int
#define boolean bool
#endif
#define uint64 long
#if !defined(DWORD)
#define DWORD long long
#endif
#define LPCSTR char*
#if !defined(BOOL)
//#define BOOL int
#define BOOL bool
#endif
#define THREAD_FUNCTION void*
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
//#define snprintf  snprintf
#define stricmp strcasecmp
#define strnicmp strncasecmp
//#define perror(__X__)  printf("%s\n",__X__)

//#define _tzset() printf("tzset\n")
#define _tzset()

#define sched_yield SwitchToThread
#define MIN	min

#ifndef FALSE
#define FALSE 0
#endif
// prototypes
// thread handling
//#define THREAD_FUNCTION unsigned __stdcall
//void upnp_start_thread(unsigned int ( __stdcall *startProc) (void *),void *param,int nPriority);
//HANDLE upnp_start_joinable_thread(unsigned int ( __stdcall *startProc) (void *),void *param,int nPriority);

// fileio
typedef int seek_t;

#define upnp_strdup strdup


int GetEnvironmentVariable(char* name, char* value, DWORD size);
int SetEnvironmentVariable(char* name, char* value);
#define SwitchToThread()	Sleep(0)

#endif

