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
  * @file		SMPFile.h
  * @brief		This file has defines and prototypes of Abtract Data Types and others.
  * @author	Bharadwaj J ( bharadwaj.j@samsung.com )
  * @version	$1.0$
  */

#ifndef DMSAPPFILE_H
#define DMSAPPFILE_H

// edward 2012.08.06 code fix for porting from D3 to linux
#if defined(_VXWORKS)
	#include <FileManagement/ISFileIO.h>
#elif defined(_LINUX)

#endif	// _VXWORKS : _LINUX

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"

#if !defined(_USE_TFS4_FILE_SYSTEM_)  || !defined(_USE_FMEDIA_FILE_SYSTEM_)
	#include "SMPType.h"
	#include "SMPString.h"
#endif

#ifndef DMSAPP_INVALID_HANDLE

#if defined(_USE_TFS4_FILE_SYSTEM_) || defined(_USE_FMEDIA_FILE_SYSTEM_)
#define DMSAPP_INVALID_HANDLE		-1//NULL vijay changed for vxworks target
#else
#define DMSAPP_INVALID_HANDLE		NULL
#endif
#endif

// edward 2012.08.10 code fix for porting from linux to D3
//#if defined( _USE_TFS4_FILE_SYSTEM_)  || defined(_USE_FMEDIA_FILE_SYSTEM_)
typedef FILE* HSMPFile;
//#endif

typedef enum {
	/** Read only mode. If a file doesn't exist, it returns a error. */
	DMSAPP_FILEMODE_READ,
	
	/** Write only mode. If a file doesn't exist, it returns error. If a file exists, the file is deleted and then created. */
	DMSAPP_FILEMODE_WRITE,
	
	/** Append mode. It append the date at the end of the file.
		If a file doesn't exist, it create a file.
		SHP doesn't support APPEND_MODE.
	*/
	DMSAPP_FILEMODE_APPEND,
	
	/** Read-write mode. If the file doesn't exist, it returns a error.
	*/
	DMSAPP_FILEMODE_READ_PLUS,
	
	/** Read-write mode.  If the file doesn't exist, it create a file. 
	*/
	DMSAPP_FILEMODE_WRITE_PLUS,
	
	/** Read-append mode. If a file doesn't exist, it create a file.
	*/
	DMSAPP_FILEMODE_APPEND_PLUS,

	DMSAPP_READ_WRITE_BOTH

} DMSAppFileMode;


typedef enum {

	/** Offset from beginning of file */
	DMSAPP_SEEK_SET,
	
	/** Offset from current file pointer's position */
	DMSAPP_SEEK_CUR,
	
	/** Offset from end of file */
	DMSAPP_SEEK_END
	
} DMSAppSeekMode;


class DMSAppFileIOClass
{

private:

	static DMSAppFileIOClass* m_pDMSAppFileIO ;

	DMSAppFileIOClass() ;

	~DMSAppFileIOClass() ;


public : 

	static DMSAppFileIOClass* GetInstance();

	static SMPVoid DestroyInstance();

	SMPBool CreatDirectory(INCONST SMPChar* filename);
	
	HSMPFile OpenTheFile(INCONST SMPChar* filename, INCONST DMSAppFileMode mode);

	SMPBool CloseTheFile(IN HSMPFile fd);

	SMPBool WriteIntoFile(INCONST HSMPFile fd,  INCONST SMPChar* buf, INCONST SMPUint32 size);

	SMPBool WriteBufferPtrIntoFile(INCONST HSMPFile fd, INCONST BufferPtr* buf, INCONST SMPUint32 size);

	SMPBool ReadFromFile(INCONST HSMPFile fd , INOUT SMPChar* buf , INCONST SMPUint32 bufLen , INOUT SMPUint32 *readBytes);

	SMPBool ReadFromFileByChar(INCONST HSMPFile fd , INOUT BufferPtr* buf , INCONST SMPUint32 bufLen , INOUT SMPUint32 *readBytes);

	SMPBool RemoveThisFile(INCONST SMPChar* fileName);

	SMPBool SeekDataFromFile(INCONST HSMPFile fd, INCONST DMSAppSeekMode position , INCONST SMPInt32 offset);

	//for supporting 2GB file in nx20 modified by jaekyung. April 7th, 2012
	SMPBool SeekDataFromFileUlong(INCONST HSMPFile fd, INCONST DMSAppSeekMode position , INCONST SMPUint32 offset);

	SMPBool DoesFileExist(INCONST SMPChar* filename);

	SMPUint64 GetTheFileSize(INCONST SMPChar* filename);

	SMPUint64 GetTheFileSize(INCONST HSMPFile fd);

//	stSMPDateTime* GetFileModifiedTime(INCONST SMPChar* filename);

//	stSMPDateTime* GetFileModifiedTime(INCONST HSMPFile fd);
	
#if !defined(_USE_TFS4_FILE_SYSTEM_)  || !defined(_USE_FMEDIA_FILE_SYSTEM_)
public:
       SMPString* pFileName;

#endif
};
#endif

