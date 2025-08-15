#ifndef SMPUSTRING_H
#define SMPUSTRING_H

#if defined (_LINUX)
#include <strings.h>
#endif

#include <string.h>
#include <stdlib.h>
#include <stdarg.h>


 //! 2-byte wide character type
typedef unsigned short SMPWChar;

//! Single character set string mapping class
class SMPUString
{
private:
	//! The private constructor that prevents instancing
	SMPUString(void) {}

	static int Tolower(int ch);

	static int Toupper(int ch);	

public:

	//! Compares two strings.
	static int Diff(const SMPWChar* dest, const SMPWChar* source) ;

	//! Compares two strings for given length.
	static int Diff(const SMPWChar* dest, const SMPWChar* source, unsigned int size) ;
		
	//! Compares two strings ignoring case.
	static int DiffCase(const char* dest, const char* source);
	//! Compares two strings ignoring case.
	static int DiffCase(const char* dest, const char* source, unsigned int size);
	//! Compares two wide character strings ignoring case.
	static int DiffCaseW(const SMPWChar* dest, const SMPWChar* source);
	//! Compares two wide character strings ignoring case.
	static int DiffCaseW(const SMPWChar* dest, const SMPWChar* source, unsigned int size);
	//! Translate a wide character string to a integer value.
	static int IntergerW(const SMPWChar* str);
	//! Translate a string to a long value.
	static long Long(const char *nptr, char **endptr, int base);
	//! Translate a wide character string to a long value.
	static long LongW(const SMPWChar *nptr, SMPWChar **endptr, int base);
	//! Convert the initial portion of the string pointed to by nptr to double representation
	static double Double(const char *nptr, char **endptr);
	//! Convert the initial portion of the wide character string pointed to by nptr to double representation
	static double DoubleW(const SMPWChar *nptr, SMPWChar **endptr);
	//! Returns a pointer to the last occurrence of the character ch in the string str.
	static char* CharRev(const char* str, char ch);
	//! Returns a pointer to the last occurrence of the wide character ch in the wide character string str.
	static SMPWChar* CharRevW(const SMPWChar* wstr, SMPWChar wch);

	//! Locate a substring.
	static char* LocateStr(const char* haystack, const char* needle);

	//! Locate a substring.
	static char* LocateiStr(const char* haystack, const char* needle);

	//! Finds the length of the unicode string
	static unsigned int Length(const SMPWChar* wstr) ;

	//! Locate a wide character substring.
	static SMPWChar* LocateStrW(const SMPWChar* haystack, const SMPWChar* needle);

	//! Concate the wide strings.
	static void Concate(SMPWChar* dest, const SMPWChar* source) ;

	static void Concate(SMPWChar* dest, const SMPWChar* source, unsigned int size) ;

	//! Locate a wide character.
	static SMPWChar* Char(const SMPWChar* wstr, SMPWChar wch) ;

	//! Copy the wide char strings for given length.
	static void Copy(SMPWChar* dest, const SMPWChar* source, unsigned int size);

	//! Copy the wide char strings.
	static void Copy(SMPWChar* dest, const SMPWChar* source) ;

    //! Returns  a  pointer to a new single character string 
	// which is a duplicate of the original string orgStr.
	// Memory for the new string is obtained  with malloc(), and can be freed with free().
	static char* DupCopy(const char* orgStr);
    //! Returns  a  pointer to a new wide character string 
	// which is a duplicate of the original string orgStr.
	// Memory for the new string is obtained  with malloc(), and can be freed with free().
	static SMPWChar* DupCopyW(const SMPWChar* orgStr);
	/**
	 * Calculates the length of the initial segment of s which consists entirely of characters in accept.
	 * This is the same function as strspn in Linux.
	 *
	 * @param	s[in]: original string to be compared
	 * @param	accept[in]: a set of characters to be accepted
	 * @return	the number of characters in the initial segment of s which consist only of characters from accept.
	*/			
	static int SearchAcceptPos(const char* s, const char* accept);
	/**
	 * Calculates the length of the initial segment  of s which consists entirely of characters not in reject.
	 * This is the same function as strcspn in Linux.
	 *
	 * @param	s[in]: original string to be compared
	 * @param	reject[in]: a set of characters to be rejected
	 * @return	the number of characters in the initial segment of s which consists entirely of characters not in reject.
	*/		
	static int SearchNoRejectPos(const char* s, const char* reject);
};

#endif

