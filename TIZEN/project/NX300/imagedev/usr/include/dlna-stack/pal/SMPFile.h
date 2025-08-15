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
* @file		SMPFile.h
* @brief		This file has defines and prototypes of SMPFileIOClass
* @author		Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/
 
/**
  * 	Author 					ChangeDescription
  *     ========                =================
  *  
  *  
  *  
  */

#ifndef SMPFILE_H
#define SMPFILE_H

#include "SMPType.h"
#include "SMPString.h"

#ifndef SMP_INVALID_HANDLE
#define SMP_INVALID_HANDLE 	INVALID_HOBJ
#endif


typedef enum 
{
	/** Read only mode. If a file doesn't exist, it returns a error. */
	SMP_FILEMODE_READ,
	
	/** Write only mode. If a file doesn't exist, it returns error. If a file exists, the file is deleted and then created. */
	SMP_FILEMODE_WRITE,
	
	/** Append mode. It append the date at the end of the file.
		If a file doesn't exist, it create a file.
		SHP doesn't support APPEND_MODE.
	*/
	SMP_FILEMODE_APPEND,
	
	/** Read-write mode. If the file doesn't exist, it returns a error.
	*/
	SMP_FILEMODE_READ_PLUS,
	
	/** Read-write mode.  If the file doesn't exist, it create a file. 
	*/
	SMP_FILEMODE_WRITE_PLUS,
	
	/** Read-append mode. If a file doesn't exist, it create a file.
	*/
	SMP_FILEMODE_APPEND_PLUS,

	SMP_READ_WRITE_BOTH

} SMPFileMode;


typedef enum 
{

	/** Offset from beginning of file */
	SMP_SEEK_SET = SEEK_SET,
	
	/** Offset from current file pointer's position */
	SMP_SEEK_CUR = SEEK_CUR,
	
	/** Offset from end of file */
	SMP_SEEK_END = SEEK_END
	
} SMPSeekMode;

#if 0

//defined in SMPType.h
typedef struct {

	/** year */
	SMPInt year;
	
	/** month */
	SMPInt month;
	
	/** day */
	SMPInt day;
	
	/** hour */
	SMPInt hour;
	
	/** minute */
	SMPInt minute;
	
	/** second */
	SMPInt second;
	
	/** weekday */
	SMPInt weekday;
	
}stSMPDateTime;

#endif

class SMPFileIOClass
{

private:

	static SMPFileIOClass* m_pSMPFileIO ;

	/**
	* SMPFileIOClass constructor
	*/
	SMPFileIOClass() ;

	/**
	* SMPFileIOClass destructor
	*/
	~SMPFileIOClass() ;


public : 

	/**
	* This function returns instance of SMPFileIOClass
	*/
	static SMPFileIOClass* GetInstance( SMPVoid );

	/**
	* This function destroy this instance
	*/
	static SMPVoid DestroyInstance( SMPVoid );
	
	/**
	* This function opens the file provided the filename and file open mode
	*/
	HSMPFile OpenTheFile(INCONST SMPChar* filename, INCONST SMPFileMode mode);

	/**
	* This function closes the file specified by the handle
	*/
	SMPBool CloseTheFile(IN HSMPFile fd);

	/**
	* This function writes buffer of size in the file specified by handle
	*/
	SMPBool WriteIntoFile(INCONST HSMPFile fd,  INCONST SMPChar* buf, INCONST SMPUint32 size);

	/**
	* This function writes the buffer pointer of size in to file specified by handle
	*/
	SMPBool WriteBufferPtrIntoFile(INCONST HSMPFile fd, INCONST BufferPtr* buf, INCONST SMPUint32 size);

	/**
	* This function reads the file specified by handle into the buffer of length bufLen
	*/
	SMPBool ReadFromFile(INCONST HSMPFile fd , INOUT SMPChar* buf , INCONST SMPUint32 bufLen , INOUT SMPUint32 *readBytes);
	/**
	* This function reads the file specified by the handle in to the char buffer of bufLen
	*/
	SMPBool ReadFromFileByChar(INCONST HSMPFile fd , INOUT BufferPtr* buf , INCONST SMPUint32 bufLen , INOUT SMPUint32 *readBytes);

	/**
	* This function remove this file specified by the fileName
	*/
	SMPBool RemoveThisFile(INCONST SMPChar* fileName);

	/**
	* This function read the file from the position mentioned by the param till the offset
	*/
	SMPBool SeekDataFromFile(INCONST HSMPFile fd, INCONST SMPSeekMode position , INCONST SMPUint32 offset);

	/**
	* This function checks the file sepcified by the filename exists
	*/
	SMPBool DoesFileExist(INCONST SMPChar* filename);

	/**
	* This function returns the File size of the file specified by the param filename
	*/
	SMPUint64 GetTheFileSize(INCONST SMPChar* filename);

	/**
	* This function returns the file size of the file specified by the param file handle
	*/
	SMPUint64 GetTheFileSize(INCONST HSMPFile fd);

	/**
	* This function returns the file modified time of the file specified by the filename
	*/
	stSMPDateTime* GetFileModifiedTime(INCONST SMPChar* filename);

	/**
	* This function returns the file modified time of the file specified by the file handle
	*/
	stSMPDateTime* GetFileModifiedTime(INCONST HSMPFile fd);
	
	/**
	* This function returns the last file error occured
	*/
	SMPInt GetLastFileError( SMPVoid );//_MD
	
};

#endif // SMPFILE_H

