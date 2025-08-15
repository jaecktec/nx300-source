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
* @file		HTTP.h
* @brief		SMP HTTP macros.
* @author	Hochul Shin (darkblue@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTP_H
#define HTTP_H

#include "SMPString.h"

typedef  enum enum_HTTP_Transport_Type { HTTP_TCP, HTTP_UDP, HTTP_MULTICAST } HTTPTransportType;

typedef enum enum_request_type { HTTP_GET=1, HTTP_HEAD=2, HTTP_POST=4, HTTP_SUBSCRIBE=8, HTTP_UNSUBSCRIBE=16, HTTP_NOTIFY=32 } HTTPRequstType;

typedef enum enum_HTTPRMode { HEADERONLY= 0 , NORMALBODY = 1, CHUNKEDBODY = 2, IMMEDIATE_CLOSE_BODY = 3 ,IMPROPER_BODY = 4} HTTPRMode;
typedef enum enum_HTTPRState { RHEADER=0, CHEADER=1, DONE=2, CONCURRUNT = 3, NO_BODY =4  } HTTPRState;


#define METHOD_CALLBACK 		_T("CALLBACK" )
#define METHOD_SID 				_T("SID" )
#define METHOD_NT					_T("NT" )
#define METHOD_SOAPACTION	_T("SOAPACTION" )
#define METHOD_USN				_T("USN" )
#define METHOD_SERVER			_T("SERVER")
#define METHOD_TIMEOUT			_T("TIMEOUT")
#define METHOD_SEQ			_T("SEQ")
#define METHOD_SVCID			_T("SVCID")
#define METHOD_LVL			_T("LVL")
#define METHOD_NTS			_T("NTS")
#define METHOD_HOST			_T("HOST")
#define METHOD_CONTENTLENGTH			_T("Content-Length")
#define METHOD_DATE			_T("Date")
#define METHOD_CACHECONTROL			_T("CACHE-CONTROL")
#define METHOD_EXT			_T("EXT")
#define METHOD_LOCATION			_T("LOCATION")
#define METHOD_CONNECTION			_T("CONNECTION")
#define METHOD_MX			_T("MX")
#define METHOD_MAN			_T("MAN")
#define METHOD_ST			_T("ST")
#define METHOD_USERAGENT _T("USER-AGENT")
#define METHOD_ACCESSMETHOD _T("Access-Method")

#define METHOD_CALLBACK_WITHCOLON		_T("CALLBACK:" )
#define METHOD_SID_WITHCOLON 				_T("SID:" )
#define METHOD_NT_WITHCOLON 					_T("NT:" )
#define METHOD_SOAPACTION_WITHCOLON 	_T("SOAPACTION:" )
#define METHOD_USN_WITHCOLON 				_T("USN:" )
#define METHOD_SERVER_WITHCOLON 			_T("SERVER:")
#define METHOD_TIMEOUT_WITHCOLON 			_T("TIMEOUT:")
#define METHOD_SEQ_WITHCOLON 			_T("SEQ:")
#define METHOD_SVCID_WITHCOLON 		_T("SVCID:")
#define METHOD_LVL_WITHCOLON 			_T("LVL:")
#define METHOD_NTS_WITHCOLON 			_T("NTS:")
#define METHOD_HOST_WITHCOLON			_T("HOST:")
#define METHOD_CONTENTLENGTH_WITHCOLON 			_T("Content-Length:")
#define METHOD_DATE_WITHCOLON 			_T("Date:")
#define METHOD_CACHECONTROL_WITHCOLON 			_T("CACHE-CONTROL:")
#define METHOD_EXT_WITHCOLON 			_T("EXT:")
#define METHOD_LOCATION_WITHCOLON			_T("LOCATION:")
#define METHOD_CONNECTION_WITHCOLON 			_T("CONNECTION:")
#define METHOD_MX_WITHCOLON 			_T("MX:")
#define METHOD_MAN_WITHCOLON 				_T("MAN:")
#define METHOD_ST_WITHCOLON 				_T("ST:")
#define METHOD_USERAGENT_WITHCOLON _T("USER-AGENT:")

#define METHOD_CALLBACK_WITHCOLON_AND_SPACE 		_T("CALLBACK: " )
#define METHOD_SID_WITHCOLON_AND_SPACE  				_T("SID: " )
#define METHOD_NT_WITHCOLON_AND_SPACE 					_T("NT: " )
#define METHOD_SOAPACTION_WITHCOLON_AND_SPACE 	_T("SOAPACTION: " )
#define METHOD_USN_WITHCOLON_AND_SPACE 				_T("USN: " )
#define METHOD_SERVER_WITHCOLON_AND_SPACE 			_T("SERVER: ")
#define METHOD_TIMEOUT_WITHCOLON_AND_SPACE 			_T("TIMEOUT: ")
#define METHOD_SEQ_WITHCOLON_AND_SPACE 			_T("SEQ: ")
#define METHOD_SVCID_WITHCOLON_AND_SPACE 		_T("SVCID: ")
#define METHOD_LVL_WITHCOLON_AND_SPACE 			_T("LVL: ")
#define METHOD_NTS_WITHCOLON_AND_SPACE 			_T("NTS: ")
#define METHOD_HOST_WITHCOLON_AND_SPACE 			_T("HOST: ")
#define METHOD_CONTENTLENGTH_WITHCOLON_AND_SPACE 			_T("Content-Length: ")
#define METHOD_DATE_WITHCOLON_AND_SPACE 			_T("Date: ")
#define METHOD_CACHECONTROL_WITHCOLON_AND_SPACE 			_T("CACHE-CONTROL: ")
#define METHOD_EXT_WITHCOLON_AND_SPACE 			_T("EXT: ")
#define METHOD_LOCATION_WITHCOLON_AND_SPACE 			_T("LOCATION: ")
#define METHOD_CONNECTION_WITHCOLON_AND_SPACE 			_T("CONNECTION: ")
#define METHOD_MX_WITHCOLON_AND_SPACE 			_T("MX: ")
#define METHOD_MAN_WITHCOLON_AND_SPACE 				_T("MAN: ")
#define METHOD_ST_WITHCOLON_AND_SPACE 				_T("ST: ")
#define METHOD_USERAGENT_WITHCOLON_SPACE _T("USER-AGENT: ")

#define METHOD_TIMEOUT_WITH_Second			_T("TIMEOUT: Second-")
#define HTTP_ZERO_CONTENT_LENGTH			_T("Content-Length: 0")
#define HTTP_CONNECTION_CLOSE	_T("connection: close")
#define HTTP_CACHECONTROL_MAXAGE	_T("CACHE-CONTROL: max-age=")

#define HTTP_URL_TAG_START			_T("http://")
#define HTTP_COLON			_T(":")
#define HTTP_DOUBLE_COLON			_T("::")
#define HTTP_HEADER_END_LINE 					_T("\r\n")
#define HTTP_CHUNKED 					_T("chunked\r\n")
#define HTTP_INFINITY 					(9999999999999999LL)

#define UDPSERVERPORT  (24234)
#define RECEIVEBUFFERSIZE	(4096)
#define MAX_INCOMING_CONNECTION (10)
#define IN
#define OUT
#define INOUT
#define DEFAULT_HTTP_PORT	(80)
//extern SMPString  g_strDefaultURL;   // 20081113 wsyoon

/**
HTTP error codes
*/
#define HTTP_CONTINUE				(100)
#define HTTP_OK						(200)
#define HTTP_PARTIAL				(206)
#define HTTP_BAD_REQUEST			(400)
#define HTTP_UNAUTHORISED			(401)
#define HTTP_INVALID_ARGS			(402)
#define HTTP_NOT_FOUND				(404)
#define HTTP_METHOD_NOT_ALLOWED		(405)
#define HTTP_NOT_ACCEPTABLE			(406)
#define HTTP_PRECONDITION_FAILED	(412)
#define HTTP_RANGE_NOT_SATISFIABLE	(416)
#define HTTP_INTERNAL_ERROR			(500)
#define HTTP_ACTION_FAILED			(501)
#define HTTP_TRANSITION_NOT_AVAILABLE (701)

#define HTTP_ILLEGAL_SEEK_TARGET	(711)   //wsyoon
#define HTTP_ILLEGAL_MIMETYPE		(714)

#define NO_SSDP_RESPONSE (0)
#define SSDP_RESPONSE (1)

#define HTTP10_1xx		_T("HTTP/1.0 1")
#define HTTP11_1xx		_T("HTTP/1.1 1")
#define HTTP10_204		_T("HTTP/1.0 204")
#define HTTP11_204		_T("HTTP/1.1 204")
#define HTTP10_304		_T("HTTP/1.0 304")
#define HTTP11_304		_T("HTTP/1.1 304")

#define HTTP_1_1									_T("HTTP/1.1")
#define HTTP_PRECONDITION_ERROR				_T("HTTP/1.1 412 Precondition Failed")
#define HTTP_BAD_REQUEST_ERROR				_T("HTTP/1.1 400 Bad Request")
#define HTTP_INTERNAL_SERVER_ERROR      		_T("HTTP/1.1 500 Internal Server Error" )
#define HTTP_UNAUTHORISED_ERROR				_T("HTTP/1.1 401 Unauthorised")
#define HTTP_INVALID_ARGS_EROR				_T("HTTP/1.1 402 Invalid Args")
#define HTTP_NOT_FOUND_ERROR					_T("HTTP/1.1 404 Not Found")
#define HTTP_METHOD_NOT_ALLOWED_ERROR					_T("HTTP/1.1 405 Method Not Allowed")
#define HTTP_NOT_ACCEPTABLE_ERROR			_T("HTTP/1.1 406 Not Acceptable")
#define HTTP_RANGE_NOT_SATISFIED_ERROR	_T("HTTP/1.1 416 Requested Range Not Satisfiable")
#define HTTP_CONTENT_TYPE						_T("Content-Type: text/xml; charset=\"utf-8\"")

/**
supported mime types
*/
#define HTTP_MIME_TYPE_TEXT  _T(" text/xml; charset=\"utf-8\"")
#define HTTP_MIME_TYPE_HTML   _T("text/html; charset=utf-8")
#define HTTP_MIME_TYPE_MP3    _T("audio/mpeg")
#define HTTP_MIME_TYPE_MPA    _T("audio/MPA")
#define HTTP_MIME_TYPE_WMA    _T("audio/x-ms-wma")
#define HTTP_MIME_TYPE_AAC    _T("audio/mp4")
#define HTTP_MIME_TYPE_AAC_2  _T("audio/x-aac")
#define HTTP_MIME_TYPE_AC3    _T("audio/x-ac3")
#define HTTP_MIME_TYPE_LPCM   _T("audio/L16")
#define HTTP_MIME_TYPE_LPCM_2 _T("audio/lpcm")
#define HTTP_MIME_TYPE_WAV    _T("audio/x-wav")
#define HTTP_MIME_TYPE_WAV_2  _T("audio/wav")
#define HTTP_MIME_TYPE_JPG    _T("image/jpeg")
#define HTTP_MIME_TYPE_GIF    _T("image/gif")
#define HTTP_MIME_TYPE_PNG    _T("image/png")
#define HTTP_MIME_TYPE_TIFF   _T("image/tiff")
#define HTTP_MIME_TYPE_OCTET  _T("application/octet-stream")
#define HTTP_MIME_TYPE_M3U	  _T("audio/x-mpegurl")
#define HTTP_MIME_TYPE_YUV    _T("image/x-ycbcr-yuv420")
#define HTTP_MIME_TYPE_AVI_2    _T("video/x-msvideo")
#define HTTP_MIME_TYPE_AVI_3	_T("video/avi")
#define HTTP_MIME_TYPE_AVI		_T("video/x-divx")		// Anyview
#define HTTP_MIME_TYPE_ASF    _T("video/x-ms-asf")
#define HTTP_MIME_TYPE_MPG    _T("video/mpeg")
#define HTTP_MIME_TYPE_MPG_2  _T("video/MP1S")
#define HTTP_MIME_TYPE_MPG2   _T("video/mpeg2")
#define HTTP_MIME_TYPE_MPG4_2 _T("video/MP4V-ES")
#define HTTP_MIME_TYPE_MPG4   _T("video/mp4")
#define HTTP_MIME_TYPE_ADTS   _T("audio/vnd.dlna.adts")
//#define HTTP_MIME_TYPE_MPG4_DLINK  _T("video/x-msvideo")
#define HTTP_MIME_TYPE_DVD    _T("video/dvd")
#define HTTP_MIME_TYPE_WVX    _T("video/x-ms-wvx")
#define HTTP_MIME_TYPE_WMV    _T("video/x-ms-wmv")
//#define HTTP_MIME_TYPE_M4A    _T("audio/x-m4a")
#define HTTP_MIME_TYPE_M4A    _T("audio/mp4")
#define HTTP_MIME_TYPE_M4A_2  _T("audio/3gpp")
#define HTTP_MIME_TYPE_AIF    _T("audio/x-aiff")
#define HTTP_MIME_TYPE_AIF_2  "_T(audio/aiff")
#define HTTP_MIME_TYPE_FLAC   _T("audio/x-flac")
#define HTTP_MIME_TYPE_FLAC_2 _T("audio/flac")
#define HTTP_MIME_TYPE_OGG    _T("application/ogg")
#define HTTP_MIME_TYPE_OGG_2  _T("audio/x-ogg")
#define HTTP_MIME_TYPE_CSS    _T("text/css")
#define HTTP_MIME_TYPE_JS	  _T("text/javascript")
#define HTTP_MIME_TYPE_BMP    _T("image/bmp")
#define HTTP_MIME_TYPE_MSDVR  _T("video/x-ms-dvr")
#define DLNA_MIME_TYPE_TS     _T("video/vnd.dlna.mpeg-tts")
#define HTTP_MIME_TYPE_XVID   _T("video/x-xvid")
#define HTTP_MIME_TYPE_M4V    _T("video/x-m4v")
#define HTTP_MIME_TYPE_AUDM2B _T("audio/mpeg")     // .mp2 files
#define HTTP_MIME_TYPE_AUDM2A _T("audio/x-mpeg")   // .mp2 files
#define HTTP_MIME_TYPE_MP1A   _T("audio/mp1")      // .mp1 files
#define HTTP_MIME_TYPE_MP1B   _T("audio/mpeg")     // .mp1 files

#define HTTP11_200OK		       _T("HTTP/1.1 200 OK")


#define HTTP_UPNP_SERVER_ID 		_T("Rex 1.0, UPnP/1.0, Samsung UPnP SDK/1.0")
#define HTTP_USER_AGENT				_T("Samsung User-Agent DLNADOC/1.50")
#define UPNP_SERVER_ID				_T("SHP, UPnP/1.0, Samsung UPnP SDK/1.0")

#endif // HTTP_H

