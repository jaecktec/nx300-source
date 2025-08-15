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

#ifndef UPNP_COMPABTIBILITY_VXWORKS_H
#define UPNP_COMPABTIBILITY_VXWORKS_H

//#include "vxWorks.h"
#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "stdarg.h"
#include "string.h"
#include "time.h"
//#include "ioLib.h"
//#include "fioLib.h"
//#include "FileManagement/ISFileIO.h"

#define PLATFORM "_VXWORKS"
#undef LINUX
#undef UNIX
#undef WIN32
#undef APPLE
#undef OSCL
#define UNICHAR char


#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#undef NEWLINE
#define NEWLINE "\r\n"



#ifndef __ANSI_STR_FNS
#define _ANSI_STR_FNS
/**
* Redefine ANSI C/C++ string functions
*/
/* String Case Comparison Function */
static int str__casecmp(const char *s1, const char *s2)
{
        while ((*s1 == *s2) || (tolower(*s1) == tolower(*s2))) {
                if (!*s1++) {
                        return 0;
                }
                ++s2;
        }

        return ( (tolower(*s1) < tolower(*s2)) ? -1 : 1 ) ;
}

/* String nCase Comparison Function */
static int str__ncasecmp(const char *s1, const char *s2, int len)
{
        while ((*s1 == *s2) || (tolower(*s1) == tolower(*s2))) {
                if (!*s1++) {
                        return 0;
                }
                ++s2;
		--len;
		if (len <= 0)
			return 0;
        }

        return ( (tolower(*s1) < tolower(*s2)) ? -1 : 1) ;
}

#define strcasecmp str__casecmp
#define strncasecmp str__ncasecmp 

/* String Case StrStr Function */
static char *
str__casestr(const char *s, const char *find)
{	
	char c, sc;
	size_t len;

	if ((c = *find++) != 0) 
	{
		c = tolower((unsigned char)c);
		len = strlen(find);
		do 
		{
			do
			{
				if ((sc = *s++) == 0)
					return (NULL);
			} while ((char)tolower((unsigned char)sc) != c);
		} while (strncasecmp(s, find, len) != 0);
		s--;
	}
	return ((char *)s);
}
#define strcasestr str__casestr
#endif

/*
* Constants
*/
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


/* 
* Types 
*/
//#define int64		__int64
#define  __int64	long long
#define SOCKET	int
#define boolean	int
#define uint64	long
#define DWORD	long long
#define LPCSTR	char*
#define BOOL	int
#define THREAD_FUNCTION	void*
//#define HANDLE ISFileIO*
#ifndef HANDLE
#define HANDLE int
#endif
//typedef unsigned __stdcall	THREAD_FUNCTION;

#define upnp_time	time
#define upnp_time_t	time_t
#define upnp_srand	srand
#define upnp_rand	rand
#define upnp_qsort	qsort
#define upnp_strdup	strdup
#define upnp_malloc	malloc
#define upnp_calloc	calloc
#define upnp_free	free
#define upnp_atoi	atoi
#define upnp_atol	atol
#define snprintf(x, n, ...)	sprintf(x, ... )
#define stricmp		strcasecmp
#define strnicmp	str__ncasecmp
#define _tzset()	printf("tzset\n")

#define MIN(x,y) ((x) > (y) ? (y) : (x))


// prototypes
// thread handling
//#define THREAD_FUNCTION unsigned __stdcall
//void upnp_start_thread(unsigned int ( __stdcall *startProc) (void *),void *param,int nPriority);
//HANDLE upnp_start_joinable_thread(unsigned int ( __stdcall *startProc) (void *),void *param,int nPriority);

// fileio
typedef int	seek_t;

DWORD GetEnvironmentVariable(char* name, char* value, DWORD size);
BOOL SetEnvironmentVariable(char* name, char* value);


#endif //UPNP_COMPABTIBILITY_VXWORKS_H

