/**
 * @file    iCmmEffect.h
 * @brief   CMM Effect Interface Class Declaration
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

#ifndef _I_CMM_EFFECT_H_
#define _I_CMM_EFFECT_H_

#include "MmfCommon.h"
#include "iMmfBuffer.h"

typedef struct sCmmEffectParam {
    iMmfBuffer *pInputImageBuffer;
    iMmfBuffer *pInputVideoBuffer;
    iMmfBuffer *pOutputVideoBuffer;
    void *pCmmEffectMemory;
    int sizeCmmEffectMemory;
    tMmfVideoInfo outVideoInfo;
    void *pEffectInfo;
    int initialFrameNo;
} tCmmEffectParam;

typedef enum {
    CMM_OK = 0,
    CMM_END_OF_EFFECT,
    CMM_END_OF_VIDEO
} eCmmStatus;

class iCmmEffect
{
public:
    virtual ~iCmmEffect() {};

    static iCmmEffect *Create(int effectId);
    static void Destroy(iCmmEffect *pInstance);

    virtual eCmmStatus Open(tCmmEffectParam *pParam) = 0;
    virtual int Close() = 0;
    virtual eCmmStatus Process() = 0;

protected:
private:
};

#endif

