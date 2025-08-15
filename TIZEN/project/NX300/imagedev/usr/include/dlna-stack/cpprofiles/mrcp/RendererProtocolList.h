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
* @file		RendererProtocolList.h
* @brief		
* @author	Hochul Shin(darkblue@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef RENDERERPROTOCOLLIST_H
#define RENDERERPROTOCOLLIST_H

/* Header files included */
#include "SMPList.h"
#include "SMPString.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// struct to start HTTP server
typedef struct st_ProtoInfo 
{
	SMPString *strProtocolInfo1;
	SMPString *strProtocolInfo2;
	SMPString *strProtocolInfo3;
	SMPString *strProtocolInfo4;
} ProtoInfo;

/**
* @brief Renderer Protocol List Class
*
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class RendererProtocolList: private SMPUncopyable
class RendererProtocolList
{
	/* Private member variables */
private:
	SMPList*				pProtocolList;

	SMPString*			dmrUDN;

public :
	/* Private member function */

	/**
	* RendererProtocol List Constructor.\n
	*
	* Create DLNAList class object to store the Renderer Protocol objects.\n
	*
	* @param	None
	* @return 	None
	* @see		None
	* @remark	None
	*
	*/
	RendererProtocolList(const SMPString *dmrUDN);

	/**
	* RendererProtocol List Destructor.\n
	*
	* @param	None
	* @return 	None
	* @see		None
	* @remark	None
	*
	*/
	~RendererProtocolList();

	/* Public member functions to perform the operation. */


	SMPInt AddProtocolInfo ( ProtoInfo *pProto );

	/*
	if found the matched item, return 1, otherwise -1
	*/
	SMPInt matchProtocolInfo( SMPString* transportInfo, SMPString* mimetype);


	SMPString* getDmrUDN();
	SMPList* GetProtocolList();

private:

	void _setDmrUDN(const SMPString* dmrUDN);
};

#endif /* RENDERERPROTOCOLLIST_H */

