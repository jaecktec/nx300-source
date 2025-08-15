/**
 * @file    iMmfUtils.h
 * @brief   Interface file for the utils functions like resize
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

#ifndef _I_MMF_UTILS_H_
#define _I_MMF_UTILS_H_

#include "MmfCommon.h"

eMmfResult mmf_jpeg_encode(tMmfYuvData *pYuvData, tMmfData *pJpegData);
eMmfResult mmf_jpeg_decode(tMmfData *pJpegData, tMmfYuvData *pYuvData);
eMmfResult mmf_yuv_resize(tMmfYuvData *pSrc, tMmfYuvData *pRsz);
eMmfResult mmf_yuv_resize(tMmfYuvData *pSrc, tMmfYuvData *pRsz, tMmfYuvData *pVga);
eMmfResult mmf_img_resize(tMmfYuvData *pSrc, tMmfYuvData *pRsz);
eMmfResult mmf_img_resize(tMmfYuvData *pSrc, tMmfYuvData *pRsz, tMmfYuvData *pVga);
eMmfResult mmf_yuv_rotate(tMmfYuvData *pSrc, tMmfYuvData *pRot, int orient);
eMmfResult mmf_alpha_blend(tMmfYuvData *pSrc1, tMmfYuvData *pSrc2, tMmfYuvData *pDest, int alpha);
eMmfResult mmf_yuv_fillframe(tMmfYuvData *pFrm, unsigned char Y, unsigned char Cb, unsigned char Cr);
eMmfResult mmf_brightness(tMmfYuvData *pSrc, tMmfYuvData *pDest, int level);
eMmfResult mmf_radial_blur(tMmfYuvData *pSrc, tMmfYuvData *pDest, int level);
eMmfResult mmf_img_convert_sn12_rgb(tMmfYuvData *pYuvData, void *rga, int width, int height);
eMmfResult mmf_img_convert_rgba_sn12(void *rgba, int width, int height, tMmfYuvData *pYuvData);
eMmfResult mmf_img_convert_rgb_sn12(void *rgba, int width, int height, tMmfYuvData *pYuvData);

int mmf_get_engine_priority(eMmfMode mode, eMmfEngineId engineId);

#endif

