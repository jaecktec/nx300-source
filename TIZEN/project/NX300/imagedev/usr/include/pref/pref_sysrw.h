/*
*  prefman

* Copyright (c) 2000 - 2012 Samsung Electronics Co., Ltd. All rights reserved.

* Contact: Hyeog Man Kwon <hman.kwon@samsung.com>

* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at

* http://www.apache.org/licenses/LICENSE-2.0

* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.

*/


#ifndef __PREF_SYS_RW_H__
#define __PREF_SYS_RW_H__

#include <pref.h>

/**
 * System rw preference data structures
 */
typedef struct pref_sysrw_s {
	pref_header_t header;

	u32 shutter_count;
	s32 shutter_compenstaion_time;
	s32 shutter_compenstaion_buffer[10];
	s32 shutter_compenstaion_buffer_size;
	u32 shutter_err81_count;
	u32 shutter_err91_count;
	s8  gold_ver_name[512];
} __ATTRIB_PACK__ pref_sysrw_t;

/** System rw development preference */
extern const pref_sysrw_t pref_sysrw_default;


/**
 * System rw preference offsets
 */
#define SYSRWPREF_SHUTTER_COUNT PREF_OFFSET(pref_sysrw_t, shutter_count)
#define SYSRWPREF_SHUTTER_COMPENSATION_TIME PREF_OFFSET(pref_sysrw_t, shutter_compenstaion_time)
#define SYSRWPREF_SHUTTER_COMPENSATION_BUFFER PREF_OFFSET(pref_sysrw_t, shutter_compenstaion_buffer)
#define SYSRWPREF_SHUTTER_COMPENSATION_BUFFER_SIZE PREF_OFFSET(pref_sysrw_t, shutter_compenstaion_buffer_size)
#define SYSRWPREF_SHUTTER_ERR81_COUNT PREF_OFFSET(pref_sysrw_t, shutter_err81_count)
#define SYSRWPREF_SHUTTER_ERR91_COUNT PREF_OFFSET(pref_sysrw_t, shutter_err91_count)
#define SYSRWPREF_GOLD_VER_NAME PREF_OFFSET(pref_sysrw_t, gold_ver_name)


/**
 * System rw preference size
 */
#define SYSRWPREF_SHUTTER_COUNT_SZ PREF_SIZE(pref_sysrw_t, shutter_count)
#define SYSRWPREF_SHUTTER_COMPENSATION_TIME_SZ PREF_SIZE(pref_sysrw_t, shutter_compenstaion_time)
#define SYSRWPREF_SHUTTER_COMPENSATION_BUFFER_SZ PREF_SIZE(pref_sysrw_t, shutter_compenstaion_buffer)
#define SYSRWPREF_SHUTTER_COMPENSATION_BUFFER_SIZE_SZ PREF_SIZE(pref_sysrw_t, shutter_compenstaion_buffer_size)
#define SYSRWPREF_SHUTTER_ERR81_COUNT_SZ PREF_SIZE(pref_sysrw_t, shutter_err81_count)
#define SYSRWPREF_SHUTTER_ERR91_COUNT_SZ PREF_SIZE(pref_sysrw_t, shutter_err91_count)
#define SYSRWPREF_GOLD_VER_NAME_SZ PREF_SIZE(pref_sysrw_t, gold_ver_name)


/** System rw preference info */
extern const pref_info_t pref_sysrw_info[];

#endif
