/*
 * libmm-sound
 *
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: Seungbae Shin <seungbae.shin@samsung.com>
 * For NX300, please contact Han Oh <han.oh@samsung.com>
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
#include <sys/stat.h>

#include <sys/stat.h>
#include <errno.h>
#include <avsystem.h>

#include <string.h>
#include <sndfile.h>
#include <alsa/asoundlib.h>
#include <alsa/ascenario.h>
#include <log.h>

#include <vconf.h>
#include <mm_types.h>
#include <mm_error.h>
#include <mm_message.h>
#include <mm_debug.h>
#include "include/mm_sound_private.h"
#include "include/mm_sound.h"
#include "include/mm_sound_utils.h"
#include "include/mm_sound_client.h"
#include "include/mm_ipc.h"
#include "include/mm_sound_common.h"


#include <audio-session-manager.h>
#include <mm_session.h>
#include <mm_session_private.h>

/* disable MDM until mdm support thread safety */
/* #define MDM_MICROPHONE */
#define MDM_POLICY_CALLBACK

#ifdef MDM_MICROPHONE
#include <mdm.h>
#endif /* MDM_MICROPHONE */

#define MAX_FILE_LENGTH 256
#define MAX_MEMORY_SIZE 1048576	/* Max memory size 1024*1024 (1MB) */
#define _MIN_SYSTEM_SAMPLERATE	8000
#define _MAX_SYSTEM_SAMPLERATE	48000
#define MIN_TONE_PLAY_TIME 300

#define FRAME_SIZE 1024
#define SYSCALL_SOUND_RESUME 378
#undef _MM_SOUND_DEBUG_

typedef struct {
	char snd_filename[MAX_FILE_LENGTH];
	int snd_volume;
	mm_sound_stop_callback_func callback;
	void *callback_data;
} snd_args;

static int mm_sound_system_volume = 15;
static int mm_sound_stop_sound_flag = 0;
static int mm_sound_sound_play_flag = 0;
static int mm_sound_silent_mode_flag = 0; //sound thread is not created when this is set
static int mm_sound_ready_flag = 1;
static int mm_sound_extmic_plugged_flag = 0;
static int mm_sound_lens_id = 2;   //18-55 mm
static int g_mic_sensitivity = ACODEC_SET_DRC_SENS_HIGH;


static pthread_mutex_t      mtx = PTHREAD_MUTEX_INITIALIZER;
static pthread_attr_t       mtx_attr;
static int set_type_done = 0;

static char *mm_sound_key_sound = NULL;

typedef struct {
	volume_callback_fn	func;
	void*				data;
	volume_type_t		type;
}volume_cb_param;

volume_cb_param g_volume_param[VOLUME_TYPE_MAX];

static pthread_mutex_t _volume_mutex = PTHREAD_MUTEX_INITIALIZER;

#ifdef _MM_SOUND_DEBUG_
//temporary (debugging) code to see where signals occurs  
typedef struct _sig_ucontext {  
	unsigned long uc_flags;
	struct ucontext *uc_link;
	stack_t uc_stack;
	struct sigcontext uc_mcontext;
	sigset_t uc_sigmask;
} sig_ucontext_t;

void crit_err_hdler(int sig_num, siginfo_t *info, void *ucontext)
{
	void *array[50];
	void *caller_address;
	char **messages;
	int size, i;
	sig_ucontext_t *uc;

	uc = (sig_ucontext_t *)ucontext;

	caller_address = (void *)uc->uc_mcontext.arm_pc;

	printf("signal %d (%s), address is %p from %p\n", sig_num, strsignal(sig_num), info->si_addr, (void *)caller_address);


	
	if (info->si_code == SEGV_ACCERR)
		printf("........ Invalid permissions for mapped object ... \n");

	if (info->si_code == SEGV_MAPERR)
		printf("........ Address not mapped to object ...\n");

	size = backtrace(array, 50);

	array[1] = caller_address;
	messages = backtrace_symbols(array, size);

	for (i=1; i < size && messages != NULL; ++i)
	{
		printf("[backtrace]: (%d) %s\n", i, messages[i]);
	}
	if (messages)
		free(messages);

	exit(EXIT_FAILURE);


}
#endif

/* thread for ALSA sound playback */ 
static void *thread_wav_play(void *arg)
{
	int ret;
	snd_args *wav_snd_args = (snd_args *)arg;
	
	
	
	char buffer[FRAME_SIZE*4]; /* 16-bit and two channels */
	int fd;
	SNDFILE *sndfile;
	SF_INFO sfinfo;
	
	unsigned int val;
	int dir;
	snd_pcm_t *handle = NULL;
	snd_pcm_hw_params_t *params;
	snd_pcm_uframes_t frames, delayp;

	mm_sound_sound_play_flag = 1;
    PRINT_LOG("MMFW_SND", LC_NORMAL, "TWP b4 mutex lock play flag [%d] for playing %s\n", mm_sound_sound_play_flag, wav_snd_args->snd_filename);

    if(!set_type_done){
        if( (ret = pthread_mutexattr_init(&mtx_attr)) == 0 ){
            if( (ret = pthread_mutexattr_settype(&mtx_attr, PTHREAD_MUTEX_ERRORCHECK)) == 0){
                if( (ret = pthread_mutex_init(&mtx, &mtx_attr)) < 0){
                    PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to init mutex: %s\n", strerror(ret) );
                    if((ret = pthread_mutexattr_destroy(&mtx_attr)) < 0){
                        PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to release mutex attr: %s\n", strerror(ret) );
                    }
                    goto wrap_up;
                }else{
                    set_type_done = 1;
                }
            }else{
                PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to set attr: %s\n", strerror(ret) );
                if((ret = pthread_mutexattr_destroy(&mtx_attr)) < 0){
                    PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to release mutex attr: %s\n", strerror(ret) );
                }
                goto wrap_up;
            }
        }else{
            PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to init attr: %s\n", strerror(ret) );
            goto wrap_up;
        }
    }



	ret = pthread_mutex_trylock(&mtx);
	if (ret != 0){
		PRINT_LOG("MMFW_SND", LC_NORMAL, "err at pthread_mutex_lock()\n");
        goto wrap_up;
    }
	
	mm_sound_stop_sound_flag = 0;
	if (mm_sound_sound_play_flag == 0){
		mm_sound_sound_play_flag = 1;
        PRINT_LOG("MMFW_SND", LC_NORMAL, "TWP in reset check play flag [%d]\n", mm_sound_sound_play_flag);
    }
	

	PRINT_LOG("MMFW_SND", LC_NORMAL, "playing %s ... \n", wav_snd_args->snd_filename);

	/* Open PCM device for playback. */
	ret = snd_pcm_open(&handle, "wm8994",
		SND_PCM_STREAM_PLAYBACK, 0);

	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "pcm device is in use. \n");
		goto wrap_up;
	}

	if ((fd = open(wav_snd_args->snd_filename, O_RDONLY)) == -1) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "file open failed\n");
		goto wrap_up;
	}

	memset(&sfinfo, 0, sizeof(sfinfo));
	sndfile = sf_open_fd(fd, SFM_READ, &sfinfo, 0);
	if (sndfile == NULL) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "sf_open_fd() failed\n");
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
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to set hw parameters: %s\n", snd_strerror(ret));
		goto wrap_up;
	}
	snd_pcm_hw_params_get_period_size(params, &frames, &dir);

	//mm_sound_volume_set_value(0, mm_sound_system_volume);

	snd_pcm_sw_params_t *sw_params;

	ret = snd_pcm_sw_params_malloc(&sw_params);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL,"failed to allocate memory for sw_params: %s\n", snd_strerror(ret));
	}

	ret = snd_pcm_sw_params_current(handle, sw_params);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL,"failed to initialize sw_params: %s\n", snd_strerror(ret));
	}

	ret = snd_pcm_sw_params_set_avail_min(handle, sw_params, 2048U);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL,"failed to set sw_params (avail_min): %s\n", snd_strerror(ret));
	}

	ret = snd_pcm_sw_params_set_start_threshold (handle, sw_params, 2048U);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL,"failed to set sw_params (start_threshold): %s \n", snd_strerror(ret));
	}

	ret = snd_pcm_sw_params (handle, sw_params);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL,"failed to set sw_params: %s\n", snd_strerror(ret));
	}

	snd_pcm_sw_params_free(sw_params);

	sf_count_t count;

	while (1) {
		count = sf_read_short(sndfile, (short*)buffer, frames*sfinfo.channels);
		if (mm_sound_stop_sound_flag == 1 || mm_sound_silent_mode_flag == 1) {
			sf_close(sndfile);
			close(fd);
			goto wrap_up;
		}
		else {
			ret = snd_pcm_writei(handle, buffer, frames);
		}

		
		if (ret == -EPIPE) {
			/* EPIPE means underrun */
			PRINT_LOG("MMFW_SND", LC_NORMAL, "underrun occurred\n");
			snd_pcm_prepare(handle);
		} else if (ret < 0) {
			PRINT_LOG("MMFW_SND", LC_NORMAL, "error from writei: %s\n", snd_strerror(ret));
		}  else if (ret != (int)frames) {
			PRINT_LOG("MMFW_SND", LC_NORMAL, "short write, write %d frames\n", ret);
		}

		if (count != frames*sfinfo.channels) /* End of Stream */
			break;
	}

	ret = snd_pcm_delay(handle, &delayp);
    PRINT_LOG("MMFW_SND", LC_NORMAL, "error [%d], delayp=%ld\n", ret, delayp);

	while ((delayp > 1500) && (ret == 0)) {
		usleep(15000);
		if (mm_sound_stop_sound_flag == 1 || mm_sound_silent_mode_flag == 1){
			PRINT_LOG("MMFW_SND", LC_NORMAL, "stopped at delayp=%ld\n", delayp);
			sf_close(sndfile);
			close(fd);
			goto wrap_up;
		}
		ret = snd_pcm_delay(handle, &delayp);
        //PRINT_LOG("MMFW_SND", LC_NORMAL, "in while loop error [%d], delayp=%ld\n", ret, delayp);
	} 

	sf_close(sndfile);
wrap_up1:
	close(fd);
wrap_up:
	if (handle != NULL) {
		if (mm_sound_stop_sound_flag == 1 || mm_sound_silent_mode_flag == 1) {
			snd_pcm_pause(handle, 1);
			snd_pcm_drop(handle);
			PRINT_LOG("MMFW_SND", LC_NORMAL, "sound is stopped (paused and dropped) by the user\n");
		}
		else {
			snd_pcm_drain(handle);
		}
		
		snd_pcm_close(handle);
	}
	(*wav_snd_args->callback)(wav_snd_args->callback_data);

	mm_sound_sound_play_flag = 0;
    PRINT_LOG("MMFW_SND", LC_NORMAL, "TWP after callback play flag [%d]\n", mm_sound_sound_play_flag);
	mm_sound_stop_sound_flag = 0;


    PRINT_LOG("MMFW_SND", LC_NORMAL, "before mutex unlock for %s\n", wav_snd_args->snd_filename);
	ret = pthread_mutex_unlock(&mtx);
    PRINT_LOG("MMFW_SND", LC_NORMAL, "%s sound playback complete. after mutex unlock\n", wav_snd_args->snd_filename);
	if (ret != 0)
		PRINT_LOG("MMFW_SND", LC_NORMAL, "err at pthread_mutex_unlock()\n");

	if (arg != NULL) {
		free(arg);
		arg = NULL;
	}


	pthread_exit(NULL);
	return NULL;
}

