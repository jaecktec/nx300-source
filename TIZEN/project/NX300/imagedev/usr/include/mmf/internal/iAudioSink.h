/**
 * @file    iAudioSink.h
 * @brief   Audio Sink Device Hardware Abstraction Interface Class Declaration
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

#ifndef _IAUDIO_SINK_H_
#define _IAUDIO_SINK_H_

#include "MmfCommon.h"
#include "cMmfClock.h"

typedef struct {
    int nBitsPerSample;
    int nSampleRate;
    int nChannels;
    int nFrameSize;
} tAudioSinkInfo;

class iAudioSink {
public:
    virtual ~iAudioSink() {};
    
    static iAudioSink *Create(eMmfAudioOutDevice device);
    static bool Destroy(iAudioSink *pInstance);

    virtual bool Initialize(eMmfAudioOutDevice device) = 0;
    virtual bool Release() = 0;

    virtual bool Start(tAudioSinkInfo *pAudioSinkParam) = 0;
    virtual bool Stop() = 0;

    virtual bool Pause() = 0;
    virtual bool Resume() = 0;

    virtual bool Flush() = 0;

    virtual int SetAudioFrame(void *pData, int size, unsigned int timeout) = 0;

    virtual int SetVolume(int level) = 0;
    virtual int GetVolume() = 0;

    virtual void EnableFilters(int flags) = 0;

private:
};

#endif

