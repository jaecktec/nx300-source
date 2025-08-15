/**
 * @file    iVideoCodec.h
 * @brief   Video Codec Interface Class Definition
 *          for Video Encoding and Decoding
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

#ifndef _I_VIDEO_CODEC_H_
#define _I_VIDEO_CODEC_H_

#include "MmfCommon.h"

typedef struct {
    void *pData;
    int size;
    bool isIFrame;
} tVideoStrm;

typedef struct {
    void *pData;
    int size;
} tVideoExtraData;

typedef struct {
    eMmfVideoFormat inFmt, outFmt;  /*!< Video Stream Format */
    int             nWidth;         /*!< width */
    int             nHeight;        /*!< height */
    float           frameRate;      /*!< frame rate */
    int             nBitRate;       /*!< target bit-rate (only for encoder) */
    eMmfStereoVideo stereoVideo;    /*!< Stereo Video Information */
} tVideoCodecConfig;

class iVideoEncoder {
public:
    virtual ~iVideoEncoder() {};

    static iVideoEncoder *Create();
    static bool Destroy(iVideoEncoder *pInstance);

    virtual int Initialize(eMmfMode mode) = 0;
    virtual int Configure(tVideoCodecConfig *pCodecConfig, tVideoExtraData *pExtraData) = 0;
    virtual void Release() = 0;

    virtual int Encode(tMmfYuvData *pVideoData, tVideoStrm *pVideoStrm) = 0;
};

class iVideoDecoder {
public:
    virtual ~iVideoDecoder () {};
    static iVideoDecoder *Create();
    static bool Destroy(iVideoDecoder *pInstance);

    virtual int Initialize(eMmfMode mode) = 0;
    virtual int Configure(tVideoCodecConfig *pCodecConfig, tVideoExtraData *pExtraData) = 0;
    virtual void Release() = 0;

    virtual int Decode(tVideoStrm *pVideoStrm, tMmfYuvData *pVideoData) = 0;
};

#endif

