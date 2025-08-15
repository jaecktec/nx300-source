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
* @file		SMPTime.h
* @brief	This file has the declarations for SMPTime class
* @author   Ajay Gautam	( Ajay.Gautam@samsung.com )
* @version	$1.0$
*/
 
/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

/**
 * This file redefines standard library functions by simple macros or a new
 * implementation. Wrapping a standard library function with a macro helps us to
 * replace the function with a new one without modifying other parts of source codes.
 * The main reason for replacing them is the case that a standard library function
 * is mal-functioned at some targets or we want to improve its performance.
 *
 * @author	Ajay.Gautam
 */

#ifndef _SMP_TIME_H_
#define _SMP_TIME_H_


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
#include "SMPType.h"
#include "SMPString.h"

class SMPTime
{

public:

	/**
	  * This function gets the elapsed time information
		  *
		  * @param	 none
  	   	  * @return  SMPTimeMilliSec
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPTimeMilliSec	GetElapsedTime(SMPVoid);

	/**
	  * This function gets the time information
		  *
		  * @param	 none
  	   	  * @return  SMPTimeSec
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPTimeSec	GetTime(SMPVoid);

	/**
	  * This function gets local time in milli second format
		  *
		  * @param	 [OUT] stSMPTimeMilliSec
  	   	  * @return  success/ failure
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPBool	SMPGetMilliSeconds(stSMPTimeMilliSec* pMilliSec);

	/**
	  * This function converts local 2 UTC 
		  *
		  * @param	 [IN] seconds
  	      * @param	 [IN] timezoneOffset
  	      * @param	 [IN] daylightSavingOffset
 	   	  * @return  day light saving offset information
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPUint64	SMPConvertLocal2UTC(SMPUint64 seconds, SMPInt32 timezoneOffset, SMPInt32 daylightSavingOffset);

	/**
	  * This function gets the day light saving offset
		  *
		  * @param	 none
 	   	  * @return  day light saving offset information
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPInt		SMPGetDayLightSavingOffset(SMPVoid);

	/**
	  * This function gets the time zone offset
		  *
		  * @param	 none
 	   	  * @return  zone offset information
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPInt		SMPGetTimeZoneOffset(SMPVoid);

	/**
	  * This function gets the Local Time information
		  *
		  * @param	 none
 	   	  * @return  local time info in seconds
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPUint64	SMPGetLocalTime(SMPVoid);

	/**
	  * This function converts seconds to Date Time format
		  *
		  * @param	 [IN] SMPTimeSec
  	      * @param	 [OUT] stSMPDateTime
	   	  * @return  success /failure
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPBool	SMPSecondsToDateTime(SMPTimeSec seconds, stSMPDateTime* pDateTime);	

	/**
	  * This function gets the day of the week
		  *
		  * @param	 [IN] stSMPDate
	   	  * @return  success /failure
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPInt		SMPGetDayOfWeek(const stSMPDate* pDate);	

	/**
	  * This function gets the current GMT Date Time
		  *
		  * @param	 [OUT] stSMPDateTime
	   	  * @return  success /failure
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPBool	GetCurrentGMTDateTime(stSMPDateTime* datetime);	

	/**
	  * This function sets the seed for random number generator
		  *
		  * @param	 SMPUint - seed value
	   	  * @return  success /failure
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPUint32	SMPSeedRand(SMPUint seed);

	/**
	  * This function generates a random number
		  *
		  * @param	 none
	   	  * @return  Random integer
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPInt	SMPRand( SMPVoid );

	/**
	  * This function gets an instance of SMPTime
		  *
		  * @param	 none
	   	  * @return  SMPTime
		  * @see	 None
		  * @remark	 None
		  *
	  */
	static SMPTime* GetInstance( SMPVoid ) ;

	/**
	  * This function destroyes SMPTime Instance
		  *
		  * @param	 none
	   	  * @return  none
		  * @see	 None
		  * @remark	 None
		  *
	  */
	static SMPVoid DestroyInstance( SMPVoid ) ;

	/**
	  * This function retrieves the Time Zone Information
		  *
		  * @param	 SMPTimeZone
	   	  * @return  0 - success / 1- Failure 
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPBool	SMPGetTimeZoneInfo(SMPTimeZone* pTZ);

	/**
	  * This function is destructor for SMPTime
		  *
		  * @param	 None
	   	  * @return  Integer 
		  * @see	 None
		  * @remark	 None
		  *
	  */
	~SMPTime() ;

private:

	/**
	  * This function is default constructor for SMPTime
		  *
		  * @param	 None
	   	  * @return  Integer 
		  * @see	 None
		  * @remark	 None
		  *
	  */
	SMPTime() ;

	static SMPTime* m_pSMPTime ;
	


} ;
#ifdef __cplusplus
}
#endif  /* __cplusplus */


#endif //_SMP_TIME_H_

