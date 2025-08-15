#ifndef SMPASTRING_H
#define SMPASTRING_H

#if defined(_WIN32)
	#include <stdio.h>
	#include <TCHAR.h>
	#include <windows.h>
	#define FS_PATH_SEPARATOR '/'
	typedef __int64 longlong;
	
	#if defined(_WIN32_WCE) || defined(UNICODE) || defined(_UNICODE)
		typedef wchar_t		SMPAChar;
		#define TSTRING(x)	L##x
	#else
		typedef char SMPAChar;
		#define TSTRING(x)	x
	#endif
#elif defined(_LINUX)
	#include "DataType.h"
	#include <stdio.h>
	#include "ctype.h"
	typedef char SMPAChar;
	#define TSTRING(x)	x
	#define FS_PATH_SEPARATOR '/'
#elif defined(_VXWORKS)
	#include "DataType.h"
	#include <stdio.h>
	#include "ctype.h"
	#define SMPAChar char
	#define TSTRING(x)	x
	#define FS_PATH_SEPARATOR '/'
#else //default
	#include "DataType.h"
	#include <stdio.h>
	#include "ctype.h"
	typedef char SMPAChar;
	#define TSTRING(x)	x
	#define FS_PATH_SEPARATOR '/'
#endif


//! Character string mapping class
class SMPAString
{
private:

		//! The private constructor that prevents instancing
        SMPAString(void) {}
//        char* Char(const char* str, char ch) ;

public:
		//! Appends a character string.
        static void Concate(SMPAChar* dest, const SMPAChar* source);
		//! Appends a character string.
        static void Concate(SMPAChar* dest, const SMPAChar* source, unsigned int size);
		//! Compares character strings.
        static int Diff(const SMPAChar* dest, const SMPAChar* source);
		//! Compares character strings.
        static int Diff(const SMPAChar* dest, const SMPAChar* source, unsigned int size);
		//! Compares two strings ignoring case.
        static int DiffCase(const SMPAChar* dest, const SMPAChar* source);
		//! Compares two strings ignoring case.
        static int DiffCase(const SMPAChar* dest, const SMPAChar* source, unsigned int size);
		//! Copies a character string.
        static void Copy(SMPAChar* dest, const SMPAChar* source);
		//! Copies a character string.
        static void Copy(SMPAChar* dest, const SMPAChar* source, unsigned int size);
		//! Determines the length of a character string.
        static unsigned int Length(const SMPAChar* tstr);
		//! Translate a string to a integer value.
        static int Integer(const SMPAChar* tstr);

	//add by jaekyung on April 7th, 2012... nx can handle a movie file with 2G size over, so we have to use unsigned long instead of long(string -> ulong -> llong)
	static unsigned long Ulong (const SMPAChar* tstr);

		//! Translate a string to a long value.
		static long Long(const SMPAChar *nptr, SMPAChar **endptr, int base);
		//! Convert the initial portion of the string pointed to by nptr to double representation
		static double Double(const SMPAChar *nptr, SMPAChar **endptr);
		//! Writes formatted output using a pointer to a string.
		static void Print(SMPAChar* str, const SMPAChar* format, ...);
		//! Searches a character in a string.
        static SMPAChar* Char(const SMPAChar* tstr, SMPAChar tch);
		//! Returns a pointer to the last occurrence of the character ch in the string str.
        static SMPAChar* CharRev(const SMPAChar* tstr, SMPAChar tch);
		//! Locate a substring.
		static SMPAChar* LocateStr(const SMPAChar* haystack, const SMPAChar* needle);
		static SMPAChar* LocateiStr(const SMPAChar* haystack, const SMPAChar* needle) ;
		//! Returns  a  pointer to a string 
		// which is a duplicate of the original string orgStr.
		// Memory for the new string is obtained  with malloc(), and can be freed with free().
		static SMPAChar* DupCopy(const SMPAChar* orgStr);
};




/*!
 * \class PCWString
 * \ingroup os
 *
 * PCWString class provides functions used to manage wide-character strings.
 */

#endif

