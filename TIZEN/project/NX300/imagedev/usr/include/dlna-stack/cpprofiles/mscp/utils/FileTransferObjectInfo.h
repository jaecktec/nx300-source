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
* @file		FileTransferObjectInfo.h
* @brief		This file contains the declarations for the class FileTransferObjectInfo
* @author	Ashok Channa ( ashok.channa@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef FILETRANSFEROBJECTINFO_H
#define FILETRANSFEROBJECTINFO_H

#include "SMPString.h"
#include "SMPList.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


typedef enum
{
	STATE_CREATE_OBJECT,
	STATE_IMPORT_RES,
	STATE_EXPORT_RES,	
	STATE_FINISH,
	STATE_INVALID
}eFileTransferState;

typedef enum
{
	TYPE_DOWNLOAD,
	TYPE_UPLOAD,
	TYPE_STOP,
	TYPE_INVALID
}eFileTransferRequestType;

// edward 2012.08.13 code fix for porting from D3 to linux
//class FileTransferObjectInfo : private SMPUncopyable   
class FileTransferObjectInfo
{
public :

    FileTransferObjectInfo();

    ~FileTransferObjectInfo();

	/* Destination DMS udn */
	SMPString *GetDmsUdn();
	/*
	@return if NULL - no information
	*/
	SMPVoid SetDmsUdn(SMPChar* pszDeviceUdn);

	/* Container Id where to Copy */
	SMPString* GetContainerId();
	SMPVoid SetContainerId(SMPString* pContainer );

	/* Created Object  Id where to Copy */
	SMPString* GetObjectId();
	SMPVoid SetObjectId(SMPString* pObjectId);

		/*  Object title */
	SMPString *GetTitle();
	SMPVoid SetTitle(SMPString *Title );

	/* Brief object mime - "audio", "video", "image" */
	SMPUint GetMimeType();
	SMPVoid SetMimeType(SMPUint nMime );

	/* Object Import Uri generated */
	SMPString *GetImportUri();
	/*
	@return if NULL - no information
	*/
	SMPVoid SetImportUri(SMPString *pImportUri );

	/* Transfer id for the import resource request */
	/*
	@return if NULL - no information
	*/
	SMPString *GetTransferId();
	SMPVoid SetTransferId(SMPString *pTransferId );

	/* Source Uri for the created object */
	SMPString *GetSourceUri();
	/*
	@return if NULL - no information
	*/
	SMPVoid SetSourceUri(SMPString *pSourceUri );

	eFileTransferState GetCurrentState();
	SMPVoid SetCurrentState(eFileTransferState nCurrState );

	SMPVoid SetActionId(SMPUint nActionId );
	SMPUint GetActionId();
	SMPVoid SetRequestType(eFileTransferRequestType nType);
	SMPInt GetRequestType();

	SMPString *GetClassInfo();
	SMPVoid SetClassInfo(SMPString *pClass );

	SMPString *GetProtoinfo();
	SMPVoid SetProtoInfo(SMPString *pProtoInfo );

	/* connection ID to send action request */
	SMPUint GetConnectionId();
	SMPVoid SetConnectionId(SMPUint nConnectionId);

private :

	SMPString* pszDeviceUdn ;	/*Destination DMS Device Udn */

	SMPString* pszContainerId;	/*Destination Container Idd*/

	SMPString* pszImportUri;		/*Import Uri Generated for the creat object */

	SMPString* pszSourceUri; 		/*Source Uri for the created object */

	SMPString* pszObjectId;		/*Createed object Id */

	SMPString* pszTransferId;		/*Transfer Id of the Import Resource request */

	SMPUint nMimeType;		/*Mime type of the object to be created */

	SMPString* pszTitle;			/*Title of the create oject*/

	SMPString* pszClass ;

	SMPString* pszProtoInfo;

	eFileTransferState nState;

	eFileTransferRequestType nReqType ;

	SMPUint _uActionId;

	SMPUint mnConnectionId;
};

#endif


