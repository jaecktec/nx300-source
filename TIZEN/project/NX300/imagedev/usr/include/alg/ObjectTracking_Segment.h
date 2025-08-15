/************************************************** 
 * Copyright (c) 2012 by Samsung Electronics Ltd.
 *
 * All Rights Reserved.
 * 
 * This document may not, in whole or in part, be copied, photocopied,
 * reproduced, translated, or reduced to any electronic medium or machine
 * readable form without prior written consent from Samsung Electronics.
 *
 * @file     ObjectTracking_Segment.h
 * @brief    OT Interface function
 *
 * @author   Seongmin Cho.
 * @date     2012. 11. 12
 * @history
 *   - 
*************************************************/
#ifndef OT_SEGMENT_H
#define OT_SEGMENT_H
/** 
@file	ObjectTracking_Segment.h
@date	2012-04-02
@author	윤우한(yochin@etri.re.kr), 이재연(leejy@etri.re.kr)
@brief	컬러기반 물체추적 프로그램의 헤더파일
*/

#define ONCAMERA

#include "OT_Typedef.h"
#include <time.h>
#if 0
#include "conio.h"
#endif

//	파라미터
//! 최대 추적가능한 얼굴의 수
#define MAX_OBJ_NUM 1

//	간단한 수학 함수.
//! 절대값을 구하는 함수
#define MYABS(X)	((X)>0?(X):(-(X)))	
//! 둘 중, 더 작은 값을 구하는 함수
#define MYMIN(X, Y)	((X)<(Y)?(X):(Y))
//! 둘 중, 더 큰 값을 구하는 함수
#define MYMAX(X, Y)	((X)>(Y)?(X):(Y))

//////////////////////////////////////////////////////////////////////////////////////////////////
// ETRI의 Color Tracking 모듈의 인터페이스.
/**
@brief 지정좌표점(ptX/ptY)을 중심으로 20x20 사각형영역 + Segmentation 한 영역을 추출하여 추적영역으로 등록함.
@param pYCC_Data 입력영상(YCC_Zoran일 때 사용).
@param pY_Data 입력영상(YCC420_드림일 때 사용).
@param pCbCr_Data 입력영상(YCC420_드림일 때 사용).
@param nWidth/nHeight 입력영상의 크기
@param nStride 영상의 stride(YCC420_드림일 때 사용).
@param ptX/ptY 지정좌표점
@return 추적 중인 영역의 수
*/
int SDIC_ObjTrackBgnSegment(unsigned char* pYCC_Data, unsigned char* pY_Data, unsigned char* pCbCr_Data, int nWidth, int nHeight, int nStride, int ptX, int ptY);

/**
@param pYCC_Data 입력영상(YCC_Zoran일 때 사용).
@param pY_Data 입력영상(YCC420_드림일 때 사용).
@param pCbCr_Data 입력영상(YCC420_드림일 때 사용).
@param nWidth 입력영상의 폭
@param nHeight 입력영상의 높이
@param nStride 영상의 stride(YCC420_드림일 때 사용).
@param nTH_LostCount 연속 몇번을 놓칠 경우, ST_LOST인지 기준.
@param (리턴)pObjectInfo 입력영상에서 추적중인 물건의 위치(OT_RECT type)
@param (리턴)pnObject 현재 추적중인 물체의 수
@return 현재 추적중인 물체의 수
@brief (nWidth x nHeight)크기의 영상 pYCC_In에서 기존 추적 정보를 이용하여 (nTH_LostCount횟수 연속으로 잃어버리지 않는 한) 추적 후, 결과를 얼굴정보 pFdInfo로 반환함.
*/
int SDIC_ObjTracking(unsigned char* pYCC_Data, unsigned char* pY_Data, unsigned char* pCbCr_Data, int nWidth, int nHeight, int nStride, OT_RECT* pObjectInfo, int* pnObject, int nTH_LostCount);


//////////////////////////////////////////////////////////////////////////////////////////////////
// CMeanShiftTracker : ETRI의 Color Tracking 모듈

