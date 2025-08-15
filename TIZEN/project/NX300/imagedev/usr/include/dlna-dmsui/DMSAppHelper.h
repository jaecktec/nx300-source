/*
 * Samsung UPnP Framework ver 1.1
 * Copyright (c) 2008 TNR&D, Multimedia Lab, Samsung Electronics, Inc.
 * All right reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Electronics, Inc. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung Electronics.
 */

/**
 * This file manages the error code of the CORE.
 * @name		DMSAppHelper.h
 * @author		Praveen
 * @version	$1.0$
 */

#ifndef DMSAppHELPER_H
#define DMSAppHELPER_H

#include "DMSAppString.h"
#include "DMSAppMemory.h"
#include "DMSAppFile.h"
#include "DMSAppConversions.h"
#include "DMSAppXmlTypes.h"
#include "SMPDMSUI.h"
#include "SMPUtilNetwork.h"

#define HTTP_MIME_TYPE_MP3    _T("audio/mpeg")
#define HTTP_MIME_TYPE_AAC    _T("audio/mp4")
#define HTTP_MIME_TYPE_MPG4   _T("video/mp4")
#define HTTP_MIME_TYPE_ADTS   _T("audio/vnd.dlna.adts")
#define HTTP_MIME_TYPE_JPG    _T("image/jpeg")
#define HTTP_MIME_TYPE_AVI		_T("video/x-divx")		// Anyview
#define HTTP_MIME_TYPE_GIF    _T("image/gif")
#define HTTP_MIME_TYPE_PNG    _T("image/png")
#define HTTP_MIME_TYPE_BMP    _T("image/bmp")
#define HTTP_MIME_TYPE_WAV_2  _T("audio/wav")
#define HTTP_MIME_TYPE_OGG    _T("application/ogg")
#define HTTP_MIME_TYPE_WMV    _T("video/x-ms-wmv")
#define HTTP_MIME_TYPE_MPG    _T("video/mpeg")
#define HTTP_MIME_TYPE_OCTET  _T("application/octet-stream")


//typedef SOCKET  HSMPSocket ;

#define DMSAPP_INVALID_INDEX 0
#define DMSAPP_INVALID_SOCKET		(SOCKET)-1

#if  defined(_USE_TFS4_FILE_SYSTEM_) || defined(_USE_FMEDIA_FILE_SYSTEM_)
#define DMSAPP_INVALID_FILE_HANDLE -1		//NULL vijay: changed for Vxwork target
#else
#define DMSAPP_INVALID_FILE_HANDLE NULL
#endif
#define DMSAPP_HTTP_OK	200
#define DMSAPP_HTTP_INTERNAL_ERROR	500

/**
* @brief This class has action's arguments name and value.
*/
class AppArgumentList
{
public :
	AppArgumentList()
	{
		pszName = NULL;
		pszValue = NULL;
	}
	~AppArgumentList()
	{
		delete (pszName);
		delete (pszValue);
	};
public :
	DMSAppString *pszName;
	DMSAppString *pszValue;
};

/************************************************************************/
/* Wrapper functions of DMS                                             */
/************************************************************************/

SMPVoid DMSAppSetDMSConnectionID( SMPUint gnConnectionID ) ;

SMPUint DMSAppGetDMSConnectionID();

DMSAppString* DMSAppDMSGetClientInterfaceIPAddressMA( SMPChar* pClientIPAddr ) ;

DMSAppString* DMSAppGetStateVariableValue(INCONST SMPChar*	pServiceType, INCONST SMPChar*	pStateVariableName);

/************************************************************************/
/* Wrapper functions of System APIs                                     */
/************************************************************************/

SMPVoid DMSAppHelperInitialize();
SMPVoid DMSAppHelperTerminate();
SMPBool DMSAppHelperStopDMSAppTimerThread();

// edward 2012.08.16 debug print unitization
//SMPInt DMSAppPrintf(INCONST char* string, ...);
//SMPInt DMSAppPrintfA(INCONST char* string, ...);

// --memory-------------------------------
SMPAny* DMSAppMemAllocMA (IN SMPUint32 size);
SMPVoid  DMSAppMemFree (IN SMPAny *memblock);
SMPAny *  DMSAppMemCallocMA (IN SMPUint32 count, IN SMPUint32 size);
SMPAny *  DMSAppMemReallocMA (IN SMPAny *memblock, IN SMPUint32 size);
SMPAny *  DMSAppMemSet (INOUT SMPAny *dest, INCONST SMPInt value, INCONST SMPUint32 size);
SMPAny *  DMSAppMemCpy (INOUT SMPAny *dest, INCONST SMPAny *src, INCONST SMPUint32 size);
SMPAny *  DMSAppMemmove (INOUT SMPAny *dest, INCONST SMPAny *src, INCONST SMPUint length);


HSMPMutex  DMSAppCreateMutex (INCONST DMSAppString *szMutexName) ;
SMPBool  DMSAppDeleteMutex (INCONST HSMPMutex hMutex) ;
SMPBool  DMSAppAcquireMutex (INCONST HSMPMutex hMutex) ;
SMPBool  DMSAppReleaseMutex (INCONST HSMPMutex hMutex) ;
/*********************************** File_IO *************************************/
SMPBool DMSAppCreatDirecotry(INCONST SMPChar* filename) ;

