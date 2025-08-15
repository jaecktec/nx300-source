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
* you entered into with Samsung.
*/

/**
* @file	ContentsEnumerator.h
* @brief	Wrapper of Contents DB or Directory. provide contents to Contents Manager class.
* @author	Bharadwaj J ( bharadwaj.j@samsung.com)
* @version	$1.0$
*/

#ifndef CONTENTSENUMERATOR_H
#define CONTENTSENUMERATOR_H


#include "ContentsEnumeratorArgument.h"
#include "CDSTreeManager.h"

/**
* @brief Enumerate Contents from multimedia DB or directory.
*
* This class help to get contents list from DB or specific directory.
* In SHP, this class get contents from Media Explorer service.
*/
class ContentsEnumerator 
{

public :
	ContentsEnumerator(){
		pCEEL  = NULL;
	} 
	virtual ~ContentsEnumerator(){} 

	virtual SMPVoid SetContainerID(DMSAppString pContainerID) = 0;

	virtual DMSAppString* GetContainerIDMA() = 0;

	virtual SMPVoid GetContents(SMPUint nActionID,DMSAppString* pContainerID,SMPUint nStartIdx,SMPUint nCount,SMPBool bIncludeMetadata) = 0;

	virtual SMPInt GetTotalMatches(SMPUint nActionID,DMSAppString* pContainerID)	 = 0;

	virtual DMSCDSList* GetSubContainerList ( DMSAppString* pBaseContainerID ) = 0; // TODO : define clearly

	virtual SMPVoid CreateContent(SMPUint nActionID,DMSAppString* pPhysicalFullPath,DMSAppString* pContainerID,DMSAppString* pContentID,ContentsEnumeratorArgument* pCEA) = 0;  // TODO : define clearly

	virtual SMPVoid ModifyEventReceived ( SMP_CDSEVENT_TYPE eType, DMSCDSList * pContainerIDList ) = 0; // TODO : define clearly

	virtual SMPVoid GetContent(SMPUint nActionID,DMSAppString* pContainerID,DMSAppString* pContentID,SMPBool bIncludeMetadata)= 0; // TODO : define clearly

	virtual SMPVoid DestroyContent(SMPUint nActionID,DMSAppString* pContainerID,DMSAppString* pContentID) = 0; // TODO : define clearly

	virtual SMPVoid ReserveNewContentID(SMPUint nActionID, ContentsEnumeratorArgument* pCEA) = 0;

public :

	ContentsEnumeratorEventListener* pCEEL;

};


#endif

