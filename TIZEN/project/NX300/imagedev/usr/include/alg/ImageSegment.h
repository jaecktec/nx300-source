/**
@file ImageSegment.h
@date 2012-07-19
@author 윤우한(yochin@etri.re.kr), 이재연(leejy@etri.re.kr)
@brief 물체추적을 위한 Image Segmentation 관련된 헤더파일
*/

#ifndef _IMAGESEGMENT_H
#define _IMAGESEGMENT_H

//	Option Setting
unsigned char* SDICIS_SetDibandSegmentYCC422(unsigned char* pYCC, int nWidth, int nHeight, int nLineStep, int ptX, int ptY, int *l, int *t, int *r, int *b);
										//	Object Tracking 초기화를 위한 특별한 함수(YCC422_zoran용).
unsigned char* SDICIS_SetDibandSegmentYCC420(unsigned char* pY, unsigned char* pCbCr, int nWidth, int nHeight, int nLineStep, int ptX, int ptY, int *l, int *t, int *r, int *b);
										//	Object Tracking 초기화를 위한 특별한 함수(YCC420_드림용).

#endif
