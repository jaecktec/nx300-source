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
* @file	UPnPCDSRVFZoomIn.h
* @brief	
* @author	esan
* @version	$1.0$
*/

#ifndef UPnP_CDSRVF_MULTIAF
#define UPnP_CDSRVF_MULTIAF
        
#include "UPnPCDSImplInterface.h"
#include "SMPDataTypeUI.h"
#include "UPnPAppCDS.h"


class UPnPCDSRVFMultiAF: public UPnPCDSImplInterface
{

public: 
	
        UPnPCDSRVFMultiAF( DMSAppActionInfo* pAI, UPnPAppCDS* pInstance );

        ~UPnPCDSRVFMultiAF( );

        static SMPVoid setFocusedString (SMPChar *strFocus);


        //Inherited functions
        SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);

        SMPVoid ResponseRequest( IN DMSAppActionInfo* pAI);


public :
        static SMPChar  m_strFocusedArea[];                                      //Focus Area String
	
};

#endif
