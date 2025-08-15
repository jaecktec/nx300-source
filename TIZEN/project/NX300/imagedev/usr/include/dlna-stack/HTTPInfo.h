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
* @file		HTTPInfo.h
* @brief		This file has declarations for HTTPInfo class.
* @author	Hochul Shin (darkblue@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef HTTPInfo_H
#define HTTPInfo_H


#include "HTTP.h"
#include "SMPType.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


#define HTTP_ERROR_HEADER	_T("\r\nContent-Type: \r\nContent-Length: 0\r\nConnection: close\r\n\r\n")

/*
To store a entire HTTP incoming packet.
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class HTTPInfo : private SMPUncopyable
class HTTPInfo
{

public :

	/**
		* @brief	The default constrcutor for HTTPInfo
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

    HTTPInfo();

	/**
		* @brief	The destructor of HTTPInfo
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

    ~HTTPInfo();

private:
	SMPString *strMimeType;

	stSMPAddress ClientIPAddress;

	SMPString *strClientIPAddress;

	//Mac Address of a Client, Obtained using ARP Cache 
	SMPString *strClientMACAddress; //satish

	SMPPort ClientPort;

	HSMPSocket hSocket;

	HTTPRMode eHttpRMode;

	HTTPRequstType eHttpReqType;

	SMPString *strURL;

	SMPInt nHttpVersion;

	SMPInt64 nContentLength;

	SMPBool bCloseConnection;

	SMPString *strHeader;

	SMPString *strBody;

	SMPString *strUserAgent;

    SMPString *strAccessMethod;

	SMPInt clientName;  // id to client DB

	SMPString *strAdditionalFields; // for return header

	SMPInt32 nDuration;

	SMPString *strHost;				

	SMPString *strPath;

	SMPUint64 nRangeStart;

	SMPUint64 nRangeEnd;

	SMPUint64 nRangeTotal;

	SMPUint8 nDlnaVersion; // set to 0 for non DLNA, 10 for 1.0, 15 for 1.5

	SMPInt nResponseCode;

	SMPString *strURLBase;			// Local URLBase for CDS

	HTTPTransportType nTransportType;

public:

	/**
		* @brief	Obtains the reference of the http body
		*
		* @param	SMPVoid
		*
		* @return 	The reference of the http body. NULL, if there is no body
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* ReadBody( SMPVoid ) const;

	/**
		* @brief	Store the http body 
		*
		* @param	[in] p_strBody the data (Internally p_strBody is copied)
		*
		* @return 	The reference of the http body. NULL, if there is no body
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid StoreBody(INCONST SMPString* p_strBody);

	/**
		* @brief	Obtains the reference of the http header
		*
		* @param	SMPVoid
		*
		* @return 	The reference of the http header. NULL, if there is no header
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* ReadHeader( SMPVoid ) const;

	/**
		* @brief	Store the http header
		*
		* @param	[in] p_strHeader the http header(Internally p_strHeader is copied)
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid StoreHeader(INCONST SMPString* p_strHeader);

	/**
		* @brief	Obtain the reference of the http URL
		*
		* @param	SMPVoid
		*
		* @return 	the reference of the http URL. NULL, if there is no URL
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* ReadURL( SMPVoid ) const;

	/**
		* @brief	Stores the http URL
		*
		* @param	[in] p_strURL the reference of the http URL(Internally p_strURL is copied)
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid StoreURL(INCONST SMPString* p_strURL);

	/**
		* @brief	Obtains the reference of the URL Base
		*
		* @param	SMPVoid
		*
		* @return 	The reference of the URL Base. NULL, if there is no URLBase
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* ReadURLBase( SMPVoid ) const;

	/**
		* @brief	Store the URLBase
		*
		* @param	[in] p_strURLBase URLBase
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid StoreURLBase(INCONST SMPString* p_strURLBase);

	/**
		* @brief	The Setter of MimeType
		*
		* @param	[in] mimeType
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetMimeType(SMPString *mimeType);

	/**
		* @brief	The getter of MimeType
		*
		* @param	SMPVoid
		*
		* @return 	MimeType
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* GetMimeType( SMPVoid );

	/**
		* @brief	The Setter of ClientIPAddress
		*
		* @param	[in] ip - Address
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetClientIPAddress(stSMPAddress ip);

	/**
		* @brief	The getter of ClientIPAddress
		*
		* @param	SMPVoid
		*
		* @return 	Address - IP
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	stSMPAddress GetClientIPAddress( SMPVoid );

	/**
		* @brief	The getter of MimeType
		*
		* @param	SMPVoid
		*
		* @return 	Address - IP
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	const SMPString* ReadClientIPAddressString( SMPVoid );

	//satish
	/**
		* @brief	Use the SMPString ClientIP to obtain the Client MAC Addr which
		*			is also a SMPString 
		*
		* @param	[in] strClientIPAddress
		*
		* @return 	Address - IP
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* GetClientMACAddressStringFromARP(SMPString* strClientIPAddress);


	/**
		* @brief	Obtain the Client IP address 
		*
		* @param	SMPVoid
		*
		* @return 	Address - IP
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	
	SMPString* GetClientIPAddressString( SMPVoid );

	/**
		* @brief	Set the Client MAC Addr in the variable strClientMacAddress
		*
		* @param	[in] MAC Address
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetClientMacAddress(SMPString* macAddr);

	/**
		* @brief	Getter of Client MAC Addr 
		*
		* @param	SMPVoid
		*
		* @return 	MAC Address
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* GetClientMacAddressString( SMPVoid );

	/**
		* @brief	Setter of User Agent String
		*
		* @param	[in] User Agent
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetUserAgentString(SMPString* pUserAgent);

	/**
		* @brief	Getter of User Agent String
		*
		* @param	SMPVoid
		*
		* @return 	User Agent
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPString* GetUserAgentString(SMPVoid);

    /**
		* @brief	Setter of Access Method String
		*
		* @param	[in] Access Method
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetAccessMethodString(SMPString* pUserAgent);

	/**
		* @brief	Getter of Access Method String
		*
		* @param	SMPVoid
		*
		* @return 	Access Method
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* GetAccessMethodString(SMPVoid);

	//satish

	/**
		* @brief	Setter of Client Port
		*
		* @param	[in] Port Number
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetClientPort(SMPPort nPort);

	/**
		* @brief	Getter of MimeType
		*
		* @param	SMPVoid
		*
		* @return 	Port Number
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPPort GetClientPort( SMPVoid );

	/**
		* @brief	To find header data
		*
		* @param	[in] Header Name
		*
		* @return 	Header Value
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPString* FindHeaderValueMA(const SMPString* pszHeaderName);

	/**
		* @brief	Get the RangeStart for streaming the content
		*
		* @param	SMPVoid
		*
		* @return 	the RangeStart for streaming the content
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPInt64 GetRangeStart( SMPVoid ) const;

	/**
		* @brief	Set the RangeStart for streaming the content
		*
		* @param	p_nRangeStart the RangeStart for streaming the content
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetRangeStart(INCONST SMPInt64 p_nRangeStart);

	/**
		* @brief	Get the RangeEnd for streaming the content
		*
		* @param	SMPVoid
		*
		* @return 	the RangeEnd for streaming the content
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt64 GetRangeEnd( SMPVoid ) const;

	/**
		* @brief	Set the RangeEnd for streaming the content
		*
		* @param	[in] p_nRangeEnd the RangeEnd for streaming the content
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMPVoid SetRangeEnd(INCONST SMPInt64 p_nRangeEnd);

	/**
		* @brief	Get the RangeTotal for streaming the content
		*
		* @param	SMPVoid
		*
		* @return 	the RangeTotal for streaming the content
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt64 GetRangeTotal( SMPVoid ) const;

	/**
		* @brief	Set the RangeTotal for streaming the content
		*
		* @param	[in] p_nRangeTotal the RangeStart for streaming the content
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetRangeTotal(INCONST SMPInt64 p_nRangeTotal);

	/**
		* @brief	Get the DlnaVersion 
		*
		* @param	SMPVoid
		*
		* @return 	Dlna Version
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPUint8 GetDlnaVersion( SMPVoid ) const;

	/**
		* @brief	Set the DlnaVersion 
		*
		* @param	[in] p_nDlnaVersion the DlnaVersion
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetDlnaVersion(INCONST SMPUint8 p_nDlnaVersion);

	/**
		* @brief	Get the ResponseCode 
		*
		* @param	SMPVoid
		*
		* @return 	The ResponseCode
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt GetResponseCode( SMPVoid ) const;

	/**
		* @brief	Set the ResponseCode 
		*
		* @param	[in] p_nResponseCode the ResponseCode
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetResponseCode(INCONST SMPInt p_nResponseCode);

	/**
		* @brief	Get the status of CloseConnection
		*
		* @param	SMPVoid
		*
		* @return 	if closed return TRUE, otherwise FALSE.
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPBool GetCloseConnection( SMPVoid ) const;

	/**
		* @brief	Set the status of CloseConnection
		*
		* @param	[in] p_bCloseConnection the status of CloseConnection
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetCloseConnection(INCONST SMPBool p_bCloseConnection);

	/**
		* @brief	Get HTTPMode
		*
		* @param	SMPVoid
		*
		* @return HEADERONLY if the packet doesn't have the body
		* @return NORMALBODY if the packet has the body and the body is not chunked
		* @return CHUNKEDBODY if the packet has the body and the body is chunked
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPRMode GetHttpRMode( SMPVoid ) const;

	/**
		* @brief	Set the HTTPMode
		*
		* @param	[in] p_eHttpRMode the HTTPMode
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetHttpRMode(INCONST HTTPRMode p_eHttpRMode);

	/**
		* @brief	Get HTTP request type
		*
		* @param	SMPVoid
		*
		* @return HTTP_GET if HTTP_GET request
		* @return HTTP_HEAD if HTTP_HEAD request
		* @return HTTP_POST if HTTP_POST request
		* @return HTTP_SUBSCRIBE if HTTP_SUBSCRIBE request
		* @return HTTP_UNSUBSCRIBE if  HTTP_UNSUBSCRIBE request
		* @return HTTP_NOTIFY if HTTP_NOTIFY request		
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPRequstType GetHttpReqType( SMPVoid ) const;

	/**
		* @brief	Set the HTTP request type
		*
		* @param	[in] p_eHttpReqType the request type
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetHttpReqType(INCONST HTTPRequstType p_eHttpReqType);

	/**
		* @brief	Get the socket
		*
		* @param	SMPVoid
		*
		* @return 	socket id 
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HSMPSocket GetSocket( SMPVoid ) const;

	/**
		* @brief	Set the socket Id
		*
		* @param	[in] p_hSocket socket id
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetSocket(INCONST HSMPSocket p_hSocket);

	/**
		* @brief	Get the length of the HTTP body
		*
		* @param	SMPVoid
		*
		* @return 	The length of the HTTP body
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt64 GetContentLength( SMPVoid ) const;

	/**
		* @brief	Set the length of the HTTP body
		*
		* @param	[in] p_nContentLength the length of the HTTP body
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetContentLength(INCONST SMPInt64 p_nContentLength);

	/**
		* @brief	Get the version of the HTTP protocol
		*
		* @param	SMPVoid
		*
		* @return 	the version of the HTTP protocol
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPInt GetHttpVersion( SMPVoid ) const;

	/**
		* @brief	Set the version of the HTTP protocol
		*
		* @param	[in] p_nHttpVersion the version of the HTTP protocol
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetHttpVersion(INCONST SMPInt p_nHttpVersion);

	/**
		* @brief	Get the status of CloseConnection
		*
		* @param	SMPVoid
		*
		* @return 	if closed return TRUE, otherwise FALSE.
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	HTTPTransportType GetHTTPTransportType( SMPVoid ) const;

	/**
		* @brief	Set the transport type of the HTTP protocol
		*
		* @param	[in] Transport Type
		*
		* @return 	SMPVoid
		*
		* @ingroup	HTTPInfo
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	SMPVoid SetHTTPTransportType(INCONST HTTPTransportType nType);

/**********************************************************************************
* Packet Generation
************************************************************************************/
	/**
	* @brief   	Generate Error HTTP response header
	*
	* @param    [in] int errorCode, HTTP error code
	* @param    [out] char** header, header
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	* @ingroup	HTTPInfo	
	*
	*/
	SMPInt GenerateHttpErrorPacket(SMPInt nErrorCode, SMPString** szHeader);


	/**
	* @brief   	Generate request of HTTP-GET
	*
	* @param    [out] UPnPString& header, HTTP-GET request header
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	* @ingroup	HTTPInfo	
	*
	*/
	SMPInt GenerateHttpGetHeader(OUT SMPString** szHeader, OUT SMPInt &nHeaderLength);

	/**
	* @brief	Generate request of HTTP-HEAD
	*
	* @param    [out] UPnPString& header, HTTP-HEAD request header
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	* @ingroup	HTTPInfo		
	*
	*/
	SMPInt GenerateHttpHeadHeader(OUT SMPString** szHeader, OUT SMPInt &nHeaderLength);

	/**
	* @brief	Generate response of HTTP-GET
	*
	* @param    [out] UPnPString& responseHeader, HTTP-GET response header
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	* @ingroup	HTTPInfo		
	*
	*/
	SMPInt GenerateHttpResponseHeader(OUT SMPString** szHeader, OUT SMPInt &nHeaderLength);


	/**
	* @brief	Internal HTTP header generating function
	*
	* @param    [in] char* method, HTTP-GET or HTTP-HEAD
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	* @ingroup	HTTPInfo		
	*
	*/
	SMPInt __GenerateHttpHeader(OUT SMPString** szHeader);
};

#endif // HTTPInfo_H


