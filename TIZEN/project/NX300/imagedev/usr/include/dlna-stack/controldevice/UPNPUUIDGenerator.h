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
* @file		UPNPUUIDGenerator.h
* @brief	This file contains the declarations for UPNPUUIDGenerator class.
* @author   Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef  UPNP_UUID_GENERATOR_H
#define  UPNP_UUID_GENERATOR_H

#include "SMPString.h"

typedef struct
{
    SMPUint32  timeLow;
    SMPUint16  timeMid;
    SMPUint16  timeHighAndVersion;
    SMPUint8   clockSeqHighAndReserved;
    SMPUint8   clockSeqLow;
    SMPUint8* node;
}UUId;

class UPNPUUIDGenerator
{

private:

	/**
		* @brief  	Creates UUID for Subscription Request
		*
		* @param	[in] Reference to UUID
		*
		* @return 	CORE_SUCCESS in case of success, CORE_FAILED otherwise
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	static SMPInt __UuidCreate( UUId& pUuid);

	/**
		* @brief  	Creates UUID for Device UDN
		*
		* @param	[in] Reference to UUID
		*
		* @return 	CORE_SUCCESS in case of success, CORE_FAILED otherwise
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	static SMPInt __DeviceUuidCreate(UUId& pUuid);


	/**
		* @brief  	Sets UUID information
		*
		* @param	[in] Reference to UUID
		* @param	[in] Clock Sequence
		* @param	[in] TimeStamp Lower 16 bits
		* @param	[in] TimeStamp Higher 16 bits		
		* @param	[in] iEEE Node identifier information		
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	static SMPVoid __FormatUuidVer1 (UUId& pId, SMPUint16 clockSeq, SMPUint32 timeStampLow, SMPUint32 timeStampHigh, SMPUint8* pNode);

	/**
		* @brief  	Generates a random number
		*
		* @param	SMPVoid		
		*
		* @return 	Returns generated random number
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	static SMPUint16 __GenerateRandom (SMPVoid);

	/**
		* @brief  	Returns an iEEE node identifier
		*
		* @param	[out] pointer iEEE node identifier 		
		*
		* @return 	Returns CORE_SUCCESS if success, CORE_FAILED otherwise.
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPInt __GetieeeNodeIdentifier(SMPUint8** ppNode );

	/**
		* @brief  	Returns current time information
		*
		* @param	[out] Time Stamp Lower 16 bits
		* @param	[out] Time Stamp Higher 16 bits		
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid __GetCurrentTime (SMPUint32* pTimestampLow , SMPUint32* pTimestampHigh);

	/**
		* @brief  	Returns system time information
		*
		* @param	[out] Time Stamp Lower 16 bits
		* @param	[out] Time Stamp Higher 16 bits		
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

	static SMPVoid __GetSystemTime(SMPUint32* pUuidTimeLow , SMPUint32* pUuidTimeHigh);

	/**
		* @brief  	Converts UUID structure to string format.
		*
		* @param	[in] UUId structure
		*
		* @return 	UUID String
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
	static SMPString* __ConvertUUidToString (const UUId& u );
public:

	/**
		* @brief  	validates UUID string
		*
		* @param	[in] UUId string
		*
		* @return 	Returns CORE_SUCCESS if success, CORE_FAILED otherwise.
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/	
	static SMPInt ValidateUuid(const SMPString *pUuid);

	/**
		* @brief  	Creates UUID for subscription and Converts UUID structure to string format and returns UUID String.
		*
		* @param	[out] UUId string
		*
		* @return 	Returns CORE_SUCCESS if success, CORE_FAILED otherwise.
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	static SMPInt GetUuid( SMPString **szUuid );
	
	/**
		* @brief  	Creates UUID for device UDN and Converts UUID structure to string format and returns UUID String.
		*
		* @param	[out] UUId string
		*
		* @return 	Returns CORE_SUCCESS if success, CORE_FAILED otherwise.
		*
		* @ingroup	UPNPUUIDGenerator
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	static SMPInt GetDeviceUuid(SMPString**szUuid );

	static UPNPUUIDGenerator* _instance;

	static SMPInt nInited ;

	static SMPUint32 timeLastLow ;

	static SMPUint32 timeLastHigh;

	static SMPUint16 uuidsTick;
};

#endif // UPNP_UUID_GENERATOR_H



