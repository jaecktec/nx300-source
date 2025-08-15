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
 * @file	UPnPSOAPRequest.h
 * @brief 	This file has declarations for UPnPSOAPRequest Class.
 * @author	Hochul Shin ( darkblue@samsung.com )
 * @version	$1.0$ 
 */
 
/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef UPNPSOAPREQUEST_H
#define UPNPSOAPREQUEST_H

#include "HTTP.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// edward 2012.08.13 code fix for porting from D3 to linux
//class UPnPSOAPRequest : private SMPUncopyable
class UPnPSOAPRequest
{
public :

	/**
		* @brief	Default constructor for UPnPSOAPRequest Class.
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	UPnPSOAPRequest
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	UPnPSOAPRequest();

	/**
		* @brief	Constructor for UPnPSOAPRequest Class.
		*
		* @param	[in] strUPnPDeviceIP
		* @param	[in] nUPnPDevicePort
		*
		* @return 	None
		*
		* @ingroup	UPnPSOAPRequest
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	UPnPSOAPRequest(const SMPString *strUPnPDeviceIP, SMPInt nUPnPDevicePort);

	/**
		* @brief	Constructor for UPnPSOAPRequest Class.
		*
		* @param [in] strUPnPDeviceIP
		* @param [in] nUPnPDevicePort
		* @param [in] ServiecType
		* @param [in] ServiceVersion
		* @param [in] strSoapActionName
		*
		* @return 	None
		*
		* @ingroup	UPnPSOAPRequest
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	UPnPSOAPRequest(const SMPString *strUPnPDeviceIP, SMPInt nUPnPDevicePort, const SMPString *ServiceType, const SMPString *ServiceVersion,const SMPString *strSoapActionName);

	/**
		* @brief	Constructor for UPnPSOAPRequest Class.
		*
		* @param [in] strUPnPDeviceIP
		* @param [in] nUPnPDevicePort
		* @param [in] ServiecType
		* @param [in] ServiceVersion
		* @param [in] strSoapActionName
		* @param [in] strSoapBody
		*
		* @return 	None
		*
		* @ingroup	UPnPSOAPRequest
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	UPnPSOAPRequest(const SMPString *strUPnPDeviceIP, SMPInt nUPnPDevicePort, const SMPString *ServiecType, const SMPString *ServiceVersion,const SMPString *strSoapActionName, const SMPString* strSoapBody);

	/**
		* @brief	Destructor for UPnPSOAPRequest Class.
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	UPnPSOAPRequest
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	~UPnPSOAPRequest();

	/**
		* @brief	Getter of UPnPDeviceIP
		*
		* @param 	SMPVoid
		*
		* @return 	Returns IPAddress in string format
		*
		* @ingroup	UPnPSOAPRequest
		*
		* @caution It doesn't allocate the memory
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	const SMPString *getUPnPDeviceIP( SMPVoid );

	/**
		* @brief	Getter of UPnPDevicePort
		*
		* @param 	SMPVoid
		*
		* @return 	Returns port number
		*
		* @ingroup	UPnPSOAPRequest
		*
		* @caution It doesn't allocate the memory
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt getUPnPDevicePort( SMPVoid );

	/**
		* @brief	Getter of AbsolutePath
		*
		* @param 	SMPVoid
		*
		* @return 	Returns absolute path 
		*
		* @ingroup	UPnPSOAPRequest
		*
		* @caution It doesn't allocate the memory
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	const SMPString *getAbsolutePath( SMPVoid );

	/**
		* @brief	Getter of Host
		*
		* @param 	SMPVoid
		*
		* @return 	Returns Host information
		*
		* @ingroup	UPnPSOAPRequest
		*
		* @caution It doesn't allocate the memory
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	
	const SMPString *getHost( SMPVoid );

	/**
		* @brief	Getter of PathOfControlURL
		*
		* @param 	SMPVoid
		*
		* @return 	Returns Control URL Path
		*
		* @ingroup	UPnPSOAPRequest
		*
		* @caution It doesn't allocate the memory
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	const SMPString *getPathOfControlURL( SMPVoid );

	/**
		* @brief	Getter of ServiceType
		*
		* @param 	SMPVoid
		*
		* @return 	Returns Service Type
		*
		* @ingroup	UPnPSOAPRequest
		*
		* @caution It doesn't allocate the memory
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	const SMPString *getServiceType( SMPVoid );

	/**
		* @brief	Getter of ServiceVersion
		*
		* @param 	SMPVoid
		*
		* @return 	Returns Service Type
		*
		* @ingroup	UPnPSOAPRequest
		*
		* @caution It doesn't allocate the memory
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	const SMPString *getServiceVersion( SMPVoid );

	/**
		* @brief	Getter of SoapActionName
		*
		* @param 	SMPVoid
		*
		* @return 	Returns Soap Action Name
		*
		* @ingroup	UPnPSOAPRequest
		*
		* @caution It doesn't allocate the memory
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	const SMPString *getSoapActionName( SMPVoid );

	/**
		* @brief	Getter of SoapBody
		*
		* @param 	SMPVoid
		*
		* @return 	Returns Soap Body
		*
		* @ingroup	UPnPSOAPRequest
		*
		* @caution It doesn't allocate the memory
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	const SMPString *getSoapBody( SMPVoid );

	/**
		* @brief	Setter of UPnPDeviceIP
		*
		* @param 	[in] strUPnPDeviceIP
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid setUPnPDeviceIP(const SMPString *strUPnPDeviceIP);

	/**
		* @brief	Setter of UPnPDevicePort
		*
		* @param 	[in] nUPnPDevicePort
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid setUPnPDevicePort(SMPInt    nUPnPDevicePort);

	/**
		* @brief	Setter of AbsolutePath
		*
		* @param 	[in] strAbsolutePath
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid setAbsolutePath(const SMPString *strAbsolutePath);

	/**
		* @brief	Setter of AbsolutePath
		*
		* @param 	[in] strDeviceDescriptionLocation
		* @param 	[in] strBaseURL
		* @param 	[in] strControlbaseURL		
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid setAbsolutePath(const SMPString *strDeviceDescriptionLocation, const SMPString * strBaseURL, const SMPString* strControlbaseURL);

	/**
		* @brief	Setter of ServiceType
		*
		* @param 	[in] strServiceType
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid setServiceType(const SMPString *strServiceType);

	/**
		* @brief	Setter of ServiceVersion
		*
		* @param 	[in] strServiceVersion
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid setServiceVersion(const SMPString *strServiceVersion);

	/**
		* @brief	Setter of SoapActionName
		*
		* @param 	[in] strSoapActionName
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid setSoapActionName(const SMPString *strSoapActionName);

	/**
		* @brief	Setter of SoapBody
		*
		* @param 	[in] strSoapBody
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid setSoapBody(const SMPString *strSoapBody);


private :

	SMPString *UPnPDeviceIP;

	SMPInt	UPnPDevicePort;

	SMPString *AbsolutePath;

	SMPString *Host;

	SMPString *PathOfControlURL;

	SMPString* SoapServiceType;

	SMPString* ServiceVersion;

	SMPString *SoapActionName;

	SMPString *SoapBody;

};


#endif //UPNPSOAPREQUEST_H

