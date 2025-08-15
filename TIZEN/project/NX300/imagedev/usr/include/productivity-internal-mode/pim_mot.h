#ifndef __PIM_MOT_H__
#define __PIM_MOT_H__


//#define __DBG_PIXEL_DIFF__
//#define __DBG_SAVE_IMG__
//#define __USE_2D_ARRAY__
#define __USE_VALLEY_DEPTH__

#define MOT_DAN		2
#define MOT_TDAN	((MOT_DAN*2)+1)

#if 0
typedef struct _MOT_EXIF_INFO
{	char chFileName[64];
	char chFNo[32];
	char chStrSpeed[32];
	char chISO[32];
	char ch35mmF[32];
	int  iAfStep;
	int  iExifCnt;
} MotExifInfo, *pMotExifInfo;
#endif


typedef struct _PimaRefSpec
{
	int iLow;
	int iHigh;

} PimaRefSpec_t, *pPimaRefSpec_t;

typedef struct _MotRefV
{
	PimaRefSpec_t iCenter;
	PimaRefSpec_t iSide;
} MotRefV_t, *pMotRefV_t;

typedef struct _MotPassCond
{
	int iCenter;
	int iSide;
	int iPima[10];
} MotPassCond_t, *pMotPassCond_t;

typedef struct _MotRst
{
	int iMotData[MOT_TDAN][10];
	int iMotRstFinal[MOT_TDAN];
	int iCenterSum[MOT_TDAN];
	int iSideSum[MOT_TDAN];
	int iRstCnt;
	int iAfLevel[MOT_TDAN];			/* for -2, -1, 0, 1, 2 */
	int iAfLevelRemap[MOT_TDAN];	
	int iAfStep[MOT_TDAN];
	int iBestAfLevel;			/* for Best AF */
	int iBestAfStep;
	int iBestAfLevelRemap;
	int iAfStep2[MOT_TDAN];			/* for AF_LOG */
	int iSideMin[MOT_TDAN];
	int iMotTotChartResult;

	int iMotDataOrg[MOT_TDAN][10];
	int iYval[MOT_TDAN];

} MotRst_t, *pMotRst_t;

typedef struct _WINCOOR
{
	XY_t S;	// Start
	XY_t E;	// End
	XY_t LEN; // Length
}WinCoord_t, *pWinCoord_t;

typedef struct _RANGE
{
	int iRngStart;
	int iRngEnd;
	int iCoverZone;
	int iSize;
} Range_t, *pRange_t;


typedef struct _PIMAAREA
{
	int iLAxisStart;
	int iLAxisEnd;
	int iSAxisStart;
	int iSAxisEnd;
} PimaRange_t, *pPimaRange_t;

typedef enum _winPos
{
	WIN_CN_H = 0,
	WIN_CN_V,
	WIN_LT_H,
	WIN_LT_V,
	WIN_LB_H,
	WIN_LB_V,
	WIN_RT_H,
	WIN_RT_V,
	WIN_RB_H,
	WIN_RB_V,
	WIN_MAX,
} WinPos_t, *pWinPos_t;

