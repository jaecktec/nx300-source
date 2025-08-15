/*
 *  libslp-pm
 *
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: DongGi Jang <dg0402.jang@samsung.com>
 * 
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
*/ 


#ifndef __POWER_MANAGER_LIBRARY_H__
#define __POWER_MANAGER_LIBRARY_H__

/**
 * @defgroup POWER_MANAGER Power manager library 
 * @ingroup SYSTEM_FRAMEWORK
 * @brief Power manager control API library
 *
 * @open
 * @addtogroup POWER_MANAGER
 * @{
 * This library provides APIs to lock/unlock the power state of the system.
 * Power Manager controls the power state as following.
 * @image html power-manager-fsm.bmp "Fig. 1 State Diagram of Power Manager
 * <br> If there is no user input for a certain time, PM changes the power state 
 *  that has lower power consumption. <br> When the user input or other system interrupt occurs,
 *  PM rolls the state back immediately.<br> If applications or other frameworks want to stop 
 *  enter the specific state of power manager, use pm_lock_state() and pm_unlock_state()
 *  <br> Be careful! A caller process should unlock the power state after locking without timeout.
 *  <br> If you want to stay the LCD normal state, you can use 
 *  @li @c pm_lock_state(LCD_NORMAL, GOTO_STATE_NOW, 0)
 *  <p><br> After finishing your job with locking, call 
 *  @li @c pm_unlock_state(LCD_NORMAL, PM_RESET_TIMER)
 *  <p><br> Additionally, you can use the timeout for lock the state. 
 *  If timeout is set, caller process doesn't need to call the unlock API. 
 *  But the process should be alive.
 *  If caller process is dead, lock condition would be drop by the power manager.
 *  <p><br> Here is sample codes  
 * @code

#include "pmapi.h"
int main(int argc, char** argv)
{
	int result;

	printf("=========================================\n");
	printf("=  Lock / Unlock to transit a power manager state   =\n");
	printf("=========================================\n");

	result = pm_lock_state(LCD_NORMAL, GOTO_STATE_NOW,0); //Lock on lcd-off until explicit unlock.
	if (!result)
		printf("SUCCESS");
	else
		printf("FAILED");

	// DO something.

	result = pm_unlock_state(LCD_NORMAL,PM_RESET_TIMER); //Unlock
	if (!result)
		printf("SUCCESS");
	else
		printf("FAILED");

	result = pm_lock_state(LCD_OFF,STAY_CUR_STATE, 5000); // Lock on lcd-off during 5 seconds.
	if (!result)
		printf("SUCCESS");
	else
		printf("FAILED");

	// DO something.
	sleep(10);
	
	return 0;
}
 * @endcode 
 *
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  PM_CMD_LOCK,
  PM_CMD_UNLOCK,
  PM_CMD_TRANS,
  PM_CMD_TRIGSET,
  PM_CMD_TRIGREL 
} pm_cmd_t;

enum {
  LCD_NORMAL,
  LCD_OFF,
  SUSPEND
};

struct pm_msg
{
  int state;
  pm_cmd_t cmd;
  unsigned int data;
  unsigned int pid;
  unsigned int timeout;
};





/* parameters for pm_lock_state() */
#define GOTO_STATE_NOW	0x1
#define STAY_CUR_STATE	0x0

/* paramters for pm_unlcok_state() - details are described at 162 line */
#define PM_SLEEP_MARGIN	0x0	/**< keep guard time for unlock */
#define PM_RESET_TIMER	0x1	/**< reset timer for unlock */
#define PM_KEEP_TIMER	0x2	/**< keep timer for unlock */

/**
 * @fn int pm_lock_state	(unsigned int state, 
 * 							 unsigned int flag, 
 * 							 unsigned int timeout);
 * @brief This API is used to lock a particular power-state as the current power-state.\n
 * 		The parameter state specifies the power state which you want to lock LCD_NORMAL, LCD_DIM, LCD_OFF. \n
 * 		The second parameter Flag is set if you want to go the requested lock state directly.\n
 * 		The third parameter timeout specifies lock-timeout in milliseconds. 
 * 		If the value 0 is selected, the power state remains locked until pm_unlock_state is called.
 * @param[in] state target power state which you want to lock - LCD_NORMAL, LCD_DIM, LCD_OFF
 * @param[in] flag set if you want to go the lock state directly - GOTO_STATE_NOW, STAY_CUR_STATE
 * @param[in] timeout lock-timeout in miliseconds. 
 * 					  0 is always lock until calling pm_unlock_state
 * 					  If you call this function with same state in duplicate, 
 * 					  only last one will be processed and others are ignored.
 * @return 0 on success, -1 if failed
 * @see pm_unlock_state(), pm_change_state()
 * @par Example
 * @code
 * 	...
 * 	// Lock current state as LCD_NORMAL 
 * 	result = pm_lock_state(LCD_NORMAL, GOTO_STATE_NOW, SET_TIMEOUT); 
 * 	if( result < 0 )
 * 		printf("[ERROR] return value result =%d, \n",result);
 * 	else
 * 		printf("[SUCCESS]return value result =%d \n",result);
 *	...
 * @endcode 
 */
	int pm_lock_state(unsigned int, unsigned int, unsigned int);

