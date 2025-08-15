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
* @file	SMPUILib.h
* @brief	SMP User Interface Library.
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

#ifndef SMPUILIB_H
#define SMPUILIB_H

#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"
#include "SMPAppList.h"



//typedef SMPAppList* SMPResponse;

typedef enum
{
	SMP_DEVICE_STATUS_STOPPED,													/**<  DMR play is stopped. */
	SMP_DEVICE_STATUS_PLAYING,														/**<  DMR is starting to play a content. */
	SMP_DEVICE_STATUS_TRANSITIONING,
	SMP_DEVICE_STATUS_PAUSED_PLAYBACK,										/**<  DMR playback is paused. */
	SMP_DEVICE_NO_MEDIA_PRESENT
}SMP_DEVICE_STATUS;

typedef enum
{
	SMP_TRANSPORT_STATUS_OK,													/**<  DMR play is stopped. */
	SMP_TRANSPORT_STATUS_ERROR_OCCURRED
}SMP_TRANSPORT_STATUS;

typedef enum
{
	SMP_UI_SUCCESS =0,													/**<  Success. */
	SMP_UI_INVALID_INDEX =1,												/**<  Invalid Index. */
	SMP_UI_INVALID_PARAM =2,												/**<  Invalid input param. */
	SMP_UI_UNKNOWN =-1													/**<  Unknown error. */
}SMP_UI_ERROR_CODE;

typedef enum
{
	SMP_TRANSFER_IN_PROGRESS,
	SMP_TRANSFER_STOPPED,
	SMP_TRANSFER_ERROR,
	SMP_TRANSFER_COMPLETED

}SMP_TRANSFER_STATUS;

typedef enum
{

	SMP_MIME_TYPE_TEXT,
	SMP_MIME_TYPE_HTML,
	SMP_MIME_TYPE_MP3,
	SMP_MIME_TYPE_MPA,
	SMP_MIME_TYPE_WMA,
	SMP_MIME_TYPE_AAC,
	SMP_MIME_TYPE_AAC_2,
	SMP_MIME_TYPE_AC3,
	SMP_MIME_TYPE_LPCM,
	SMP_MIME_TYPE_LPCM_2,
	SMP_MIME_TYPE_WAV,
	SMP_MIME_TYPE_WAV_2,
	SMP_MIME_TYPE_JPG,
	SMP_MIME_TYPE_GIF,
	SMP_MIME_TYPE_PNG,
	SMP_MIME_TYPE_TIFF,
	SMP_MIME_TYPE_OCTET,
	SMP_MIME_TYPE_M3U,
	SMP_MIME_TYPE_YUV,
	SMP_MIME_TYPE_AVI_2,
	SMP_MIME_TYPE_AVI_3,
	SMP_MIME_TYPE_AVI,
	SMP_MIME_TYPE_ASF,
	SMP_MIME_TYPE_MPG,
	SMP_MIME_TYPE_MPG_2,
	SMP_MIME_TYPE_MPG2,
	SMP_MIME_TYPE_MPG4_2,
	SMP_MIME_TYPE_MPG4,
	SMP_MIME_TYPE_ADTS,
	SMP_MIME_TYPE_DVD,
	SMP_MIME_TYPE_WVX,
	SMP_MIME_TYPE_WMV,
	SMP_MIME_TYPE_M4A,
	SMP_MIME_TYPE_M4A_2,
	SMP_MIME_TYPE_AIF,
	SMP_MIME_TYPE_AIF_2,
	SMP_MIME_TYPE_FLAC,
	SMP_MIME_TYPE_FLAC_2,
	SMP_MIME_TYPE_OGG,
	SMP_MIME_TYPE_OGG_2,
	SMP_MIME_TYPE_CSS,
	SMP_MIME_TYPE_JS,
	SMP_MIME_TYPE_BMP,
	SMP_MIME_TYPE_MSDVR,
	SMP_MIME_TYPE_TS,
	SMP_MIME_TYPE_XVID,
	SMP_MIME_TYPE_M4V,
	SMP_MIME_TYPE_AUDM2B,
	SMP_MIME_TYPE_AUDM2A,
	SMP_MIME_TYPE_MP1A,
	SMP_MIME_TYPE_MP1B

}SMP_MIME_TYPE;


