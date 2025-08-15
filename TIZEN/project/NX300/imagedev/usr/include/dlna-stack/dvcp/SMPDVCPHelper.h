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
* @file		SMPDVCPHelper.h
* @brief	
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



#ifndef PRCP_HELPER_
#define PRCP_HELPER_


#include "SMPDataType.h"
#include "SMPAppList.h"
#include "SMPAppInterface.h"
//#include "SMPStructure.h"  /* added for SMP_ERROR_CODE definition */

typedef SMPAppList* SMPExceptionInfo;
typedef SMPAppList* SMPResponse;
typedef SMPAppList* SMPRequest;




SMPRequest		HSmpDVCPAllocResources () ;
SMPBool			HSmpDVCPValidateCommand (IN SMPChar *actionName, IN SMPRequest CPRequest); 
SMP_ERROR_CODE  HSmpDVCPReleaseResources (IN SMPRequest CPRequest) ;
SMP_ERROR_CODE  HSmpDVCPSetEventType (SMPRequest CpRequest, SMPChar* pEvent);
SMP_ERROR_CODE  HSmpDVCPGetEventType (SMPResponse cpResponse, OUT SMPChar **Event) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfVariableDefaultValue  ( IN SMPResponse  arglist,    OUT SMPChar **  VariableDefaultValue  ) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfActionID(SMPResponse CpResponse , SMPUint* nActionID);
SMP_ERROR_CODE  HSmpDVCPGetActionId(SMPExceptionInfo exceptionInfo, SMPInt* nActionID);

SMP_ERROR_CODE  HSmpDVCPSetValueOfActionName (IN SMPRequest CPRequest, IN SMPChar *actionName) ; //done
SMP_ERROR_CODE  HSmpDVCPGetValueOfActionName (IN SMPRequest CPRequest, OUT SMPChar **actionName) ;//done

SMP_ERROR_CODE HSmpDVCPGetActionNameFromResponse ( IN SMPResponse pResponse, OUT SMPChar** pActionName );

SMP_ERROR_CODE  HSmpDVCPGetValueOfPercentDownload(IN SMPResponse CPResponse, OUT SMPChar **percentDownload);
SMP_ERROR_CODE  HSmpDVCPGetValueOfDisplay_Width(IN SMPResponse CPResponse, OUT SMPChar **Display_Width);
SMP_ERROR_CODE  HSmpDVCPGetValueOfDisplay_Height(IN SMPResponse CPResponse, OUT SMPChar **Display_Height);
SMP_ERROR_CODE  HSmpDVCPGetValueOfThumb_Width(IN SMPResponse CPResponse, OUT SMPChar **Thumb_Width);
SMP_ERROR_CODE  HSmpDVCPGetValueOfThumb_Height(IN SMPResponse CPResponse, OUT SMPChar **Thumb_Height);
SMP_ERROR_CODE  HSmpDVCPGetValueOfThumb_ColorDepth(IN SMPResponse CPResponse, OUT SMPChar **ColorDepth);
SMP_ERROR_CODE  HSmpDVCPGetValueOfThumb_EncodedData(IN SMPResponse CPResponse, OUT SMPChar **Thumb_EncodedData);
SMP_ERROR_CODE  HSmpDVCPGetValueOfCurrentPage(IN SMPResponse CPResponse, OUT SMPChar **CurrentPage);
SMP_ERROR_CODE  HSmpDVCPGetValueOfTotalPage(IN SMPResponse CPResponse, OUT SMPChar **TotalPage);
SMP_ERROR_CODE  HSmpDVCPGetValueOfDrawingState(IN SMPResponse CPResponse, OUT SMPChar **DrawingState);




SMP_ERROR_CODE  HSmpDVCPSetValueOfResourceURI(IN SMPRequest CPRequest, IN SMPChar *ResourceURI);
SMP_ERROR_CODE  HSmpDVCPSetValueOfCurrentResourceMetaData(IN SMPRequest CPRequest, IN SMPChar *CurrentResourceMetaData);
SMP_ERROR_CODE  HSmpDVCPSetValueOfClientRect_MaxWidth(IN SMPRequest CPRequest, IN SMPChar *ClientWidth);
SMP_ERROR_CODE  HSmpDVCPSetValueOfClientRect_MaxHeight(IN SMPRequest CPRequest, IN SMPChar *ClientHeight);
SMP_ERROR_CODE  HSmpDVCPSetValueOfCompress_Method(IN SMPRequest CPRequest, IN SMPChar *CompressMethod);
SMP_ERROR_CODE  HSmpDVCPSetValueOfRatio(IN SMPRequest CPRequest, IN SMPChar *Ratio);
SMP_ERROR_CODE  HSmpDVCPSetValueOfX_Offset(IN SMPRequest CPRequest, IN SMPChar *X_Offset);
SMP_ERROR_CODE  HSmpDVCPSetValueOfY_Offset(IN SMPRequest CPRequest, IN SMPChar *Y_Offset);
SMP_ERROR_CODE  HSmpDVCPSetValueOfPageNumber(IN SMPRequest CPRequest, IN SMPChar *PageNumber);


SMP_ERROR_CODE  HSmpDVCPSetValueOfVariableName (IN SMPResponse CPRequest, IN SMPChar *pStateVariableName);
SMP_ERROR_CODE  HSmpDVCPSetValueOfUDN (IN SMPResponse arglist, IN SMPChar *pUDN) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfUDN(IN SMPResponse arglist, OUT SMPChar **UDN) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfDeviceName (IN SMPResponse arglist, OUT SMPChar **DeviceName) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfDeviceType (IN SMPResponse arglist, OUT SMPChar **DeviceType) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfIPAddress (IN SMPResponse arglist, OUT SMPChar **IPAddress) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfManufacturerName (IN SMPResponse arglist, OUT SMPChar **ManufacturerName) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfManufacturerURL (IN SMPResponse arglist, OUT SMPChar **ManufacturerURL) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfModelName (IN SMPResponse arglist, OUT SMPChar **ModelName); 
SMP_ERROR_CODE  HSmpDVCPGetValueOfModelNumber (IN SMPResponse arglist, OUT SMPChar **ModelNumber) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfSerialNumber (IN SMPResponse arglist, OUT SMPChar **SerialNumber) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfVariableName (IN SMPResponse arglist, OUT SMPChar **VariableName) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfVariable  (IN SMPResponse arglist, OUT SMPChar **VariableValue) ;
SMP_ERROR_CODE  HSmpDVCPGetValueOfAllowedVariableValueList   (IN SMPResponse arglist, OUT SMPChar **AllowedVariableValueList ) ;
SMP_ERROR_CODE  HSmpDVCPGetDeviceCount  (IN SMPResponse cpResponse, OUT SMPInt* DeviceCount) ;
SMP_ERROR_CODE  HSmpDVCPGetDeviceUDNFromIndex (SMPResponse cpResponse, IN SMPInt iDeviceIndex, OUT SMPChar **pDeviceUDN); 
SMP_ERROR_CODE  HSmpDVCPGetDeviceNameFromIndex (SMPResponse cpResponse, IN SMPInt iDeviceIndex, OUT SMPChar **eDeviceName) ;


SMP_ERROR_CODE HSmpDVCPSetValueOfInstanceID(IN SMPRequest CPRequest, IN SMPChar* pID);
//SMP_ERROR_CODE HSmpDVCPGetValueOfInstanceID(SMPResponse CPRequest,SMPChar *ID);


#endif