//! Histogram의 해상도를 결정하는 부분(YCC에서 CbCr의 Bin의 개수를 결정)
#define BIN_YCC			32
//! BIN_YCC에 따라 결정되는 부분으로 BIN_YCC = 2^(8-SHIFT_YCC)임.
#define SHIFT_YCC		3

//! Histogram의 해상도를 결정하는 부분(YCC에서 Y의 Bin의 개수를 결정)
#define BIN_Y			16		//	1//	4//	8//	16//  32
//! BIN_Y에 따라 결정되는 부분으로 BIN_Y = 2^(8-SHIFT_Y)임.
#define SHIFT_Y			4		//	8//	6//	5//	4//   3	에서 변경이유는, FD의 결과로 카메라 자체에서 WhiteBalance를 조절함. 결국 Intensity(B/W)에 Robust하게 만들어야해서 Bin을 크게 늘림.

//! MeanShift 추적기의 추적 상태값
enum ST_TRACKMODE {
		//! 추적모드 중 하나로 현재 대상을 추적중임을 의미
		ST_TRACKING,
		//! 추적모드 중 하나로 현재 추적대상 사라졌음을 의미
		ST_TEMPLOST
};

/** 
@brief MeanShift추적기 구조체
*/
typedef struct CMeanShiftTracker
{	
        //! 추적하는 영역 (실제 추적이 이루어지는 영역)
        OT_RECT m_TrackRect; 
        //! 보여주는 영역 (추적하는 영역의 변화가 큰 경우만, update함)
        OT_RECT m_ShowingRect; 

        // ! 이전 frame 추적 영역
        OT_RECT m_PrevTrackRect; 

	//! 추적하는 사각형의 width
        int m_TrackWidth; 
	//! 추적하는 사각형의 height
        int m_TrackHeight; 

	//! 검색영역의 width, MeanShift직전에 결정됨.
	int m_SearchWidth; 
	//! 검생영역의 height, MeanShift직전에 결정됨.
	int m_SearchHeight;	
	
	//! 처음 등록될 시점의 score
	int m_nEnrollScore;
	//! 현재 추적영역에서 만족의 기준(TH)이 되는 픽셀밝기값
	int m_nFilledThreshold;
	//! 현재 추적영역의 score
	int m_nTrackScore; 
	//! 현재 추적영역의 만족(>TH)된 픽셀의 수
	int m_nFilledPixelRates;
	
	//! 기존 사각형의 위치가 새로 업데이트되었는지의 여부
	bool m_bUpdated; 
	//! 연속으로 놓친(lost) 횟수.
	int m_nLostCount; 
	//!	연속으로 다시 살아날(TEMPLOST->TRACKING) 횟수.
	int m_nRevivalCount;	
	//!	ST_TRACKING, ST_TEMPLOST
	int m_nStatus;	
        //! lost time check
	long  LostTime;	
	//! 개별 추적기의 히스토그램 모델.
	int m_ModelHistogram[BIN_YCC][BIN_YCC][BIN_Y]; 
} CMeanShiftTracker;

//	추적 내부함수들
/**
@brief 입력영상(pYCC_In)에서 주어진 영역(rect)의 histogram을 얻는 함수.
@param pYCC_In 입력영상의 버퍼(YCC_Zoran에서 사용)
@param pY_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param pCbCr_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param nWidth/nHeight 입력영상의 크기
@param nStride 입력영상에서 stride의 크기(YCC420_드림에서 사용)
@param rect 히스토그램을 얻고자하는 영역
@param hist 얻어진 히스토그램을 저장할 버퍼
*/
void GetHistogram_YCC422BUNCH_Obj(unsigned char *pYCC_In, unsigned char *pY_In, unsigned char *pCbCr_In, int nWidth, int nHeight, int nStride, OT_RECT rect, int hist[BIN_YCC][BIN_YCC][BIN_Y]);

/**
@brief 입력영상(pYCC_In)에서 전체의 histogram을 얻어 이를 ModelHistogram에 세팅하는 함수.
@param ModelHistogram 히스토그램을 저장할 버퍼
@param pYCC_In 입력영상의 버퍼(YCC_Zoran에서 사용)
@param pY_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param pCbCr_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param nWidth/nHeight 입력영상의 크기
@param nStride 입력영상에서 stride의 크기(YCC420_드림에서 사용)
*/	
void SetModel_YCC422BUNCH_Obj(int ModelHistogram[BIN_YCC][BIN_YCC][BIN_Y], unsigned char *pYCC_In, unsigned char *pY_In, unsigned char *pCbCr_In, int nWidth, int nHeight, int nStride);

