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
* @file		SMPDVCPdef.h
* @brief	Definition of the key items that Access Control Mechanism USES
* @author	Satish Verma  ( satish.verma@samsung.com )
* @version	$1.0$
*/

/**
  * 	   Author				ChangeDescription
  *   
  *  
  *  
  *  
  */


#ifndef _DVCPDEF_H_
#define _DVCPDEF_H_


#include "SMPDVCPUI.h" 

/*ActionName */
#define GET_DOWNLOADING_PROGRESS _T("GetDownloadingProgress")
#define  LOAD_DOCUMENT _T("LoadDocument")
#define  GET_THUMB _T("GetThumb")
#define  ZOOM _T("Zoom")
#define  HAND _T("Hand")
#define  NEXT _T("Next")
#define  PREVIOUS _T("Previous")
#define  GET_PAGE_NUMBER _T("GetPageNumber")
#define  GET_CURRENT_DOCUMENT_STATE1 _T("GetCurrentDrawingState")
#define  GET_CURRENT_DOCUMENT_STATE _T("GetCurrentDocumentState")
#define  PAGE_JUMP _T("PageJump")
#define  CLOSE_DOCUMENT _T("CloseDocument")

#define GET_DVW_STATE_VARIABLE	 _T("GetDVWStateVariable")
#define RESCAN_NETWORK			 _T("RescanNetwork")
#define GET_DVW_DEVICE_INFO 	 _T("GetDeviceInfo")
#define GET_DVW_DEVICE_LIST  	 _T("GetDeviceList")




//Event state 
#define OPEN_FAIL _T("OpenFail")
#define DOWNLOADING _T("Downloading")
#define DOWNLOAD_FAIL _T("DownloadFail")
#define OPENING  _T("Opening")
#define DRAWING _T("Drawing")
#define SHOWING _T("Displaying") //Showing
#define END _T("End")

/*parameters*/
#define PROGRESS_VALUE					_T("Value")
#define RESOURCE_URI					_T("ResourceURI")
#define CURRENT_RESOURCE_METADATA					_T("CurrentResourceMetaData")
#define INSTANCE_ID _T("InstanceID")
#define CLIENT_RECT_MAX_WIDTH					_T("ClientRect_MaxWidth")
#define CLIENT_RECT_MAX_HEIGHT					_T("ClientRect_MaxHeight")
#define COMPRESS_METHOD					_T("Compress_Method")
#define DISPLAY_WIDTH					_T("Display_Width")
#define DISPLAY_HEIGHT					_T("Display_Height")
#define THUMB_WIDTH					_T("Thumb_Width")
#define THUMB_HEIGHT					_T("Thumb_Height")
#define THUMB_COLOR_DEPTH					_T("Thumb_ColorDepth")
#define THUMB_ENCODED_DATA					_T("Thumb_EncodedData")
#define RATIO					_T("Ratio")
#define X_OFFSET					_T("X_Offset")
#define Y_OFFSET					_T("Y_Offset")
#define CURRENT_PAGE					_T("CurrentPage")
#define TOTAL_PAGE					_T("TotalPage")
#define PAGE_NUMBER					_T("PageNumber")
#define DRAWING_STATE					_T("DrawingState")
#define LAST_CHANGE					_T("DrawingState")
#define UDN               					_T("UDN")
#define ACTIONNAME 					_T("ActionName")
#define  CONN_ID						_T("ConnectionID")
#define LAST_DV_CHANGE					_T("LastChange")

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

#define  EXCEPTION_NAME 			_T("ExceptionName")
#define  DOC_VIEWER			_T("DocumentViewer")
#define  DEVICE_COUNT                _T("DeviceCount")
#define  IP_ADDRESS 					_T("IPAddress")



#define STAT_VAR_VALUE				_T("StateVariableValue")
#define STAT_VAR_NAME                _T("StateVariableName")
#define ALLOW_VAR_VALUE_LIST			_T("AllowedVariableValueList")
#define DEVICE_EVENT_TYPE			_T("EventType")
#define VAR_DEF_VALUE			_T("VariableDefaultValue")

