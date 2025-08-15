/*
* Samsung UPnP Framework ver 1.1 developed by TNR&D, Multimedia Lab
* =========================================================
* Copyright
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information").  You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung.
*/

/**
* @file	SOAPAppGenerator.h
* @brief	This class help to make SOAP message
* @author	ChulSeung Kim (charles0.kim@samsung.com)
* @version	$1.0$
*/


#ifndef SOAPAPPMESSAGE_H
#define SOAPAPPMESSAGE_H

#include "SMPDataTypeUI.h"
#include "DMSAppHelper.h"

/**
* @brief	 SOAP message storage class
*
* This class help to store information related SOAP message
*/
class SOAPAppMessage
{

public :

	/**
	*    SOAPAppMessage Constructor
	*
	* @see
	* @remark	None
	*
	*/
	SOAPAppMessage();

	/**
	*    SOAPAppMessage Destructor
	*
	* @see
	* @remark	None
	*
	*/
	~SOAPAppMessage();


	/**
	*    Return current SOAP Body Length
	*
	* @return	int, SOAP body length(if NULL, will return -1)
	* @see
	* @remark	None
	*
	*/
	SMPInt GetBodyLength();

	/**
	*    Store SOAP Body
	*
	* @param      [in] const char* body, SOAP body message
	* @return	int, if success will return DLNA_SUCCESS.
	* @see
	* @remark	None
	*
	*/
	SMPInt SetSOAPBody(IN const DMSAppString* body);

	/**
	*    Return pointer of SOAP Body
	*
	* @return	const char*, SOAP body pointer
	* @see
	* @remark	None
	*
	*/
	const BufferPtr* ReadSOAPBody();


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

};

#endif // SOAPAPPMESSAGE_H

