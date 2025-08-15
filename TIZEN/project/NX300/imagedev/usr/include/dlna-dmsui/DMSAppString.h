/*
  * Samsung UPnP Framework ver 1.1
  * Copyright (c) 2008 TNR&D, Multimedia Lab, Samsung Electronics, Inc.
  * All right reserved.
  *
  * This software is the confidential and proprietary information
  * of Samsung Electronics, Inc. ("Confidential Information"). You
  * shall not disclose such Confidential Information and shall use
  * it only in accordance with the terms of the license agreement
  * you entered into with Samsung Electronics.
  */

/**
  * @file		DMSAppString.h
  * @brief		This file has defines and prototypes of string handling.
  * @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
  * @version	$1.0$
  */

#ifndef DMSAPPSTRING_H
#define DMSAPPSTRING_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Header files included */
#include	"SMPDataTypeUI.h"

#define DMSAppStringNotFound		-1

#ifndef TRUE
 #define	TRUE		1
#endif

#ifndef FALSE
 #define	FALSE		0
#endif

/**
  * @brief DMSAppString Class
  *
  * This class will be managing the string handling.
  */
class	DMSAppString
{
	/* Private member variables */
	private:

		SMPChar*		pBuffer;
		SMPSize		nStringLength;
		SMPSize		nBufferLength;
		