int _validate_volume(volume_type_t type, int value)
{
	if (value < 0)
		return -1;

	switch (type)
	{
	case VOLUME_TYPE_ALARM:
	case VOLUME_TYPE_CALL:
		if (value >= AVSYS_AUDIO_VOLUME_MAX_BASIC) {
			return -1;
		}
		break;
	case VOLUME_TYPE_SYSTEM:
	case VOLUME_TYPE_MEDIA:
	case VOLUME_TYPE_EXT_JAVA:
	case VOLUME_TYPE_NOTIFICATION:
	case VOLUME_TYPE_RINGTONE:
		if (value >= AVSYS_AUDIO_VOLUME_MAX_MULTIMEDIA) {
			return -1;
		}
		break;
	case VOLUME_TYPE_EXT_ANDROID:
		if (value >= AVSYS_AUDIO_VOLUME_MAX_SINGLE) {
			return -1;
		}
		break;
	default:
		return -1;
		break;
	}
	return 0;
}

void volume_changed_cb(keynode_t* node, void* data)
{
	volume_cb_param* param = (volume_cb_param*) data;

	debug_msg("%s changed callback called\n",vconf_keynode_get_name(node));

	MMSOUND_ENTER_CRITICAL_SECTION( &_volume_mutex )

	if(param && (param->func != NULL)) {
		debug_msg("funcion 0x%x\n", param->func);
		((volume_callback_fn)param->func)(param->data);
	}

	MMSOUND_LEAVE_CRITICAL_SECTION( &_volume_mutex )
}


EXPORT_API
int mm_sound_nx300_set_playback_flag(int flag)
{
    if ((flag == 1) || (flag ==0)){
        mm_sound_sound_play_flag = flag;
		PRINT_LOG("MMFW_SND", LC_NORMAL, "setting play flag[%d]\n",mm_sound_sound_play_flag );
        return 0;
    }else{
        return -1;
    }
}

EXPORT_API
int mm_sound_nx300_get_playback_flag()
{
    return mm_sound_sound_play_flag;
    PRINT_LOG("MMFW_SND", LC_NORMAL, "getflag play flag [%d]\n", mm_sound_sound_play_flag);
}


EXPORT_API
int mm_sound_volume_add_callback(volume_type_t type, volume_callback_fn func, void* user_data)
{
	char *keystr[] = {VCONF_KEY_VOLUME_TYPE_SYSTEM, VCONF_KEY_VOLUME_TYPE_NOTIFICATION, VCONF_KEY_VOLUME_TYPE_ALARM,
			VCONF_KEY_VOLUME_TYPE_RINGTONE, VCONF_KEY_VOLUME_TYPE_MEDIA, VCONF_KEY_VOLUME_TYPE_CALL,
			VCONF_KEY_VOLUME_TYPE_ANDROID,VCONF_KEY_VOLUME_TYPE_JAVA};

	debug_fenter();

	/* Check input param */
	if(type < VOLUME_TYPE_SYSTEM || type >=VOLUME_TYPE_MAX) {
		return MM_ERROR_INVALID_ARGUMENT;
	}
	if(!func) {
		debug_warning("callback function is null\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}

	MMSOUND_ENTER_CRITICAL_SECTION_WITH_RETURN( &_volume_mutex, MM_ERROR_SOUND_INTERNAL )

	g_volume_param[type].func = func;
	g_volume_param[type].data = user_data;
	g_volume_param[type].type = type;

	MMSOUND_LEAVE_CRITICAL_SECTION( &_volume_mutex )

	return vconf_notify_key_changed(keystr[type], volume_changed_cb, (void*)&g_volume_param[type]);
}

EXPORT_API
int mm_sound_volume_remove_callback(volume_type_t type)
{
	char *keystr[] = {VCONF_KEY_VOLUME_TYPE_SYSTEM, VCONF_KEY_VOLUME_TYPE_NOTIFICATION, VCONF_KEY_VOLUME_TYPE_ALARM,
			VCONF_KEY_VOLUME_TYPE_RINGTONE, VCONF_KEY_VOLUME_TYPE_MEDIA, VCONF_KEY_VOLUME_TYPE_CALL,
			VCONF_KEY_VOLUME_TYPE_ANDROID,VCONF_KEY_VOLUME_TYPE_JAVA};
	debug_fenter();

	if(type < VOLUME_TYPE_SYSTEM || type >=VOLUME_TYPE_MAX) {
		return MM_ERROR_INVALID_ARGUMENT;
	}

	MMSOUND_ENTER_CRITICAL_SECTION_WITH_RETURN( &_volume_mutex, MM_ERROR_SOUND_INTERNAL )

	g_volume_param[type].func = NULL;
	g_volume_param[type].data = NULL;
	g_volume_param[type].type = type;

	MMSOUND_LEAVE_CRITICAL_SECTION( &_volume_mutex )

	return vconf_ignore_key_changed(keystr[type], volume_changed_cb);
}

EXPORT_API
int mm_sound_get_volume_step(volume_type_t type, int *step)
{
	printf("\n**********\n\nTHIS FUNCTION HAS DEFPRECATED [%s]\n\n \
			use mm_sound_volume_get_step() instead\n\n**********\n", __func__);
	return mm_sound_volume_get_step(type, step);
}

EXPORT_API
int mm_sound_volume_get_step(volume_type_t type, int *step)
{

	*step = 16;


	return MM_ERROR_NONE;
}

EXPORT_API
int mm_sound_volume_set_value(volume_type_t type, const unsigned int value)
{
	int ret;	
	
	//volume control
	int reg_val;
	snd_mixer_t *mix_handle = NULL;
	snd_mixer_elem_t *mix_elem = NULL;

	ret = snd_mixer_open(&mix_handle, 0);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to open mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_attach(mix_handle, "wm8994");
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to attach mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_selem_register(mix_handle, NULL, NULL);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to register mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_load(mix_handle);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to load mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	snd_mixer_selem_id_t *sid;
	snd_mixer_selem_id_alloca(&sid);
	snd_mixer_selem_id_set_name(sid, "Speaker");

	mix_elem = snd_mixer_find_selem(mix_handle, sid);

	if (mix_elem == NULL)
	{
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to find \"Speaker\" element.\n");
		goto wrap_up;
	}

	switch (value) {
	case 16:
	case 15:
		reg_val = 63;
		break;
	case 10:
		reg_val = 50;
		break;
	case 5:
		reg_val = 40;
		break;
	case 0:
		reg_val = 0;
		break;
	default:
		reg_val = 50;
	}

	

	if (snd_mixer_selem_set_playback_volume(mix_elem, SND_MIXER_SCHN_FRONT_LEFT, (long)reg_val) != 0)
		goto wrap_up;
	if (snd_mixer_selem_set_playback_volume(mix_elem, SND_MIXER_SCHN_FRONT_RIGHT, (long)reg_val) != 0)
		goto wrap_up;

	PRINT_LOG("MMFW_SND", LC_NORMAL, "volume (%d)\n", value);
	mm_sound_system_volume = value;

	ret = snd_mixer_handle_events(mix_handle);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "error at snd_mixer_handle_events()\n");
		goto wrap_up;
	}
	

	if (mix_handle != NULL) {
		snd_mixer_close(mix_handle);
		mix_handle = NULL;
	}

	//PRINT_LOG("MMFW_SND", LC_CYAN, "Volume setting is done: %d\n", ret);

	return MM_ERROR_NONE;

wrap_up:
	if (mix_handle != NULL) {
		snd_mixer_close(mix_handle);
		mix_handle = NULL;
	}
	//PRINT_LOG("MMFW_SND", LC_CYAN, "Volume setting is done: %d\n", ret);

	return -1;
}

EXPORT_API   //The following two APIs should be called in a pair
void mm_sound_nx300_silent_mode_on(void)
{
	mm_sound_silent_mode_flag = 1;
}

EXPORT_API
void mm_sound_nx300_silent_mode_off(void)
{
	mm_sound_silent_mode_flag = 0;
}


EXPORT_API
void mm_sound_nx300_delayed_resume(void)
{
	int ret;
	ret = syscall(SYSCALL_SOUND_RESUME);
	if (ret == 0) {
		PRINT_LOG("MMFW_SND", LC_WHITE, "Successfully resumed wm8994\n");
		mm_sound_ready_flag = 1;
	}
	else {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "Fail to resume wm8994\n");
	}
}

EXPORT_API
void mm_sound_nx300_pre_init(void)
{
	mm_sound_ready_flag = 0;
}

EXPORT_API
int mm_sound_volume_get_value(volume_type_t type, unsigned int *value)
{
	*value = mm_sound_system_volume;
	return MM_ERROR_NONE;
}

EXPORT_API
int mm_sound_volume_primary_type_set(volume_type_t type)
{
	pid_t mypid;
	int ret = MM_ERROR_NONE;

	/* Check input param */
	if(type < VOLUME_TYPE_SYSTEM || type >= VOLUME_TYPE_MAX)
		return MM_ERROR_INVALID_ARGUMENT;

	debug_fenter();

	mypid = getpid();
	if(AVSYS_FAIL(avsys_audio_set_primary_volume((int)mypid, type))) {
		debug_error("Can not set primary volume [%d, %d]\n", mypid, type);
		ret = MM_ERROR_SOUND_INTERNAL;
	}

	debug_fleave();
	return ret;
}

EXPORT_API
int mm_sound_volume_primary_type_clear()
{
	pid_t mypid;
	int ret = MM_ERROR_NONE;

	debug_fenter();

	mypid = getpid();
	if(AVSYS_FAIL(avsys_audio_clear_primary_volume((int)mypid))) {
		debug_error("Can not clear primary volume [%d]\n", mypid);
		ret = MM_ERROR_SOUND_INTERNAL;
	}

	debug_fleave();
	return ret;
}

EXPORT_API
int mm_sound_volume_get_current_playing_type(volume_type_t *type)
{
	int result = AVSYS_STATE_SUCCESS;
	int voltype = AVSYS_AUDIO_VOLUME_TYPE_SYSTEM;

	debug_fenter();

	/* Check input param */
	if(type == NULL) {
		return MM_ERROR_INVALID_ARGUMENT;
	}

	result = avsys_audio_get_current_playing_volume_type(&voltype);
	if(result == AVSYS_STATE_SUCCESS) {
		*type = voltype;
		return MM_ERROR_NONE;
	} else if(result ==AVSYS_STATE_ERR_ALLOCATION ) {
		return MM_ERROR_SOUND_VOLUME_NO_INSTANCE;
	} else if(result == AVSYS_STATE_ERR_INVALID_MODE) {
		return MM_ERROR_SOUND_VOLUME_CAPTURE_ONLY;
	} else {
		return MM_ERROR_SOUND_INTERNAL;
	}
}

///////////////////////////////////
////     MMSOUND PCM APIs
///////////////////////////////////

