/************************************************** 
 * Copyright (c) 2012 by Samsung Electronics Ltd.
 *
 * All Rights Reserved.
 * 
 * This document may not, in whole or in part, be copied, photocopied,
 * reproduced, translated, or reduced to any electronic medium or machine
 * readable form without prior written consent from Samsung Electronics.
 *
 * @file     ObjectTracking.h
 * @brief    OT Interface function
 *
 * @author   Seongmin Cho.
 * @date     2012. 11. 12
 * @history
 *   - 
*************************************************/

#include <stdio.h>
#include <stdlib.h>


#include <ADE_Image.h>
#include "OT_Typedef.h"

#if 1
typedef struct OT_INFO
{
	//! 사각형의 왼쪽 x 좌표값
    int left;
	//! 사각형의 위쪽 y 좌표값
    int top;
	//! 사각형의 오른쪽 x 좌표값
    int right;
	//! 사각형의 아래쪽 y 좌표값
    int bottom;
}OT_INFO;

#else
typedef struct RECT
{
	//! 사각형의 왼쪽 x 좌표값
    int left;
	//! 사각형의 위쪽 y 좌표값
    int top;
	//! 사각형의 오른쪽 x 좌표값
    int right;
	//! 사각형의 아래쪽 y 좌표값
    int bottom;
} RECT;

typedef struct OT_INFO
{
    RECT boundRect[MAX_OBJ_NUM];  //얼굴좌표정보
    int id[MAX_OBJ_NUM];
    int select;                     //선택 
    int cnt;                        //개수
} OT_INFO;
#endif


/**
@brief 지정좌표점(ptX/ptY)을 중심으로 20x20 사각형영역 + Segmentation 한 영역을 추출하여 추적영역으로 등록함.
@param pY_Data 입력영상
@param pCbCr_Data 입력영상
@param nWidth/nHeight 입력영상의 크기
@param nStride 영상의 stride
@param TspX/TspY 지정좌표점
@return 추적 중인 영역의 수
*/
int ObjectTracking_Segment( unsigned char* pY_Data, unsigned char* pCbCr_Data, int nWidth, int nHeight, int nStride, UINT TspX, UINT TspY );

/**
@param pY_Data 입력영상
@param pCbCr_Data 입력영상
@param nWidth 입력영상의 폭
@param nHeight 입력영상의 높이
@param nStride 영상의 stride
@param (리턴)pObjectInfo 입력영상에서 추적중인 물건의 위치(OT_INFO)
@return 현재 추적중인 물체의 수
*/
int ObjectTracking_Tracking( unsigned char* pY_Data, unsigned char* pCbCr_Data, int nWidth, int nHeight, int nStride, OT_INFO* pObjectInfo );



