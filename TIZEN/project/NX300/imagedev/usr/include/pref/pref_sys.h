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


#ifndef __PREF_SYS_ID_H__
#define __PREF_SYS_ID_H__

#include <pref.h>

/**
 * System preference data structures
 */

typedef struct pref_sys_s {
	pref_header_t header;

	s8 CHECKSUM_START;
	s32 DATA_HEADER_SIZE;
	u8 DATA_HEADER[51200];
	s32 DATA_BODY_SIZE;
	u8 DATA_BODY[5242880];
	u8 CHECKSUM_END;

} __ATTRIB_PACK__ pref_sys_t;

/** Default system preference */
extern const pref_sys_t pref_sys_default;

/**
 * System preference offsets
 */
#define SYSPREF_CHECKSUM_START PREF_OFFSET(pref_sys_t, CHECKSUM_START)
#define SYSPREF_DATA_HEADER_SIZE PREF_OFFSET(pref_sys_t, DATA_HEADER_SIZE)
#define SYSPREF_DATA_HEADER PREF_OFFSET(pref_sys_t, DATA_HEADER)
#define SYSPREF_DATA_BODY_SIZE PREF_OFFSET(pref_sys_t, DATA_BODY_SIZE)
#define SYSPREF_DATA_BODY PREF_OFFSET(pref_sys_t, DATA_BODY)
#define SYSPREF_CHECKSUM_END PREF_OFFSET(pref_sys_t, CHECKSUM_END)

/**
 * System preference size
 */
#define SYSPREF_CHECKSUM_START_SZ PREF_SIZE(pref_sys_t, CHECKSUM_START)
#define SYSPREF_DATA_HEADER_SIZE_SZ PREF_SIZE(pref_sys_t, DATA_HEADER_SIZE)
#define SYSPREF_DATA_HEADER_SZ PREF_SIZE(pref_sys_t, DATA_HEADER)
#define SYSPREF_DATA_BODY_SIZE_SZ PREF_SIZE(pref_sys_t, DATA_BODY_SIZE)
#define SYSPREF_DATA_BODY_SZ PREF_SIZE(pref_sys_t, DATA_BODY)
#define SYSPREF_CHECKSUM_END_SZ PREF_SIZE(pref_sys_t, CHECKSUM_END)

/** System preference info */
extern const pref_info_t pref_sys_info[];

#endif