typedef struct {
	avsys_handle_t		audio_handle;
	int					asm_handle;
	ASM_sound_events_t	asm_event;
	int					asm_valid_flag;

	MMMessageCallback	msg_cb;
	void *msg_cb_param;

#ifdef MDM_MICROPHONE
	int	policy_valid_flag;
	policy_receiver_handle	policy_handle;
#endif

} mm_sound_pcm_t;

int _get_asm_event_type(ASM_sound_events_t *type)
{
	int	sessionType = MM_SESSION_TYPE_SHARE;
	ASM_sound_events_t asm_event;

	if(type == NULL)
		return MM_ERROR_SOUND_INVALID_POINTER;

	/* read session type */
	if(_mm_session_util_read_type(-1, &sessionType) < 0) {
		debug_log("Read Session Type failed. Set default \"Share\" type\n");
		sessionType = MM_SESSION_TYPE_SHARE;
		if(mm_session_init(sessionType) < 0) {
			debug_error("mm_session_init() failed\n");
			return MM_ERROR_SOUND_INTERNAL;
		}
	}

	/* convert MM_SESSION_TYPE to ASM_EVENT_TYPE */
	switch (sessionType)
	{
	case MM_SESSION_TYPE_SHARE:
		asm_event = ASM_EVENT_SHARE_MMSOUND;
		break;
	case MM_SESSION_TYPE_EXCLUSIVE:
		asm_event = ASM_EVENT_EXCLUSIVE_MMSOUND;
		break;
	case MM_SESSION_TYPE_NOTIFY:
		asm_event = ASM_EVENT_NOTIFY;
		break;
	case MM_SESSION_TYPE_ALARM:
		asm_event = ASM_EVENT_ALARM;
		break;
	case MM_SESSION_TYPE_CALL:
		asm_event = ASM_EVENT_CALL;
		break;
	case MM_SESSION_TYPE_VIDEOCALL:
		asm_event = ASM_EVENT_VIDEOCALL;
		break;
	default:
		debug_error("Unexpected %d\n", sessionType);
		return MM_ERROR_SOUND_INTERNAL;
	}

	*type = asm_event;
	return MM_ERROR_NONE;
}

void __sound_pcm_send_message (mm_sound_pcm_t *pcmHandle, int message, int code)
{
	int ret = 0;
	if (pcmHandle->msg_cb) {
		MMMessageParamType msg;
		msg.union_type = MM_MSG_UNION_CODE;
		msg.code = code;

		debug_log ("calling msg callback(%p) with message(%d), code(%d), msg callback param(%p)\n",
				pcmHandle->msg_cb, message, msg.code, pcmHandle->msg_cb_param);
		ret = pcmHandle->msg_cb(message, &msg, pcmHandle->msg_cb_param);
		debug_log ("msg callback returned (%d)\n", ret);
	} else {
		debug_log ("No pcm msg callback\n");
	}
}

ASM_cb_result_t sound_pcm_asm_callback(int handle, ASM_event_sources_t event_src, ASM_sound_commands_t command, unsigned int sound_status, void *cb_data)
{
	mm_sound_pcm_t *pcmHandle = NULL;
	ASM_cb_result_t	cb_res = ASM_CB_RES_IGNORE;

	/* Check input param */
	pcmHandle = (mm_sound_pcm_t *)cb_data;
	if(pcmHandle == NULL) {
		debug_error("sound_pcm_asm_callback cb_data is null\n");
		return cb_res;
	}

	debug_log ("command = %d, handle = %p, asm_valid_flag = %d\n",command, pcmHandle, pcmHandle->asm_valid_flag);
	switch(command)
	{
	case ASM_COMMAND_STOP:
	case ASM_COMMAND_PAUSE:
		pcmHandle->asm_valid_flag = 0;
		cb_res = ASM_CB_RES_PAUSE;
		break;
	case ASM_COMMAND_PLAY:
	case ASM_COMMAND_RESUME:
		pcmHandle->asm_valid_flag = 1;
		cb_res = ASM_CB_RES_PLAYING;
		break;
	}

	/* execute user callback if callback available */
	__sound_pcm_send_message (pcmHandle, MM_MESSAGE_SOUND_PCM_INTERRUPTED, event_src);

	return cb_res;
}

#ifdef MDM_MICROPHONE
#ifdef MDM_POLICY_CALLBACK
void _mdm_receiver_callback (int status, void *p_user_data)
{
	int ret = 0;
	mm_sound_pcm_t *pcmHandle = (mm_sound_pcm_t*)p_user_data;
	if (pcmHandle == NULL) {
		debug_error ("pcm handle is not valid!!!\n");
		return;
	}

	debug_log ("pcm handle = (%p), status = (%d)\n", pcmHandle, status);
	pcmHandle->policy_valid_flag = (status == MDM_RESTRICTED)? MM_MSG_CODE_PCM_CAPTURE_RESTRICTED : MM_MSG_CODE_PCM_CAPTURE_ALLOWED;

	/* execute user callback if callback available */
	__sound_pcm_send_message (pcmHandle, MM_MESSAGE_SOUND_PCM_CAPTURE_RESTRICTED, pcmHandle->policy_valid_flag);
}
#endif /* MDM_POLICY_CALLBACK */
#endif /* MDM_MICROPHONE */

EXPORT_API
int mm_sound_pcm_capture_open(MMSoundPcmHandle_t *handle, const unsigned int rate, MMSoundPcmChannel_t channel, MMSoundPcmFormat_t format)
{
	avsys_audio_param_t param;
	mm_sound_pcm_t *pcmHandle = NULL;
	int size = 0;
	int result = AVSYS_STATE_SUCCESS;
	int errorcode = 0;

#ifdef MDM_MICROPHONE
	mdm_status_t status = MDM_ALLOWED;
	mdm_result_t ret = MDM_RESULT_SUCCESS;
	policy_receiver_handle policy_handle = -1;
#endif /* MDM_MICROPHONE */

	debug_fenter();
	memset(&param, 0, sizeof(avsys_audio_param_t));

#ifdef MDM_MICROPHONE
	/* Check MDM */
	/* Get mdm service */
	ret = mdm_get_service();
	if (ret != MDM_RESULT_SUCCESS) {
		debug_error ("mdm_get_service() failed with [%d]\n", ret);
		return MM_ERROR_POLICY_RESTRICTED;

	} else {
		debug_log ("mdm_get_service() success\n");
	}

	/* check current mic mdm */
	status = mdm_get_allow_microphone();
	if (status == MDM_RESTRICTED) {
		debug_log ("blocked by mdm\n");

		/* Release mdm service */
		ret = mdm_release_service();
		if (ret != MDM_RESULT_SUCCESS) {
			debug_error ("mdm_release_service() failed with [%d]\n", ret);
		} else {
			debug_log ("mdm_release_service() success\n");
		}
		return MM_ERROR_POLICY_RESTRICTED;

	} else {
		debug_log ("mic mdm allowed\n");
	}
#endif /* MDM_MICROPHONE */

	if (rate < _MIN_SYSTEM_SAMPLERATE || rate > _MAX_SYSTEM_SAMPLERATE) {
		debug_error("unsupported sample rate %u", rate);
		return MM_ERROR_SOUND_DEVICE_INVALID_SAMPLERATE;
	} else {
		param.samplerate = rate;
	}

	switch(channel)
	{
	case MMSOUND_PCM_MONO:
		param.channels = 1;
		break;
	case MMSOUND_PCM_STEREO:
		param.channels = 2;
		break;

	default:
		debug_error("Unsupported channel type\n");
		return MM_ERROR_SOUND_DEVICE_INVALID_CHANNEL;
	}

	switch(format)
	{
	case MMSOUND_PCM_U8:
		param.format = AVSYS_AUDIO_FORMAT_8BIT;
		break;
	case MMSOUND_PCM_S16_LE:
		param.format = AVSYS_AUDIO_FORMAT_16BIT;
		break;
	default:
		debug_error("Unsupported format type\n");
		return MM_ERROR_SOUND_DEVICE_INVALID_FORMAT;
	}

	pcmHandle = calloc(sizeof(mm_sound_pcm_t), 1);
	if(pcmHandle == NULL)
		return MM_ERROR_OUT_OF_MEMORY;

	/* Register ASM */
	/* get session type */
	if(MM_ERROR_NONE != _get_asm_event_type(&pcmHandle->asm_event)) {
		free(pcmHandle);
		return MM_ERROR_POLICY_INTERNAL;
	}
	/* register asm as playing */
	if(pcmHandle->asm_event != ASM_EVENT_CALL && pcmHandle->asm_event != ASM_EVENT_VIDEOCALL) {
		if(!ASM_register_sound(-1, &pcmHandle->asm_handle, pcmHandle->asm_event,
				ASM_STATE_PLAYING, sound_pcm_asm_callback, (void*)pcmHandle, ASM_RESOURCE_NONE, &errorcode))
		{
			debug_error("ASM_register_sound() failed 0x%x\n", errorcode);
			free(pcmHandle);
			return MM_ERROR_POLICY_BLOCKED;
		}
	}
	pcmHandle->asm_valid_flag = 1;

#ifdef MDM_MICROPHONE
#ifdef MDM_POLICY_CALLBACK
	/* register noti */
	pcmHandle->policy_handle = mdm_register_policy_receiver(MDM_POLICY_ON_MIC, pcmHandle, _mdm_receiver_callback);
	if (pcmHandle->policy_handle == -1) {
		debug_error ("policy register failed with [%d]\n", ret);
	}
#endif
	pcmHandle->policy_valid_flag = 1;
#endif

	/* Open */
	param.mode = AVSYS_AUDIO_MODE_INPUT;
	param.vol_type = AVSYS_AUDIO_VOLUME_TYPE_SYSTEM; //dose not effect at capture mode
	param.priority = AVSYS_AUDIO_PRIORITY_0;		//This does not affect anymore.
	result = avsys_audio_open(&param, &pcmHandle->audio_handle, &size);
	if(AVSYS_FAIL(result)) {
		debug_error("Device Open Error 0x%x\n", result);
		free(pcmHandle);
		return MM_ERROR_SOUND_DEVICE_NOT_OPENED;
	}

	/* Set handle to return */
	*handle = (MMSoundPcmHandle_t)pcmHandle;

	debug_fleave();
	return size;
}

EXPORT_API
int mm_sound_pcm_capture_read(MMSoundPcmHandle_t handle, void *buffer, const unsigned int length )
{
	mm_sound_pcm_t *pcmHandle = NULL;

	/* Check input param */
	pcmHandle = (mm_sound_pcm_t*)handle;
	if(pcmHandle == NULL)
		return MM_ERROR_INVALID_ARGUMENT;
	if(buffer == NULL) {
		debug_error("Invalid buffer pointer\n");
		return MM_ERROR_SOUND_INVALID_POINTER;
	}
	if(length == 0 )
		return 0;

	/* Check ASM */
	if(!pcmHandle->asm_valid_flag) {
		return MM_ERROR_POLICY_INTERRUPTED;
	}

#ifdef MDM_MICROPHONE
	/* Check MDM */
	if(!pcmHandle->policy_valid_flag) {
		return MM_ERROR_POLICY_RESTRICTED;
	}
#endif

	/* Read */
	return avsys_audio_read(pcmHandle->audio_handle, buffer, length);
}

