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
* Copyright (C) 2004 Samsung Elec
* All Rights Reserved.
*/

/*! @file		upnp_compatibility_layer.h
*	@brief		Header file to deal with different OS compability definitions
*	@author		Christian Gran
*	@version	1.0
*	@date		03/2004
*/

#ifndef UPNP_COMPABTIBILITY_H
#define UPNP_COMPABTIBILITY_H

// possible defines are
// TV_WINCE
// TV_WIN32
// TV_UNIX
// TV_APPLE
// TV_OSCL

#ifdef TV_WINCE
#include "upnp_compatibility_layer_wince.h"
#endif

#ifdef TV_UNIX
#include "upnp_compatibility_layer_unix.h"
#endif

#ifdef TV_WIN32
#include "upnp_compatibility_layer_win32.h"
#endif

#ifdef TV_APPLE
#include "upnp_compatibility_layer_apple.h"
#endif

#ifdef TV_OSCL
#include "upnp_compatibility_layer_oscl.h"
#endif

#ifdef _VXWORKS
#include "upnp_compatibility_layer_vxworks.h"
#endif

#ifdef ACTIVY
#define NO_TRIAL
#endif


//#define DTCP_IP
#define CREATE_OBJECT_SUPPORT


// for sanity check on malloc
#define MAX_VALUE_MEM 8192  // 8KB for a property value
#define MAX_DYNAMIC_MEM 2000000L // 2 MB for a "dynamic allocated" array/mem space
#define MAX_IP_SIZE 16

#define MAX_PROCESS 50

#define MEDIABROWSER

// for hardcoded discovery when UPnP server resides at service provider
//#define NO_SSDP

#define DLNA_SUPPORT
//#define UPNP_CTT_SUPPORT

#ifdef UPNP_MEDIASERVER
#define MUSIC_SUPPORT
#define MUSIC_ONLY
#undef PICTURE_SUPPORT
#undef PICTURE_ONLY
#undef VIDEO_SUPPORT
#undef VIDEO_ONLY
#endif

#ifdef UPNP_MEDIASERVER_ENHANCED
#define MUSIC_SUPPORT
#undef MUSIC_ONLY
#define PICTURE_SUPPORT
#undef PICTURE_ONLY
#define VIDEO_SUPPORT
#undef VIDEO_ONLY
#endif


#ifdef UPNP_MUSICSERVER_PLUSPLUS
// for enhanced music server use these settings
#ifdef UPNP_MEDIASERVER_ENHANCED
#define MUSIC_SUPPORT
#define MUSIC_ONLY
#undef PICTURE_SUPPORT
#undef PICTURE_ONLY
#undef VIDEO_SUPPORT
#undef VIDEO_ONLY
#endif
#endif

//typedef short UNICHAR;

//#define longlong long long

#ifndef TV_WINCE
#if !defined(longlong)
#define longlong long long
#endif
#endif

#define UPNP_THREAD_STOPPED 0
#define UPNP_THREAD_STOP_REQUESTED -1
#define UPNP_THREAD_RUNNING 1

#define UPNP_INCLUDE_REMOTE_RENDERER

#define IN
#define OUT

#if 0
void upnp_init_thread(char *name);
void upnp_end_thread();

char *to_unix_path(IN OUT char *path);

long getSystemTime(); // give a measurement in milliseconds since system start

/**
   getLastSocketError:
   Returns a description of the last occurred socket error. On systems,
   where such a description is not available, is simply the specific
   error number returned. The returned string points to a static buffer
   that will be modified by the next invocation of this function. The
   string must not be released with free().
*/
char *getLastSocketError();

/**
	setSockOptReuseAddr:
	Enables the re-use of the address described by the supplied socket, when
	the platform does this reliably.
	@param IN socket:	socket to have reusing the address enabled
*/
void setSockOptReuseAddr(IN SOCKET socket);


/**
	setSockOptNoSignal:
	Prohibits to throws a signal on socket disconnections
	so far only used for TV_APPLE
	@param IN socket:	socket
*/
void setSockOptNoSignal(IN SOCKET socket);

/**
	setSockOptSendTimeout:
	Sets send time-out in milliseconds
	@param IN socket:	socket
	@param IN timeout:	timeout
*/
void setSockOptSendTimeout(IN SOCKET socket, IN int timeout);

/**
	setSockOptReceiveTimeout:
	Sets receive time-out in milliseconds
	@param IN socket:	socket
	@param IN timeout:	timeout
*/
void setSockOptReceiveTimeout(IN SOCKET socket, IN int timeout);


// start another process (system call) and wait until it has completet
void system_call_waiting(char *strProg,char *strParam);

// start another process (system call) and do not wait until it has completet
void system_call_no_wait(char *strProg,char *strParam);

// on server terminatzzion kill all clients
void terminate_active_processes();


SOCKET upnp_socket_create_udp();

int upnp_socket_bind(IN SOCKET socket,char *strIP,int nPort);

void setSockOptMulticast(IN SOCKET socket,int nTTL);

int upnp_socket_setSockOptAddMembership(IN SOCKET socket,char *strMultiAddr,char *strMemberAddr);

void upnp_util_get_peername(SOCKET socket, char *strIP, int *nPort);

void upnp_gethostbyname(IN char *strHostname,OUT char *strIP);

SOCKET upnp_socket_create_tcp();

SOCKET upnp_socket_create_udp();

int upnp_socket_listen(SOCKET socket);

int upnp_socket_accept(SOCKET socket);

int upnp_socket_connect(SOCKET socket, char *strIP, int nPort);

// UDP
int upnp_sendto(SOCKET socket, char *buffer, int len, char *strIP, int nPort);
int upnp_recvfrom(SOCKET socket, char *buffer, int len, char *strIP, int *nPort);


int upnp_gethostname(char *strName,int nNameLen);


void upnp_format_time_to_localtime(time_t *nTime,char *strOut,size_t nOutLen);
#endif

#endif

