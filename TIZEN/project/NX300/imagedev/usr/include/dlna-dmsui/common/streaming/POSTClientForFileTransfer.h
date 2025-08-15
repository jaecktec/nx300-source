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
/* POSTClientForFileTransfer.h															*/
/*@author : Bharadwaj J	bharadwaj.j@samsung.com	*/
/************************************************************************/

/**
* 	   Author				ChangeDescription
*   
*  	Ashok				Merged with Lismore Changes on 15th March
*  
*  
*/


#ifndef POST_CLIENT_FOR_FT
#define POST_CLIENT_FOR_FT


#include "ClientToHandleFileTransfer.h"
#include "SMPHTTPUILib.h"
#include "DMSAppHelper.h"
#include "SMPDataTypeUI.h"
#include "SMPCDSWL.h"



class POSTClientForFileTransfer : public ClientInterface
{
public:
	
	POSTClientForFileTransfer(DMSAppString* SourceURI, DMSAppString* DestURI, SMPInt iProfileID, SMPInt iConnID);

	~POSTClientForFileTransfer();
	
private:

	SMPBool SendRequestPacket();

	SMPBool HandlePayLoad(BufferPtr* payLoad, SMPInt nSize, SMPBool bEndOfResponse);

	SMPBool RecvResponseHeader( IN SMPHTTPResponseHeaderInfo *pHeaderInfo, IN SMP_ERROR_CODE ErrorCode );

	SMPBool SendMoreRequest();

	SMPBool StopTransfer(SMPCDSWL_FILETRANSFER_STATUS eVal = SMPCDSWL_STOPPED ) ;
	
	SMPBool GetTransferProgress( SMPCDSWL_FILETRANSFER_STATUS* pTransferStatus, SMPUint64* pTransferredLength,
									SMPUint64* pTotalLength ) ;

	SMPInt GetConnectionID() ; 
	
private:

	SMPHeaderInfo BuildAdditionalHeaders( SMPVoid );
		
	SMPHTTPRequestHeaderInfo* FormHeaderMA();

	SMPBool FormPacket (BufferPtr* payload, SMPUint32* size, SMPBool* bEndOfPacket);

	SMPBool FormFilePath();

private:

	DMSAppString* mpSourceURI;

	DMSAppString* mpDestURI;

	DMSAppString* mpTimerName ;

	SMPInt mnProfileID;

	SMPInt mnConnID;

	SMPUint64 mnSentSize;

	SMPUint64 mnTotalSize;

	DMSAppString* mpFilePath;

	DMSAppString* mpMimeType;

	DMSAppString* mpPN;

	HSMPFile mfReadFile;

	HSMPTimer mfTimerID;

	SMPCDSWL_FILETRANSFER_STATUS mTransferStatus ;

	BufferPtr* mpStreamBuffer;

};

#endif

