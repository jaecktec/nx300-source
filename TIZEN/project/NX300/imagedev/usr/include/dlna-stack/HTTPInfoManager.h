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
* @file		HTTPInfoManager.h
* @brief		
* @author	Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef HTTPInfoManager_H
#define HTTPInfoManager_H


#include "HTTPInfo.h"
#include "SMPList.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


/*
This class manages HTTPInfo.When the solution shuts down, HTTPInfoManager releases all remaining HTTPInfo objects.
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPInfoManager : private SMPUncopyable
class HTTPInfoManager
{


public :
	/*
	* As a singleton pattern, use this method to get the object of this class.
	@return the unique object of this class.
	*/
	static HTTPInfoManager * getInstance( SMPVoid );

	/*
	To destroy the unique object of this class
	*/
	static void destroyInstance( SMPVoid );

	/**
	*    add a HTTPInfo
	*
	* @param      [in] pHTTPInfo : HTTPInfo
	* @see HTTPInfo
	*/
	void addHTTPInfo(HTTPInfo *pHTTPInfo);

	/**
	*    remove a HTTPInfo
	*
	@param      [in] pHTTPInfo
	@see HTTPInfo
	*/
	void removeHTTPInfo(IN HTTPInfo *pHTTPInfo);



	////    Additional operations    ////
private :


	////    Attributes    ////
private :

	static HTTPInfoManager * _instance;

	SMPList *pHTTPInfoList;

	/*
	a constructor of HTTPInfoManager
	*/
	HTTPInfoManager();

	/*
	a destructor of HTTPInfoManager
	*/
	~HTTPInfoManager();

	/**
	*    remove all HTTPInfo
	*
	@see HTTPInfo
	*/
	void _removeAllHTTPInfo( SMPVoid );

};


#endif

