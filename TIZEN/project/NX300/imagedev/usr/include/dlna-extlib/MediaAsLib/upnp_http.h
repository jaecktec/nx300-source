/**
* This program is subject to copyright protection in
* accordance with the applicable law. It must not, except
* where allowed by law, by any means or in any form be
* reproduced, distributed or lent. Moreover, no part
* of the program may be used, viewed, printed, disassembled
* or otherwise interfered with in any form, except where
* allowed by law, without the express written consent
* of the copyright holder.
*
* Copyright (C) 2004 Samsung Elec
* All Rights Reserved.
*/

/*! @file		upnp_http.h
*	@brief		Header file of http server
*	@version	1.0
*	@date		04/2004
*/

#ifndef UPNP_HTTP_H
#define UPNP_HTTP_H

#include "upnp_compatibility_layer.h"

#include "upnp_string.h"
#include "upnp_fileio.h"

#ifndef UPNP_MEDIASERVER
#define CLIENT_NAMES int
#else
#include "../server/common/upnp_client_db.h"
#endif


/**
	error/OK return codes
*/
#define HTTP_KEEP_CONNECTION	0
#define HTTP_KILL_CONNECTION	1
#define HTTP_DISCONNECTED		2


#ifdef BREW_APPLICATION
#define HTTP_INFINITY 99999999999L
#else
#define HTTP_INFINITY 9999999999999999LL
#endif

// default buffer size for HTTP messages
#if defined (BREW_APPLICATION) || defined (UPNP_CONTROLPOINT) || defined (UPNP_MEDIARENDERER)
// DLNA requests a size of 4096 for CPs
#define HTTP_BUFFER_SIZE 4096
#else
#define HTTP_BUFFER_SIZE 1024
#endif

/**
	enumeration of supported HTTP commands
*/

typedef enum enum_request_type { HTTP_GET=1, HTTP_HEAD=2, HTTP_POST=4, HTTP_SUBSCRIBE=8, HTTP_UNSUBSCRIBE=16, HTTP_NOTIFY=32 } HTTPRequstType; 


// cache all important data for streaming files
typedef struct st_FILECACHE {
	char *strFilename;
	char *strURL;
	char cType;
	UPNP_FILE *fd_start;
	UPNP_FILE *fd_end;
	long nDuration;
	longlong fd_startpos;
	longlong fd_endpos;
	longlong nSize;
} FILECACHE;



/**
	main struct which is pased as a param to all HTTP routines and holds all necessary information for one 
	server <-> client communication
*/
typedef struct st_HTTP_Info {
	SOCKET clientSocket;
	HTTPRequstType eHTTPRequestType;
	char strURL[1024];
	int nVersion;
	char *strBody;
	longlong nContentLength;
	boolean bCloseConnection;
	char *strMimeType;
	char *strUserAgent;
	char strClientIP[18];
	int clientName;  // id to client DB
	char strURLBase[128];
	char strRTPBase[128];
	char strHeader[HTTP_BUFFER_SIZE];
	char strAdditionalFields[1024]; // for return header
	long nDuration;
	longlong nRangeStart;
	longlong nRangeEnd;
	longlong nRangeTotal;
	unsigned char DLNA_VERSION; // set to 0 for non DLNA, 10 for 1.0, 15 for 1.5
	FILECACHE *pFileCache;
#ifdef DTCP_IP
	int bDTCP;
#endif
} HTTP_Info;


// struct to start HTTP server
typedef struct st_HTTPServerData {
    //int nStatus;
    SOCKET socket;
	char strIP[16]; // always format nnn.nnn.nnn.nnnn
	int nPort;
	int nRTPPort;
} HTTPServerData;

