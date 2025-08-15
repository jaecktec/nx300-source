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
* @file	UPnPCDSRVFZoomIN.h
* @brief
* @author	esan
* @version	$1.0$
*/

#ifndef UPnP_CDSRVF_ZOOMIN
#define UPnP_CDSRVF_ZOOMIN

#include "UPnPCDSImplInterface.h"
#include "SMPDataTypeUI.h"
#include "UPnPAppCDS.h"


class UPnPCDSRVFZoomIN: public UPnPCDSImplInterface
{

public:

        UPnPCDSRVFZoomIN( DMSAppActionInfo* pAI, UPnPAppCDS* pInstance );

        ~UPnPCDSRVFZoomIN( );


        //Inherited functions
        SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);

        SMPVoid ResponseRequest( IN DMSAppActionInfo* pAI, SMPInt nZoomLevel);


        static SMPVoid setRVFMaxZoomLevel( SMPInt zoom_level );
        static SMPInt getRVFMaxZoomLevel();

        static SMPVoid setRVFMinZoomLevel( SMPInt zoom_level );
        static SMPInt getRVFMinZoomLevel();

        static SMPVoid setRVFDefaultZoomLevel( SMPInt zoom_level );
        static SMPInt getRVFDefaultZoomLevel();

private :
        static  SMPInt m_MaxZoomLevel;
        static  SMPInt m_MinZoomLevel;
        static  SMPInt m_DefaultZoomLevel;

};

#endif
