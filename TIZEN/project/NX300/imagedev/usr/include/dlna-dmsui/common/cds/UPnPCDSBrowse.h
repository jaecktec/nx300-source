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
* @file	UPnPCDSBrowse.h
* @brief	
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/

#ifndef UPnP_CDS_BROWSE
#define UPnP_CDS_BROWSE

#include "UPnPCDSImplInterface.h"
#include "SMPDataTypeUI.h"
#include "UPnPAppCDS.h"

class BrowseSearchArgument;

typedef enum enum_BrowseInvoker
{
	CM_BROWSEMETADATA,
	CM_BROWSEDIRECT_CHILDRENCONTENT,
	CM_SEARCH,
	CM_INVALID
	
}BrowseInvoker;


class UPnPCDSBrowse : public UPnPCDSImplInterface
{

public: 
	
	UPnPCDSBrowse( DMSAppActionInfo* pAI, UPnPAppCDS* pInstance );

	~UPnPCDSBrowse( );
	
	SMPVoid GetItems(IN BrowseSearchArgument* pCMA, IN DMSAppActionInfo* pAI, UPnPAppCDS* pInstance);

	//Inherited functions
	SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);
	
#if 0
	SMPInt GetID ( );

	SMPVoid SetID ( SMPInt IndexID ) ;
#endif

private:

	SMPInt __BrowseDirectChildrenContainer(BrowseSearchArgument* pBSA);

	SMPVoid __BrowseDirectChildrenContent(BrowseSearchArgument* pBSA);

	SMPVoid __BrowseDirectChildrenContent_CheckContentsAndRequest( SMPInt ActionInfoID, DMSCDSList* pContentList);

	SMPVoid  __BrowseMetadata(IN BrowseSearchArgument* pBSA);

	SMPVoid __BrowseMetadata_CheckContentsAndRequest( SMPInt ActionInfoID, DMSCDSList* pContentList);

	SMPVoid __GetItem_BrowseContainer_ExecuteCallback(SMPInt result, DMSCDSList* pDLResult);

	SMPVoid __GetItem_BrowseMetadata_ExecuteCallback(SMPInt result, DMSCDSList* pOutArgs);

private:

	SMPUint mnTotalMatchesValue;

	SMPUint mnReturnCount;

	SMPUint mnCurrentIdx;

	BrowseInvoker mInvoker;

	SMPBool mbFoundParentContainer;

	SMPUint mnContainerReturnCnt;

	SMPUint mnContainersTotalMatches;

private:

	CDSHelper* mpCDSHelper;

	DMSCDSList* pOutArgList;

	BrowseSearchArgument* mLocalBSA;

	ContainerPublicInfo* pContainerForBrowse;
	
};

#endif
