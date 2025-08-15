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
* @file		SMPString.h
* @brief		This file has defines and prototypes of string handling.
* @author		Ganeshkumar T ( ganesh.kumar@samsung.com )
* @version	$1.0$
*/
 
/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef SMPSTRING_H
#define SMPSTRING_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Header files included */
#include	"SMPType.h"

#define SMPStringNotFound		-1

/**
  * @brief SMPString Class
  *
  * This class will be managing the string handling.
  */
class	SMPString
{
	/* Private member variables */
	private:

		SMPSize		nStringLength;
		SMPSize		nBufferLength;
		SMPChar*		pBuffer;

	/* Public member functions to handle the string operation. */
	public:
		/**
		  * SMPString Default Constructor.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString ( );

		/**
		  * SMPString Copy Constructor.
   		  *
    		  * @param	newString - SMPString Object to copy the data.
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString ( const SMPString *newString );

		/**
		  * SMPString Constructor to copy the string to pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to copy the string to pBuffer.
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString ( const SMPChar *pString );

		/**
		  * SMPString Constructor is used to allocate memory for the buffer based on the given buffer length.
   		  *
    		  * @param	nBufLen - SMPSize value to allocate memory for the buffer.
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString ( SMPSize nBufLen );

		/**
		  * SMPString Destructor.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		~SMPString ( );


		/**
		  * This function is used to get the string length.
   		  *
    		  * @param	None
    	   	  * @return 	Length of the string available in the buffer.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPSize GetStringLength ( SMPVoid );

		/**
		  * This function is used to set the string length.
   		  *
    		  * @param	nStrLen - Length of the string. If nStrLen < nStringLength, then trim the string from the buffer.
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid SetStringLength ( SMPSize nStrLen );

		/**
		  * This function is used to get the actual buffer length.
   		  *
    		  * @param	None
    	   	  * @return 	Length of the buffer.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPSize GetBufferLength ( SMPVoid );

		/**
		  * This function is used to set the actual buffer length.
   		  *
    		  * @param	nBufLen - Length of the buffer.
    		  *				1. If nBufLen < nBufferLength, then reallocate buffer and trim the string.
    		  *				2. If nBufLen > nBufferLength, then reallocate buffer and string will be same.
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid  SetBufferLength ( SMPSize nBufLen );

		/**
		  * This function is used to get the string.
   		  *
    		  * @param	None
    	   	  * @return 	Return the buffer string as a constant.
    		  * @see		None
    		  * @remark	Return is a constant SMPChar pointer. User should not free that memory.
    		  *
		  */
		const SMPChar* ReadString ( SMPVoid );

		/**
		  * This function is used to get the string from the given offset.
   		  *
    		  * @param	nOffset - From which position of the buffer to read.
    	   	  * @return 	Return the buffer string as a constant.
    		  * @see		None
    		  * @remark	Return is a constant SMPChar pointer. User should not free that memory.
    		  *
		  */
		const SMPChar* ReadString ( SMPInt	nOffset );

		/**
		* This function is used to get the string.
		*
		* @param	None
		* @return 	Return the buffer string as a constant.
		* @see		None
		* @remark	Return is a constant SMPChar pointer. User should free that memory.
		*
		*/
		SMPChar* GetString ( SMPVoid );

		/**
		* This function is used to get the string.
		*
		* @param	None
		* @return 	Return the buffer string as a constant.
		* @see		None
		* @remark	Return is a constant SMPChar pointer. User should not free that memory.
		*
		*/
 		SMPString* GetSubString ( SMPInt nOffset, SMPInt nLength );

		SMPBool ShiftLeft(SMPInt offset);

