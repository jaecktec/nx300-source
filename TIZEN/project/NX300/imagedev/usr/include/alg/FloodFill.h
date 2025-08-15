///////////////////////////////////////////////////////////////////////////////////////
// class CFloodFill

///////////////////////////////////////////////////////////////////////////////////////
// class CFloodFill
#include "CDib_YCC.h"
#include "ImageSegment.h"

#ifndef _CFLOODFILL
#define _CFLOODFILL

typedef struct tag_CFloodFill
{
//	CFloodFill
	CDibYCC422 *m_pOrgYCC;	// 이 영상은 기본적으로 주어지는 것으로 이 Class에서는 Access할 뿐, release하지 않는다.
	CDibYCC420 *m_pOrgYCC420;	//	YCC420드림을 위한 저장소로 422과 420중 언제나 하나만 쓰임.
	CDibY *m_pMaskY;		// Masking Dib

    int m_ShowMode;

//	CFloodFillColor
	int m_Y;			// Pivot Color (YCC)
	int m_Cb;
	int m_Cr;

    int m_Threshold;    // threshold
} CFloodFill;

void SetOriginalImage(CFloodFill *pFF, unsigned char *pDibYCC, int nWidth, int nHeight, int nLineStep);
void SetOriginalImageYCC420(CFloodFill *pFF, unsigned char *pY, unsigned char *pCbCr, int nWidth, int nHeight, int nLineStep);
void SetMaskDibYCC(CFloodFill *pFF, CDibY *pDibY);
void SetMaskDibYCC420(CFloodFill *pFF, CDibY *pDibY);
void PaintY(CFloodFill *pFF, int x, int y);

///////////////////////////////////////////////////////////////////////////////////////
// class CFloodFillColor
void CFFColor_SetThreshold(CFloodFill *pFF, int threshold);

void CFFColor_FloodFill(CFloodFill *pFF, OT_POINT pt, int threshold, bool bInverse);
void CFFColor_RunFloodFillYCC(CFloodFill *pFF, OT_POINT pt, bool bInverse);
void CFFColor_SetPivotColorYCC(CFloodFill *pFF, OT_POINT pt);
bool CFFColor_CheckDistanceYCC(CFloodFill *pFF, OT_POINT pt);

void CFFColor_FloodFillYCC420(CFloodFill *pFF, OT_POINT pt, int threshold, bool bInverse);
void CFFColor_RunFloodFillYCC420(CFloodFill *pFF, OT_POINT pt, bool bInverse);
void CFFColor_SetPivotColorYCC420(CFloodFill *pFF, OT_POINT pt);
bool CFFColor_CheckDistanceYCC420(CFloodFill *pFF, OT_POINT pt);

#endif
