/**
 * @file    iAudioCodec.h
 * @brief   Audio Codec Interface Class Definition
 *          for Audio Encoding and Decoding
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

#ifndef _I_AUDIO_CODEC_H_
#define _I_AUDIO_CODEC_H_

#include "MmfCommon.h"

typedef struct {
    void *pData;
    int size;
} tAudioData;

typedef enum {
    AUDIO_CODEC_NONE,
    AUDIO_CODEC_AAC,
    AUDIO_CODEC_MP3,
    AUDIO_CODEC_MAX
} eAudioCodec;

class iAudioEncoder {
public:
    virtual ~iAudioEncoder() {};

    static iAudioEncoder *Create(eAudioCodec codec);
    static bool Destroy(iAudioEncoder *pInstance);

    virtual bool Initialize() = 0;
    virtual bool Configure(tMmfAudioInfo *pAudioInfo, int bitrate, tAudioData *pExtraData) = 0;
    virtual void Release() = 0;

    virtual int Encode(tAudioData *pAudioPCM, tAudioData *pAudioStrm) = 0;
    virtual void EnableFilters(int flags) = 0;
};

class iAudioDecoder {
public:
    virtual ~iAudioDecoder() {};
    static iAudioDecoder *Create(eAudioCodec codec);
    static bool Destroy(iAudioDecoder *pInstance);

    virtual bool Initialize() = 0;
    virtual bool Configure(tMmfAudioInfo *pAudioInfo, tAudioData *pExtraData) = 0;
    virtual void Release() = 0;

    virtual int Decode(tAudioData *pAudioStrm, tAudioData *pAudioPCM) = 0;
    virtual void EnableFilters(int flags) = 0;
};

#endif

