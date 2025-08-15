/*
 *  Video player
*
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
*
 * Contact: JongDong Lee <jongdong.lee@samsung.com>, ChangSun Lee <cs78.lee@samsung.com>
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


#ifndef MULTICLIP_MERGER_H_
#define MULTICLIP_MERGER_H_

/*================================ INCLUDES ================================*/
#include "siso_av_ves_util.h"
//#include "ve_common.h"
/* Provide C linkage for symbols declared here .. */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

typedef enum
{
    SISO_AVT_SUCCESS =1,
    SISO_AVT_NULL_POINTER_ERR,            /*enum for NULL pointer check*/
    SISO_AVT_ERROR_INVALID_FILE,         /*if the source file is of unsupported standard*/
    SISO_AVT_ERROR_INVALID_FORMAT,       /*if the source file is contains unsupported features*/
    SISO_AVT_ERROR_INVALID_USER_TIME,    /*if the user specified time is not valid*/
    SISO_AVT_ERROR_INVALID_TIMESCALE,    /*if the timescale of all the source files are not same*/
    SISO_AVT_FILE_WRITE_ERROR,           /*if write function returns lesser bytes than passed*/
    SISO_AVT_ERROR_TRACKS,               /*if the source file contains more than 2 tracks*/
    SISO_AVT_ERROR_INCOMPATIBLE_CODEC_TYPE,/*if codec type of any one of the file is different*/
    SISO_AVT_ERROR_INCOMPATIBLE_TRACKS,    /*if the media file does not have same number of tracks*/
    SISO_AVT_ERROR_INCOMPATIBLE_VOL_TYPE,  /*if VOL is not same for the media files*/
    SISO_AVT_ERROR_AUDIO_ONLY,           /*if user selects audio only merging*/
    SISO_AVT_INVALID_ARGUMENT,           /*if the passed argument is not valid one */
    SISO_AVT_FILE_OPEN_ERR,              /*file open fails*/
    SISO_AVT_FILE_READ_ERROR,                  /*file read fails*/
    SISO_AVT_NO_AUDIO_TRACK,
    SISO_AVT_NO_VIDEO_TRACK,
    SISO_AVT_ERROR_INVALID_RESOLUTION,
    SISO_AVT_ERROR_INCOMPATIBLE_SAMPLE_SIZE,
    SISO_AVT_ERROR_SINGLE_TRACK,
    SISO_AVT_ERROR_MULTI_TRAK_VIDEO,
    SISO_AVT_ERROR_MULTI_TRAK_AUDIO,
    SISO_AVT_ERROR_LOW_MEMORY,
    SISO_AVT_ERROR_ABORT,
    SISO_AVT_INCORRECT_DATA_ERROR
}enumSISO_AVTError;


typedef enum
{
	SISO_AV_TRIMMER_FILE_NONE = 0,
	SISO_AV_TRIMMER_FILE_AMR,
	SISO_AV_TRIMMER_FILE_MP4_3GP,
	SISO_AV_TRIMMING_FILE_MP3,
	SISO_AV_TRIMMING_FILE_UNKNOWN

} SISO_AV_TRIMMER_FILE_TYPE;
/*========================== FUNCTION PROTOTYPES ===========================*/

/*============================ FUNCTION HEADER =====================================
*
* Function Name  : SISO_AVT_MultiMerge
*
* Description    : Function to merge the input Media  information by using the
*                  reference timing of cut information.This function is different in
*                  architecture ,it only needs the time info of the clip to be merged
*                  by this information it seeks into the source file and merges file into
*                  physical destination fileThis function is the Interface
*                  for the Application.Some of the assumptions that are made in this
*                  module are This module doesnot support the files with more than 2
*                  tracks and it does not support Audio only merging
*                  When more than 2 tracks file is passed the API parses and returns an
*                  SISO_AVT_ERROR_TRACKS and similarly for audio only file SISO_AVT_ERROR_AUDIO_ONLY
*
* Input(s)       : source_filename -> Source file name
*                : dest_filename   -> destination file name
*                : max_interval    -> Number of Time Intervals
*                : time_info       -> Time info referring the Media Cut data.
*                                     This is pointer to array of video_time_interval
*                                     structures of size max_interval
*
* Value Returned : enumSISO_AVTError
*
============================================================================*/
enumSISO_AVTError
SISO_AVT_MultiMerge
(
    avtChar                      *source_filename ,
    avtChar                      *dest_filename ,
    avtChar                      max_interval,
 //video_time_interval         *time_info
    avtInt32			start_time,
    avtInt32			end_time
);

enumSISO_AVTError
siso_av_trim_amr_file
(
avtChar   *source_filename ,
avtChar  *dest_filename,
avtInt32 start_time,
avtInt32 end_time
);
/*============================ FUNCTION HEADER ===============================
*
* Function Name  : end_multi_clip_merge
*
* Description    : Function to end the multiclip merge process
*
* Input(s)       : None
*
* Value Returned : None
*
============================================================================*/
void
siso_av_end_multi_clip_merge(
    void
);

/*============================ FUNCTION HEADER ===============================
*
* Function Name  : multi_clip_status
*
* Description    : Function to get the multiclip merge status in %
*
* Input(s)       : None
*
* Value Returned : avtInt32
*
============================================================================*/
avtInt32
siso_av_multi_clip_status
 (
    void
 );

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MULTICLIP_MERGER_H_ */

/*===================== End of File multiclip_merger.h =====================*/