/**
	supported mime types
*/
#define HTTP_MIME_TYPE_TEXT  " text/xml; charset=\"utf-8\""
#define HTTP_MIME_TYPE_HTML   "text/html; charset=utf-8"
#define HTTP_MIME_TYPE_MP3    "audio/mpeg"
#define HTTP_MIME_TYPE_MPA    "audio/MPA"
#define HTTP_MIME_TYPE_WMA    "audio/x-ms-wma"
#define HTTP_MIME_TYPE_AAC    "audio/mp4"
#define HTTP_MIME_TYPE_AAC_2  "audio/x-aac"
#define HTTP_MIME_TYPE_AC3    "audio/x-ac3"
#define HTTP_MIME_TYPE_LPCM   "audio/L16"
#define HTTP_MIME_TYPE_LPCM_2 "audio/lpcm"
#define HTTP_MIME_TYPE_WAV    "audio/x-wav"
#define HTTP_MIME_TYPE_WAV_2  "audio/wav"
#define HTTP_MIME_TYPE_JPG    "image/jpeg"
#define HTTP_MIME_TYPE_GIF    "image/gif"
#define HTTP_MIME_TYPE_PNG    "image/png"
#define HTTP_MIME_TYPE_TIFF   "image/tiff"
#define HTTP_MIME_TYPE_OCTET  "application/octet-stream"
#define HTTP_MIME_TYPE_M3U	  "audio/x-mpegurl"
#define HTTP_MIME_TYPE_YUV    "image/x-ycbcr-yuv420"
#define HTTP_MIME_TYPE_AVI_2    "video/x-msvideo"
#define HTTP_MIME_TYPE_AVI_3	"video/avi"
#define HTTP_MIME_TYPE_AVI		"video/x-divx"		// Anyview
#define HTTP_MIME_TYPE_ASF    "video/x-ms-asf"
#define HTTP_MIME_TYPE_MPG    "video/mpeg"
#define HTTP_MIME_TYPE_MPG_2  "video/MP1S"
#define HTTP_MIME_TYPE_MPG2   "video/mpeg2"
#define HTTP_MIME_TYPE_MPG4_2 "video/MP4V-ES"
#define HTTP_MIME_TYPE_MPG4   "video/mp4"
#define HTTP_MIME_TYPE_ADTS   "audio/vnd.dlna.adts"
//#define HTTP_MIME_TYPE_MPG4_DLINK  "video/x-msvideo"
#define HTTP_MIME_TYPE_DVD    "video/dvd"
#define HTTP_MIME_TYPE_WVX    "video/x-ms-wvx"
#define HTTP_MIME_TYPE_WMV    "video/x-ms-wmv"
//#define HTTP_MIME_TYPE_M4A    "audio/x-m4a"
#define HTTP_MIME_TYPE_M4A    "audio/mp4"
#define HTTP_MIME_TYPE_M4A_2  "audio/3gpp"
#define HTTP_MIME_TYPE_AIF    "audio/x-aiff"
#define HTTP_MIME_TYPE_AIF_2  "audio/aiff"
#define HTTP_MIME_TYPE_FLAC   "audio/x-flac"
#define HTTP_MIME_TYPE_FLAC_2 "audio/flac"
#define HTTP_MIME_TYPE_OGG    "application/ogg"
#define HTTP_MIME_TYPE_OGG_2  "audio/x-ogg"
#define HTTP_MIME_TYPE_CSS    "text/css"
#define HTTP_MIME_TYPE_JS	  "text/javascript"
#define HTTP_MIME_TYPE_BMP    "image/bmp"
#define HTTP_MIME_TYPE_MSDVR  "video/x-ms-dvr"
#define DLNA_MIME_TYPE_TS     "video/vnd.dlna.mpeg-tts"
#define HTTP_MIME_TYPE_XVID   "video/x-xvid"
#define HTTP_MIME_TYPE_M4V    "video/x-m4v"
#define HTTP_MIME_TYPE_AUDM2B "audio/mpeg"     // .mp2 files
#define HTTP_MIME_TYPE_AUDM2A "audio/x-mpeg"   // .mp2 files
#define HTTP_MIME_TYPE_MP1A   "audio/mp1"      // .mp1 files
#define HTTP_MIME_TYPE_MP1B   "audio/mpeg"     // .mp1 files

// IFA-DEMO 
#define HTTP_MIME_TYPE_TTS   "video/vnd.dlna.mpeg-tts"
/**
	HTTP error codes
*/
#define HTTP_CONTINUE				100
#define HTTP_OK						200
#define HTTP_PARTIAL				206
#define HTTP_BAD_REQUEST			400
#define HTTP_UNAUTHORISED			401
#define HTTP_INVALID_ARGS			402
#define HTTP_NOT_FOUND				404
#define HTTP_NOT_ACCEPTABLE			406
#define HTTP_PRECONDITION_FAILED	412
#define HTTP_RANGE_NOT_SATISFIABLE	416
#define HTTP_INTERNAL_ERROR			500
#define HTTP_ACTION_FAILED			501
#define HTTP_TRANSITION_NOT_AVAILABLE 701

#define HTTP_ILLEGAL_SEEK_TARGET	711   //wsyoon
#define HTTP_ILLEGAL_MIMETYPE		714

#define NO_SSDP_RESPONSE 0
#define SSDP_RESPONSE 1