EXPORT_API
int mm_sound_pcm_capture_close(MMSoundPcmHandle_t handle)
{
	int result = MM_ERROR_NONE;
	mm_sound_pcm_t *pcmHandle = NULL;
	int errorcode = 0;

#ifdef MDM_MICROPHONE
	mdm_result_t ret = MDM_RESULT_SUCCESS;
#endif /* MDM_MICROPHONE */

	debug_fenter();

	/* Check input param */
	pcmHandle = (mm_sound_pcm_t*)handle;
	if(pcmHandle == NULL)
		return MM_ERROR_INVALID_ARGUMENT;

	/* Close */
	result = avsys_audio_close(pcmHandle->audio_handle);
	if(AVSYS_FAIL(result)) {
		debug_error("handle close failed 0x%X", result);
		result = MM_ERROR_SOUND_INTERNAL;
	}

	/* Unregister ASM */
	if(pcmHandle->asm_event != ASM_EVENT_CALL && pcmHandle->asm_event != ASM_EVENT_VIDEOCALL) {
		if(!ASM_unregister_sound(pcmHandle->asm_handle, pcmHandle->asm_event, &errorcode)) {
    		debug_error("ASM_unregister failed in %s with 0x%x\n", __func__, errorcode);
    	}
    	pcmHandle->asm_valid_flag = 0;
    }

#ifdef MDM_MICROPHONE
#ifdef MDM_POLICY_CALLBACK
	/* MDM */
	/* deregister noti */
	if (pcmHandle->policy_handle != -1) {
		ret = mdm_deregister_policy_receiver(pcmHandle->policy_handle);
		if (ret != MDM_RESULT_SUCCESS) {
			debug_error ("policy deregister failed with [%d]\n", ret);
		}
	}
#endif /* MDM_POLICY_CALLBACK */
	/* Release mdm service */
	ret = mdm_release_service();
	if (ret != MDM_RESULT_SUCCESS) {
		debug_error ("mdm_release_service() failed with [%d]\n", ret);
	} else {
		debug_log ("mdm_release_service() success\n");
	}

#endif /* MDM_MICROPHONE */

	/* Free handle */
	free(pcmHandle);    pcmHandle= NULL;

	debug_fleave();
	return result;
}

EXPORT_API
int mm_sound_pcm_set_message_callback (MMSoundPcmHandle_t handle, MMMessageCallback callback, void *user_param)
{
	mm_sound_pcm_t *pcmHandle =  (mm_sound_pcm_t*)handle;

	if(pcmHandle == NULL || callback == NULL)
		return MM_ERROR_INVALID_ARGUMENT;

	pcmHandle->msg_cb = callback;
	pcmHandle->msg_cb_param = user_param;

	debug_log ("set pcm message callback (%p,%p)\n", callback, user_param);

	return MM_ERROR_NONE;
}


