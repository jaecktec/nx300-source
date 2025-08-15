/**
 * @file    iDisplay.h
 * @brief   Display Device Hardware Abstraction Interface Class Declaration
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

#ifndef _IDISPLAY_H_
#define _IDISPLAY_H_

#include "MmfCommon.h"

class iDisplay {
public:
    virtual ~iDisplay() {};

    static iDisplay *Create();
    static bool Destroy(iDisplay *pInstance);

    virtual int Initialize(eMmfMode mode) = 0;
    virtual void Release() = 0;

    virtual bool CreateWindow(tMmfDisplayInfo *pDispInfo) = 0;
    virtual void DestroyWindow() = 0;
    virtual void SetVideoInfo(tMmfVideoInfo *pSrcVideoInfo) = 0;

    virtual bool Pause() = 0;
    virtual bool Resume() = 0;

    virtual int Display(tMmfYuvData *pVideoData, eMmfStereoVideo stereoVideo) = 0;
};

#endif

