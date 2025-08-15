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
* @file	UPnPCDSResource.h
* @brief	
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/



#ifndef UPnP_CDS_RESOURCE
#define UPnP_CDS_RESOURCE


#include "UPnPCDSImplInterface.h"
#include "SMPDataTypeUI.h"

class UPnPCDSResource : public UPnPCDSImplInterface
{

public:

	UPnPCDSResource (DMSAppActionInfo* pAI, UPnPAppCDS* pInstance);

	~UPnPCDSResource ( ) ;

	SMPVoid CheckItemForExport (DMSAppString* SourceURI, DMSAppString* DestURI);

	SMPVoid CheckItemForImport (DMSAppString* SourceURI, DMSAppString* DestURI);

	SMPVoid HandleForStopTransferResource( DMSAppString* TransferID ); //sg added
	
	SMPVoid HandleForGetTransferProgress( DMSAppString* TransferID ); //sg added

	SMPUint __GenerateUniqueID ( ) ;

	//Inherited functions
	SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);

#if 0
	SMPInt GetID ( );

	SMPVoid SetID ( SMPInt IndexID ) ;
#endif

private :

	DMSAppString* mpSourceURI;
	DMSAppString* mpDestURI;
	SMPUint nDmsProfileId;

	
};

#endif