EXPORT_API
int mm_sound_pcm_play_open_ex (MMSoundPcmHandle_t *handle, const unsigned int rate, MMSoundPcmChannel_t channel, MMSoundPcmFormat_t format, const volume_type_t vol_type, ASM_sound_events_t asm_event)
{
	avsys_audio_param_t param;
	mm_sound_pcm_t *pcmHandle = NULL;
	int size = 0;
	int result = AVSYS_STATE_SUCCESS;
	int lvol_type = vol_type;
	int errorcode = 0;

	debug_fenter();
	memset(&param, 0, sizeof(avsys_audio_param_t));

	/* Check input param */
	if(vol_type < 0) {
		debug_error("Volume type should not be negative value\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}
	if(vol_type >= VOLUME_TYPE_MAX) {
		debug_error("Volume type should be under VOLUME_TYPE_MAX\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}
	if(rate < _MIN_SYSTEM_SAMPLERATE || rate > _MAX_SYSTEM_SAMPLERATE) {
		debug_error("unsupported sample rate %u", rate);
		return MM_ERROR_SOUND_DEVICE_INVALID_SAMPLERATE;
	} else {
		param.samplerate = rate;
	}

	switch(channel)
	{
	case MMSOUND_PCM_MONO:
		param.channels = 1;
		break;
	case MMSOUND_PCM_STEREO:
		param.channels = 2;
		break;
	default:
		debug_error("Unsupported channel type\n");
		return MM_ERROR_SOUND_DEVICE_INVALID_CHANNEL;
	}

	switch(format)
	{
	case MMSOUND_PCM_U8:
		param.format = AVSYS_AUDIO_FORMAT_8BIT;
		break;
	case MMSOUND_PCM_S16_LE:
		param.format = AVSYS_AUDIO_FORMAT_16BIT;
		break;
	default:
		debug_error("Unsupported format type\n");
		return MM_ERROR_SOUND_DEVICE_INVALID_FORMAT;
	}

	pcmHandle = calloc(sizeof(mm_sound_pcm_t),1);
	if(pcmHandle == NULL)
		return MM_ERROR_OUT_OF_MEMORY;

	/* Register ASM */
	debug_log ("session start : input asm_event = %d-------------\n", asm_event);
	//get session type
	if (asm_event == ASM_EVENT_NONE) {
		if(MM_ERROR_NONE != _get_asm_event_type(&pcmHandle->asm_event)) {
			free(pcmHandle);
			return MM_ERROR_POLICY_INTERNAL;
		}
		//register asm as playing
		if(pcmHandle->asm_event != ASM_EVENT_CALL && pcmHandle->asm_event != ASM_EVENT_VIDEOCALL) {
			if(!ASM_register_sound(-1, &pcmHandle->asm_handle, pcmHandle->asm_event,
					ASM_STATE_PLAYING, sound_pcm_asm_callback, (void*)pcmHandle, ASM_RESOURCE_NONE, &errorcode)) {
				debug_error("ASM_register_sound() failed 0x%x\n", errorcode);
				free(pcmHandle);
				return MM_ERROR_POLICY_BLOCKED;
			}
		}
	} else {
		if(!ASM_register_sound(-1, &pcmHandle->asm_handle, asm_event,
				ASM_STATE_PLAYING, NULL, (void*)pcmHandle, ASM_RESOURCE_NONE, &errorcode)) {
			debug_error("ASM_register_sound() failed 0x%x\n", errorcode);
			free(pcmHandle);
			return MM_ERROR_POLICY_BLOCKED;
		}
	}
	pcmHandle->asm_valid_flag = 1;

	param.mode = AVSYS_AUDIO_MODE_OUTPUT;
	param.vol_type = lvol_type;
	param.priority = AVSYS_AUDIO_PRIORITY_0;

//	avsys_audio_ampon();

	/* Open */
	debug_log ("avsys open -------------\n");
	result = avsys_audio_open(&param, &pcmHandle->audio_handle, &size);
	if(AVSYS_FAIL(result)) {
		debug_error("Device Open Error 0x%x\n", result);
		free(pcmHandle);
		return MM_ERROR_SOUND_DEVICE_NOT_OPENED;
	}

	/* Set handle to return */
	*handle = (MMSoundPcmHandle_t)pcmHandle;

	debug_fleave();
	return size;
}

EXPORT_API
int mm_sound_pcm_play_open(MMSoundPcmHandle_t *handle, const unsigned int rate, MMSoundPcmChannel_t channel, MMSoundPcmFormat_t format, const volume_type_t vol_type)
{
	return mm_sound_pcm_play_open_ex (handle, rate, channel, format, vol_type, ASM_EVENT_NONE);
}

EXPORT_API
int mm_sound_pcm_play_write(MMSoundPcmHandle_t handle, void* ptr, unsigned int length_byte)
{
	mm_sound_pcm_t *pcmHandle = NULL;

	/* Check input param */
	pcmHandle = (mm_sound_pcm_t*)handle;
	if(pcmHandle == NULL)
		return MM_ERROR_INVALID_ARGUMENT;
	if(ptr == NULL) {
		debug_error("Invalid buffer pointer\n");
		return MM_ERROR_SOUND_INVALID_POINTER;
	}
	if(length_byte == 0 )
		return 0;

	/* Check ASM */
	if(!pcmHandle->asm_valid_flag)
		return MM_ERROR_POLICY_INTERRUPTED;

	/* Write */
	return avsys_audio_write(pcmHandle->audio_handle, ptr, length_byte);
}

EXPORT_API
int mm_sound_pcm_play_close(MMSoundPcmHandle_t handle)
{
	int result = AVSYS_STATE_SUCCESS;
	mm_sound_pcm_t *pcmHandle = NULL;
	int errorcode = 0;

	/* Check input param */
	pcmHandle = (mm_sound_pcm_t*)handle;
	if(pcmHandle == NULL)
		return MM_ERROR_INVALID_ARGUMENT;

	/* Drain */
	if(AVSYS_FAIL(avsys_audio_drain(pcmHandle->audio_handle))) {
		debug_error("drain failed\n");
	}

	/* Close */
	result = avsys_audio_close(pcmHandle->audio_handle);
	if(AVSYS_FAIL(result)) {
		debug_error("handle close failed 0x%X", result);
		result = MM_ERROR_SOUND_INTERNAL;
	}

	/* Unregister ASM */
	if(pcmHandle->asm_event != ASM_EVENT_CALL && pcmHandle->asm_event != ASM_EVENT_VIDEOCALL) {
		if(!ASM_unregister_sound(pcmHandle->asm_handle, pcmHandle->asm_event, &errorcode)) {
    		debug_error("ASM_unregister failed in %s with 0x%x\n",__func__, errorcode);
    	}
    	pcmHandle->asm_valid_flag = 0;
    }

	/* Free handle */
    free(pcmHandle);    pcmHandle= NULL;

	return result;
}

///////////////////////////////////
////     MMSOUND PLAY APIs
///////////////////////////////////
EXPORT_API
int mm_sound_play_loud_solo_sound(const char *filename, const volume_type_t volume_type, mm_sound_stop_callback_func callback, void *data, int *handle)
{
	MMSoundParamType param = { 0, };
	int err;
	int lhandle = -1;
	int lvol_type = volume_type;

	debug_fenter();

	/* Check input param */
	if(filename == NULL) {
		debug_error("filename is NULL\n");
		return MM_ERROR_SOUND_FILE_NOT_FOUND;
	}
	if(volume_type < 0 || volume_type >= VOLUME_TYPE_MAX) {
		debug_error("Volume type should not be negative value\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}

	/* Play sound */
	param.filename = filename;
	param.volume = 0; //volume value dose not effect anymore
	param.callback = callback;
	param.data = data;
	param.loop = 1;
	param.volume_table = lvol_type;
	param.priority = AVSYS_AUDIO_PRIORITY_SOLO;
	param.handle_route = MM_SOUND_HANDLE_ROUTE_SPEAKER;

	err = MMSoundClientPlaySound(&param, 0, 0, &lhandle);
	if (err < 0) {
		debug_error("Failed to play sound\n");
		return err;
	}

	/* Set handle to return */
	if (handle) {
		*handle = lhandle;
	} else {
		debug_critical("The sound handle cannot be get [%d]\n", lhandle);
	}

	debug_fleave();
	return MM_ERROR_NONE;
}

EXPORT_API
int mm_sound_play_solo_sound(const char *filename, const volume_type_t volume_type, mm_sound_stop_callback_func callback, void *data, int *handle)
{
	MMSoundParamType param = { 0, };
	int err;
	int lhandle = -1;
	int lvol_type = volume_type;

	debug_fenter();

	/* Check input param */
	if(filename == NULL) {
		debug_error("filename is NULL\n");
		return MM_ERROR_SOUND_FILE_NOT_FOUND;
	}
	if(volume_type < 0 || volume_type >= VOLUME_TYPE_MAX) {
		debug_error("Volume type should not be negative value\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}

	/* Play sound */
	param.filename = filename;
	param.volume = 0; /* volume value dose not effect anymore */
	param.callback = callback;
	param.data = data;
	param.loop = 1;
	param.volume_table = lvol_type;
	param.priority = AVSYS_AUDIO_PRIORITY_SOLO;
	param.handle_route = MM_SOUND_HANDLE_ROUTE_USING_CURRENT;

	err = MMSoundClientPlaySound(&param, 0, 0, &lhandle);
	if (err < 0) {
		debug_error("Failed to play sound\n");
		return err;
	}

	/* Set handle to return */
	if (handle) {
		*handle = lhandle;
	} else {
		debug_critical("The sound handle cannot be get [%d]\n", lhandle);
	}

	debug_fleave();
	return MM_ERROR_NONE;
}


EXPORT_API
int mm_sound_play_sound(const char *filename, const volume_type_t volume_type, mm_sound_stop_callback_func callback, void *data, int *handle)
{

	

	int ret;
	int policy;
	pthread_t wav_sound;
	struct sched_param param;

	pthread_attr_t attr;
	pthread_attr_init(&attr);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
	//pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
	//pthread_attr_setschedpolicy(&attr, SCHED_RR);
	//param.sched_priority = 1;
	//pthread_attr_setschedparam(&attr, &param);

	snd_args *wav_snd_args = (snd_args*)malloc(sizeof(snd_args));
	strcpy(wav_snd_args->snd_filename, filename);
	wav_snd_args->snd_volume = (int)volume_type;
	wav_snd_args->callback = callback;
	wav_snd_args->callback_data = data;


    PRINT_LOG("MMFW_SND", LC_NORMAL, "mm_sound_play_sound creating TWP");
	ret = pthread_create(&wav_sound, &attr, thread_wav_play, wav_snd_args);

	if (ret != 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "warning: fail to create thread \n");
	}

	pthread_attr_destroy(&attr);

	return 0;
}


EXPORT_API
int mm_sound_wifi_play_sound(const char *filename, const volume_type_t volume_type, mm_sound_stop_callback_func callback, void *data, int *handle)
{
	int ret;
	pthread_t wav_sound;
	
	pthread_attr_t attr;
	pthread_attr_init(&attr);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

#ifdef _MM_SOUND_DEBUG_
	//debugging code
	struct sigaction sigact;
	sigact.sa_sigaction = crit_err_hdler;
	sigact.sa_flags = SA_RESTART | SA_SIGINFO;

	if (sigaction(SIGSEGV, &sigact, (struct sigaction *)NULL) != 0)
	{
		printf("error setting signal handler for %d (%s)\n", SIGSEGV, strsignal(SIGSEGV));
		exit(EXIT_FAILURE);
	}

	if (sigaction(SIGFPE, &sigact, (struct sigaction *)NULL) != 0)
	{
		printf("error setting signal handler for %d (%s)\n", SIGFPE, strsignal(SIGFPE));
		exit(EXIT_FAILURE);
	}
#endif
	
	snd_args *wav_snd_args = (snd_args*)malloc(sizeof(snd_args));
	strcpy(wav_snd_args->snd_filename, filename);
	wav_snd_args->snd_volume = (int)volume_type;
	wav_snd_args->callback = callback;
	wav_snd_args->callback_data = data;

    PRINT_LOG("MMFW_SND", LC_NORMAL, "mm_sound_wifi_play_sound creating TWP");
	ret = pthread_create(&wav_sound, &attr, thread_wav_play, wav_snd_args);

	if (ret != 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "warning: fail to create thread \n");
	}

	pthread_attr_destroy(&attr);

	return 0;
}

int _mm_sound_nx300_check_extmic_availability(void)
{
	int availability = 0;
	long loops, i;
	int rc, ret;
	int size;
	snd_pcm_t *handle_c, *handle_p1, *handle_p2;
	snd_pcm_hw_params_t *params;
	unsigned int val;
	int dir;
	snd_pcm_uframes_t frames;
	short *buffer;

extmic_start:


	handle_c = NULL;
	handle_p1 = NULL;
	handle_p2 = NULL;
	
    if(!set_type_done){
        if( (ret = pthread_mutexattr_init(&mtx_attr)) == 0 ){
            if( (ret = pthread_mutexattr_settype(&mtx_attr, PTHREAD_MUTEX_ERRORCHECK)) == 0){
                if( (ret = pthread_mutex_init(&mtx, &mtx_attr)) < 0){
                    PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to init mutex: %s\n", strerror(ret) );
                    if((ret = pthread_mutexattr_destroy(&mtx_attr)) < 0){
                        PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to release mutex attr: %s\n", strerror(ret) );
                    }
                    goto wrap_up;
                }else{
                    set_type_done = 1;
                }
            }else{
                PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to set attr: %s\n", strerror(ret) );
                if((ret = pthread_mutexattr_destroy(&mtx_attr)) < 0){
                    PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to release mutex attr: %s\n", strerror(ret) );
                }
                goto wrap_up;
            }
        }else{
            PRINT_LOG("MMFW_SND", LC_NORMAL, "Failed to init attr: %s\n", strerror(ret) );
            goto wrap_up;
        }
    }
    PRINT_LOG("MMFW_SND", LC_NORMAL, "extmic_availability b4 mutex lock \n");
	ret = pthread_mutex_trylock(&mtx);
	if (ret != 0){
		PRINT_LOG("MMFW_SND", LC_NORMAL, "[extmic] err at pthread_mutex_lock()\n");
        goto wrap_up;
    }

    PRINT_LOG("MMFW_SND", LC_NORMAL, "extmic_availability after mutex lock \n");
	//printf(" +++++++++++++++ ext_mic start -------------------(%d)\n", mm_sound_sound_play_flag);

	/* CAPTURE (AIF1) */
	rc = snd_pcm_open(&handle_c, "hw:0,0", SND_PCM_STREAM_CAPTURE, 0);
	if (rc < 0) {
		availability = -1;
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to open pcm device: %s\n", snd_strerror(rc));
		goto wrap_up;
	}
	
	snd_pcm_hw_params_alloca(&params);
    snd_pcm_hw_params_any(handle_c, params);
	snd_pcm_hw_params_set_access(handle_c, params, SND_PCM_ACCESS_RW_INTERLEAVED);
	snd_pcm_hw_params_set_format(handle_c, params, SND_PCM_FORMAT_S16_LE);
	snd_pcm_hw_params_set_channels(handle_c, params, 2);
	val = 32000;
	snd_pcm_hw_params_set_rate_near(handle_c, params, &val, &dir);
	frames = 1024;
	snd_pcm_hw_params_set_period_size_near(handle_c, params, &frames, &dir);
	rc = snd_pcm_hw_params(handle_c, params);
	if (rc < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to set hw parameters (capture): %s\n", snd_strerror(rc));
		goto wrap_up;
	}

	/* DUMMY PLAYBACK 1 (AIF2) */
	rc = snd_pcm_open(&handle_p1, "hw:0,1",
		SND_PCM_STREAM_PLAYBACK, 0);
	if (rc < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to open pcm device (playback): %s\n", snd_strerror(rc));
		goto wrap_up;
	}
	snd_pcm_hw_params_any(handle_p1, params);
	snd_pcm_hw_params_set_access(handle_p1, params,	SND_PCM_ACCESS_RW_INTERLEAVED);
	snd_pcm_hw_params_set_format(handle_p1, params,	SND_PCM_FORMAT_S16_LE);
	snd_pcm_hw_params_set_channels(handle_p1, params, 2);
	val = 32000;
	snd_pcm_hw_params_set_rate_near(handle_p1, params,	&val, &dir);
	frames = 1024;
	snd_pcm_hw_params_set_period_size_near(handle_p1, params, &frames, &dir);
	rc = snd_pcm_hw_params(handle_p1, params);
	if (rc < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to set hw parameters: %s\n",	snd_strerror(rc));
		goto wrap_up;
	}

	/* DUMMY PLAYBACK 2 (AIF3) */
	rc = snd_pcm_open(&handle_p2, "hw:0,2",	SND_PCM_STREAM_PLAYBACK, 0);
	if (rc < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to open pcm device (playback): %s\n", snd_strerror(rc));
		goto wrap_up;
	}
	snd_pcm_hw_params_any(handle_p2, params);
	snd_pcm_hw_params_set_access(handle_p2, params,	SND_PCM_ACCESS_RW_INTERLEAVED);
	snd_pcm_hw_params_set_format(handle_p2, params,	SND_PCM_FORMAT_S16_LE);
	snd_pcm_hw_params_set_channels(handle_p2, params, 2);
	val = 32000;
	snd_pcm_hw_params_set_rate_near(handle_p2, params, &val, &dir);
	frames = 1024;
	snd_pcm_hw_params_set_period_size_near(handle_p2, params, &frames, &dir);
	rc = snd_pcm_hw_params(handle_p2, params);
	if (rc < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to set hw parameters: %s\n",	snd_strerror(rc));
		goto wrap_up;
	}

	/* Recording for 0.5 seconds */
	snd_pcm_hw_params_get_period_size(params, &frames, &dir);
	size = frames * 4; 
	buffer = (short *) malloc(size);
	snd_pcm_hw_params_get_period_time(params, &val, &dir);
	loops = 500000 / val;


	//printf("....recording....\n");
	while (loops > 0) {
		loops--;
		if (mm_sound_sound_play_flag == 1){
            PRINT_LOG("MMFW_SND", LC_NORMAL, "check mic play flag [%d]\n", mm_sound_sound_play_flag);
			goto wrap_up;
        }
		rc = snd_pcm_readi(handle_c, buffer, frames);
		if (rc == -EPIPE) {
			PRINT_LOG("MMFW_SND", LC_NORMAL, "overrun occurred\n");
			snd_pcm_prepare(handle_c);
		} else if (rc < 0) {
			PRINT_LOG("MMFW_SND", LC_NORMAL, "error from read: %s\n",	snd_strerror(rc));
		} else if (rc != (int)frames) {
			PRINT_LOG("MMFW_SND", LC_NORMAL,  "short read, read %d frames\n", rc);
		}
		/* Check if there exist data */
		for (i=0; i < rc*2; i+=2) {
			if (abs(buffer[i]) > 1 || abs(buffer[i+1]) > 1 ) 
					availability=1;
		}
	}

wrap_up:
	if (handle_c != NULL) {
		snd_pcm_drain(handle_c);
		snd_pcm_close(handle_c);
		handle_c = NULL;
	}
	if (handle_p1 != NULL) {
		snd_pcm_drain(handle_p1);
		snd_pcm_close(handle_p1);
		handle_p1 = NULL;
	}
	if (handle_p2 != NULL) {
		snd_pcm_drain(handle_p2);
		snd_pcm_close(handle_p2);
		handle_p2 = NULL;
	}
	
    PRINT_LOG("MMFW_SND", LC_NORMAL, "extmic_availability b4 mutex unlock \n");
	ret = pthread_mutex_unlock(&mtx);
    PRINT_LOG("MMFW_SND", LC_NORMAL, "extmic_availability after mutex unlock \n");
	if (ret != 0)
		PRINT_LOG("MMFW_SND", LC_NORMAL, "[extmic] err at pthread_mutex_unlock()\n");

	if (buffer != NULL) {
		free(buffer);
		buffer = NULL;
	}

	if (mm_sound_sound_play_flag == 1) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "extmic availability test will be resumed after wave playback.\n");
		usleep(10000); //sleep 10 msec
		goto extmic_start;
	}

	//printf(" +++++++++++++++ ext_mic end -------------------\n");

	return availability;
}

EXPORT_API
int mm_sound_nx300_ascn_single_set(char * str)
{
	struct snd_scenario *scn = NULL;
	int card = 0;
	char *name = NULL;
	char cmd_str[255] = { 0, };
	int err = 0;

	if (str == NULL) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "input str is null\n");
		return 1;
	}

	/* Try to get card name from CARD_NUMBER. */
	snd_card_get_name(card, &name);

	if (name == NULL) {
		scn = snd_scenario_open("default");
		if (scn == NULL)
		{
			PRINT_LOG("MMFW_SND", LC_NORMAL, "snd_scenario_open() failed to open with default\n");
			return 1;
		}
	} else {
		scn = snd_scenario_open(name);
		free(name);
		if (scn == NULL)
		{
			scn = snd_scenario_open("default");
			if (scn == NULL)
			{
				PRINT_LOG("MMFW_SND", LC_NORMAL, "snd_scenario_open() failed to open with default\n");
				return 1;
			}
		}
	}

	/* Set scenario */
	strncpy(cmd_str, str, sizeof(cmd_str) - 1);
	err = snd_scenario_set_scn(scn, cmd_str);

	if (err < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL,  "snd_scenario_set(%s) failed\n", str);
	}

	/* Close scenario manager core */
	snd_scenario_close(scn);

	return 0;
}

EXPORT_API
int mm_sound_nx300_check_extmic_availability(void)
{
	int ret = 0;

	if ( (mm_sound_ready_flag == 0) || (mm_sound_sound_play_flag == 1))
		return -1;             //sound card is not ready yet
	if (mm_sound_nx300_ascn_single_set("extmic_to_ap") != 0)
		return -1;


	ret = _mm_sound_nx300_check_extmic_availability();

	if (ret == 1) {
		PRINT_LOG("MMFW_SND", LC_WHITE, "External mic is available (external mic mode)\n");
		mm_sound_nx300_ascn_single_set("extmic_to_ap_gain");
		mm_sound_extmic_plugged_flag = 1;
	}
	else if (ret == 0) {
		PRINT_LOG("MMFW_SND", LC_WHITE, "External mic is not available (internal mic mode)\n");
		mm_sound_nx300_ascn_single_set("mainmic_to_ap");
		mm_sound_nx300_ascn_single_set("mainmic_to_ap_gain");
		mm_sound_extmic_plugged_flag = 0;
	}
	else {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "External mic detection error!\n");
		mm_sound_nx300_ascn_single_set("mainmic_to_ap");
		mm_sound_extmic_plugged_flag = 0;
		return -1;
	}

	
	return ret;

}

