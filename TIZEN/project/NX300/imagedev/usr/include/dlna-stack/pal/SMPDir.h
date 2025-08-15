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
  * @file		SMPDir.h
  * @brief		This file defines the class encompasing all directory operations done by the stack.
  * @author		Bharadwaj J ( bharadwaj.j@samsung.com )
  * @version	$1.0$
  */

/**
  * 	Author 					ChangeDescription
  *     ========                =================
  *  
  *  
  *  
  */
  
//For SHP
#ifndef SMPDIR_H
#define SMPDIR_H

#include "SMPType.h"
#include "SMPString.h"
#include <dirent.h>

typedef DIR*		HSMPDir;

class SMPDirIOClass
{

private:

	static SMPDirIOClass* m_pSMPDirIO ;

	/**
	* SMPDirIOClass constructor
	*/
	SMPDirIOClass() ;

	/**
	* SMPDirIOClass destructor
	*/
	~SMPDirIOClass() ;


public : 


	/**
	* This function returns the instance of SMPDirIOClass
	*/
	static SMPDirIOClass* GetInstance( SMPVoid );

	/**
	* This function destroys the instance of SMPDirIOClass
	*/
	static SMPVoid DestroyInstance( SMPVoid );

	/**
	* This function checks the name refers to a directory
	*/
	SMPBool IsThisADirectory(INCONST SMPChar* dirname);

	/**
	* This function creates a directory
	*/
	SMPBool CreateADirectory(INCONST SMPChar* szDirName);

	/**
	* This functions open the directory specified by the param name
	*/
	HSMPDir OpenThisDirectory(INCONST SMPChar* szDirName);

	/**
	* This function close this directory specified by the handle
	*/
	SMPBool CloseThisDirectory(IN HSMPDir hDir);

	/**
	* This function remove the directory recursively
	*/
	SMPBool RemoveDirectoryRecursively(INCONST SMPChar* szDirName);

	/**
	* This function remove this directory
	*/
	SMPBool RemoveThisDirectory(INCONST SMPChar* szDirName);

	/**
	* This function checks the directory mentioned by the param is empty
	*/
	SMPBool IsThisDirectoryEmpty(INCONST SMPChar* dirname);

	/**
	* This function returns the disk free space info
	*/
	SMPBool ReadDiskFreeSpace(INCONST SMPChar* directoryName,
													SMPUint64* totalNumberOfBytes, 
													SMPUint64* totalNumberOfFreeBytes ,
													SMPUint64* numberOfAvailableFreeBytes 
													);
	
	SMPString* GetEnvironmentValue(INCONST SMPChar* envVarName);

};

#endif // SMPDIR_H

