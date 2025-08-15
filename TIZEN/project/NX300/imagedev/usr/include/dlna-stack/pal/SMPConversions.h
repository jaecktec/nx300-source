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
  * @file		SMPConversions.h
  * @brief		This file defines all functions for type conversion used by the stack.
  * @author		Hochul Shin (darkblue@samsung.com)
  * @version	$1.0$
  */

/**
  * 	Author 					ChangeDescription
  *     ========                =================
  *  
  *  
  *  
  */


#ifndef SMPCONVERSIONS_H
#define SMPCONVERSIONS_H

#include "SMPType.h"
#include "SMPString.h"

#define IN

class SMPConversions
{
public:

	/**
	* This function change the unicode URL string to SMPString
	*/
	static SMPString* SMPChangeUnicodeOfURLMA(IN SMPString *pstrIn);

	/**
	* This function restores the unicode of URL
	*/
	static SMPString* SMPRestoreUnicodeOfURLMA(IN SMPString *pstrIn);

	/**
	* This function escapes the URL
	*/
	static SMPString* SMPEscapeURLMA(IN SMPString *pstrIn);
	
	/**
	* This function unescape the URL
	*/
	static SMPVoid SMPUnescapeURL(SMPString *strURL);

	/**
	* This function converts the duration millisecond(long) to string
	*/
	static SMPString* DurationToString(SMPInt32 nDuration) ; // Convert duration from millisecond(long) to a string

	/**
	* This function converts the UPnP formatted string back to long value
	*/
	static SMPInt32 ConvertTimeToLong(const SMPChar* strTime); // Convert UPnP formatted string back to long value

	/**
	* This function converts the Hexchar to integer
	*/
	static SMPInt HexSMPCharToInt(SMPChar hexSMPChar); // Converts Hexchar to integer

	/**
	* This function convert the Hex String to number
	*/
	static SMPUint64 HexStringToNumber(IN const SMPChar *strHex, IN SMPUint nMaxDigits); //Convert Hex String to number

	/**
	* This function convert Normal String to DB String
	*/
	static SMPString* ConvertNormalStringToDBString(const SMPChar* strIn);//Convert a ResourceURI to DBstring

	/**
	* This function convert DB string to a normal string
	*/
	static SMPString* ConvertDBStringToNormalString(const SMPChar* strIn);//Convert DBstring to a ResourceURI
#if 0
	static SMPInt SMPConvertUnicodeToSMPStringMA (INCONST SMPChar *uni_str, OUT SMPString *ansi_str);

	static SMPInt SMPConvertSMPStringToUnicodeMA (INCONST SMPString *ansi_str, OUT SMPChar *uni_str);
#endif
	/**
	* This function converts the UTF8 String to Unicode characters
	*/
	static SMPChar* SMPConverstUTF8ToUnicode(INCONST SMPInt8 *utf8_str) ;
	/**
	* This function converts the Unicode string to UTF8 buffer
	*/
	static BufferPtr* SMPConverstUnicodeToUTF8 (INCONST SMPChar *uni_str ) ;

	/**
	* This function converts the ANSI String to SMPString
	*/
	static SMPString* SMPConvertANSIToSMPStringMA (IN const BufferPtr* ansi_str);

	/**
	* This function converts the UTF8 string to SMPString
	*/
	static SMPString* SMPConvertUTF8ToSMPStringMA (IN const BufferPtr* ansi_str);

	/**
	* This function converts the SMPString to ANSI string
	*/
	static BufferPtr* SMPConvertSMPStringToANSIMA (IN const SMPString* uni_str);

	/**
	* This function converts the SMPChar to ANSI string
	*/
	static BufferPtr* SMPConvertSMPCharToANSIMA (IN const SMPChar* uni_str);

	/**
	* This function converts the SMPString to UTF8 Buffer
	*/
	static BufferPtr* SMPConvertSMPStringToUTF8MA (IN const SMPString* uni_str);

	/**
	* This function convert hex Char to Int
	*/
	static SMPInt hexCharToInt(IN SMPChar hexChar);

	/**
	* This function convert hex String to Number
	*/
	static SMPUint64 hexStringToNumber(IN const SMPChar *strHex, IN SMPSize nMaxDigits);

	/**
	* This function convert hexchar to i
	*/
	static SMPInt hexchar_to_i(IN SMPChar hexChar);

	/**
	* This function convert hex to i
	*/
	static SMPInt hexToi(IN SMPChar *strHex);

	/**
	* This function converts ascii to long 
	*/
	static SMPUint64 ascii_to_long_long(SMPString *pstrHex);

	/**
	* This function returns the escape xml string from unescaped xml string
	*/
	static SMPString* GetEscapeXmlStringMA(SMPString* unescapedString);

	/**
	* This function returns unescaped xml string from escaped xml string
	*/
	static SMPString* GetUnescapeXmlStringMA(SMPString* escapedString);

	/**
	* This function returns the unescaped xml value of the string
	*/
	static SMPString* UnescapeXmlValue(SMPString* strIn);

	/**
	* This function returns the escaped xml string value of the param srtIn
	*/
	static SMPString* EscapeXmlValue(SMPString* strIn);

	/**
	* This function return the ANSI string length of the buffer string
	*/
	static SMPUint SMPGetANSILength(BufferPtr* pString);

	/**
	* This function return unicode length of the string
	*/
	static SMPUint SMPGetUnicodeLength(SMPChar* pString);


};

#endif //SMPCONVERSIONS_H


