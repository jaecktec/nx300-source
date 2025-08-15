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
* @file		HTTPUtility.h
* @brief		This file has the declarations for HTTPUtility class
* @author	Hochul shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef HTTPUtility_H
#define HTTPUtility_H

#include "HTTP.h"
#include "SMPList.h"
#include "HTTPData.h"
#include "StatusNotifier.h"

class Service;

#define DLNA_RETRY_SEND	SMP_SOCERR_WOULDBLOCK

typedef struct
{
	SMPInt fCloseConnection;
	HSMPSocket hSocket;
}HTTPSocketInfo;


///  This structure will be used to store the socket fd and buffer information to handle asynchronous write events.
typedef struct
{
	//HDlnaSocket hServerSocket;
	HSMPSocket hAcceptSocket;
	SMPUint32 totalSize;
	SMPUint32 sentBytes;
	SMPBool isSentOrError;
	SMPString* pBuffer;
	//Service* pService;
}HTTPSocketWriteInfo;

/*
	some useful APIs to deal with HTTP packets.
*/
class HTTPUtility  
{

public:

	HTTPUtility(Service* pService,StatusNotifier* pStatusNotifier);
	~HTTPUtility();

	/*
	get Host
	@param [in] absolutePath
	@return Host
	@warning : A caller must make sure to free the string
	*/
	static SMPString* getHostFromAbsolutePath(const SMPString *absolutePath);

	/*
	get RelativePath
	@param [in] absolutePath
	@return RelativePath
	@warning : A caller must make sure to free the string
	*/
	static SMPString* getRelativePathFromAbsolutePath(const SMPString *absolutePath);

	/*
	get AbsolutePath from service URL
	@param [in] strSvcURL
	@param [in] strURLBase
	@param [in] strLocation
	@return AbsolutePath
	@warning : A caller must make sure to free the string
	*/
	static SMPString* extractAbsolutePathFromSvcURL(const  SMPString * strSvcURL, const SMPString* strURLBase, const SMPString* strLocation);




	/*
	To find if the header contains chunked or not.
	@param [in] strBuf
	@return TRUE - chunked
	*/
	static SMPBool parse_header_chunked(SMPString *strBuf);

	/*
	To create default URLs
	@param [in] strURL
	*/
	static void set_default_url(SMPString *strURL);

	/*
	To obtain the content length in a header.
	@param [in] strBuf
	@return the size of the content length.
	*/
	static SMPUint64 get_header_size(SMPString *strBuf);

	/*
	To check if a packet has the end of a header.
	@param [in] HTTPData
	@param [in] packet
	@param [in] size of packet
	@return TRUE - it has.
	*/
	static SMPBool indentifyEndofChunkedPacket(HTTPData * phttpdata, BufferPtr *packet, SMPInt rcvLen);

	/*
	To get a location of the end of a header.
	@param [in] packet
	@param [in] size of packet
	@return -1 : not the end of header.
	*/
	static SMPInt indentifyHeaderEnd(HTTPData * phttpdata, BufferPtr *packet, SMPInt rcvLen);

	/*
	To get a GMTTime of a header.
	@return TIME
	*/
	static SMPString*	GetCurrentGMTTime( SMPVoid );

	/*
	To get a GMTTime of a header.
	@param [in] szCurrentTime
	@return TIME
	*/
	static SMPInt GetCurrentGMTTime(SMPString* szCurrentTime);

	/*
	To get a ip and Port Number.
	@param [in] pServerUrl
	@return pHost(IP or Hostname ) ,pPort
	*/
	static SMPInt  GetUrlInfo(IN const SMPString * pServerUrl,OUT SMPString *pHost, OUT SMPInt *pPort);


	Service* mpService;

	StatusNotifier* mpStatusNotifier;

	SMPInt fRetryDone;

	static SMPString  *g_strDefaultURL;

	SMPVoid InitDefaultURL( SMPVoid );

	/*
	get Header Method Value
	@param [in] header received
	@param [in] pszHeaderMethod method in the header
	@return value
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderMethodValue(SMPString *header, SMPChar * pszHeaderMethod);

	/*
	get SID Value in header
	@param [in] header received
	@return value
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderSIDValue(SMPString *header);

	/*
	get NT Value in header
	@param [in] header received
	@return value
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderNT_Value(SMPString *header);

	/*
	get SOAPACTION Value in header
	@param [in] header received
	@return value
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderSOAPACTIONValue(SMPString *header);



	/*
	get CALLBACK Value in header
	@param [in] header received
	@return value
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderCALLBACKValue(SMPString *header);


	/*
	get SERVER Value in header
	@param [in] header received
	@return value
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderSERVERValue(SMPString *header);

	/*
	get TIMEOUT Value in header
	@param [in] header received
	@return value
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderTIMEOUTValue(SMPString *header);

	/*
	get USN Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderUSNValue(SMPString *header);

	/*
	get SEQ Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderSEQValue(SMPString *header);


	/*
	get SVCID Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderSVCIDValue(SMPString *header);

	/*
	get LVL Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderLVLValue(SMPString *header);

	/*
	get NTS Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderNTS_Value(SMPString *header);

	static SMPString*  __GetHeaderContentLengthValue(SMPString *header);

	static SMPString*  __GetHeaderCACHECONTROLValue(SMPString *header);

	static SMPString*  __GetHeaderCONNECTIONValue(SMPString *header);

	/*
	get HOST Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderHOSTValue(SMPString *header);

	/*
	get Date Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderDateValue(SMPString *header);


	/*
	get EXT Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderEXTValue(SMPString *header);

	/*
	get LOCATION Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderLOCATIONValue(SMPString *header);

	/*
	get MX Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderMXValue(SMPString *header);


	/*
	get MAN Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderMANValue(SMPString *header);

	/*
	get ST Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderSTValue(SMPString *header);


	/*
	get USERAGENT Value in header
	@param [in] header received
	@return value 
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderUSERAGENTValue(SMPString *header);

	/*
	get ACCESSMETHOD Value in header
	@param [in] header received
	@return value
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetHeaderACCESSMETHODValue(SMPString *header);

	/*
	get MX Value in header
	@param [in] header received
	@return value, if not found SMPStringNOTFound
	@warning : A caller must make sure to free the string
	*/
	static SMPInt  __GetHeaderMXValueI(SMPString *header);

	/*
	get SEQ Value in header
	@param [in] header received
	@return value if not SMPStringNOTFound
	@warning : A caller must make sure to free the string
	*/
	static SMPInt  __GetHeaderSEQValueI(SMPString *header);

	/*
	get SID Value without "uuid:" in header
	@param [in] header received
	@return value if not SMPStringNOTFound
	@warning : A caller must make sure to free the string
	*/
	static SMPString*  __GetSID(SMPString *pszHeader);

	static SMPInt __GetTimeoutI( SMPString *pszHeader);

	static SMPInt 	__GetPortNumber(IN const SMPString *pUrl) ;
	
};

#endif // HTTPUtility_H

