/**
 * @file    MmfCommon.h
 * @brief   MMF Common Header File
 *
 * @author  Waikhom Bimolchand Singh (b.waikhom@samsung.com)
 *
 * <B><I>
 * Copyright 2009 by DSC Development Center, SDIC, Co., LTD.,
 * 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyeonggi-Do, Korea 443-742
 * All rights reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Digital Imaging Co., LTD. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung.</I></B>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <iMmfCommon.h>

#ifndef _MMF_COMMON_H_
#define _MMF_COMMON_H_

#define MAX_S32 0x7FFFFFFF
#define MIN_S32 0x80000000

#define MAX_U32 0xFFFFFFFF
#define MIN_U32 0x00000000

typedef enum  {
    MMF_MODE_DEFAULT = 0,
    MMF_MODE_VIDEO_LIVEVIEW,
    MMF_MODE_AUDIO_RECORDER,
    MMF_MODE_AUDIO_PLAYER,
    MMF_MODE_MOVIE_RECORDER,
    MMF_MODE_MOVIE_PLAYER,
    MMF_MODE_3D_MOVIE_RECORDER,
    MMF_MODE_3D_MOVIE_PLAYER,
    MMF_MODE_CMM_PREVIEW,
    MMF_MODE_CMM_CREATION,
    MMF_MODE_MAX
} eMmfMode;

typedef enum {
    MMF_ENGINE_DEFAULT = 0,
    MMF_ENGINE_VIDEO_SRC,
    MMF_ENGINE_VIDEO_SINK,
    MMF_ENGINE_VIDEO_ENCODER,
    MMF_ENGINE_VIDEO_DECODER,
    MMF_ENGINE_AUDIO_SRC,
    MMF_ENGINE_AUDIO_SINK,
    MMF_ENGINE_AUDIO_ENCODER,
    MMF_ENGINE_AUDIO_DECODER,
    MMF_ENGINE_AV_MUXER,
    MMF_ENGINE_AV_DEMUX,
    MMF_ENGINE_CMM_EFFECT,
    MMF_ENGINE_IMAGE_DECODER,
    MMF_ENGINE_MAX
} eMmfEngineId;

typedef enum {
    MM_BLOCK_NONE = 0,

    MM_BLOCK_SRC_LIVEVIEW_YUV,
    MM_BLOCK_SRC_VIDEO_YUV,
    MM_BLOCK_SRC_AUDIO_PCM,

    MM_BLOCK_ENC_VIDEO_STRM,
    MM_BLOCK_ENC_VIDEO_AUX_STRM,
    MM_BLOCK_ENC_AUDIO_STRM,

    MM_BLOCK_DEC_VIDEO_STRM,
    MM_BLOCK_DEC_AUDIO_STRM,
    MM_BLOCK_DEC_VIDEO_AUX_STRM,

    MM_BLOCK_DEC_VIDEO_YUV,
    MM_BLOCK_DEC_AUDIO_PCM,

    MM_BLOCK_DEC_IMAGE_STRM,
    MM_BLOCK_DEC_IMAGE_YUV,

    MM_BLOCK_CMM_EFFECT,

    MM_BLOCK_DEC_IMAGE_YUV_MAIN,
    MM_BLOCK_DEC_IMAGE_YUV_THUMB,
    MM_BLOCK_DEC_IMAGE_YUV_SCREEN,

    MM_BLOCK_MAX
} eMemoryBlock;

typedef enum {
    MMF_MEDIA_TYPE_NONE,
    MMF_MEDIA_TYPE_AUDIO,
    MMF_MEDIA_TYPE_VIDEO,
    MMF_MEDIA_TYPE_SUBTITLE,
    MMF_MEDIA_TYPE_UNKNOWN
} eMmfMediaType;

typedef enum {
    MMF_AV_TAG_NONE,
    MMF_AV_TAG_MULTIMOTION,
    MMF_AV_TAG_BOOKMARK,
    MMF_AV_TAG_VIDEO_ENCODER,
    MMF_AV_TAG_HARDWARE_PLATFORM,
    MMF_AV_TAG_SOFTWARE_PLATFORM,
    MMF_AV_TAG_DEVICE_MODEL,
	MMF_AV_TAG_FADE_INFO,
    MMF_AV_TAG_MAX
} eMmfAvTagId;

enum {
    /* eMmfEvent for Internal Use */
    MMF_EVENT_CUSTOM = MMF_EVENT_MAX,
    MMF_EVENT_DEMUX_EOF,
    MMF_EVENT_VIDEO_DECODE_EOS,
    MMF_EVENT_AUDIO_DECODE_EOS,
    MMF_EVENT_CMM_EFFECT_START,
    MMF_EVENT_CMM_EFFECT_END,
};

