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
* @file	UPnPCDSRVFSerResolution.h
* @brief
* @author	esan
* @version	$1.0$
*/

#ifndef UPnP_CDSRVF_SETRESOLUTION
#define UPnP_CDSRVF_SETRESOLUTION

#include "UPnPCDSImplInterface.h"
#include "SMPDataTypeUI.h"
#include "UPnPAppCDS.h"

#define CDSRVF_RESOLUTIONCOUNT (2)

 typedef struct {
    int nWidth;
    int nHeight;
} RVF_RESOLUTION;


class UPnPCDSRVFSetResolution: public UPnPCDSImplInterface
{

public:
        UPnPCDSRVFSetResolution (DMSAppActionInfo* pAI, UPnPAppCDS* pInstance );

        ~UPnPCDSRVFSetResolution ( );


        //Inherited functions
        SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);

        SMPVoid ResponseRequest ( IN DMSAppActionInfo* pAI, DMSAppString*  pResString);


        static SMPVoid setRVFResolutionInitValue( RVF_RESOLUTION* initResolution );
        static RVF_RESOLUTION* getRVFResolutionInitValue( SMPInt* count );

private:
        SMPInt get_resolution_type (DMSAppString *pResString);
        static RVF_RESOLUTION resolutions [CDSRVF_RESOLUTIONCOUNT];

};

#endif
