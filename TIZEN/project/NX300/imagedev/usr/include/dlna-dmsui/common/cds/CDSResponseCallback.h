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
* @file	UPnPControlDevice.h
* @brief	UPnP DA Main class for device.
* @version	$1.0$
*/

#ifndef _CDSRESPONSECALLBACK_H_
#define _CDSRESPONSECALLBACK_H_



class DMSAppActionInfo;
class SMPList;


class cCDSResponseCallback
{
public:
	virtual SMPVoid Execute(SMPInt res, DMSAppActionInfo* pAI, SMPList* argOut) const =0;
};


template <class cInstance>
class CDSResponseCallback : public cCDSResponseCallback
{
public:
	CDSResponseCallback()    // constructor
	{
		pFunction = 0;
	}

	typedef SMPVoid (cInstance::*tFunction)(SMPInt res, DMSAppActionInfo* pAI, SMPList* argOut);

	virtual SMPVoid Execute(SMPInt res, DMSAppActionInfo* pAI, SMPList* argOut) const
	{
		if (pFunction) (cInst->*pFunction)(res, pAI, argOut);
		//else printf("ERROR : the callback function has not been defined !!!!");
	}

	SMPVoid SetCallback (cInstance  *cInstancePointer,
		tFunction   pFunctionPointer)
	{
		cInst     = cInstancePointer;
		pFunction = pFunctionPointer;
	}

private:
	cInstance  *cInst;
	tFunction  pFunction;
};

#endif //_CDSRESPONSECALLBACK_H_
