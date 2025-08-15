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
* @file		SMPSocket.h
* @brief		This file has defines and prototypes of socket.
* @author	Bharadwaj J ( bharadwaj.j@samsung.com )
* @version	$1.0$
*/
 
/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

//For SHP

#ifndef SMPSOCKET_H
#define SMPSOCKET_H

#include "SMPType.h"
#include "SMPString.h"
#include "SMPList.h"
#include "SMPMutex.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"

typedef int SOCKET;

// edward 2012.08.13 code fix for porting from D3 to linux
//class SocketMonitorItem : private SMPUncopyable
class SocketMonitorItem
{
private :
	HSMPSocket nSocketID;
	SMPUint64		nEventID;
public :
	SocketMonitorItem(HSMPSocket p_SocketID, SMPUint64 p_EventID)
	{
		nSocketID = p_SocketID;
		nEventID = p_EventID;
	};
	~SocketMonitorItem(SMPVoid) {};

	HSMPSocket GetSocketID(SMPVoid) 
	{
		return nSocketID;
	};

	SMPUint64 GetEventID(SMPVoid) 
	{
		return nEventID;
	};
};

// edward 2012.08.13 code fix for porting from D3 to linux
//class SMPSocketClass : private SMPUncopyable
class SMPSocketClass
{
private:

	SMPInt numberofOpenSockets;

	static SMPSocketClass* _SocketClassInstance ;

	SMPSocketClass() ;

	~SMPSocketClass() ;

	HSMPTimer mhTimer;

	SMPUint uiTimerId;

	HSMPTimer StartSocketMonitorTimer();
	
	SMPInt StartTimerThread();
	
	
	SMPInt StopTimerThread();

	SMPVoid StopSocketMonitorTimer( HSMPTimer hTimer);


	SMPList *socketItems;

	SMPUint64 GetSocketItemEventID(HSMPSocket p_SocketID);

	SMPVoid AddSocketItem(HSMPSocket p_SocketID, SMPUint64 p_EventID);

	SMPVoid ClearAllSocketItems(SMPVoid);

	SMPVoid InitializeSocketItems(SMPVoid);

	SMPVoid TerminateSocketItems(SMPVoid);
	
	SMPBool InitializeSocketEvent(int threadid);

	SMPBool InitializeHttpSocketEvent();	
	
	
	SMPBool TerminateSocketEvent(int threadid);
	
	SMPBool TerminateHTTPSocketEvent();
	
public :

	SMPBool gTimerFlag;

	static SMPVoid SocketMonitorTimerHandler ( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm );

	static SMPSocketClass* GetInstance();

	static SMPVoid DestroyInstance();

	static void __TempCallback(HSMPSocket hSocket, SMPInt type, SMPInt event1, SMPInt errorCode);

	HSMPSocket CreateSocket(INCONST SMPInt addressFamily, INCONST SMPInt sockType, INCONST SMPInt protoType, INCONST HSMPProtocol hProtocol = -1);

	SMPBool SockConnect(INCONST HSMPSocket hSocket, INCONST stSMPSocket socket);

	SMPBool SockBind(INCONST HSMPSocket hSocket, INCONST stSMPSocket bindAddr);

	SMPBool SockListen(INCONST HSMPSocket hSocket, INCONST SMPInt backLog);

	SMPBool RegisterAsyncSelect(INCONST HSMPSocket hSocket, INOUT SMPSocketEventCallback eventInd, INCONST SMPInt message, INCONST SMPInt event1);

	SMPBool SocketSetOpt(INCONST HSMPSocket hSocket, INCONST SMPInt level, INCONST SMPInt optName, INCONST SMPChar* pOptVal, INCONST SMPInt optLen);

	SMPBool SocketGettingPeerName ( INCONST HSMPSocket hSocket, INOUT  stSMPSocket* pSockName, SMPInt* Length);

	SMPBool SocketClosed(INCONST HSMPSocket hSocket);

	SMPBool SocketImmediateSocketClose(INCONST HSMPSocket hSocket);
	
	SMPInt SocketSendingTo(INCONST HSMPSocket hSocket, INCONST BufferPtr* pBuf, INCONST SMPInt bufLen, INCONST SMPUint32 option, INCONST stSMPSocket destAddr);

