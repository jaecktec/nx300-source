/////////////////////////////////////////////////////////////////////////
// CDib class : bitmap image manipulation
//.......................................................................
// 2004/05/15, Intelligent Robot Research Division, ETRI
// 2012/02/21, Modified for SDIC
/////////////////////////////////////////////////////////////////////////

#ifndef _CDIB_YCC_H_
#define _CDIB_YCC_H_

#include "BaseK.h"	// for Linux

#define WIDTHBYTES(bits)        (((bits) + 31) / 32 * 4)
#define TYPE_BITMAP             ((WORD) ('M' << 8) | 'B')

/////////////////////////////////////////////////////////////////////////
// CDibYCC422
typedef struct tag_CDibYCC422 {
	unsigned char *m_pImage;
	int m_nWidth;
	int m_nHeight;
	int m_nLineStep;
} CDibYCC422;

CDibYCC422* CDibYCC_newCDibYCC422withImage(unsigned char* pImage, int nWidth, int nHeight, int nLineStep);
CDibYCC422* CDibYCC_newCDibYCC422(int nWidth, int nHeight, int nLineStep);
void CDibYCC_delCDibYCC422(CDibYCC422* pDibYCC);
void CDibYCC_Initialize(CDibYCC422* pDibYCC, unsigned char* pImage, int nWidth, int nHeight, int nLineStep);
unsigned char* CDibYCC_CopyCDibCore(CDibYCC422* pDibYCC);
unsigned char* CDibYCC_GetYPointer(CDibYCC422* pDibYCC, int x, int y);
unsigned char* CDibYCC_GetYPointerExt(int x, int y, unsigned char* pImage, int nLineStep);
unsigned char* CDibYCC_GetCbPointer(CDibYCC422* pDibYCC, int x, int y);
unsigned char* CDibYCC_GetCbPointerExt(int x, int y, unsigned char* pImage, int nLineStep);
//	Cr은 Cb+2이기 때문에 별도로 만들지 않음.

void CDibYCC_Inverse(CDibYCC422* pDibYCC);	//	Y만 바꿈.
CDibYCC422* CDibYCC_CopyCDibYCC(CDibYCC422* pDibYCC);
void CDibYCC_ResetContents(CDibYCC422* pDibYCC);
CDibYCC422* CDibYCC_ClipCDibRect(CDibYCC422* pDibYCC, OT_RECT *rt);
CDibYCC422* CDibYCC_ClipCDib(CDibYCC422* pDibYCC, int *left, int *top, int *right, int *bottom);

/////////////////////////////////////////////////////////////////////////
// CDibYCC420
typedef struct tag_CDibYCC420 {
	unsigned char *m_pY;
	unsigned char *m_pCbCr;
	int m_nWidth;
	int m_nHeight;
	int m_nLineStep;
} CDibYCC420;

CDibYCC420* CDibYCC420_newCDibYCC420withImage(unsigned char* pY, unsigned char* pCbCr, int nWidth, int nHeight, int nLineStep);
CDibYCC420* CDibYCC420_newCDibYCC420(int nWidth, int nHeight, int nLineStep);
void CDibYCC420_delCDibYCC420(CDibYCC420* pDibYCC);
void CDibYCC420_Initialize(CDibYCC420* pDibYCC, unsigned char* pY, unsigned char* pCbCr, int nWidth, int nHeight, int nLineStep);
//unsigned char* CDibYCC420_CopyCDibCore(CDibYCC420* pDibYCC);
unsigned char* CDibYCC420_GetYPointer(CDibYCC420* pDibYCC, int x, int y);
unsigned char* CDibYCC420_GetYPointerExt(int x, int y, unsigned char* pY, unsigned char* pCbCr, int nLineStep);
unsigned char* CDibYCC420_GetCbPointer(CDibYCC420* pDibYCC, int x, int y);
unsigned char* CDibYCC420_GetCbPointerExt(int x, int y, unsigned char* pY, unsigned char* pCbCr, int nLineStep);
//	Cr은 Cb+2이기 때문에 별도로 만들지 않음.

void CDibYCC420_Inverse(CDibYCC420* pDibYCC);	//	Y만 바꿈.
CDibYCC420* CDibYCC420_CopyCDibYCC(CDibYCC420* pDibYCC);
void CDibYCC420_ResetContents(CDibYCC420* pDibYCC);
CDibYCC420* CDibYCC420_ClipCDibRect(CDibYCC420* pDibYCC, OT_RECT *rt);
CDibYCC420* CDibYCC420_ClipCDib(CDibYCC420* pDibYCC, int *left, int *top, int *right, int *bottom);


/////////////////////////////////////////////////////////////////////////
// CDibY
typedef struct tag_CDibY {
	unsigned char *m_pImage;
	int m_nWidth, m_nHeight, m_nLineStep;
} CDibY;

CDibY* CDibY_newCDibYNaive();
CDibY* CDibY_newCDibYwithImage(unsigned char* pImage, int nWidth, int nHeight, int nLineStep);
CDibY* CDibY_newCDibY(int nWidth, int nHeight, int nLineStep);
void CDibY_delCDibY(CDibY *pDibY);
void CDibY_Initialize(CDibY *pDibY, unsigned char* pImage, int nWidth, int nHeight, int nLineStep);
unsigned char* CDibY_CopyCDibCore(CDibY *pDibY);
unsigned char* CDibY_ConvertYCCCore(CDibY *pDibY);
unsigned char* CDibY_GetYPointer(CDibY *pDibY, int x, int y);
unsigned char* CDibY_GetYPointerExt(int x, int y, unsigned char* pImage, int nLineStep);

void CDibY_Inverse(CDibY *pDibY);	//	Y만 바꿈.
CDibY* CDibY_CopyCDibY(CDibY *pDibY);
void CDibY_ResetContents(CDibY *pDibY);

/////////////////////////////////////////////////////////////////////////
//	CPoint
struct tag_CPointNode;
typedef struct tag_CPointNode
{
	OT_POINT pt;

	struct tag_CPointNode* pNextNode;
} CPointNode;

/////////////////////////////////////////////////////////////////////////
//	CPointArray
typedef struct tag_CPointArray
{
	int nSize;

	CPointNode* pNextNode;
	CPointNode* pFinalNode;

} CPointArray;

void CPointArray_RemoveAll(CPointArray* pArr);
void delCPointArray(CPointArray* pArr);
void CPointArray_Initialize(CPointArray* pArr);
CPointArray* newCPointArray();
void CPointArray_Add(CPointArray* pArr, OT_POINT pt);
OT_POINT CPointArray_TakeFirst(CPointArray* pArr);
OT_POINT CPointArray_GetAt(CPointArray* pArr, int idx);
void CPointArray_Append(CPointArray* pDest, CPointArray* pAppend);

OT_RECT AndRect(OT_RECT rtA, OT_RECT rtB);

typedef struct tag_CIntArray {
#define CINTARRAY_MAX	3000

	int pContents[CINTARRAY_MAX];
	int nSize;
} CIntArray;

#endif //CDIB_YCC
