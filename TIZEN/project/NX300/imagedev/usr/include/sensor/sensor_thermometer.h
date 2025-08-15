/*
 *  libslp-sensor
 *
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: Prasanna Kumar <kmr.prasanna@samsung.com>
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

#ifndef __SAMSUNG_LINUX_SENSOR_THERMOMETER_H__
#define __SAMSUNG_LINUX_SENSOR_THERMOMETER_H__

//! Pre-defined events for the thermometer sensor


#ifdef __cplusplus
extern "C"
{
#endif


/**
 * @defgroup SENSOR_THERMOMETER thermometer Sensor
 * @ingroup SENSOR_FRAMEWORK
 *
 * These APIs are used to observe data from thermometer sensor.
 * @{
 */

/**
 * @file            sensor_thermometer.h
 * @brief         This file contains the data types of thermometer sensor API
 * @author      Prasanna Kumar (kmr.prasanna@samsung.com)
 * @date         2012-05-02
 * @version     0.1
 */


enum thermometer_data_id {
	THERMOMETER_BASE_DATA_SET = (THERMOMETER_SENSOR<<16) | 0x0001,
};

enum thermometer_evet_type {
	THERMOMETER_EVENT_DATA_REPORT = (THERMOMETER_SENSOR<<16) |0x0001,
};

enum thermometer_property_id {
	THERMOMETER_PROPERTY_UNKNOWN = 0,
	THERMOMETER_PROPERTY_SET_MAX_TEMPERATURE,
	THERMOMETER_PROPERTY_CHECK_TEMPERATURE,
};


/**
 * @}
 */

#ifdef __cplusplus
}
#endif


#endif
//! End of a file

