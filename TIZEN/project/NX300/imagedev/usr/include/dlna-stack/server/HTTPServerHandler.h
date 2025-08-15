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
* @file		EmbeddedXmlParser.h
* @brief		This file contains the declarations for the class EmXmlParser
* @author	Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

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
* you entered SMPInto with Samsung.
*/

/**
* @file		HTTPServerHandler.h
* @brief	This file has declarations for HTTPServerHandler class.
* @author	Hochul Shin (darkblue@samsung.com)
* @version	$1.0$
*/


#ifndef HTTPServerHandler_H
#define HTTPServerHandler_H

#include "SMPType.h"
#include "SMPString.h"
#include "HTTPInfo.h"
#include "ProfileServerCallback.h"
#include "Generic.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


/**
the type definition of an SMPServerHandler's ID
*/
typedef SMPUint64 SMPServerHandlerID;

#define INVALID_HANDLERID 0

typedef enum enum_ServerHandlerType
{
	SERVER_HANDLER_TYPE_INVALID = -1,
	SERVER_HANDLER_TYPE_HTTPTSERVER = 0,
	SERVER_HANDLER_TYPE_HTTPUSERVER,
	SERVER_HANDLER_TYPE_HTTPMSERVER,
} eSMPServerHandlerType;


/**
	HTTPServerHandler
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPServerHandler   : private SMPUncopyable
class HTTPServerHandler
{

private :

	/**
	The type of HTTPServerHandler
	*/
	eSMPServerHandlerType Type;

	/**
	ID will be generated when a handler registered.
	The profile get a ID for each handler and when terminatation time, the profile removed the handler by the ID.
	*/
	SMPServerHandlerID nID;

	/**
	Handler function of profiles.
	*/
	ProfileServerCallback*	pCallback;

	/**
	Description for a handler
	*/
	SMPString* Description;

	/**
	This value is used at HTTPUServer and HTTPMUServer to check what is proper handler for a packet.
	ex) URL, "ssdp:alive", "ssdp:byebye"
	*/
	SMPString* KeyWord;

public:

	/**
		* @brief	The default constrcutor for HTTPServerHandler
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPServerHandler();

	/**
		* @brief	The constrcutor for HTTPServerHandler
		*
		* @param 	[in] p_nRangeStart the RangeStart for streaming the content
		* @param 	[in] keyWord the keyword to be used to identify the handler
		*			For example,
		*			In the case of TCP, a Keyword is "URL" following the base URL.
		*			In the case of UDP, a keyword is a particular string in UPnP UDP or multicast packet such as "byebye" or "alive".
		* @param 	p_pCallback the callback in the profile
		* @param 	p_pszDescription the description about the handler
		*
		* @return 	None
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPServerHandler( INCONST SMPString* p_keyWord, IN ProfileServerCallback* p_pCallback, INCONST SMPString* p_pszDescription);

	/**
		* @brief	Destructor for HTTPServerHandler
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	~HTTPServerHandler();

public :

	/**
		* @brief	Get the Server handler Type
		*
		* @param	SMPVoid
		*
		* @return 	The Server handler Type
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	eSMPServerHandlerType GetType( SMPVoid ) const;

	/**
		* @brief	Set the Server handler Type
		*
		* @param	[in] p_type the Server handler Type
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetType(INCONST eSMPServerHandlerType p_type);

	/**
		* @brief	Get the Server handler ID
		*
		* @param	SMPVoid
		*
		* @return 	The Server handler ID
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPServerHandlerID GetID( SMPVoid ) const;

	/**
		* @brief	Set the Server handler ID
		*
		* @param	[in] p_nRangeStart the RangeStart for streaming the content
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetID(INCONST SMPServerHandlerID p_nID);

	/**
		* @brief	Get the callback in the profile
		*
		* @param	SMPVoid
		*
		* @return 	the callback in the profile
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	ProfileServerCallback* GetCallback( SMPVoid ) const;

	/**
		* @brief	Set the callback in the profile
		*
		* @param	[in] p_pCallback the callback in the profile
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetCallback(IN ProfileServerCallback* p_pCallback);

	/**
		* @brief	Get the description about the handler
		*
		* @param	SMPVoid
		*
		* @return 	the description about the handler
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* ReadDescription( SMPVoid ) const;

	/**
		* @brief	Set the description about the handler
		*
		* @param	[in] p_pszDescription the description about the handler
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid StoreDescription(INCONST SMPString* p_pszDescription);

	/**
		* @brief	Get the keyword to be used to identify the handler.
		*			For example,
		*			In the case of TCP, a Keyword is "URL" following the base URL.
		*			In the case of UDP, a keyword is a particular string in UPnP UDP or multicast packet such as "byebye" or "alive".
		*			 ex) "URL", "ssdp:alive", "ssdp:byebye"
		*
		* @param	SMPVoid
		*
		* @return 	the keyword to be used to identify the handler
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* ReadKeyWord( SMPVoid ) const;

	/**
		* @brief	Set the keyword to be used to identify the handler
		*			For example,
		*			In the case of TCP, a Keyword is "URL" following the base URL.
		*			In the case of UDP, a keyword is a particular string in UPnP UDP or multicast packet such as "byebye" or "alive".
		*				
		* @param	[in] keyWord the keyword to be used to identify the handler
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPServerHandler
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid StoreKeyWord(INCONST SMPString* p_keyWord);

};


#endif //HTTPServerHandler_H