/* eMmfResult for Internal Status, not error */
enum {
    MMF_STS_OK = MMF_SUCCESS,
    MMF_STS_MAX_SIZE
};


typedef long long tInt64;
typedef unsigned long long tUint64;

typedef struct {
    eMmfAudioFormat format;             /*!< Audio Stream Format */
    int             nChannel;           /*!< channel */
    int             nBitPerSample;      /*!< bits per sample */
    int             nSampleRate;        /*!< sampling rate */
    int             nSamplesPerFrame;   /*!< samples per frame */
} tMmfAudioInfo;

typedef struct {
    eMmfVideoFormat format;         /*!< Video Stream Format */
    int             nWidth;         /*!< width */
    int             nHeight;        /*!< height */
    float           frameRate;      /*!< frame rate */
    eMmfStereoVideo stereoVideo;    /*!< Stereo Video Information */
    int             orientation;    /*!< Video Orientation in degrees (0~360) */
} tMmfVideoInfo;

typedef struct {
    eMmfMediaType mediaType;
    union {
        tMmfAudioInfo   audioInfo;
        tMmfVideoInfo   videoInfo;
    };
} tMmfMediaInfo;

typedef enum {
    MMF_YUV_420P,
    MMF_YUV_422P,
    MMF_YUV_420I,
    MMF_YUV_422I,
    MMF_YUV_420P_NLC,
    MMF_YUV_422P_NLC,
    MMF_YUV_420I_NLC,
    MMF_YUV_422I_NLC,
    MMF_YUV_NV12
} eMmfYuvFormat;

typedef struct {
    void *pData;
    int size;
} tMmfData;

typedef struct {
    eMmfYuvFormat format;
    int width, height;
    int frameWidth, frameHeight;
    int offsetX, offsetY;
    void *pY0Addr;
    void *pY1Addr;
    void *pC0Addr;
    void *pC1Addr;
} tMmfYuvData;

typedef tInt64 tMmfClockTime;

/* Data-types for CMM */
typedef struct {
    int startTime, endTime;
    int param;
    int speed;
} tVideoSegment;

typedef struct {
    char *filename;
    int segmentCount;
    tVideoSegment *segmentList;
} tVideoFileAttrib;

typedef struct {
    int xpos, ypos;
    int width, height;
} tImageFaceInfo;

typedef enum {
    IMAGE_MAIN = 0,
    IMAGE_SCREEN,
    IMAGE_THUMB,
    IMAGE_THUMB_MAIN
} eImageMode;

typedef struct {
    char *filename;
    int orientation;
    bool isPanorama;
    int faceCount;
    eImageMode decodeOption;
    tImageFaceInfo *faceList;
} tImageFileAttrib;

typedef struct sCmmEffectList {
    int effectId; /* Refer eMmfQuantumEffect */
    int numVideoFiles, numImageFiles;
    tVideoFileAttrib *videoFileList;
    tImageFileAttrib *imageFileList;
    struct sCmmEffectList *pNextEffect;
} tCmmEffectList;

typedef struct _s_cmm_rect
{
    int x;
    int y;
    int width;
    int height;
} s_cmm_rect;

#endif

