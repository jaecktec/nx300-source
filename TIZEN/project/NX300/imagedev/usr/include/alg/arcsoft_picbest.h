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
*-------------------------------------------------------------------------------------------------*/

#ifndef __ARCSOFT_PIC_BEST__
#define __ARCSOFT_PIC_BEST__

#ifdef __cplusplus
extern "C" {
#endif
	
#include "amcomdef.h"
#include "asvloffscreen.h"
#include "merror.h"

/* Define error code based merror.h */
#define APICBEST_ERR_NO_FACE						(MERR_BASIC_BASE + 20)
#define APICBEST_ERR_LARGE_CAMERA_SHIFT				(MERR_BASIC_BASE + 21)
#define APICBEST_ERR_LARGE_BODY_MOVE				(MERR_BASIC_BASE + 22)
#define APICBEST_ERR_LIGHT_CHANGE					(MERR_BASIC_BASE + 23)


#define APICBEST_FOC_0			0x1		/* 0 degree */
#define APICBEST_FOC_90			0x2		/* 90 degree */
#define APICBEST_FOC_270		0x3		/* 270 degree */
#define APICBEST_FOC_180        0x4      /* 180 degree */
#define APICBEST_FOC_30			0x5		/* 30 degree*/
#define APICBEST_FOC_60			0x6		/* 60 degree*/
#define APICBEST_FOC_120		0x7		/* 120 degree*/
#define APICBEST_FOC_150		0x8		/* 150 degree*/
#define APICBEST_FOC_210		0x9		/* 210 degree*/
#define APICBEST_FOC_240		0xa		/* 240 degree*/
#define APICBEST_FOC_300		0xb		/* 300 degree*/
#define APICBEST_FOC_330		0xc		/* 330 degree*/

//AAP: ArcSoft Pic Best

#define PIC_BEST_API
#ifndef IN
#define IN
#endif

#ifndef OUT
#define OUT
#endif

/*-------------- Basic Data type ---------------*/

/*************************************************************************************************
* Function name : PROGRESS_PICBEST
* Description	: Call back function for updating the progress 
**************************************************************************************************/
typedef MRESULT (*PICBEST_PROGRESS)(
			MInt32 lPercent,       // The percentage of the current operation
			MVoid *pUserData       // Caller-defined data
			);

/*-------------- Basic Structure ---------------*/
typedef struct 
{
	MByte*				pwork_buffer;		///< Work buffer for the engine      
	MInt32				size_buffer;		///< The size of the work buffer
	PICBEST_PROGRESS	pprogress_func;		///< Call back function for updating the progress
	MVoid*				puser_data;         ///< Caller-defined data of pProgFunc
}APICBEST_RAMETERS, *LPAPICBEST_RAMETERS;

typedef struct 
{
	MLong lCodebase;					///< Codebase version number 
	MLong lMajor;						///< major version number 
	MLong lMinor;						///< minor version number
	MLong lBuild;						///< Build version number, increasable only
	MTChar Version[20];					///< version in string form
	MTChar BuildDate[20];				///< latest build Date
	MTChar CopyRight[50];				///< copyright 
} APICBEST_VERSION;


typedef struct _tag_APICBEST_IMAGEARRAYINFO  
{
	LPASVLOFFSCREEN*	pImg;						///< full resolution image array
	LPASVLOFFSCREEN*	pThumbnailImg;				///< Thumbnail image array(optional) corresponding to whole image
	MInt32				nRatio;                     ///< Ratio of full-resolution image to thumbnail image if thumbnail image exists
	MInt32				nImgNum;                    ///< Image number
}APICBEST_IMAGEARRAYINFO, *LPAPICBEST_IMAGEARRAYINFO;

typedef struct _tag_APICBEST_FACEINFO 
{
	MRECT		rcFace;					/*Face boundary.*/
	MUInt32		ulOrient;				/*Face orientation, 0 if unknown. Reserved.*/
	MUInt32		ulSmile;				/*Face Smile, 0 if unknown. Reserved.*/
	MUInt32		ulBlink;				/*Face Blink, 0 if unknown. Reserved.*/
	MUInt32		ulType;					/*Reserved.*/
} APICBEST_FACEINFO, *LPAPICBEST_FACEINFO;

typedef struct _tag_APICBEST_IAMGEFACEINFO
{
	APICBEST_FACEINFO*		pFaceInfo;
	MInt32					nFaceNum;                     ///
} APICBEST_IAMGEFACEINFO, *LPAPICBEST_IAMGEFACEINFO;

typedef struct  _tag_APICBEST_FACEARRAYINFO  
{
	APICBEST_IAMGEFACEINFO*	pImageFaceInfo;
	MInt32					nImgNum;                     // == Image number
	MBool					bSmileDetect;				 // Is smile detect info outside
	MBool					bBlinkDetect;				 // Is blink detect info
}APICBEST_IMAGEFACEARRAYINFO, *LPAPICBEST_IMAGEFACEARRAYINFO;

typedef struct _tag_APICBEST_REPLACEFACEINFO 
{
	APICBEST_FACEINFO	pRefFaceInfo;								// Reference Face Info
	APICBEST_FACEINFO	pResFaceInfo;								// Result Image Face Info
	APICBEST_FACEINFO*	pReplaceFaceInfo;				
	MInt32*				pReplaceFaceImageIndex;						/// < Image number
	MInt32				nRepaceFaceNum;								/// < Image number
	MInt32				nBestReplaceIndex;
} APICBEST_REPLACEFACEINFO, *LPAPICBEST_REPLACEFACEINFO;

typedef struct  _tag_APICBEST_REPLACEMULTIFACEINFO
{
	APICBEST_REPLACEFACEINFO* pReplaceFaceInfo;
	MInt32 nFaceNum;                     ///
}APICBEST_REPLACEMULTIFACEINFO, *LPAPICBEST_REPLACEMULTIFACEINFO;

/*-------------- Functions ---------------*/

/** @brief Initialize the picbest engine
* 
* @param[in/out]	hPICBESTHandle	pointer of the handle of picbest engine
* @param[in]		pparameter			struct of parameters.
* @return			MOK: everything is ok 	 
*/
PIC_BEST_API MRESULT APICBEST_Init(MHandle* hPICBESTHandle, LPAPICBEST_RAMETERS pparameter);


/** @brief Uninitialize the picbest engine
* 
* @param[in/out] hPICBESTHandle	pointer of the handle of picbest engine
*/
PIC_BEST_API MRESULT APICBEST_UnInit(IN MHandle* hPICBESTHandle);

/** @brief Process all frames
* 
* @param[in/out]	hPICBESTHandle	    handle of picbest engine
* @param[in]		pImageArray			pointer of image frames.
* @param[Out]		pImgRefIndex		Image index of choosed face located.
* @param[in]		pFaceInfo			pointer of face informations.
* @return			MOK: everything is ok 
*/

PIC_BEST_API MRESULT APICBEST_GetBestRefImage(
							 MHandle							hPICBESTHandle, 
							 LPAPICBEST_IMAGEARRAYINFO			pImageArray, 
							 MInt32*							pImgRefIndex,
							 LPAPICBEST_IMAGEFACEARRAYINFO		pFaceInfo,
							 MInt32								nMaxFaceNum
							 );

/** @brief Process all frames
* 
* @param[in/out]	hPICBESTHandle	    handle of picbest engine
* @param[in]		pImageArray			pointer of image frames.
* @param[in]		nImgRefIndex		Image index of choosed face located.
* @param[in]		pFaceInfo			pointer of face informations.
* @return			MOK: everything is ok 
*/
PIC_BEST_API MRESULT APICBEST_ProcessFrames(
							 MHandle							hPICBESTHandle, 
							 LPAPICBEST_IMAGEARRAYINFO			pImageArray, 
							 MInt32								nImgRefIndex,
							 LPAPICBEST_IMAGEFACEARRAYINFO		pFaceInfo,
							 MInt32								nMaxFaceNum
							 );

/** @brief Process all frames
* 
* @param[in/out]	hPICBESTHandle	    handle of picbest engine
* @param[out]		pReplaceFaceInfo	pointer of replace face info.
* @return			MOK: everything is ok 
*/
PIC_BEST_API MRESULT APICBEST_GetReplaceFaceInfo(
							 MHandle							hPICBESTHandle, 
							 LPAPICBEST_REPLACEMULTIFACEINFO	pReplaceFaceInfo
							 );


PIC_BEST_API MRESULT APICBEST_SetReplaceFaceInfo(
							 MHandle							hPICBESTHandle, 
							 LPAPICBEST_REPLACEMULTIFACEINFO	pReplaceFaceInfo
							 );

/** @brief Process all frames
* Only replace one face
* @param[in/out]	hPICBESTHandle				handle of picbest engine
* @param[in]		pFaceInfo					pointer of face informations.
* @param[in]		nFaceIndex,					which face be replaced.
* @param[in]		nReplaceFaceImageIndex		replaced by which face.	
* @param[out]		*ppResultImg				result images.
* @return			MOK: everything is ok 
*/
PIC_BEST_API MRESULT APICBEST_GetResultImg(
							MHandle							hPICBESTHandle, 
							LPAPICBEST_IMAGEARRAYINFO		pImageArray,
							LPAPICBEST_IMAGEFACEARRAYINFO	pFaceInfo, 
							MInt32							nFaceIndex, 
							MInt32							nReplaceFaceImageIndex,
							LPASVLOFFSCREEN					*ppResultImg
							);

/** @brief Process all frames
* Replace face array
* @param[in/out]	hPICBESTHandle				handle of picbest engine
* @param[in]		pFaceInfo					pointer of face informations.
* @param[in]		pFaceIndex,					which faces be replaced.
* @param[in]		pReplaceFaceImageIndex		replaced by which faces.	
* @param[in]		nFaceNumber					replaced face number.	
* @param[out]		*ppResultImg				result images.
* @return			MOK: everything is ok 
*/
PIC_BEST_API MRESULT APICBEST_GetResultImages(
							MHandle							hPICBESTHandle, 
							LPAPICBEST_IMAGEARRAYINFO		pImageArray,
							LPAPICBEST_IMAGEFACEARRAYINFO	pFaceInfo, 
							MInt32*							pFaceIndex, 
							MInt32*							pReplaceFaceImageIndex,
							MInt32							nFaceNumber,
							LPASVLOFFSCREEN					*ppResultImg
							);


/** @brief Get Version information */
PIC_BEST_API MRESULT APICBEST_GetVersion(OUT APICBEST_VERSION *pVersion);

#ifdef __cplusplus
}
#endif

#endif // __ARCSOFT_PIC_BEST__