	SMPInt SocketRecvingFrom(INCONST HSMPSocket hSocket, INOUT BufferPtr* pBuf, INCONST int bufLen, INCONST SMPUint32 option, INOUT stSMPSocket* pSourceAddr);

	SMPInt SockSend(INCONST HSMPSocket hSocket, INCONST BufferPtr* pBuf, SMPInt bufLen, SMPUint32 option);

	SMPInt SockRecv(INCONST HSMPSocket hSocket, INOUT BufferPtr* pBuf, INCONST SMPInt bufLen, INCONST SMPUint32 option);

	SMPIPV4Addr SocketStringToInt(INCONST SMPString* szIpAddr);

	SMPVoid SocketIntToString(INCONST SMPIPV4Addr sourceAddr, INOUT SMPString* szIpAddr);

	HSMPSocket SockAccept(HSMPSocket hSocket, stSMPSocket* pPeerAddr);

	SMPVoid SetServerSocketOpt(HSMPSocket hSocket);
	
	SMPBool StopAsyncSocketThread( SMPVoid );
	
	SMPBool StartAsyncSocketThread( SMPVoid );
	
	SMPInt GetLastSocketError( SMPVoid );
	/*HTTP Separte Task sockets*/

	HSMPSocket CreateHttpSocket(INCONST SMPInt addressFamily, INCONST SMPInt sockType, INCONST SMPInt protoType, INCONST HSMPProtocol hProtocol = -1);

	SMPBool HttpSockConnect(INCONST HSMPSocket hSocket, INCONST stSMPSocket socket);

	SMPBool HttpSockBind(INCONST HSMPSocket hSocket, INCONST stSMPSocket bindAddr);

	SMPBool HttpSockListen(INCONST HSMPSocket hSocket, INCONST SMPInt backLog);

	SMPBool HttpRegisterAsyncSelect(INCONST HSMPSocket hSocket, INOUT SMPSocketEventCallback eventInd, INCONST SMPInt message, INCONST SMPInt event1);

	SMPBool HttpSocketSetOpt(INCONST HSMPSocket hSocket, INCONST SMPInt level, INCONST SMPInt optName, INCONST SMPChar* pOptVal, INCONST SMPInt optLen);

	SMPBool HttpSocketGettingPeerName ( INCONST HSMPSocket hSocket, INOUT  stSMPSocket* pSockName, SMPInt* Length);

	SMPBool HttpSocketClosed(INCONST HSMPSocket hSocket);

	SMPInt HttpSocketSendingTo(INCONST HSMPSocket hSocket, INCONST BufferPtr* pBuf, INCONST SMPInt bufLen, INCONST SMPUint32 option, INCONST stSMPSocket destAddr);

	SMPInt HttpSocketRecvingFrom(INCONST HSMPSocket hSocket, INOUT BufferPtr* pBuf, INCONST int bufLen, INCONST SMPUint32 option, INOUT stSMPSocket* pSourceAddr);

	SMPInt HttpSockSend(INCONST HSMPSocket hSocket, INCONST BufferPtr* pBuf, SMPInt bufLen, SMPUint32 option);

	SMPInt HttpSockRecv(INCONST HSMPSocket hSocket, INOUT BufferPtr* pBuf, INCONST SMPInt bufLen, INCONST SMPUint32 option);

	SMPIPV4Addr HttpSocketStringToInt(INCONST SMPString* szIpAddr);

	SMPVoid HttpSocketIntToString(INCONST SMPIPV4Addr sourceAddr, INOUT SMPString* szIpAddr);

	HSMPSocket HttpSockAccept(HSMPSocket hSocket, stSMPSocket* pPeerAddr);

	SMPVoid HttpSetServerSocketOpt(HSMPSocket hSocket);

	SMPBool HttpStartAsyncSocketThread( SMPVoid );

    SMPBool HttpStopAsyncThread( SMPVoid );

    SMPBool HttpStopAsyncSocket( SMPVoid );

	SMPInt HttpGetLastSocketError( SMPVoid );
	static SMPVoid AcquireTimerListLock() ;

	static SMPVoid ReleaseTimerListLock()   ;

	static SMPVoid CreateTimerListLock()  ;

	static SMPVoid DeleteTimerListLock()   ;

public:
	SOCKET sockFD ;
private:
	static HSMPMutex mSocketListLock;
	
} ;
#endif