		/**
		  * This function is used to copy the content from the passed SMPString object to this object.
   		  *
    		  * @param	newString - SMPString Object to copy the data.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Copy ( const SMPString *newString );

		/**
		  * This function is used to copy the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to copy the string to pBuffer.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Copy ( const SMPChar *pString );

		/**
		  * This function is used to copy the content from the passed SMPString object to this object based on the given offset and length.
   		  *
    		  * @param	newString - SMPString Object to copy the data.
    		  *				nOffset - From which position of the newString->buffer to copy. If the offset is 0, then it will copy from the begining.
    		  *				nLength - Length of the character needs to copy.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Copy ( const SMPString *newString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to copy the SMPChar string to this object pBuffer based on the given offset and length.
   		  *
    		  * @param	pString - SMPChar pointer to copy the string to pBuffer.
    		  *				nOffset - From which position of the newString->buffer to copy. If the offset is 0, then it will copy from the begining.
    		  *				nLength - Length of the character needs to copy.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Copy ( const SMPChar *pString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to concatenate the content from the passed SMPString object to this object.
   		  *
    		  * @param	newString - SMPString Object to add the data.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Add ( const SMPString *newString );

		/**
		  * This function is used to concatenate the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to add the string to pBuffer.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Add ( const SMPChar *pString );

		SMPBool Add ( const SMPInt nSrcIntValue );

		/**
		  * This function is used to concatenate the content from the passed SMPString object to this object based on the given offset and length.
   		  *
    		  * @param	newString - SMPString Object to add the data.
    		  *				nOffset - From which position of the newString->buffer to add. If the offset is 0, then it will add from the begining.
    		  *				nLength - Length of the character needs to add.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Add ( const SMPString *newString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to concatenate the SMPChar string to this object pBuffer based on the given offset and length.
   		  *
    		  * @param	pString - SMPChar pointer to add the string to pBuffer.
    		  *				nOffset - From which position of the newString->buffer to add. If the offset is 0, then it will add from the begining.
    		  *				nLength - Length of the character needs to add.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Add ( const SMPChar *pString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to compare the content from the passed SMPString object to this object.
   		  *
    		  * @param	newString - SMPString Object to compare the data.
    	   	  * @return 	1. return value < 0, this < newString.
    	   	  *				2. return value = 0, this = newString.
    	   	  *				3. return value > 0, this > newString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 Compare ( const SMPString *newString );

		/**
		  * This function is used to compare the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to compare the string to pBuffer.
    	   	  * @return 	1. return value < 0, this < pString.
    	   	  *				2. return value = 0, this = pString.
    	   	  *				3. return value > 0, this > pString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 Compare ( const SMPChar *pString );

		/**
		  * This function is used to compare the content from the passed SMPString object to this object based on the given offset and length.
   		  *
    		  * @param	newString - SMPString Object to compare the data.
    		  *				nOffset - From which position of the newString->buffer to compare. If the offset is 0, then it will compare from the begining.
    		  *				nLength - Length of the character needs to compare.
    	   	  * @return 	1. return value < 0, this < newString.
    	   	  *				2. return value = 0, this = newString.
    	   	  *				3. return value > 0, this > newString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 Compare ( const SMPString *newString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to compare the SMPChar string to this object pBuffer based on the given offset and length.
   		  *
    		  * @param	pString - SMPChar pointer to compare the string to pBuffer.
    		  *				nOffset - From which position of the newString->buffer to compare. If the offset is 0, then it will compare from the begining.
    		  *				nLength - Length of the character needs to compare.
    	   	  * @return 	1. return value < 0, this < pString.
    	   	  *				2. return value = 0, this = pString.
    	   	  *				3. return value > 0, this > pString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 Compare ( const SMPChar *pString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to compare the content from the passed SMPString object to this object.
   		  *
    		  * @param	newString - SMPString Object to compare the data.
    	   	  * @return 	1. return value < 0, this < newString.
    	   	  *				2. return value = 0, this = newString.
    	   	  *				3. return value > 0, this > newString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 CompareI ( const SMPString *newString );

		/**
		  * This function is used to compare the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to compare the string to pBuffer.
    	   	  * @return 	1. return value < 0, this < pString.
    	   	  *				2. return value = 0, this = pString.
    	   	  *				3. return value > 0, this > pString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 CompareI ( const SMPChar *pString );

		/**
		  * This function is used to compare the content from the passed SMPString object to this object based on the given offset and length.
   		  *
    		  * @param	newString - SMPString Object to compare the data.
    		  *				nOffset - From which position of the newString->buffer to compare. If the offset is 0, then it will compare from the begining.
    		  *				nLength - Length of the character needs to compare.
    	   	  * @return 	1. return value < 0, this < newString.
    	   	  *				2. return value = 0, this = newString.
    	   	  *				3. return value > 0, this > newString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 CompareI ( const SMPString *newString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to compare the SMPChar string to this object pBuffer based on the given offset and length.
   		  *
    		  * @param	pString - SMPChar pointer to compare the string to pBuffer.
    		  *				nOffset - From which position of the newString->buffer to compare. If the offset is 0, then it will compare from the begining.
    		  *				nLength - Length of the character needs to compare.
    	   	  * @return 	1. return value < 0, this < pString.
    	   	  *				2. return value = 0, this = pString.
    	   	  *				3. return value > 0, this > pString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 CompareI ( const SMPChar *pString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to find the content from the passed SMPString object in this object.
   		  *
    		  * @param	newString - SMPString Object to find the data.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt Find ( const SMPString *newString );

		/**
		  * This function is used to Find the SMPChar string in this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to find the string in the pBuffer.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt Find ( const SMPChar *pString );

		/**
		  * This function is used to find the content from the passed SMPString object in this object based on the given offset and length.
   		  *
    		  * @param	newString - SMPString Object to find the data.
    		  *				nOffset - From which position of the newString->buffer to find. If the offset is 0, then it will find from the begining.
    		  *				nLength - Length of the character needs to find.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt Find ( const SMPString *newString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to find the SMPChar string in this object pBuffer based on the given offset and length.
   		  *
    		  * @param	pString - SMPChar pointer to find the string in the pBuffer.
    		  *				nOffset - From which position of the newString->buffer to find. If the offset is 0, then it will find from the begining.
    		  *				nLength - Length of the character needs to find.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt Find ( const SMPChar *pString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to Find a character in this object pBuffer.
   		  *
    		  * @param	cFindChar - SMPChar to find a character in the pBuffer.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt Find ( SMPChar cFindChar );

		/**
		* This function is used to Find from end a character in this object pBuffer.
		*
		* @param	cFindChar - SMPChar to find a character in the pBuffer.
		* @return 	Located offset. Else return -1.
		* @see		None
		* @remark	None
		*
		*/
		SMPInt Findr ( SMPChar cFindChar );

