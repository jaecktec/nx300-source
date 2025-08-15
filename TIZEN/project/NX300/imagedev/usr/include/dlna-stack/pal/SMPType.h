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
* @file		SMPType.h
* @brief		This file has defines and prototypes of Abtract Data Types and others.
* @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*
*
*
*/


#ifndef SMPTYPE_H
#define SMPTYPE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "SMPDataTypeUI.h"

/**
* ProtoType of  network callback function for a network interface monitoring
* @ingroup Network_Interface
*/
typedef void (*SMPNetIfMonitorCallback)(SMPInt nType ,SMPUint32 netinfo);


typedef enum
{
	SMP_SUCCESS,
	SMP_FAILED,

	SMP_INVALID_INDEX = -1,
	SMP_UNKNOWN_ERROR = SMP_INVALID_INDEX
}PAL_ERROR_CODE;

/**
* Invalid handle definition
* @ingroup SMPType
*/
#define SMP_INVALID_INDEX -1
#define SMP_INVALID_HANDLE	NULL
#define SMP_INVALID_FILE_HANDLE	NULL
#define SMP_INVALID_SOCKET_HANDLE -1
#define SMP_INVALID_EVENT -1
#define SMP_INVALID_SOCKET	-1
#define SMP_INVALID_MUTEX_HANDLE NULL
/**
* SMPDateTime structure
* @ingroup	Time
*/
typedef struct {
	/** year */
	SMPInt year;
	/** month */
	SMPInt month;
	/** day */
	SMPInt day;
	/** hour */
	SMPInt hour;
	/** minute */
	SMPInt minute;
	/** second */
	SMPInt second;
	/** weekday */
	SMPInt weekday;
	SMPInt uMilliSec;
}stSMPDateTime;

/**
* SMPDate structure
* @ingroup	Time
*/
/*Start Time definitions*/
typedef struct
{
	SMPUint32 year;
	SMPUint32 month;
	SMPUint32 day;
	SMPUint32 weekday;
}stSMPDate;

/**
* SMPTimeMilliSec structure
* @ingroup	Time
*/
typedef struct
{
	SMPUint32		uSeconds;
	SMPUint32		uMilliSec;
}stSMPTimeMilliSec;


typedef struct tagTimeZone
{
	SMPInt32		uLocalOffset; /* Zone Offset + Daylight Offset */
	SMPInt32		uZoneOffset;
	SMPInt32		uDaylightOffset;
}SMPTimeZone;

/**
* ProtoType of  timer callback function
* @ingroup Timer
*/
typedef void(*  SMPTimerCallback )(HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm);


//From SMPSocket.h
//typedef HProtocol	HSMPProtocol;

#define  SMP_ANY_ADDRESS   INADDR_ANY
#define  SMP_USER_SOCKET   IPPROTO_IP

#ifndef TRUE
 #define	TRUE		1
#endif

#ifndef FALSE
 #define	FALSE		0
#endif

//#define Dlna_SocketFdSet		fd_set
//#define Dlna_SocketTimeval		timeval

//#define SMP_INVALID_HANDLE	 INVALID_HOBJ

typedef enum
{
	SMP_SOCKET_AF_INET = AF_INET

}SMPSocketAddrsFamily;


typedef enum
{
	/** Stream */
	SMP_SOCKET_TYPE_STREAM = SOCK_STREAM,

	/** Datagram */
	SMP_SOCKET_TYPE_DATAGRAM = SOCK_DGRAM

}SMPSocketType;



typedef enum
{
	/** IP */
	SMP_IPPROTO_IP  =  IPPROTO_IP,

	/** TCP */
	SMP_IPPROTO_TCP =  IPPROTO_TCP,

	/** UDP */
	SMP_IPPROTO_UDP =  IPPROTO_UDP,

	/**  SOCKET  */
	SMP_SOL_SOCKET =  SOL_SOCKET,

	/**  PROTO  */
	SMP_SOL_PROTO  =  SOL_SOCKET

}SMPProtoType;



typedef enum
{
	/**  Read event  */
	SMP_SOCKET_EVENT_READ =1 ,

	/**  Write event  */
	SMP_SOCKET_EVENT_WRITE =2,

	/**  Accept event  */
	SMP_SOCKET_EVENT_ACCEPT =4,

	/**  Connect event  */
	SMP_SOCKET_EVENT_CONNECT =8,

	/**  Close event  */
	SMP_SOCKET_EVENT_CLOSE =16

}SMPSocketEvent;



typedef enum
{
	SMP_SO_PROTOBEARER =  SO_DEBUG, /* Ignored in SMPSocketSetOpt API */

	SMP_SO_REUSEADDR =  SO_REUSEADDR,

	SMP_SO_IP_ADD_MEMBERSHIP =IP_ADD_MEMBERSHIP,

	SMP_SO_IP_MULTICAST_IF =IP_MULTICAST_IF ,

    SMP_SO_LINGER = SO_LINGER,

    SMP_SO_SNDBUF = SO_SNDBUF

}SMPOptName;



