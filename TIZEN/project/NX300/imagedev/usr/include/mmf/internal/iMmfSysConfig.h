/**
 * @file    iMmfSysConfig.h
 * @brief   Multi-media Framework System Resources Interface Class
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

#ifndef _IMMF_SYS_CONFIG_H_
#define _IMMF_SYS_CONFIG_H_

#include <MmfCommon.h>

class iMmfSysConfig {
public:
    virtual ~iMmfSysConfig() {};

    static iMmfSysConfig *Create(eMmfMode mode);
    static void Destroy(iMmfSysConfig *pInstance);

    virtual eMmfMode GetMode() = 0;

    /* APIs Related to Memory Blocks */
    virtual void *Alloc(eMemoryBlock block, int *size) = 0;
    virtual void Free(void *ptr) = 0;
    virtual int GetAlignSize(eMemoryBlock block) = 0;
    virtual int GetQueueSize(eMemoryBlock block) = 0;

private:
};

#endif

