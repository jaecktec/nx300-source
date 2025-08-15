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
/* RecvFileThruPOST.h															*/
/*@author : Bharadwaj J	bharadwaj.j@samsung.com	*/
/************************************************************************/
/**
* 	   Author				ChangeDescription
*   
*  	Ashok				Merged with Lismore Changes on 16th March
*  
*  
*/

#ifndef RECV_FILE_THRU_POST
#define RECV_FILE_THRU_POST

#include "SMPHTTPUILib.h"
#include "DMSAppString.h"
#include "SMPDataTypeUI.h"
#include "ServerToHandleFileTransfer.h"


class RecvFileThruPOST : public ServerInterface
{
public:

	RecvFileThruPOST(SMPUint nDmsId , SMPInt ProfileID, SMPInt ConnectionID);

	virtual ~RecvFileThruPOST();

	SMPBool HandleHeader(IN SMPHeaderInfo pHeaderInfo);

	SMPBool HandlePayload(SMPInt profileId, IN SMPInt ConnectionID, IN eHTTPVersion HTTPVer, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN SMPChar *URI, IN BufferPtr *PayLoad, IN SMPBool bFinishedRecv);

	SMPBool SendResponse ( SMPInt RespType );

	SMPBool RestartTempContManagerTimer( SMPVoid );

private:

	SMPBool StorePacket(BufferPtr* packet, SMPInt nSize);

	SMPVoid RemoveFile(RecvFileThruPOST* pThiObj );
	SMPBool DownloadCompleteRegisterContent(SMPChar* pURI, DMSAppString* pContentPath);

	SMPBool FormFilePath(DMSAppString* URI);

	static SMPVoid POSTTransactionTimeout( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm );


private:

	DMSAppString* mpContentPath;

	SMPInt mnConnectionID;

	SMPInt mnProfileID;


//Stored from SMPHTTPRequestHeaderInfo
	SMPAppList* 		mpAdditionalHeaders;	

	//To check if the content Length is recieved.
	SMPInt64 mnRecvdLength;

	HSMPFile mfWriteFile;

	BufferPtr* mpbFilePath;

	SMPUint mnDmsProfileId ;

	DMSAppString*	mpURI;		

	DMSAppString*	mpDate;	

	DMSAppString*	mpConnection;

	DMSAppString*	mpHost;

	DMSAppString*	mpFrom;

	DMSAppString*	mpAccept;

	DMSAppString*	mpUserAgent;

	eHTTPVersion		mpHTTPVersion;

	SMPInt64			mpnContentLength;

	DMSAppString*	mpstrContentType;

	DMSAppString*	mpTransferEncoding ;

	DMSAppString*	mpTransactionTimerName;
	
	HSMPTimer		mfTransactionTimer;
};

#endif