extern int MAX_CONNECTIONS;  // DEFAULT is 50


void HTTP_build_DLNA_4thfield(char *DLNA_PROFILE,int bByteSeek,int bTimeSeek,int bTranscoded,
							  int bStreaming,int bInteractive,int bBackground,
							  char *strPreFlags, size_t nPreFlags,
							  char *strExtraFlags, size_t nExtraFlags,
							  char *str4thField, size_t n4thFieldLen,
							  char *strUrlShort, size_t nUrlShortLen);
/**
	HTTP_add_header:
	add generic field given in strHeader to HTTP response
*/
void HTTP_add_header(IN OUT HTTP_Info *pHTTP_Info,IN char *strHeader);


/**
	HTTP_set_server_info:
	add server info and EXT field to HTTP response header
*/
void HTTP_set_server_info(IN OUT HTTP_Info *pHTTP_Info);


/**
	HTTP_set_no_cache:
	add no cache pragma to HTTP response header
*/
void HTTP_set_no_cache(IN OUT HTTP_Info *pHTTP_Info);

/**
	HTTP_set_default_user_agent:
	set default user agent for header - if not given in HTTP_Info struct
*/
void HTTP_set_default_user_agent(char *strUserAgent);

/**
	upnp_http_register_handler:
	register a callback function at HTTP server to handle incoming URL requests of a specific type
*/
void upnp_http_register_handler(int (* handler)(HTTP_Info *),int nHttpCommands, char *strURL,int bGetBody);


/**
	upnp_http_set_default_url:
	register a default URL to trigger a callback function for all incoming "/" requests
*/
void upnp_http_set_default_url(char *strURL);

void http_unregister_all_handlers();

/**
	HTTP_get_extension:
	@param IN strFilename:	filename
	@return file extension
*/
char *HTTP_get_extension(char *strFilename);

// for a given protocol info return a file extension
char *HTTP_get_extension_by_mime_type(char *strProtocolInfo);


/**
	HTTP_get_extension:
	@param IN nExtension:	extension from mime type tybel (retrieved through HTTP_get_int_from_extension)
	@return mime type (defined by extension)
*/
//char *HTTP_get_mime_type(char *strFilename); - there are two mime type tables possible
// nTable musst be 0 or 1
char *HTTP_get_mime_type(IN HTTP_Info *pHTTP_Info,char *strExtension,int nTable);


/**
	HTTP_send_chunked_header:
	- sends the HTTP 1.1 chunked header to the client
	@param IN clientSocket:	established socket to the client
*/
int HTTP_send_chunked_header(IN SOCKET clientSocket);

/**
	HTTP_send_chunked_part:
	- sends one chunked part to the client
	@param IN clientSocket:	established socket to the client
	@param IN pPayload:		string which contains the data to be send
*/
int HTTP_send_chunked_part(IN SOCKET clientSocket,
							IN UPnPString *pPayload);

/**
	HTTP_send_chunked_end:
	- sends the chunked termination byte sequence
	@param IN clientSocket:	established socket to the client
*/
int HTTP_send_chunked_end(IN SOCKET clientSocket);

/**
	HTTP_get:
	- get the content for a URL and return it as a UPnPString
	@param IN strURL:	URL of the content
	@return retrieved document
*/
UPnPString *HTTP_get(IN char *strURL);


/**
	HTTP_soap_action:
	- invoke a soap action and return the answer as a UPnPString
	@param IN strURLBase:		base URL of the server
	@param IN strURL:			URL to the action
	@param IN strSoapAction:	UPnP action name
	@param IN strSoapRequest:	Soap request body
*/
UPnPString *HTTP_soap_action(IN char *strURLBase,IN char *strURL,IN char *strSoapAction,IN char *strSoapRequest);


/**
	HTTP_open:
	- open a SOCKET to the server given in the URL
	@param IN strURL:	URL of the server
	@return INVALID_SOCKET or established SOCKET
*/
SOCKET HTTP_open(IN char *strURL);


/**
	HTTP_parse_header_chunked:
	- checks for the chunked keyword in the given header
	@param IN strBuf:	header returned by HTTP server
	@return 0 if no chunked keyword was found, 1 otherwise
*/
int HTTP_parse_header_chunked(IN char *strBuf);

/**
	HTTP_parse_header_size:
	- checks for the content size keyword in the given header
	@param IN strBuf:	header returned by HTTP server
	@return the content size as specified in the header
*/
uint64 HTTP_parse_header_size(IN char *strBuf);