/**
@brief 입력영상(pYCC_In)에서 주어진 영역(rect)의 histogram을 얻어 이를 ModelHistogram에 세팅하는 함수.
@param ModelHistogram 히스토그램을 저장할 버퍼
@param pYCC_In 입력영상의 버퍼(YCC_Zoran에서 사용)
@param pY_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param pCbCr_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param nWidth/nHeight 입력영상의 크기
@param nStride 입력영상에서 stride의 크기(YCC420_드림에서 사용)
@param rect 히스토그램을 얻을 영역(rect)
*/
void SetModelRect_YCC422BUNCH_Obj(int ModelHistogram[BIN_YCC][BIN_YCC][BIN_Y], unsigned char *pYCC_In, unsigned char *pY_In, unsigned char *pCbCr_In, int nWidth, int nHeight, int nStride, OT_RECT rect);

/**
@brief 입력된 histogram 모델(ModelHistogram)을 이용하여 입력영상(pYCC_Data)를 Backprojection결과로 바꿈(pRes).
@param ModelHistogram 히스토그램 모델
@param pYCC_Data 입력영상의 버퍼(YCC_Zoran에서 사용)
@param pY_Data 입력영상의 버퍼(YCC420_드림에서 사용)
@param pCbCr_Data 입력영상의 버퍼(YCC420_드림에서 사용)
@param nWidth/nHeight 입력영상의 크기
@param nStride 입력영상에서 stride의 크기(YCC420_드림에서 사용)
@param pRes 히스토그램 백프로젝션의 결과영상
@param rtROI Backprojection을 수행할 ROI영역
*/
void GetBackProjectionImage_YCC422BUNCH_Obj(int ModelHistogram[BIN_YCC][BIN_YCC][BIN_Y], unsigned char *pYCC_Data, unsigned char *pY_Data, unsigned char *pCbCr_Data, int nWidth, int nHeight, int nStride, unsigned char *pRes, OT_RECT rtROI);

/**
@brief 물체의 개수(nOT) 만큼의 MeanShift 추적기를 이용하여, nWidth x nHeight 크기의 pYCC_Data의 이미지에서 추적을 수행.
@param mst 현재 추적 영역
@param pYCC_Data 입력영상의 버퍼(YCC_Zoran에서 사용)
@param pY_Data 입력영상의 버퍼(YCC420_드림에서 사용)
@param pCbCr_Data 입력영상의 버퍼(YCC420_드림에서 사용)
@param nWidth 입력영상의 폭
@param nHeight 입력영상의 높이
@param nStride 입력영상에서 stride의 크기(YCC420_드림에서 사용)
@param nOT 추적중인 물체의 수
@param threshold MeanShift알고리즘에서 종료조건(수렴의 기준이 되는 픽셀변화량)
@param nTH_LostCount 추적대상을 ST_TRACKING에서 ST_TEMPLOST로 상태를 바꾸는 기준(연속으로 놓친 횟수)
@return 조정된 영역
*/
int Track_YCC422BUNCH_Obj(CMeanShiftTracker *mst, unsigned char *pYCC_Data, unsigned char *pY_Data, unsigned char *pCbCr_Data, int nWidth, int nHeight, int nStride, int nOT, int threshold, int nTH_LostCount);

/**
@brief 입력영상(pYCC_In)에서 주어진 영역(rect) && 마스킹 영역(mask)의 histogram을 얻는 함수.
@param pYCC_In 입력영상의 버퍼(YCC_Zoran에서 사용)
@param pY_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param pCbCr_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param nWidth/nHeight 입력영상의 크기
@param nStride 입력영상에서 stride의 크기(YCC420_드림에서 사용)
@param rect 히스토그램을 얻고자 하는 영역
@param hist 얻어진 히스토그램을 저장할 버퍼
@param pMask 히스토그램을 얻고자하는 마스킹 영역(=255)
*/
void GetMaskedHistogram_YCC422BUNCH(unsigned char *pYCC_In, unsigned char *pY_In, unsigned char *pCbCr_In, int nWidth, int nHeight, int nStride, OT_RECT rect, int hist[BIN_YCC][BIN_YCC][BIN_Y], unsigned char *pMask);