		/**
		  * This function is used to find the content from the passed SMPString object in this object.
   		  *
    		  * @param	newString - SMPString Object to find the data.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt FindI ( const SMPString *newString );

		/**
		  * This function is used to Find the SMPChar string in this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to find the string in the pBuffer.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt FindI ( const SMPChar *pString );

		/**
		  * This function is used to find the content from the passed SMPString object in this object based on the given offset and length.
   		  *
    		  * @param	newString - SMPString Object to find the data.
    		  *				nOffset - From which position of the newString->buffer to find. If the offset is 0, then it will find from the begining.
    		  *				nLength - Length of the character needs to find.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt FindI ( const SMPString *newString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to find the SMPChar string in this object pBuffer based on the given offset and length.
   		  *
    		  * @param	pString - SMPChar pointer to find the string in the pBuffer.
    		  *				nOffset - From which position of the newString->buffer to find. If the offset is 0, then it will find from the begining.
    		  *				nLength - Length of the character needs to find.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt FindI ( const SMPChar *pString, SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to Find a character in this object pBuffer.
   		  *
    		  * @param	cFindChar - SMPChar to find a character in the pBuffer.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt FindI ( SMPChar cFindChar );


		/**
		  * This function is used to insert the content from the passed SMPString object in this object based on the given offset.
   		  *
    		  * @param	newString - SMPString Object to insert the data.
    		  *				nOffset - From which position of the newString->buffer to insert. If the offset is 0, then it will insert in the begining.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Insert ( SMPInt nOffset, const SMPString *newString );

		/**
		  * This function is used to insert the SMPChar string in this object pBuffer based on the given offset.
   		  *
    		  * @param	pString - SMPChar pointer to insert the string in the pBuffer.
    		  *				nOffset - From which position of the newString->buffer to insert. If the offset is 0, then it will insert in the begining.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Insert ( SMPInt nOffset, const SMPChar *pString );

		/**
		  * This function is used to replace the content from the passed SMPString object in this object based on the given offset and length.
   		  *
    		  * @param	newString - SMPString Object to replace the data.
    		  *				nOffset - From which position of the newString->buffer to replace. If the offset is 0, then it will replace in the begining.
    		  *				nLength - Length of the character needs to replace.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Replace ( SMPInt nOffset, SMPSize nLength, const SMPString *newString );

		/**
		  * This function is used to replace the SMPChar string in this object pBuffer based on the given offset and length.
   		  *
    		  * @param	pString - SMPChar pointer to replace the string in the pBuffer.
    		  *				nOffset - From which position of the newString->buffer to replace. If the offset is 0, then it will replace in the begining.
    		  *				nLength - Length of the character needs to replace.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Replace ( SMPInt nOffset, SMPSize nLength, const SMPChar *pString );

		/**
		  * This function is used to search for the first occurance of any of the individual chars present in the pString.
   		  *
    		  * @param	pString - SMPChar pointer the list of chars whose presence in the string is needed to be checked.
    		  *				
    	   	  * @return 	position of first occurance of any of the chars from start of string or stringLength if none.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt SearchChars(const SMPChar* pString);

		/**
		  * This function is used to convert the string to uppercase.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid UpperCase ( SMPVoid );

		/**
		  * This function is used to convert the string to lowercase.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid LowerCase ( SMPVoid );

		/**
		  * This function is used to form the string based on the input format ( like sprintf ).
   		  *
    		  * @param	pFormat - SMPChar pointer of the data.
    	   	  * @return 	Length of the string.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt Format ( const SMPChar* pFormat,... );

		/**
		  * This function is used to clear the string length and the buffer length
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid Zero ( SMPVoid );

		/**
		  * This function is used to clear the string length and the buffer length and buffer will be remain.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid Clear ( SMPVoid );

		/**
		  * This function is used to clear the string length. The buffer length and buffer will be remain. But the buffer content will be reset with Zero.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid FillZero ( SMPVoid );

		/**
		  * This function is used to delete the specified portion string from the buffer.
   		  *
    		  * @param	nOffset - From which position of the newString->buffer to delete. If the offset is 0, then it will delete in the begining.
    		  *				nLength - Length of the character needs to delete.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Delete ( SMPInt nOffset, SMPSize nLength );

		/**
		  * This function is used to trim the white space from the leftside of the buffer.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid TrimLeft ( SMPVoid );

		/**
		  * This function is used to trim the white space from the rightside of the buffer.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid TrimRight ( SMPVoid );

		/**
		  * This function is used to trim all the white space from the buffer.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPVoid TrimAll ( SMPVoid );


		/**
		* This function extracts a string between two patterns in a string
		*
		* @param	targetString - SMPString Object to insert the data.
						prevoiusPattern - previous pattern 
						nextPattern - next pattern 
		* @return 	If targetString is empty, return NULL
						Otherwise, If prevoiusPattern is empty & nextPattern is also empty, return targetString
						Otherwise, If prevoiusPattern is  not empty & nextPattern is empty, extract a string from after previousPattern to the end of targetString
						Otherwise, If prevoiusPattern is  empty & nextPattern is not empty, extract a string from the beginning of targetString to prior to nextPattern
						Otherwise, If prevoiusPattern is  not empy & nextPattern is not empty, extract a string from tafter previousPattern to to prior to nextPattern
		* @see		None
		* @remark	None
		*
		*/
		SMPString* ExtractBetween(IN SMPString* prevoiusPattern, IN SMPString* nextPattern);
#if 0
		/**
		  * This operator overloading function is used to copy the content from the passed SMPString object to this object.
   		  *
    		  * @param	newString - SMPString Object to copy the data.
    	   	  * @return 	Return pointer of the SMPString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
private:	SMPString& operator = ( const SMPString &newString );

		/**
		  * This operator overloading function is used to copy the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to copy the string to pBuffer.
    	   	  * @return 	Return pointer of the SMPString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString& operator = ( const SMPChar *pString );

		/**
		  * This operator overloading function is used to copy the SMPInt value to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to copy the string to pBuffer.
    	   	  * @return 	Return pointer of the SMPString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString& operator = ( const SMPInt nSrcIntValue );

		/**
		  * This operator overloading function is used to concatenate the content from the passed SMPString object to this object.
   		  *
    		  * @param	newString - SMPString Object to add the data.
    	   	  * @return 	Return pointer of the SMPString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString& operator + ( const SMPString &newString );

		/**
		  * This operator overloading function is used to concatenate the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to add the string to pBuffer.
    	   	  * @return 	Return pointer of the SMPString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString& operator + ( const SMPChar *pString );

		/**
		  * This operator overloading function is used to concatenate the content from the passed SMPString object to this object.
   		  *
    		  * @param	newString - SMPString Object to add the data.
    	   	  * @return 	Return pointer of the SMPString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString& operator += ( const SMPString &newString );

		/**
		  * This operator overloading function is used to concatenate the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to add the string to pBuffer.
    	   	  * @return 	Return pointer of the SMPString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString& operator += ( const SMPChar *pString );

		/**
		  * This operator overloading function is used to concatenate the SMPInt value to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to add the string to pBuffer.
    	   	  * @return 	Return pointer of the SMPString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPString& operator += ( const SMPInt nSrcIntValue );
#endif
public:	
		/**
		  * This function is used to convert string to int
   		  *
    		  * @param	 None
    	   	  * @return  Integer 
    		  * @see	 None
    		  * @remark	 None
    		  *
		  */
		SMPInt ConvertStringToInt ( SMPVoid );

		/**
		  * This function is used to convert int to string
   		  *
    		  * @param	 None
    	   	  * @return  FALSE in case of failure and TRUE if sucess 
    		  * @see	 None
    		  * @remark	 None
    		  *
		  */
		SMPBool ConvertIntToString ( SMPInt nSrcIntValue, SMPInt nSize );

		/**
		  * This function is used to convert string to long
   		  *
    		  * @param	 None
    	   	  * @return  32 bit Integer 
    		  * @see	 None
    		  * @remark	 None
    		  *
		  */
		SMPInt ConvertStringToLong ( SMPVoid );

		/**
		  * This function is used to convert string to unsigned long
   		  *
    		  * @param	 None
    	   	  * @return  32 bit Integer 
    		  * @see	 None
    		  * @remark	 None
    		  *
		  */
		SMPUint ConvertStringToULong ( SMPVoid );
};

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /* SMPSTRING_H */