/**
	HTTP_parse_header_response:
	- checks for the HTTP response code and returns the HTTP error code
	@param IN strBuf:	header returned by HTTP server
	@return the HTTP error code of the response (200 for OK)
*/
int HTTP_parse_header_response(char *strBuf);


/**
	HTTP_get_request:
	- sends a HTTP get request for the given URL to the server
	@param IN getSocket:  established SOCKET to the server (use HTTP_open)
	@param IN strURL:     URL which should be retrieved
*/
int HTTP_get_request(SOCKET getSocket,char *strURL,char *strAdditionalFields);

/**
	HTTP_head_request:
	- sends a HTTP head request for the given URL to the server
	@param IN getSocket:  established SOCKET to the server (use HTTP_open)
	@param IN strURL:     URL which should be retrieved
*/
int HTTP_head_request(SOCKET getSocket,char *strURL,char *strAdditionalFields);

int HTTP_get_request_1_0(SOCKET getSocket,char *strURL,char *strAdditionalFields);


/**
	HTTP_send_file_not_found:
	- sends file not found message as a response to a client
	@param IN pHTTP_Info:		pointer to filled in HTTP info struct
*/
int HTTP_send_file_not_found(IN HTTP_Info *pHTTP_Info);


/**
	HTTP_send_access_restriced:
	- sends unauthrized message as a response to a client
	@param IN pHTTP_Info:		pointer to filled in HTTP info struct
*/
int HTTP_send_access_restriced(IN HTTP_Info *pHTTP_Info);

/**
	HTTP_send:
	- sends a HTTP answer to the client dependend on the HTTP_info struct fields
	@param IN pHTTP_Info:		pointer to filled in HTTP info struct
	@param IN strPayload:		data to be send
*/
int HTTP_send(IN HTTP_Info *pHTTP_Info,
  			   IN char *strPayload);


/**
	HTTP_send_header:
	- sends a HTTP X.X header to the client, according to nResponseCode
	@param IN pHTTP_Info:		pointer to filled in HTTP info struct
	@param IN nResponseCode:	response code as HTTP_OK
*/
int HTTP_send_header(IN HTTP_Info *pHTTP_Info,
					  IN int nResponseCode);


/**
	HTTP_send_error_code:
	- sends a HTTP X.X error message to the client, according to nResponseCode
	@param IN pHTTP_Info:		pointer to filled in HTTP info struct
	@param IN nResponseCode:	response code as HTTP_OK
*/
int HTTP_send_error_code(IN HTTP_Info *pHTTP_Info,
						  IN int nResponseCode);


/**
	HTTP_create_server_socket:
	- for a given IP address finds a dynamic port which can be used for the HTTP server
	@param IN pHTTPServerData:	HTTPServerData struct with prefilled port request
*/
void HTTP_create_server_socket(HTTPServerData *pHTTPServerData);



/**
	HTTP_accept
	- starts the HTTP server with an accept loop
	  gets the already opened port as a pointer in the param and loops until this port is set to 0 
	@param IN param:	pointer to a opened SOCKET. HTTP server accepts connections until this SOCKET is closed
*/
THREAD_FUNCTION HTTP_accept(void *param);



/**
	start a HTTP receive thread
*/
THREAD_FUNCTION HTTP_receive(IN void *param);

/**
	receive the body of a HTTP message
*/
UPnPString *HTTP_receive_body(SOCKET getSocket,char *strHead);

/**
	parse HTTP range header requests
*/
void HTTP_get_range_header(char *strHeader,longlong *nRangeStart,longlong *nRangeEnd,int *bRangeIsTime);


/**
    unescape URLs which have been stuffed with several escape sequences
*/
void HTTP_unescape_url(IN OUT char *strURL);
void HTTP_escape_body(unsigned char *strIn,unsigned char *strOut,size_t nOutLen);


// return 0 on failure, headersize in success
int HTTP_get_header(IN SOCKET clientSocket,char *strHeader,int nMaxLen);

// parse time range header
long HTTP_parse_time_range(char *strRange);


// get a file that is send via HTTP POST
int HTTP_receive_file(SOCKET getSocket,char *strHead,char *strFilename);

// overloaded send socket
int upnp_send(SOCKET socket,char *sendBuf,longlong nBufSize);

// overloaded receive socket
int upnp_recv(SOCKET socket,char *recBuf,int nBufSize,int nAttrib);


// for DLNA FLAGS param
void build_transfer_mode_flags(char *strBuf,
							  size_t nBufSize,
							  int bStreaming,
							  int bInteractive,
							  int bBackground);

#endif

