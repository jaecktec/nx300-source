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
* @file		HTTPServerPacketHandlerManager.h
* @brief		This file has declarations for HTTPServerPacketHandlerManager class.
* @author	Hochul Shin (darkblue@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPServerPacketHandlerManager_H
#define HTTPServerPacketHandlerManager_H

#include "HTTPServerPacketHandler.h"
#include "SMPList.h"
#include "BasicPAL.h"
#include "SMPUncopyable.h"

/**
	HTTPServerPacketHandlerManager
*/
class HTTPServerPacketHandlerManager   : private SMPUncopyable
{

private:

	static HTTPServerPacketHandlerManager * _instance;

	/**
		* @brief	The default constrcutor for HTTPServerPacketHandlerManager
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	HTTPServerPacketHandlerManager();

	/**
		* @brief	The destrcutor for HTTPServerPacketHandlerManager
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	~HTTPServerPacketHandlerManager();

public :

	/**
		* @brief	Create or Obtain the HTTPServerPacketHandlerManager instance
		*
		* @param	None
		*
		* @return 	Returns unique instance of HTTPServerPacketHandlerManager object
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	static HTTPServerPacketHandlerManager * GetInstance( SMPVoid );

	/**
		* @brief	Destroy the HTTPServerPacketHandlerManager instance
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	static SMPVoid DestroyInstance( SMPVoid );

private :

	SMPServerHandlerID nHTTPTID;		

	SMPServerHandlerID nHTTPUID;		

	// To Store the HTTPHandler as a list for HTTPTServer.
	SMPList* pHTTPTServerHandlerList;		

	// To Store the HTTPHandler as a list for HTTPUServer and HTTPMServer.
	SMPList* pHTTPUServerHandlerList;	

public :

	/**
		* @brief	This function adds the server handler into the list. 
		*
		* @param 	pHttpServerPacketHandler HTTPServerPacketHandler structure variable is having Server handler callback, handler type, SMPServerHandlerID, Filter and description.
		* @param 	eType type of handler.
		*			 below enum must be export in CnC header file.
		*			 typedef enum enum_ServerHandlerType
		*			 {
		*			 	SERVER_HANDLER_TYPE_HTTPSERVER,
		*				 SERVER_HANDLER_TYPE_HTTPUSERVER,
		*				 SERVER_HANDLER_TYPE_HTTPMUSERVER,
		*			 } eSMPServerHandlerType
		*
		* @return 	Server Handler ID
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPServerHandlerID AddServerHandler(HTTPServerPacketHandler* pHTTPServerPacketHandler);
	
	/**
		* @brief	This function finds the Server handler and returns.
		*
		* @param 	[in]nID - Handler ID
		*
		* @return 	Returns pointer to HTTPServerPacketHandler
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/	

	HTTPServerPacketHandler* FindServerHandler(INCONST SMPServerHandlerID nID);

	/**
		* @brief	This function removes the Server handler from the list.
		*
		* @param	[in] nID Socket handle of the Server
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid RemoveServerHandler(INCONST SMPServerHandlerID nID);

	/**
		* @brief	This function invokes the Server handler from the list.
		*
		* @param	[in] Keyword
		* @param	[in] Server Handler Type
		* @param	[in] Pointer to Http Info structure		
		*
		* @return 	SMPBool
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPBool InvokeServerHandler(INCONST SMPString* keyword,  INCONST eSMPServerHandlerType eType, HTTPInfo* phttpInfo);


private:

	/**
		* @brief	This function invokes the Server handler by URL
		*
		* @param	[in] pHandlerList - pointer to handler list
		* @param	[in] URL
		* @param	[in] Pointer to Http Info structure		
		*
		* @return 	SMPBool
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPBool _InvokeServerHandlerByURLMA(SMPList *pHandlerList, SMPString* strURL, HTTPInfo * phttpInfo);

	/**
		* @brief	This function invokes the Server handler by Keyword
		*
		* @param	[in] Handler List
		* @param	[in] Header
		* @param	[in] Server Handler Type
		* @param	[in] Pointer to Http Info structure		
		*
		* @return 	SMPBool
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPBool _InvokeServerHandlerByKeywordMA(SMPList *pHandlerList, SMPString* header,  INCONST eSMPServerHandlerType eType, HTTPInfo * phttpInfo);

	/**
		* @brief	Push handler into the list 
		*
		* @param   	[in] Pointer to Handler List 
		* @param    [in] Pointer to Http Server Handler 
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid _PushHandlerInList(SMPList *pHandlerList, HTTPServerPacketHandler *pHTTPServerPacketHandler);

	/**
		* @brief    Pop handler from the list 
		*
		* @param    [in] pHandlerList 
		* @param    [in] pHttpServerHandler 
		*
		* @return 	SMPVoid
		*
		* @see 		HTTPServerHandler
		* @see 		_AddHandlerInList
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode	
		*/

	SMPVoid _PopHandlerFromList(SMPList *pHandlerList, HTTPServerPacketHandler *pHTTPServerPacketHandler);

	/**
		* @brief   Find handler in the list 
		*
		* @param   [in] pHandlerList 
		* @param   [in] pID  SMPServerHandlerID
		*
		* @return 	The reference of HTTPServerHandler
		*
		* @see 		HTTPServerHandler
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode	
		*/
		
	HTTPServerPacketHandler * _FindHandlerFromListByID(SMPList *pHandlerList, SMPServerHandlerID pID) const ;

	/**
		* @brief   	GenerateURL for TCP HTTPhandlers
		*
		* @param	[in] Server Handler ID
		*
		* @return	URL
		*
		* @see 		HTTPServerHandler
		*
		* @ingroup	HTTPServerPacketHandlerManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode	
		*/
		
	SMPString *_GenerateURLMA(SMPServerHandlerID uID);

};


#endif //HTTPServerPacketHandlerManager_H


