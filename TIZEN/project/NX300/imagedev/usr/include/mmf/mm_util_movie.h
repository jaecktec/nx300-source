/*
 * libmm-utility
 *
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: Bimolchand Waikhom <b.waikhom@samsung.com>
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

#ifndef __MM_UTIL_MOVIE_H__
#define __MM_UTIL_MOVIE_H__

#ifdef __cplusplus
extern "C" {
#endif

/**
    @addtogroup UTILITY
    @{

    @par
    This part describes the APIs with repect to multimedia image library.
*/

/**
 * Movie Quality
 */
typedef enum
{
    MM_UTIL_MOVIE_QUALITY_LOW = 0,  /**< Low Quality */
    MM_UTIL_MOVIE_QUALITY_NORMAL,   /**< Normal Quality */
    MM_UTIL_MOVIE_QUALITY_HIGH      /**< High Quality */
} mm_util_movie_quality;

/**
 * Video Resolutions
 */
typedef enum
{
    MM_UTIL_MOVIE_QVGA = 0,     /**< 320x240 */
    MM_UTIL_MOVIE_VGA,          /**< 640x480 */
    MM_UTIL_MOVIE_HD480,        /**< 720x480 */
    MM_UTIL_MOVIE_HD720,        /**< 1280x720 */
    MM_UTIL_MOVIE_HD1080,       /**< 1920x1080 */
    MM_UTIL_MOVIE_CINEMASCOPE,  /**< 1920x810 */
} mm_util_movie_resolution;

/**
 * 3D Mode
 */
typedef enum
{
    MM_UTIL_STEREO_VIDEO_NONE = 0,              /**< Normal Monoscopic Video */
    MM_UTIL_STEREO_VIDEO_SIDE_BY_SIDE,
    MM_UTIL_STEREO_VIDEO_TOP_BOTTOM,
    MM_UTIL_STEREO_VIDEO_FRAME_SEQUENCE,
    MM_UTIL_STEREO_VIDEO_LEFT_RIGHT_VIEW
} mm_util_stereo_video_format;


/**
 * This function estimates the remaining-time (in seconds) 
 *
 * @param storage_size [in]     Available storage size (in bytes)
 * @param video_bit_rate [in]   Video bit rate (in bits per sec),
 * @param audio_bit_rate [in]   Audio bit rate (in bits per sec),
 * @return This function returns the estimated duration of recording 
 * @remark
 * @see         
 * @since       
 */
int
mm_util_movie_record_time (long long storage_size, int video_bit_rate, int audio_bit_rate, int vfps, mm_util_stereo_video_format stereoformat);

/**
 * This function selects the bit-rate appropriate for video recording  
 *
 * @param resolution [in]   Standard Video Resolutions
 * @param frame-rate [in]   Video frame rate
 * @param quality [in]      Video Quality 
 * @return This function returns the appropriate bit-rate for video recording 
 * @remark
 * @see         mm_util_movie_resolution, mm_util_movie_quality
 * @since       
 */
int
mm_util_movie_video_bit_rate (mm_util_movie_resolution resolution, int frame_rate, mm_util_movie_quality quality, mm_util_stereo_video_format stereoformat);

/**
 * This function selects the bit-rate appropriate for audio recording  
 *
 * @param quality [in]      Audio Quality
 * @param sample-rate [out] Audio Sample-rate (in Hz)
 * @param quality [out]     Bit-rate (in bits per second)
 * @return void
 * @remark
 * @see         mm_util_movie_quality
 * @since       
 */
void
mm_util_movie_audio_setting (mm_util_movie_quality quality, int *sample_rate, int *bit_rate);

/**
    @}
 */

#ifdef __cplusplus
}
#endif

#endif    /*__MM_UTIL_MOVIE_H__*/

