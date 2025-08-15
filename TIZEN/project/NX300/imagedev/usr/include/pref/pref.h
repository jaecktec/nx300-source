/*
 *  prefman
 *
 * Copyright (c) 2000 - 2012 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: Hyeog Man Kwon <hman.kwon@samsung.com>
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


#ifndef __PREF_H__
#define __PREF_H__

#include <pref_def.h>

/**
 * Enumeration about preference ID.
 *
 * Just add at the end of enumeration if you want to add.
 */
typedef enum {
	PREF_ID_SYS = 0, // factory, adjustment. 
	PREF_ID_APP,     // setting 
	PREF_ID_LINE,    // line 
	PREF_ID_SYSRW,   // rw data (restored after doing f/w upgrade)
	PREF_ID_CNT
} pref_id;


/** Magic code for preference */
#define PREF_MAGIC_CODE      (u32)(0x00330033)


__BEGIN_C_PROTO__

/**
 * Get a byte from preference data.
 *
 * @param id - pref id.
 * @param offset - offset to pref data. 
 * @returns - value.
 */
extern s8 pref_get_byte(pref_id id, u32 offset);

/**
 * Get 2 bytes from preference data in little endian.
 *
 * @param id - pref id.
 * @param offset - offset to pref data. 
 * @returns - value.
 */
extern s16 pref_get_short(pref_id id, u32 offset);

/**
 * Get 4 bytes from preference data in little endian.
 *
 * @param id - pref id.
 * @param offset - offset to pref data. 
 * @returns - value.
 */
extern s32 pref_get_long(pref_id id, u32 offset);

/**
 * Get data from preference data in little endian.
 *
 * @param id - pref id.
 * @param offset - offset to pref data. 
 * @param buf - destination buf. 
 * @param len - buf size.  
 * @returns - read bytes for success, 0 otherwise.
 */
extern u32 pref_get_bytes(pref_id id, u32 offset, u8 *buf, u32 len);

/**
 * Get addr corresponding to the preference data.
 * (Unsafe function: Not protected the area.)
 *
 * @param id - pref id (in).
 * @param size - pref size (out).
 * @returns - addr that preference data is stored in memory.
 */
extern u8 *pref_get_addr(pref_id id, u32 *size);

/**
 * Set a byte to preference data.
 *
 * @param id - pref id.
 * @param offset - offset to pref data. 
 * @param value - value to be set
 * @returns - number of bytes that is written into preference area. 
 */
extern int pref_set_byte(pref_id id, u32 offset, s8 value);

/**
 * Set 2 bytes to preference data.
 *
 * @param id - pref id.
 * @param offset - offset to pref data. 
 * @param value - value to be set
 * @returns - number of bytes that is written into preference area. 
 */
extern int pref_set_short(pref_id id, u32 offset, s16 value);

/**
 * Set 4 bytes to preference data.
 *
 * @param id - pref id.
 * @param offset - offset to pref data. 
 * @param value - value to be set
 * @returns - number of bytes that is written into preference area. 
 */
extern int pref_set_long(pref_id id, u32 offset, s32 value);

/**
 * Set data to preference data in little endian.
 *
 * @param id - pref id.
 * @param offset - offset to pref data. 
 * @param buf - source buf. 
 * @param len - buf size.  
 * @returns - read bytes for success, 0 otherwise.
 */
extern int pref_set_bytes(pref_id id, u32 offset, u8 *buf, u32 len);

/**
 * Load preference data from non-volatile device.
 *
 * @param id - pref id.
 * @returns - 0 for success, failure otherwise.
 */
extern int pref_load(pref_id id);

/**
 * Save preference data to non-volatile device.
 *
 * @param id - pref id.
 * @returns - 0 for success, failure otherwise.
 */
extern int pref_save(pref_id id);

/**
 * Load preference data with default value from non-volatile device.
 *
 * @param id - pref id.
 * @returns - 0 for success, failure otherwise.
 */
extern int pref_reset(pref_id id);

/**
 * Print offset and extra information of preference data.
 *
 * @param id - pref id.
 * @returns - 0 for success, failure otherwise.
 */
extern int pref_show_info(pref_id id);

/**
 * Print contents of preference data to stdout with hex format.
 *
 * @param id - pref id.
 * @returns - 0 for success, failure otherwise.
 */
extern int pref_dump(pref_id id);

/**
 * Get the name of the preference data.
 *
 * @param id - pref id.
 * @returns - ptr storing name if succeeded, NULL otherwise.
 */
extern const char *pref_get_name(pref_id id);

/**
 * Load preference data from the file.
 *
 * @param id - pref id.
 * @param id - path of the file to load.
 * @returns - 0 for success, failure otherwise.
 */
extern int pref_load_from_file(pref_id id, const char *filepath);

/**
 * Save preference data to the file.
 *
 * @param id - pref id.
 * @param id - path of the file to save.
 * @returns - 0 for success, failure otherwise.
 */
extern int pref_save_to_file(pref_id id, const char *filepath);

__END_C_PROTO__

#endif