typedef enum
{
	SMP_OBJECT_CONTAINER,
	SMP_OBJECT_IMAGE,
	SMP_OBJECT_VIDEO,
	SMP_OBJECT_MUSIC,
	SMP_OBJECT_UNKNOWN,
	SMP_OBJECT_NOTSUPPORTED
}SMP_OBJECT_TYPE;







/************************************************************************************
*****************************Command Reponse related APIs****************************
************************************************************************************/


	SMP_ERROR_CODE HSmpReleaseUIReponseData(IN SMP_EVENT nEvent, IN SMPResponse pUIResponse);


	SMP_ERROR_CODE HSmpValidateUIResponse(IN SMP_EVENT nEvent, IN SMPResponse pParamList);

	SMP_ERROR_CODE HSmpGetCommandId(SMPResponse pUIResponse, OUT SMPUint* nCommandID);

	SMP_ERROR_CODE HSmpGetBrowseRequestContainerID(SMPResponse pUIResponse, OUT SMPChar** pReqId);

	SMP_ERROR_CODE HSmpGetDeviceCount(SMPResponse pUIResponse, OUT SMPInt* nDeviceCount);

	SMP_ERROR_CODE HSmpGetTotalBrowseObjectsCount(SMPResponse pUIResponse, OUT SMPInt* nObjectsCount);

	SMP_ERROR_CODE HSmpGetTotalMatchedCount(IN SMPResponse pUIResponse, OUT SMPInt* nObjectsCount);

	//SMP_ERROR_CODE HSmpGetBrowseObjectInfo(IN SMPInt ObjIndex, OUT OBJECT_INFO_T** pObjInfo);

	SMP_ERROR_CODE HSmpGetBrowseObjectId(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMPChar** pObjID);

	SMP_ERROR_CODE HSmpGetBrowseObjectId(SMPResponse pUIResponse, OUT SMPChar** pObjID);//for detailed objinfo


	SMP_ERROR_CODE HSmpGetBrowseObjectTitle(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMPChar** pObjTitle);

	SMP_ERROR_CODE HSmpGetBrowseObjectTitle(SMPResponse pUIResponse, OUT SMPChar** pObjTitle);//for deatiled objinfo


	SMP_ERROR_CODE HSmpGetBrowseObjectType(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMP_OBJECT_TYPE* eObjType);

	SMP_ERROR_CODE HSmpGetDetailedObjectId(IN SMPResponse pUIResponse, OUT SMPChar** pObjID);

	SMP_ERROR_CODE HSmpGetObjectTitle(IN SMPResponse pUIResponse, OUT SMPChar** pObjTitle);


	SMP_ERROR_CODE HSmpGetObjectDuration(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMPUint* nDuration);

	SMP_ERROR_CODE HSmpGetObjectDuration(SMPResponse pUIResponse, OUT SMPUint* nDuration);//for deatailed objinfo

	SMP_ERROR_CODE HSmpGetObjectChildCount(SMPResponse pUIResponse, IN SMPInt iObjectIndex, OUT SMPInt* nChildCount);

	SMP_ERROR_CODE HSmpGetParentIdOfObject(SMPResponse pUIResponse, OUT SMPChar** pParentId);

	//SMP_ERROR_CODE HSmpGetDetailedObjectInfo(OUT DETAIL_OBJECT_INFO_T** pDetailedObjInfo);

	SMP_ERROR_CODE HSmpIsContainer(SMPResponse pUIResponse, OUT SMPInt* bIscontainer);

	SMP_ERROR_CODE HSmpGetObjectMimeType(SMPResponse pUIResponse, OUT SMPChar** pMimeType);

	SMP_ERROR_CODE HSmpGetObjectCreationDate(SMPResponse pUIResponse, OUT SMPChar** pCreationDate);

	SMP_ERROR_CODE HSmpGetObjectThumbnailURI(SMPResponse pUIResponse, OUT SMPChar** pthumbNailURI);

	SMP_ERROR_CODE HSmpGetObjectFileSize(SMPResponse pUIResponse, OUT SMPChar** pFileSize);

	SMP_ERROR_CODE HSmpGetObjectDuration(IN SMPResponse pUIResponse, OUT SMPUint* nDuration);

	SMP_ERROR_CODE HSmpGetObjectURI(SMPResponse pUIResponse, IN SMPInt index, OUT SMPChar** pObjectURI);

	SMP_ERROR_CODE HSmpGetObjectMetadata(SMPResponse pUIResponse, SMPChar** pObjMetadata);

	SMP_ERROR_CODE HSmpGetObjectProtocolInfo(IN SMPResponse pUIResponse,  IN SMPInt index, SMPChar** pObjProtoInfo);

	//SMP_ERROR_CODE HSmpGetDeviceInfo(IN SMPInt nIndex, OUT DEVICE_INFO_T** pDeviceInfo);

	SMP_ERROR_CODE HSmpGetDeviceNameFromIndex(SMPResponse pUIResponse, IN SMPInt iDeviceIndex, OUT SMPChar** pDeviceName);

	SMP_ERROR_CODE HSmpGetDeviceUDNFromIndex(SMPResponse pUIResponse, IN SMPInt iDeviceIndex, OUT SMPChar** pDeviceUDN);

	SMP_ERROR_CODE HSmpGetDeviceTypeFromIndex(SMPResponse pUIResponse, IN SMPInt iDeviceIndex, OUT SMPChar** pDeviceType);

	SMP_ERROR_CODE HSmpGetIPAddressOfDevice(IN SMPResponse pUIResponse, OUT SMPChar** pIPAddr ) ;

	SMP_ERROR_CODE HSmpGetPlayPosition(SMPResponse pUIResponse, OUT SMPInt* nPlayPosition);

	SMP_ERROR_CODE HSmpGetDurationFromPlayPositionResponse(SMPResponse pUIResponse, OUT SMPInt* nDuration);

	SMP_ERROR_CODE HSmpGetVolume(SMPResponse pUIResponse, OUT SMPInt* nVolume);

	SMP_ERROR_CODE HSmpGetChannelFromGetVolumeResp(SMPResponse pUIResponse, OUT SMPChar** pChannel);

	SMP_ERROR_CODE HSmpGetDeviceState(SMPResponse pUIResponse, OUT SMPInt* eDeviceState);

	SMP_ERROR_CODE HSmpGetTransportInfo(IN SMPResponse pUIResponse, OUT SMP_DEVICE_STATUS* eTransportState,  OUT SMP_TRANSPORT_STATUS* eTransportStatus, OUT SMPInt* piCurrentSpeed  );

	SMP_ERROR_CODE HSmpGetPlayCapability(SMPResponse pUIResponse, OUT SMPInt* nPlayCapability, OUT SMPChar** pURI);

	SMP_ERROR_CODE HSmpGetProtocolInfoCount(SMPResponse pUIResponse, OUT SMPInt* nProtocolInfoCount);
	SMP_ERROR_CODE HSmpGetURICount(SMPResponse pUIResponse, OUT SMPInt* nURICount);

	SMP_ERROR_CODE HSmpGetChildCount(SMPResponse pUIResponse, OUT SMPInt* nChildCount);