/**
@brief 입력영상(pYCC_In)에서 주어진 영역(rect) && 마스킹 영역(mask)의 histogram을 얻어 이를 ModelHistogram에 세팅하는 함수.
@param ModelHistogram 히스토그램을 저장할 버퍼
@param pYCC_In 입력영상의 버퍼(YCC_Zoran에서 사용)
@param pY_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param pCbCr_In 입력영상의 버퍼(YCC420_드림에서 사용)
@param nWidth/nHeight 입력영상의 크기
@param nStride 입력영상에서 stride의 크기(YCC420_드림에서 사용)
@param rect 히스토그램을 얻을 영역(rect)
@param pMask 히스토그램을 얻을 마스킹된 영역(=255)
*/
void SetModelMaskedRect_YCC422BUNCH_Obj(int ModelHistogram[BIN_YCC][BIN_YCC][BIN_Y], unsigned char *pYCC_In, unsigned char *pY_In, unsigned char *pCbCr_In, int nWidth, int nHeight, int nStride, OT_RECT rect, unsigned char* pMask);

/**
@brief Histogram backprojection을 이용하여 주어진 영역(rect)내의 무게중심을 구하는 함수.
@param pHistBP 히스토그램 백프로젝션 이미지 버퍼
@param nWidth/nHeight 히스토그램 백프로젝션 이미지의 크기
@param rect 무게중심을 구할 시작 위치
@param pWx/pWy 최종적으로 구해진 무게중심점.
@return 무게중심점에서 얻어진 score
*/
int GetWeightCenter_Obj(unsigned char *pHistBP, int nWidth, int nHeight, OT_RECT rect, int *pWx, int *pWy);

/**
@brief Histogram Backprojection 결과(pHistBP)를 바탕으로 MeanShift 모델(mst)의 추적을 조건(threshold)이 될때까지 수행함. 추적결과영역(OT_RECT)과 결과 score(pDensity)를 반환.
@param mst 추적을 하고자하는 MeanShift 추적기
@param pHistBP 히스토그램 백프로젝션 이미지
@param nWidth/nHeight pHistBP의 크기
@param pDensity 추적결과 최종스코어
@param threshold MeanShift 추적의 종료조건(픽셀이하로 움직일 경우 종료함)
@return MeanShift 결과사각형영역
*/
OT_RECT MeanShift_Obj(CMeanShiftTracker *mst, unsigned char *pHistBP, int nWidth, int nHeight, int *pDensity, int threshold);

/**
@brief MeanShift 추적기(mst)에 추적하고자하는 영역(rect)을 설정하는 함수.
@param mst 갱신할 MeanShift 추적기 구조체
@param rect 갱신할 영역의 위치정보
*/
void SetTrackRect_Obj(CMeanShiftTracker *mst, OT_RECT rect);

//OT_RECT GetSize(unsigned char *pHistBP, int nWidth, int nHeight, OT_RECT rtFace, int avgScore);
/**
@brief 주어진 추적영역(rtObj)의 한 방향으로(Vertical or Horizontal) 적절한 크기를 찾음
@param pHistBP 히스토그램 백프로젝션 이미지
@param nWidth/nHeight 히스토그램 백프로젝션 이미지의 크기
@param rtObj 추적영역
@param TH_Score 사각형 크기조절의 기준이되는 점수값
@param Vertical_ON 세로방향으로 크기조절을 할 것인가의 여부(T/F)
@param Horizontal_ON 가로방향으로 크기조절을 할 것인가의 여부(T/F)
@return 변경된 사각형
*/
OT_RECT GetSizeVH(unsigned char *pHistBP, int nWidth, int nHeight, OT_RECT rtObj, int TH_Score, bool Vertical_ON, bool Horizontal_ON);

