/*
* Copyright (c) 2008 TN R&D center, Samsung Electronics, Inc.
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*/

/************************************************************************/
/* ServerToHandleFileTransfer.h															*/
/*@author : Bharadwaj J	bharadwaj.j@samsung.com	*/
/************************************************************************/

/**
* 	   Author				ChangeDescription
*   
*  	Ashok				Merged with Lismore Changes on 16th March
*  
*  
*/
#ifndef SERVER_TO_HANDLE_FT
#define SERVER_TO_HANDLE_FT

#include "SMPHTTPUILib.h"
#include "DMSCDSList.h"
#include "DMSAppHelper.h"

typedef SMPVoid (*FnConnectionCallback)( IN SMPInt profileId, IN SMPInt ConnectionID );

class ServerInterface
{
public:
	virtual ~ServerInterface() {} ;

//	virtual SMPBool HandleHeader(SMPHTTPRequestHeaderInfo* headerInfo) = 0;
	virtual SMPBool HandleHeader(IN SMPHeaderInfo headerInfo) = 0;

	virtual 	SMPBool HandlePayload(SMPInt profileId, IN SMPInt ConnectionID, IN eHTTPVersion HTTPVer, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN SMPChar *URI, IN BufferPtr *PayLoad, IN SMPBool bFinishedRecv) = 0;

	virtual 	SMPBool SendResponse (SMPInt RespType) = 0;
};
typedef struct stServerMappingInfo
{
	SMPInt ProfileID;
	SMPInt ConnID;
	ServerInterface* pInstance;

}MappingInfo;



//Making this a singleton class because I want to start only one HTTP Server profile.
//All my import URIs will be on only my IP and one port.
//There might be multiple connections, each conn will be stored along with an instance to recv packet for that conn in the struct above.
class ServerToHandleFileTransfer
{

	ServerToHandleFileTransfer();

	~ServerToHandleFileTransfer();
	
public:

	static ServerToHandleFileTransfer* GetInstance();


	static SMPVoid DestroyInstance();
	

	static SMPVoid SMPHTTPRequestReceiveNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN eHTTPVersion HTTPVer, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN SMPChar *URI, IN BufferPtr *PayLoad, IN SMPBool bFinishedRecv, IN SMP_ERROR_CODE ErrorCode) ;


	static SMPVoid  SMPHTTPSendResponseNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar *URI, IN SMP_ERROR_CODE ErrorCode) ;


//	static SMPVoid SMPHTTPSendRequestCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar *URI, IN SMP_ERROR_CODE ErrorCode) ;


//	static SMPVoid  SMPHTTPResponseReceiveCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN BufferPtr* PayLoad, IN SMPBool bEndOfResp, IN SMP_ERROR_CODE ErrorCode) ;


	static SMPVoid  SMPHTTPExceptionNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN eExceptionType ExceptionType) ;


	static SMPVoid  SMPHTTPRequestHeaderInfoNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode) ;


//	static SMPVoid  SMPHTTPResponseHeaderInfoNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode) ;


	static SMPVoid  SMPHTTPConnectNotificationCallback(IN SMPInt profileId, IN SMPInt ProfileConnectionID, IN SMPInt NewConnectionID, IN SMP_ERROR_CODE ErrorCode);

	static eHTTP_ERROR_MSG StartHTTPServer(SMPUint nDmsProfielId , DMSAppString* ipaddress ,SMPInt nPort);

	static  SMPBool StopHTTPServer(DMSAppString* ipaddress);

	
	static SMPBool AddInstanceToList(IN SMPInt profileId, IN SMPInt ProfileConnectionID, ServerInterface* pInstance);

	static ServerInterface* FindInstanceInMappingList(IN SMPInt ProfileConnID);

	static SMPBool RemoveInstanceFromList(IN SMPInt ProfileConnectionID);
	
	static void RemoveAllInstanceFromList(void);

	static SMPVoid SetConnectionCallback(FnConnectionCallback pFnConnectionCallback);

	static SMPVoid SMPHTTPStopCurrentTransfer (IN SMPInt profileId, IN SMPInt ConnectionID );

	static SMPVoid DestroyObjectCallback( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm );
	
	static DMSCDSList* TransferInstanceList;

	static ServerToHandleFileTransfer* thisInstance;

//	static SMPInt nHTTPProfileID;

	static SMPUint nDmsProfileId ; 

	static SMP_HTTP_INIT_T pCallback;
	
	static SMPConnInfo m_pConnInfo ;

	static HSMPMutex ListLock;
	
	static FnConnectionCallback pConnectionCallback;
};

#endif
