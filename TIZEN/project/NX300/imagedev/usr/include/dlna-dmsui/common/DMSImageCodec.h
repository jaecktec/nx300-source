/*
 * Samsung UPnP Framework ver 1.1
 * Copyright (c) 2008 TNR&D, Multimedia Lab, Samsung Electronics, Inc.
 * All right reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Electronics, Inc. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung Electronics.
 */

/**
 * This file manages the error code of the DLNA.
 * @name		SMPImageCodec.h
 * @author		Bastin
 * @version	$1.0$
 */


#ifndef DMSIMAGECODEC_H
#define DMSIMAGECODEC_H

#include "DMSAppString.h"

typedef enum
{
	DLNA_IMAGE_BMP,
	DLNA_IMAGE_JPEG,
	DLNA_IMAGE_PNG,
	DLNA_IMAGE_GIF
}DlnaImgCodecType;

class SMPImageCodec
{
public:
	static SMPInt ImgEncode(const DMSAppString* szInFile,const DMSAppString* szOutFile,DlnaImgCodecType nOutType, SMPUint nWidth, SMPUint nHeight );
	static SMPInt ImgBMPEncode(const DMSAppString* szInFile,const DMSAppString* szOutFile);
	static SMPInt ImgJPGEncode(const DMSAppString* szInFile,const DMSAppString* szOutFile);
	static SMPInt ImgPNGEncode(const DMSAppString* szInFile,const DMSAppString* szOutFile);
	static SMPInt ImgGIFEncode(const DMSAppString* szInFile,const DMSAppString* szOutFile);
	static SMPInt ImgBMPEncode(const DMSAppString* szInFile,const DMSAppString* szOutFile,SMPUint nWidth,SMPUint nHeight);
	static SMPInt ImgJPGEncode(const DMSAppString* szInFile,const DMSAppString* szOutFile,SMPUint nWidth,SMPUint nHeight);
	static SMPInt ImgPNGEncode(const DMSAppString* szInFile,const DMSAppString* szOutFile,SMPUint nWidth,SMPUint nHeight);
	static SMPInt ImgGIFEncode(const DMSAppString* szInFile,const DMSAppString* szOutFile,SMPUint nWidth,SMPUint nHeight);
	static SMPInt ImgResize(const DMSAppString* szInFile,const DMSAppString* szOutFile,SMPUint nWidth,SMPUint nHeight);
	static SMPInt	CreateOutFile(const DMSAppString* szOutFile, SMPUint8* szData,SMPUint32 nSize);
};

#endif // DMSIMAGECODEC_H