/**
@brief 겹침여부를 판단하여 그 영역을 겹치지 않도록 조정하는 함수.
@param pMST MeanShift 추적기 구조체
*/
void CheckOverlap_Obj(CMeanShiftTracker *pMST);

/**
@brief 영역(rtObj)내에서 TH이상의 값을 가진 픽셀수를 계산하는 함수.
@param pHistBP 히스토그램 백프로젝션 이미지
@param nWidth/nHeight 히스토그램 백프로젝션 이미지의 크기
@param rtObj 추적영역의 위치
@param TH 픽셀수를 셀 때, 기준이 되는 값
@return 기준을 만족시키는 픽셀의 수.
*/
int GetFilledPixels_Obj(unsigned char *pHistBP, int nWidth, int nHeight, OT_RECT rtObj, int TH);

/**
@brief 영역(rtObj)내에서 TH이상의 값을 가진 픽셀의 비율을 계산하는 함수.
@param pHistBP 히스토그램 백프로젝션 이미지
@param nWidth/nHeight 히스토그램 백프로젝션 이미지의 크기
@param rtObj 추적영역의 위치
@param TH 픽셀수를 셀 때, 기준이 되는 값
@return 기준을 만족시키는 픽셀의 비율(%).
*/
int GetFilledRates_Obj(unsigned char *pHistBP, int nWidth, int nHeight, OT_RECT rtObj, int TH);

/**
@brief MeanShift 추적기(pMST)의 추적결과와 histogram backprojection 영상(pHistBP)을 이용하여 적절한 크기를 결정함.
@param pMST MeanShift추적기 구조체
@param pHistBP 히스토그램백프로젝션 이미지
@param nWidth/nHeight 히스토그램백프로젝션 이미지의 크기
*/
void GetObjectSize_Obj(CMeanShiftTracker *pMST, unsigned char *pHistBP, int nWidth, int nHeight);

/**
@brief 물체가 사라졌는지 여부를 확인
@param pMST MeanShift추적기 구조체
@param pHistBP 히스토그램 백프로젝션 이미지
@param nWidth/nHeight 히스토그램 백프로젝션 이미지의 크기
@param nTH_LostCount 추적을 중단시킬 기준이 되는 횟수(이 횟수 이상 놓치면 추적을 중단하고 ST_TEMPLOST 상태가 됨).
*/
void CheckLostObject_Obj(CMeanShiftTracker *pMST, unsigned char *pHistBP, int nWidth, int nHeight, int nTH_LostCount);

/**
@brief Tracker의 score를 보고 추적영역의 Lost여부를 판단하는 함수.
@param TrackScore 추적영역의 추적평균점수(히스토그램 백프로젝션의 평균점수)
@param nFilledPixelRates 추적영역의 기준을 만족하는 픽셀의 비율
*/
bool CheckLostTracking_Obj(int TrackScore, int nFilledPixelRates);

/**
@brief 후보영역의 score를 보고 영역이 다시 추적을 하기에 적합한지 판단하는 함수.
@param TrackScore 추적영역의 추적평균점수(히스토그램 백프로젝션의 평균점수)
@param nFilledPixelRates 추적영역의 기준을 만족하는 픽셀의 비율
*/
bool  CheckValidCandidate_Obj(int TrackScore, int nFilledPixelRates);

/**
@brief 주어진 MeanShift 모델을 서로 바꾸는(Swap) 함수.
@param pMSTs 바꾸고자 하는 MeanShift 첫번째 모델
@param pMSTd 바꾸고자 하는 MeanShift 두번째 모델
*/
void SwapMST_Obj(CMeanShiftTracker *pMSTs, CMeanShiftTracker *pMSTd);

