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
* Description:  arcsoft_3d_panorama_video.h
*
*
* History
*
*-----------------------------------------------------------------------------------------------*/

#include "amcomdef.h"
#include "merror.h"
#include "asvloffscreen.h"

#ifndef ARCSOFT_3D_PANORAMA_FOR_VIDEO_H
#define ARCSOFT_3D_PANORAMA_FOR_VIDEO_H

#ifdef __cplusplus
extern "C" {
#endif

// A3PV: ArcSoft 3D Panorama for Video

#define IN
#define OUT
#define A3PV_API

// ******************** Constants ******************** //
// Error Code
#define A3PV_ERROR_BASE					0X7000
#define A3PV_ERR_TRACE_DIRECTION		(A3PV_ERROR_BASE + 1)
#define A3PV_ERR_TRACE_NO_FEATURE		(A3PV_ERROR_BASE + 2)
#define A3PV_ERR_TRACE_INTERFERENCE		(A3PV_ERROR_BASE + 3)
#define A3PV_ERR_STITCH_DIRECTION		(A3PV_ERROR_BASE + 4)
#define A3PV_ERR_NO_ENOUGH_WIDTH		(A3PV_ERROR_BASE + 5)

// Max Image Count
#define A3PV_MAX_IMAGE_COUNT            240
// *************************************************** //

// ***************** Data structures ***************** //
// STITCH_PARAM
typedef struct tag_A3PV_STITCH_PARAM
{	
	MByte*  pWorkBuffer;           //The work buffer
	MLong   lWorkBufferSize;       //Size of work buffer
	MLong	nDegree;               //The capture angle: 180 or 360
	MLong   lPreviewWidth;         //The width of preview 
	MLong   lPreviewHeight;        //The height of preview				
	MLong	lImageWidth;           //The width of input image
	MLong	lImageHeight;          //The height of input image
} A3PV_STITCH_PARAM,*P_A3PV_STITCH_PARAM;

// DIRECTION INFO
typedef struct tag_A3PV_DIRECTION_INFO
{
	MBool bUpValid; 
	MBool bDownValid; 
	MBool bLeftValid; 
	MBool bRightValid; 	
} A3PV_DIRECTION_INFO,*P_A3PV_DIRECTION_INFO;

// VERSION INFO
typedef struct tag_A3PV_VERSION
{
	MLong lMajor;            
	MLong lMinor;            
	MLong lCodebase;   
	MLong lBuild;             

	MTChar Version[20];  
	MTChar BuildDate[20]; 
	MTChar CopyRight[50];
} A3PV_VERSION,*P_A3PV_VERSION;
// *************************************************** //

// **************** Callback Functions *************** //
typedef MRESULT (*P_A3PV_FNPROGRESS)(MLong lPercent, MVoid* pUserData);
// *************************************************** // 

// ****************** API Functions ****************** //
A3PV_API MRESULT A3PV_GetVersion(OUT P_A3PV_VERSION     pVersion);

A3PV_API MRESULT A3PV_Initial(IN  P_A3PV_STITCH_PARAM   pStitchParam, 
							  OUT MHandle*              phStitch);

A3PV_API MRESULT A3PV_SelectFrames(IN  MHandle          hStitch, 
								   IN  LPASVLOFFSCREEN  pFullImageFrame,
								   IN  LPASVLOFFSCREEN  pSmallImageFrame,
								   OUT MPOINT*          pptFrameOffset, 
								   OUT MLong*           pTotalFrameCount, 
								   OUT P_A3PV_DIRECTION_INFO pDirectionInfo, 
								   OUT MLong*           plAngle);

A3PV_API MRESULT A3PV_Stitch(IN  MHandle                hStitch, 
							 OUT LPASVLOFFSCREEN        pResultImg, 
							 OUT LPASVLOFFSCREEN        pRightResultImg, 
							 IN  P_A3PV_FNPROGRESS      pfnA3PVProgress,
							 IN  MVoid*                 pUserData);

A3PV_API MRESULT A3PV_Uninitial(IN MHandle *phStitch);

// *************************************************** //

#ifdef __cplusplus
}
#endif

#endif // ARCSOFT_3D_PANORAMA_FOR_VIDEO_H

