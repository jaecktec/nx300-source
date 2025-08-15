/**
 * @file    iMmfBuffer.h
 * @brief   MMF Buffer interface Class Declaration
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

#include <MmfCommon.h>

#ifndef _IMMF_BUFFER_H_
#define _IMMF_BUFFER_H_

typedef enum {
    MMF_BUFFER_QUEUE,
    MMF_BUFFER_YUV,
    MMF_BUFFER_LINEAR
} eMmfBufferType;

#define MMF_BUFFER_FLAG_EOS         (1<<0) 
#define MMF_BUFFER_FLAG_FLUSH       (1<<1)
#define MMF_BUFFER_FLAG_KEYFRAME    (1<<2)
#define MMF_BUFFER_FLAG_DATA        (1<<3)
#define MMF_BUFFER_FLAG_METADATA    (1<<4)
#define MMF_BUFFER_FLAG_THUMBNAIL   (1<<5)

typedef struct {
    void *pData;
    int size;
    tMmfClockTime timeStamp;
    unsigned int flag;
    tMmfMediaInfo *pMediaInfo;
} tMmfFrameData;

typedef struct {
    int number;
    void *pStartAddr;
    int nSize;
    int alignBytes;
    int width, height;  /* YUV Buffer Only */
} tMmfBufferParam;

class iMmfBuffer {
public:
    virtual ~iMmfBuffer() {};

    static iMmfBuffer * Create(eMmfBufferType bufType = MMF_BUFFER_LINEAR);
    static void Destroy(iMmfBuffer *pMmfBuffer);
   
    virtual eMmfResult Initialize(tMmfBufferParam *pParam) = 0;
    virtual eMmfResult Release() = 0;

    virtual int GetFreeBuffer(tMmfFrameData *pFrameInfo, int timeout) = 0;
    virtual int GetFullBuffer(tMmfFrameData *pFrameInfo, int timeout) = 0;
    virtual eMmfResult SetBufferFree(tMmfFrameData *pFrameInfo, int index) = 0;
    virtual eMmfResult SetBufferFull(tMmfFrameData *pFrameInfo, int index) = 0;

    virtual void *GetBaseAddress() = 0;
    virtual unsigned int GetSize() = 0;

    virtual int GetFullCount() = 0;
    virtual int GetFreeCount() = 0;;

    virtual bool Flush() = 0;
};

#endif

