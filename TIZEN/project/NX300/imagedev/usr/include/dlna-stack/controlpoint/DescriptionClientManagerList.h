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
* @file		DescriptionClientManagerList.h
* @brief		This file implements the description client request to get the device and service descriptions.
* @author	hochul shin ( darkblue@samsung.com ) 
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef DescriptionClientManagerList_H
#define DescriptionClientManagerList_H

#include "DescriptionClientManager.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// edward 2012.08.13 code fix for porting from D3 to linux
//class DescriptionClientManagerList  : private SMPUncopyable
class DescriptionClientManagerList
{
public:

	/**
		* This is a default constructor for DescriptionClientManagerList
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	DescriptionClientManagerList
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/	
	DescriptionClientManagerList();

	/**
		* This is a destructor for DescriptionClientManagerList class
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	DescriptionClientManagerList
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/	
	
	~DescriptionClientManagerList();

	/**
		* This function adds the DescriptionClientManager object in the DescriptionClientManager List
		*
		* @param	Pointer to DescriptionClientManager
		*
		* @return 	SMPVoid
		*
		* @ingroup	DescriptionClientManagerList
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid Add(DescriptionClientManager *);

	/**
		* This function removes the DescriptionClientManager object
		*
		* @param	Pointer to DescriptionClientManager
		*
		* @return 	SMPVoid
		*
		* @ingroup	DescriptionClientManagerList
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid Remove(DescriptionClientManager *);

	/**
		* This function finds the description client manager object from description client manager list by UDN info
		*
		* @param	[IN] Device UDN 
		*
		* @return 	Pointer to DescriptionClientManager object
		*
		* @ingroup	DescriptionClientManagerList
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	DescriptionClientManager *Find(SMPString *deviceUDN);

	/**
		* This function finds the description client manager object from description client manager list by URL info
		*
		* @param	[IN] URL info
		*
		* @return 	Pointer to DescriptionClientManager object
		*
		* @ingroup	DescriptionClientManagerList
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	DescriptionClientManager* FindbyURL(SMPString *URL);	

	/**
		* This function frees the description client manager list object
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	DescriptionClientManagerList
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid RemoveAll(SMPVoid);

private:

	/** devices */
	SMPList* CManagers; 
	
};

#endif //DescriptionClientManagerList_H

