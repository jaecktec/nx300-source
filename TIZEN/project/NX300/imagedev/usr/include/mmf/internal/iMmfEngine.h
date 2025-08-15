/**
 * @file    iMmfEngine.h
 * @brief   MMF Engine interface Class Declaration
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

#ifndef _IMMF_ENGINE_H_
#define _IMMF_ENGINE_H_

#include <MmfCommon.h>
#include <iMmfBuffer.h>
#include <cMmfClock.h>

typedef enum {
    MMF_STATE_NULL,
    MMF_STATE_READY,
    MMF_STATE_PAUSE,
    MMF_STATE_RUN
} eMmfState;

class iMmfEngine {
public:
#if 0
    static iMmfEngine *Create(eMmfEngineId id);
    static void Destroy(iMmfEngine *pInstance);
#endif

    virtual ~iMmfEngine() {};

    virtual eMmfResult Initialize(iMmfEngine *pParent) = 0;
    virtual eMmfResult Release() = 0;

    virtual eMmfResult SetPort(const char name[10], iMmfBuffer *pBuffer) = 0;

    virtual eMmfResult SetState(eMmfState state) = 0;
    virtual eMmfState GetState() = 0;

    virtual eMmfResult SetParameter(const char *attr_name, void *param) = 0;
    virtual eMmfResult GetParameter(const char *attr_name, void *param) = 0;

    virtual eMmfResult SetPreRoll(int count) = 0;

};

#endif

