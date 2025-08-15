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
* @file		CommPAL.h
* @brief		This file defines interfaces of the Communicaiton PAL which communicates with C&C component.
* @author	Wonshik Yoon (wonshik.yoon@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef _COMMPAL_H_
#define _COMMPAL_H_

#include "SMPType.h"
#include "SMPString.h"
#include "SMPFile.h"
#include "SMPDir.h"
#include "SMPSocket.h"
#include "SMPARP.h"
#include "NetworkEventListener.h"
#include "NetInfo.h"
#include "NetworkInterface.h"

#ifdef __cplusplus
extern "C" {
#endif



/*********************************** Initailize & Configuration *****************************************/



/**
* This function initialize the Basic PAL Component using the configuration file which is passed.
*
* @param	path [INCONST] A configuration file name with full path.
* @return	If the function succeeds, the return value is nonzero.
*			If the function fails, the return value is zero.
* @See		SMPTerniattePAL
* @ingroup	Configuration
* <p><b>Example:</b>
* @code
*	#define CONFIGURATION_FILE "C:\Config\Signature.txt"
*	...
*	SMPInitializePAL(CONFIGURATION_FILE);
*	...
*   SMPTerniattePAL();
* @endcode
*/
SMPBool SMPInitializePAL(INCONST SMPString* path ,SMPInt nDebugLevel);

/**
* This function reads the signature corresponding to specific type from predefined network interfaces and NIC signatures
*
* @param	type [INCONST]	A type of the signature in SMPSignatureType
* @return	If the function succeeds, the signature name which is corresponding to the type is returned.
*			If the function fails, it returns NULL.
* @see		SMPInitializePAL
* @ingroup	Configuration
*/
SMPBool SMPTerminatePAL(SMPVoid);

/**
* This function stop SMPSignalHandler() thread
*
* @param	type [SMPVoid]
* @return 	If the function succeeds, it retun "TRUE"
*			If the function fails, it return "FALSE"
* @see		SMPStopTimerThreadSMP
* @ingroup	Configuration
*/
SMPBool SMPStopTimerThread(SMPVoid);


/*********************************** Socket *****************************************/


HSMPSocket SMPCreateSocket(INCONST SMPInt addressFamily, INCONST SMPInt sockType, INCONST SMPInt protoType, INCONST HSMPProtocol hProtocol = -1);


SMPBool SMPSocketConnect(INCONST HSMPSocket hSocket, INCONST stSMPSocket socket);


SMPBool SMPSocketBind(INCONST HSMPSocket hSocket, INCONST stSMPSocket bindAddr);


SMPBool SMPSocketListen(INCONST HSMPSocket hSocket, INCONST SMPInt backLog);


SMPBool SMPRegisterAsyncSelect(INCONST HSMPSocket hSocket, INOUT SMPSocketEventCallback eventInd, INCONST SMPInt message, INCONST SMPInt event);


SMPBool SMPSocketSetOpt(INCONST HSMPSocket hSocket, INCONST SMPInt level, INCONST SMPInt optName, INCONST SMPChar* pOptVal, INCONST SMPInt optLen);

SMPVoid SMPSetServerSocketOpt(INCONST HSMPSocket hSocket);

SMPBool SMPSocketGetPeerName ( INCONST HSMPSocket hSocket, INOUT  stSMPSocket* pSockName, SMPInt* Length);

SMPBool SMPSocketClose(INCONST HSMPSocket hSocket);

SMPBool SMPImmediateSocketClose(INCONST HSMPSocket hSocket);

SMPInt SMPSocketSendTo(INCONST HSMPSocket hSocket, INCONST BufferPtr* pBuf, INCONST SMPInt bufLen, INCONST SMPUint32 option, INCONST stSMPSocket destAddr);

SMPInt SMPSocketRecvFrom(INCONST HSMPSocket hSocket, INOUT BufferPtr* pBuf, INCONST int bufLen, INCONST SMPUint32 option, INOUT stSMPSocket* pSourceAddr);

SMPInt SMPSocketSend(INCONST HSMPSocket hSocket, INCONST BufferPtr* pBuf, SMPInt bufLen, SMPUint32 option);

SMPInt SMPSocketRecv(INCONST HSMPSocket hSocket, INOUT BufferPtr* pBuf, INCONST SMPInt bufLen, INCONST SMPUint32 option);

SMPIPV4Addr SMPSocketInetAddr(INCONST SMPString* szIpAddr);

SMPVoid SMPSocketInetNtoa(INCONST SMPIPV4Addr sourceAddr, INOUT SMPString* szIpAddr);

HSMPSocket SMPSocketAccept(HSMPSocket hSocket, stSMPSocket* pPeerAddr);

SMPBool SMPStartAsyncSocketThread( SMPVoid );

SMPBool SMPStopAsyncSocketThread( SMPVoid );

SMPInt SMPSysGetLastSocketError( SMPVoid );

/*For Http */


HSMPSocket SMPCreateHttpSocket(INCONST SMPInt addressFamily, INCONST SMPInt sockType, INCONST SMPInt protoType, INCONST HSMPProtocol hProtocol = -1);


SMPBool SMPHttpSocketConnect(INCONST HSMPSocket hSocket, INCONST stSMPSocket socket);


SMPBool SMPHttpSocketBind(INCONST HSMPSocket hSocket, INCONST stSMPSocket bindAddr);


SMPBool SMPHttpSocketListen(INCONST HSMPSocket hSocket, INCONST SMPInt backLog);


SMPBool SMPHttpRegisterAsyncSelect(INCONST HSMPSocket hSocket, INOUT SMPSocketEventCallback eventInd, INCONST SMPInt message, INCONST SMPInt event);


SMPBool SMPHttpSocketSetOpt(INCONST HSMPSocket hSocket, INCONST SMPInt level, INCONST SMPInt optName, INCONST SMPChar* pOptVal, INCONST SMPInt optLen);

SMPVoid SMPHttpSetServerSocketOpt(INCONST HSMPSocket hSocket);

SMPBool SMPHttpSocketGetPeerName ( INCONST HSMPSocket hSocket, INOUT  stSMPSocket* pSockName, SMPInt* Length);

SMPBool SMPHttpSocketClose(INCONST HSMPSocket hSocket);

SMPInt SMPHttpSocketSendTo(INCONST HSMPSocket hSocket, INCONST BufferPtr* pBuf, INCONST SMPInt bufLen, INCONST SMPUint32 option, INCONST stSMPSocket destAddr);

SMPInt SMPHttpSocketRecvFrom(INCONST HSMPSocket hSocket, INOUT BufferPtr* pBuf, INCONST int bufLen, INCONST SMPUint32 option, INOUT stSMPSocket* pSourceAddr);

SMPInt SMPHttpSocketSend(INCONST HSMPSocket hSocket, INCONST BufferPtr* pBuf, SMPInt bufLen, SMPUint32 option);

SMPInt SMPHttpSocketRecv(INCONST HSMPSocket hSocket, INOUT BufferPtr* pBuf, INCONST SMPInt bufLen, INCONST SMPUint32 option);

SMPIPV4Addr SMPHttpSocketInetAddr(INCONST SMPString* szIpAddr);

SMPVoid SMPHttpSocketInetNtoa(INCONST SMPIPV4Addr sourceAddr, INOUT SMPString* szIpAddr);

HSMPSocket SMPHttpSocketAccept(HSMPSocket hSocket, stSMPSocket* pPeerAddr);

SMPBool SMPHttpStartAsyncSocketThread( SMPVoid );

SMPBool SMPHttpStopAsyncThread( SMPVoid );

SMPBool SMPHttpStopAsyncSocket( SMPVoid );

SMPInt SMPHttpSysGetLastSocketError( SMPVoid );
/******************************** Network_Interface ***********************************/

SMPUint SMPAddNetIfChangeListener (NetworkEventListener *Obj);

SMPVoid  SMPDeleteNetIfChangeListener (SMPUint nID);

SMPBool SMPGetSelectedNetworkInterfacesMA (SMPList *netInterfaces);

SMPBool SMPSelectNetIf (SMPString *FriendlyName) ;

SMPBool  SMPUnselectNetIf (SMPString *FriendlyName) ;

SMPBool SMPGetNetworkInterfacesMA (SMPList *netInterfaces);

SMPString* SMPGetLocalMacAddress();

const NetInfo* SMPReadSelectedNetIfInfo (SMPString *Key_IPaddr);

SMPBool SMPUpdateNetworkInformation(SMPString *FriendlyName ,SMPNetIfStatus nStatus);

NetInfo *SMPGetNetworkInformationMA(SMPString *FriendlyName);

SMPVoid SMPStartNetworkInterfaceScanning(SMPVoid);

SMPVoid SMPGetNetworkInterfaces(SMPList *netInterfaces) ;

SMPString* SMPFindInterfaceAddress (SMPString *ClientIPaddr);

SMPBool SMPCheckClientInterfaceMap (SMPString *ClientIPaddr , SMPString* pInterfaceAdd);

SMPVoid SMPAddClientNInterfaceAddress (SMPString *ClientIPaddr, SMPString *InterfaceAddr);

SMPVoid SMPDeleteInterfaceAddress (SMPString *InterfaceAddr);

SMPVoid SMPSetNetworkInterfaceHSMPProtocol(HSMPProtocol hProtocol);

HSMPProtocol SMPGetNetworkInterfaceHSMPProtocol() ; //sg added 
SMPInt SMPFreeNInterfaceList(SMPAny *NetIfList);


#ifdef __cplusplus
	}
#endif

#endif /* _COMMPAL_H_ */


