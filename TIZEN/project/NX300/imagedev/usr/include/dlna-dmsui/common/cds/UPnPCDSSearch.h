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
* @file	UPnPCDSSearch.h
* @brief	
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/

#if 0 //TURN OFF

#ifndef UPnP_CDS_SEARCH
#define UPnP_CDS_SEARCH

#include "SMPDataTypeUI.h"
#include "CDSResponseCallback.h"
//For BrowseInvoker
#include "UPnPCDSBrowse.h"//TODO : Browse invoker..Check if necessary or do i put in a SEARCHINVOKER
#include "ContainerInfo.h"

typedef struct
{
	SMPBool bAsterisk;
	DMSAppString* pTitleBinOp;
	DMSAppString* pTitleQuotedVal;
	SMPBool bTitleExists;
	DMSAppString* pClassBinOp;
	DMSAppString* pClassQuotedVal;
	SMPBool bClassExists;
	SMPBool bAnd;
	SMPBool bOr;

	SMPBool bFindMatch;
	SMPBool bFindNotMatch;
	SMPBool bFindContains;
	SMPBool bFindNotContain;

	SMPInt idxRequestCnt;
	SMPInt idxSkipCnt;
	SMPInt foundContentsNumber;
}SEARCH_INFO;




class UPnPCDSSearch : public UPnPCDSImplInterface
{

public:

	UPnPCDSSearch ( DMSAppActionInfo* pAI, UPnPAppCDS* pInstance ) ;
	
	~UPnPCDSSearch ( ) ;

	SMPInt SearchItem(IN BrowseSearchArgument* pCMA, IN DMSAppActionInfo* pAI, IN CDSResponseCallback<UPnPAppCDS>* callback);
	

	//Inherited functions
	SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);
	
private:

	SMPInt __SearchItem_CheckContainer_RequestContents ( /*SMPInt ActionInfoID,*/ SEARCH_INFO* si, BrowseSearchArgument* pCMA, ContainerPublicInfo* pCI, DMSCDSList * pDLResult );

	SMPVoid	__SearchItem_CheckContent( SMPInt ActionInfoID, DMSCDSList* pContentList);

	SMPVoid __SearchItem_ExecuteCallback(SMPInt ActionInfoID, SMPInt result, DMSCDSList* pOutArgs);

	SMPInt __CheckContainerBySearchCriteria(SEARCH_INFO *si, BrowseSearchArgument* pCMA, ContainerPublicInfo* pCI, DMSCDSList * pDLResult);

	SMPInt __CheckItemBySearchCriteria(SEARCH_INFO *si, BrowseSearchArgument* pCMA, ContentsEnumeratorArgument * pCEA, SMPUint &idxIn, DMSCDSList * pDLResult);

	SEARCH_INFO* mpSearchInfo;

	BrowseInvoker mInvoker;

	SMPUint mnContainerReturnCnt;

	SMPUint mnContainersTotalMatches;

	SMPUint mnCurrentIdx;

	SMPUint mnReturnCount;

	SMPUint mnTotalMatchesValue;	

private:

	CDSHelper* mpCDSHelper;

	DMSCDSList* pOutArgList;

	BrowseSearchArgument* mLocalBSA;

	ContainerPublicInfo* pContainerForSearch;

};

#endif



#endif //TRUN OFF
