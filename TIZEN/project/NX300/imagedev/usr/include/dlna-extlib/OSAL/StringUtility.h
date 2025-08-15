/*********************************************************************
@file StringUtiltiy.h
@author		: Hochul Shin
@date	: Wed, 10, Dec 2008
*********************************************************************/


#ifndef StringUtiltiy_H
#define StringUtiltiy_H

#include "SMPAString.h"

#if defined(_WIN32) || defined(TV_WINCE)
	int FPPrintf(char* string, ...) ;
	int FPPrintf(wchar_t* string, ...);
//	#include <windows.h>
//	#include <TCHAR.h>
#elif defined(_LINUX)
	#include "DataType.h"
#elif defined(_VXWORKS)
    int FPPrintf(char* string, ...) ;
    int FPPrintf(wchar_t* string, ...);
#endif

#include <stdio.h>
#include <string.h>

class StringUtiltiy {
public :
	static SMPAChar* GetTcharFromChar(const char* strCharString);

	static char* GetCharFromTChar(SMPAChar* strTcharString);

	static char* GetUtf8FromTChar(SMPAChar* strTcharString);

	static  SMPAChar* LowerCase( SMPAChar* pBuffer ) ;

	static char* GetUtf8FromMultiByteStr(char* strTcharString) ;
};

#endif