typedef struct _inCfg
{
 	char outFile[64];
	char dbgFile[64];

	int iImgXsz;
	int iImgYsz;

	int iSnImgXsz;
	int iSnImgYsz;

	int iLvImgXszTV;
	int iLvImgYszTV;

	int iLvImgXsz;
	int iLvImgYsz;

	int iLCDXsz;
	int iLCDYsz;

	int iOutType;					// Output Type [0]-Main LCD Output.  [1]-TV Output.

	int iMotModeOnOff;				// [0]- NTI MOT does NOT Work. [1]- NTI MOT Works
	int iAVCSModeOnOff;				// [0]- AVCS does NOT Work.    [1]- AVCS Works
	int iJpegSaveOnOff;				// [0]- NO Save Jpeg.          [1]- Save Jpeg.
	int iRawSaveOnOff;				// [0]- NO Save Raw Image.     [1]- Save Raw Image.
	int iDefocusWriteOnOff;			// [0]- NO Write.              [1]- Save Write
	int iMgDataOnOnff;				// [0]- Save Mag.ed Data       [1]- Save Org. + Mag.ed Data 	[2]- Save Org. Data

	int iDebugPrintLevel[8];		// Debuging Option for Development. Default "0".
	int iDebugOption[8];			// Debuging Option for Development. Default "0".

	int iMeanLoop;
	int iChart;
	ColorSpace_t tCS;

	int iValleyDepth;
	int iSucN;
	int iFailN;

	int iBinLevel;
	int iLineOffsetLevel;

	ColorRange_t ColorRange[3];	// to Find a Color Marker
	XY_t tColorSearhSize4Avcs;
	XY_t tColorSearhSize4Mot;
	XY_t tColorSearhSize;
	XY_t tColorMarkerPos[4];
	WinXY_t  tColorMarkerWin[4];
	XY_t tColorArraySize;
	int  iColorArrayCnt;
	WinXY_t  tColorRangeWin[4];

	int iCharToUse[3];

	Range_t tMotRange[3];
	int iMotAfLevelRemap[3][MOT_TDAN];
	int iMotAfStep[3][MOT_TDAN];
	int iDir[3][10];
	int iPos[3][10];
	int iEDir[3][10];

	XY_t    iCmCenter[3][4];
	WinXY_t iCmCoord[3][4];
	XY_t    iOrgCmDistance[3];
	WinXY_t iOrgSubWin[3][10];

	MotRefV_t MotRefSpec[3];

	MotPassCond_t MotPassCond[3];

	int iMotScanLine[10];
	int iMotScanLineOrg[10];
	
	int iMotResult[10];
	int iMotResultOrg[10];
	int iMotChartResult;
	int iMotPimaErr[10];
	int iMotChartYval;

	MotRst_t MotWideRst;
	MotRst_t MotTeleRst;
	MotRst_t MotMidRst;
	MotRst_t MotNullRst;

	WinXY_t  tScrWin[10];
	WinXY_t  tOrgWin[10];

	WinXY_t	 tScrPima[10];
	WinXY_t  tOrgPima[10];
	WinXY_t  tOrgPima2[10];
	XY_t	 tScrCmDistance;

									// for DV300
	float fCCDPixelSize;			// 0.00134 mm
	float fCCDEffectivePixel;		// 4640
	float fChartHeight[3];			// W-399.5 mm, T-100.9 mm, M-0 mm
	float fOrgPimaHeight[3];		// W-95.82 mm, T-24.24 mm, M-0 mm


	int  bReadDone;

	int  iDbgPrintOnOff;			// 1=ON, 0=OFF
	int  iRstPrintOpt;				// 1=Direct Print 0=Buffer Print
	char strModelName[16];			// Model Name // ex) DV300F

	int iArgMode;					// [0]-Nomal Mode, [1]-Arguments Calcuration Mode.
	int iResultOneTime;				// [0]-Write Result a Chart, [1]- Write All Result.

	int iTotalResult;				// [0]-NG, [1]-OK

	int iRevPima[3];				// 중심부 PIMA의 Reverse 상태 [0]-Normal PIMA, [1]-Reversed PIMA

	int iBestDefocusAlgorithm[3];	// Best Defocusing Algorithm [0]-Don't Used, [1]-ZoroBest, [2]-Center Best, [3]-Side Best
	int iAlpha;
	int iBeta;
	int iOKCountCondition[3];

	int iQAMode;					// QA Test Mode [0]-Normal MOT Mode. [1]-QA Test Mode.
	int iQAPicNum;					// Picture Number to Test by QA

	int iCmWindowOnOff;				// Color Marker Windoe Drawing On/Off [0]-Off, [1]-On
	int iPimaWindowOnOff;			// PIMA Window Drawing On/Off [0]-Off, [1]-On

	int iImgMemSz;
	int iLineMemSz;

	int iAvcsRst;
	int iCmFoundFlag[4];

	unsigned int iAvcsOKdelay;			// Frame Number after AVCS OK
	unsigned int iMotOKdelay;

	unsigned int uiMainY_Address;
	unsigned int uiMainCb_Address;
	unsigned int uiMainCr_Address;

	unsigned int uiScrY_Address;
	unsigned int uiScrCb_Address;
	unsigned int uiScrCr_Address;

	unsigned int uiLiveY_Address;
	unsigned int uiLiveCb_Address;
	unsigned int uiLiveCr_Address;

	unsigned int uiLiveTV_Y_Address;
	unsigned int uiLiveTV_Cb_Address;
	unsigned int uiLiveTV_Cr_Address;

	int iRstStartRange;
	int iRstEndRange;

	int iResultLine;

} CfgParam_t, *pCfgParam_t;


