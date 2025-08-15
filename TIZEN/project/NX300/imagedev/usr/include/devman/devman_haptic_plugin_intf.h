/*
 *  devman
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


#ifndef __DEVMAN_HAPTIC_PLUGIN_INTF_H__
#define __DEVMAN_HAPTIC_PLUGIN_INTF_H__

#include "devman_haptic_ext.h"

typedef struct {
	void (*haptic_internal_prepare_node) (void);
	int (*haptic_internal_play_buffer) (int, const unsigned char *, int, int, int);
	int (*haptic_internal_play_file) (int, const char *, int, int, int);
	int (*haptic_internal_play_monotone) (int, int, int, int);
	int (*haptic_internal_get_buffer_duration) (int, const unsigned char *, int *);
	int (*haptic_internal_get_file_duration) (int, const char *, int *);
	int (*haptic_internal_initialize) (void);
	int (*haptic_internal_terminate) (void);
	int (*haptic_internal_open_composite_device) (int *, int, int *);
	int (*haptic_internal_open_device) (int, int*);
	int (*haptic_internal_set_device_property_string) (int, int, const char *);
	int (*haptic_internal_set_device_property_int32) (int, int, int);
	int (*haptic_internal_set_device_property_bool) (int, int, unsigned char);
	int (*haptic_internal_get_device_property_string) (int, int, int, char *);
	int (*haptic_internal_get_device_property_int32) (int, int, int *);
	int (*haptic_internal_get_device_property_bool) (int, int, unsigned char *);
	int (*haptic_internal_play_IVT_effect) (int, const unsigned char *, int, int *);
	int (*haptic_internal_play_IVT_effect_repeat) (int, const unsigned char *, int, unsigned char, int *);
	int (*haptic_internal_close_device) (int);
	int (*haptic_internal_stop_all_playing_effects) (int);
	int (*haptic_internal_get_device_count) (void);
	int (*haptic_internal_get_device_state) (int, int *);
	int (*haptic_internal_get_device_capability_bool) (int, int, unsigned char *);
	int (*haptic_internal_get_device_capability_int32) (int, int, int *);
	int (*haptic_internal_get_device_capability_string) (int, int, int, char *);
	int (*haptic_internal_get_IVT_effect_count) (const unsigned char *);
	int (*haptic_internal_get_IVT_effect_name) (const unsigned char *, int, int, char *);
	int (*haptic_internal_get_IVT_effect_name_u) (const unsigned char *, int, int, unsigned short *);
	int (*haptic_internal_get_IVT_effect_index_from_name) (const unsigned char *, const char *, int *);
	int (*haptic_internal_get_IVT_effect_index_from_name_u) (const unsigned char *, const unsigned short *, int *);
	int (*haptic_internal_stop_playing_effect) (int, int);
	int (*haptic_internal_get_IVT_effect_type) (const unsigned char *, int, int *);
	int (*haptic_internal_get_IVT_magsweep_effect_definition) (const unsigned char *, int, int *, int *, int *, int *, int *, int *, int *);
	int (*haptic_internal_get_IVT_periodic_effect_definition) (const unsigned char *, int, int *, int *, int *, int *, int *, int *, int *, int *);
	int (*haptic_internal_get_IVT_effect_duration) (const unsigned char *, int, int *);
	int (*haptic_internal_play_magsweep_effect) (int, int, int, int, int, int, int, int, int *);
	int (*haptic_internal_play_periodic_effect) (int, int, int, int, int, int, int, int, int, int *);
	int (*haptic_internal_modify_playing_magsweep_effect) (int, int, int, int, int, int, int, int, int);
	int (*haptic_internal_modify_playing_periodic_effect) (int, int, int, int, int, int, int, int, int, int);
	int (*haptic_internal_create_streaming_effect) (int, int *);
	int (*haptic_internal_destroy_streaming_effect) (int, int);
	int (*haptic_internal_play_streaming_sample) (int, int, const unsigned char *, int);
	int (*haptic_internal_play_streaming_sample_with_offset) (int, int, const unsigned char *, int, int);
	int (*haptic_internal_save_IVT_file) (const unsigned char *, const char *);
	int (*haptic_internal_delete_IVT_file) (const char *);
	int (*haptic_internal_pause_playing_effect) (int, int);
	int (*haptic_internal_resume_paused_effect) (int, int);
	int (*haptic_internal_get_effect_state) (int, int, int *);
	int (*haptic_internal_get_IVT_size) (const unsigned char *, int);
	int (*haptic_internal_initialize_IVT_buffer) (unsigned char *, int);
	int (*haptic_internal_insert_IVT_element) (unsigned char *, int, int, const HapticElement *);
	int (*haptic_internal_insert_IVT_element2) (unsigned char *, int, int, const HapticElement2 *);
	int (*haptic_internal_insert_IVT_element3) (unsigned char *, int, int, const HapticElement3 *);
	int (*haptic_internal_read_IVT_element) (const unsigned char *, int, int, int, HapticElement *);
	int (*haptic_internal_read_IVT_element2) (const unsigned char *, int, int, int, HapticElement2 *);
	int (*haptic_internal_read_IVT_element3) (const unsigned char *, int, int, int, HapticElement3 *);
	int (*haptic_internal_remove_IVT_element) (unsigned char *, int, int, int);
} devman_haptic_plugin_interface;

const devman_haptic_plugin_interface *get_devman_haptic_plugin_interface();

#endif	/* __DEVMAN_HAPTIC_PLUGIN_INTF_H__ */
