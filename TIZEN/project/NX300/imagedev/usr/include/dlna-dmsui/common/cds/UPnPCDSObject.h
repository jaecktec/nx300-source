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
* @file	UPnPCDSObject.h
* @brief	
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/


#ifndef UPnP_CDS_OBJECT
#define UPnP_CDS_OBJECT


#include "UPnPCDSImplInterface.h"
#include "SMPDataTypeUI.h"


class UPnPCDSObject : public UPnPCDSImplInterface
{

public:

	UPnPCDSObject ( DMSAppActionInfo* pAI, UPnPAppCDS* pInstance) ;

	~UPnPCDSObject ( ) ;

	SMPVoid CreateItem  ( DMSAppString* pContainerID, DMSAppString* pElements ) ;

	SMPVoid RegisterItem ( DMSAppString* pContentURI, DMSAppString* pFullpath ) ;

	SMPVoid RemoveItem ( DMSAppString* pObjectID ) ;

	//Inherited functions
	SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);

#if 0
	SMPInt GetID ( );

	SMPVoid SetID ( SMPInt IndexID ) ;
#endif

private:

	SMPInt __ParseElementsArgument(DMSAppString* pElements);

	SMPInt __GenerateContainerResponse(SMPInt ActionInfoID, SMPCDSWL_RES_RESULT err, DMSAppString* pStringValue, DMSCDSList* pList);

	SMPInt __GenerateItemResponse(SMPInt ActionInfoID, SMPCDSWL_RES_RESULT err, DMSAppString* pStringValue, DMSCDSList* pList);

	SMPBool __CheckAndSetProtocolInfo(DMSAppString* resProtocolInfo);

	SMPBool __CheckAndSetAccessRestrictionTag(DMSAppString* accessRestriction);

	SMPBool __CheckDLNAManagedBit(DMSAppString* dlnaManagedValue);



	SMPBool __StartPOSTServer(DMSAppString* pmyURI);

	SMPBool __SendResponse( SMPInt res, DMSAppActionInfo* pAI, DMSCDSList * argOut, SMPUint nUPnPCDSImplID );

	SMPChar* GetFileExtensionFromProtocolInfo( DMSAppString* pProtocolInfo ) ; //sg added
private:

	UPnPAppCDS* mpUPnPCDSInstance;

	CDSHelper* mpCDSHelper;

	DMSAppString* mpContainerID;

	DMSAppString* mpUPnPClass;

	DMSAppString* mpDCTitle;

	DMSAppString* mpDCDate;

	DMSAppString* RestrictedValue;

	DMSAppString* mpProtocolInfo;

	DMSAppString* mpMIMEType;

	DMSAppString* mpArtist;

	DMSAppString* mpCreator;

	DMSAppString* mImportURI;

	DMSAppString* mpDLNAManaged;
};

#endif

