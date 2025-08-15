/******************************************************************************/
/**
* <B><I>
* Copyright 2012 by DSC R&D Group, SEC, Co., LTD.,<br>
* 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyungki-Do, Korea. All rights reserved.<br>
* <br>This software is the confidential and proprietary information of SEC, Co., LTD.
*  ("Confidential Information").<br>
* You shall not disclose such Confidential Information and shall use it only in
* accordance with the terms of the license agreement you entered into with Samsung.
* <br><br></I></B>
*
* @file		ADE_TypeDef.h
* @brief		
* @author	sk.sk.kim
* @date		2012/04/18 
*******************************************************************************/
#ifndef _ADE_TYPEDEF_H_
#define _ADE_TYPEDEF_H_

typedef enum{
	eADE_YCC_420,
	eADE_YCC_422,
	eADE_YCC_444
} eADE_YCC_SAMPLING;

typedef enum{
	eADE_PLANAR,
	eADE_C_PACKED,
	eADE_YCC_PACKED
} eADE_YCC_PIXEL;

typedef enum{
	eADE_PROGRASSIVE,
	eADE_PRO_SEGMENTED,	
	eADE_INTERLACED
} eADE_YCC_SCANNING;

typedef enum{
	eADE_SrcStart,	
	eADE_SrcY0,	eADE_SrcY1,	eADE_SrcC0,	eADE_SrcC1,	
	eADE_DstStart,	
	eADE_DstY0,	eADE_DstY1,	eADE_DstC0,	eADE_DstC1,	
	eADE_Work1Start,
	eADE_Work1Y0,	eADE_Work1Y1,	eADE_Work1C0,	eADE_Work1C1,	
	eADE_Work2Start,	
	eADE_Work2Y0,	eADE_Work2Y1,	eADE_Work2C0,	eADE_Work2C1,	
	eADE_ADDRESS_TYPE_MAX
} eADE_ADDRESS_TYPE;

typedef struct {
	unsigned int width;
	unsigned int height;
	unsigned int stride;
} sADEImgSize;

typedef struct {
	unsigned int StartAddr;
	unsigned int Y0Addr;
	unsigned int Y1Addr;
	unsigned int C0Addr;
	unsigned int C1Addr;
} sADEYccAddr;

typedef struct {
	eADE_YCC_SAMPLING sampling;
	eADE_YCC_PIXEL pixel;
	eADE_YCC_SCANNING scanning;
} sADEPixelType;

/**
* @brief		System에서 영상을 전달하는데 사용하는 구조체
* @brief		COACH에서 가져온 구조체를 DRIMe에 맞게 수정
* @author	greatjp
*/
typedef struct tagSYUVINFO
{
    unsigned int uiSizeX;							    	///< Number of pixels per image line.
    unsigned int uiSizeY;								///< Number of image lines.

    unsigned int pSrcBuffer;						    	///< Address of the YUV data buffer.
    unsigned int pMidBuffer;
    unsigned int pDstBuffer;

    unsigned int SrcY0Buffer;
    unsigned int SrcY1Buffer;
    unsigned int SrcC0Buffer;
    unsigned int SrcC1Buffer;

    unsigned int MidY0Buffer;
    unsigned int MidY1Buffer;
    unsigned int MidC0Buffer;
    unsigned int MidC1Buffer;

    unsigned int DstY0Buffer;
    unsigned int DstY1Buffer;
    unsigned int DstC0Buffer;
    unsigned int DstC1Buffer;

    unsigned int uiLineJumpInBytes;					    ///< Number of bytes to jump from beginning of line N to beginning of line N+1.

} SYUVINFO, *PSYUVINFO;


#endif	// _ADE_TYPEDEF_H_
