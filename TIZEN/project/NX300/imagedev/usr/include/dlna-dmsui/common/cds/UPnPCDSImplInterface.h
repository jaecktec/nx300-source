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
* @file	UPnPCDSImplInterface.h
* @brief	
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/


#ifndef UPnPCDS_IMPL_INTERFACE
#define UPnPCDS_IMPL_INTERFACE


#include "SMPDataTypeUI.h"
#include "SMPCDSWL.h"
#include "UPnPAppCDS.h"


class UPnPCDSImplInterface
{
public: 

	virtual SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList) = 0;

	virtual ~UPnPCDSImplInterface() {};

public:

	SMPUint GetID ( ) { return mIndexID;}

	SMPVoid SetID ( SMPUint IndexID ) { mIndexID = IndexID;}

	SMPVoid SetCommandResponseInterface ( UPnPAppCDSCommandResponseInterface* pInstance ) {mpUPnPCDSServiceInstance = pInstance; }

	UPnPAppCDSCommandResponseInterface* GetCommandResponseInterface() { return mpUPnPCDSServiceInstance; }

	SMPVoid SetActionInfo ( DMSAppActionInfo* pAI ) { mpAI = pAI; }

	DMSAppActionInfo* GetActionInfo () { return mpAI; }

private:
	
	UPnPAppCDSCommandResponseInterface* mpUPnPCDSServiceInstance ;	

	DMSAppActionInfo* mpAI ;
	
	SMPUint mIndexID ;

};

#endif