/***** for Upload and download controller command responses *****/

	SMP_ERROR_CODE HSmpGetObjectID(SMPResponse pUIResponse, OUT SMPChar** pObjectId);

	SMP_ERROR_CODE HSmpGetGetImportURI(SMPResponse pUIResponse, OUT SMPChar** pImportURI);

	SMP_ERROR_CODE HSmpCheckSuccessResponse(SMPResponse pUIResponse);

	SMP_ERROR_CODE HSmpGetTransferID(SMPResponse pUIResponse, OUT SMPChar** pTransferID);

	SMP_ERROR_CODE HSmpGetTransferStatus(SMPResponse pUIResponse, OUT SMP_TRANSFER_STATUS* eTransferStatus);

	SMP_ERROR_CODE HSmpGetSearchCapabilities(SMPResponse pUIResponse, OUT Char** pSearchCapabilities);

	SMP_ERROR_CODE HSmpGetTransferredLength(IN SMPResponse pUIResponse, OUT Char** TransferredLength);

	SMP_ERROR_CODE HSmpGetTotalTransferLength(IN SMPResponse pUIResponse, OUT Char** TransferLength);

	SMP_ERROR_CODE HSmpGetErrorNumber(SMPResponse pUIResponse, OUT SMPInt* pErrorNumber );
	SMP_ERROR_CODE HSmpGetErrorDescription(SMPResponse pUIResponse, OUT SMPChar** pErrorDesc );


