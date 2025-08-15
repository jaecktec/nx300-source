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
* @file	SMPHTTPUILib.h
* @brief	SMP HTTP Interface Library.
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



#ifndef SMP_HTTP_UI_LIB_H
#define SMP_HTTP_UI_LIB_H

#ifdef __cplusplus
extern "C" {
#endif
#include "SMPAppList.h"
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"



/**
*
* @defgroup SMPHTTPAPI SMPHTTPAPI
*	@{
*/

/**
* @defgroup SMPHTTPCallback SMP HTTP Callback
*
*
*/

/**
* @defgroup SMPHTTPRequest HTTP Request
*
*
*/

/**
* @defgroup SMPHTTPResponse HTTP Response
*/

/**
* @defgroup SMPHTTPCommon HTTP Common
*/

/**
* @}
*/

/**
  * @brief SMPHeaderInfo represents a list of values used to create/contained in the HTTP packet.
  */
typedef SMPAppList* SMPHeaderInfo;

/**
  * @brief SMPConnInfo containes information associated with a HTTP connection.
  */
typedef SMPAppList* SMPConnInfo;


/**
  * This enum defines different types of HTTP versions.
  */
typedef enum
{
	HTTP_V_1_0,				/**<  Specifies that the HTTP 1.0 version. */
	HTTP_V_1_1					/**<  Specifies that the HTTP 1.1 version. */
}eHTTPVersion;



/**
  * This enum defines HTTP Library error codes.
  */
typedef enum
{
	SMP_HTTP_SUCCESS=0,				/**<  Specifies that the command is success*/
	SMP_HTTP_FAILURE=1,				/**<  Specifies that the command has failed*/
	SMP_HTTP_INVALID_PARAM=2,		/**<  Specifies that the command has the invalid parameters*/
	SMP_HTTP_NO_MEM = 3,				/**<  No memory*/
	SMP_HTTP_NO_NIC = 4				/**< No NIC */
}eHTTP_ERROR_MSG;

/**
  * This enum defines different types of HTTP Request and response messages.
  */
typedef enum
{
	SMP_HTTP_GET_METHOD = 1 ,
	SMP_HTTP_HEAD_METHOD = 2,
	SMP_HTTP_POST_METHOD = 4
}eHTTPMethod ;


/**
  * This enum defines different types of HTTP Request and response messages.
  */
typedef enum
{
	SMP_HTTP_GET=1,
	SMP_HTTP_HEAD=2,
	SMP_HTTP_POST=4,
	SMP_HTTP_CONTINUE = 100,
	SMP_HTTP_SWITCHING_PROTOCOLS = 101,
	SMP_HTTP_OK = 200,
	SMP_HTTP_CREATED = 201,
	SMP_HTTP_ACCEPTED = 202,
	SMP_HTTP_NON_AUTHORITATIVE_INFO = 203,
	SMP_HTTP_NO_CONTENT = 204,
	SMP_HTTP_RESET_CONTENT = 205,
	SMP_HTTP_PARTIAL = 206,
	SMP_HTTP_MULTIPLE_CHOICES = 300,
	SMP_HTTP_MOVED_PERMANENTLY = 301,
	SMP_HTTP_FOUND = 302,
	SMP_HTTP_SEE_OTHER = 303,
	SMP_HTTP_NOT_MODIFIED = 304,
	SMP_HTTP_USE_PROXY = 305,
	SMP_HTTP_TEMPORARY_REDIRECT = 307,
	SMP_HTTP_BAD_REQUEST = 400,
	SMP_HTTP_UNAUTHORISED = 401,
	SMP_HTTP_INVALID_ARGS = 402,
	SMP_HTTP_FORBIDDEN = 403,
	SMP_HTTP_NOT_FOUND =404,
	SMP_HTTP_METHOD_NOT_ALLOWED = 405,
	SMP_HTTP_NOT_ACCEPTABLE = 406,
	SMP_HTTP_PROXY_AUTH_REQUIRED = 407,
	SMP_HTTP_REQUEST_TIMEOUT = 408,
	SMP_HTTP_CONFLICT = 409,
	SMP_HTTP_GONE = 410,
	SMP_HTTP_LENGTH_REQUIRED = 411,
	SMP_HTTP_PRECONDITION_FAILED = 412,
	SMP_HTTP_REQUEST_ENTITY_TOO_LARGE = 413,
	SMP_HTTP_REQUEST_URI_TOO_LARGE = 414,
	SMP_HTTP_UNSUPPORTED_MEDIA_TYPE = 415,
	SMP_HTTP_RANGE_NOT_SATISFIABLE = 416,
	SMP_HTTP_EXPECTATION_FAILED = 417,
	SMP_HTTP_INTERNAL_ERROR = 500,
	SMP_HTTP_ACTION_FAILED = 501,
	SMP_HTTP_BAD_GATEWAY = 502,
	SMP_HTTP_SERVICE_UNAVAILABLE = 503,
	SMP_HTTP_GATEWAY_TIMEOUT = 504,
	SMP_HTTP_VERSION_NOT_SUPPORTED = 505,
	SMP_HTTP_TRANSITION_NOT_AVAILABLE = 701,
	SMP_HTTP_BACKUP_CANCEL = 830,
	SMP_HTTP_DISK_FULL = 812
}eHTTPMessageType;


/**
  * @brief HTTPAdditionalHeaders structure
  *
  * This Structure is used to represent the additional headers which is associated with HTTP Requests or Responses. This is a TagName and TagValue pair
  * representing the Tag Name and Tag value of additonal headers. Application developer can use this structure to create additional headers required if any.
  */
typedef struct
{
	SMPChar* m_pTag ;			/**<  Represents the header name of this additional header. */
	SMPChar* m_pValue;			/**<  Represents the header value of this additional header.  */
}HTTPAdditionalHeaders ;



/**
  * @brief SMPHTTPRequestHeaderInfo structure
  *
  * This structure will be used to give the Request Header information to the application.
  * The application developer can set the fields suitalbe for their request. Note that, iProfileId, iConnectionID, MessageType, URI, Connection  and HTTPVersion fields
  * are mandatory for all the requests in this library. Other fields apart from those mentioned above  are optional and applciation developer can eiher specify them
  * using the fileds provided in the above structure OR it can be provided through the 'pAdditionalHeaders' filed in the above structure. Please intialize the unused fields to NULL.
  */
typedef struct
{
	eHTTPMessageType	MessageType;					/**<  Type of the request/response corresponding to this header. */
	SMPChar* 			URI;							/**<  URI associated with this request/response */
	SMPChar*			Date;							/**<  Date general-header field  */
	SMPChar*			Connection;						/**<  Connection general-header field */
	SMPChar*			Host;							/**<  Host request-header */
	SMPChar* 			From;							/**<  From request-header */
	SMPChar*			Accept;							/**<  Accept request-header */
	SMPChar*			UserAgent;						/**<  User-Agent request-header */
	eHTTPVersion			HTTPVersion;				/**<  The HTTP version. */
	SMPInt64				nContentLength;				/**<  Content Length. */
	SMPChar*			pLastModified;					/**<  Last-Modified entity-header */
	SMPChar*			strContentType;					/**<  Content Type. */
	SMPChar*			pTransferEncoding ;				/**<  Transfer Encoding. */
	SMPChar*			pExpect100Continue;				/**<  Expect 100-Continue Header Value. */
	SMPHeaderInfo		pAdditionalHeaders;				/**<  Additional header parameters. */
}SMPHTTPRequestHeaderInfo;


/**
  * @brief SMPHTTPResponseHeaderInfo structure
  *
  * This structure will be used to give the Response Header information to the application.
  * The application developer can set the fields suitalbe for their response. Note that, Mefields
  * are mandatory for all the requests in this library. Other fields apart from those mentioned above  are optional and applciation developer can eiher specify them
  * using the fileds provided in the above structure OR it can be provided through the 'pAdditionalHeaders' filed in the above structure. Please intialize the unused fields to NULL.
  */
typedef struct
{
	eHTTPMessageType	MessageType;					/**<  Response message. */
	SMPChar*			pStatus;							/**<  Status of the GET/POST request. */
	eHTTPMethod			eMethod;						/**<  HTTP Method. */
	SMPChar*			pLanguage;						/**<  Content-Language type. */
	SMPChar* 			URI;							/**<  URI associated with this request/response */
	SMPChar*			Date;							/**<  Date general-header field  */
	SMPChar*			Connection;						/**<  Connection general-header field */
	SMPChar*			Server;							/**<  Server Response-header */
	SMPChar* 			AcceptRanges;					/**<  Accept-Ranges Response-header */
	SMPChar*			ContentType;					/**<  Content-Type entity-header */
	SMPChar*			ContentLength;					/**<  Content-Length entity-header */
	SMPChar*			pLastModified;					/**< Last-Modified entity-header */
	SMPChar*			pContentFeatures;				/**< Content features - ex: "http-get:*:image/jpeg:*" */
	eHTTPVersion			HTTPVersion;					/**<  The HTTP version. */
	SMPChar*			pTransferEncoding ;				/**<  Transfer Encoding. */
	SMPHeaderInfo		pAdditionalHeaders;				/**<  Additional header parameters. */
}SMPHTTPResponseHeaderInfo;



/**
  * This enum defines different types of exceptions. When these exceptione occour, they will be notified tto the application through the excpetion notification callback.
  */
typedef enum
{
	SMP_HTTP_NETWORK_DISABLED,						/**<  This exception specifies that the network is disabled. */
	SMP_HTTP_DISCONNECTED,							/**<  This exception specifies that the network is diconnected. */
	SMP_HTTP_SEND_FAILURE,							/**<  This exception specifies that the send is failed. */
	SMP_HTTP_RECEIVE_FAILURE,						/**<  This exception specifies that the receive is failed. */
	SMP_HTTP_TIMEOUT,									/**<  This exception specifies that the request/reponse has timed  out. */
	SMP_HTTP_SOCKET_SHORTAGE,						/**<  This exception specifies that socket could not be created because of socket shortage. */
	SMP_HTTP_SOCKET_CLOSE_EVENT,
	SMP_HTTP_NETWORK_CHANGED
}eExceptionType;



/**
  * This enum defines different types of HTTP profiles.
  */
typedef enum
{
	SMP_HTTP_SERVER_PROFILE,						/**<  Spcifies the HTTP server profile. If a HHTP server profile needs to be started, this profile type should be used*/
	SMP_HTTP_CLIENT_PROFILE,						/**<  Spcifies the HTTP client profile. If a HHTP client profile needs to be started, this profile type should be used*/
	SMP_HTTP_INVALID
}eHTTPProfileType;




/**
* This function is used by the application to receive the request-data notifications. This callback should be implemented by the
*  application developer in order to receive the request-data from the SMP HTTP client.
*
* @param	profileId
*				[IN] Specified the profile for which this request has arrived.
* @param	ConnectionID
*				[IN] Specifies the connection identifier for which this request has arrived.
* @param	nSize
*				[IN] Specifies the size of the data that has arrived.
* @param	MsgType
*				[IN] Specifies the type of the message.
* @param	PayLoad
*				[IN] Specifies the data received.
* @param	bFinishedRecv
*				[IN] Specifies whether the this is the last packet or not.
* @param	ErrorCode
*				[IN] Specifies the error code if any.

*
* @return	This function does not return anything.
* @ingroup SMPHTTPCallback
* @see
*
* <p><b>Example:</b>
* @code
*
// HTTP Server application - recieves the POST response data here
SMPVoid
SMPHTTPRequestReceiveNotification(IN SMPInt profileId, IN SMPInt ConnectionID, IN eHTTPVersion HTTPVer, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN BufferPtr* PayLoad, IN SMPBool bFinishedRecv, IN SMP_ERROR_CODE ErrorCode)
{
	SMPInt iLen = 0 ;

	if( !pPOSTWriteFile  )
	{
		HTTPPrintf("\nSMPHTTPRequestReceiveNotification called - Create file for posted data...\n");
		pPOSTWriteFile = fopen( (const char*) "D:\\POST-Request-File.txt" , "wb+" );
		if( !pPOSTWriteFile  )
			return ;
	}
	if( nSize > 0 )
	{
		HTTPPrintf("\nSMPHTTPRequestReceiveNotification recived data [%d]\n", nSize );
		iLen = (SMPInt)fwrite( PayLoad, 1, nSize, pPOSTWriteFile );
	}
	else if( bFinishedRecv == TRUE )
	{
		SMPHTTPResponseHeaderInfo* pRespHeaderInfo = NULL ;
		fclose(pPOSTWriteFile) ;
		pPOSTWriteFile = NULL ;
		// send 200 OK.
		pRespHeaderInfo = BuildBasicResponseHeader( SMP_HTTP_OK ) ;
		if( pRespHeaderInfo  ) // send response
		{
			HTTPPrintf("\nSending 200 OK response.\n");
			pRespHeaderInfo->HTTPVersion =  HTTPVer ;
			pRespHeaderInfo->MessageType = MsgType ;
			SMPHTTPSendResponse(profileId, ConnectionID, pRespHeaderInfo, TRUE );
		}
	}
}
* @endcode
*
*/
typedef SMPVoid (*HTTPRequestReceiveNotificationCallback)(IN SMPInt profileId, IN SMPInt ConnectionID, IN eHTTPVersion HTTPVer, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN BufferPtr * PayLoad, IN SMPBool bFinishedRecv, IN SMP_ERROR_CODE ErrorCode);



/**
* This function is used by the server application to send the responses. After the Server application sends the response header,
* if there are still some packets to be sent, it can use this callback. To get this callback invoked for a particular response,
* the application must set the 'bEndOfMessage' parameter of the 'SMPHTTPSendChunkedResponse' or 'SMPHTTPSendResponse' function.
*
* @param	profileId
*				[IN] Specified the profile for which this callback has been called.
* @param	ConnectionID
*				[IN] Specifies the connection identifier for which this callback has been called.
* @param	nSentSize
*				[IN] Specifies the size of the data that has been sent.
* @param	MsgType
*				[IN] Specifies the type of the message.
* @param	URI
*				[IN] Specifies the URI of the reponse resource.
* @param	ErrorCode
*				[IN] Specifies the error code if any.
*
* @return	This function does not return anything.
* @ingroup SMPHTTPCallback
* @see
*
* <p><b>Example:</b>
* @code
*
// HTTP Server application - send the HTTP GET - the requested file data ..here.....
void
SMPHTTPSendResponseNotification(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode)
{
	BufferPtr pBuffer[SMP_PACKET_SIZE+1] = {0, };
	SMPBool bEndOfMessage = FALSE ;

	size_t nRead = 0 ;
	if( !fp  )
		return ;

	nRead = fread( pBuffer, sizeof( BufferPtr ), SMP_PACKET_SIZE, fp );
	if( nRead <= 0 )
	{
		fclose(fp);
		fp = NULL ;
		bEndOfMessage = TRUE ;
	}
	//Sendig the packets...
	SMPHTTPSendPacket(profileId, ConnectionID, pBuffer, (SMPInt)nRead, bEndOfMessage) ;
}
* @endcode
*
*/
typedef SMPVoid (*HTTPSendResponseNotificationCallback)(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode);



/**
* This function is used by the client application to send the request. If the 'SMPHTTPSendRequest' or 'SMPHTTPSendChunkedRequest'
* is not enough to send the complete request, this callback will be called to send the remaining part of the request. 'bEndOfRequest'
* must be set to enable the application to receive this notification.
*
* @param	profileId
*				[IN] Specified the profile for which this callback has been called.
* @param	ConnectionID
*				[IN] Specifies the connection identifier for which this callback has been called.
* @param	nSentSize
*				[IN] Specifies the size of the data that has been already sent. Based on this, the remaining packets will be constructed.
* @param	MsgType
*				[IN] Specifies the type of the message.
* @param	URI
*				[IN] Specifies the URI of the reponse resource.
* @param	ErrorCode
*				[IN] Specifies the error code if any.
*
* @return	This function does not return anything.
* @ingroup SMPHTTPCallback
* @see
*
* <p><b>Example:</b>
* @code
*
// This function mainly used by the POST - based on the POST request header - chunked / content len value.
SMPVoid SMPHTTPSendMoreRequestData(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType,  IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode)
{
	BufferPtr pBuffer[SMP_PACKET_SIZE+1] = {0, };
	SMPBool bEndOfMessage = FALSE ;
//	SMPHTTPSetSendPacketSize (profileId, ConnectionID, 500 );
	size_t nRead = 0 ;

	if( !fpPOSTFile  )
	{
		fpPOSTFile = fopen( POSTFILE, "rb" );
	}

	if( !fpPOSTFile  )
		return ;

	nRead = fread( pBuffer, sizeof( BufferPtr ), SMP_PACKET_SIZE, fpPOSTFile );

	if( nRead <= 0 )
	{
		fclose(fpPOSTFile);
		fpPOSTFile = NULL ;
		bEndOfMessage = TRUE ; // close after 200 OK is recived.
	}

	//Sendig the packets...
	SMPHTTPSendPacket(profileId, ConnectionID, pBuffer, (SMPInt)nRead, bEndOfMessage) ;
}
* @endcode
*
*/
typedef SMPVoid (*HTTPSendRequestCallback)(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType,  IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode);



/**
* This callback is used by the client application to receive the response from the server.If the data delivered by this callback is the end of
* the response stream, then the 'bEndOfResp' parameter will be set to TRUE. The application must continue to receive the data untill 'bEndOfResp'
* is set.
*
* @param	profileId
*				[IN] Specified the profile for which this callback has been called.
* @param	ConnectionID
*				[IN] Specifies the connection identifier for which this callback has been called.
* @param	nSize
*				[IN] Specifies the size of the incoming data.
* @param	MsgType
*				[IN] Specifies the type of the message.
* @param	PayLoad
*				[IN] Specifies the payload data.
* @param	bEndOfResp
				[IN] If this is the last packet of this response stream, then this parameter will be set TRUE. Else it will be FALSE.
* @param	ErrorCode
*				[IN] Specifies the error code if any.
*
* @return	This function does not return anything.
* @ingroup SMPHTTPCallback
* @see
*
* <p><b>Example:</b>
* @code
*
// Client app: Get the file data requested in GET - store data in file.
SMPVoid ResponseReceiveCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSize, IN eHTTPMessageType MsgType,  IN BufferPtr* PayLoad, IN SMPBool bEndOfResp, IN SMP_ERROR_CODE ErrorCode)
{
	SMPInt iLen = 0 ;

	if( !pWriteFile  )
	{
		pWriteFile = fopen( (const char*) "d:\\httptest.txt" , "wb+" );
		if( !pWriteFile  )
			return ;
	}

	if( nSize > 0 )
		iLen = (SMPInt)fwrite( PayLoad, 1, nSize, pWriteFile );
	else if( bEndOfResp == TRUE )
	{
		fclose(pWriteFile) ;
		pWriteFile = NULL ;
		SMPHTTPCloseConnection(ConnectionID);
	}
}
* @endcode
*
*/
typedef SMPVoid (*HTTPResponseReceiveCallback)(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSize, IN eHTTPMessageType MsgType,  IN BufferPtr* PayLoad, IN SMPBool bEndOfResp, IN SMP_ERROR_CODE ErrorCode);



/**
* This function is used by the application to receive the exception notification if any exception occours. This callback should be implemented by the
*  application developer in order to receive the notification about the accourance of any exception.
*
* @param	profileId
*				[IN] Specified the profile for which this exception has arrived.
* @param	ConnectionID
*				[IN] Specifies the connection identifier for which this exception has arrived.
* @param	ErrorCode
*				[IN] Specifies the error code if any.
*
* @return	This function does not return anything.
* @ingroup SMPHTTPCallback
* @see
*
*
* <p><b>Example:</b>
* @code
*
void SMPHTTPExceptioNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN eExceptionType ExceptionType);
{
	...

	switch(ExceptionType)
	{
		case SMP_HTTP_NETWORK_DISABLED:
		{
			//handle the exception here..
		}
		break;
		case SMP_HTTP_SEND_FAILURE:
		{
			//handle the exception here..
		}
		break;
		....
	}

}
* @endcode
*
*/
typedef SMPVoid (*HTTPExceptionNotificationCallback)(IN SMPInt profileId, IN SMPInt ConnectionID, IN eExceptionType ExceptionType);



/**
* This function is used by the application to receive the header information notifications of a HTTP request. This callback should be implemented by the
*  application developer in order to receive the request header information.
*
* @param	profileId
*				[IN] Specifies the profile ID for which this notification has arrived.
* @param	ConnectionID
*				[IN] Specifies the connection identifier for which this notification has arrived.
* @param	pHeaderInfo
*				[IN] Specifies the structure which contains the header information.
* @param	ErrorCode
*				[IN] Specifies the error code if any.
*
* @return	This function does not return anything.
* @ingroup SMPHTTPCallback
* @see
*
*
* <p><b>Example:</b>
* @code
*
static DWORD StartSMPStreaming( SMPInt profileId, SMPInt ConnectionID, SMPHTTPRequestHeaderInfo* pHeaderInfo )
{
	gbReceviedReq = 1;
	long lRetVal = 0 ;
	char pURI[256] = {0,} ;
	char pAbsPath[256] = {0,} ;

	eHTTPMessageType RequestType = pHeaderInfo->MessageType;
	SMPHTTPResponseHeaderInfo* pRespHeaderInfo = (SMPHTTPResponseHeaderInfo*)SMPMemAllocMA(sizeof(SMPHTTPResponseHeaderInfo));

	memset( pRespHeaderInfo, 0, sizeof(SMPHTTPResponseHeaderInfo) );

	switch(RequestType)
	{
		case SMP_HTTP_GET:
		{
			HTTPWPrintf((SMPChar*)_T("\nGET Request Recieved.[%s]\n"), pHeaderInfo->URI );
			// Convert the URI to physical path here...
			#if defined(WIN32)
				strcpy( (char*)pAbsPath, "c:\\" );
				wcstombs( (char *)pURI, (const wchar_t*)pHeaderInfo->URI+1, 256 );
				strcat( (char*)pAbsPath, (const char*)pURI );
			#else
				sprintf((char*)pURI, "%s%s", "c:\\", pHeaderInfo->URI+1 );
			#endif

				//SMPHTTPSetSendPacketSize(pHeaderInfo->iProfileId, pHeaderInfo->iConnectionID, SMP_PACKET_SIZE );

			// Open the requested file. for testing ...open the following...
			fp = fopen( (const char*)pAbsPath, "rb" );
			if( !fp  )
				return 0;

			lRetVal = (int)fseek( fp, 0, SEEK_END  ); // move to end find the file len.
			if ( lRetVal != 0 )
			{
				fclose(fp);
				fp = NULL ;
				return 0; //check how to handle.
			}

			lRetVal = ftell(fp); // get the current pos.
			if( lRetVal == 0 )
			{
				fclose(fp);
				fp = NULL ;
				return 0;
			}

			pRespHeaderInfo->MessageType = SMP_HTTP_OK;
			pRespHeaderInfo->URI = pHeaderInfo->URI;

			wchar_t len[10];
			_itow(lRetVal, len, 10);

			pRespHeaderInfo->ContentLength =    GetDuplicateStr(   (SMPChar*)len );
			pRespHeaderInfo->ContentType =  GetDuplicateStr(   (SMPChar*)SMP_HTTP_MIME_TYPE_TEXT );
			pRespHeaderInfo->HTTPVersion = pHeaderInfo->HTTPVersion ;
			pRespHeaderInfo->pTransferEncoding = NULL;
			pRespHeaderInfo->Connection = _T("close");

			pRespHeaderInfo->pAdditionalHeaders = BuildAdditionalHeaders( ) ;

			lRetVal = (int)fseek( fp, 0, SEEK_SET  ); // move to bigining to read the data later.
			if ( lRetVal != 0 )
			{
				fclose(fp);
				fp = NULL ;
				return 0; //check how to handle.
			}

			//Send the chunked response. Next statement will send the header packet. rest of the chunks will be send when the 'SMPHTTPSendResponseNotification' callback is called.
			SMPHTTPSendResponse(profileId, ConnectionID, pRespHeaderInfo, FALSE);
		}
		break;

		case SMP_HTTP_POST:
			HTTPWPrintf((SMPChar*)_T("\nPOST Request Recieved.[%s]\n"), pHeaderInfo->URI );
			SendPostResponse(profileId, ConnectionID, pHeaderInfo ) ;
			break ;
		default:
			break;
	}
	return 0;
}

void SMPHTTPRequestHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode)
{
	SMPHTTPRequestHeaderInfo* ReqHeader = NULL ;
	if(SMP_HTTP_SUCCESS == SMPHTTPValidateHeaderInfo(pHeaderInfo))
	{
		if(SMP_HTTP_SUCCESS == SMPHTTPGetRequestHeaderInfo(pHeaderInfo, &ReqHeader))
		{
			StartSMPStreaming(profileId, ConnectionID, ReqHeader);
			SMPHTTPReleaseHeaderInfo(pHeaderInfo) ;
			return;
		}
	}
}
* @endcode
*
*/
typedef SMPVoid (*HTTPRequestHeaderInfoNotificationCallback)(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode);



/**
* This function is used by the application to receive the header information notifications of a HTTP response. This callback should be implemented by the
*  application developer in order to receive the response header information.
*
* @param	profileId
*				[IN] Specified the profile for which this response header has arrived.
* @param	ConnectionID
*				[IN] Specifies the connection identifier for which this response header has arrived.
* @param	pHeaderInfo
*				[IN] Specifies the structure which contains the header informations.
* @param	ErrorCode
*				[IN] Specifies the error code if any.
*
* @return	This function does not return anything.
* @ingroup SMPHTTPCallback
* @see
*
*
* <p><b>Example:</b>
* @code
*
// client app: Get the 200 OK message.  100 continue.. etc
SMPVoid ResponseHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode)
{
	SMPHTTPResponseHeaderInfo* pRespHeader = NULL ;
	if(SMP_HTTP_SUCCESS == SMPHTTPValidateHeaderInfo(pHeaderInfo))
	{
		SMPHTTPGetResponseHeaderInfo(pHeaderInfo, &pRespHeader) ;
	}

	if( pRespHeader->MessageType == SMP_HTTP_OK )
	{
		if( pRespHeader->eMethod == SMP_HTTP_POST_METHOD )
		{
			SMPHTTPCloseConnection(ConnectionID);
		}

		HTTPPrintf("\n200 OK. request response revieved.\n" ) ;
		goto DONE;
	}

	if( pRespHeader->MessageType == SMP_HTTP_CONTINUE ) // this message for HTTP POST, now send Post Data.
	{
		HTTPPrintf("\n100 continue  POST request response revieved. sending the data \n" );
		SMPHTTPSendMoreRequestData(profileId, ConnectionID, 0, SMP_HTTP_POST,  NULL, DERR_NO_ERROR );
		goto DONE;
	}

	// any other error means close the connection.
	SMPHTTPCloseConnection(ConnectionID);

DONE:
	DisplayAdditionalHeaders(pRespHeader->pAdditionalHeaders);
	SMPHTTPReleaseHeaderInfo(pHeaderInfo) ;
}
* @endcode
*
*/
typedef SMPVoid (*HTTPResponseHeaderInfoNotificationCallback)(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode);



/**
* This function is used by the application to receive the notification for the server about the connections from the clients.
* This profile is used by the HTTP Server profiles. When a client connects to the server this callback is invoked to notify the
* application about the new connection ID.
*
* @param	profileId
*				[IN] Specified the profile for which this callback was invoked
* @param	ProfileConnectionID
*				[IN] Specifies the connection identifier of the server before a client has connected.
* @param	NewConnectionID
*				[IN] Specifies the connection identifier of the server after a client has connected.
* @param	ErrorCode
*				[IN] Specifies the error code if any.
*
* @return	This function does not return anything.
* @ingroup SMPHTTPCallback
* @see
*
*
* <p><b>Example:</b>
* @code
*
SMPHTTPConnectNotificationCallback(IN SMPInt profileId, IN SMPInt ProfileConnectionID, IN SMPInt NewConnectionID, IN SMP_ERROR_CODE ErrorCode)
{
	//New connection request has arrived for this profile, identify this connection using NewConnectionID.
}
* @endcode
*
*/
typedef SMPVoid (*HTTPConnectNotificationCallback)(IN SMPInt profileId, IN SMPInt ProfileConnectionID, IN SMPInt NewConnectionID, IN SMP_ERROR_CODE ErrorCode);


/**
  * @brief SMP HTTP API init structure
  *
  * This structure will be used to give the callback function pointer to the SMP's HTTP module.
  */
typedef struct
{
	HTTPRequestReceiveNotificationCallback		fnReceiveRequestInfoNotify;					/**<  Receive Request Notification Callback. */
	HTTPResponseReceiveCallback		fnReceiveResponseInfoNotify;							/**< Receive Response notification Callback. This callback when used for GET client, then GET client must close the connection, within the callback after receving complete file.*/
	HTTPSendRequestCallback		fnSendRequestInfoNotify;									/**<  Send request Notification Callback. */
	HTTPSendResponseNotificationCallback		fnSendResponseInfoNotify;					/**<  Send response Notification Callback. */
	HTTPExceptionNotificationCallback 		fnExceptionNotify;								/**<  Error Notification Callback. This callback when used for client, then client must close the connection, within the callback*/
	HTTPRequestHeaderInfoNotificationCallback 	fnRequestHeaderInfoNotify;					/**<  Request Header Information Notification Callback. */
	HTTPResponseHeaderInfoNotificationCallback 	fnResponseHeaderInfoNotify;					/**<  Response Header Information Notification Callback. This callback when used for POST client, then POST client must close the connection, within the callback after receving 200 OK message*/
	HTTPConnectNotificationCallback 	fnConnectNotify;									/**<  Connection Notification Callback. */
}SMP_HTTP_INIT_T;


/**
* This function is intialize the HTTP Module.It will intilialize the http streaming thread which handle GET,POST Servers and GET , POST Client messags from application
*
*
* @return	eHTTP_ERROR_MSG ( SMPP_HTTP_SUCCESS=0,SMP_HTTP_FAILURE=1,	SMP_HTTP_INVALID_PARAM=2,	SMP_HTTP_NO_MEM = 3,SMP_HTTP_NO_NIC = 4)			
* @ingroup SMPHTTPCallback
* @see
*
*
* <p><b>Example:</b>
* @code
*
SMP_ERROR_CODE InitConsoleMain()
{
        char *strInput;
        unsigned int nActionID = 0;
        int len = 0;
        SMP_ERROR_CODE  err = DERR_UNKNOWN;
        SMPResponse             pParamList = NULL ;
        int index;
        char *pConfigFilePath = "./config/UPnPConfig.xml";


        (void)signal(SIGALRM, myConsolesig);
        (void)signal(SIGPIPE, myConsolesig);

        SMPChar strCurrentDMS[256], strCurrentDMR[256];

        memset(strCurrentDMS,0,sizeof(strCurrentDMS));
        memset(strCurrentDMR,0,sizeof(strCurrentDMR));

   int ret=sem_init(&gSem,0,1);
        if(ret == -1)
        {
                 printf("[DMCUI] sem_init ret=[%d] failed",ret);//Semaphore Initialisation Failed");
                 return err;
        }

        stopPlayListThread = FALSE;

        ret = pthread_create( &playlist_thd, NULL, PlayListThread,NULL);
        if(ret != 0)
        {
                        printf("[DMCUI] PlayList Thread Creation Failed\n");
                        return err;
        }


        pthread_mutex_init(&gCallbackMutex, NULL);
        pthread_cond_init (&gCallbackReleaseCondt, NULL);

        err = SMPInitializeSMP(pConfigFilePath);
        isSMPStarted = true;
        SMPHTTPInitialize();
        isStreamingStarted= true;
        printf("\n[DMCUI] LDMS:error_value: %u \n", err );

        Initialize_ActivePlaylist(&pActivePlaylist);

        // ReArranged
        err = StartDLNADevice(UIPROFILE_DMC);

        printf("[DMCUI] Start DMC Successful.. err: %d \n",err);

        SMPChar strCurrentSelectedObject[256] = {0,};
        ... 
	}

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPInitialize ( SMPVoid );
/**
* This function is terminate the HTTP Module.It will terminate the http streaming thread which handle GET,POST Servers and GET , POST Client messags from application
*
*
* @return	eHTTP_ERROR_MSG ( SMPP_HTTP_SUCCESS=0,SMP_HTTP_FAILURE=1,	SMP_HTTP_INVALID_PARAM=2,	SMP_HTTP_NO_MEM = 3,SMP_HTTP_NO_NIC = 4)			
* @ingroup SMPHTTPCallback
* @see
*
*
* <p><b>Example:</b>
* @code
*
SMP_ERROR_CODE Terminate()
{

        SMP_ERROR_CODE stack_err = DERR_NO_ERROR;
        if(isDMSStarted)  //Stop DMS
        {
                DMSAppStop();
                isDMSStarted = false;
                msleep(1000);//since sleep gets interrupted by alarm signal generated by stack
        }

        if(gDMSConnectionID != DERR_NO_PROFILE)
          {
            DMSAppTerminate();
            gDMSConnectionID = DERR_NO_PROFILE;
          }

        if(isDMCStarted) //Stop DMC
        {
                SMPMSCPStop(gMSCPConnectionID);
                SMPMRCPStop(gMRCPConnectionID);
                isDMCStarted = false;
        }

        if(gMSCPConnectionID != DERR_NO_PROFILE)
          {
            SMPMSCPTerminate(gMSCPConnectionID);
            gMSCPConnectionID = DERR_NO_PROFILE;
          }

        if(gMRCPConnectionID != DERR_NO_PROFILE)
          {
            SMPMRCPTerminate(gMRCPConnectionID);
            gMRCPConnectionID = DERR_NO_PROFILE;
          }

        if(isStreamingStarted) //Stop HTTP Streaming
        {
                SMPHTTPTerminate();
                isStreamingStarted = false;
        }

        if(isSMPStarted) //Stop SMP
        {                
        	SMPTerminateSMP();
              isSMPStarted = false;
        }


}
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPTerminate ( SMPVoid );


/**
* This function is stop the AsyncThread.
*
*
* @return	eHTTP_ERROR_MSG ( SMPP_HTTP_SUCCESS=0,SMP_HTTP_FAILURE=1,	SMP_HTTP_INVALID_PARAM=2,	SMP_HTTP_NO_MEM = 3,SMP_HTTP_NO_NIC = 4)
* @ingroup SMPHTTPCallback
* @see
*
*
* <p><b>Example:</b>
* @code
*
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPStopAsyncThread( SMPVoid );


/**
* This API is used to start the HTTP profile. It can be used to start server or client profiles.
* The server profile will start the HTTP servers on all the Network Interfaces available in target platform.
* For every Network Interface a pair of connection ID and profileID will be generated. This information will be stored in the
* SMPConnInfo object.

* Each client profile will handle only one connection. i.e if you want to connect to a different Server, you need to start a new client profile to do so.
* The server application should not close the connection, on normal streaming. It can only stop profile, if it wants to stop the transfer.
*
* @param	pCallback
*				[IN] Specifies the call back function pointers to return values for the requests and responses.
* @param	eProfile
*				[IN] Specifies the profile type to be started.
* @param	IPAddr
*				[IN] Specifies the IP address. For the server profile, applciation developer can set the specific IP address. OR this field can be set to NULL.
					If this filed is NULL, then Server profile will be started on all available interfaces. If the Server profile needs to be started on a specific
					interface, then IP address of that interface can be specifed here.
* @param	nPort
*				[IN] Specifies the port number.
* @param	pConnInfo
*				[OUT] Connection information contains profile ID, COnnection ID, IPAddress.
*
* @return	This function does not return anything.
* @ingroup SMPHTTPCommon
* @see
*
*
* <p><b>Example:</b>
* @code
*
//Server Callback functions:
void SMPHTTPSendResponseNotification(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode);
void SMPHTTPExceptioNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN eExceptionType ExceptionType);
void SMPHTTPRequestHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHTTPRequestHeaderInfo* pHeaderInfo, IN SMP_ERROR_CODE ErrorCode)
void SMPHTTPRequestReceiveNotification(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN SMPChar* PayLoad, IN bool bFinishedRecv, IN SMP_ERROR_CODE ErrorCode);
void SMPHTTPConnectNotificationCallback(IN SMPInt profileId, IN SMPInt ProfileConnectionID, IN SMPInt NewConnectionID, IN SMP_ERROR_CODE ErrorCode)


//Cleint Callback functions:
void SMPHTTPSendReqCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType,  IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode);
void SMPHTTPResponseReceive(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSize, IN eHTTPMessageType MsgType,  IN SMPChar* PayLoad, IN SMPBool bEndOfResp, IN SMP_ERROR_CODE ErrorCode);
void SMPHTTPResponseHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHTTPResponseHeaderInfo* pHeaderInfo, IN SMP_ERROR_CODE ErrorCode);

int InitHTTPServer(void)
{
	eHTTP_ERROR_MSG eErr = SMP_HTTP_SUCCESS ;
	memset( &pServerHandlers, 0, sizeof(SMP_HTTP_INIT_T) );
	SMPConnInfo pServerConnInfo = NULL ;

	pServerHandlers.fnConnectNotify				= SMPHTTPConnectNotificationCallback; // Step: 1
	pServerHandlers.fnRequestHeaderInfoNotify	= SMPHTTPRequestHeaderNotificationCallback; // Step: 2
	pServerHandlers.fnSendResponseInfoNotify		= SMPHTTPSendResponseNotification; // Step: 3 for GET
	pServerHandlers.fnReceiveRequestInfoNotify	= SMPHTTPRequestReceiveNotification; // Step: 3  for POST
	pServerHandlers.fnExceptionNotify			= SMPServerHTTPExceptioNotificationCallback; // Exception any time

	SMPInt nServerPort = SMP_SERVER_PORT;

	eErr = SMPHTTPStartHTTPProfile( pServerHandlers,
		SMP_HTTP_SERVER_PROFILE,
		NULL,
		nServerPort,
		&pServerConnInfo ) ;

	if (SMP_HTTP_SUCCESS  != eErr )
		return -1 ;

	SMPInt iCount = SMPHTTPGetConnProfilesCount(pServerConnInfo) ;
	if(iCount <= 0 )
		return FALSE ;

	return 0;
}
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPStartHTTPProfile(IN SMP_HTTP_INIT_T pCallback, IN eHTTPProfileType eProfile, IN SMPChar* IPAddr, IN SMPInt nPort, OUT SMPConnInfo* pConnInfo);


/**
* This function is used by the application to stop the profile.
*
* @param	ProfileID
*				[IN] Specifies the profile identifier using which the SMP will stop the corrensponding profile.
*
* @return
*			This function returns error code.
*			SMP_HTTP_SUCCESS - Success.
*
* @ingroup SMPHTTPCommon
* @see
*
*
* <p><b>Example:</b>
* @code
*
int InitHTTPClient(void)
{
	eHTTP_ERROR_MSG eErr = SMP_HTTP_SUCCESS ;
	SMPInt iClientConnectionID = -1;
	SMPInt iClientProfileID = -1;
	SMPConnInfo pConnInfo = NULL ;
	SMPChar* pIPAddress = NULL ;
	SMPConnInfo pConnInfo = NULL ;

	memset( &pClientHandlers, 0, sizeof(SMP_HTTP_INIT_T) );

	pClientHandlers.fnResponseHeaderInfoNotify	= ResponseHeaderNotificationCallback; // Step : 1
	pClientHandlers.fnReceiveResponseInfoNotify = ResponseReceiveCallback; // Step : 2 for GET only
	pClientHandlers.fnSendRequestInfoNotify		= SMPHTTPSendMoreRequestData; // Step : 2 for POST only
	pClientHandlers.fnExceptionNotify			= SMPClientHTTPExceptioNotificationCallback; // Exception any time.

	SMPChar *ServerIPAddr = SMP_PC_IP_ADDRESS ;
	SMPInt nServerPort = SMP_CLIENT_TARGET_SERVER_PORT;

	eErr = SMPHTTPStartHTTPProfile( pClientHandlers,
		SMP_HTTP_CLIENT_PROFILE,
		ServerIPAddr,
		nServerPort,
		&pConnInfo ) ;

	if (SMP_HTTP_SUCCESS  != eErr )
		return -1 ;

	SMPInt iCount = SMPHTTPGetConnProfilesCount(pConnInfo) ;
	if(iCount <= 0 )
		return FALSE ;

	// For the Client profile, there will be only one pair of ConnectionID and ProfileID
	SMPHTTPGetConnectionInfo(pConnInfo, 1, &iClientConnectionID, &iClientProfileID, &pIPAddress ) ;
	SMPHTTPFreeConnectionInfo(pConnInfo) ;

	//Stop the profile
	SMPHTTPStopHTTPProfile(iClientProfileID);

	return 0;
}

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPStopHTTPProfile(IN SMPInt ProfileID) ;


/**
* This function is used by the application to set the size of the receive packets. This function can be used by server as well as the client.
* When the application receives the header arrival notification, it can decide the size of the packets of the payload it wants to receive.
* If this API is not called before receiving the packets then the size of the packets delivered to the application is determined by SMP.
* And the size determined by SMP will be notified in the 'nSize' parameter of HTTPReceiveNotificationCallback.
*
* @param	ProfileID
*				[IN] Specifies the profile identifier.
* @param	ConnectionID
*				[IN] Specifies the connection identifier.
* @param	PacketSize
*				[IN] Specifies the size of the packet the application wishes to receive.
*
*
* @return
*			This function returns error code.
*			SMP_HTTP_SUCCESS - No errors
*
* @ingroup SMPHTTPCommon
* @see
*
*
* <p><b>Example:</b>
* @code
*
void SMPHTTPResponseHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHTTPResponseHeaderInfo* pHeaderInfo, IN SMP_ERROR_CODE ErrorCode);
{
	SMPHeaderInfo TmpList = NULL;
	if(ErrCode != NO_ERROR)
	{
		return;
	}

	eMessageType RequestType = pHeaderInfo->MessageType;

	SMPHeaderInfo AdditionalHeaders = pHeaderInfo->pAdditionalHeaders ;

	switch(RequestType)
	{
		case SMP_HTTP_GET:
		{
			//handle the header here..
			SMPInt ContentLength = pHeaderInfo->ContentLength;
			...
			while((TmpList = SMPListGetNextItem(AdditionalHeaders)))
			{
				HTTPAdditionalHeaders* pHeader = TmpList->pvData;

				SMPChar* HeaderName = pHeader->m_pTag;
				SMPChar* HeaderValue = pHeader->m_pValue;
				.....
				//do some processing based on the header fields.
			}
			SMPHTTPSetRecvPacketSize (ProfileID, ConnectionID, 100);
		}
		break;
		....
	}
}
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPSetRecvPacketSize(IN SMPInt ProfileID, IN SMPInt ConnectionID, IN SMPInt PacketSize);



/**
* This function is used by the application to set the size of the send packets. This function can be used by server as well as the client.
* If this API is not called before sending the packets then the size of the packets sent will be is determined by SMP.
*
* @param	ProfileID
*				[IN] Specifies the profile identifier.
* @param	ConnectionID
*				[IN] Specifies the connection identifier.
* @param	PacketSize
*				[IN] Specifies the size of the send packet the application wishes to send.
*
*
* @return
*			This function returns error code.
*			SMP_HTTP_SUCCESS - No errors
*
* @ingroup SMPHTTPCommon
* @see
*
*
* <p><b>Example:</b>
* @code
*
void SMPHTTPRequestHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHTTPRequestHeaderInfo* pHeaderInfo, IN SMP_ERROR_CODE ErrorCode)
{
	if(ErrCode != NO_ERROR)
	{
		return;
	}

	eMessageType RequestType = pHeaderInfo->MessageType;

	switch(RequestType)
	{
		case SMP_HTTP_GET:
		{
			//handle the header here..			...

			SMPHTTPSetSendPacketSize(ProfileID, ConnectionID, 100);
			pHeaderInfo->pAdditionalheaders = pAdditionalheaders ;
			...
			//Send the response. Next statement will send the header packet. rest of the chunks will be send when the 'SMPHTTPSendResponseNotification' callback is called.
			SMPHTTPSendResponse(ProfileID, ConnectionID, pHeaderInfo, FALSE);
		}
		break;

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPSetSendPacketSize(IN SMPInt ProfileID, IN SMPInt ConnectionID, IN SMPInt PacketSize);



/**
* This function is used by the application to send a request. A send request can be notfied to SMP in many ways. Application can let the SMP know
* about the URL of the resource so that it can read the resource and send the request. Typically this will be used while sending a POST request
* by the client. Second method is: application can send the resource as packets and pass it to SMP.
*
* @param	ProfileID
*				[IN] Specifies the profile identifier.
* @param	ConnectionID
*				[IN] Specifies the connection identifier.
* @param	pHeaderInfo
*				[IN] Specifies the SMPHTTPRequestHeaderInfo structure which contains the necessary header fields corrensponding to this request.
* @param	EndOfReq
				[IN] Species whether this is the end of the request or not.
*
* @return
*			This function returns error code.
*			SMP_HTTP_SUCCESS - No errors
*
* @ingroup SMPHTTPRequest
* @see
*
*
* <p><b>Example:</b>
* @code
*
void SendHTTPGETRequest( SMPInt iClientProfileID , SMPInt iClientConnectionID )
{
	SMPHTTPRequestHeaderInfo* pHeaderInfo = NULL ;

	pHeaderInfo = (SMPHTTPRequestHeaderInfo*)SMPMemAllocMA( sizeof(SMPHTTPRequestHeaderInfo) );
	if( !pHeaderInfo  )
		return ;

	memset( pHeaderInfo, 0, sizeof(SMPHTTPRequestHeaderInfo) );

	pHeaderInfo->MessageType = SMP_HTTP_GET ;
	pHeaderInfo->URI =  GetDuplicateStr( GETFILE )  ;
	pHeaderInfo->Connection =  GetDuplicateStr( (SMPChar*)_T("Close"));
	pHeaderInfo->Host = GetDuplicateStr( (SMPChar*)SMP_PC_IP_ADDRESS);
	pHeaderInfo->From = NULL ;
	pHeaderInfo->Accept = GetDuplicateStr( (SMPChar*)_T("*"));
	pHeaderInfo->UserAgent = GetDuplicateStr( (SMPChar*)_T("DLNA-Host"));
	pHeaderInfo->HTTPVersion = HTTP_V_1_0 ;
	pHeaderInfo->pTransferEncoding = NULL;
	pHeaderInfo->nContentLength = 0 ;
	pHeaderInfo->strContentType	= NULL ;
	pHeaderInfo->pExpect100Continue = NULL ;

	pHeaderInfo->pAdditionalHeaders = BuildAdditionalHeaders( ) ;

	SMPHTTPSendRequest( iClientProfileID, iClientConnectionID, pHeaderInfo, FALSE );
	FreeRequestHeader( pHeaderInfo ) ;
}
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPSendRequest (IN SMPInt ProfileID, IN SMPInt ConnectionID, IN SMPHTTPRequestHeaderInfo *pHeaderInfo, IN SMPBool EndOfReq) ;



/**
* This function is used by the application to send a response. A send response can be notfied to SMP in many ways. Application can let the SMP know
* about the URL of the resource so that it can read the resource and send the request. Typically this will be used while sending a GET response
* by the server. Second method is: application can send the resource as packets and pass it to SMP.
*
* @param	ProfileID
*				[IN] Specifies the profile identifier.
* @param	ConnectionID
*				[IN] Specifies the connection identifier.
* @param	pHeaderInfo
*				[IN] Specifies the SMPHTTPResponseHeaderInfo structure which contains the necessary header fields corrensponding to this response.
* @param	bEndOfMessage
*				[IN] Specifies whether this is the end of the message or not.
*
* @return
*			This function returns error code.
*			SMP_HTTP_SUCCESS - No errors
*
* @ingroup SMPHTTPResponse
* @see
*
*
* <p><b>Example:</b>
* @code
*
static DWORD StartSMPStreaming( SMPInt profileId, SMPInt ConnectionID, SMPHTTPRequestHeaderInfo* pHeaderInfo )
{
	gbReceviedReq = 1;
	long lRetVal = 0 ;
	char pURI[256] = {0,} ;
	char pAbsPath[256] = {0,} ;

	eHTTPMessageType RequestType = pHeaderInfo->MessageType;
	SMPHTTPResponseHeaderInfo* pRespHeaderInfo = (SMPHTTPResponseHeaderInfo*)SMPMemAllocMA(sizeof(SMPHTTPResponseHeaderInfo));

	memset( pRespHeaderInfo, 0, sizeof(SMPHTTPResponseHeaderInfo) );

	switch(RequestType)
	{
		case SMP_HTTP_GET:
		{
			HTTPWPrintf((SMPChar*)_T("\nGET Request Recieved.[%s]\n"), pHeaderInfo->URI );
			// Convert the URI to physical path here...
			#if defined(WIN32)
				strcpy( (char*)pAbsPath, "c:\\" );
				wcstombs( (char *)pURI, (const wchar_t*)pHeaderInfo->URI+1, 256 );
				strcat( (char*)pAbsPath, (const char*)pURI );
			#else
				sprintf((char*)pURI, "%s%s", "c:\\", pHeaderInfo->URI+1 );
			#endif

				//SMPHTTPSetSendPacketSize(pHeaderInfo->iProfileId, pHeaderInfo->iConnectionID, SMP_PACKET_SIZE );

			// Open the requested file. for testing ...open the following...
			fp = fopen( (const char*)pAbsPath, "rb" );
			if( !fp  )
				return 0;

			lRetVal = (int)fseek( fp, 0, SEEK_END  ); // move to end find the file len.
			if ( lRetVal != 0 )
			{
				fclose(fp);
				fp = NULL ;
				return 0; //check how to handle.
			}

			lRetVal = ftell(fp); // get the current pos.
			if( lRetVal == 0 )
			{
				fclose(fp);
				fp = NULL ;
				return 0;
			}

			pRespHeaderInfo->MessageType = SMP_HTTP_OK;
			pRespHeaderInfo->URI = pHeaderInfo->URI;

			wchar_t len[10];
			_itow(lRetVal, len, 10);

			pRespHeaderInfo->ContentLength =    GetDuplicateStr(   (SMPChar*)len );
			pRespHeaderInfo->ContentType =  GetDuplicateStr(   (SMPChar*)SMP_HTTP_MIME_TYPE_TEXT );
			pRespHeaderInfo->HTTPVersion = pHeaderInfo->HTTPVersion ;
			pRespHeaderInfo->pTransferEncoding = NULL;
			pRespHeaderInfo->Connection = _T("close");

			pRespHeaderInfo->pAdditionalHeaders = BuildAdditionalHeaders( ) ;

			lRetVal = (int)fseek( fp, 0, SEEK_SET  ); // move to bigining to read the data later.
			if ( lRetVal != 0 )
			{
				fclose(fp);
				fp = NULL ;
				return 0; //check how to handle.
			}

			//Send the chunked response. Next statement will send the header packet. rest of the chunks will be send when the 'SMPHTTPSendResponseNotification' callback is called.
			SMPHTTPSendResponse(profileId, ConnectionID, pRespHeaderInfo, FALSE);
		}
		break;

		case SMP_HTTP_POST:
			HTTPWPrintf((SMPChar*)_T("\nPOST Request Recieved.[%s]\n"), pHeaderInfo->URI );
			SendPostResponse(profileId, ConnectionID, pHeaderInfo ) ;
			break ;
		default:
			break;
	}
	return 0;
}
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPSendResponse(IN SMPInt ProfileID, IN SMPInt ConnectionID, IN SMPHTTPResponseHeaderInfo* pHeaderInfo, SMPBool bEndOfMessage);


/**
* This function is used by the application to send a packet. This is a generic API which will be used by client/server to send a packet.
*
* @param	ProfileID
*				[IN] Specifies the profile identifier.
* @param	ConnectionID
*				[IN] Specifies the connection identifier.
* @param	pPacket
*				[IN] Specifies the packet payload.
* @param	PacketSize
*				[IN] Specifies the packet size.
* @param	bEndOfMessage
*				[IN] Specifies whether this is the end of the message or not.
*
* @return
*			This function returns error code.
*			SMP_HTTP_SUCCESS - No errors
*
* @ingroup SMPHTTPCommon
* @see*
*

* <p><b>Example:</b>
* @code
*
void
SMPHTTPSendResponseNotification(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode)
{
	BufferPtr pBuffer[SMP_PACKET_SIZE+1] = {0, };
	SMPBool bEndOfMessage = FALSE ;

	size_t nRead = 0 ;
	if( !fp  )
		return ;

	nRead = fread( pBuffer, sizeof( BufferPtr ), SMP_PACKET_SIZE, fp );
	if( nRead <= 0 )
	{
		fclose(fp);
		fp = NULL ;
		bEndOfMessage = TRUE ;
	}
	//Sendig the packets...
	SMPHTTPSendPacket(profileId, ConnectionID, pBuffer, (SMPInt)nRead, bEndOfMessage) ;
}

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPSendPacket(IN SMPInt ProfileID, IN SMPInt ConnectionID, BufferPtr* pPacket, SMPInt PacketSize, SMPBool bEndOfMessage);



/**
* This function is used by the application to register the URI with HTTP library. when the server application registers the URIs with HTTP library, incoming requests will be validated against the URI registered
* by the application. If the incoming request's URI doesnt match aappropriate error reponse will be sent.
*
* @param	ProfileID
*				[IN] Specifies the profile identifier.
* @param	ConnectionID
*				[IN] Specifies the connection identifier.
* @param	URI
*				[IN] Specifies URI to be registered.
*
* @return
*			This function returns error code.
*			SMP_HTTP_SUCCESS - No errors
*
* @ingroup SMPHTTPCommon
* @see
*
*
* <p><b>Example:</b>
* @code
*
pServerHandlers.fnSendResponseInfoNotify		= SMPHTTPSendResponseNotification;
	pServerHandlers.fnReceiveRequestInfoNotify		= SMPHTTPRequestReceiveNotification;
	pServerHandlers.fnExceptionNotify				= SMPHTTPExceptioNotificationCallback;
	pServerHandlers.fnRequestHeaderInfoNotify		= SMPHTTPRequestHeaderNotificationCallback;
	pServerHandlers.fnConnectNotify					= SMPHTTPConnectNotificationCallback;

	SMPChar *ServerIPAddr = SMP_PC_IP_ADDRESS ;
	SMPInt nServerPort = 8080;

	eErr = SMPHTTPStartHTTPProfile( pClientHandlers,
		SMP_HTTP_CLIENT_PROFILE,
		ServerIPAddr,
		nServerPort,
		&pConnInfo ) ;

	if (SMP_HTTP_SUCCESS  != eErr )
		return -1 ;

	SMPHTTPRegisterURI(iServerProfileID, iServerConnectionID, _T("\aigiri.mp3"));
	SMPHTTPRegisterURI(iServerProfileID, iServerConnectionID, _T("\aigiri1.mp3"));
	SMPHTTPRegisterURI(iServerProfileID, iServerConnectionID, _T("\aigiri2.mp3"));
	SMPHTTPRegisterURI(iServerProfileID, iServerConnectionID, _T("\aigiri3.mp3"));
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPRegisterURI(IN SMPInt ProfileID, IN SMPInt ConnectionID, SMPChar* URI);


/**
* This function is used by the application to unregister the URI with HTTP library. HTTP library will maintain a list of URI's registered by the application to validate the incoming requests.
* In order to unregister the URI, application has to call this API.
*
* @param	ProfileID
*				[IN] Specifies the profile identifier.
* @param	ConnectionID
*				[IN] Specifies the connection identifier.
* @param	URI
*				[IN] Specifies URI to be registered.
*
* @return
*			This function returns error code.
*			SMP_HTTP_SUCCESS - No errors
*
* @ingroup SMPHTTPCommon
* @see
*
*
* <p><b>Example:</b>
* @code
*
pServerHandlers.fnSendResponseInfoNotify		= SMPHTTPSendResponseNotification;
	pServerHandlers.fnReceiveRequestInfoNotify		= SMPHTTPRequestReceiveNotification;
	pServerHandlers.fnExceptionNotify				= SMPHTTPExceptioNotificationCallback;
	pServerHandlers.fnRequestHeaderInfoNotify		= SMPHTTPRequestHeaderNotificationCallback;
	pServerHandlers.fnConnectNotify					= SMPHTTPConnectNotificationCallback;

	SMPChar *ServerIPAddr = SMP_PC_IP_ADDRESS ;
	SMPInt nServerPort = 8080;

	eErr = SMPHTTPStartHTTPProfile( pClientHandlers,
		SMP_HTTP_CLIENT_PROFILE,
		ServerIPAddr,
		nServerPort,
		&pConnInfo ) ;

	if (SMP_HTTP_SUCCESS  != eErr )
		return -1 ;

	SMPHTTPRegisterURI(iServerProfileID, iServerConnectionID, _T("\aigiri.mp3"));
	SMPHTTPRegisterURI(iServerProfileID, iServerConnectionID, _T("\aigiri1.mp3"));
	SMPHTTPRegisterURI(iServerProfileID, iServerConnectionID, _T("\aigiri2.mp3"));
	SMPHTTPRegisterURI(iServerProfileID, iServerConnectionID, _T("\aigiri3.mp3"));

	.......


	SMPHTTPUnRegisterURI(iServerProfileID, iServerConnectionID, _T("\aigiri3.mp3"));

	.....

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPUnRegisterURI(IN SMPInt ProfileID, IN SMPInt ConnectionID, SMPChar* URI) ;



/**
* This function is used to create SMPHeaderInfo object.
*
* @return
*			This function returns SMPHeaderInfo object.
*			NULL - On Error
*
* @ingroup SMPHTTPCommon
* @see
*
*
* <p><b>Example:</b>
* @code
*
SMPHeaderInfo BuildAdditionalHeaders( SMPVoid )
{
	SMPHeaderInfo pAddResHeader = CreateHeaderInfo( );
	if( SMPHTTPAddAdditionalHeaderValue(pAddResHeader , _T("Header1: "), _T("Value1")  ) != SMP_HTTP_SUCCESS )
	{
		FreeAdditionalHeaders(pAddResHeader);
		return NULL ;
	}

	if( SMPHTTPAddAdditionalHeaderValue(pAddResHeader , _T("Header2: ") ,  _T("Value2")  ) != SMP_HTTP_SUCCESS )
	{
		FreeAdditionalHeaders(pAddResHeader);
		return NULL ;
	}
	return pAddResHeader ;
}
* @endcode
*
*/
SMPHeaderInfo CreateHeaderInfo( SMPVoid );



/**
* This function is used free the additional headers.
*
* @param	pHeaders
*				[IN] SMPHeaderInfo object returned by CreateHeaderInfo() method.
*
* @return 	None
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
SMPHeaderInfo BuildAdditionalHeaders( SMPVoid )
{
	SMPHeaderInfo pAddResHeader = CreateHeaderInfo( );
	if( SMPHTTPAddAdditionalHeaderValue(pAddResHeader , _T("Header1: "), _T("Value1")  ) != SMP_HTTP_SUCCESS )
	{
		FreeAdditionalHeaders(pAddResHeader);
		return NULL ;
	}

	if( SMPHTTPAddAdditionalHeaderValue(pAddResHeader, _T("Header2: "),  _T("Value2")  ) != SMP_HTTP_SUCCESS )
	{
		FreeAdditionalHeaders(pAddResHeader);
		return NULL ;
	}
	return pAddResHeader ;
}
* @endcode
*
*/
SMPVoid FreeAdditionalHeaders( IN SMPHeaderInfo pHeaders ) ;



/**
* This function is used free the HTTP Response header structure object (SMPHTTPResponseHeaderInfo).
* HTTP Server application can use this API to free the HTTP response object.
* @param	pRespHeader
*				[IN] HTTP Response header structure object to be freed.
*
* @return 	None
*
* @ingroup	SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
....
	if ( headerInfo->pExpect100Continue )
	{
		SMPHTTPResponseHeaderInfo* pRespHeaderInfo = (SMPHTTPResponseHeaderInfo*)SMPMemAllocMA(sizeof(SMPHTTPResponseHeaderInfo));
		if ( pRespHeaderInfo )
		{
			pRespHeaderInfo->MessageType = SMP_HTTP_CONTINUE;
			pRespHeaderInfo->pStatus = NULL;
			pRespHeaderInfo->pLanguage = NULL;
			pRespHeaderInfo->URI = mpURI->GetString();
			pRespHeaderInfo->Date = NULL;
			pRespHeaderInfo->Connection = NULL;
			pRespHeaderInfo->Server= NULL;
			pRespHeaderInfo->AcceptRanges= NULL;
			pRespHeaderInfo->ContentType= NULL;
			pRespHeaderInfo->pLastModified= NULL;
			pRespHeaderInfo->pContentFeatures= NULL;
			pRespHeaderInfo->ContentLength = 0;
			pRespHeaderInfo->HTTPVersion = HTTP_V_1_1;
			pRespHeaderInfo->pTransferEncoding = NULL;
			pRespHeaderInfo->pAdditionalHeaders= NULL;
			SMPPrintf("[ServerToHandleFileTransfer] Sending POST 100 continue header.\n");
			SMPHTTPSendResponse(ProfileID, ConnectionID, pRespHeaderInfo, FALSE );
			FreeResponseHeader(pRespHeaderInfo);
		}
	}
	....
* @endcode
*
*/
SMPVoid FreeResponseHeader( IN SMPHTTPResponseHeaderInfo* pRespHeader ) ;



/**
* This function is used free the HTTP Request header structure object (SMPHTTPRequestHeaderInfo).
*
* @param	pReqHeader
*			[IN] HTTP Request header structure object to be freed.
*
* @return 	None
*
* @ingroup	SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
void SendHTTPGETRequest( SMPInt iClientProfileID , SMPInt iClientConnectionID )
{
	SMPHTTPRequestHeaderInfo* pHeaderInfo = NULL ;

	pHeaderInfo = (SMPHTTPRequestHeaderInfo*)SMPMemAllocMA( sizeof(SMPHTTPRequestHeaderInfo) );
	if( !pHeaderInfo  )
		return ;

	memset( pHeaderInfo, 0, sizeof(SMPHTTPRequestHeaderInfo) );

	pHeaderInfo->MessageType = SMP_HTTP_GET ;
	pHeaderInfo->URI =  GetDuplicateStr( GETFILE )  ;
	pHeaderInfo->Connection =  GetDuplicateStr( (SMPChar*)_T("Close"));
	pHeaderInfo->Host = GetDuplicateStr( (SMPChar*)SMP_PC_IP_ADDRESS);
	pHeaderInfo->From = NULL ;
	pHeaderInfo->Accept = GetDuplicateStr( (SMPChar*)_T("*"));
	pHeaderInfo->UserAgent = GetDuplicateStr( (SMPChar*)_T("DLNA-Host"));
	pHeaderInfo->HTTPVersion = HTTP_V_1_0 ;
	pHeaderInfo->pTransferEncoding = NULL;
	pHeaderInfo->nContentLength = 0 ;
	pHeaderInfo->strContentType	= NULL ;
	pHeaderInfo->pExpect100Continue = NULL ;

	pHeaderInfo->pAdditionalHeaders = BuildAdditionalHeaders( ) ;

	SMPHTTPSendRequest( iClientProfileID, iClientConnectionID, pHeaderInfo, FALSE );
	FreeRequestHeader( pHeaderInfo ) ;
}
....

* @endcode
*
*/
SMPVoid FreeRequestHeader( IN SMPHTTPRequestHeaderInfo* pReqHeader ) ;


/**
* This function is used free the SMPHeaderInfo object (Request or Response object) recieved only by the HTTP Callback functions.
* warning: This method should not be called for freeing all SMPHeaderInfo type of the objects.
* Only from the callbacks 'HTTPResponseHeaderInfoNotificationCallback'  and  'HTTPRequestHeaderInfoNotificationCallback'  this function should be called.
*
* @param	pHeaderInfo
*			[IN] HTTP Request or Response object callback to be freed.
*
* @return
*			This function returns eHTTP_ERROR_MSG values.
*			SMP_HTTP_SUCCESS - On success.
*			SMP_HTTP_INVALID_PARAM - Invalid parameter on falure.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
void SMPHTTPRequestHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode)
{
	SMPHTTPRequestHeaderInfo* ReqHeader;
	if(SMP_HTTP_SUCCESS == SMPHTTPValidateHeaderInfo(pHeaderInfo))
	{
		if(SMP_HTTP_SUCCESS == SMPHTTPGetRequestHeaderInfo(pHeaderInfo, &ReqHeader))
		{
			StartSMPStreaming(profileId, ConnectionID, ReqHeader);
			DisplayAdditionalHeaders(ReqHeader->pAdditionalHeaders);
			SMPHTTPReleaseHeaderInfo(pHeaderInfo) ;
			return;
		}
	}
}
....

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPReleaseHeaderInfo(SMPHeaderInfo pHeaderInfo);



/**
* This helper function is used retrive the SMPHTTPResponseHeaderInfo object from the 'SMPHeaderInfo callback object' recieved in the HTTP Callback functions.
* Only from the callback 'HTTPResponseHeaderInfoNotificationCallback' this function can be called.
*
* @param	pHeaderInfo
*			[IN] HTTP Response callback object from which to retrive the SMPHTTPResponseHeaderInfo object.
*
* @param	pRespHeaderInfo
*			[OUT] SMPHTTPResponseHeaderInfo structure object. Application should not free this pointer.
*
* @return
*			This function returns eHTTP_ERROR_MSG values.
*			SMP_HTTP_INVALID_PARAM - Invalid parameter on falure.
*			SMP_HTTP_SUCCESS - On success.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
// client app: Get the 200 OK message.  100 continue.. etc
SMPVoid ResponseHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode)
{
	SMPHTTPResponseHeaderInfo* pRespHeader = NULL ;
	if(SMP_HTTP_SUCCESS == SMPHTTPValidateHeaderInfo(pHeaderInfo))
	{
		SMPHTTPGetResponseHeaderInfo(pHeaderInfo, &pRespHeader) ;
	}

	if( pRespHeader->MessageType == SMP_HTTP_OK )
	{
		if( pRespHeader->eMethod == SMP_HTTP_POST_METHOD )
		{
			SMPHTTPCloseConnection(ConnectionID);
		}

		HTTPPrintf("\n200 OK. request response revieved.\n" ) ;
		goto DONE;
	}

	if( pRespHeader->MessageType == SMP_HTTP_CONTINUE ) // this message for HTTP POST, now send Post Data.
	{
		HTTPPrintf("\n100 continue  POST request response revieved. sending the data \n" );
		SMPHTTPSendMoreRequestData(profileId, ConnectionID, 0, SMP_HTTP_POST,  NULL, DERR_NO_ERROR );
		goto DONE;
	}

	// any other error means close the connection.
	SMPHTTPCloseConnection(ConnectionID);

DONE:
	DisplayAdditionalHeaders(pRespHeader->pAdditionalHeaders);
	SMPHTTPReleaseHeaderInfo(pHeaderInfo) ;
}
....

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPGetResponseHeaderInfo(IN SMPHeaderInfo pHeaderInfo, OUT SMPHTTPResponseHeaderInfo** pRespHeaderInfo) ;



/**
* This helper function is used retrive the SMPHTTPRequestHeaderInfo object from the 'SMPHeaderInfo callback object' recieved in the HTTP Callback functions.
* Only from the callback 'HTTPRequestHeaderInfoNotificationCallback'  this function can be called.
*
* @param	pHeaderInfo
*			[IN] HTTP Response callback object from which to retrive the SMPHTTPRequestHeaderInfo object.
*
* @param	pReqHeaderInfo
*			[OUT] SMPHTTPRequestHeaderInfo structure object. Application should not free this pointer.
* @return
*			This function returns eHTTP_ERROR_MSG values.
*			SMP_HTTP_SUCCESS - On success.
*			SMP_HTTP_INVALID_PARAM - Invalid parameter on falure.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
void SMPHTTPRequestHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode)
{
	SMPHTTPRequestHeaderInfo* ReqHeader;
	if(SMP_HTTP_SUCCESS == SMPHTTPValidateHeaderInfo(pHeaderInfo))
	{
		if(SMP_HTTP_SUCCESS == SMPHTTPGetRequestHeaderInfo(pHeaderInfo, &ReqHeader))
		{
			StartSMPStreaming(profileId, ConnectionID, ReqHeader);
			DisplayAdditionalHeaders(ReqHeader->pAdditionalHeaders);
			SMPHTTPReleaseHeaderInfo(pHeaderInfo) ;
			return;
		}
	}
}
....

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPGetRequestHeaderInfo(IN SMPHeaderInfo pHeaderInfo, OUT SMPHTTPRequestHeaderInfo** pReqHeaderInfo);



/**
* This helper function is used validate  the 'SMPHeaderInfo callback object' recieved in the HTTP Callback functions.
* Only from the callbacks 'HTTPResponseHeaderInfoNotificationCallback'  and  'HTTPRequestHeaderInfoNotificationCallback'  this function ca be called.
*
* @param	pHeaderInfo
*			[IN] HTTP Request or Response callback object.
*
* @return
*			This function returns eHTTP_ERROR_MSG values.
*			SMP_HTTP_SUCCESS - On success.
*			SMP_HTTP_INVALID_PARAM - Invalid parameter on falure.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
void SMPHTTPRequestHeaderNotificationCallback(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode)
{
	SMPHTTPRequestHeaderInfo* ReqHeader = NULL  ;
	if(SMP_HTTP_SUCCESS == SMPHTTPValidateHeaderInfo(pHeaderInfo))
	{
		if(SMP_HTTP_SUCCESS == SMPHTTPGetRequestHeaderInfo(pHeaderInfo, &ReqHeader))
		{
			StartSMPStreaming(profileId, ConnectionID, ReqHeader);
			DisplayAdditionalHeaders(ReqHeader->pAdditionalHeaders);
			SMPHTTPReleaseHeaderInfo(pHeaderInfo) ;
			return;
		}
	}
}
....

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPValidateHeaderInfo(IN SMPHeaderInfo pHeaderInfo);



/**
* This helper function is used get the number (count) of additional headers in SMPHeaderInfo object.
*
* @param	pHeaderList
*			[IN] HTTP additional headers list object.
*
* @return
*			This function returns SMPInt values.
*			Headers Count - On success.
*			SMP_HTTP_INVALID_PARAM - Invalid parameter on falure.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
SMPVoid DisplayAdditionalHeaders(SMPHeaderInfo pAddResHeader)
{
	SMPInt i = 1 ;
	SMPChar* pMsgHeader = NULL ;
	SMPChar* pMsgHeaderVal = NULL ;
	SMPInt iLen  = SMPHTTPGetAdditionalHeadersCount(pAddResHeader) ;

	while(i<=iLen)
	{
		if ( SMPHTTPGetAdditionalHeaders(pAddResHeader, i++, &pMsgHeader, &pMsgHeaderVal ) != SMP_HTTP_SUCCESS )
			break ;
		HTTPWPrintf((SMPChar*)_T("\n%s: %s\n"), (SMPChar*)pMsgHeader, (SMPChar*)pMsgHeaderVal );
		pMsgHeader = NULL ;
		pMsgHeaderVal = NULL ;
	}
}
....
* @endcode
*
*/
SMPInt SMPHTTPGetAdditionalHeadersCount(IN SMPHeaderInfo pHeaderList ) ;



/**
* This helper function is used get the header value of given header tag from the additional headers in SMPHeaderInfo object.
*
* @param	pHeaderList
*			[IN] HTTP additional headers list object.
*
* @param	pMsgHeader
*			[IN] Header tag string for for which corresponding header value to be retrived.
*
* @return
*			This function returns SMPChar* value. Application should not free this pointer.
*			Header value string - On success.
*			NULL - on falure.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
SMPString*  SendFileThruGet::GetDlnaHeaders( SMPHeaderInfo pAdditionalHeaders , SMPChar* pTag)
{
	SMPChar* pTagChVal= NULL ;

	pTagChVal = SMPHTTPGetAdditionalHeaderValue(pAdditionalHeaders,  pTag );

	if (pTagChVal)
		return new SMPString(pTagChVal);

	return 	NULL ;
}

pTagVal = GetDlnaHeaders(headerInfo->pAdditionalHeaders, _T("getcontentFeatures.dlna.org"));
pTagVal = GetDlnaHeaders(headerInfo->pAdditionalHeaders, _T("TimeSeekRange.dlna.org"));
....
* @endcode
*
*/
SMPChar* SMPHTTPGetAdditionalHeaderValue(IN SMPHeaderInfo pHeaderList,  INCONST SMPChar* pMsgHeader );



/**
* This helper function is used get the header tag and value for the given index from the additional headers in SMPHeaderInfo object.
*
* @param	pHeaderList
*			[IN] HTTP additional headers list object.
*
* @param	iIndex
*			[IN] header value at 'index' (>0) within the SMPHeaderInfo list to be retrieved.
*
* @param	pMsgHeader
*			[OUT] Header tag string. Application should not free this pointer.
*
* @param	pMsgHeaderVal
*			[OUT] Header tag value string. Application should not free this pointer.
*
* @return
*			This function returns eHTTP_ERROR_MSG values.
*			SMP_HTTP_SUCCESS - On success.
*			SMP_HTTP_INVALID_PARAM - Invalid parameter on falure.
*			SMP_HTTP_FAILURE - Unknown error on falure.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
SMPVoid DisplayAdditionalHeaders(SMPHeaderInfo pAddResHeader)
{
	SMPInt i = 1 ;
	SMPChar* pMsgHeader = NULL ;
	SMPChar* pMsgHeaderVal = NULL ;
	SMPInt iLen  = SMPHTTPGetAdditionalHeadersCount(pAddResHeader) ;

	while(i<=iLen)
	{
		if ( SMPHTTPGetAdditionalHeaders(pAddResHeader, i++, &pMsgHeader, &pMsgHeaderVal ) != SMP_HTTP_SUCCESS )
			break ;
		HTTPWPrintf((SMPChar*)_T("\n%s: %s\n"), (SMPChar*)pMsgHeader, (SMPChar*)pMsgHeaderVal );
		pMsgHeader = NULL ;
		pMsgHeaderVal = NULL ;
	}
}
....
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPGetAdditionalHeaders(IN SMPHeaderInfo pHeaderList,  IN SMPInt iIndex, OUT SMPChar** pMsgHeader, OUT SMPChar** pMsgHeaderVal ) ;



/**
* This helper function is used build the additional headers. User must pass the header tag and value srings to this function.
* The passed header tag and value strings are duplicated within the pHeaderList object.
*
* @param	pHeaderList
*			[INOUT] HTTP additional headers list object.
*
* @param	pMsgHeader
*			[OUT] Header tag string to be added.
*
* @param	pMsgVal
*			[IN] Header tag value string to be added.
*
* @return
*			This function returns eHTTP_ERROR_MSG values.
*			SMP_HTTP_SUCCESS - On success.
*			SMP_HTTP_INVALID_PARAM - Invalid parameter on falure.
*			SMP_HTTP_FAILURE - Unknown error on falure.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code
SMPVoid DisplayAdditionalHeaders(SMPHeaderInfo pAddResHeader)
{
	SMPInt i = 1 ;
	SMPChar* pMsgHeader = NULL ;
	SMPChar* pMsgHeaderVal = NULL ;
	SMPHeaderInfo pHeaderList = NULL;
	...
	SMPInt iLen  = SMPHTTPAddAdditionalHeaderValue(pHeaderList, pMsgHeader, pMsgHeaderVal) ;

	...

	while(i<=iLen)
	{
		if ( SMPHTTPGetAdditionalHeaders(pAddResHeader, i++, &pMsgHeader, &pMsgHeaderVal ) != SMP_HTTP_SUCCESS )
			break ;
		HTTPWPrintf((SMPChar*)_T("\n%s: %s\n"), (SMPChar*)pMsgHeader, (SMPChar*)pMsgHeaderVal );
		pMsgHeader = NULL ;
		pMsgHeaderVal = NULL ;
	}
}
....
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPAddAdditionalHeaderValue(INOUT SMPHeaderInfo pHeaderList,  INCONST SMPChar* pMsgHeader , INCONST SMPChar* pMsgVal );



/**
* This Helper API is used to free the connection information returned by the SMPHTTPStartHTTPProfile API.
*
* @param	pConnInfo
*			[IN] connection information returned by the SMPHTTPStartHTTPProfile API.
*
* @return
*			This function returns eHTTP_ERROR_MSG values.
*			SMP_HTTP_SUCCESS - always returns success.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code

{
	SMPConnInfo pConnInfo = NULL ;
	eErr = SMPHTTPStartHTTPProfile( pClientHandlers,
	SMP_HTTP_CLIENT_PROFILE,
	ServerIPAddr,
	nServerPort,
	&pConnInfo ) ;

	if ( result != SMP_HTTP_SUCCESS )
		return FALSE;

	SMPInt iCount = SMPHTTPGetConnProfilesCount(pConnInfo) ;
	if(iCount <= 0 )
		return FALSE ;

	//For the Client profile, there will be only one pair of ConnectionID and ProfileID
	SMPHTTPGetConnectionInfo(pConnInfo, 1, &ConnectionID, &ProfileID, NULL ) ;
	SMPHTTPFreeConnectionInfo(pConnInfo) ;
}

....
* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPFreeConnectionInfo(IN SMPConnInfo pConnInfo) ;


/**
* This Helper API is used to get the connection information's returned by the SMPHTTPStartHTTPProfile API.
* This API will return the pair of connection ID, profileID and IPAddress of the NetworkInferface for the given index(>1)
*
* @param	pConnInfo
*			[IN] connection information returned by the SMPHTTPStartHTTPProfile API.
*
* @param	iIndex
*			[IN] Index to the SMPConnInfo object to get one of Network Interface connection information.
*			This value should be always greater than 0. ZERO or less is invalid.

* @param	piConnectionID
*			[OUT] Connection ID to the network interface.
*
* @param	piProfileID
*			[OUT] Profile ID to the network interface.
*
* @param	pszIPAdress
*			[OUT] IP Address of the network interface.
*
* @return
*			This function returns eHTTP_ERROR_MSG values.
*			SMP_HTTP_SUCCESS - On success.
*			SMP_HTTP_INVALID_PARAM - On Invalid parameter.
*			SMP_HTTP_FAILURE  - On failure.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code

{
	SMPConnInfo pConnInfo = NULL ;
	eErr = SMPHTTPStartHTTPProfile( pClientHandlers,
	SMP_HTTP_CLIENT_PROFILE,
	ServerIPAddr,
	nServerPort,
	&pConnInfo ) ;

	if ( result != SMP_HTTP_SUCCESS )
		return FALSE;

	SMPInt iCount = SMPHTTPGetConnProfilesCount(pConnInfo) ;
	if(iCount <= 0 )
		return FALSE ;

	//For the Client profile, there will be only one pair of ConnectionID and ProfileID
	SMPHTTPGetConnectionInfo(pConnInfo, 1, &ConnectionID, &ProfileID, NULL ) ;
	SMPHTTPFreeConnectionInfo(pConnInfo) ;
}

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPGetConnectionInfo(IN SMPConnInfo pConnInfo, IN SMPInt iIndex, OUT SMPInt* piConnectionID, OUT SMPInt *piProfileID, OUT SMPChar** pszIPAdress )  ;



/**
* This Helper API is used to get the count of Network Interface's connections started.
*
* @param	pConnInfo
*			[IN] connection information returned by the SMPHTTPStartHTTPProfile API.
*
* @return	SMPInt - Returns the Count of Network Interface's connections started. ZERO on Error.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code

{
	SMPConnInfo pConnInfo = NULL ;
	eErr = SMPHTTPStartHTTPProfile( pClientHandlers,
	SMP_HTTP_CLIENT_PROFILE,
	ServerIPAddr,
	nServerPort,
	&pConnInfo ) ;

	if ( result != SMP_HTTP_SUCCESS )
		return FALSE;

	SMPInt iCount = SMPHTTPGetConnProfilesCount(pConnInfo) ;
	if(iCount <= 0 )
		return FALSE ;

	//For the Client profile, there will be only one pair of ConnectionID and ProfileID.
	SMPHTTPGetConnectionInfo(pConnInfo, 1, &ConnectionID, &ProfileID, NULL ) ;
	SMPHTTPFreeConnectionInfo(pConnInfo) ;
}

* @endcode
*
*/
SMPInt SMPHTTPGetConnProfilesCount(IN SMPConnInfo pConnInfo ) ;

/**
* This Helper API is used to add new conneciton info if already some connection infos available.
*
* @param	pConnInfo
*			[IN/OUT] connection information returned by the SMPHTTPStartHTTPProfile API.
*
* @param	pNewConnInfo
*			[IN] new  connection information returned by the SMPHTTPStartHTTPProfile API.
*
* @return	SMPInt - Returns the Count of Network Interface's connections started. ZERO on Error.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code

{
	SMPConnInfo pConnInfo = NULL ;
	SMPConnInfo pConnInfo = NULL;
	SMPConnInfo pNewConnInfo = NULL;

	eErr = SMPHTTPStartHTTPProfile( pClientHandlers,
	SMP_HTTP_CLIENT_PROFILE,
	ServerIPAddr,
	nServerPort,
	&pConnInfo ) ;

	if ( result != SMP_HTTP_SUCCESS )
		return FALSE;

	SMPHTTPAddConnInfo(pConnInfo ,pNewConnInfo  );

	SMPInt iCount = SMPHTTPGetConnProfilesCount(pConnInfo) ;
	if(iCount <= 0 )
		return FALSE ;

	//For the Client profile, there will be only one pair of ConnectionID and ProfileID.
	SMPHTTPGetConnectionInfo(pConnInfo, 1, &ConnectionID, &ProfileID, NULL ) ;
	SMPHTTPFreeConnectionInfo(pConnInfo) ;
}

* @endcode
*
*/
SMPInt SMPHTTPAddConnInfo(IN OUT SMPConnInfo pConnInfo ,IN SMPConnInfo pNewConnInfo  );

/**
* This Helper API is used to remove connection info the given index.
*
* @param	pConnInfo
*			[IN/OUT] connection information returned by the SMPHTTPStartHTTPProfile API.
*
* @param	iIndex
*			[IN] index of the info.
*
* @return	SMPInt - Returns the Count of Network Interface's connections started. ZERO on Error.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code

{
	SMPConnInfo pConnInfo = NULL ;
	SMPConnInfo pConnInfo = NULL;
	SMPConnInfo pNewConnInfo = NULL;

	eErr = SMPHTTPStartHTTPProfile( pClientHandlers,
	SMP_HTTP_CLIENT_PROFILE,
	ServerIPAddr,
	nServerPort,
	&pConnInfo ) ;

	if ( result != SMP_HTTP_SUCCESS )
		return FALSE;

	SMPHTTPAddConnInfo(pConnInfo ,pNewConnInfo  );
	...
	SMPHTTPRemoveConnectionInfo(pConnInfo, 2);

	SMPInt iCount = SMPHTTPGetConnProfilesCount(pConnInfo) ;
	if(iCount <= 0 )
		return FALSE ;

	//For the Client profile, there will be only one pair of ConnectionID and ProfileID.
	SMPHTTPGetConnectionInfo(pConnInfo, 1, &ConnectionID, &ProfileID, NULL ) ;
	SMPHTTPFreeConnectionInfo(pConnInfo) ;
}

* @endcode
*
*/
eHTTP_ERROR_MSG SMPHTTPRemoveConnectionInfo(IN SMPConnInfo *pConnInfo, IN SMPInt iIndex);


/**
* This API is used to get the number of transfered bytes count for the given connection profile.
* This is mainly used by the GetTransferProgress Action.
*
* @param	iProfileID
*			[IN] Profile ID of the connection.
*
* @return	SMPInt - Returns the number of transfered bytes count for the given connection profile.
*
* @ingroup SMPHTTPCommon
* @see
*
* <p><b>Example:</b>
* @code

void
SMPHTTPSendResponseNotification(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode)
{
	BufferPtr pBuffer[SMP_PACKET_SIZE+1] = {0, };
	SMPBool bEndOfMessage = FALSE ;

	size_t nRead = 0 ;
	if( !fp  )
		return ;

	SMPInt iLen = SMPHTTPGetTransferBytesCount(profileId);
	SMPPrintf("Till now sent buffer len = [%d] ", iLen );

	nRead = fread( pBuffer, sizeof( BufferPtr ), SMP_PACKET_SIZE, fp );
	if( nRead <= 0 )
	{
		fclose(fp);
		fp = NULL ;
		bEndOfMessage = TRUE ;
	}
	//Sendig the packets...
	SMPHTTPSendPacket(profileId, ConnectionID, pBuffer, (SMPInt)nRead, bEndOfMessage) ;
}

* @endcode
*
*/
SMPUint64 SMPHTTPGetTransferBytesCount(IN SMPInt iProfileID);

#ifdef __cplusplus
	}
#endif

#endif //SMP_HTTP_UI_LIB_H

