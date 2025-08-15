/*
 * libmm-sound
 *
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: Seungbae Shin <seungbae.shin@samsung.com>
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

#include <stdlib.h>
#include <memory.h>
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sndfile.h>
#include <alsa/asoundlib.h>
#include <log.h>

#include <sys/stat.h>
#include <errno.h>

#include <mm_types.h>
#include <mm_error.h>
#include <mm_message.h>
#include <mm_debug.h>
#include <mm_sound.h>
#include <mm_sound_private.h>

#define KEYTONE_PATH "/tmp/keytone"		/* Keytone pipe path */
#define FILE_FULL_PATH 1024				/* File path length */

#define FRAME_SIZE 1024
#define THRESHOLD_KEYWAV_MAX    30      /* Maximum duration in ms for keysound wave files */

typedef struct {
	char filename[1024];
	int vol_type;
}ipc_t;


EXPORT_API
int mm_sound_play_keysound(const char *filename, const volume_type_t vol_type)
{
		
	int ret;
	
	char buffer[FRAME_SIZE*4]; /* 16-bit and two channels */
	int fd;
	SNDFILE *sndfile;
	SF_INFO sfinfo;

	unsigned int val, threshold;
	int dir;
	snd_pcm_t *handle = NULL;
	snd_pcm_hw_params_t *params;
	snd_pcm_uframes_t frames;

	PRINT_LOG("MMFW_SOUND", LC_NORMAL, "playing /usr/share/sounds/camera/keysound.wav\n");


	/* Open PCM device for playback. */
	ret = snd_pcm_open(&handle, "wm8994",
		SND_PCM_STREAM_PLAYBACK, 0);

	if (ret < 0) {
		PRINT_LOG("MMFW_SOUND", LC_NORMAL, "pcm device is in use. \n");
		goto wrap_up;
	}

	if ((fd = open("/usr/share/sounds/camera/keysound.wav", O_RDONLY)) == -1) {
		PRINT_LOG("MMFW_SOUND", LC_NORMAL, "file open failed\n");
		goto wrap_up;
	}

	memset(&sfinfo, 0, sizeof(sfinfo));
	sndfile = sf_open_fd(fd, SFM_READ, &sfinfo, 0);
	if (sndfile == NULL) {
		PRINT_LOG("MMFW_SOUND", LC_NORMAL, "sf_open_fd() failed\n");
		goto wrap_up1;
	}

	snd_pcm_hw_params_alloca(&params);
	snd_pcm_hw_params_any(handle, params);
	snd_pcm_hw_params_set_access(handle, params, SND_PCM_ACCESS_RW_INTERLEAVED);
	snd_pcm_hw_params_set_format(handle, params, SND_PCM_FORMAT_S16_LE);
	snd_pcm_hw_params_set_channels(handle, params, sfinfo.channels);
	val = (unsigned int)sfinfo.samplerate;
	snd_pcm_hw_params_set_rate_near(handle, params,	&val, &dir);
	frames = FRAME_SIZE;
	snd_pcm_hw_params_set_period_size_near(handle, params, &frames, &dir);
	ret = snd_pcm_hw_params(handle, params);
	if (ret < 0) {
		PRINT_LOG("MMFW_SOUND", LC_NORMAL, "unable to set hw parameters: %s\n", snd_strerror(ret));
		goto wrap_up;
	}
	snd_pcm_hw_params_get_period_size(params, &frames, &dir);

	//mm_sound_volume_set_value(0, 10);

	snd_pcm_sw_params_t *sw_params;

	ret = snd_pcm_sw_params_malloc(&sw_params);
	if (ret < 0) {
		PRINT_LOG("MMFW_SOUND", LC_NORMAL,"failed to allocate memory for sw_params: %s\n", snd_strerror(ret));
	}

	ret = snd_pcm_sw_params_current(handle, sw_params);
	if (ret < 0) {
		PRINT_LOG("MMFW_SOUND", LC_NORMAL,"failed to initialize sw_params: %s\n", snd_strerror(ret));
	}

	ret = snd_pcm_sw_params_set_avail_min(handle, sw_params, 1024U);
	if (ret < 0) {
		PRINT_LOG("MMFW_SOUND", LC_NORMAL,"failed to set sw_params (avail_min): %s\n", snd_strerror(ret));
	}

    threshold = (THRESHOLD_KEYWAV_MAX * 2 * sfinfo.samplerate * sfinfo.channels) / 1000; 
	ret = snd_pcm_sw_params_set_start_threshold (handle, sw_params, threshold);
	if (ret < 0) {
		PRINT_LOG("MMFW_SOUND", LC_NORMAL,"failed to set sw_params (start_threshold): %s \n", snd_strerror(ret));
	}

	ret = snd_pcm_sw_params (handle, sw_params);
	if (ret < 0) {
		PRINT_LOG("MMFW_SOUND", LC_NORMAL,"failed to set sw_params: %s\n", snd_strerror(ret));
	}

	snd_pcm_sw_params_free(sw_params);

	sf_count_t count;
	while (1) {
		count = sf_read_short(sndfile, (short*)buffer, frames*sfinfo.channels);
		ret = snd_pcm_writei(handle, buffer, frames);
		
		if (ret == -EPIPE) {
			/* EPIPE means underrun */
			PRINT_LOG("MMFW_SOUND", LC_NORMAL, "underrun occurred\n");
			snd_pcm_prepare(handle);
		} else if (ret < 0) {
			PRINT_LOG("MMFW_SOUND", LC_NORMAL, "error from writei: %s\n", snd_strerror(ret));
		}  else if (ret != (int)frames) {
			PRINT_LOG("MMFW_SOUND", LC_NORMAL, "short write, write %d frames\n", ret);
		}

		if (count != frames*sfinfo.channels) /* End of Stream */
			break;
	}

    ret = snd_pcm_start(handle);
    if (ret < 0){
        PRINT_LOG("MMFW_SOUND", LC_NORMAL, "error [%d] while doing pcm start \n", ret);
    }else{
        PRINT_LOG("MMFW_SOUND", LC_YELLOW, "success for doing pcm start \n");
    }
	sf_close(sndfile);
wrap_up1:
	close(fd);
wrap_up:
	if (handle != NULL) {
		snd_pcm_drain(handle);
		snd_pcm_close(handle);
	}


	
	return NULL;
}