/************************************************************************************
*****************************Device Info Related APIs********************************
************************************************************************************/
#if 0
	//SMP_ERROR_CODE HSmpReleaseUIDeviceInfoResponseData(IN SMPResponse pUIResponse);

	//SMP_ERROR_CODE HSmpValidateDeviceInfoResponse(IN SMP_EVENT nEvent, IN SMPResponse pParamList);

	//SMP_ERROR_CODE HSmpGetDeviceInfo(IN DEVICE_INFO_T* pDeviceInfo);

	SMP_ERROR_CODE HSmpGetDeviceUDN(SMPResponse pUIResponse, OUT SMPChar** pDeviceUDN);

	SMP_ERROR_CODE HSmpGetDeviceType(SMPResponse pUIResponse, OUT SMPChar** pDeviceType);

	SMP_ERROR_CODE HSmpGetDeviceName(SMPResponse pUIResponse,  OUT SMPChar** pDeviceName);

    SMP_ERROR_CODE HSmpGetUDNFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pUDN );
    
    SMP_ERROR_CODE HSmpGetDeviceNameFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pDeviceName );
    
    SMP_ERROR_CODE HSmpGetIPAddressFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pIPAddress );
    
    SMP_ERROR_CODE HSmpGetDeviceTypeFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pDeviceType );
    
    SMP_ERROR_CODE HSmpGetModelNoFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pModelNumber );
    
    SMP_ERROR_CODE HSmpGetSerialNoFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pSerialNumber );
    
    SMP_ERROR_CODE HSmpGetManufacNameFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pManufacturerName );
    
    SMP_ERROR_CODE HSmpGetModelNameFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pModelName );
    
 #endif
/************************************************************************************
*****************************Device Status Related APIs******************************
************************************************************************************/

//SMP_ERROR_CODE HSmpReleaseDeviceStatusResponseData(IN SMPResponse pUIResponse);

//SMP_ERROR_CODE HSmpValidateDeviceStatusResponse(IN SMP_EVENT nEvent, IN SMPResponse pParamList);

SMP_ERROR_CODE HSmpGetDeviceStatus(SMPResponse pUIResponse, OUT SMPInt* eDeviceStatus);

SMP_ERROR_CODE HSmpGetProtocolCount(SMPResponse pUIResponse, OUT SMPInt* nProtocolInfoCount);

SMP_ERROR_CODE HSmpGetProtocolInfoByIndex(SMPResponse pUIResponse, SMPInt nIndex, OUT SMPChar** pProtocolInfo);


/***********************************************************************************
*****************************For extracting additional SSDP headers ******************************
************************************************************************************/

/**
* This function is used to get the number of additional unknown SSDP headers in the Device notification callback response parameter.
* Using this count, the application can iterate through unknown SSDP headers.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see	SMPCPDeviceInfoNotificationCallback HSmpCPGetNewSSDPHeadersByIndex
*
* @remark
*
* @ingroup SMPUIGenericHelper
*
*/
//SMP_ERROR_CODE HSmpGetNewSSDPHeadersCount( IN SMPResponse pResponse );


/**
* This function is used to retrive the additional unknown SSDP headers from the DeviceInfo notification callback response parameter.
* The application can iterate with the unknown SSDP headers using index till count retrived from HSmpCPGetNewSSDPHeadersCount function.
*
* @param	pResponse
*					[IN] Response received from the stack.
*
* @return		This function returns error code.\n
*					DERR_UNKNOWN	- Unknown error\n
*					DERR_NO_ERROR	- No errors\n
*
* @see	SMPCPDeviceInfoNotificationCallback HSmpCPGetNewSSDPHeadersCount
*
* @remark
*
* @ingroup SMPUIGenericHelper 
*
*/
//SMP_ERROR_CODE HSmpGetNewSSDPHeadersByIndex( IN SMPResponse pResponse, IN SMPInt iIndex, OUT SMPChar** pHeaderTag, OUT SMPChar** pHeaderVal ) ;




#endif //SMPUILIB_H

