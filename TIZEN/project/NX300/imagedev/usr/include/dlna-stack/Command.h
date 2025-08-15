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
* @file		Command.h
* @brief		This file has the class to hold the UI commands.
* @author	Saravanan SG
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef Command_H
#define Command_H

#include "CoreErrorCode.h"
#include "SMPType.h"

/**
* @brief This class holds the UI commands
*/
class Command  
{

public :
	/**
	 * @brief Command
	 *		Constructor
	 *
	 * @param      [in]  st - Service Type
	 * @param      [in]  subtype - Sub Type
	 * @param      [out] None
	 * @return	 none
	 * @see
	 * @remark	   None
	 */
    Command(SMPInt st, SMPInt subtype);

	/**
	 * @brief ~Command
	 *		destructor
	 *
	 * @param      [in]  none
	 * @param      [out] None
	 * @return	 none
	 * @see
	 * @remark	   None
	 */
    ~Command();

	/**
	 * @brief GetData
	 *		To get the data stored with is class
	 *
	 * @param      [in]  none
	 * @param      [out] None
	 * @return	 void* - Data which is stored with this instance
	 * @see
	 * @remark	   None
	 */
	void* GetData( ) ;

	/**
	 * @brief SetData
	 *		To Set the Data to this instance
	 *
	 * @param      [in]  pData - data which has to be stored
	 * @param      [out] None
	 * @return	 CORE_ERROR_CODE - status
	 * @see
	 * @remark	   None
	 */
	CORE_ERROR_CODE SetData( void* pData ) ;

	/**
	 * @brief GetServiceType
	 *		To Get the service type
	 *
	 * @param      [in]  none
	 * @param      [out] None
	 * @return	 int - Service type
	 * @see
	 * @remark	   None
	 */
	SMPInt GetServiceType() ;

	/**
	 * @brief GetSubType
	 *		To Get the Sub Type
	 *
	 * @param      [in]  none
	 * @param      [out] None
	 * @return	 int - Sub type
	 * @see
	 * @remark	   None
	 */
	SMPInt GetSubType() ;

private:

	/**
	 * @brief miServiceType To hold the service type
	 */
	SMPInt miServiceType;

	/**
	 * @brief miSubType To hold the service's sub type
	 */
	SMPInt miSubType;

	/**
	 * @brief mpData To hold the data
	 */
	void* mpData ;

};

#endif // Command_H