/**
@brief (nWidth x nHeight)크기의 영상 pYCC_In에서 물체의 위치정보(l/t/r/b) + Masking정보(pMask)를 받아서 추적 영역을 설정.
@param pYCC_Data 입력영상의 버퍼(YCC_Zoran에서 사용)
@param pY_Data 입력영상의 버퍼(YCC420_드림에서 사용)
@param pCbCr_Data 입력영상의 버퍼(YCC420_드림에서 사용)
@param nWidth/nHeight 입력영상의 크기(Width/Height)
@param nStride 입력영상에서 stride의 크기(YCC420_드림에서 사용)
@param left/top/right/bottom 물체의 위치정보(l/t/r/b)
@param pMask 물체부분만 255로 표현한 마스크(Segmentation으로 얻어짐)
@return int 추적중인 영역의 수
@remarks 물체의 위치정보는 Masking 영역(255로 표현)을 포함하는 가장 작은 사각형(꽉찬)을 표시해줌.
*/
int SDIC_ObjTrackBgnMasking(unsigned char* pYCC_Data, unsigned char *pY_Data, unsigned char *pCbCr_Data, int nWidth, int nHeight, int nStride, int left, int top, int right, int bottom, unsigned char *pMask);

/** 
@brief 영역 A(기존)와 영역 B(신규)가 겹치는지 여부를 알려주는 함수.
@param rtA 영역 A(기존)
@param rtB 영역 B(신규)
@return BOOL 겹치는지 여부(true: 겹침, false:겹치지않음)
*/
bool IsIntersection_Obj(OT_RECT rtA, OT_RECT rtB);

/**
@brief FDRECT 구조체에서 OT_RECT 구조체형 사각형영역만을 뽑아주는 함수.
@param rtFace FDRECT형 구조체
@return OT_RECT 추출된 사각형 구조체
*/
//OT_RECT ExtractRECTfromFDRECT_Obj(FDRECT rtFace);

/**	
@brief 현재 사각형(rt)이 크기(W/H)에 있어 유효한 사각형(MIN_WH < W/H < MAX_WH)이 되도록 크기를 조정함.
@param rt 입력 사각형
@return 크기가 조정된 사각형
*/
OT_RECT ResizeValidRectSize(OT_RECT rt);

/**
@brief 현재 사각형(l/t/r/b)이 크기(W/H)에 있어 유효한 사각형(MIN_WH < W/H < MAX_WH)이 되도록 크기를 조정함. 단, 그 중심은 (ptX, ptY)이어야 함.
@param left (input/return) 사각형의 왼쪽 변의 위치.
@param top (input/return) 사각형의 위쪽 변의 위치.
@param right (input/return) 사각형의 오른쪽 변의 위치.
@param bottom (input/return) 사각형의 아랫쪽 변의 위치.
@param ptX 센터 포인트 x
@param ptY 센터 포인트 y
@remarks param이 입력이자 반환형으로 같이 쓰임.
*/
void ResizeValidRectSize_ltrb(int *left, int *top, int *right, int *bottom, int ptX, int ptY);

/**
@brief 새로운 물체위치(left/top/right/bottom)를 추적 위치(pMST->m_TrackRect)와 비교(겹침여부조사)하여 Update할지, Add할지, replace할지 결정함.
@param left/top/right/bottom 새로운 물체의 위치
@param pMST MeanShift 추적기
@return 최종 추적 대상의 수(MeanShift 추적기의 수)
@remarks	겹침영역을 조사 -> 겹치면 Update/겹치지 않으면 #>MAX_NUM인지 체크 -> 추적 수가 MAX를 넘으면 가까운 영역을 replace/아니면 추가함.
*/
int AddObject2Tracker_Obj(int left, int top, int right, int bottom, CMeanShiftTracker *pMST);

/**
@brief 현재 추적 영역(rtTarget)이 이미지의 프레임 밖으로 벗어나지 않도록 조정.
@param rtTarget 현재 추적 영역
@param nWidth 입력영상의 폭
@param nHeight 입력영상의 높이
@return 조정된 영역
*/
OT_RECT MoveNoOutofImage_Obj(OT_RECT rtTarget, int nWidth, int nHeight);

/**
@brief 입력사각형 영역(rtObj)이 유효한(scene내에 존재 & 너무 작거나 크지않은) 영역인지 판단.
@param nWidth/nHeight 이미지의 크기
@param rtObj 입력사각형 영역
@return 유효여부를 반환(T:유효함, F:유효하지 않음)
*/
bool ValidRectangle_Obj(int nWidth, int nHeight, OT_RECT rtObj);

void TempFunc(unsigned char* pYCC_Data, int nWidth, int nHeight, int x, int y);


#endif // OT_SEGMENT_H