HSMPFile DMSAppOpenFile(INCONST SMPChar* filename, INCONST DMSAppFileMode mode);

SMPBool DMSAppCloseFile(IN HSMPFile fd);

SMPBool DMSAppWriteFile(INCONST HSMPFile fd,  INCONST SMPChar* buf, INCONST SMPUint32 size);

SMPBool DMSAppBufferPtrWriteFile(INCONST HSMPFile fd,  INCONST BufferPtr* buf, INCONST SMPUint32 size);

SMPBool DMSAppReadFile(INCONST HSMPFile fd , INOUT SMPChar* buf , INCONST SMPUint32 bufLen , INOUT SMPUint32 *readBytes);

SMPBool DMSAppReadFileByChar(INCONST HSMPFile fd , INOUT BufferPtr* buf , INCONST SMPUint32 bufLen , INOUT SMPUint32 *readBytes);

SMPBool DMSAppRemoveFile(INCONST SMPChar* fileName);

SMPBool DMSAppSeekFile(INCONST HSMPFile fd, INCONST DMSAppSeekMode position , INCONST SMPInt32 offset);

//for supporting 2GB file in nx20 modified by jaekyung. April 7th, 2012
SMPBool DMSAppSeekFileUlong(INCONST HSMPFile fd, INCONST DMSAppSeekMode position , INCONST SMPUint32 offset);

SMPBool DMSAppIsFileExist(INCONST SMPChar* filename);

SMPUint64 DMSAppGetFileSize(INCONST SMPChar* filename);

SMPUint64 DMSAppGetFileSize(INCONST HSMPFile fd);

SMPBool DMSAppSendTransferIDEvent( DMSAppString* pszTransferIDCSVList  ) ;


//stSMPDateTime* DMSAppGetFileModifiedTimeMA(INCONST SMPChar* filename);

//stSMPDateTime* DMSAppGetFileModifiedTimeMA(INCONST HSMPFile fd);

/*********************************** Timer *************************************/

typedef void(*  DMSAppTimerCallback )(HSMPTimer hTimer, SMPUint32 param, SMPBool bPowerOffAlarm);

/* TODO : Implement */
HSMPTimer DMSAppCreateTimer(DMSAppString *szTmName);
SMPBool DMSAppStartTimer(INCONST HSMPTimer hTimer, INCONST SMPUint32 timeout, IN DMSAppTimerCallback timerCallback, IN SMPAny* param);
SMPBool DMSAppDeleteTimer(IN HSMPTimer hTimer);


SMPInt DMSAppConvertHexToInteger(IN SMPChar strHex) ;
SMPInt DMSAppConvertHexToInteger(IN SMPChar strHex) ;

DMSAppString* DMSAppGetDBPathMA( SMPVoid );
DMSAppString* DMSAppGetThumbsFilePathMA( SMPVoid  );
SMPInt DMSAppGetHTTPStreamingPort( SMPVoid );
DMSAppString*  DMSAppGetDMSSharedFilePath( SMPVoid ) ;

/* Setting the DMS config file values */
SMPVoid DMSAppSetDBPathMA( SMPChar* pDBPath);
SMPVoid DMSAppSetThumbsFilePathMA( SMPChar*  pThumbNailPath  );
SMPVoid DMSAppSetHTTPStreamingPort( SMPInt port);
SMPVoid  DMSAppSetDMSSharedFilePath( SMPChar* pMediaShareFolder );


DMSAppXmlParser* DMSAppXmlParserGetDomMA(DMSAppString* pXmlData);
/** Frees the resources allocated to a given node. */
SMPVoid DMSAppXmlParserFreeNode(DMSAppNodeXml* pNode);
/** Gets the root node of the xml data. */
DMSAppNodeXml* DMSAppXmlParserGetFirstNode(DMSAppXmlParser* xmlParser);
/** Gets the next node of the current xml data. */
DMSAppNodeXml* DMSAppXmlParserGetNextNode(DMSAppXmlParser* xmlParser);

/** Gets the child node of the current xml data. */
DMSAppNodeXml* DMSAppXmlParserGetChildNode(DMSAppXmlParser* xmlParser);

/** One step back to the parent node from the current node. */
SMPVoid DMSAppXmlParserStepBackToParentNode(DMSAppXmlParser* xmlParser);
/** Frees the internally allocated resources. */
SMPVoid DMSAppXmlParserDestroy(DMSAppXmlParser* xmlParser);

DMSAppString* DMSAppXmlGetAttribute(DMSAppNodeXml* CurrNode, DMSAppString* AttrName) ;//Changed from SMPXmlParser* xp to DMSAppNodeXml* xp
//SMPInt SMPXmlGetCurrentNodeChildCount ( DMSAppXmlParser* xmlParser );
//SMPInt SMPXmlGetCurNodeFirstChildType ( DMSAppXmlParser* xmlParser );

//for video thumbnail
SMPBool DMSAppReadBufferByChar(INOUT SMPAny *dest, INCONST SMPAny *src, INCONST SMPUint32 startOffset, INCONST SMPUint32 size, INCONST SMPUint32 destsize, INOUT SMPUint32 *readBytes);
#endif /* DMSAppHELPER_H */


