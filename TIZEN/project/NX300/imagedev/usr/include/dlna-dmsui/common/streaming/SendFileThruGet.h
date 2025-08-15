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

/************************************************************************/
/* SendFileThruGet.h															*/
/*@author : Bharadwaj J	bharadwaj.j@samsung.com	*/
/*@author :Ashok Channa	ashok.channa@samsung.com	*/
/************************************************************************/

#ifndef SEND_FILE_THRU_GET
#define SEND_FILE_THRU_GET

#include "SMPHTTPUILib.h"
#include "DMSAppString.h"
#include "SMPDataTypeUI.h"
#include "ServerToHandleFileTransfer.h"


#define HTTP_RANGE_HEADER		_T("Range")
#define HTTP_RANGE_UNITS 		_T("bytes=")
#define HTTP_DLNA_TRANSFER_MODE		 _T("transferMode.dlna.org: Interactive")
#define NORMAL_RESPONSE 					1
#define NORMAL_CHUNAKED_RESPONSe			2
#define OVERLAPPED_RANGE_RESPONSE 		3
#define NONOVERLAPPED_RANGE_RESPONSE 	4


#define START_STREAMING 		0
#define STREAMING_DONE 		1
#define STOP_STREAMING			2
#define CONTINUE_STREAMING 	3

#define STREAMING_MAX_CHUNK_SIZE	4096

#define STREAMING_SEM_NAME   _T("SMM0")

#define STREAMING_SEM_THREAD   _T("SMM_THD")
#define STREAMING_SIGNAL_NAME   _T("STREAM-THREAD-SIGNAL")
#define STREAMING_STACK_SIZE  2058*12
#define MIME_NEW_PART 0
#define MIME_CONTINUE_PART 1
#define MIME_END_PART 2

#define MIME_BOUNDARY    _T("DLNA_MIME_BOUNDARY")
#define MIME_CONTENT_TYPE  _T("multipart/byteranges; " )
#define MIME_BOUNDARY_HEADER  _T("boundary=")
#define MIME_BOUNDARY_START_IND    _T("--")
#define MIME_BOUNDARY_END_IND    _T("--")



typedef struct
{
	SMPChar*		pArgumentName;
	SMPChar*		pArgumentVal;
}SMPStArgument;

/**
* @brief RANGE_TYPE to differentiate the range we have recevied
*/
typedef enum
{
	INCLUSIVE_RANGE,
	START_RANGE,
	END_RANGE,
	SINGLE_BYTE_RANGE
}RANGE_TYPE;

/**
* @brief RangeInfo helps to store the range details
*/
class RangeInfo
{
public:
	 /**
	 * RangeInfo
	 *		Constructor which initialises the fields Attributes used in RangeInfo class.
	 *
	 * @param      [in] none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 *
	 */
	RangeInfo()
		:nTotalBytes(0)
		,nStartRange(0)
		,nEndRange(0)
		,fRangeType(INCLUSIVE_RANGE)
	{}
	/**
	 * ~RangeInfo
	 *		Destrctor deletes the field attributes used in the class
	 *
	 * @param      none
	 * @return	   No return type
	 * @see
	 * @remark	   None
	 *
	 */
	~RangeInfo()
	{}
  /**
	* @brief nTotalBytes - Total bytes between the range
	*/
	SMPInt64 nTotalBytes;
  /**
	* @brief nStartRange - Starting byte in the range
	*/
	SMPInt64 nStartRange;
	/**
	* @brief nEndRange - End byte in the range
	*/
	SMPInt64 nEndRange;
	/**
	* @brief fRangeType - Range Type (ex 120-180 = INCLUSIVE_RANGE  , 120- = START_RANGE)
	*/
	RANGE_TYPE fRangeType;
};

class SendFileThruGet : public ServerInterface
{
public:

	SendFileThruGet(SMPInt ProfileID, SMPInt ConnectionID);

	virtual ~SendFileThruGet();

	SMPBool HandleHeader(IN SMPHeaderInfo headerInfo);

	SMPBool HandlePayload(SMPInt profileId, IN SMPInt ConnectionID, IN eHTTPVersion HTTPVer, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN SMPChar *URI, IN BufferPtr *PayLoad, IN SMPBool bFinishedRecv);

	SMPBool SendResponse ( SMPInt RespType );

//	SMPBool StorePacket(BufferPtr* packet, SMPInt nSize);

	SMPBool DownloadCompleteRegisterContent(SMPChar* pURI, DMSAppString* pContentPath);

	DMSAppString* RetriveFilePath(DMSAppString* URI,IN OUT DMSAppString** pMimetype);

	//SMPBool HandlePOSTRequest();

	HSMPFile __GetFileFD(IN DMSAppString* pPathName);

//	SMPInt __GenerateHttpErrorPacket(SMPInt nErrorCode, DMSAppString** szHeader);

	SMPInt __HTTPSendErrorResponse(eHTTPMessageType nErrorCode);

	eHTTPMessageType __GetRangeList(IN DMSAppString* szRangeHeader ,OUT DMSCDSList* rangeList);

	static SMPInt __FreeRangeInfo ( SMPVoid* pUserData );

	SMPInt __FindResponseType(DMSCDSList* rangeList);

	SMPInt __GetRange(DMSCDSList* rangeInfo,SMPInt64& nStartRange,SMPInt64& nLastRange);

	DMSAppString* _GetValueOfHeader(SMPAppList* argList , SMPChar* pNeedle);
	DMSAppString* __GetContetFeatures(DMSAppString* pTagVal);
	DMSAppString* __GetRangeValue();

	DMSAppString*  __GetDlnaHeaders( SMPAppList* pAdditionalHeaders , INCONST SMPChar* pTag);

	SMPBool __CheckContentFeatures(IN SMPHTTPRequestHeaderInfo* headerInfo);

	SMPBool __CheckHostField(IN SMPHTTPRequestHeaderInfo* headerInfo);

	SMPBool __CheckTimeSeekRange(IN SMPHTTPRequestHeaderInfo* headerInfo);

	SMPBool __CheckTrnasferMode(IN SMPHTTPRequestHeaderInfo* headerInfo, 
		IN DMSAppString* pszContentType, 
		IN eHTTPMessageType* pHttpCode);

	SMPVoid __AddContentFeaturesResponseHeader(IN SMPHTTPRequestHeaderInfo* headerInfo, 
		IN DMSAppString* pUrl,
		IN SMPAppList* pAdditionalResHeader );

	SMPVoid __AddTransferModeResponseHeader(IN SMPHTTPRequestHeaderInfo* headerInfo, 
		IN SMPAppList* pAdditionalResHeader, 
		IN DMSAppString* pszContentType );

	SMPVoid __AddConnectionResponseHeader(IN SMPHTTPResponseHeaderInfo* pRespHeaderInfo);

	
	HSMPFile mhFileFD;

	SMPInt fResponseType ;
	SMPInt nThumbnailOffset;
	SMPInt nThumbnailSize;
	SMPBool bThumbnail;
	SMPInt ConnectionID;

	SMPInt ProfileID;

	BufferPtr* mpStreamBuffer;
	SMPUint64 totalBytesSent;

	//for video thumbnail
	BufferPtr* mpVideoThumbBuffer;
	SMPInt nVideoThumbnail;

	//CTT Bug Fix  7.3.60.3,5 Thumbnail Conformance - does not conform to the JPEG_TN format
	SMPInt nNotSuppImg;

private:
	DMSAppString*			mpTransferEncoding ;

	SMPUint64 nRangeStart;

	SMPUint64 nRangeEnd;

	SMPUint64 nRangeTotal;
};

#endif

