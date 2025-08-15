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
* @file	UPnPCDSRVFGetInformation.h
* @brief
* @author	esan
* @version	$1.0$
*/

#ifndef UPnP_CDSRVF_GETINFORMATION
#define UPnP_CDSRVF_GETINFORMATION

#include "UPnPCDSImplInterface.h"
#include "SMPDataTypeUI.h"
#include "UPnPAppCDS.h"
#include "UPnPCDSUtils.h"



#define CDSRVF_FLASHTIMERCOUNT (2)


class UPnPCDSRVFGetInformation : public UPnPCDSImplInterface
{

public:

        UPnPCDSRVFGetInformation( DMSAppActionInfo* pAI, UPnPAppCDS* pInstance );

        ~UPnPCDSRVFGetInformation( );

              //Inherited functions
        SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);

        SMPVoid ResponseRequest( IN DMSAppActionInfo* pAI);

private:
        static DMSAppString supported_flash[CDSRVF_FLASHTIMERCOUNT] ;
        static BOOL m_bViewerFound;

        DMSAppString * get_resolution_string ();
        DMSAppString * get_system_flash_string ();
        DMSAppString * get_display_flash_string ();
        DMSAppString * get_zoominfo_string ();
        DMSAppString * get_available_shot_string ();
        DMSAppString * get_rotation_string ();
		DMSAppString * get_streamQuality_string ();
        DMSAppString * get_streamQualityUrl_string( DMSAppString* strIPAddr );
		DMSAppString * get_TouchAF_string ();
        DMSAppString * get_system_afmode_string ();
        DMSAppString *get_afmatrixsize_string();
};

#endif
