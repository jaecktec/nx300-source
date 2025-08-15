/**
* This program is subject to copyright protection in
* accordance with the applicable law. It must not, except
* where allowed by law, by any means or in any form be
* reproduced, distributed or lent. Moreover, no part
* of the program may be used, viewed, printed, disassembled
* or otherwise interfered with in any form, except where
* allowed by law, without the express written consent
* of the copyright holder.
*
* Copyright (C) 2004 Samsung Elec
* All Rights Reserved.
*/

/*! @file		upnp_string.h
*	@brief		Header file of string implementation which can especially handle growing strings (XML documents)
*	@version	1.0
*	@date		04/2004
*/
#ifndef UPNP_STRING_H
#define UPNP_STRING_H

#include "upnp_compatibility_layer.h"

// struct to hold a string with a preallocated size
typedef struct st_upnp_string {
    long nLength;    // current string length
    long nAllocated; // number of allocated bytes (always larger than real length)
    char *strValue; // string value
} UPnPString;

/**
	upnp_string_create:
	- create a string with the given pre-allocated length
	@param IN strInitial:	initial string 
	@param IN nBufSize:		preallocated buffer size 
	@return: pointer to created UPnPString or NULL on failure
*/
UPnPString *upnp_string_create(IN const char *strInitial,IN int nBufSize);


/**
	upnp_string_concat:
	- append a given C string at the end of a given UPnPString. Increase buffer if required.
	@param IN pString:	existing UPnPString 
	@param IN strToAdd:	string to be added 
	@return: pointer to UPnPString which holds the concatenated string.
	         Can be different to the incoming UPnPString pointer when a bigger buffer was required.
			 In this case the old/incoming pointer is released by this function and no longer
			 valid. The usage of thisfunction should always look like:
			 myString=upnp_string_concat(myString,"string to add");
			 In addation, this function converts to UFT-8.
*/
UPnPString *upnp_string_concat(IN UPnPString *pString,IN const char *strToAdd);

/**
	upnp_string_concat_and_convert:
	- append a given C string at the end of a given UPnPString. Increase buffer if required.
	@param IN pString:	existing UPnPString 
	@param IN strToAdd:	string to be added 
	@param IN bToUtf8:	strToAdd is being converted to UTF8 (true) or from UTF8 (false)
	@return: pointer to UPnPString which holds the concatenated string.
	         Can be different to the incoming UPnPString pointer when a bigger buffer was required.
			 In this case the old/incoming pointer is released by this function and no longer
			 valid. The usage of thisfunction should always look like:
			 myString=upnp_string_concat(myString,"string to add");
*/
UPnPString *upnp_string_concat_and_convert(IN UPnPString *pString,IN char *strToAdd, IN boolean bToUtf8);

/**
	upnp_string_add:
	- append a given Bufferat the end of a given UPnPString. Increase buffer if required.
	@param IN pString:	existing UPnPString 
	@param IN bufToAdd:	buffer to be added 
	@param IN nbufLen:	length of buffer to be added
	@return: pointer to UPnPString which holds the concatenated string.
	         Can be different to the incoming UPnPString pointer when a bigger buffer was required.
			 In this case the old/incoming pointer is released by this function and no longer
			 valid. The usage of thisfunction should always look like:
			 myString=upnp_string_concat(myString,"string to add");
*/
UPnPString *upnp_string_add(IN UPnPString *pString,IN char *bufToAdd, IN int nLength);

/**
	upnp_string_free:
	- release the memory of a UPnPString
	@param IN pString:	pointer to a UPnPString
*/
void upnp_string_free(UPnPString *pString);

/**
	upnp_string_empty:
	- clear the memory of a UPnPString, but do not release it. Sets a 0 termination byte to the beginning of
	  the string and the length of the string to 0.
	@param IN pString:	pointer to a UPnPString
*/
void upnp_string_empty(UPnPString *pString);


char *istrstr(char *strSource,char *strSearch);

// translate duration from ms to upnp_string
char *upnp_duration_to_string(long nDuration);


// convert a string to a long long number
longlong upnp_ascii_to_long_long(char *strIn);

size_t longlong_to_string(longlong nValue,char *strBuf,size_t nBufSize);

char *upnp_string_utf16_to_utf8(UNICHAR *strIn);

UNICHAR *upnp_string_utf8_to_utf16(unsigned char *strIn);

char *upnp_util_convert_shift_jis_to_utf8(char *strIn);
int upnp_util_is_shift_jis(char *strIn);


// format time due to UPnP definition 
void upnp_format_time(long nTime, char *strBuf);

// translate UPnP formated string back to long value (milliseconds)
long upnp_convert_time_to_long(char *strTime);

// incoming HEX string is converted to an integer value
int hexToi(IN char *strIn);

char* upnp_convert_utf16_to_utf8( UNICHAR *strIn, unsigned char* data, int iLen ) ;
char* getUTF8FromMB(char* pMBStr, int len ) ;

unsigned long hexStringToLong(char *strHex);

void longToHexString(long nLong, char *strHex);

uint64 hexStringToNumber(IN const char *strHex, IN size_t nMaxDigits);


// for sort get the matching normal char for a special char
char get_urf8_sortchar(char c1,char c2);

// for sort
int utf8_stricmp(char *utf8_1,char *utf8_2);


#ifdef TV_WINCE
int strnicmp( const char *s1, const char *s2, size_t count );
#endif 

char *string_to_base64(char *strIn);

char *string_from_base64(char *strIn);

#endif

#if defined (TV_WIN32) || defined (TV_WINCE)

int upnp_string_Unicode_to_ANSI(IN const wchar_t* uni_str, OUT char* ansi_str);
int upnp_string_ANSI_to_Unicode(IN char* ansi_str, OUT wchar_t* uni_str);
int upnp_string_UTF8_to_Unicode(IN char* utf8_str, OUT wchar_t* uni_str);
int upnp_string_Unicode_to_UTF8(IN wchar_t* uni_str, OUT char* utf8_str);

#endif

