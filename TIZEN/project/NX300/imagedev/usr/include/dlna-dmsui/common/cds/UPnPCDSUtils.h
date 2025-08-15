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
* @file	UPnPCDSUtils.h
* @brief
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/

#ifndef UPNPCDSUTILS_H
#define UPNPCDSUTILS_H


#include "BrowseSearchArgument.h"
#include "ContainerPublicInfo.h"
#include "DMSCDSList.h"
#include "ContentsEnumeratorArgument.h"


class UPnPCDSUtils
{
public:
	static SMPInt __GenerateContainerProperty(IN BrowseSearchArgument* pBSA, 
		IN ContainerPublicInfo* pCI, 
		OUT DMSCDSList *pDLResult);

	static SMPInt __GenerateItemProperty(IN BrowseSearchArgument* pBSA, 
		OUT ContentsEnumeratorArgument* pCEA, 
		OUT DMSCDSList *pDLResult);

	static SMPInt __CheckFilter(IN const DMSAppString *strFilter, 
		IN DMSAppString *strTest);

	static SMPInt __CheckSortCriteria(BrowseSearchArgument* pBSA );

	static SMPInt __AddOutArgs(OUT DMSCDSList** pOutArgs, 
		IN DMSCDSList*pDLResult, 
		IN SMPInt numberReturned, 
		IN SMPInt totalMatches, 
		IN SMPInt updateID);

	static SMPInt __AddWithXMLTag(IN OUT DMSAppString **XMLDoc,
		IN SMPInt bufferSize,
		IN const DMSAppString *pTagName,
		IN const DMSAppString *pTagAttrib,
		IN const DMSAppString *pTagValue,
		IN SMPBool bToUtf8,
		IN SMPInt nValueLimit);

	static SMPInt __GetPortNumber(IN const DMSAppString *pUrl);

	static SMPInt __GetUrlInfo(IN const DMSAppString * pServerUrl,
		OUT DMSAppString *pHost, 
		OUT SMPInt *pPort);

	static void Initialize(void);

	static void Terminate(void);	
};

#endif // UPNPCDSUTILS_H

