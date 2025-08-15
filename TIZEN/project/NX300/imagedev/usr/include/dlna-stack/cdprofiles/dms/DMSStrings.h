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
 * @name	DMSStrings.h
 * @module	. DMS with in DLNA
 * @author	Manjunath D   (manjunath.d@samsung.com) , (manjunath.doraiswamy@gmail.com)
  * @author	Bala   (bala.rajaram@samsung.com) 
 * @version $1.1$
 **/

#ifndef _DMSSTRINGS_H_
#define _DMSSTRINGS_H_

#include "SMPString.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


// edward 2012.08.13 code fix for porting from D3 to linux
//class DMSStrings : private SMPUncopyable

// WAS.Stack.Format String
// 2012.11.09	edward	format string 을 변수에서 상수 문자열로 변경
#define	DMS_SOAP_ERROR_FORMAT_STRING	\
"<s:Fault>\r\n\
<faultcode>s:Client</faultcode>\r\n\
<faultstring>UPnPError</faultstring>\r\n\
<detail>\r\n\
<UPnPError xmlns=\"urn:schemas-upnp-org:control-1-0\">\r\n\
<errorCode>%d\r\n\
</errorCode>\r\n\
<errorDescription>%s\r\n\
</errorDescription>\r\n\
</UPnPError>\r\n\
</detail>\r\n\
</s:Fault>"

class DMSStrings
{
public:

	static DMSStrings* GetInstance();
	static SMPBool DestroyInstance();

public:
	// Content Profile
	SMPString* gDLNAProfileMP3;
	SMPString* gDLNAProfileAAC_ISO_320;
	SMPString* gDLNAProfileADTS_320;
	SMPString* gDLNAProfileAVC_MP4_BL_CIF15_AAC_520;
	SMPString* gDLNAProfileJPEGSM;
	SMPString* gDLNAProfileJPEGMED;
	SMPString* gDLNAProfileJPEGLRG;
	SMPString* gDLNAProfileThumb;

	// CDS Container
	SMPString* gStrClassContainer;
	SMPString* gStrClassMusicContainer;
	SMPString* gStrClassPictureContainer;
	SMPString* gStrClassVideoContainer;

	// CDS Item
	SMPString* gStrClassInvalid;
	SMPString* gStrClassItem;
	SMPString* gStrClassPhoto;
	SMPString* gStrClassTrack;
	SMPString* gStrClassMovie;

	// SOAP Generation
	SMPString* gStrDIDLStart;
	SMPString* gstrDIDLNoItem;
	SMPString* gStrDIDLEnd;

	// Packet Generation
	const SMPString* gStrSOAPRegularTemplate;
	const SMPString* gStrSOAPErrorTemplate;

	// URL Generation
	const SMPString* gStrThumbMIMETYPE;
	
	/************************************************************************/
	/* CMS Service                                                                                                                        */
	/************************************************************************/
	SMPString* gCMSGetProtocolInfo;
	SMPString* gCMSGetCurrentConnectionIDs;
	SMPString* gCMSGetCurrentConnectionInfo;
	SMPString* gCMSPrepareForConnection;
	SMPString* gCMSConnectionComplete;

	SMPString* gCMSARGSource;
	SMPString* gCMSARGSink;
	
	SMPString* gCMSARGAVTransportID;
	SMPString* gCMSARGRcsID;
	SMPString* gCMSARGConnectionIDs;
	SMPString* gCMSARGProtocolInfo;
	SMPString* gCMSARGPeerConnectionManager;
	SMPString* gCMSARGPeerConnectionID;
	SMPString* gCMSARGDirection;
	SMPString* gCMSARGStatus;

	SMPString* gCMSSVSourceProtocolInfo;
	SMPString* gCMSSVSinkProtocolInfo;
	SMPString* gCMSSVCurrentConnectionIDs;
	SMPString* gCMSSVA_ARG_TYPE_ConnectionStatus;
	SMPString* gCMSSVA_ARG_TYPE_Direction;
	SMPString* gCMSSVA_ARG_TYPE_ProtocolInfo;
	SMPString* gCMSSVA_ARG_TYPE_ConnectionManager;
	SMPString* gCMSSVA_ARG_TYPE_ConnectionID;
	SMPString* gCMSSVA_ARG_TYPE_AVTransportID;
	SMPString* gCMSSVA_ARG_TYPE_RcsID;

	SMPString* gCMSSourceProtocolInfo;
	SMPString* gBaselineMediaFormats;

	/************************************************************************/
	/* CDS Service                                                                                                                        */
	/************************************************************************/
	SMPString* gCDSBrowse;
	SMPString* gCDSCreateObject;
	SMPString* gCDSCreateReference;
	SMPString* gCDSDeleteResource;
	SMPString* gCDSDestroyObject;
	SMPString* gCDSExportResource;
	SMPString* gCDSGetSearchCapabilities;
	SMPString* gCDSGetSortCapabilities;
	SMPString* gCDSGetSystemUpdateID;
	SMPString* gCDSGetTransferProgress;
	SMPString* gCDSImportResource;
	SMPString* gCDSSearch;
	SMPString* gCDSStopTransferResource;
	SMPString* gCDSUpdateObject;

	SMPString* gCDSSVSearchCapabilities;
	SMPString* gCDSSVSortCapabilities;
	SMPString* gCDSSVSystemUpdateID;

	SMPString* gCDSARGSearchCaps;
	SMPString* gCDSARGSortCaps;
	SMPString* gCDSARGId;

// 2012.11.09	edward	format string 을 변수에서 상수 문자열로 변경
//	SMPString* gUPnPSoapError;
	
private:	
	DMSStrings();
	~DMSStrings();

	static DMSStrings* m_pDMSStrings;
};


#endif //_DMSHELPER_H_

