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
* @file		CommandManager.h
* @brief		This file has command manager class related functionality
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


#ifndef CommandManager_H 
#define CommandManager_H 

#include "HTTPInfo.h"
#include "SMPList.h"
#include "Command.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"

/*
This class manages Command
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class CommandManager : private SMPUncopyable
class CommandManager
{
public:
	
	/**
		* As a singleton pattern, use this method to get the object of this class.
		*
		* @param	SMPVoid
		*
		* @return 	The unique object of this class.
		*
		* @ingroup	CommandManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*	CommandManager::GetInstance()->addCommand(this);
		*
		* @endcode
		*/
	static CommandManager * GetInstance( SMPVoid );

	/**
		* To destroy the unique object of this class
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	CommandManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	static SMPVoid DestroyInstance( SMPVoid );

	/**
		* Add a Command
		*
		* @param	[in] Pointer to the command object
		*
		* @return 	SMPVoid
		*
		* @ingroup	CommandManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*	CommandManager::GetInstance()->addCommand(this);
		*
		* @endcode
		*/
	SMPVoid addCommand(IN Command *pCommand);

	/**
		* Remove a Command
		*
		* @param	[in] Pointer to the command object
		*
		* @return 	SMPVoid
		*
		* @ingroup	CommandManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*	CommandManager::GetInstance()->removeCommand(this);
		*
		* @endcode
		*/
	SMPVoid removeCommand(IN Command *pCommand);

private:

	static CommandManager *_GlobalInstanceOfCommandManager;	

	SMPList *pCommandList;

	/**
		* Default constructor of CommandManager
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	CommandManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	CommandManager();

	/**
		* Destructor of CommandManager
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	CommandManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	~CommandManager();

	/**
		* Remove all Commands from the list
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	CommandManager
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	SMPVoid _removeAllCommands( SMPVoid );

};

#endif // CommandManager_H

