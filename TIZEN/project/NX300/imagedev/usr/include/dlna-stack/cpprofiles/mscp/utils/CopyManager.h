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
* DownloadManager.h
* @author : Ashok Channa	ashok.channa@samsung.com
/************************************************************************/



#ifndef DOWNLOADMANAGER_H
#define DOWNLOADMANAGER_H

#include "SMPAppList.h"
#include "FileTransferObjectInfo.h"
#include "SMPMSCPHelper.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



class SMPString;


/*
	Download Manager- Manges download request from the UI
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class CopyManager  : private SMPUncopyable
class CopyManager
{
public :

	/*
	* As a singleton pattern, use this method to get the object of this class.
	@return the unique object of this class.
	*/
	static CopyManager* GetInstance();

	/*
	To destroy the unique object of this class
	*/
	static SMPVoid DestroyInstance();

public :
#if 0	
	SMPBool StartDownload(IN SMPUint nConnectionID, 
		SMPChar* pDestDMSUDN,
		SMPChar* pDestContainerID,
		SMPRequest pSrcObjectInfo, 
		SMPUint nActionId);

	SMPBool StartUpload(IN SMPUint nConnectionID, 
		SMPChar* pDestDMSUDN,
		SMPChar* pDestContainerID,
		SMPRequest pSrcObjectInfo, 
		SMPUint nActionId);
#endif	

	SMPBool StopTransfer(IN SMPUint nConnectionID, 
		SMPChar* pDMSUDN,
		SMPChar* pObjectURI,
		SMPUint* nStopedCmdID);

	SMPBool StartCopyToLocalDMS(IN SMPUint nConnectionID, 
		SMPChar* pDestDMSUDN,
		SMPChar* pDestContainerID,
		SMPRequest pSrcObjectInfo, 
		SMPUint nActionId);

	SMPBool StartCopyToRemoteDMS(IN SMPUint nConnectionID, 
		SMPChar* pSourceDMSUDN,		
		SMPChar* pDestDMSUDN,
		SMPChar* pDestContainerID,
		SMPRequest pSrcObjectInfo, 
		SMPUint nActionId);	

	SMPBool HandleCreateObjectResponse(SMPChar* pImportURI, 
		SMPUint uActionId);

	SMPBool HandleImportResource(SMPChar* pTransferID, 
		SMPUint uActionId);

	SMPBool HandleExportResource(SMPChar* pTransferID, 
		SMPUint uActionId);	

	FileTransferObjectInfo* GetFileTransferObject(SMPUint uActionId);

	/**
	@ return : "StartCopyToLocalDMS", "StartCopyToRemoteDMS"
	*/
	SMPString* GetTransferTypeMA(SMPUint uActionID);

	static SMPInt FileTransferObjectFree( SMPAny* pUserData );

	SMPVoid RemoveTransferInformation(FileTransferObjectInfo *pFileTransferObject);

private:
	
	SMPVoid __SendImportUriRequest(IN SMPUint nConnectionID,
		SMPChar* pDMSUDN, 
		SMPChar* pImportURI, 
		SMPChar* pSourceURI, 
		SMPUint nActionId);

	SMPVoid __SendExportUriRequest(IN SMPUint nConnectionID,
		SMPChar* pDMSUDN, 
		SMPChar* pExportURI, 
		SMPChar* pSourceURI, 
		SMPUint nActionId);	
	
	SMPBool __SendCreatObjectRequest(IN SMPUint nConnectionID,
		eFileTransferRequestType eFTRT,
		SMPChar* pSourceDMSUDN,	
		SMPChar* pDMSUDN, 
		SMPChar* pContainerID, 
		SMPRequest pObjectInfo,
		SMPUint nActionId);

	SMPString* __GetClassForObject(SMPChar* pType);	

	/*
	a constructor of DownloadManager
	@param [in]  mSManager - a service manager
	*/
	CopyManager();

	/*
	a destructor of FileTransferService
	*/
	~CopyManager();

	static CopyManager* _singleObjCopyMgrinstance;

private :

	SMPList* mpCopyReqList;
	
};

#endif