/**
 * @fn int pm_unlock_state	(unsigned int state,
 * 							 unsigned int flag)
 * @brief This API is used to Unlock the power state. \n
 * 		The parameter state specifies the power state which you want to unlock .
 * 		Some examples are LCD_NORMAL, LCD_DIM, LCD_OFF.\n
 * 		The second parameter flag is set if you want to go to the requested state directly after unlocking. (NOT SUPPOERTED YET) 
 * 		This is valid only when the current state transition was blocked by the locking and this function call releases the blocking.
 * @param[in] state target power state which you want to unlock
 * @param[in] flag set timer which is going to the next state after unlocking
 * 		PM_SLEEP_MARGIN - If the current status is lcd off, pm reset timer to 5 second. If the current status is not lcd off, pm pm uses the existing timer.
 * 		PM_RESET_TIMER - Power-manager resets timer. (lcd normal : reset timer to predfined value which is set in setting module,  lcd dim or off : reset timer to 5 seconds)
 * 		PM_KEEP_TIMER - Power-manager uses the existing timer (if timer is already expired, pm changes the status) <br>
 * @return 0 on success, -1 if failed
 * @see pn_lock_state(), pm_change_state()
 * @par Example
 * @code
 * 	...
 *	//Un-lock NORMAL state so that power state change can occur with system-events 
 *	result = pm_unlock_state(LCD_NORMAL,PM_RESET_TIMER); 
 *	if( result < 0 ) 
 *		printf("[ERROR] return value result =%d, \n",result);
 *	else
 *		printf("[SUCCESS]return value result =%d \n",result);
 *	...
 * @endcode
 */
	int pm_unlock_state(unsigned int, unsigned int);

/**
 * @fn int pm_change_state(unsigned int state);
 * @brief This API is used to change the power manager state by force.
 * @param[in] state power manager state - LCD_NORMAL, LCD_DIM, LCD_OFF
 * @return 0 on success, -1 if failed.
 * @see pm_lock_state(), pm_unlock_state()
 * @pat Example
 * @code
 * 	...
 * 	result = pm_change_state(LCD_OFF);
 * 	if( result < 0 ) 
 *              printf("[ERROR] return value result =%d, \n",result);
 *      else
 *              printf("[SUCCESS]return value result =%d \n",result);
 *      ...
 * @endcode
 */
	int pm_change_state(unsigned int);

/**
 * @}
 */

/* VCONF VALUES */
enum {
	pmOK = 0,
	pmERR
};

#define	VCONFKEY_PM_TIME_DISPLAY	"memory/pwrmgr/display_time"
#define	VCONFKEY_PM_TIME_POWERSAVE	"memory/pwrmgr/powersave_time"
#define	VCONFKEY_PM_TIME_SUSP		"memory/pwrmgr/suspend_time"
#define	VCONFKEY_PM_STATE_ENTER		"memory/pwrmgr/state_enter"
#define	VCONFKEY_PM_STATE_RETURN	"memory/pwrmgr/state_return"

#define VCONFKEY_PM_POWEROFF				"memory/pwrmgr/poweroff"
enum {
	VCONFKEY_PM_POWEROFF_DISABLE = 0,	
	VCONFKEY_PM_POWEROFF_ENABLE,
};

#define VCONFKEY_PM_LOCK				"memory/pwrmgr/lock"
enum {
	VCONFKEY_PM_LOCK_NORMAL = 0,
	VCONFKEY_PM_LOCK_LCDOFF,
	VCONFKEY_PM_LOCK_SLEEP
};
/* defined in vconf-keys.h
#define VCONFKEY_PM_STATE				"memory/pwrmgr/state"
*/
enum {
	VCONFKEY_CAMPM_STATE_NORMAL = 0,
	VCONFKEY_CAMPM_STATE_LCDOFF,
	VCONFKEY_CAMPM_STATE_SLEEP
};

#define VCONFKEY_PM_TRIGGER "memory/pwrmgr/trigger"

int pm_set_trigger(unsigned int s_bits);
int pm_release_trigger(unsigned int s_bits);



#ifdef __cplusplus
}
#endif
#endif				/* __POWER_MANAGER_LIBRARY_H__ */
