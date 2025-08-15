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


#ifndef SOAPAPPGENERATOR_H
#define SOAPAPPGENERATOR_H


class DMSCDSList;
class SOAPAppMessage;

/**
* @brief	 SOAP message generator
*
* This class help to make SOAP message
*/
class SOAPAppGenerator
{

public :

	/**
	*    Return SOAPAppGenerator Instance.
	*
	* @see
	* @remark	None
	*
	*/
	static SOAPAppGenerator* GetInstance();
	
	/**
	*    Delete SOAPAppGenerator Instance.
	*
	* @see
	* @remark	None
	*
	*/
	static void DestroyInstance();

public :

	/**
	*    Generate SOAP Body
	*
	* @param      [in] DMSAppString* pServiceType, ServiceType Name
	* @param      [in] DMSAppString* pActionName, Action Name
	* @param      [in] DLNAList* pArgOut, OUT argument list
	* @param      [out] SOAPAppMessage* pSoapMsg, Response SOAP body
	* @return	SMPInt, If success, DMSAPP_SUCCESS will return otherwise DMSAPP_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt GenerateSOAPBody(IN DMSAppString* pServiceType,
		IN DMSAppString* pActionName,
		IN DMSCDSList* pArgOut,
		OUT SOAPAppMessage* pSoapMsg);


	/**
	*    Generate Error SOAP Body
	*
	* @param      [in] int errorCode, Error code
	* @param      [out] SOAPAppMessage* soapMsg, Error response SOAP body
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt GenerateErrorSOAPBody(IN SMPInt errorCode,
		IN DMSAppString* pServiceName, 
		OUT SOAPAppMessage* soapMsg);

private :

	/**
	*    SOAPAppGenerator Constructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
	SOAPAppGenerator();

	/**
	*    SOAPAppGenerator Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
	~SOAPAppGenerator();

private :

	/**
	*    SOAPAppGenerator instance
	*
	* @see
	* @remark	None
	*
	*/
	static SOAPAppGenerator* mpSOAPGenerator;

	DMSAppString* gSOAPErrorBody;
};

#endif //SOAPAPPGENERATOR_H

