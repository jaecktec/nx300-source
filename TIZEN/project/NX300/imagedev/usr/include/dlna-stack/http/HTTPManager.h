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
* @file		HTTPManager.h
* @brief		This file has the declarations for HTTPManager class
* @author	Hochul shin ( darkblue@samsung.com ) 
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPManager_H
#define HTTPManager_H


#include "HTTP.h"
#include "HTTPDatalink.h"
#include "HTTPData.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


/*
This class manages HTTPData for every sockets.
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPManager   : private SMPUncopyable
class HTTPManager
{

public :
	/*
	* As a singleton pattern, use this method to get the object of this class.
	@return the unique object of this class.
	*/
    static HTTPManager * getInstance( SMPVoid );

	/*
	To destroy the unique object of this class
	*/
	static void DestroyInstance( SMPVoid );

	/**
	*    add a HTTPDatalink
	*
	* @param      [in] dataLink : HTTPDatalink for each socket
	* @see HTTPDatalink
	*/
	void addHTTPDatalink(IN HTTPDatalink *dataLink);

	/**
	*    find a HTTPData
	*
	@param      [in] hsd :  socket id
	@return HTTPData*, if fail - NULL
	@see HTTPDatalink
	*/
	HTTPData *findHTTPData(IN HSMPSocket hsd);

	/**
	*    find a HTTPData
	*
	@param      [in] ipAddr :  ip,
	@param      [in] nPort :  Port
	@return HTTPData*, if fail - NULL
	@see HTTPDatalink
	*/
	HTTPData * findHTTPData(IN stSMPAddress ipAddr, IN SMPPort nPort);

	/**
	*    remove a HTTPDatalink
	*
	@param      [in] dataLink
	@see HTTPDatalink
	*/
	void removeHTTPDatalink(IN HTTPDatalink *dataLink);

	/**
	*    remove a HTTPDatalink
	*
	@param      [in] hdata - HTTPData
	@see HTTPData
	*/
	void removeHTTPDatalinkbyHTTPDATA(IN HTTPData *hdata);

	/**
	*    remove a HTTPDatalink
	*
	@param      [in] hsd - socketid
	@see HTTPData
	*/
	void removeHTTPDatalinkbyHSocket(IN HSMPSocket hsd);


	/**
	*    remove all HTTPDatalinks
	*
	@see HTTPData
	*/
	void removeAllHTTPDatalink( SMPVoid );

////    Additional operations    ////
private :


////    Attributes    ////
private :

    static HTTPManager * _instance;
	SMPInt DatalinkNum;
	SMPInt DataInfoNum;

    HTTPDatalink * DatalinkHead;		//## attribute DatalinkHead

    HTTPDatalink * DatalinkTail;		//## attribute DatalinkTail


	/*
	a constructor of HTTPManager
	*/
	HTTPManager();

	/*
	a destructor of HTTPManager
	*/
	~HTTPManager();
};


#endif