EXPORT_API
void mm_sound_nx300_reset_extmic_flag(void)
{
	mm_sound_nx300_ascn_single_set("mainmic_to_ap");
	mm_sound_nx300_ascn_single_set("mainmic_to_ap_gain");

	mm_sound_extmic_plugged_flag = 0;
    PRINT_LOG("MMFW_SND", LC_NORMAL, "Resetting scenario mainmic_sensitivity");
    mm_sound_set_codec_config(g_mic_sensitivity, -1);

	PRINT_LOG("MMFW_SND", LC_WHITE, "Internal mic mode\n");
}

EXPORT_API
int mm_sound_nx300_get_extmic_flag(void)
{
	return mm_sound_extmic_plugged_flag;
}




EXPORT_API
int mm_sound_nx300_play_sound_sync(const char *filename, const volume_type_t volume_type, mm_sound_stop_callback_func callback, void *data, int *handle)
{
	int ret;
	int policy;
	pthread_t wav_sound;
	struct sched_param param;

	pthread_attr_t attr;
	pthread_attr_init(&attr);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE); //for readability, this is actually not necessary (default)
	//pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
	//pthread_attr_setschedpolicy(&attr, SCHED_RR);
	//param.sched_priority = 1;
	//pthread_attr_setschedparam(&attr, &param);

	snd_args *wav_snd_args = (snd_args*)malloc(sizeof(snd_args));
	strcpy(wav_snd_args->snd_filename, filename);
	wav_snd_args->snd_volume = (int)volume_type;
	wav_snd_args->callback = callback;
	wav_snd_args->callback_data = data;
    PRINT_LOG("MMFW_SND", LC_NORMAL, "mm_sound_nx300_play_sound_sync creating TWP");
	ret = pthread_create(&wav_sound, &attr, thread_wav_play, wav_snd_args);

	if (ret != 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "warning: fail to create thread \n");
	}

	pthread_attr_destroy(&attr);

	ret = pthread_join(wav_sound, NULL);

	if (ret != 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "warning: fail to join thread \n");
	}

	return 0;
}

EXPORT_API
void mm_sound_nx300_reload_system_volume(void)
{
	int ret = mm_sound_volume_set_value(0, mm_sound_system_volume);
	if (ret == 0)
		PRINT_LOG("MMFW_SND", LC_NORMAL, "system volume=%d\n", mm_sound_system_volume);
	else if (ret < 0)
		PRINT_LOG("MMFW_SND", LC_NORMAL, "fail to set system volume\n");

}

