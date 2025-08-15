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
* @file		RenderersProtocolStorage.h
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


#ifndef RenderersProtocolStorage_H
#define RenderersProtocolStorage_H

/* Header files included */
#include "RendererProtocolList.h"
#include "SMPList.h"
#include "SMPUncopyable.h"



class RenderersProtocolStorage : private SMPUncopyable
{
	/* Private member variables */
private:
	SMPList *pRendererProtocolLists;

	static RenderersProtocolStorage*	mpRendererProtocolStorage;

	/* Private member function */
private :

	RenderersProtocolStorage();

	~RenderersProtocolStorage();

	SMPInt addRendererProtocolList ( RendererProtocolList* pList );

	/* Public member functions to perform the operation. */
public :

	static RenderersProtocolStorage* GetInstance ( void );

	static void DestroyInstance (void );

	SMPInt deleteRendererProtocolList  ( SMPChar* pszUDN );

	void storeRendererProtocolInfo(SMPChar * szProtocolInfos, SMPChar *DmrUdn);

	RendererProtocolList* getRendererProtocolList ( SMPString* pszUDN );
};

#endif /* RenderersProtocolStorage_H */