#define DVCP_DESCRIPTION_FILE_PATH _T("../../../../deployment/winxp/DLNA/DVCP/xml")


//#define SERVICE_TYPE				_T("urn:samsung.com:service:DocumentViewer:1")
#define SERVICE_TYPE				_T("urn:schemas-samsung-com:service:DocumentViewer")
//change this 

#define	DEVICE_SERVICE_STRING					_T("DocumentViewer")
/*device info */

struct stValInfo
{
	SMPInt		valCode;
	SMPInt		noOfAttribs;
	const SMPChar*	pValAttribList[15];
	SMPInt		attriflag[15];
}  ;

typedef enum{
	REQUEST_GET_DOWNLOADING_PROGRESS = 0,
	REQUEST_LOAD_DOCUMENT,
	REQUEST_GET_THUMB ,
	REQUEST_ZOOM ,
	REQUEST_HAND ,
	REQUEST_NEXT, 
	REQUEST_PREVIOUS,
	REQUEST_GET_PAGE_NUMBER,
	REQUEST_GET_CURRENT_DOCUMENT_STATE,
	REQUEST_PAGE_JUMP,
	REQUEST_CLOSE_DOCUMENT,
	REQUEST_GET_DVW_STATE_VARIABLE
} REQUEST;

typedef enum
{

	RESPONSE_GET_DOWNLOADING_PROGRESS = 0,
	RESPONSE_LOAD_DOCUMENT,
	RESPONSE_GET_THUMB ,
	RESPONSE_ZOOM ,
	RESPONSE_HAND ,
	RESPONSE_NEXT, 
	RESPONSE_PREVIOUS,
	RESPONSE_GET_PAGE_NUMBER,
	RESPONSE_GET_CURRENT_DOCUMENT_STATE,
	RESPONSE_PAGE_JUMP,
	RESPONSE_CLOSE_DOCUMENT,
	RESPONSE_GET_DVW_STATE_VARIABLE,
	RESPONSE_GET_DVW_DEVICE_INFO,
	RESPONSE_GET_DVW_DEVICE_LIST
}RESPONSE;




typedef enum
{
	COMMAND_REQ_GET_DOWNLOADING_PROGRESS,
	COMMAND_REQ_LOAD_DOCUMENT,
	COMMAND_REQ_GET_THUMB,
	COMMAND_REQ_ZOOM,
	COMMAND_REQ_HAND,
	COMMAND_REQ_NEXT,
	COMMAND_REQ_PREVIOUS,
	COMMAND_REQ_GET_PAGE_NUMBER,
	COMMAND_REQ_GET_CURRENT_DOCUMENT_STATE,
	COMMAND_REQ_PAGE_JUMP,
	COMMAND_REQ_CLOSE_DOCUMENT,
	COMMAND_REQ_GET_DVW_STATE_VARIABLE,
	COMMAND_RES_GET_DOWNLOADING_PROGRESS,
	COMMAND_RES_LOAD_DOCUMENT,
	COMMAND_RES_GET_THUMB ,
	COMMAND_RES_ZOOM ,
	COMMAND_RES_HAND ,
	COMMAND_RES_NEXT, 
	COMMAND_RES_PREVIOUS,
	COMMAND_RES_GET_PAGE_NUMBER,
	COMMAND_RES_GET_CURRENT_DOCUMENT_STATE,
	COMMAND_RES_PAGE_JUMP,
	COMMAND_RES_CLOSE_DOCUMENT,
	COMMAND_RES_GET_DVW_STATE_VARIABLE,
	COMMAND_RES_GET_DVW_DEVICE_INFO,
	COMMAND_RES_GET_DVW_DEVICE_LIST,
	COMMAND_RES_DEVICE_NOTIFY_EVENT,
	COMMAND_RES_STATUS_NOTIFY_EVENT,

	COMMAND_ERR = 0
}SMP_DVCP_EVENT;


#endif

