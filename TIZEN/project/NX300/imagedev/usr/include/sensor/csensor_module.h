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
* @file		csensor_module.h
* @brief	sensor devices of DRIMe IV
*
* @author	Jeon, Seungchul
* @date		2012. 11. 14.
* @history
*   - 2012. 11. 14. sc.jun
* 	  - Create first version
*******************************************************************************/

#ifndef __CSENSOR_MODULE_H__
#define __CSENSOR_MODULE_H__


#include <vector>
#include "sensor_api.h"
using namespace std;

typedef struct
{
	const char * cmd;
	long param1;
	long param2;
} CMD_MSG;


typedef struct
{
	unsigned int id;
	sensor_callback_func func;
} SENSOR_CB;

class csensor_module
{
public:
	csensor_module(unsigned int module_ID);
	~csensor_module();

	virtual bool initialize() = 0;
	virtual bool deinitialize() = 0;
	virtual bool command_proc() = 0;
	virtual bool update_value() = 0;
	virtual long get_value(const char * property) = 0;

	bool do_command(const char * cmd, long param1, long param2);
	bool set_callback(unsigned int id, sensor_callback_func cb);
	bool unset_callback(unsigned int id, sensor_callback_func cb);
	
protected:
	void send_callback(unsigned int id, void * res);
	
	pthread_mutex_t m_mutex;
	int m_msgid;
	void lock();
	void unlock();
private:
	pthread_mutex_t m_mutex_callback;
	vector<SENSOR_CB> m_vecCallBack;
	unsigned int m_module_ID;
	
};


#endif // __CSENSOR_MODULE_H__