	/* Public member functions to handle the string operation. */
	public:
		/**
		  * DMSAppString Default Constructor.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString ( );

		/**
		  * DMSAppString Copy Constructor.
   		  *
    		  * @param	newString - DMSAppString Object to copy the data.
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString ( const DMSAppString *newString );

		/**
		  * DMSAppString Constructor to copy the string to pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to copy the string to pBuffer.
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString ( const SMPChar *pString );

		/**
		  * DMSAppString Constructor is used to allocate memory for the buffer based on the given buffer length.
   		  *
    		  * @param	nBufLen - SMPSize value to allocate memory for the buffer.
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString ( SMPSize nBufLen );

		/**
		  * DMSAppString Destructor.
   		  *
    		  * @param	None
    	   	  * @return 	None
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		~DMSAppString ( );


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
 		DMSAppString* GetSubString ( SMPInt nOffset, SMPInt nLength );

		SMPBool ShiftLeft(SMPInt offset);

		/**
		  * This function is used to copy the content from the passed DMSAppString object to this object.
   		  *
    		  * @param	newString - DMSAppString Object to copy the data.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Copy ( const DMSAppString *newString );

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
		  * This function is used to copy the content from the passed DMSAppString object to this object based on the given offset and length.
   		  *
    		  * @param	newString - DMSAppString Object to copy the data.
    		  *				nOffset - From which position of the newString->buffer to copy. If the offset is 0, then it will copy from the begining.
    		  *				nLength - Length of the character needs to copy.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Copy ( const DMSAppString *newString, SMPInt nOffset, SMPSize nLength );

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
		  * This function is used to concatenate the content from the passed DMSAppString object to this object.
   		  *
    		  * @param	newString - DMSAppString Object to add the data.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Add ( const DMSAppString *newString );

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
		  * This function is used to concatenate the content from the passed DMSAppString object to this object based on the given offset and length.
   		  *
    		  * @param	newString - DMSAppString Object to add the data.
    		  *				nOffset - From which position of the newString->buffer to add. If the offset is 0, then it will add from the begining.
    		  *				nLength - Length of the character needs to add.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Add ( const DMSAppString *newString, SMPInt nOffset, SMPSize nLength );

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
		  * This function is used to compare the content from the passed DMSAppString object to this object.
   		  *
    		  * @param	newString - DMSAppString Object to compare the data.
    	   	  * @return 	1. return value < 0, this < newString.
    	   	  *				2. return value = 0, this = newString.
    	   	  *				3. return value > 0, this > newString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 Compare ( const DMSAppString *newString );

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
		  * This function is used to compare the content from the passed DMSAppString object to this object based on the given offset and length.
   		  *
    		  * @param	newString - DMSAppString Object to compare the data.
    		  *				nOffset - From which position of the newString->buffer to compare. If the offset is 0, then it will compare from the begining.
    		  *				nLength - Length of the character needs to compare.
    	   	  * @return 	1. return value < 0, this < newString.
    	   	  *				2. return value = 0, this = newString.
    	   	  *				3. return value > 0, this > newString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 Compare ( const DMSAppString *newString, SMPInt nOffset, SMPSize nLength );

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
		  * This function is used to compare the content from the passed DMSAppString object to this object.
   		  *
    		  * @param	newString - DMSAppString Object to compare the data.
    	   	  * @return 	1. return value < 0, this < newString.
    	   	  *				2. return value = 0, this = newString.
    	   	  *				3. return value > 0, this > newString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 CompareI ( const DMSAppString *newString );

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
		  * This function is used to compare the content from the passed DMSAppString object to this object based on the given offset and length.
   		  *
    		  * @param	newString - DMSAppString Object to compare the data.
    		  *				nOffset - From which position of the newString->buffer to compare. If the offset is 0, then it will compare from the begining.
    		  *				nLength - Length of the character needs to compare.
    	   	  * @return 	1. return value < 0, this < newString.
    	   	  *				2. return value = 0, this = newString.
    	   	  *				3. return value > 0, this > newString.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt8 CompareI ( const DMSAppString *newString, SMPInt nOffset, SMPSize nLength );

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
		  * This function is used to find the content from the passed DMSAppString object in this object.
   		  *
    		  * @param	newString - DMSAppString Object to find the data.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt Find ( const DMSAppString *newString );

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
		  * This function is used to find the content from the passed DMSAppString object in this object based on the given offset and length.
   		  *
    		  * @param	newString - DMSAppString Object to find the data.
    		  *				nOffset - From which position of the newString->buffer to find. If the offset is 0, then it will find from the begining.
    		  *				nLength - Length of the character needs to find.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt Find ( const DMSAppString *newString, SMPInt nOffset, SMPSize nLength );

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
		  * This function is used to find the content from the passed DMSAppString object in this object.
   		  *
    		  * @param	newString - DMSAppString Object to find the data.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt FindI ( const DMSAppString *newString );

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
		  * This function is used to find the content from the passed DMSAppString object in this object based on the given offset and length.
   		  *
    		  * @param	newString - DMSAppString Object to find the data.
    		  *				nOffset - From which position of the newString->buffer to find. If the offset is 0, then it will find from the begining.
    		  *				nLength - Length of the character needs to find.
    	   	  * @return 	Located offset. Else return -1.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPInt FindI ( const DMSAppString *newString, SMPInt nOffset, SMPSize nLength );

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
		  * This function is used to insert the content from the passed DMSAppString object in this object based on the given offset.
   		  *
    		  * @param	newString - DMSAppString Object to insert the data.
    		  *				nOffset - From which position of the newString->buffer to insert. If the offset is 0, then it will insert in the begining.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Insert ( SMPInt nOffset, const DMSAppString *newString );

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
		  * This function is used to replace the content from the passed DMSAppString object in this object based on the given offset and length.
   		  *
    		  * @param	newString - DMSAppString Object to replace the data.
    		  *				nOffset - From which position of the newString->buffer to replace. If the offset is 0, then it will replace in the begining.
    		  *				nLength - Length of the character needs to replace.
    	   	  * @return 	TRUE or FALSE to indicate the error status.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		SMPBool Replace ( SMPInt nOffset, SMPSize nLength, const DMSAppString *newString );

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
#if 0
		/**
		  * This operator overloading function is used to copy the content from the passed DMSAppString object to this object.
   		  *
    		  * @param	newString - DMSAppString Object to copy the data.
    	   	  * @return 	Return pointer of the DMSAppString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
private:	DMSAppString& operator = ( const DMSAppString &newString );

		/**
		  * This operator overloading function is used to copy the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to copy the string to pBuffer.
    	   	  * @return 	Return pointer of the DMSAppString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString& operator = ( const SMPChar *pString );

		/**
		  * This operator overloading function is used to copy the SMPInt value to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to copy the string to pBuffer.
    	   	  * @return 	Return pointer of the DMSAppString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString& operator = ( const SMPInt nSrcIntValue );

		/**
		  * This operator overloading function is used to concatenate the content from the passed DMSAppString object to this object.
   		  *
    		  * @param	newString - DMSAppString Object to add the data.
    	   	  * @return 	Return pointer of the DMSAppString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString& operator + ( const DMSAppString &newString );

		/**
		  * This operator overloading function is used to concatenate the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to add the string to pBuffer.
    	   	  * @return 	Return pointer of the DMSAppString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString& operator + ( const SMPChar *pString );

		/**
		  * This operator overloading function is used to concatenate the content from the passed DMSAppString object to this object.
   		  *
    		  * @param	newString - DMSAppString Object to add the data.
    	   	  * @return 	Return pointer of the DMSAppString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString& operator += ( const DMSAppString &newString );

		/**
		  * This operator overloading function is used to concatenate the SMPChar string to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to add the string to pBuffer.
    	   	  * @return 	Return pointer of the DMSAppString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString& operator += ( const SMPChar *pString );

		/**
		  * This operator overloading function is used to concatenate the SMPInt value to this object pBuffer.
   		  *
    		  * @param	pString - SMPChar pointer to add the string to pBuffer.
    	   	  * @return 	Return pointer of the DMSAppString object.
    		  * @see		None
    		  * @remark	None
    		  *
		  */
		DMSAppString& operator += ( const SMPInt nSrcIntValue );
#endif
public:	SMPInt ConvertStringToInt ( SMPVoid );

        SMPBool ConvertUnsignedLongToString(SMPUint64 value);

		SMPBool ConvertIntToString ( SMPInt nSrcIntValue, SMPInt nSize );

		SMPUint  ConvertStringToLong ( SMPVoid );   //20121114 WAS : Cast Alters Value  
		SMPInt64 ConvertStringToInt64 (  ) ;
		
		//add by jaekyung on April 7th, 2012... NX can handle a movie file with 2G size over, so we have to use unsigned long instead of long(string -> ulong -> llong)
		SMPInt64 ConvertStringToLlong ( SMPVoid );
};

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif // DMSAPPSTRING_H




