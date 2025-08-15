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
* @file		PMRCPDef.h
* @brief		Definition of marcros and other type def
* @author	
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/



#ifndef _PMRCPDEF_H_
#define _PMRCPDEF_H_

#include "SMPPMRCPUI.h"

/*ActionName */
#define ADD_MESSAGE  				_T("AddMessage")
#define REMOVE_MESSAGE 				_T("RemoveMessage")
#define GET_PMR_DEVICE_LIST 		_T("GetDeviceList")
#define RESCAN_NETWORK			    _T("RescanNetwork")

/*parameters*/
#define PMR_MESSAGE_ID						_T("MessageID")
#define PMR_MESSAGE_TYPE 					_T("MessageType")
#define PMR_MESSAGE							_T("Message")
#define PMR_CATEGORY						_T("Category")
#define PMR_DISPLAY_TYPE					_T("DisplayType")
#define PMR_RECEIVER_DATE					_T("RDate")
#define PMR_RECEIVER_TIME					_T("RTime")
#define PMR_RECEIVER_YEAR					_T("YDate")
#define PMR_RECEIVER_MONTH					_T("MDate")
#define PMR_RECEIVER_DAY					_T("DDate")
#define PMR_RECEIVER_HOUR					_T("HTime")
#define PMR_RECEIVER_MINUTE					_T("MTime")
#define PMR_RECEIVER_SECOND					_T("STime")
#define PMR_RECEIVER_NAME					_T("RName")
#define PMR_RECEIVER_NUMBER					_T("RNumber")
#define PMR_SENDER_NAME					_T("SName")
#define PMR_SENDER_NUMBER					_T("SNumber")
#define PMR_ENDTIME_DATE					_T("EDate")
#define PMR_ENDTIME_TIME					_T("ETime")
#define PMR_BODY							_T("Body")
#define PMR_LOCATION						_T("Location")
#define PMR_SUBJECT							_T("Subject")

#define STAT_VAR_VALUE				_T("StateVariableValue")
#define STAT_VAR_NAME               _T("StateVariableName")
#define ALLOW_VAR_VALUE_LIST		_T("AllowedVariableValueList")
#define DEVICE_EVENT_TYPE			_T("EventType")
#define VAR_DEF_VALUE				_T("VariableDefaultValue")
#define GET_PMR_DEVICE_INFO 		_T("GetDeviceInfo")
#define UDN               			_T("UDN")
#define ACTIONNAME 					_T("ActionName")

#define PMR_SERVICE_TYPE 			_T("urn:samsung.com:service:MessageBoxService")
#define	DEVICE_SERVICE_STRING		_T("DeviceService")

struct stValInfo
{
	SMPInt		valCode;
	SMPInt		noOfAttribs;
	const SMPChar*	pValAttribList[15];
	SMPInt		attriflag[15];
};

typedef enum{
	REQUEST_ADD_MESSAGE = 0,
	REQUEST_REMOVE_MESSAGE
}REQUEST;

typedef enum
{
	RESPONSE_ADD_MESSAGE = 0,
	RESPONSE_REMOVE_MESSAGE
}RESPONSE;

typedef enum
{
	COMMAND_REQ_ADD_MESSAGE,
	COMMAND_REQ_REMOVE_MESSAGE,
	
	COMMAND_RES_ADD_MESSAGE,
	COMMAND_RES_REMOVE_MESSAGE,
	
	COMMAND_RES_DEVICE_NOTIFY_EVENT,
	COMMAND_RES_STATUS_NOTIFY_EVENT,
	
	COMMAND_ERR = 0
}SMP_PMRCP_EVENT;

#endif

