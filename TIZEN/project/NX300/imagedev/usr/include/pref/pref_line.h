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


#ifndef __PREF_LINE_ID_H__
#define __PREF_LINE_ID_H__

#include <pref.h>

/**
 * System preference data structures
 */

typedef struct pref_line_s {
	pref_header_t header;

	s32 CONTROL_FINISH_STEP;
	s32 CONTROL_NEXT_STEP;
	s32 SCRIPT_PROGRESS_MARK;
	s32 LAST_ADJUST_RESULT;
	s32 SCRIPT_LOOP_COUNT;
	s32 PTP_AUTO_ENABLE;
	s32 SHUTTER_ERROR_01;
	s32 SHUTTER_ERROR_02;
	s32 SHUTTER_ERROR_03;
	s32 SHUTTER_ERROR_04;

} __ATTRIB_PACK__ pref_line_t;

/** Default system preference */
extern const pref_line_t pref_line_default;

/**
 * System preference offsets
 */
#define LINEPREF_CONTROL_FINISH_STEP PREF_OFFSET(pref_line_t, CONTROL_FINISH_STEP)
#define LINEPREF_CONTROL_NEXT_STEP PREF_OFFSET(pref_line_t, CONTROL_NEXT_STEP)
#define LINEPREF_SCRIPT_PROGRESS_MARK PREF_OFFSET(pref_line_t, SCRIPT_PROGRESS_MARK)
#define LINEPREF_LAST_ADJUST_RESULT PREF_OFFSET(pref_line_t, LAST_ADJUST_RESULT)
#define LINEPREF_SCRIPT_LOOP_COUNT PREF_OFFSET(pref_line_t, SCRIPT_LOOP_COUNT)
#define LINEPREF_PTP_AUTO_ENABLE PREF_OFFSET(pref_line_t, PTP_AUTO_ENABLE)
#define LINEPREF_SHUTTER_ERROR_01 PREF_OFFSET(pref_line_t, SHUTTER_ERROR_01)
#define LINEPREF_SHUTTER_ERROR_02 PREF_OFFSET(pref_line_t, SHUTTER_ERROR_02)
#define LINEPREF_SHUTTER_ERROR_03 PREF_OFFSET(pref_line_t, SHUTTER_ERROR_03)
#define LINEPREF_SHUTTER_ERROR_04 PREF_OFFSET(pref_line_t, SHUTTER_ERROR_04)

/**
 * System preference size
 */
#define LINEPREF_CONTROL_FINISH_STEP_SZ PREF_SIZE(pref_line_t, CONTROL_FINISH_STEP)
#define LINEPREF_CONTROL_NEXT_STEP_SZ PREF_SIZE(pref_line_t, CONTROL_NEXT_STEP)
#define LINEPREF_SCRIPT_PROGRESS_MARK_SZ PREF_SIZE(pref_line_t, SCRIPT_PROGRESS_MARK)
#define LINEPREF_LAST_ADJUST_RESULT_SZ PREF_SIZE(pref_line_t, LAST_ADJUST_RESULT)
#define LINEPREF_SCRIPT_LOOP_COUNT_SZ PREF_SIZE(pref_line_t, SCRIPT_LOOP_COUNT)
#define LINEPREF_PTP_AUTO_ENABLE_SZ PREF_SIZE(pref_line_t, PTP_AUTO_ENABLE)
#define LINEPREF_SHUTTER_ERROR_01_SZ PREF_SIZE(pref_line_t, SHUTTER_ERROR_01)
#define LINEPREF_SHUTTER_ERROR_02_SZ PREF_SIZE(pref_line_t, SHUTTER_ERROR_02)
#define LINEPREF_SHUTTER_ERROR_03_SZ PREF_SIZE(pref_line_t, SHUTTER_ERROR_03)
#define LINEPREF_SHUTTER_ERROR_04_SZ PREF_SIZE(pref_line_t, SHUTTER_ERROR_04)

/** System preference info */
extern const pref_info_t pref_line_info[];

#endif