typedef enum
{
	SMP_SOCERR_INVAL = EINVAL,

	SMP_SOCERR_WOULDBLOCK = EWOULDBLOCK,

	SMP_SOCERR_INPROGRESS = EINPROGRESS,

	SMP_SOCERR_ALREADY = EALREADY,

	SMP_SOCERR_NOTSOCK = ENOTSOCK,

	SMP_SOCERR_DESTADDRREQ = EDESTADDRREQ,

	SMP_SOCERR_CONNECTION_BROKEN = EPIPE

}SMPSocketError;

typedef enum
{
	SMP_FILE_READ_ONLY = EACCES

	//_MD:Add more error codes here...

}SMPFileError;

//typedef SMPInt  HSMPSocket ;


typedef void(*SMPSocketEventCallback )(HSMPSocket hSocket, SMPInt type, SMPInt event, SMPInt errorCode) ;


typedef SMPUint32 HSMPDnsTr;


typedef SMPUint32  SMPIPV4Addr ;


typedef SMPUint  SMPPort ;

typedef struct
{
	union
	{
		struct
		{
			SMPUint8	IPByte1;
			SMPUint8	IPByte2;
			SMPUint8	IPByte3;
			SMPUint8	IPByte4;

		}IPByte;

		struct
		{
			SMPUint16	IPShort1;
			SMPUint16	IPShort2;

		}IPShort;

		SMPIPV4Addr	ipV4Address;

	}Un_Address;

}stSMPAddress;


typedef struct
{

	SMPInt16  nType ;

	SMPPort  nPort ;

	stSMPAddress  Address ;

}stSMPSocket;


typedef struct
{
	stSMPAddress	MultiAddr;

	stSMPAddress	InterfaceAddr;

}stSMPMultiCastSocket;

//ALL ABOVE FROM SMPSocket.h

//From SMPSRP.h

typedef SMPUint32 HSMPArp ;

typedef SMPUint32	HSMPProtocol;

typedef SMPUint					HSMPNetIf;

// edward 2012.08.10 code fix for porting from D3 to linux
	typedef FILE*	HSMPFile;

/* This enum enumerates the value for the Network Satus
@ingroup Network_Interface	*/
typedef enum
{
SMP_NETIF_DISABLE,
SMP_NETIF_CONNECTED,
SMP_NETIF_DISCONNECTED
} SMPNetIfStatus;

#define INTERFACE_EXIST 0
#define INTERFACE_NOT_FOUND 1
#define INTERFACE_DIFFERENT_IPADDRESS 2
#define SMP_NIF_MODEM "Modem"
#define SMP_NIF_WLAN	"WLAN"
#define SMP_NIF_BTOOTH "Bluetooth"
#define SMP_NIF_LAN	"LAN"
#define SMP_NIF_NONE "Searching for Network"
#define SMP_NIF_2G "2G Network"
#define SMP_NIF_2_5G "2.5G Network"
#define SMP_NIF_3G "3G Network"
#define SMP_NIF_szEventHandlerName	"DLNA"
#define SMP_NIF_szAppName "DLNA_APP"
#define SMP_NIF_BEARER "Bearer"

/**
* A IP address in integer
* @ingroup Network_Interface
*/
typedef SMPUint32  SMPIPV4Addr ;


/* This enum enumerates the value for the Network Satus
@ingroup Network_Interface	*/
typedef enum
{
	SMP_AVAILABLE_NIC,
	SMP_SELECTED_NIC,
} SMPNetIfType;

/* This enum enumerates the value for the Network Satus
@ingroup Network_Interface	*/
typedef enum
{
	SMP_NIC_ADDED,
	SMP_NIC_REMOVED,
	SMP_NIC_IPCHANGED,
} SMPNetIfEventType;

/**
* Predefined SMP Signature for network interfaces, disk signatures, and so on.
* @ingroup	 Configuration
*/
typedef enum
{
	/** Wifi network Interface */
	NETIF_WIFI,
	/** Activesync Interface */
	NETIF_ACTIVESYNC,
	/** Bluetooth Interface */
	NETIF_BLUETOOTH,
	/** Modem Interface **/
	NETIF_MODEM,
	/** Drive signature of a device */
	NETIF_SEARCHING_FOR_NETWORK,
	/**Bearer type **/
	NETIF_BEARER
} NETIFSignatureType;


/**
* Predefined SMP Signature for debug levels so on.
* @ingroup	 debug
*/
typedef enum
{
	SMP_NO_DEBUG = 0,
	SMP_INFO_LEVEL=1,
	SMP_ERROR_LEVEL=2,
	SMP_DEBUG_LEVEL = 4,
	SMP_PACKET_LEVEL = 8,
	SMP_DPRINT_LEVEL = 16
}DebugLevel;
#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /* SMPTYPE_H */


