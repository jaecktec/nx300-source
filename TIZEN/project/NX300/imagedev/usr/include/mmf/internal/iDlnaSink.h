/**
 * @file    iDlnaSink.h
 * @brief   Video Sink to DLNA for RVF Class Declaration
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

#ifndef _I_DLNA_SINK_H_
#define _I_DLNA_SINK_H_

#include "MmfCommon.h"

class iDlnaSink {
public:
    virtual ~iDlnaSink() {};

    static iDlnaSink *Create();
    static void Destroy(iDlnaSink *pInstance);

    virtual bool Initialize() = 0;
    virtual bool Release() = 0;

    virtual int SendVideoFrame(void *pData, int size) = 0;
private:
};

#endif

