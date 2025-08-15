/*----------------------------------------------------------------------------------------------
*
* This file is ArcSoft's property. It contains ArcSoft's trade secret, proprietary and 		
* confidential information. 
* 
* The information and code contained in this file is only for authorized ArcSoft employees 
* to design, create, modify, or review.
* 
* DO NOT DISTRIBUTE, DO NOT DUPLICATE OR TRANSMIT IN ANY FORM WITHOUT PROPER AUTHORIZATION.
* 
* If you are not an intended recipient of this file, you must not copy, distribute, modify, 
* or take any action in reliance on it. 
* 
* If you have received this file in error, please immediately notify ArcSoft and 
* permanently delete the original and any copy of any file and any printout thereof.
*
*-----------------------------------------------------------------------------------------------*/
/*
* 
*
* Description:  arcsoft_panorama_videocapture.h
*
*
* History
*
*-----------------------------------------------------------------------------------------------*/

#include "amcomdef.h"
#include "merror.h"
#include "asvloffscreen.h"

#ifndef ARCSOFT_PANORAMA_VIDEOCAPTURE_H
#define ARCSOFT_PANORAMA_VIDEOCAPTURE_H

// APVC: ArcSoft Panorama VideoCapture

#ifdef __cplusplus
extern "C" {
#endif

#define IN
#define OUT
#define APVC_API

// ******************** Constants ******************** //
	// Error Code
#define MERR_BASIC_BASE					0X0001
#define MERR_UNKNOWN					MERR_BASIC_BASE
#define MERR_INVALID_PARAM				(MERR_BASIC_BASE+1)
#define MERR_UNSUPPORTED				(MERR_BASIC_BASE+2)
#define MERR_NO_MEMORY					(MERR_BASIC_BASE+3)
#define APVC_MERR_BASE					0X7000
#define APVC_ERR_TRACE_DIRECTION		(APVC_MERR_BASE + 1)
#define APVC_ERR_TRACE_NO_FEATURE		(APVC_MERR_BASE + 2)
#define APVC_ERR_TRACE_INTERFERENCE		(APVC_MERR_BASE + 3)
#define APVC_ERR_STITCH_DIRECTION       (APVC_MERR_BASE + 4)
#define APVC_ERR_NO_ENOUGH_WIDTH		(APVC_MERR_BASE + 5)

// Max Image Count
#define APVC_MAX_IMAGE_COUNT            240
// *************************************************** //

// ***************** Data structures ***************** //
// INIT_PARAM
typedef struct tag_INIT_PARAM
{	
	MByte*  pWorkBuffer;           //The work buffer
	MLong   lWorkBufferSize;       //Size of work buffer
	MLong	nDegree;               //The capture angle: 180 or 360
	MLong   lPreviewWidth;         //The width of preview 
	MLong   lPreviewHeight;        //The height of preview				
	MLong	lImageWidth;           //The width of input image
	MLong	lImageHeight;          //The height of input image
} APVC_INIT_PARAM, *LPAPVC_INIT_PARAM;

// DIRECTION INFO
typedef struct tag_DIRECTION_INFO
{
	MBool bUpValid; 
	MBool bDownValid; 
	MBool bLeftValid; 
	MBool bRightValid; 	
} APVC_DIRECTION_INFO, *LPAPVC_DIRECTION_INFO;

// VERSION INFO
typedef struct tag_APVC_VERSION
{
	MLong lMajor;            
	MLong lMinor;            
	MLong lCodebase;   
	MLong lBuild;
	MTChar Version[20];  
	MTChar BuildDate[20];
	MTChar CopyRight[50];
} APVC_VERSION, *LPAPVC_VERSION;
// *************************************************** //

// **************** Callback Functions *************** //
typedef MRESULT (*APVC_FNPROGRESS)(MLong lPercent, MVoid* pUserData);
// *************************************************** // 

// ****************** API Functions ****************** //
APVC_API MRESULT APVC_Init(
		 IN	 LPAPVC_INIT_PARAM		pInitParam, 
		 OUT MHandle				*phEngine
);

APVC_API MRESULT APVC_SelectFrames(
		 IN	 MHandle				hEngine, 
		 IN	 LPASVLOFFSCREEN		pFullImageFrame,
		 IN	 LPASVLOFFSCREEN		pSmallImageFrame,
		 OUT MPOINT					*pptFrameOffset,
		 OUT MLong					*pSelectedFrameCount, 
		 OUT LPAPVC_DIRECTION_INFO	pDirectionInfo,
		 OUT MLong					*plAngle
);

APVC_API MRESULT APVC_Stitch(
		 IN  MHandle				hEngine, 
		 OUT LPASVLOFFSCREEN		pResImage, 
		 IN  APVC_FNPROGRESS		fnProgress
);


APVC_API MRESULT APVC_UnInit(
		 IN  MHandle				*phEngine
);

APVC_API MRESULT APVC_GetVersion(
		 OUT LPAPVC_VERSION			pVersion
);

// *************************************************** //

#ifdef __cplusplus
}
#endif

#endif // ARCSOFT_PANORAMA_VIDEOCAPTURE_H