PimRet_t ReadConfig(char* inCfg, CfgParam_t *pCfgPm, char* strModelNum);
PimRet_t RunAVCS(unsigned int lvimg, int iImgXsz, int iImgYsz, int iLineJump, ColorSpace_t iCS, Color_t tColor, CfgParam_t *pCfgPm);
PimRet_t RunMOT(unsigned int iScrImg, int iScrImgXsz, int iScrImgYsz, int iScrLineJump,ColorSpace_t SNiCS,  unsigned int iFulImg, int iFulImgXsz, int iFulImgYsz, int iFulLineJump, ColorSpace_t iCS, Chart_t iChart, Color_t tColor, CfgParam_t *pCfgPm);
PimRet_t GetPimaWindowinLCD(Chart_t iChart, WinPos_t tPimaNum, CfgParam_t *pCfgPm,  int * x, int * y, int* xlen, int* ylen);
PimRet_t GetCmWindowinLCD(Chart_t iChart, int iCmNum, CfgParam_t *pCfgPm,	int * x, int * y, int* xlen, int* ylen);
PimRet_t GetBestAfLevel(CfgParam_t *pCfgPm, int* iWideAfLevel, int* iTeleAfLevel, int* iMidAfLevel);
//PimRet_t GetBestAfLevelRemap(CfgParam_t *pCfgPm, int* iWideAfLevel, int* iTeleAfLevel, int* iMidAfLevel);
//PimRet_t GetBestAfStep(CfgParam_t *pCfgPm, int* iWideAfStep, int* iTeleAfStep, int* iMidAfStep);
PimRet_t GetFinalResult(CfgParam_t *pCfgPm, int* pFinalResult, int *pWideResult, int *pTeleResult, int *pMidResult);
PimRet_t GetAvcsResult(CfgParam_t *pCfgPm, int* pAvcsResult, int *pCmResult1, int *pCmResult2, int *pCmResult3, int* pCmResult4);
PimRet_t GetMotChartResult(CfgParam_t *pCfgPm, int* pMotResult);
PimRet_t GetMotChartPimaResult(CfgParam_t *pCfgPm, int* iPimaResol, int* iPimaResult);
PimRet_t GetAvcsDelay(CfgParam_t *pCfgPm, int* iAvcsDelay);
PimRet_t GetMotDelay(CfgParam_t *pCfgPm, int* iMotDelay);
PimRet_t GetConfigReadFlag(CfgParam_t *pCfgPm, int* iConfigDone);
//for Changing Config File.
PimRet_t GetTestMode(CfgParam_t *pCfgPm, int* iTestMode);
PimRet_t GetMotOnOff(CfgParam_t *pCfgPm, int* iMotModeOnOff);
PimRet_t GetAvcsOnOff(CfgParam_t *pCfgPm, int* iAVCSModeOnOff);
PimRet_t GetJpegSaveOnOff(CfgParam_t *pCfgPm, int* iJpegSaveOnOff);
PimRet_t GetRawSaveOnOff(CfgParam_t *pCfgPm, int* iRawSaveOnOff);
PimRet_t GetDefocusWriteOnOff(CfgParam_t *pCfgPm, int* iDefocusWriteOnOff);
PimRet_t GetPicSize(CfgParam_t *pCfgPm, int* iWidePicSize, int* iTelePicSize,  int* iMidPicSize);
PimRet_t GetPimaStatus(CfgParam_t *pCfgPm, int* iWidePimaSatus, int* iTelePimaSatus,  int* iMidPimaSatus);
PimRet_t GetCmWindowDrawOnOff(CfgParam_t *pCfgPm, int* iCmWindowOnOff);
PimRet_t GetPimaWindowDrawOnOff(CfgParam_t *pCfgPm, int* iPimaWindowOnOff);
PimRet_t GetMotRange(CfgParam_t *pCfgPm, Chart_t iChart, int* pRangeStart, int* pRangeEnd, int* pCoverZone, int* pSize);
PimRet_t SetMotRange(CfgParam_t *pCfgPm, Chart_t iChart, int iRngStart, int iRngEnd, int iCoverZone, int iSize);
PimRet_t SetMotAvcsFlag(CfgParam_t *pCfgPm, int iAvcsOnOff);
PimRet_t GetMotRangeResult(CfgParam_t *pCfgPm, int iStart, int iEnd, short* iPimaResol, int* pCnt);
PimRet_t GetMotChartRangeResult(CfgParam_t *pCfgPm, Chart_t tChart, int iStart, int iEnd, short* iPimaResol, int* pCnt);
PimRet_t GetMotRangeInit(CfgParam_t *pCfgPm, int iStart, int iEnd, short* iPimaResol, int* pCnt);
PimRet_t GetMotCsvTitle(char* strCsvTitle, int* pCnt);

PimRet_t SetFreeMalloc(CfgParam_t *pCfgPm);

#endif

