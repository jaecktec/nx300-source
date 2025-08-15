/*
* Samsung UPnP Framework ver 1.1 developed by TNR&D, Multimedia Lab
* =========================================================
* Copyright
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information").  You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung.
*/

/**
* @file	TemporaryContensManager.h
* @brief	
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/

#ifndef TEMP_CONTENTS_MANAGER_H
#define TEMP_CONTENTS_MANAGER_H


#include "DMSAppString.h"
#include "SMPDataTypeUI.h"
#include "DMSCDSList.h"
#include "ContentsEnumeratorArgument.h"
#include "DMSAppMutex.h"

#define AUTO_DESTROY_TIME_OUT 35000

typedef struct stTemporaryContentInfo
{
	DMSAppString* pContainerID;
	DMSAppString* pContentID;
	DMSAppString* pContentURL;
	ContentsEnumeratorArgument* pCEA; 
	SMPUint nTransferID;
	SMPBool bNeedRestartTimer;
	HSMPTimer contentTimerID;
	SMPInt ContentType;
//	HSMPFile	pWriteFile; //Praveen Added to close the file opened - for not active connection.
} TEMPORARY_CONTENT_INFO;

class TemporaryContentsManager
{

public:

	static TemporaryContentsManager* GetInstance ( ) ;

	static SMPVoid DestroyInstance ( ) ;

	SMPBool RemoveContent (DMSAppString* pContentID);

	DMSCDSList* GetContentList (DMSAppString* pContainerID);

	SMPBool AddContent (DMSAppString* pContainerID,ContentsEnumeratorArgument* pCEA);

	SMPUint GetTotalMatches(DMSAppString* pContainerID);

	TEMPORARY_CONTENT_INFO* GetContentInformation (DMSAppString* pContentPath);

	TEMPORARY_CONTENT_INFO* GetContentInformation (SMPUint nTransferID);

	SMPBool CheckContent (DMSAppString* pContentURL);

	SMPVoid SetTransferID(DMSAppString* pContentURL,SMPUint nTransferID);

	static SMPVoid AutoDestroyCallback( HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm );

	SMPVoid ReleaseMutex();

	SMPVoid AcquireMutex();
	
private:

	TemporaryContentsManager ( ) ;

	~TemporaryContentsManager ( ) ;

	static DMSCDSList* mpTemporaryContentsList;

	static TemporaryContentsManager* pzTemporaryContentManagerInst;

	HSMPMutex TempContMutex;

};


#endif

