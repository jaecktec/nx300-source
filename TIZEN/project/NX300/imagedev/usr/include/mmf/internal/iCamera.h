/**
 * @file    iCamera.h
 * @brief   Capture Device Hardware Abstraction Interface Class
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

#ifndef _ICAMERA_H_
#define _ICAMERA_H_

#include "MmfCommon.h"

typedef enum {
    CAMERA_DATA_NONE = 0,
    CAMERA_DATA_LIVEVIEW,
    CAMERA_DATA_VIDEO,
    CAMERA_DATA_THUMBNAIL
} eCameraDataType;

typedef void (*fpDataCallback)(eCameraDataType datatype, tMmfYuvData *pVideoData, void *user);

class iCamera {
public:
    virtual ~iCamera() {};

    static iCamera *Create();
    static bool Destroy(iCamera *pInstance);

    virtual void Initialize(fpEventHandler callback, fpDataCallback datahndlr, void *userData) = 0;
    virtual void Release() = 0;

    virtual bool Start(int width, int height, int framerate, bool record_mode, eMmfStereoVideo stereoVideo) = 0;
    virtual void Stop() = 0;

    virtual void Pause() = 0;
    virtual void Resume() = 0;

    virtual bool PrepareSync(bool sync) = 0;

    virtual void QuickviewEnable(bool bEnable) = 0;
    virtual void QuickviewCancel() = 0;

    virtual void SetPanoramaWindows(tMmfWindow windows[MMF_PANORAMA_MAX]) = 0;

    virtual float GetFrameRate() = 0;
    virtual int GetOrientation() = 0;

private:
};

#endif

