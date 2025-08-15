/******************************************************************************/
/**
* <B><I>
* Copyright 2010 by Samsung Electronics, Inc.<br>
* 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyungki-Do, Korea. All rights reserved.<br>
* <br>This software is the confidential and proprietary information of Samsung Electronics, Inc.
*  ("Confidential Information").<br>
* You shall not disclose such Confidential Information and shall use it only in
* accordance with the terms of the license agreement you entered into with Samsung.
* <br><br></I></B>
*
* @file		sensor.cpp
* @brief	sensor devices of DRIMe IV
*
* @author	Jeon, Seungchul
* @date		2012. 11. 14.
* @history
*   - 2012. 11. 14. sc.jun
* 	  - Create first version
*******************************************************************************/

#ifndef __SENSOR_API_H__
#define __SENSOR_API_H__


#ifdef __cplusplus
extern "C"
{
#endif

#include <pthread.h>
#include <diosal/fx_semaphore.h>

typedef enum 
{
	SID_ACCEL = 0,
	SID_THERM,
	SID_FLIP,

	SID_MAX
} SENSOR_ID;


enum accelerometer_rotate_state {
	ROTATION_UNKNOWN	 		= 0,
	ROTATION_EVENT_0			= 1,	/*CCW base*/
	ROTATION_EVENT_90			= 2,	/*CCW base*/
	ROTATION_EVENT_180			= 3,	/*CCW base*/
	ROTATION_EVENT_270			= 4,	/*CCW base*/
	ROTATION_EVENT_TOP			= 5,	/*CCW base*/
	ROTATION_EVENT_BTM			= 6,	/*CCW base*/
};


/**
 * callback id
 */
enum accel_callback_ID {
	ACCEL_CBID_GET_ROLL_PITCH = 0,
	ACCEL_CBID_CALIBRATION_DONE,
	ACCEL_CBID_ROTATION_CHANGED,
	ACCEL_CBID_MAX
};

enum therm_callback_ID {
	THERM_CBID_CHANGED = 0,
	THERM_CBID_MAX
};

enum flip_callback_ID {
	FLIP_CBID_CHANGED = 0,
	FLIP_CBID_MAX
};

typedef void (*sensor_callback_func)(unsigned int id, void * res);

class csensor_module;

class sensorapi
{
public:
	static bool initialize();
	static void start();
	static void stop();
	static long get_value(SENSOR_ID sid, const char * property);
	static bool do_command(SENSOR_ID sid, const char * cmd, long param1, long param2);
	static bool set_callback(SENSOR_ID sid, unsigned int callback_id, sensor_callback_func cb);
	static bool unset_callback(SENSOR_ID sid, unsigned int callback_id, sensor_callback_func cb);
	
private:
	static void * main_loop(void * data);
	static bool m_b_initialized;
	static bool m_b_stop;
	static bool m_b_stopped;
	static int m_polling_time;
	static csensor_module* m_module_list[SID_MAX];
	static pthread_t m_thid;
    static fx_semaphore m_polling_sem;	
};

#ifdef __cplusplus
}
#endif



#endif // __SENSOR_API_H__

