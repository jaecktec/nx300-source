/*
* Samsung UPnP Framework ver 1.1 developed by TNR&D, Multimedia Lab
* =========================================================
* Copyright
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information").  You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung.
*/

/**
* @file	UPnPAppCDS.h
* @brief
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/


#ifndef UPNP_APP_CDS_H
#define UPNP_APP_CDS_H


#include "DMSAppActionInfo.h"
#include "SMPCDSWL.h"

#include "SOAPAppMessage.h"
#include "DMSAppHelper.h"
#include "SMPDataTypeUI.h"
#include "CDSHelper.h"

class UPnPAppCDSCommandResponseInterface
{
public:
	virtual SMPInt NotifyCommandResponse ( SMPInt nRes, DMSAppActionInfo* pAI, DMSCDSList * pArgOut, SMPUint nUPnPAppCDSImplID) = 0;

};



class UPnPAppCDS : public UPnPAppCDSCommandResponseInterface
{

public:
	static UPnPAppCDS* GetInstance();

	static SMPBool DestroyInstance();

private:
	UPnPAppCDS() ;

	~UPnPAppCDS ( ) ;

	SMPVoid __Browse ( DMSAppActionInfo* pAI ) ;

	SMPVoid __CreateObject(DMSAppActionInfo* pAI);

	SMPVoid __ImportResource(DMSAppActionInfo* mpAI);

	SMPVoid __ExportResource(DMSAppActionInfo* pAI);

	SMPVoid __DestroyObject(DMSAppActionInfo* pAI);

	SMPVoid __StopTransferResource( DMSAppActionInfo* pAI ) ;

	SMPVoid __GetTransferProgress ( DMSAppActionInfo* pAI ) ;

	SMPVoid __X_GetFeatureList ( DMSAppActionInfo* pAI );

    /* _RVF_STREAMING */
    SMPInt m_nZoomLevel;
    SMPBool __RVFProcessAction (DMSAppActionInfo* pAI);
    SMPInt __RVF_get_zoom_level (SMPVoid);
    SMPVoid __RVF_GetInformation (DMSAppActionInfo* pAI ) ;
    SMPVoid __RVF_SetFlash (DMSAppActionInfo* pAI ) ;
    SMPVoid __RVF_SetTimer (DMSAppActionInfo* pAI ) ;
    SMPVoid __RVF_SetLED (DMSAppActionInfo* pAI ) ;
    SMPVoid __RVF_SetResolution (DMSAppActionInfo * pAI);
    SMPVoid __RVF_MultiAF (DMSAppActionInfo* pAI ) ;
    SMPVoid __RVF_AFRelease (DMSAppActionInfo* pAI ) ;
    SMPVoid __RVF_Shot (DMSAppActionInfo* pAI ) ;
    SMPVoid __RVF_ShotwithGPS (DMSAppActionInfo * pAI);
	SMPVoid __RVF_SetStreamQuality ( DMSAppActionInfo* pAI );
	SMPVoid __RVF_AdjustStream ( DMSAppActionInfo* pAI );
	SMPVoid __RVF_SetTouchAFOption ( DMSAppActionInfo* pAI );
	SMPVoid __RVF_TouchAF ( DMSAppActionInfo* pAI );

    SMPVoid __RVF_StartZoom( DMSAppActionInfo* pAI );
    SMPVoid __RVF_StopZoom( DMSAppActionInfo* pAI );

public:

	SMPInt NotifyCommandResponse ( SMPInt nRes, DMSAppActionInfo* pAI, DMSCDSList * pArgOut, SMPUint nUPnPAppCDSImplID );

//Inherited funcs
public:

	SMPVoid HandleCDSActionRequest(SMPInt nConnectionId,SMPInt ActionId,SMPRequest devRequest);



	/**
	* @brief This function is called by the AV service manager. This is used for delegating the http request to the services.
	*		This function will be called only after the complete packet has been received.
	*/
	SMPVoid ProcessHTTPSOAPRequest(SMPInt nConnectionId,SMPInt ActionId,DMSAppString* pActionName,DMSAppString* pIPAddress,DMSCDSList* pInputArgumentList);

private:

	SMPBool __SendSOAPResponsePacket(SMPInt nConnectionId,SMPInt ActionId,SOAPAppMessage* pSOAPBody);

	SMPVoid __DispatchAction(IN DMSAppActionInfo* pAI);

	SMPInt __SendErrorSOAPMessage(SMPInt nConnectionId,SMPInt ActionId, DMSAppString* pServiceName, SMPInt HTTPErrorCode, SMPInt upnpErrorCode);

	SMPInt __SendResponsePacket(SMPInt nConnectionId,SMPInt ActionId, SMPInt responseHTTPCode, SOAPAppMessage* pSoapMsg);

	SMPVoid __GetSystemUpdateID(IN DMSAppActionInfo* pAI);

	SMPVoid __GetSortCapabilities(IN DMSAppActionInfo* pAI);

	SMPVoid __GetSearchCapabilities(IN DMSAppActionInfo* pAI);

	SMPInt __GetArgumentFromSV(DMSAppString *pszSV, DMSAppString *pszARG, DMSCDSList* argOut);

	/**
	*    ServiceType
	*
	* @see
	* @remark	None
	*
	*/
	DMSAppString* mpszServiceType;

	DMSAppString* mpszServiceTypeWithVersion;
	/**
	*    DMS Helper class, this class provides some string related DMS
	*
	* @see
	* @remark	None
	*
	*/
	CDSHelper* mpCDSHelper;

private:
	static UPnPAppCDS* mpUPnPAppCDS;
};

#endif

