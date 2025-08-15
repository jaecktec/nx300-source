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
* @file		Definition.h
* @brief		definition of marcros and other type def
* @author	Tarun Mittal  ( tarun.mittal@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef _PRCPDEF_H_
#define _PRCPDEF_H_

#include "SMPPrCPUI.h"

/*ActionName */
#define CREATE_JOB  					_T("CreateJob")
#define CREATE_URI_JOB 				_T("CreateURIJob")
#define  CREATE_JOBV2  				 _T("CreateJobV2")
#define CANCEL_JOB 					_T("CancelJob")
#define GET_JOB_ATTRIBUTES			 _T("GetJobAttributes")
#define GET_PRINTER_ATTRIBUTES 	_T("GetPrinterAttributes")
#define GET_PRINTER_ATTRIBUTESV2 	_T("GetPrinterAttributesV2")

#define GET_MEDIA_LIST 				_T("GetMediaList")
#define GET_MARGINS 				_T("GetMargins")
#define GET_DMPR_STATE_VARIABLE	 _T("GetStateVariable")
#define RESCAN_NETWORK			 _T("RescanNetwork")
#define GET_DMPR_DEVICE_INFO 			_T("GetDeviceInfo")
#define GET_DMPR_DEVICE_LIST  			_T("GetDeviceList")

/*parameters*/
#define JOB_NAME 					_T("JobName")
#define  JOB_ORGUSERNAME 			_T("JobOriginatingUserName")
#define  DOC_FORMAT					 _T("DocumentFormat")
#define COPIES 						_T("Copies")
#define SIDES 						_T("Sides")
#define NUMBER_UP 					_T("NumberUp")
#define ORIENT_REQ 					_T("OrientationRequested")
#define MEDIA_SIZE 					_T("MediaSize")
#define MEDIATYPE 					_T("MediaType")
#define PRINT_QUALITY 				_T("PrintQuality")
#define JOB_ID 						_T("JobId")
#define DATA_SINK  					_T("DataSink")

#define PRINTER_STATE 				_T("PrinterState")
#define PRINTER_STATEERASONS 		_T("PrinterStateReasons")
#define JOB_IDLIST 					_T("JobIdList")
#define JOB_ENDSTATE				 _T("JobEndState")
#define JOB_MEDEIASHEETS_COMP 	_T("JobMediaSheetsCompleted")
#define  CRIC_ATTRI_LIST  			_T("CriticalAttributesList")
#define    SOURCE_URI     				_T("SourceURI")
#define  CONN_ID						_T("ConnectionID")
#define UDN               					_T("UDN")
#define ACTIONNAME 					_T("ActionName")
#define MEDIA_LIST   					_T("MediaList")

#define DOC_PATH 					 _T("DocPATH")
#define DOC_SIZE 					_T("DocSize")
#define DOC_PRINTER_T				_T("DocPointer")
#define JOB_ABORTSTATE				 _T("JobAbortState")
#define JOB_ENDSTATE 				_T("JobEndState")
#define  CONT_COMP_LIST 			_T("ContentCompleteList")

#define INT_CONCT_STATE  			_T("InternetConnectState")
#define PAGE_MARGINS  				_T("PageMargins")
#define  FULLBLEED_SUPPORTED 		_T("FullBleedSupported")
#define  IP_ADDRESS 					_T("IPAddress")

/*device info */
#define MODELNAME				_T("modelName")
#define MOD_NUM 					_T("modelNumber")
#define SER_NUM 					 _T("serialNumber")
#define MANF_NAME				_T("manufacturer")
#define MANF_URL				_T("manufacturerURL")
#define MOD_URL                 _T("modelURL")
#define DEVICE_UDN				_T("UDN")

#define DEVICE_NAME  				_T("DeviceName")
#define  DEVICETYPE 				_T("DeviceType")

#define EXCEPTION_NAME 			_T("ExceptionName")
#define DOC_PRINTER				_T("DocumentPrinter")
#define DEVICE_COUNT                _T("DeviceCount")



#define STAT_VAR_VALUE				_T("StateVariableValue")
#define STAT_VAR_NAME                _T("StateVariableName")
#define ALLOW_VAR_VALUE_LIST			_T("AllowedVariableValueList")
#define DEVICE_EVENT_TYPE			_T("EventType")
#define VAR_DEF_VALUE			_T("VariableDefaultValue")

#define PRCP_DESCRIPTION_FILE_PATH _T("../../../deployment/winxp/DLNA/PrCP/xml")
#define SERVICE_TYPE_ENHANCHED 				_T("urn:schemas-upnp-org:service:PrintEnhanced")
#define  SERVICE_TYPE_BASIC					_T("urn:schemas-upnp-org:service:PrintBasic")
#define	DEVICE_SERVICE_STRING					_T("DeviceService")

struct stValInfo
{
	SMPInt		valCode;
	SMPInt		noOfAttribs;
	const SMPChar*	pValAttribList[15];
	SMPInt		attriflag[15];
}  ;

typedef enum{
	REQUEST_CANCEL_JOB = 0,
	REQUEST_CREATE_JOB,
	REQUEST_CREATE_JOBV2,
	REQUEST_CREATE_URI_JOB,
	REQUEST_GET_JOB_ATTRIBUTES,
	REQUEST_GET_MARGINS,
	REQUEST_GET_MEDIA_LIST,
	REQUEST_GET_PRINTER_ATTRIBUTES,
	REQUEST_GET_DMPR_STATE_VARIABLE
}REQUEST;
typedef enum
{
	
	RESPONSE_CREATE_JOB = 0,
	RESPONSE_CREATE_URI_JOB,
	RESPONSE_GET_JOB_ATTRIBUTES,
	RESPONSE_GET_MARGINS,
	RESPONSE_GET_MEDIA_LIST,
	RESPONSE_GET_PRINTER_ATTRIBUTES,
	RESPONSE_GET_PRINTER_ATTRIBUTESV2,
	RESPONSE_GET_DMPR_STATE_VARIABLE,
	RESPONSE_GET_DMPR_DEVICE_INFO,
	RESPONSE_GET_DMPR_DEVICE_LIST
}RESPONSE;

 


typedef enum
{
	COMMAND_REQ_CANCEL_JOB,
	COMMAND_REQ_CREATE_JOB,
	COMMAND_REQ_CREATE_JOBV2,
	COMMAND_REQ_CREATE_URI_JOB,
	COMMAND_REQ_GET_JOB_ATTRIBUTES,
	COMMAND_REQ_GET_MARGINS,
	COMMAND_REQ_GET_MEDIA_LIST,
	COMMAND_REQ_GET_PRINTER_ATTRIBUTES,
	COMMAND_REQ_GET_DMPR_STATE_VARIABLE,
	COMMAND_RES_CREATE_JOB,
	COMMAND_RES_CREATE_URI_JOB,
	COMMAND_RES_GET_JOB_ATTRIBUTES,
	COMMAND_RES_GET_MARGINS,
	COMMAND_RES_GET_MEDIA_LIST,
	COMMAND_RES_GET_PRINTER_ATTRIBUTES,
	COMMAND_RES_GET_PRINTER_ATTRIBUTESV2,
	COMMAND_RES_GET_DMPR_STATE_VARIABLE,
	COMMAND_RES_GET_DMPR_DEVICE_INFO,
	COMMAND_RES_GET_DMPR_DEVICE_LIST,
	COMMAND_RES_DEVICE_NOTIFY_EVENT,
	COMMAND_RES_STATUS_NOTIFY_EVENT,
	
	COMMAND_ERR = 0
}SMP_PrCP_EVENT;

#endif