EXPORT_API
int mm_sound_nx300_zoom_noise_reduction(int lens_id)
{
	
	
	int ret = 0;
	snd_mixer_t *mix_handle;
	snd_mixer_elem_t *mix_elem;

	if (mm_sound_ready_flag == 0) 
		return -1;   //sound card is not ready yet

	//printf("-----lens id: %d ----\n", lens_id);

	ret = snd_mixer_open(&mix_handle, 0);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to open mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_attach(mix_handle, "wm8994");
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to attach mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_selem_register(mix_handle, NULL, NULL);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to register mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_load(mix_handle);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to load mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	mm_sound_lens_id = lens_id;
    PRINT_LOG("MMFW_SND", LC_NORMAL, "Lens id set to [%d]\n", mm_sound_lens_id);

	snd_mixer_selem_id_t *sid;
	snd_mixer_selem_id_alloca(&sid);



	switch (lens_id) {
		case 1: //30mm
			//EQ			
			snd_mixer_selem_id_set_name(sid, "AIF2 EQ Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 5) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			//DRC
			snd_mixer_selem_id_set_name(sid, "AIF1DRC1 Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 0) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			snd_mixer_handle_events(mix_handle);
			PRINT_LOG("MMFW_SND", LC_WHITE, "EQ: 30mm, DRC: 20-50mm\n");
			break;



		case 2:  //18-55mm
			//EQ			
			snd_mixer_selem_id_set_name(sid, "AIF2 EQ Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 2) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			//DRC
			snd_mixer_selem_id_set_name(sid, "AIF1DRC1 Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 2) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			snd_mixer_handle_events(mix_handle);
			PRINT_LOG("MMFW_SND", LC_WHITE, "EQ: 18-55mm, DRC: 18-55mm\n");
			break;
		case 4:   //20-50mm
			//EQ			
			snd_mixer_selem_id_set_name(sid, "AIF2 EQ Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 0) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}
		
			//DRC
			snd_mixer_selem_id_set_name(sid, "AIF1DRC1 Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 0) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			snd_mixer_handle_events(mix_handle);
			PRINT_LOG("MMFW_SND", LC_WHITE, "EQ: 20-50mm (XL1206), DRC: 20-50mm (XL1206)\n");
			break;
		
		case 7:  //60mm

			//EQ			
			snd_mixer_selem_id_set_name(sid, "AIF2 EQ Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 6) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}
		
			//DRC
			snd_mixer_selem_id_set_name(sid, "AIF1DRC1 Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 0) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			snd_mixer_handle_events(mix_handle);
			PRINT_LOG("MMFW_SND", LC_WHITE, "EQ: 60mm, DRC: 20-50mm (XL1206)\n");
			break;

		case 5:  //20 mm 
		case 8:  //16 mm
			//EQ			
			snd_mixer_selem_id_set_name(sid, "AIF2 EQ Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 1) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			//DRC
			snd_mixer_selem_id_set_name(sid, "AIF1DRC1 Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 0) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			snd_mixer_handle_events(mix_handle);
			PRINT_LOG("MMFW_SND", LC_WHITE, "EQ: 16mm or 20mm, DRC: 20-50mm (XL1206)\n");
			break;
	
		default:
			//EQ			
			snd_mixer_selem_id_set_name(sid, "AIF2 EQ Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 4) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			//DRC
			snd_mixer_selem_id_set_name(sid, "AIF1DRC1 Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}

			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 4) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}			
			snd_mixer_handle_events(mix_handle);
			PRINT_LOG("MMFW_SND", LC_WHITE, "EQ: general, DRC: general\n");

	}
	
	if (mix_handle != NULL)
		snd_mixer_close(mix_handle);
	return 0;

wrap_up:
	if (mix_handle != NULL)
		snd_mixer_close(mix_handle);
	return -1;
}

EXPORT_API
int mm_sound_nx300_extmic_zoom_noise_reduction(void)
{
	int ret = 0;
	snd_mixer_t *mix_handle;
	snd_mixer_elem_t *mix_elem;

	ret = snd_mixer_open(&mix_handle, 0);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to open mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_attach(mix_handle, "wm8994");
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to attach mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_selem_register(mix_handle, NULL, NULL);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to register mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_load(mix_handle);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to load mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	snd_mixer_selem_id_t *sid;
	snd_mixer_selem_id_alloca(&sid);



	switch (mm_sound_lens_id) {
		case 1: //30mm
		case 2: //18-55mm
			//EQ			
			snd_mixer_selem_id_set_name(sid, "AIF2 EQ Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}
			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 7) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			//DRC
			snd_mixer_selem_id_set_name(sid, "AIF1DRC1 Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}
			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 5) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}			
			snd_mixer_handle_events(mix_handle);
			PRINT_LOG("MMFW_SND", LC_WHITE, "EQ: external mic (18-55mm), DRC: external mic (18-55mm)\n");
			break;
		case 4: //20-50mm
		case 7: //60mm
		case 5: //20 mm 
		case 8: //16 mm
		default:
			//EQ			
			snd_mixer_selem_id_set_name(sid, "AIF2 EQ Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}
			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 3) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF2 EQ Mode\" element.\n");
				goto wrap_up;
			}

			//DRC
			snd_mixer_selem_id_set_name(sid, "AIF1DRC1 Mode");
			mix_elem = snd_mixer_find_selem(mix_handle, sid);
			if (mix_elem == NULL)
			{
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}
			if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, 3) != 0 ) {
				PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1DRC1 Mode\" element.\n");
				goto wrap_up;
			}			
			snd_mixer_handle_events(mix_handle);
			PRINT_LOG("MMFW_SND", LC_WHITE, "EQ: external mic, DRC: external mic\n");

	}

	if (mix_handle != NULL)
		snd_mixer_close(mix_handle);
	return 0;

wrap_up:
	if (mix_handle != NULL)
		snd_mixer_close(mix_handle);
	return -1;
}

/* To be updated: DRC register index for different lenses */
#define MAX_LENS_ID     9
#define MAX_SENS_ID     2
#define MAX_MICR_ID     2

static int regIndex_DRC[MAX_LENS_ID][MAX_SENS_ID][MAX_MICR_ID] = {
              //    HS      LS
                    0, 3,   6, 3, //lensID 0: invalid
                    0, 5,   6, 3, //lensID 1: 30
                    2, 5,   6, 5, //lensID 2: 18-55
                    0, 3,   6, 3, //lensID 3: invalid
                    0, 3,   6, 3, //lensID 4: 20-50
                    0, 3,   6, 3, //lensID 5: 20
                    0, 3,   6, 3, //lensID 6: invalid
                    0, 3,   6, 3, //lensID 7: 60
                    0, 3,   6, 3 //lensID 8: 16
};

static int regIndex_EQ[MAX_LENS_ID][MAX_SENS_ID][MAX_MICR_ID] = {
              //    HS      LS
                    4, 3,   4, 3, //lensID 0: invalid
                    5, 7,   5, 7, //lensID 1: 30
                    2, 7,   2, 7, //lensID 2: 18-55
                    4, 3,   4, 3, //lensID 3: invalid
                    0, 3,   0, 3, //lensID 4: 20-50
                    1, 3,   1, 3, //lensID 5: 20
                    4, 3,   4, 3, //lensID 6: invalid
                    6, 3,   6, 3, //lensID 7: 60
                    1, 3,   1, 3 //lensID 8: 16
};

snd_mixer_t *mix_handle_sens = NULL;

EXPORT_API
int mm_sound_set_codec_config(acodec_mode_t mode, int val_param)
{
	int ret = 0;
	snd_mixer_selem_id_t *sid;
	snd_mixer_elem_t *mix_elem;

    if( (mm_sound_ready_flag == 0) ||
        (val_param < -1)){
        return -1;
    }

    if(val_param >= MAX_LENS_ID){
        val_param = 2;
    }else if(val_param == -1){
        val_param = mm_sound_lens_id;
    }
    g_mic_sensitivity = mode;
    PRINT_LOG("MMFW_SND", LC_NORMAL,
             "g_mic_sensitivity[%d] value[%d], mm_sound_extmic_plugged_flag[%d], drc index[%d]\n",
             g_mic_sensitivity, val_param, mm_sound_extmic_plugged_flag,
             regIndex_DRC[val_param][g_mic_sensitivity][mm_sound_extmic_plugged_flag]);

    if (mix_handle_sens == 0){
        ret = snd_mixer_open(&mix_handle_sens, 0);
        if (ret < 0) {
            PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to open mixer: %s\n", snd_strerror(ret));
            goto wrap_up_codec_conf;
        }
        ret = snd_mixer_attach(mix_handle_sens, "wm8994");
        if (ret < 0) {
            PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to attach mixer: %s\n", snd_strerror(ret));
            goto wrap_up_codec_conf;
        }

        ret = snd_mixer_selem_register(mix_handle_sens, NULL, NULL);
        if (ret < 0) {
            PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to register mixer: %s\n", snd_strerror(ret));
            goto wrap_up_codec_conf;
        }

        ret = snd_mixer_load(mix_handle_sens);
        if (ret < 0) {
            PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to load mixer: %s\n", snd_strerror(ret));
            goto wrap_up_codec_conf;
        }
    }

    //Set ADC1 gain
    switch(g_mic_sensitivity){
        case ACODEC_SET_DRC_SENS_HIGH:
            PRINT_LOG("MMFW_SND", LC_NORMAL, "Setting scenario mainmic_sensitivity_high");
            mm_sound_nx300_ascn_single_set("mainmic_sensitivity_high");
            break;

        case ACODEC_SET_DRC_SENS_LOW:
            PRINT_LOG("MMFW_SND", LC_NORMAL, "Setting scenario mainmic_sensitivity_low");
            mm_sound_nx300_ascn_single_set("mainmic_sensitivity_low");
            break;
    }

	snd_mixer_selem_id_alloca(&sid);
#if 0
    //Update EQ param depending on lens ID
    snd_mixer_selem_id_set_name(sid, "AIF2 EQ Mode");
    mix_elem = snd_mixer_find_selem(mix_handle_sens, sid);
    if (mix_elem == NULL){
        PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF2 EQ Mode\" element.\n");
        goto wrap_up_codec_conf;
    }
    if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO, regIndex_EQ[val_param][g_mic_sensitivity][mm_sound_extmic_plugged_flag]) != 0 ) {
        PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF2 EQ Mode\" element.\n");
        goto wrap_up_codec_conf;
    }
#endif

    //Update DRC param depending on lens ID
    snd_mixer_selem_id_set_name(sid, "AIF1DRC1 Mode");
    mix_elem = snd_mixer_find_selem(mix_handle_sens, sid);
    if (mix_elem == NULL){
        PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1DRC1 Mode\" element.\n");
        goto wrap_up_codec_conf;
    }
    if (snd_mixer_selem_set_enum_item(mix_elem, SND_MIXER_SCHN_MONO,
                                      regIndex_DRC[val_param][g_mic_sensitivity][mm_sound_extmic_plugged_flag]) != 0 ) {
        PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1DRC1 Mode\" element.\n");
        goto wrap_up_codec_conf;
    }
    snd_mixer_handle_events(mix_handle_sens);

#if 0
	if (mix_handle_sens != NULL)
		snd_mixer_close(mix_handle_sens);
#endif
	return 0;

wrap_up_codec_conf:
	if (mix_handle_sens != NULL)
		snd_mixer_close(mix_handle_sens);
	return -1;
}

EXPORT_API
int mm_sound_nx300_stereo_mic_test(int channel)
{
#if 0
	int ret = 0;
	snd_mixer_t *mix_handle;
	snd_mixer_elem_t *mix_elem;

	ret = snd_mixer_open(&mix_handle, 0);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to open mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_attach(mix_handle, "wm8994");
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to attach mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_selem_register(mix_handle, NULL, NULL);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to register mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	ret = snd_mixer_load(mix_handle);
	if (ret < 0) {
		PRINT_LOG("MMFW_SND", LC_NORMAL, "unable to load mixer: %s\n", snd_strerror(ret));
		goto wrap_up;
	}

	snd_mixer_selem_id_t *sid;
	snd_mixer_selem_id_alloca(&sid);



	switch (channel) {

	case MUTE_RIGHT:   //left: on, right: off
		PRINT_LOG("MMFW_SND", LC_YELLOW, "[stereon mic test] left: on, right channel: OFF\n");

		snd_mixer_selem_id_set_name(sid, "AIF1ADC1L Mixer AIF2");
		mix_elem = snd_mixer_find_selem(mix_handle, sid);
		if (mix_elem == NULL)
		{
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1ADC1L Mixer AIF2\" element.\n");
			goto wrap_up;
		}
		snd_mixer_handle_events(mix_handle);
		if (snd_mixer_selem_set_playback_switch(mix_elem, SND_MIXER_SCHN_MONO, 1) != 0) {
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1ADC1L Mixer AIF\" element.\n");
			goto wrap_up;
		}

		snd_mixer_selem_id_set_name(sid, "AIF1ADC1R Mixer AIF2");
		mix_elem = snd_mixer_find_selem(mix_handle, sid);
		if (mix_elem == NULL)
		{
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1ADC1R Mixer AIF2\" element.\n");
			goto wrap_up;
		}
		snd_mixer_handle_events(mix_handle);
		if (snd_mixer_selem_set_playback_switch(mix_elem, SND_MIXER_SCHN_MONO, 0) != 0) {
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1ADC1R Mixer AIF2\" element.\n");
			goto wrap_up;
		}
		break;

	case MUTE_LEFT:  //left: off, right: on
		PRINT_LOG("MMFW_SND", LC_YELLOW, "[stereon mic test] left: OFF, right channel: on\n");
		snd_mixer_selem_id_set_name(sid, "AIF1ADC1L Mixer AIF2");
		mix_elem = snd_mixer_find_selem(mix_handle, sid);
		if (mix_elem == NULL)
		{
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1ADC1L Mixer AIF2\" element.\n");
			goto wrap_up;
		}
		snd_mixer_handle_events(mix_handle);
		if (snd_mixer_selem_set_playback_switch(mix_elem, SND_MIXER_SCHN_MONO, 0) != 0) {
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1ADC1L Mixer AIF\" element.\n");
			goto wrap_up;
		}
		snd_mixer_selem_id_set_name(sid, "AIF1ADC1R Mixer AIF2");
		mix_elem = snd_mixer_find_selem(mix_handle, sid);
		if (mix_elem == NULL)
		{
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1ADC1R Mixer AIF2\" element.\n");
			goto wrap_up;
		}
		snd_mixer_handle_events(mix_handle);
		if (snd_mixer_selem_set_playback_switch(mix_elem, SND_MIXER_SCHN_MONO, 1) != 0) {
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1ADC1R Mixer AIF2\" element.\n");
			goto wrap_up;
		}
		break;

	default:
		PRINT_LOG("MMFW_SND", LC_YELLOW, "[stereon mic test] left: on, right channel: on\n");
		//turn on all channels
		snd_mixer_selem_id_set_name(sid, "AIF1ADC1L Mixer AIF2");
		mix_elem = snd_mixer_find_selem(mix_handle, sid);
		if (mix_elem == NULL)
		{
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1ADC1L Mixer AIF2\" element.\n");
			goto wrap_up;
		}
		snd_mixer_handle_events(mix_handle);
		if (snd_mixer_selem_set_playback_switch(mix_elem, SND_MIXER_SCHN_MONO, 1) != 0) {
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1ADC1L Mixer AIF\" element.\n");
			goto wrap_up;
		}

		//un-mute right channel
		snd_mixer_selem_id_set_name(sid, "AIF1ADC1R Mixer AIF2");
		mix_elem = snd_mixer_find_selem(mix_handle, sid);
		if (mix_elem == NULL)
		{
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to find \"AIF1ADC1R Mixer AIF2\" element.\n");
			goto wrap_up;
		}
		snd_mixer_handle_events(mix_handle);
		if (snd_mixer_selem_set_playback_switch(mix_elem, SND_MIXER_SCHN_MONO, 1) != 0) {
			PRINT_ERROR("MMFW_SND", LC_NORMAL, "unable to set \"AIF1ADC1R Mixer AIF2\" element.\n");
			goto wrap_up;
		}


	}

	if (mix_handle != NULL)
		snd_mixer_close(mix_handle);
	return 0;

wrap_up:
	if (mix_handle != NULL)
		snd_mixer_close(mix_handle);
	return -1;i
#else
	return 0;
#endif	
}




