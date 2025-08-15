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
* @file	UPnPCDSImplManager.h
* @brief	
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/

#ifndef UPnP_CDS_IMPL_MANAGER
#define UPnP_CDS_IMPL_MANAGER

#include "SMPDataTypeUI.h"
#include "UPnPCDSImplInterface.h"
#include "SMPCDSWL.h"



class UPnPCDSImplManager
{

public: 

	static UPnPCDSImplManager* GetInstance ( ) ;

	static SMPVoid DestroyInstance ( ) ;

	SMPUint Add ( UPnPCDSImplInterface* pInst ) ; //Add the new functional class to list maybe...

	SMPVoid Remove ( SMPUint InstID ) ; //Remove the new functional class from the list..

	static SMPVoid NotifyCommandResponse (SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);


private :

	UPnPCDSImplManager () ;

	~UPnPCDSImplManager () ;
	
	UPnPCDSImplInterface* __Find ( SMPUint nIdentifier ) ; //Find the instance in the list

#if 0
private:

	SMPBool AddClientInstance ( SMPAny* pInstance, SMPInt MsgType, SMPUint ClientID );

	SMPBool RemoveClientInstance ( SMPInt MsgType, SMPUint ClientID );

public: 

	SMPBool StartGETClient ( DMSAppString* pSourceURI, DMSAppString* pDestURI );

	SMPBool StartPOSTClient ( DMSAppString* pSourceURI, DMSAppString* pDestURI );

#endif

private:

	static UPnPCDSImplManager* mSingletonInstance;

	DMSCDSList* mpInterfaceIstanceList;

	SMPUint mUniqueID;		// UniqueID is used from 1 - 100000

#if 0
	//The below is added for Client instances identification.
	DMSCDSList* mpClientInstanceList;

	SMPUint uClientID;
	
#endif

};

#endif
