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

/************************************************************************
* GETClientForFileTransfer.h
*@author : Bharadwaj J	bharadwaj.j@samsung.com
************************************************************************/
/**
* 	   Author				ChangeDescription
*   
*  	Ashok				Merged with Lismore Changes on 15th March
*  
*  
*/


#ifndef GET_CLIENT_FOR_FT
#define GET_CLIENT_FOR_FT

#include "SMPDataTypeUI.h"
#include "SMPHTTPUILib.h"
#include "DMSAppString.h"
#include "DMSAppHelper.h"

#include "ClientToHandleFileTransfer.h"
#include "SMPCDSWL.h" 
 
class GETClientForFileTransfer : public ClientInterface
{
public:
	
	GETClientForFileTransfer(SMPUint nDmsId , DMSAppString* SourceURI, DMSAppString* DestURI, SMPInt iProfileID, SMPInt iConnID);

	~GETClientForFileTransfer();

	SMPBool SendRequestPacket();

	SMPBool HandlePayLoad(BufferPtr* payLoad, SMPInt nSize, SMPBool bEndOfResponse);

	SMPBool RecvResponseHeader( IN SMPHTTPResponseHeaderInfo *pHeaderInfo, IN SMP_ERROR_CODE ErrorCode );

	SMPBool SendMoreRequest();

	SMPBool StopTransfer(SMPCDSWL_FILETRANSFER_STATUS eVal = SMPCDSWL_STOPPED ) ;

	SMPBool GetTransferProgress( SMPCDSWL_FILETRANSFER_STATUS* pTransferStatus, SMPUint64* pTransferredLength,
									SMPUint64* pTotalLength ) ;

	SMPInt GetConnectionID() ; 

	SMPBool RestartTempContManagerTimer() ;

private:

	SMPVoid RemoveFile(GETClientForFileTransfer* pThiObj );

	static SMPVoid  GETTransactionTimeout( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm );

	SMPHTTPRequestHeaderInfo* FormHeaderMA();

	SMPBool StoreContent(BufferPtr* pContent, SMPInt nSize);

	SMPBool DownloadCompleteRegisterContent(DMSAppString* pFullPath,SMPChar* pURI);

	SMPBool FormFilePath(DMSAppString* URI);

private:

	DMSAppString* mpSourceURI;
	DMSAppString* mpDestURI;
	DMSAppString* mpTimerName ;

	HSMPFile mfdWriteFile;
	DMSAppString* mpFilePath;

	SMPInt mnProfileID;
	SMPInt mnConnID;
	SMPUint mnDmsProfileId ; 

	SMPUint64 mnRecvdLength;
	SMPUint64 mnTotalLength ;
	SMPCDSWL_FILETRANSFER_STATUS mTransferStatus ;
	HSMPTimer mnTimerID;
	DMSAppString* mpTransactionTimerName;	
	HSMPTimer mfTransactionTimer;

};

#endif
