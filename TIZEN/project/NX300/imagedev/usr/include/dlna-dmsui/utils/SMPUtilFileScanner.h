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

/**
* @file		SMPUtilFileScanner.h
* @brief	
* @author	Ashok Babu Channa ( ashok.channa@samsung.com)
* @version	$1.0$
*/

#ifndef _SMPUTILSFILESCANNER_H_ 
#define _SMPUTILSFILESCANNER_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "FileMetaData.h"

/**
* This function can be used parse the media files in the given folder and update the database.
*nProfileId can be 0 if DMS is not started. This function removes the previous shared folder media files 
* entries in the database and update with the current shared folder. This is synscrouns call . If DMS profile id
is given , SMPStack will send the notfication about the database update.
*
* @param	nProfileId
*					[IN] ProfileId of the DMS if it is started.
* @param	pSharedFolderPath
*					[IN] DMS shared folder path.
*
* @return	DERR_NO_ERROR 					On succees.
*			DERR_OUT_OF_MEMORY 				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.*			
*
* @remark This function is a syncronus function.
*
* @ingroup SMPFileScannerUtilis
*
*/
SMP_ERROR_CODE SMPUtilStartFileScanner (IN SMPUint nProfileId ,IN SMPChar* pSharedFolderPath);


/**
* This function can be used parse the new media file and update the database.
*nProfileId can be 0 if DMS is not started. If DMS is restarted , this fille entry will be deleted from database.
*
* 
* @param	nProfileId
*					[IN] ProfileId of the DMS if it is started.
* @param	pFileFullPath
*					[IN] Full path of the new file.
*
* @return	DERR_NO_ERROR 					On succees.
*			DERR_OUT_OF_MEMORY 				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.			
*
* @remark This function is a syncronus function.
*
* @ingroup SMPFileScannerUtilis
*
*/

SMP_ERROR_CODE SMPUtilAddFileToDb (IN SMPUint nProfileId ,IN SMPChar* pFileFullPath);

/**
* This function can be used parse the new media file and update the database.
*nProfileId can be 0 if DMS is not started. If DMS is restarted , this fille entry will be deleted from database.
*
* @param	nProfileId
*					[IN] ProfileId of the DMS if it is started.
* @param	pFileFullPath
*					[IN] Full path of the new file.
* @param	pContentId
*					[IN] ContenetId of the file to update in the database.
*
* @return	DERR_NO_ERROR 					On succees.
*			DERR_OUT_OF_MEMORY 				Memory is not available for allocating memory.
*			Please refer SMP_ERROR_CODE for other error codes.			
*
* @remark This function is a syncronus function.
*
* @ingroup SMPFileScannerUtilis
*
*/

SMP_ERROR_CODE SMPUtilUpdateFileInfoInDb(IN SMPUint nDmsProfileId,IN const SMPChar* pFileFullPath ,IN const SMPChar* pContentId);

SMPVoid SMPUtilUpdateTempFileInfo(IN SMPUint nDmsProfileId , IN const SMPInt nClass, SMPChar* ParentID);

FileInfo* SMPUtilGetFileMetaData(SMPChar* pFilePath);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
    //for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
    SMPBool parseMediaFilesDcf( const SMPChar* pContentPath, const SMPChar* pDBPath, SMPInt* FSChanged );
#endif

#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif /* _SMPUTILSFILESCANNER_H_ */

