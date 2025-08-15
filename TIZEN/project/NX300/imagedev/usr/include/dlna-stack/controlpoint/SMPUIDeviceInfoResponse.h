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
* @file		SMPUIDeviceInfoResponse.h
* @brief	SMPUI Device Info Reponse Class
* @author	Manjunath D (manjunath.d@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/


#ifndef SMP_UI_DEVICE_INFO_RESPONSE
#define SMP_UI_DEVICE_INFO_RESPONSE

#include "SMPAppInterface.h"
#include "SMPStructure.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


class HSmpDeviceInfoResponse
{
public:

	/**
		* This function returns an instance of HSmpDeviceInfoResponse class
		*
		* @param	SMPVoid
		*
		* @return 	returns instance of HSmpDeviceInfoResponse class
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance();
		*
		* @endcode
		*/
		
	static HSmpDeviceInfoResponse* GetInstance( SMPVoid );
	
	/**
		* This function destroys the instance of HSmpDeviceInfoResponse
		*
		* @param	SMPVoid
		*
		* @return 	SMPVoid
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::DestroyInstance();
		*
		* @endcode
		*/
		
	static SMPVoid DestroyInstance( SMPVoid );
	
	/**
		* This function validates the device info responce
		*
		* @param	[IN] SMPEvent
		* @param	[IN] SMPResponse
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	SMP_ERROR_CODE ValidateDeviceInfoResponse(IN SMP_EVENT nEvent, IN SMPResponse pUIResponse);

	/**
		* This function frees Device Info Response data
		*
		* @param	[IN] SMPEvent
		* @param	[IN] SMPResponse
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->ReleaseUIDeviceInfoResponseData(nEvent, pUIResponse) ;
		*
		* @endcode
		*/
		
	SMP_ERROR_CODE ReleaseUIDeviceInfoResponseData(IN SMP_EVENT nEvent, IN SMPResponse pUIResponse);

	/**
		* This function gets the device UDN information from Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] Device UDN		
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetDeviceUDN(pUIResponse, pDeviceUDN);
		*
		* @endcode
		*/
	SMP_ERROR_CODE HSmpGetDeviceUDN(IN SMPResponse pUIResponse, OUT SMPChar** pDeviceUDN);

	/**
		* This function gets the device Type information from Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] Device Type		
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetDeviceType(pUIResponse, pDeviceType);
		*
		* @endcode
		*/
		
	SMP_ERROR_CODE HSmpGetDeviceType(IN SMPResponse pUIResponse, OUT SMPChar** pDeviceType);

	/**
		* This function gets the device Name information from Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] Device Name		
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetDeviceName(pUIResponse, pDeviceName);
		*
		* @endcode
		*/
		
	SMP_ERROR_CODE HSmpGetDeviceName(IN SMPResponse pUIResponse, OUT SMPChar** pDeviceName);

	/**
		* This function gets the UDN information from Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] UDN
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetUDNFromDetailDeviceInfo(pUIResponse, pUDN);
		*
		* @endcode
		*/
		
    SMP_ERROR_CODE HSmpGetUDNFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pUDN );

	/**
		* This function gets the device Name information from Detailed Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] Device Name		
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetDeviceNameFromDetailDeviceInfo(pUIResponse, pDeviceName);
		*
		* @endcode
		*/
		
    SMP_ERROR_CODE HSmpGetDeviceNameFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pDeviceName );

	/**
		* This function gets the pIPAddress information from Detailed Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] IP Address	
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetIPAddressFromDetailDeviceInfo(pUIResponse, pIPAddress);
		*
		* @endcode
		*/
		
    SMP_ERROR_CODE HSmpGetIPAddressFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pIPAddress );
	
	/**
		* This function gets the Device Type information from Detailed Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] Device Type	
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetDeviceTypeFromDetailDeviceInfo(pUIResponse, pDeviceType);
		*
		* @endcode
		*/

    SMP_ERROR_CODE HSmpGetDeviceTypeFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pDeviceType );

	/**
		* This function gets the model number information from Detailed Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] model number
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetModelNoFromDetailDeviceInfo(pUIResponse, pDeviceType);
		*
		* @endcode
		*/
		
	SMP_ERROR_CODE HSmpGetModelNoFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pModelNumber );

	/**
		* This function gets the serial number information from Detailed Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] model number
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetSerialNoFromDetailDeviceInfo(pUIResponse, pSerialNumber);
		*
		* @endcode
		*/
		
	SMP_ERROR_CODE HSmpGetSerialNoFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pSerialNumber );

	/**
		* This function gets the Manufacturer Name information from Detailed Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] Manufacturer Name
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetManufacNameFromDetailDeviceInfo(pUIResponse, pManufacturerName);
		*
		* @endcode
		*/
		
	SMP_ERROR_CODE HSmpGetManufacNameFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pManufacturerName );

	/**
		* This function gets the Model Name information from Detailed Device Info response
		*
		* @param	[IN] SMPResponse
		* @param	[OUT] model Name
		*
		* @return 	SMP_ERROR_CODE
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*	HSmpDeviceInfoResponse::GetInstance()->HSmpGetModelNameFromDetailDeviceInfo(pUIResponse, pModelName);
		*
		* @endcode
		*/
		
	SMP_ERROR_CODE HSmpGetModelNameFromDetailDeviceInfo(IN SMPResponse pResponse, OUT SMPChar** pModelName );

private:

	/**
		* This is a default constructor for HSmpDeviceInfoResponse
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/	
		
	HSmpDeviceInfoResponse();

	/**
		* This is a destructor for HSmpDeviceInfoResponse
		*
		* @param	None
		*
		* @return 	None
		*
		* @ingroup	HSmpDeviceInfoResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	~HSmpDeviceInfoResponse();

	static HSmpDeviceInfoResponse* m_hDevInfoResp;
	
	static DEVICE_INFO_T* m_DeviceInfo;

};

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif//SMP_UI_DEVICE_INFO_RESPONSE

