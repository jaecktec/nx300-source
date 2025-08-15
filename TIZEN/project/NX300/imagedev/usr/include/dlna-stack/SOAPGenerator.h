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
* @file		SOAPGenerator.h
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

#ifndef SOAPGENERATOR_H
#define SOAPGENERATOR_H

// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


class SMPList;
class SOAPMessage;

/**
* @brief	 SOAP message generator
*
* This class help to make SOAP message
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class SOAPGenerator : private SMPUncopyable
class SOAPGenerator
{

public :

	/**
		*  Return SOAPGenerator Instance.
		*
		* @param	SMPVoid
		*
		* @return 	Returns instance of SOAPGenerator object 
		*
		* @ingroup	SOAPGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SOAPGenerator* GetInstance( SMPVoid );
	
	/**
		*  Destroys SOAPGenerator Instance.
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	SOAPGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	static SMPVoid DestroyInstance( SMPVoid );

public :

	/**
		*  Generate SOAP Body
		*
		* @param	[in] SMPString* pServiceType, ServiceType Name
		* @param	[in] SMPString* pActionName, Action Name
		* @param	[in] DLNAList* pArgOut, OUT argument list
		* @param	[out] SOAPMessage* pSoapMsg, Response SOAP body
		*
		* @return 	SMPInt, If success, CORE_SUCCESS will return otherwise CORE_FAILED or etc will return.
		*
		* @ingroup	SOAPGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt GenerateSOAPBody(IN SMPString* pServiceType,
		IN SMPString* pActionName,
		IN SMPList* pArgOut,
		OUT SOAPMessage* pSoapMsg);

	/**
		*  Generate Error SOAP Body
		*
		* @param	[in] int errorCode, Error code
		* @param    [out] SOAPMessage* soapMsg, Error response SOAP body
		*
		* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
		*
		* @ingroup	SOAPGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt GenerateErrorSOAPBody(IN SMPInt errorCode,
		OUT SOAPMessage* soapMsg);

private :

	/**
		*  Default construcotr for SOAPGenerator
		*
		* @param	None
		*
		* @return	None
		*
		* @ingroup	SOAPGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SOAPGenerator();

	/**
		*  Destructor for SOAPGenerator
		*
		* @param	None
		*
		* @return	None
		*
		* @ingroup	SOAPGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	~SOAPGenerator();

private :

	/**
	*    SOAPGenerator instance
	*
	* @see
	* @remark	None
	*
	*/
	static SOAPGenerator* mpSOAPGenerator;

// 2012.11.09	edward	format string 을 변수에서 상수 문자열로 변경
//	SMPString* gSOAPErrorBody;
};
#endif // SOAPGENERATOR_H

