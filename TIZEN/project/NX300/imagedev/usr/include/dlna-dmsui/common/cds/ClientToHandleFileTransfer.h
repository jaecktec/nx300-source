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
/* ClientToHandleFileTransfer.h															*/
/*@author : Bharadwaj J	bharadwaj.j@samsung.com	*/
/************************************************************************/
/**
* 	   Author				ChangeDescription
*   
*  	Ashok				Merged with Lismore Changes on 15th March
*  
*  
*/

#ifndef CLIENT_TO_HANDLE_FILE_TRANSFER
#define CLIENT_TO_HANDLE_FILE_TRANSFER

#include "SMPHTTPUILib.h"
#include "SMPCDSWL.h"
#include "DMSCDSList.h"

class ClientInterface
{
public:
	virtual ~ClientInterface() {} ;
	
	virtual SMPBool SendRequestPacket() = 0;

	virtual SMPBool HandlePayLoad(BufferPtr* payLoad, SMPInt nSize, SMPBool bEndOfResponse) = 0;

	virtual SMPBool RecvResponseHeader( IN SMPHTTPResponseHeaderInfo *pHeaderInfo, IN SMP_ERROR_CODE ErrorCode ) = 0;

	virtual SMPBool SendMoreRequest() = 0;

	virtual SMPBool StopTransfer( SMPCDSWL_FILETRANSFER_STATUS eVal = SMPCDSWL_STOPPED ) = 0 ;

	virtual SMPBool GetTransferProgress( SMPCDSWL_FILETRANSFER_STATUS* pTransferStatus, SMPUint64* pTransferredLength,
									SMPUint64* pTotalLength) =0 ;
	virtual SMPInt GetConnectionID() = 0 ;
};


typedef struct stClientMappingInfo
{
	eHTTPMessageType MsgType;
	SMPInt ProfileID;
	SMPInt ConnID;
	SMPUint TransferID; 
	ClientInterface* pInstance;

}ClientMappingInfo;


class ClientToHandleFileTransfer
{

	ClientToHandleFileTransfer();

	~ClientToHandleFileTransfer();
	
public:

	static ClientToHandleFileTransfer* GetInstance();


	static SMPVoid DestroyInstance();
	

//	static SMPVoid SMPHTTPRequestReceiveNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN eHTTPVersion HTTPVer, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN SMPChar *URI, IN BufferPtr *PayLoad, IN SMPBool bFinishedRecv, IN SMP_ERROR_CODE ErrorCode) ;

//	static SMPVoid  SMPHTTPSendResponseNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar *URI, IN SMP_ERROR_CODE ErrorCode) ;


	static SMPVoid SMPHTTPSendRequestCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar *URI, IN SMP_ERROR_CODE ErrorCode) ;


	static SMPVoid  SMPHTTPResponseReceiveCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN BufferPtr* PayLoad, IN SMPBool bEndOfResp, IN SMP_ERROR_CODE ErrorCode) ;


	static SMPVoid  SMPHTTPExceptionNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN eExceptionType ExceptionType) ;


//	static SMPVoid  SMPHTTPRequestHeaderInfoNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode) ;


	static SMPVoid  SMPHTTPResponseHeaderInfoNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode) ;


	static SMPVoid  SMPHTTPConnectNotificationCallback(IN SMPInt profileId, IN SMPInt ProfileConnectionID, IN SMPInt NewConnectionID, IN SMP_ERROR_CODE ErrorCode);


	//This maybe called from an outside class.
	SMPBool StartHTTPClient( IN SMPUint nDmsProfileId, IN eHTTPMessageType MsgType,IN DMSAppString* pSourceURI,IN DMSAppString* pDestURI, IN SMPUint iTransferID);

	//static SMPBool StopHTTPClient(IN SMPInt profileId, IN SMPInt ConnectionID);
	
	//static SMPBool AddClientInstanceToList(IN SMPInt profileId, IN SMPInt ProfileConnectionID, IN ClientInterface* pInstance, IN eHTTPMessageType MsgType);
	static SMPBool AddInstanceToList(IN SMPInt profileId, IN SMPInt ProfileConnectionID, ClientInterface* pInstance, IN eHTTPMessageType MsgType);

	static ClientInterface* FindInstanceInMappingList(IN SMPInt ProfileConnID);

	SMPBool RemoveInstanceFromList(IN SMPInt ProfileConnectionID);

	ClientInterface* FindInstanceInMappingListByTransferID(IN SMPUint TransferID ) ;

	DMSAppString* GetTransferIDCSVList() ;

	SMPBool StopFileTransfer( DMSAppString* pTransferID ) ;

	SMPBool GetTransferProgress( DMSAppString* pTransferID, SMPCDSWL_FILETRANSFER_STATUS* pTransferStatus, SMPUint64* pTransferredLength,
									SMPUint64* pTotalLength ) ;

	static SMPVoid AutoDestroyCallback( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm ) ;
	
	static DMSCDSList* ClientsInstanceList;

	static ClientToHandleFileTransfer* thisInstance;

	static SMP_HTTP_INIT_T  pCallback;

};

#endif
