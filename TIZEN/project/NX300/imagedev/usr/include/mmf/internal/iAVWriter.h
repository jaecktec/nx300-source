/**
 * @file    iAVWriter.h
 * @brief   Audio/Video File Format Writer Interface Class 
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

#ifndef _I_AV_WRITER_H_
#define _I_AV_WRITER_H_

#include "MmfCommon.h"
#include <iMmfFile.h>

class iAVWriter {
public:
    static iAVWriter *Create(eMmfFileFormat format);
    static void Destroy(iAVWriter *pInstance);

    virtual ~iAVWriter() {};

    virtual eMmfResult Open(iMmfFile *pFile, eMmfFileFormat format, tUint64 maxRecSize);
    virtual void Close();

    virtual int SetVideoInfo(tMmfVideoInfo *pVideoInfo, void * pExtraData, int nExtraDataSize);
    virtual int SetAudioInfo(tMmfAudioInfo *pAudioInfo, void * pExtraData, int nExtraDataSize);

    virtual eMmfResult WriteFrame(int trackId, void *pData, int Size, tMmfClockTime dts, tMmfClockTime pts, bool bKeyFrame = true);
    virtual void SetThumbnail(int nTrackId, void *pData, int size);

    virtual void AddTag(eMmfAvTagId tagId, void *pData, int size);

protected:
private:
};

#endif

