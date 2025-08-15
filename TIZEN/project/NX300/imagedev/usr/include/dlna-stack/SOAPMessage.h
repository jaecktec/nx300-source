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
* @file	SOAPMessage.h
* @brief	This class help to make SOAP message
* @author	ChulSeung Kim (charles0.kim@samsung.com)
* @version	$1.0$
*/


/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef SOAPMESSAGE_H
#define SOAPMESSAGE_H


/**
* @brief	 SOAP message storage class
*
* This class help to store information related SOAP message
*/
class SOAPMessage
{

public:

	/**
		*  SOAPMessage Constructor
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	SOAPMessage
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SOAPMessage();

	/**
		*  SOAPMessage Destructor
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	SOAPMessage
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	~SOAPMessage();

	/**
		*  Return current SOAP Body Length
		*
		* @param	SMPVoid
		*
		* @return 	int, SOAP body length(if NULL, will return -1)
		*
		* @ingroup	SOAPMessage
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt GetBodyLength( SMPVoid );

	/**
		*  Store SOAP Body
		*
		* @param	[in] Soap Body
		*
		* @return 	Returns CORE_SUCCESS in case of success, error otherwise.
		*
		* @ingroup	SOAPMessage
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt SetSOAPBody(IN const SMPString* body);

	/**
		*  Return pointer of SOAP Body
		*
		* @param	SMPVoid
		*
		* @return 	Returns const char*, SOAP body pointer
		*
		* @ingroup	SOAPMessage
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	const BufferPtr* ReadSOAPBody( SMPVoid );


private :


	/**
	*    Storage of SOAP body
	*
	* @see
	* @remark	None
	*
	*/
	BufferPtr* mpszSOAPBody;

	SMPInt mnSOAPBodyLength;


	BufferPtr* gSOAPBodyTagHead;

	BufferPtr* gSOAPBodyTagTail;

	SMPInt nSOAPBodyTagHead;

	SMPInt nSOAPBodyTagTail;
	
	// NOTE: Added to support QueryStateVariable feature
	BufferPtr* gSOAPQueryBodyTagHead;
	
	SMPInt nSOAPQueryBodyTagHead;

};
#endif // SOAPMESSAGE_H

