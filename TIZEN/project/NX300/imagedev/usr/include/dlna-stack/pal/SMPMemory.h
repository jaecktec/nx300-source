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
  * @file		SMPMemory.h
  * @brief		This file defines interface functionality for SMPMemory.
  * @author	Hochul Shin ( darkblue@samsung.com )
  * @version	$1.0$
  */

/**
  * 	Author 					ChangeDescription
  *     ========                =================
  *  
  *  
  *  
  */

#ifndef SMPMEMORY_H
#define SMPMEMORY_H


#include "SMPType.h"


class SMPMem
{

public:
	/**
	* This function allocates memory
	*/
	void* SMPMemAllocMA(SMPUint32 size);

    /**
	* This function frees the memory
	*/
    void SMPMemFree(void *ptr);

	/**
	* This function allocates memory using calloc
	*/
	void* SMPMemCallocMA(SMPUint32 count , SMPUint32 size);

	/**
	* This function reallocates the memory
	*/
	void* SMPMemReallocMA(void *p , SMPUint32 size);

	/**
	* This function mem set the memory pointer of size mentioned
	*/
	void* SMPMemSet(void *p, SMPInt value, SMPUint32 size);

	/**
	* This function copy the memory
	*/
	void* SMPMemCpy(void *p1, const void *p2, SMPUint32 size);

	/**
	* This function move the memory
	*/
	void* SMPMemmove(void* pDest, const void* pSrc, SMPSize length);

	/**
	* This function get the instance of SMPMem
	*/
	static SMPMem* GetInstance( SMPVoid ) ;

	/**
	* SMPMem Destructor
	*/
	~SMPMem() ;

	/**
	* This function destroy instance of this
	*/
	static SMPVoid DestroyInstance( SMPVoid );

private:

	/**
	* SMPMem private constructor
	*/
	SMPMem() ;

	static SMPMem* m_pSMPMem ;
};

#endif // SMPMEMORY_H