EXPORT_API
int mm_sound_play_sound_ex(MMSoundParamType *param, int *handle)
{
	int err;
	int lhandle = -1;

	debug_fenter();

	/* Check input param */
	if (param == NULL) {
		debug_error("param is null\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}

	/* Play sound */
	err = MMSoundClientPlaySound(param, 0, 0, &lhandle);
	if (err < 0) {
		debug_error("Failed to play sound\n");
		return err;
	}

	/* Set handle to return */
	if (handle) {
		*handle = lhandle;
	} else {
		debug_critical("The sound hadle cannot be get [%d]\n", lhandle);
	}

	debug_fleave();
	return MM_ERROR_NONE;
}


EXPORT_API
int mm_sound_stop_sound(int handle)
{
	int err;

	//sound is stopped only when it is being used
	if (mm_sound_sound_play_flag == 1) {
        PRINT_LOG("MMFW_SND", LC_NORMAL, "stop sound play flag [%d]\n", mm_sound_sound_play_flag);
		mm_sound_stop_sound_flag = 1;
	}
	//printf("[Stop] mm_sound_stop_sound = %d\n", mm_sound_stop_sound_flag);

	return MM_ERROR_NONE;
}

///////////////////////////////////
////     MMSOUND TONE APIs
///////////////////////////////////
EXPORT_API
int mm_sound_play_tone (MMSoundTone_t num, const volume_type_t vol_type, const double volume, const int duration, int *handle)
{
	int lhandle = -1;
	int err = MM_ERROR_NONE;

	debug_fenter();

	/* Check input param */
	if(duration < -1) {
		debug_error("number is invalid %d\n", duration);
		return MM_ERROR_INVALID_ARGUMENT;
	}
	if(num < MM_SOUND_TONE_DTMF_0 || num >= MM_SOUND_TONE_NUM) {
		debug_error("TONE Value is invalid %d\n", num);
		return MM_ERROR_INVALID_ARGUMENT;
	}
	if(vol_type < VOLUME_TYPE_SYSTEM || vol_type >= VOLUME_TYPE_MAX) {
		debug_error("Volume Type is invalid %d\n", vol_type);
		return MM_ERROR_INVALID_ARGUMENT;
	}
	if(volume < 0.0 || volume > 1.0) {
		debug_error("Volume Value is invalid %d\n", vol_type);
		return MM_ERROR_INVALID_ARGUMENT;
	}

	/* Play tone */
	debug_msg("Call MMSoundClientPlayTone\n");
	err = MMSoundClientPlayTone (num, vol_type, volume, duration, &lhandle);
	if (err < 0) {
		debug_error("Failed to play sound\n");
		return err;
	}

	/* Set handle to return */
	if (handle)
		*handle = lhandle;
	else
		debug_critical("The sound handle cannot be get [%d]\n", lhandle);

	debug_fleave();
	return MM_ERROR_NONE;
}

///////////////////////////////////
////     MMSOUND ROUTING APIs
///////////////////////////////////
EXPORT_API
int mm_sound_set_path(int gain, int output, int input, int option)
{
	int err;

	debug_fenter();

	debug_msg("gain: 0x%02X, output: %d, input: %d, option: 0x%x\n", gain, output, input, option);

	err = avsys_audio_set_path_ex( gain, output, input, option);
	if (err < 0) {
		debug_error("avsys_audio_set_path() failed\n");
		return MM_ERROR_SOUND_INTERNAL;
	}

	debug_fleave();
	return MM_ERROR_NONE;
}

EXPORT_API
int mm_sound_get_path(int *gain, int *output, int *input, int *option)
{
	int err;

	debug_fenter();

	err = avsys_audio_get_path_ex( gain, output, input, option);
	if (err < 0) {
		debug_error("SoundCtlPathGet() failed\n");
		return MM_ERROR_SOUND_INTERNAL;
	}

	debug_msg("gain: 0x%02X, output: %d, input: %d, option: 0x%x\n", *gain, *output, *input, *option);

	debug_fleave();
	return MM_ERROR_NONE;
}

#ifdef PULSE_CLIENT
enum {
	USE_PA_SINK_ALSA = 0,
	USE_PA_SINK_A2DP,
};
EXPORT_API
int mm_sound_route_set_system_policy (system_audio_route_t route)
{
	return MM_ERROR_NONE;
}


EXPORT_API
int mm_sound_route_get_system_policy (system_audio_route_t *route)
{
	return MM_ERROR_NONE;
}


EXPORT_API
int mm_sound_route_get_a2dp_status (int *connected, char **bt_name)
{
	int ret = MM_ERROR_NONE;

	debug_fenter();

	if (connected == NULL || bt_name == NULL) {
		debug_error ("argument is not valid\n");
		return MM_ERROR_INVALID_ARGUMENT; 
	} 

	ret = MMSoundClientIsBtA2dpOn (connected, bt_name);
	debug_msg ("connected=[%d] bt_name[%s]\n", *connected, *bt_name);
	if (ret < 0) {
		debug_error("MMSoundClientIsBtA2dpOn() Failed\n");
		return ret;
	}

	debug_fleave();

	return ret;
}

EXPORT_API
int mm_sound_route_get_playing_device(system_audio_route_device_t *dev)
{
	mm_sound_device_in device_in = MM_SOUND_DEVICE_IN_NONE;
	mm_sound_device_out device_out = MM_SOUND_DEVICE_OUT_NONE;

	if(!dev)
		return MM_ERROR_INVALID_ARGUMENT;

	if(MM_ERROR_NONE != mm_sound_get_active_device(&device_in, &device_out)) {
		debug_error("Can not get active device info\n");
		return MM_ERROR_SOUND_INTERNAL;
	}

	switch(device_out)
	{
	case MM_SOUND_DEVICE_OUT_SPEAKER:
		*dev = SYSTEM_AUDIO_ROUTE_PLAYBACK_DEVICE_HANDSET;
		break;
	case MM_SOUND_DEVICE_OUT_BT_A2DP:
		*dev = SYSTEM_AUDIO_ROUTE_PLAYBACK_DEVICE_BLUETOOTH;
		break;
	case MM_SOUND_DEVICE_OUT_WIRED_ACCESSORY:
		*dev = SYSTEM_AUDIO_ROUTE_PLAYBACK_DEVICE_EARPHONE;
		break;
	default:
		*dev = SYSTEM_AUDIO_ROUTE_PLAYBACK_DEVICE_NONE;
		break;
	}

	return MM_ERROR_NONE;
}

EXPORT_API
int mm_sound_route_add_change_callback(audio_route_policy_changed_callback_fn func, void *user_data)
{
	/* Deprecated */
	return MM_ERROR_NONE;
}

EXPORT_API
int mm_sound_route_remove_change_callback()
{
	/* Deprecated */
	return MM_ERROR_NONE;
}

#endif /* PULSE_CLIENT */

EXPORT_API
int mm_sound_system_get_capture_status(system_audio_capture_status_t *status)
{
	int err = AVSYS_STATE_SUCCESS;
	int on_capture = 0;

	if(!status)
		return MM_ERROR_INVALID_ARGUMENT;

	err = avsys_audio_get_capture_status(&on_capture);
	if(err < 0) {
		debug_error("Can not get capture status with 0x%x\n", err);
		return MM_ERROR_SOUND_INTERNAL;
	}

	if(on_capture)
		*status = SYSTEM_AUDIO_CAPTURE_ACTIVE;
	else
		*status = SYSTEM_AUDIO_CAPTURE_NONE;

	return MM_ERROR_NONE;
}

EXPORT_API
int mm_sound_is_route_available(mm_sound_route route, bool *is_available)
{
	int ret = MM_ERROR_NONE;

	debug_fenter();

	if (!_mm_sound_is_route_valid(route)) {
		debug_error("route is invalid %d\n", route);
		return MM_ERROR_INVALID_ARGUMENT;
	}
	if (!is_available)
	{
		debug_error("is_available is invalid\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}

	ret = _mm_sound_client_is_route_available(route, is_available);
	if (ret < 0) {
		debug_error("Can not check given route is available\n");
	}

	debug_fleave();
	return ret;
}

EXPORT_API
int mm_sound_foreach_available_route_cb(mm_sound_available_route_cb available_route_cb, void *user_data)
{
	int ret = MM_ERROR_NONE;

	debug_fenter();

	if (!available_route_cb)
	{
		debug_error("available_route_cb is invalid\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}

	ret = _mm_sound_client_foreach_available_route_cb(available_route_cb, user_data);
	if (ret < 0) {
		debug_error("Can not set foreach available route callback\n");
	}

	debug_fleave();
	return ret;
}

EXPORT_API
int mm_sound_set_active_route(mm_sound_route route)
{
	int ret = MM_ERROR_NONE;

	debug_fenter();

	if (!_mm_sound_is_route_valid(route)) {
		debug_error("route is invalid %d\n", route);
		return MM_ERROR_INVALID_ARGUMENT;
	}

	ret = _mm_sound_client_set_active_route(route);
	if (ret < 0) {
		debug_error("Can not set active route\n");
	}

	debug_fleave();
	return ret;
}


EXPORT_API
int mm_sound_get_active_device(mm_sound_device_in *device_in, mm_sound_device_out *device_out)
{
	int ret = MM_ERROR_NONE;

	debug_fenter();

	/* TIZENTODO : check if vaild in / out device */

	ret = _mm_sound_client_get_active_device(device_in, device_out);
	if (ret < 0) {
		debug_error("Can not add active device callback\n");
	}

	debug_fleave();
	return ret;
}

EXPORT_API
int mm_sound_add_active_device_changed_callback(mm_sound_active_device_changed_cb func, void *user_data)
{
	int ret = MM_ERROR_NONE;

	debug_fenter();

	if (func == NULL) {
		debug_error("argument is not valid\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}

	ret = _mm_sound_client_add_active_device_changed_callback(func, user_data);
	if (ret < 0) {
		debug_error("Can not add active device changed callback\n");
	}

	debug_fleave();
	return ret;
}

EXPORT_API
int mm_sound_remove_active_device_changed_callback(void)
{
	int ret = MM_ERROR_NONE;

	debug_fenter();

	ret = _mm_sound_client_remove_active_device_changed_callback();
	if (ret < 0) {
		debug_error("Can not remove active device changed callback\n");
	}

	debug_fleave();
	return ret;
}

EXPORT_API
int mm_sound_add_available_route_changed_callback(mm_sound_available_route_changed_cb func, void *user_data)
{
	int ret = MM_ERROR_NONE;

	debug_fenter();

	if (func == NULL) {
		debug_error("argument is not valid\n");
		return MM_ERROR_INVALID_ARGUMENT;
	}

	ret = _mm_sound_client_add_available_route_changed_callback(func, user_data);
	if (ret < 0) {
		debug_error("Can not add available route changed callback\n");
	}

	debug_fleave();
	return ret;
}

EXPORT_API
int mm_sound_remove_available_route_changed_callback(void)
{
	int ret = MM_ERROR_NONE;

	debug_fenter();

	ret = _mm_sound_client_remove_available_route_changed_callback();
	if (ret < 0) {
		debug_error("Can not remove available route changed callback\n");
	}

	debug_fleave();
	return ret;
}

__attribute__ ((destructor))
void __mmfsnd_finalize(void)
{
	debug_fenter();

	MMSoundClientCallbackFini();

	debug_fleave();
}

__attribute__ ((constructor))
void __mmfsnd_initialize(void)
{
	/* Will be Fixed */
}
