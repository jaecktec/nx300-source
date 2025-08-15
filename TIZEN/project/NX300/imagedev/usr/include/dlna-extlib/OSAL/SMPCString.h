#ifndef SMPCSTRING_H
#define SMPCSTRING_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

//! String class
class SMPCString
{
private:

	//! The private constructor that prevents instancing
	SMPCString(void) {}

public:

	//! Appends a string to the destination.
	static void Concate(char* dest, const char* source);
	//! Appends a string to the destination.
	static void Concate(char* dest, const char* source, unsigned long size);
	//! Compares strings.
	static int Diff(const char* dest, const char* source);
	//! Compares strings.
	static int Diff(const char* dest, const char* source, unsigned long size);
	//! Copies characters of one string to another.
	static void Copy(char* dest, const char* source);
	//! Copies characters of one string to another.
	static void Copy(char* dest, const char* source, unsigned long size);
	//! Gets the length of a string.
	static unsigned int Length(const char* str);
	//! Locates the specified character in a string from reverse direction.
	static char* CharRev(const char* str, char ch) ;
	//! Locates the specified character in a string.
	static char* Char(const char* str, char ch);
	//! Writes formatted output using a pointer to a string.
	static void Print(char* str, const char* format, ...);
	//! strdup. duplicates the string
	static char* DupCopy(const char* orgStr) ;
	//! Converts strings to integer.
	static int Integer(const char* str);
	//! Locates the sub string in a given string.
	static char* LocateStr(const char* haystack, const char* needle) ;
};


/*!
 * \class SMPCString
 * \ingroup os
 *
 * SMPCString class provides the functions used to manage strings.
 */




/*!
 * \fn void SMPCString::Concate(char* dest, const char* source)
 *
 * This function appends the \p source string to the \p dest string overwriting 
 * the `\\0' character at the end of \p dest, and then adds a terminating `\\0' 
 * character at the end. The strings may not overlap, and the \p dest string 
 * must have enough space for the result.
 *
 * \param dest (out) The null-terminated destination string
 * \param source The null-terminated source string
 *
 * \see Concate(char*, const char*, unsigned int) 
 */




/*!
 * \fn void SMPCString::Concate(char* dest, const char* source, unsigned long size)
 *
 * This function is similar to the Concate(char*, const char*) function, except 
 * that it will use at most \p size characters from \p source. Since the result 
 * is always terminated with `\\0', at most \p size + 1 characters are written.
 *
 * \param dest (out) The null-terminated destination string
 * \param source The null-terminated source string
 * \param size The number of characters to append
 *
 * \see Concate(char*, const char*)
 */




/*!
 * \fn int SMPCString::Diff(const char* dest, const char* source)
 *
 * This function compares the two strings \p dest and \p source. It returns an 
 * integer less than, equal to, or greater than zero if \p dest is found, to be 
 * less than, to match, or to be greater than \p source, respectively.
 *
 * \param dest The first null-terminated string to compare
 * \param source The second null-terminated string to compare
 *
 * \return The function returns an integer less than, equal to, or greater than 
 * zero if \p dest is found to be less than, to match, or to be greater than \p 
 * source, respectively.
 *
 * \see Diff(const char*, const char*, unsigned int) 
 */




/*!
 * \fn int SMPCString::Diff(const char* dest, const char* source, unsigned long size)
 *
 * This function is similar to Diff(const char*, const char*), except it only 
 * compares the first (at most) \p size characters of \p dest and \p source.
 *
 * \param dest The first null-terminated string to compare
 * \param source The second null-terminated string to compare
 * \param size The number of characters to compare
 *
 * \return The function returns an integer less than, equal to, or greater than 
 * zero if \p dest (or the first \p size bytes thereof) is found, to be less 
 * than, to match, or to be greater than \p source, respectively.
 *
 * \see Diff(const char*, const char*) 
 */




/*!
 * \fn void SMPCString::Copy(char* dest, const char* source)
 *
 * This function copies the string pointed to by \p source (including the 
 * terminating `\\0' character) to the array pointed to by \p dest. The strings 
 * may not overlap, and the destination string \p dest must be large enough to 
 * receive the copy.
 *
 * \param dest (out) The destination string
 * \param source The source string
 *
 * \see Copy(char*. const char*, unsigned int), PCMem::Copy(), 
 * PCWString::Copy()
 */




/*!
 * \fn void SMPCString::Copy(char* dest, const char* source, unsigned long size)
 *
 * This function is similar to Copy(char*. const char*), except that not more 
 * than \p size bytes of \p source are copied. Thus, if there is no null byte 
 * among the first \p size bytes of \p source, the result will not be 
 * null-terminated.
 *
 * In the case where the length of \p source is less than that of \p size, the 
 * remainder of \p dest will be padded with nulls.
 *
 * \param dest (out) The destination string
 * \param source The source string
 * \param size The number of characters to copy
 *
 * \see Copy(char*, const char*), PCMem::Copy(), PCWString::Copy()
 */




/*!
 * \fn unsigned int SMPCString::Length(const char* str)
 *
 * This function calculates the length of the string \p str, not including the 
 * terminating `\\0' character.
 *
 * \param str The null-terminated string
 *
 * \return The function returns the number of characters in \p str. No return 
 * value is reserved to indicate an error.
 *
 * \see PCWString::Length()
 */




/*!
 * \fn char* SMPCString::Char(const char* str, char ch)
 *
 * This function returns a pointer to the first occurrence of the character \p 
 * ch in the string \p str.
 *
 * \param str The string to be searched
 * \param ch The character to locate
 *
 * \return The function returns a pointer to the matched character or NULL if 
 * the character is not found.
 */




/*!
 * \fn void SMPCString::Print(char* str, const char* format, ...)
 *
 * This function writes formatted output using a pointer to a string.
 *
 * \param str Storage location for output
 * \param format Format specification
 */




/*!
 * \fn int SMPCString::Integer(const char* str)
 *
 * The function converts the initial portion of the string \p str to integer. 
 *
 * \param str The string to be converted
 *
 * \return The converted value.
 */
#endif


