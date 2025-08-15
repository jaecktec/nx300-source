/**
 * @file    iAVParser.h
 * @brief   Audio/Video Header Parser Interface Declaration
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
#include <iMmfFile.h>

#ifndef _I_AV_PARSER_H_
#define _I_AV_PARSER_H_

typedef struct {
    void *pData;
    int size;
} tAVExtraData;

class iAVParser {
public:
    virtual ~iAVParser(){};

    static iAVParser *Create(const char *filename);
    static void Destroy(iAVParser *pInstance);

    virtual eMmfFileFormat ParseHeader(iMmfFile *pFile);
    virtual void Release();

    virtual unsigned int GetCreationTime();
    virtual tMmfClockTime GetDuration();
    virtual unsigned int GetBitRate(int nTrackId);
    virtual int GetTrackInfo(int nTrackId, tMmfMediaInfo *pTrackInfo, tAVExtraData *pExtraData);
    virtual int GetFrameInfo(int nTrackId, int frame_no, tUint64 *pOffset, long *pSize);
    virtual int GetTimeStamp(int nTrackId, int frame_no, tMmfClockTime *pTimeStamp);
    virtual void *GetThumbInfo(int nTrackId, int *pSize);
    virtual int GetNextKeyFrame(int nTrackId, int ref_frm_no);
    virtual int GetPrevKeyFrame(int nTrackId, int ref_frm_no);
    virtual void *GetTagData(eMmfAvTagId tagId, int *size);

protected:
private:
};

#endif

