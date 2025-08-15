/**
 * @file    iAudioSrc.h
 * @brief   Audio Src Device Hardware Abstraction Interface Class Declaration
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

#ifndef _IAUDIO_SRC_H_
#define _IAUDIO_SRC_H_

#include "MmfCommon.h"

typedef struct {
    int nBitsPerSample;
    int nSampleRate;
    int nChannels;
    int nFrameSize;
} tAudioSrcInfo;

class iAudioSrc {
public:
    virtual ~iAudioSrc() {};

    static iAudioSrc *Create();
    static bool Destroy(iAudioSrc *pInstance);

    virtual bool Initialize() = 0;
    virtual bool Release() = 0;

    virtual bool Start(tAudioSrcInfo *pAudioSrcParam) = 0;
    virtual bool Stop() = 0;

    virtual bool Pause() = 0;
    virtual bool Resume() = 0;

    virtual bool PrepareSync(bool sync) = 0;

    virtual int GetAudioFrame(void *pData, int size, unsigned int timeout) = 0;

    virtual bool SetVolume(int level) = 0;
    virtual int GetVolume() = 0;

    virtual void EnableFilters(int flags) = 0;

private:
};

#endif

