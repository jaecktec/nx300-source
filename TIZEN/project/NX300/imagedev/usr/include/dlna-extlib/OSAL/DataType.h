// Only for linux
#if defined(_LINUX)

#ifndef DATATYPE_H 
#define DATATYPE_H 

#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/types.h>

#if defined(HANDLE_FS_NOTIFY)
	#include <sys/inotify.h>
	#include <sys/select.h>
#endif

#include <sys/time.h>
#include <unistd.h>
#include <iconv.h>
#include <time.h>

// edward 2012.08.06 code fix for porting from D3 to linux
#define t_char	SMPAChar

#define TCHAR char
#if !defined(DWORD)
//#define DWORD int
#define DWORD long long
#endif
#define UINT unsigned int
#if !defined(longlong)
#define longlong long long
#endif
#define HANDLE FILE*
#define _strdup strdup

// edward 2012.08.16 debug print unitization
//#define tprintf printf
//#define _tprintf printf
//#define FPPrintf printf
#define IN
#define OUT
#define _T(x) x
#define TEXT(x) x
#define INVALID_FILE_HANDLE_VALUE NULL
#define MAX_PATH 512
#define true 1
#define false 0

#define MAXIMUM_WAIT_SOCKETS 1024
#define INVALID_SOCKET_HANDLE -1
#define EVENT_SIZE  ( sizeof (struct inotify_event) )
#define BUF_LEN     ( 1024 * ( EVENT_SIZE + 16 ) )

#define TRUE 1
#define FALSE 0
#if !defined(boolean)
#define boolean bool
#endif

#define GetTickCount() ( (((int)clock())/CLOCKS_PER_SEC)*1000 )
#endif

#endif

