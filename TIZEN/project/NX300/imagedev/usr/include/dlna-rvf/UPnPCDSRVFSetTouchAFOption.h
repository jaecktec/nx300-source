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
* @file	UPnPCDSRVFSetTouchAFOption.h
* @brief	
* @author	esan
* @version	$1.0$
*/

#ifndef UPnP_CDSRVF_SETTOUCHAFOPTION
#define UPnP_CDSRVF_SETTOUCHAFOPTION
        
#include "UPnPCDSImplInterface.h"
#include "SMPDataTypeUI.h"
#include "UPnPAppCDS.h"


class UPnPCDSRVFSetTouchAFOption: public UPnPCDSImplInterface
{

public: 
	
        UPnPCDSRVFSetTouchAFOption( DMSAppActionInfo* pAI, UPnPAppCDS* pInstance );

        ~UPnPCDSRVFSetTouchAFOption( );


        //Inherited functions
        SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);

        SMPVoid ResponseRequest( IN DMSAppActionInfo* pAI, int nTouchAF);

		static SMPVoid SetOptionResult( int nOptionResult );

		int GetOptionResult( );
private:
		static int mSetOptionResult ;
};

#endif
