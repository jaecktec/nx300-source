/*
 * Product: Samsung Multimedia Platform (SMP)
 * Version: 1.0
 * 
 * Copyright (C) 2008-2010 DMC, Samsung Electronics, Inc.
 *
 * All right reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Electronics, Inc. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung Electronics.
 *
 */

/**
* @file	SMPUICommandResponse.h
* @brief	SMPUI Command Response Class
* @author	Manjunath D (manjunath.d@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/


#ifndef SMPUICOMMANDRESPONSE_H
#define SMPUICOMMANDRESPONSE_H

#include "SMPUILib.h"

class HSmpCommandResponse
{

public:


	static HSmpCommandResponse* GetInstance();
	SMPVoid DestoryInstance();

	SMP_ERROR_CODE ReleaseUICommandResponseData(IN SMP_EVENT nEvent, IN SMPResponse pUIResponse);

	SMP_ERROR_CODE ValidateCommandResponse(IN SMP_EVENT nEvent, IN SMPResponse pUIResponse);

	SMP_ERROR_CODE HSmpGetTotalMatchedCount(SMPResponse pUIResponse, SMPInt *nMatched);
	SMP_ERROR_CODE HSmpGetBrowseRequestContainerID(SMPResponse pUIResponse, OUT SMPChar** pReqId);

	SMP_ERROR_CODE HSmpGetCommandId(SMPResponse pUIResponse, OUT SMPUint* nCommandID);

	//##ModelId=49B7AEDC0394
	SMP_ERROR_CODE HSmpGetDeviceCount(SMPResponse pUIResponse, OUT SMPInt* nDeviceCount);

	//##ModelId=49C0E2400149
	SMP_ERROR_CODE HSmpGetTotalBrowseObjectsCount(SMPResponse pUIResponse, OUT SMPInt* nObjectsCount);

	//##ModelId=49C0E449010C
	//SMP_ERROR_CODE HSmpGetBrowseObjectInfo(IN SMPInt ObjIndex, OUT OBJECT_INFO_T** pObjInfo);

	//##ModelId=49C0E4C600EF
	SMP_ERROR_CODE HSmpGetBrowseObjectId(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMPChar** pObjID);
	SMP_ERROR_CODE HSmpGetBrowseObjectId(SMPResponse pUIResponse, OUT SMPChar** pObjID);//for detailed objinfo

	//##ModelId=49C0E5300362
	SMP_ERROR_CODE HSmpGetBrowseObjectTitle(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMPChar** pObjTitle);
	SMP_ERROR_CODE HSmpGetBrowseObjectTitle(SMPResponse pUIResponse, OUT SMPChar** pObjTitle);//for deatiled objinfo

	//##ModelId=49C0E57F021B
	SMP_ERROR_CODE HSmpGetBrowseObjectType(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMP_OBJECT_TYPE* eObjType);

	//##ModelId=49C0EDF40008
	SMP_ERROR_CODE HSmpGetObjectDuration(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMPUint* nDuration);
	SMP_ERROR_CODE HSmpGetObjectDuration(SMPResponse pUIResponse, OUT SMPUint* nDuration);//for deatailed objinfo

	//##ModelId=49C0EE2003C1
	SMP_ERROR_CODE HSmpGetObjectChildCount(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMPInt* nChildCount);

	//##ModelId=49C0EEC5027A
	SMP_ERROR_CODE HSmpGetParentIdOfObject(SMPResponse pUIResponse, OUT SMPChar** pParentId);

	SMP_ERROR_CODE HSmpGetObjectTitle(SMPResponse pUIResponse, OUT SMPChar** pObjTitle);

	SMP_ERROR_CODE HSmpGetDetailedObjectId(SMPResponse pUIResponse, OUT SMPChar** pObjID);

	//##ModelId=49C0EF0D0171
	//SMP_ERROR_CODE HSmpGetDetailedObjectInfo(OUT DETAIL_OBJECT_INFO_T** pDetailedObjInfo);

	//##ModelId=49C0EFCD0192
	SMP_ERROR_CODE HSmpIsContainer(SMPResponse pUIResponse, OUT SMPInt* bIscontainer);

	//##ModelId=49C0F01F03D4
	SMP_ERROR_CODE HSmpGetObjectMimeType(SMPResponse pUIResponse, OUT SMPChar** pMimeType);

	//##ModelId=49C0F05801C1
	SMP_ERROR_CODE HSmpGetObjectCreationDate(SMPResponse pUIResponse, OUT SMPChar** pCreationDate);

	//##ModelId=49C0F085029C
	SMP_ERROR_CODE HSmpGetObjectThumbnailURI(SMPResponse pUIResponse, OUT SMPChar** pthumbNailURI);

	//##ModelId=49C0F0C6001C
	SMP_ERROR_CODE HSmpGetObjectFileSize(SMPResponse pUIResponse, OUT SMPChar** pFileSize);

	//##ModelId=49C0F0E602EB
	SMP_ERROR_CODE HSmpGetObjectURI(SMPResponse pUIResponse, IN SMPInt URIIndex, OUT SMPChar** pObjectURI);

	//##ModelId=49C0F0FD0349
	SMP_ERROR_CODE HSmpGetObjectMetadata(SMPResponse pUIResponse, SMPChar** pObjMetadata);

	SMP_ERROR_CODE HSmpGetObjectProtocolInfo ( SMPResponse pUIResponse, IN SMPInt Index, SMPChar** pObjProtoInfo);

	//##ModelId=49C0F19F00BA
	//SMP_ERROR_CODE HSmpGetDeviceInfo(IN SMPInt nIndex, OUT DEVICE_INFO_T** pDeviceInfo);

	//##ModelId=49C0F1E3028F
	SMP_ERROR_CODE HSmpGetDeviceName(SMPResponse pUIResponse, IN SMPInt iDeviceIndex, OUT SMPChar** pDeviceName);

	//##ModelId=49C0F22A031C
	SMP_ERROR_CODE HSmpGetDeviceUDNFromIndex(SMPResponse pUIResponse, IN SMPInt iDeviceIndex, OUT SMPChar** pDeviceUDN);

	//##ModelId=49C0F24C0222
	SMP_ERROR_CODE HSmpGetDeviceTypeFromIndex(SMPResponse pUIResponse, IN SMPInt iDeviceIndex, OUT SMPChar** pDeviceType);

	//Praveen added 16/09/09
	SMP_ERROR_CODE HSmpGetIPAddressFromDDeviceInfo(SMPAppList* pResponse, SMPChar** pIPAddr ) ;

	//##ModelId=49C0F4BB02BE
	SMP_ERROR_CODE HSmpGetPlayPosition(SMPResponse pUIResponse, OUT SMPInt* nPlayPosition);

	//##ModelId=49C0F4DE0212
	SMP_ERROR_CODE HSmpGetVolume(SMPResponse pUIResponse, OUT SMPInt* nVolume);

	//##ModelId=49C0F52F00BA
	SMP_ERROR_CODE HSmpGetDeviceState(SMPResponse pUIResponse, OUT SMPInt* eDeviceState);

	SMP_ERROR_CODE HSmpGetTransportInfo(IN SMPResponse pUIResponse, OUT SMP_DEVICE_STATUS* eTransportState,  OUT SMP_TRANSPORT_STATUS* eTransportStatus, OUT SMPInt* piCurrentSpeed  ) ;

	//##ModelId=49C0F6AF0224
	SMP_ERROR_CODE HSmpGetPlayCapability(SMPResponse pUIResponse, OUT SMPInt* nPlayCapability, OUT SMPChar** pURI);

/***** for Upload and download controller command responses *****/

	SMP_ERROR_CODE HSmpGetObjectID(SMPResponse pUIResponse, OUT SMPChar** pObjectId);

	SMP_ERROR_CODE HSmpGetGetImportURI(SMPResponse pUIResponse, OUT SMPChar** pImportURI);

	SMP_ERROR_CODE HSmpCheckSuccessResponse(SMPResponse pUIResponse);

	SMP_ERROR_CODE HSmpGetTransferID(SMPResponse pUIResponse, OUT SMPChar** pTransferID);

	SMP_ERROR_CODE HSmpGetTransferStatus(SMPResponse pUIResponse, OUT SMP_TRANSFER_STATUS* eTransferStatus);

	SMP_ERROR_CODE HSmpGetSearchCapabilities(SMPResponse pUIResponse, OUT Char** pSearchCapabilities);

	SMP_ERROR_CODE HSmpGetImportResTransferID(SMPResponse pUIResponse, OUT SMPChar** pTransferID);

	SMP_ERROR_CODE HSmpGetDownloadTransferID(SMPResponse pUIResponse, OUT SMPChar** pTransferID);

	SMP_ERROR_CODE HSmpGetTransferredLength(SMPResponse pUIResponse, OUT SMPChar** TransferredLength);

	SMP_ERROR_CODE HSmpGetTotalTransferLength(SMPResponse pUIResponse, OUT SMPChar** TransferLength);

	SMP_ERROR_CODE HSmpGetDurationFromPlayPositionResponse(SMPResponse pUIResponse, OUT SMPInt* nDuration);

	SMP_ERROR_CODE HSmpGetChannelFromGetVolumeResp(SMPResponse pUIResponse, OUT SMPChar** pChannel);

	SMP_ERROR_CODE GetProtocolInfoCount(SMPResponse pUIResponse, OUT SMPInt* nProtocolInfoCount);

	SMP_ERROR_CODE GetURICount(SMPResponse pUIResponse, OUT SMPInt* nURICount);

	SMP_ERROR_CODE GetChildCount( SMPResponse pUIResponse, OUT SMPInt* nChildCount ) ;
	SMP_ERROR_CODE GetProtocolInfoByIndex(SMPResponse pUIResponse, SMPInt nIndex, OUT SMPChar** pProtocolInfo);

	SMP_ERROR_CODE GetProtocolCount(SMPResponse pUIResponse, OUT SMPInt* nProtocolInfoCount);
private:
	static HSmpCommandResponse* m_hCommandResponse;
	HSmpCommandResponse();
	~HSmpCommandResponse();
};

#endif //SMP_UI_COMMAND_RESPONSE_H

