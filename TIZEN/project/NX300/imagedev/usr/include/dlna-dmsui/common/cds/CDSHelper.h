/*
* Copyright (c) 2008 TN R&D center, Samsung Electronics, Inc.
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*/
/**
 * @name	CDSHelper.h
 * @module	. DMS with in DLNA
 * @author	Manjunath D   (manjunath.d@samsung.com) , (manjunath.doraiswamy@gmail.com)
 * @version $1.0$
 **/

#ifndef CDSHELPER_H
#define CDSHELPER_H

#include "DMSAppString.h"

class CDSHelper
{
public:

	static CDSHelper* GetInstance();
	static SMPBool DestroyInstance();

public:
	// Content Profile
	DMSAppString* gDLNAProfileMP3;
	DMSAppString* gDLNAProfileAAC_ISO_320;
	DMSAppString* gDLNAProfileADTS_320;
	DMSAppString* gDLNAProfileAVC_MP4_BL_CIF15_AAC_520;
	DMSAppString* gDLNAProfileJPEGSM;
	DMSAppString* gDLNAProfileJPEGMED;
	DMSAppString* gDLNAProfileJPEGLRG;
	DMSAppString* gDLNAProfileThumb;

	// CDS Container
	DMSAppString* gStrClassContainer;
	DMSAppString* gStrClassMusicContainer;
	DMSAppString* gStrClassPictureContainer;
	DMSAppString* gStrClassVideoContainer;

	// CDS Item
	DMSAppString* gStrClassInvalid;
	DMSAppString* gStrClassItem;
	DMSAppString* gStrClassPhoto;
	DMSAppString* gStrClassTrack;
	DMSAppString* gStrClassMovie;

	// SOAP Generation
	DMSAppString* gStrDIDLStart;
	DMSAppString* gstrDIDLNoItem;
	DMSAppString* gStrDIDLEnd;

	// Packet Generation
	const DMSAppString* gStrSOAPRegularTemplate;
	const DMSAppString* gStrSOAPErrorTemplate;

	// URL Generation
	const DMSAppString* gStrThumbMIMETYPE;
	const DMSAppString* gStrOCTETMIMETYPE;

	/************************************************************************/
	/* CMS Service                                                                                                                        */
	/************************************************************************/
	DMSAppString* gCMSGetProtocolInfo;
	DMSAppString* gCMSGetCurrentConnectionIDs;
	DMSAppString* gCMSGetCurrentConnectionInfo;
	DMSAppString* gCMSPrepareForConnection;
	DMSAppString* gCMSConnectionComplete;

	DMSAppString* gCMSARGSource;
	DMSAppString* gCMSARGSink;

	DMSAppString* gCMSARGAVTransportID;
	DMSAppString* gCMSARGRcsID;
	DMSAppString* gCMSARGConnectionIDs;
	DMSAppString* gCMSARGProtocolInfo;
	DMSAppString* gCMSARGPeerConnectionManager;
	DMSAppString* gCMSARGPeerConnectionID;
	DMSAppString* gCMSARGDirection;
	DMSAppString* gCMSARGStatus;

	DMSAppString* gCMSSVSourceProtocolInfo;
	DMSAppString* gCMSSVSinkProtocolInfo;
	DMSAppString* gCMSSVCurrentConnectionIDs;
	DMSAppString* gCMSSVA_ARG_TYPE_ConnectionStatus;
	DMSAppString* gCMSSVA_ARG_TYPE_Direction;
	DMSAppString* gCMSSVA_ARG_TYPE_ProtocolInfo;
	DMSAppString* gCMSSVA_ARG_TYPE_ConnectionManager;
	DMSAppString* gCMSSVA_ARG_TYPE_ConnectionID;
	DMSAppString* gCMSSVA_ARG_TYPE_AVTransportID;
	DMSAppString* gCMSSVA_ARG_TYPE_RcsID;

	DMSAppString* gCMSSourceProtocolInfo;
	DMSAppString* gBaselineMediaFormats;

	/************************************************************************/
	/* CDS Service                                                                                                                        */
	/************************************************************************/
	DMSAppString* gCDSBrowse;
	DMSAppString* gCDSCreateObject;
	DMSAppString* gCDSCreateReference;
	DMSAppString* gCDSDeleteResource;
	DMSAppString* gCDSDestroyObject;
	DMSAppString* gCDSExportResource;
	DMSAppString* gCDSGetSearchCapabilities;
	DMSAppString* gCDSGetSortCapabilities;
	DMSAppString* gCDSGetSystemUpdateID;
	DMSAppString* gCDSGetTransferProgress;
	DMSAppString* gCDSImportResource;
	DMSAppString* gCDSSearch;
	DMSAppString* gCDSStopTransferResource;
	DMSAppString* gCDSUpdateObject;
	DMSAppString* gCDSX_GetFeatureList;

	DMSAppString* gCDSSVSearchCapabilities;
	DMSAppString* gCDSSVSortCapabilities;
	DMSAppString* gCDSSVSystemUpdateID;

	DMSAppString* gCDSARGSearchCaps;
	DMSAppString* gCDSARGSortCaps;
	DMSAppString* gCDSARGId;

    /* _RVF_STREAMING */
    DMSAppString *gCDSRVF_get_Information;
    DMSAppString *gCDSRVF_set_flash;
    DMSAppString *gCDSRVF_set_led;
    DMSAppString *gCDSRVF_set_resolution;
    DMSAppString *gCDSRVF_MultiAF;
    DMSAppString *gCDSRVF_Shot;
    DMSAppString *gCDSRVF_ShotwithGPS;
    DMSAppString *gCDSRVF_ReleaseSelfTimer;
	DMSAppString *gCDSRVF_SetStreamQuality;
	DMSAppString *gCDSRVF_AdjustStream;
	DMSAppString *gCDSRVF_SetTouchAFOption;
	DMSAppString *gCDSRVF_TouchAF;

    DMSAppString *gCDSRVF_StartZoom;
	DMSAppString *gCDSRVF_StopZoom;

private:
	CDSHelper();
	~CDSHelper();

	static CDSHelper* m_pCDSHelper;
};


#endif //CDSHELPER_H
