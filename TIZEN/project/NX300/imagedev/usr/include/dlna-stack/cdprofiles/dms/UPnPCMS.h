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
* @file	UPnPCMS.h
* @brief	UPnP Connection Manager Service
* @author	ChulSeung Kim (charles0.kim@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/




#ifndef UPnPCMS_H
#define UPnPCMS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "SMPDMSUI.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


class CMSActionInfo;
class SMPList;
class UPnPCMS;
class DMSStrings;
class UPnPHelper;


/**
* @brief	 UPnP Connection Manager Service
*
* Connection manager service(CMS) helps to handle all the action related
* to the CMS and it creates the response message, ie response to the action recevied.
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class UPnPCMS : private SMPUncopyable //: public AVService
class UPnPCMS
{
public:
	static UPnPCMS* GetInstance();

	static SMPBool DestroyInstance();

private:

	/**
	*    UPnPCDS Constructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
    UPnPCMS();

	/**
	*    UPnPCDS Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
    ~UPnPCMS();


public:
	/**
	* @brief This function is called by the AV service manager. This is used for delegating the http request to the services.
	*		This function will be called only after the complete packet has been received.
	*/
	SMPVoid ProcessHTTPSOAPRequest(SMPInt nConnectionId,SMPInt ActionId,SMPString* pActionName, SMPString* pIPAddress, SMPList* pInputArgumentList);

	SMPVoid HandleCMSActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest);	

private :

	/**
	*    This API will handle CMS's action and generate response SOAP body message
	*
	* @param      [in] const ActionInfo* pAI, Information related Action
	* @return	int, none
	* @see
	* @remark	None
	*
	*/
	SMPVoid __DispatchAction(IN CMSActionInfo* pAI);

	/**
	*    Post procedure of __DispatchAction function.
	*
	* @param      [in] int res, result value
	* @param      [in] ActionInfo* pAI, Information related Action
	* @param      [in] DLNAList * argOut, output argument list (consist of ArgumentInfo class)
	* @return		void
	* @see
	* @remark	None
	*
	*/
	SMPVoid __DispatchActionResult( SMPInt res, CMSActionInfo* pAI, SMPList * argOut);

	/**
	*    Helps to get the current connection ID
	*
	* @param      [in] ActionInfo* pAI, Information related Action
	* @param      [out] SMPList* argOut, OUT argument list of Action
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
    SMPVoid __GetCurrentConnectionIDs(IN CMSActionInfo* pAI); 

	/**
	*    Helps to get the Current connection Info
	*
	* @param      [in] ActionInfo* pAI, Information related Action
	* @param      [out] SMPList* argOut, OUT argument list of Action
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
    SMPVoid __GetCurrentConnectionInfo(IN CMSActionInfo* pAI); 

	/**
	*    Helps to get the protocol supported by the CMS
	*
	* @param      [in] ActionInfo* pAI, Information related Action
	* @param      [out] SMPList* argOut, OUT argument list of Action
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
    SMPVoid __GetProtocolInfo(IN CMSActionInfo* pAI); 

	/**
	*    Get StateVariable's value as List.
	*
	* @param      [in] char *pszSV, State Variable's name string
	* @param      [in] char *pszARG, Action's argument name string
	* @param      [out] SMPList* argOut, list item of pszARG's argument, includes SV's value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt __GetArgumentFromSV(IN CMSActionInfo* pAI, IN SMPString *pszSV, IN SMPString *pszARG, OUT SMPList* argOut);

	/**
	*    Send Response SOAP message (header+body)
	*
	* @param      [in] HTTPInfo* pHTTPInfo, Request HTTP information
	* @param      [in] SMPInt responseHTTPCode, HTTP response HTTP code
	* @param      [in] SOAPMessage* pSoapMsg, SOAP body
	* @return	int, none
	* @see
	* @remark	None
	*
	*/
	SMPInt __SendResponsePacket(SMPInt nConnectionId,SMPInt ActionId, const SMPString* pServiceType,SMPInt responseHTTPCode, SMPString* pSoapMsg);

	/**
	*    Send Error SOAP message (header+body)
	*
	* @param      [in] HTTPInfo* pHTTPInfo, Request HTTP information
	* @param      [in] int HTTPErrorCode, HTTP Error code value
	* @param      [in] int upnpErrorCode, UPnP Error code value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt __SendErrorSOAPMessage(SMPInt nConnectionId,SMPInt ActionId,const SMPString* pServiceType,SMPInt HTTPErrorCode, SMPInt upnpErrorCode);

	/**
	*    Generate Error SOAP response header
	*
	* @param      [in] int errorCode, HTTP error code
	* @param      [out] char** header, header
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt __GenerateSOAPErrorPacket(SMPString** szHeader);

private :

	/**
	*    HTTPPOST's service ID.
	*
	* @see
	* @remark	None
	*
	*/
	SMPInt mServiceID;

	/**
	*    ServiceType
	*
	* @see
	* @remark	None
	*
	*/
	SMPString* mpszServiceType;

	SMPString* mpszServiceTypeWithVersion;

	/**
	*    Service Manager Instance.
	*
	* @see
	* @remark	None
	*
	*/
	//AVStatusNotifier* mpStatusNotifier;

	/**
	*    Service Manager Instance.
	*
	* @see
	* @remark	None
	*
	*/
	//DMS* mpDMS;

	/**
	*    Socket ID
	*
	* @see
	* @remark	None
	*
	*/
	HSMPSocket mSocketID;

	/**
	*    DMS Helper class, this class provides some string related DMS
	*
	* @see
	* @remark	None
	*
	*/
	DMSStrings* mpDMSStrings;

	static UPnPCMS* thisInstance; 
};

#ifdef __cplusplus
}
#endif  /* __cplusplus */


#endif

