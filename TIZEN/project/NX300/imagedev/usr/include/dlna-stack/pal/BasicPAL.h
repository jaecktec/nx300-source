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
* @file		BasicPAL.h
* @brief	This file defines interfaces of the Basic PAL Component
* @author	Wonshik Yoon (wonshik.yoon@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*
*
*
*
*/



#ifndef _BASICPAL_H_
#define _BASICPAL_H_


// edward 2012.08.06 code fix for porting from D3 to linux
#if defined(_VXWORKS)
	// edward 2012.08.03 comment out compile error
	#include <vxWorks.h>
#elif defined(_LINUX)
	#define errnoGet()	errno
	#define ERROR	-1
	#define tickGet	GetTickCount
#endif

#include "SMPType.h"
#include "SMPString.h"

#include "SMPFile.h"
#include "SMPDir.h"
#include "SMPSocket.h"
#include "SMPARP.h"
#include "SMPTimer.h"
#include "SMPTime.h"

#include "SMPSemaphore.h"
#include "SMPConversions.h"
//#include "SMPXmlTypes.h"
//#include "SMPLogWrapperLayer.h"
#include "SMPList.h"


/*********************************** File_IO *************************************/

HSMPFile SMPOpenFile(INCONST SMPChar* filename, INCONST SMPFileMode mode);

SMPBool SMPCloseFile(IN HSMPFile fd);

SMPBool SMPWriteFile(INCONST HSMPFile fd,  INCONST SMPChar* buf, INCONST SMPUint32 size);

SMPBool SMPWriteFileByChar(INCONST HSMPFile fd,  INCONST BufferPtr* buf, INCONST SMPUint32 size) ;

SMPBool SMPReadFile(INCONST HSMPFile fd , INOUT SMPChar* buf , INCONST SMPUint32 bufLen , INOUT SMPUint32 *readBytes);

SMPBool SMPReadFileByChar(INCONST HSMPFile fd , INOUT BufferPtr* buf , INCONST SMPUint32 bufLen , INOUT SMPUint32 *readBytes);

SMPBool SMPRemoveFile(INCONST SMPChar* fileName);

SMPBool SMPSeekFile(INCONST HSMPFile fd, INCONST SMPSeekMode position , INCONST SMPUint32 offset);

SMPBool SMPIsFileExist(INCONST SMPChar* filename);

SMPUint64 SMPGetFileSize(INCONST SMPChar* filename);

SMPUint64 SMPGetFileSize(INCONST HSMPFile fd);

stSMPDateTime* SMPGetFileModifiedTimeMA(INCONST SMPChar* filename);

stSMPDateTime* SMPGetFileModifiedTimeMA(INCONST HSMPFile fd);

SMPInt SMPSysGetLastFileError( SMPVoid );//_MD


/******************************* Directory Operation ************************************/

SMPBool SMPIsDirectory(INCONST SMPChar* filename);

SMPBool	SMPCreateDirectory(INCONST SMPChar* szDirName);

HSMPDir SMPOpenDirectory(INCONST SMPChar* szDirName);

SMPBool	SMPCloseDirectory(IN HSMPDir hDir);

SMPBool	SMPRemoveDirectoryRecursively(INCONST SMPChar* szDirName);

SMPBool	SMPRemoveDirectory(INCONST SMPChar* szDirName);

SMPBool SMPIsDirectoryEmpty(INCONST SMPChar* filename);


SMPBool SMPReadDiskFreeSpace(INCONST SMPChar* directoryName,
						  SMPUint64* totalNumberOfBytes,
						  SMPUint64* totalNumberOfFreeBytes ,
						  SMPUint64* numberOfAvailableFreeBytes
						  );

//Vinz for VD
SMPString* SMPGetEnvironmentValue(INCONST SMPChar* varName);

//Timer
/**
* This function creates a waitable timer. Like all objects, a timer has
* a user-assigned name, and a timer handle returned by this function.
*
* @param	szTmName
*				[INCONST] Specifies the user-assigned name of a new timer. The maximum name length is OBJNAME_MAX.
*
* @return	This function returns a timer handle on success, or SMP_INVALID_HANDLE on failure.
*
* @see		SMPDeleteTimer, SMPStartTimer
*
* @ingroup	Timer
*
* <p><b>Example:</b>
* @code
*	HSMPTimer		hTimer;
*	SMPString		strTimer = "Timer1";
*
*	...
*	hTimer = SMPCreateTimer ( &strTimer );
*	if ( hTimer == SMP_INVALID_HANDLE )
*	{
*		return;
*	}
*
* @endcode
*
*/
HSMPTimer SMPCreateTimer(SMPString *szTmName);

void SMPTimerInit( SMPVoid );

/**
* This function starts a timer with the specified time-out value.
*
* @param	hTimer
*				[INCONST] Specifies a timer to start.
* @param	timeout
*				[INCONST] Specifies the timeout interval, in units of milliseconds.
* @param	timerCallback
*				[IN] Specifies the callback function when the timer is expired.
* @param	param
*				[IN] Specifies a user-provided parameter.
*
* @return	This function returns TRUE on success, or FALSE on failure.
*
* @see		SMPCancelTimer
*
* @ingroup	Timer
*
* <p><b>Example:</b>
* @code
*	HSMPTimer		hTimer;
*	SMPString		strTimer = "Timer1";
*	SMPBool		bRet;
*
*	...
*	hTimer = SMPCreateTimer ( &strTimer );
*	if ( hTimer == SMP_INVALID_HANDLE )
*	{
*		return;
*	}
*
*	bRet = SMPStartTimer ( hTimer, 10, Timer1Callback, NULL );
*	if ( bRet == FALSE )
*	{
*		return;
*	}
*
* @endcode
*
*/
SMPBool SMPStartTimer(INCONST HSMPTimer hTimer, INCONST SMPUint32 timeout, IN SMPTimerCallback timerCallback, IN SMPAny* param);

/**
* This function deletes a timer.
*
* @param	hTimer
*				[IN] Specifies a timer to be deleted.
*
* @return	This function returns TRUE on success, or FALSE on failure.
*
* @see		SMPCreateTimer
*
* @ingroup	Timer
*
* <p><b>Example:</b>
* @code
*	HSMPTimer		hTimer;
*	SMPString		strTimer = "Timer1";
*	SMPBool		bRet;
*
*	...
*	hTimer = SMPCreateTimer ( &strTimer );
*	if ( hTimer == SMP_INVALID_HANDLE )
*	{
*		return;
*	}
*
*	bRet = SMPDeleteTimer ( hTimer );
*	if ( bRet == FALSE )
*	{
*		return;
*	}
*
* @endcode
*
*/
SMPBool SMPDeleteTimer(IN HSMPTimer hTimer);


/**
* This function gets the timer name for the specified timer handle.
*
* @param	hTimer
*				[IN] Specifies the name of the timer.
*
* @return	This function returns Timer Handle if successful ot returns -1 if it fails.
*
* @see		SMPCreateTimer
*
* @ingroup	Timer
*
* <p><b>Example:</b>
* @code
*	HSMPTimer		hTimer = 10;
*	SMPString*               strTimer;
*	...
*
*	strTimer = SMPGetTimerNameFromHandle ( hTimer );
*	if ( strTimer == NULL )
*	{
*		return;
*	}
*
* @endcode
*
*/
SMPString*	 SMPGetTimerNameFromHandle( HSMPTimer TimerID );


/***********************Time*******************************************/

SMPBool	SMPGetMilliSeconds(stSMPTimeMilliSec* pMilliSec);


SMPTimeMilliSec SMPGetElapsedTime(SMPVoid);


SMPTimeSec SMPGetTime(SMPVoid);


SMPBool	SMPSecondsToDateTime(SMPTimeSec seconds, stSMPDateTime* pDateTime);


SMPBool SMPGetCurrentGMTDateTime(stSMPDateTime* datetime);


SMPUint32 SMPSeedRand(SMPUint seed);


SMPInt SMPRand(SMPVoid);

/***********************Mutex*******************************************/
/**
* This function creates a mutex. Like all objects, a mutex has
* a user-assigned name, and a mutex handle returned by this function.
*
* @param	szMutexName [in] Specifies the user-assigned name of a new mutex.
*			In Linux, this name is meaningless.
* @return	This function returns a mutex handle on success, or error number
*			on failure.
* @see		SMPDeleteMutex, SMPAcquireMutex
* @ingroup Mutex
* <p><b>Example:</b>
* @code

	static SMPString currentState("PLAYING");
	...
	SMPString dmrState("DMR state");
	const SMPString newState("STOPPTED");
	HSMPMutex hMutex;

	...
	hMutex = SMPCreateMutex(dmrState);
	if ( hMutex == SHP_INVALID_HANDLE )
	{
		...
		return;
	}

	bRet = SMPAcquireMutex(hMutex);
	if ( bRet == FALSE )
	{
		...
		return;
	}

	gPlayStatus.Replace(0, newState.GetStringLength, &newState);

	bRet = SMPReleaseMutex(hMutex);
	if ( bRet == FALSE )
	{
		return;
	}

	bRet = SMPDeleteMutex(hMutex);
	if ( bRet == FALSE )
	{
		return;
	}

* @endcode
*/
HSMPMutex  SMPCreateMutex (void);

HSMPMutex  SMPCreateMutex (INCONST SMPString *szMutexName) ;
//HSMPMutex  SMPCreateMutex1 (INCONST SMPString *szMutexName) ;

/**
* This function deletes the mutex with a specified mutex handle.
* If there are tasks waiting, the results are unpredictable.
* The calling task does not have to be the creator of the mutex to be deleted.
*
* @param	hMutex [in] Specifies the mutex handle to be deleted.
* @return	This function returns TRUE on success, or FALSE on failure.
* @see		SMPCreateMutex
* @remark	blagkakbkakka
* @ingroup	Mutex
* <p><b>Example:</b>
* @code
	SMPString dmrState("DMR state");
	HSMPMutex hMutex;

	...
	hMutex = SMPCreateMutex(dmrState);
	if ( hMutex == SHP_INVALID_HANDLE )
	{
		return;
	}

	...
	bRet = SMPDeleteMutex(hMutex);
	if ( bRet == FALSE )
	{
		return;
	}

* @endcode
*/
SMPBool  SMPDeleteMutex (INCONST HSMPMutex hMutex) ;
//SMPBool  SMPDeleteMutex1 (INCONST HSMPMutex hMutex) ;

 /**
* @ingroup Mutex
* This function enables a task to acquire a mutex token.
* @param	hMutex [in] Specifies the mutex handle to get a mutex token.
* @return	This function returns TRUE on success, or FALSE on failure.
* @see		SMPCreateMutex, SMPReleaseMutex
* @ingroup	Mutex
*/
SMPBool  SMPAcquireMutex (INCONST HSMPMutex hMutex) ;
//SMPBool  SMPAcquireMutex1 (INCONST HSMPMutex hMutex) ;

 /**
* @ingroup Mutex
* This function is used to release a mutex token. If a task is already
* waiting at the mutex, it is unblocked and made ready to run.
*
* @param	hMutex [in] Specifies a mutex handle to release.
* @return	This function returns TRUE on success, or FALSE on failure.
* @see		SMPCreateMutex, SMPAcquireMutex
* @ingroup	 Mutex
*/
SMPBool  SMPReleaseMutex (INCONST HSMPMutex hMutex) ;
//SMPBool  SMPReleaseMutex1 (INCONST HSMPMutex hMutex) ;


/* ---------- **	Semaphore	**------------------*/
/**
* This function creates a semaphore. Like all objects, a semaphore has
* a user-assigned name, and a semaphore handle returned by this function.
*
* @param	pszSemaphoreName [in] Specifies the user-assigned name of a new semaphore.
* @param	count [in] Specifies the initial semaphore token count.
* @return	This function returns a semaphore handle on success, or INVALID_HOBJ
*			on failure. To get extended error information, call SysGetLastError().
* @see		SMPDeleteSemaphore, SMPAcquireSemaphore
* @ingroup	Semaphore
* <p><b>Example:</b>
* @code
	SMPString dmrState("DMR state");
	HSMPSemaphore hSemaphore;
	SMPBool bRet;

	...
	hSemaphore = SMPCreateSemaphore(dmrState, 1);
	if ( hSemaphore == SHP_INVALID_HANDLE )
	{
		return;
	}

	...
	bRet = SMPDeleteSemaphore(hSemaphore);
	if ( bRet == FALSE )
	{
		return;
	}

* @endcode
*/
HSMPSemaphore  SMPCreateSemaphore (INCONST SMPString *pszSemaphoreName, IN SMPInt count) ;

 /**
* This function deletes the semaphore with a specified semaphore handle.
* If there are tasks waiting, the results are unpredictable.
* The calling task does not have to be the creator of the semaphore to be deleted.
*
* @param	hSem [in] Specifies the semaphore handle to be deleted.
* @return	This function returns TRUE on success, or FALSE on failure.
* @see		SMPCreateSemaphore
* @ingroup	Semaphore
*/
SMPBool  SMPDeleteSemaphore (IN HSMPSemaphore hSem);

 /**
* This function is used to release a semaphore token. If a task is already
* waiting at the semaphore, it is unblocked and made ready to run. If there is
* no task waiting, then the semaphore token count is simply incremented by 1.
*
* @param	hSem [in] Specifies a semaphore handle to release.
* @return	This function returns TRUE on success, or FALSE on failure.
* @see		SMPCreateSemaphore
* @ingroup	Semaphore
* <p><b>Example:</b>
* @code
	SMPString dmrState("DMR state");
	HSMPSemaphore hSemaphore;
	SMPBool bRet;

	...
	hSemaphore = SMPCreateSemaphore(dmrState, 1);
	if ( hSemaphore == SHP_INVALID_HANDLE )
	{
		return;
	}

	...
	bRet = SMPReleaseSemaphore(hSemaphore);
	if ( bRet == FALSE )
	{
		return;
	}

* @endcode
*/
SMPBool  SMPReleaseSemaphore (INCONST HSMPSemaphore hSem) ;

 /**
*  This function is used to Wait a semaphore token at given time.
* @param	hSem [in] Specifies a semaphore handle to wait.
* @param	timeout [in] Specifies a time to wait
* @return	This function returns TRUE on success, or FALSE on failure.
* @see		[None]
* @ingroup	Semaphore
* <p><b>Example:</b>
* @code
	SMPString dmrState("DMR state");
	HSMPSemaphore hSemaphore;

	...
	hSemaphore = SMPCreateSemaphore(dmrState, 1);
	if ( hSemaphore == SHP_INVALID_HANDLE )
	{
		return;
	}

	...
	OsWrapper::WaitSemaphore(dmrState,INFINITE);
	...

* @endcode
*/
SMPBool  SMPWaitSemaphore (INCONST HSMPSemaphore hSem, INCONST SMPUint32 timeout) ;


/* ---------- **	Memory	**------------------*/
/**
*  This function is used to allocates memory blocks.
* @param	size [in] Bytes to allocate.
* @return	This function returns a void pointer to the allocated space, or NULL if there is insufficient memory available.
* @see		SMPMemFree
* @ingroup	Memory
* <p><b>Example:</b>
* @code
   SMPChar *string;

   //Allocate space for a path name
   string = SMPMemAllocMA( sizeof(SMPChar) );
   if( string == NULL )
	  SMPPrintf( "Insufficient memory available\n" );
   else
   {
	  SMPPrintf( "Memory space allocated for path name\n" );
	  SMPMemFree( string );
	  SMPPrintf( "Memory freed\n" );
   }

* @endcode
*/
SMPAny *  SMPMemAllocMA (IN SMPUint32 size) ;

/**
*  This function is used to deallocates or frees a memory block.
* @param	memblock [in] Previously allocated memory block to be freed.
* @return	None.
* @see		SMPMemAllocMA
* @ingroup	Memory
*/
SMPVoid  SMPMemFree (IN SMPAny *memblock) ;

/**
*  This function is used to Allocates an array in memory with elements initialized to 0.
*
* @param	count[in] Number of elements
* @param	size [in] Length in bytes of each element.
* @return	Returns a pointer to the allocated space.
* @see		SMPMemAllocMA, SMPMemFree
* @ingroup	Memory
* <p><b>Example:</b>
* @code
   SMPInt *buffer;

   buffer = (SMPInt *)SMPMemCallocMA( 40, sizeof( SMPInt ) );
   if( buffer  )
	  SMPPrintf( "Allocated 40 long integers\n" );
   else
	  SMPPrintf( "Can't allocate memory\n" );
   SMPMemFree( buffer );
* @endcode
*/
SMPAny *  SMPMemCallocMA (IN SMPUint32 count, IN SMPUint32 size) ;

/**
*  This function is used to reallocate memory blocks.
*
* @param	memblock [in] Pointer to previously allocated memory block.
* @param	size [in] New size in bytes. *
* @return
* @see		SMPMemAllocMA, SMPMemFree
* @ingroup	Memory
* <p><b>Example:</b>
* @code
	SMPInt *buffer;
	SMPSize size;
	...
	buffer = (SMPInt *)SMPMemAllocMA( 1000 * sizeof( SMPInt ) );

	SMPString tempString1(buffer);
	size = tempString1.GetBufferLength
	SMPPrintf( "Size of block after malloc of 1000 longs: %u\n", size );

	//Reallocate and show new size
	buffer = SMPMemReallocMA( buffer, size + (1000 * sizeof( long ));

	SMPString tempString2(buffer);
	size = tempString2.GetBufferLength);
	SMPPrintf( "Size of block after realloc of 1000 more longs: %u\n",
				size );

	SMPMemFree( buffer );

* @endcode
*/
SMPAny *  SMPMemReallocMA (IN SMPAny *memblock, IN SMPUint32 size) ;

/**
*  This function is used to sets buffers to a specified character.
*
* @param	dest [INOUT] Pointer to destination.
* @param	value [INCONST] Character to set.
* @param	size [INCONST] Bytes to allocate.
* @return
* @see		SMPMemAllocMA, SMPMemFree
* @ingroup	Memory
* <p><b>Example:</b>
* @code
*	SMPChar* buffer;
*	...
*	buffer = (SMPChar *)SMPMemAllocMA(100*sizeof(SMPChar));*
*	SMPMemSet(buffer, 0x00, 100*sizeof(SMPChar));
*
* @endcode
*/
SMPAny *  SMPMemSet (INOUT SMPAny *dest, INCONST SMPInt value, INCONST SMPUint32 size) ;

/**
*  This function is used to copies characters between buffers.
* @param	dest [INOUT] New buffer.
* @param	src [INCONST] Buffer to copy from.
* @param	size [INCONST] Number of characters to copy.
* @return	returns the value of dest.
* @see		SMPMemAllocMA, SMPMemFree
* @ingroup	Memory
* <p><b>Example:</b>
* @code
*	SMPString srcString("Example");
*	SMPChar* dstString = NULL;
*	***
*	buffer = (SMPChar *)SMPMemAllocMA(10*sizeof(SMPChar));
*	SMPMemCpy(dstString, srcString.ReadString(), srcString.GetStringLength + 1);
*	...
* @endcode
*/
SMPAny *  SMPMemCpy (INOUT SMPAny *dest, INCONST SMPAny *src, INCONST SMPUint32 size) ;

/**
*  This function is used to moves one buffer to another.
* @param	dest [INOUT] destination buffer.
* @param	src [INCONST] source buffer.
* @param	size [INCONST] Number of characters to copy.
* @return	returns the value of dest.
* @see		SMPMemAllocMA, SMPMemFree, SmPMemCpy
* @ingroup	Memory
* <p><b>Example:</b>
* @code
*	SMPString srcString("Example");
*	SMPChar* dstString = NULL;
*	...
*	buffer = (SMPChar *)SMPMemAllocMA(10*sizeof(SMPChar));
*	SMPMemmove(dstString, srcString.ReadString(), srcString.GetStringLength + 1);
*	...
* @endcode
*/
SMPAny *  SMPMemmove (INOUT SMPAny *dest, INCONST SMPAny *src, INCONST SMPUint length) ;



/*-----------------** Conversion **----------------------*/
/**
* This function is used to Convert duration from millisecond(long) to a string.
*
* @param 	nDuration[IN] duration to be converted.
* @return	The converted string.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code
	SMPString pStr;
	SMPInt32 nDuration

	pStr = SMPDurationToString(nDuration);


* @endcode
*/
SMPString* SMPDurationToStringMA(IN SMPInt32 nDuration) ; // Convert duration from millisecond(long) to a string


/**
* This function convert UPnP formatted string back to long value
*
* @param 	strTime[IN] string to be converted.
* @return	The converted Long value.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPInt32 duration;
	SMPChar strTime[] = "1000";


	duration	=  SMPConvertTimeToLong(&strTime);


* @endcode
*/
SMPInt32 SMPConvertTimeToLong(IN const SMPChar* strTime); // Convert UPnP formatted string back to long value


/**
* This function Converts Hexchar to integer
*
* @param 	hexSMPChar[IN] A hexChar to be converted.
* @return	The interger value of the hexchar.
* @remark	After calling this function, the string resulted in conversion must be freed.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code
	SMPInt nval;
	SMPChar strval[] = "some char";

	nval = SMPHexSMPCharToInt(strval);

* @endcode
*/
SMPInt SMPHexSMPCharToInt(IN SMPChar hexSMPChar); // Converts Hexchar to integer


/**
* This function Convert Hex String to number
*
* @param 	strHex[IN] A UNICODE string to be converted.
* @param    nMaxDigits [IN] maximum number of digits.
* @return	SMPUint64 number after conversion.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPChar *strHex = "Some string";
	SMPUint64 retVal;

	retVal = HexSMPCharToInt(*strHex);

* @endcode
*/
SMPUint64 SMPHexStringToNumber(IN const SMPChar *strHex, IN SMPUint nMaxDigits); //Convert Hex String to number


/**
* This function removes the escape sequesnces from the XML buffer.
*
* @param 	uni_str[INOUT] An XML buffer
* @return	void

* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPChar XMLBuff[] = "<XML .... >"

	SMPUnescapeXmlValue(&XMLBuff) ;

* @endcode
*/
//void SMPUnescapeXmlValue(INOUT SMPChar* strIn);// Unescape [<>'...] from XML value
SMPString* SMPUnescapeXmlStringMA(SMPString* strIn);


/**
* This function adds the escape sequences to the XML buffer.
*
* @param 	strIn[INOUT] A UNICODE string to be converted.
* @param    ansi_str [INOUT] A ANSI string after conversion.
* @return	The XML buffer with escape sequences.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPChar XMLBuff[] = "<XML .... >"
	char *strRet;

	strRet = SMPEscapeXmlValue(&XMLBuff) ;

* @endcode
*/
//SMPChar* SMPEscapeXmlValue(INOUT const SMPChar* strIn);// Escape [&lt;&gt;&quot;...] from XML value
SMPString* SMPEscapeXmlStringMA(SMPString* strIn);

/**
* This function Convert a ResourceURI to DBstring
*
* @param 	strIn[IN] A Normal string to be converted.
* @return	The DBString after conversion.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPChar normalString[] = " ... ";
	SMPChar* strRet ;
	strRet = SMPConvertNormalStringToDBString (&normalString );

* @endcode
*/
SMPString* SMPConvertNormalStringToDBStringMA(const SMPChar* strIn);//Convert a ResourceURI to DBstring


/**
* This function Convert DBstring to a ResourceURI
*
* @param 	strIn[IN] A DBString to be converted.
* @return	The converted SMPString.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPChar normalString[] = " ... ";
	SMPChar* strRet ;
	strRet = SMPConvertDBStringToNormalString ( &normalString );

* @endcode
*/
SMPString* SMPConvertDBStringToNormalStringMA(const SMPChar* strIn);//Convert DBstring to a ResourceURI

#if 0
/**
* This function convert a UNICODE string to a SMPString.
*
* @param 	uni_str[IN] A UNICODE string to be converted.
* @param    ansi_str [INOUT] A ANSI string after conversion.
* @return	The length of the converted SMPstring.
* @remark	After calling this function, the string resulted in conversion must be freed.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPChar* uniString = "Sample";
	SMPString* ansiString;
	SMPInt length;

	...
	length = SMPConvertUnicodeToSMPStringMA(uniString, ansiString);
	if(length < 0)
	{
		return;
	}
	...

	// the string must be freed becasue it is allocated inside the converting function.
	delete ansiString;

* @endcode
*/
SMPInt SMPConvertUnicodeToSMPStringMA(INCONST SMPChar* uni_str, OUT SMPString* ansi_str);


/**
* This function convert a SMPString to a UNICODE string.
*
* @param 	ansi_str [IN] A ANSI string to be converted.
* @param    uni_str [OUT] A UNICODE string after conversion.
* @return	The length of the converted UNICODE string.
* @remark	After calling this function, the string resulted in conversion must be freed.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPString* ansiString("Sample");
	SMPChar* uniString;
	SMPInt length;

	...
	length = SMPConvertUnicodeToSMPStringMA(ansiString, uniString);
	if(length < 0)
	{
		return;
	}
	...

	// the string must be freed becasue it is allocated inside the converting function.
	SMPMemFree(uniString);

* @endcode
*/
SMPInt SMPConvertSMPStringToUnicodeMA(INCONST SMPString* ansi_str, OUT SMPChar* uni_str);
#endif

/**
* This function convert a UTF8 String to a UNICODE string.
*
* @param 	utf8_str [IN] A UTF8 string to be converted.
* @param    uni_str [OUT] A UNICODE string after conversion.
* @return	The length of the converted UTF8 string.
* @remark	After calling this function, the string resulted in conversion must be freed.
* @ingroup Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPInt8* utf8String = "Sample";
	SMPChar* uniString ;

	SMPInt length;

	...
	length = SMPConverstUTF8ToUnicodeMA(utf8String, uniString);
	if(length < 0)
	{
		return;
	}
	...

	// the string must be freed becasue it is allocated inside the converting function.
	SMPMemFree(uniString);

* @endcode
*/
SMPChar* SMPConverstUTF8ToUnicode(INCONST SMPInt8* utf8_str );


/**
* This function convert a UTF8 String to a UNICODE string.
*
* @param 	uni_str [IN] A UNICODE string to be converted.
* @param    utf8_str [OUT] A UTF8 string after conversion.
* @return	The length of the converted UNICODE string.
* @remark	After calling this function, the string resulted in conversion must be freed.
* @ingroup Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPChar* uniString = "Sample";
	SMPInt8* utf8String;
	SMPInt length;

	...
	length = SMPConverstUnicodeToUTF8MA(uniString, utf8String);
	if(length < 0)
	{
		return;
	}
	...

	// the string must be freed becasue it is allocated inside the converting function.
	SMPMemFree(untf8String);

* @endcode
*/
BufferPtr* SMPConverstUnicodeToUTF8 (INCONST SMPChar *uni_str ) ;

/**
* This function converts a hexadecimal character to integer.
*
* @param 	strHex[IN] A the hex char to be converted.
* @return	Integer after the conversion.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPChar strHex = " .. ";
	SMPInt nRet;

	nRet = SMPConvertHexToInteger(strHex);


* @endcode
*/
SMPInt SMPConvertHexToInteger(IN SMPChar strHex);


/**
* This function converts a hex string to integer.
*
* @param 	hexChar[IN] A hex string to be converted.
* @return	The number after conversion.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPChar strHex[] = " .. ";
	SMPInt nRet = 0;

	nRet = SMPConvertHexToNumber(&strHex);


* @endcode
*/
SMPInt SMPConvertHexToNumber(IN SMPChar* hexChar);


/**
* This function converts a ascii value to Uint64
*
* @param 	pstrHex[IN] The ascii vale to be converted.
* @return	the Uint64 value after conversion.
* @ingroup	Multi_Lingual_Conversion
* <p><b>Example:</b>
* @code

	SMPString* pString = new SMPSTring("94 ");
	SMPUint64 retVal = 0;

	retVal = SMPConversionAsciiToUint64(pString);

* @endcode
*/
SMPUint64 SMPConversionAsciiToUint64(SMPString *pstrHex);

#if 0

	/***********************************  XML Parser *************************************/

	SMPXmlParser* SMPXmlParserGetDomMA(SMPString* pXmlData);
	/** Frees the resources allocated to a given node. */
	SMPVoid SMPXmlParserFreeNode(SMPNodeXml* pNode);

	/** Gets the root node of the xml data. */
	SMPNodeXml* SMPXmlParserGetFirstNode(SMPXmlParser* xmlParser);

	/** Gets the next node of the current xml data. */
	SMPNodeXml* SMPXmlParserGetNextNode(SMPXmlParser* xmlParser);

	/** Gets the child node of the current xml data. */
	SMPNodeXml* SMPXmlParserGetChildNode(SMPXmlParser* xmlParser);

	/** One step back to the parent node from the current node. */
	SMPVoid SMPXmlParserStepBackToParentNode(SMPXmlParser* xmlParser);

	/** Frees the internally allocated resources. */
	SMPVoid SMPXmlParserDestroy( SMPXmlParser* xmlParser);

	SMPString* SMPXmlGetAttribute (SMPNodeXml* CurrNode, SMPString* AttrName) ;

	SMPInt SMPXmlGetCurrentNodeChildCount ( SMPXmlParser* xmlParser );

	SMPInt SMPXmlGetCurNodeFirstChildType ( SMPXmlParser* xmlParser );

#endif


#ifndef _TV
	/******************************** Console ***********************************/

	/**
	* This function formats and prints a series of characters and values to the standard output stream
	*
	* @param	format [INCONST] Format Control
	* @param	argment optional arguments
	*
	* @return	Each function returns the number of characters printed, or a negative value if an error occurs.
	*
	* @remark	If arguments follow the format string, the format string must contain specifications that determine the output format for the arguments.
	*
	* @ingroup	Console
	*
	* <p><b>Example:</b>
	* @code
	*	SMPString sampleString("Test");
	*	SMPInt	sampleValue = 100;
	*	SMPInt	bRet;
	*
	*	...
	*	bRet = SMPPrintf("This is an example for SMPPrintf : String is %s, Integer value is %d\n", sampleString.GetString(), sampleValue );
	*	if ( bRet < 0 )
	*	{
	*		return FALSE;
	*	}
	*	...
	*
	* @endcode
	*/
	SMPInt SMPPrintf(DebugLevel level , const char* format  , ...);

	SMPInt SMPPrintfDebug(DebugLevel level,INCONST wchar_t* string, ...);

	SMPInt SMPPrintf(INCONST char* string, ...);

	SMPInt SMPPrintf(INCONST wchar_t* string, ...);

    SMPInt SMPTickCountPrintf( const char* string );
#else
	SMPInt SMPPrintf(DebugLevel level , const char* format  , ...);


#endif

	SMPInt SMPEnableDebug();

	SMPVoid SMPUpdateDebugLevel(DebugLevel nDebugLevel);

	// DLNA 인증을 위한 flag 처리.
	void SMPSetDlnaCertificationState(SMPBool state);
	SMPBool SMPGetDlnaCertificationState(void);

/*	2013.02.19	dw.kwon	파생 모델 처리	*/
	SMPBool SMPSetModelName(const SMPChar *pModelName);
	SMPString* SMPGetModelName();
	void SMPFreeModelName();

#endif /* _BASICPAL_H_ */

