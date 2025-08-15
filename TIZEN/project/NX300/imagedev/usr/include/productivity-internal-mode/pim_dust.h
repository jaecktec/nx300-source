#ifndef __PIM_DUSTI_H__
#define __PIM_DUSTI_H__


typedef struct _SearhWin
{
	int iPercentArea;
	int iSx;
	int iSy;
	int iEx;
	int iEy;
	int iXlen;
	int iYlen;
	float fSmPass;
	int   iSmPass100;
	float fBgPass;
	int   iBgPass100;
} SearchWin_t, *pSearchWin_t;


typedef struct _ProcArea
{
	int iUpper;
	int iLower;
	int iRight;
	int iLeft;
} ProcArea_t, *pProcArea_t;

typedef struct _Win
{
	int sx;
	int sy;
	int ex;
	int ey;
} Win_t, *pWin_t;

typedef struct _WinMM
{
	int sx;
	int sy;
	int ex;
	int ey;
	int min;
	int max;
} WinMM_t, *pWinMM_t;

typedef struct _SangRaRim
{
	Win_t tShadingPos;

	float fLum1;
	float fLum2;

	float fDiff;

	int iResult;
} SGR_t, pSGR_t;

typedef struct _4xStatus
{
	float fMin;
	float fMax; 

	float fDiff;
	
	int iResult;
} Sh4xStatus_t, *pSh4xStatus_t;

typedef struct _Expsure
{
	float fLum;

	int iResult;

} Expos_t, *pExpos_t;

typedef struct _dustStatus
{
	WinMM_t tDustPos[32];
	int   iLum[32];
	int   iDustNum;
	int   iResult;

}DustStatus_t, *pDustStatus_t;

#if 0
typedef struct _LnDef
{
	int iDeStart;
	int iDeEnd;
} LnDefect_t, *pLnDefect_t;
#endif

typedef struct _ColorShading
{
	float fLY;
	float fLCb;
	float fLCr;
	
	float fCY;
	float fCCb;
	float fCCr;
	
	float fRY;
	float fRCb;
	float fRCr;
	
	float fShValue;
	
	int iResult;

} ColorShadingStatus_t, *pColorShadingStatus_t;


typedef struct _dustCfg
{
 	char outFile[64];
	char dbgFile[64];

	int  iDbgPrintOnOff;			// 1=ON, 0=OFF
	int  iRstPrintOpt;				// 1=Direct Print 0=Buffer Print
	char strModelName[16];	


	int  iRunDustOnOff;			
	int  iJpegSaveOnOff;
	int  iRawSaveOnOff;
	int  iLogSaveOnOff;
	char logFile[64];
	
	int  iPixelSaveOnOff;			// Pixel Data Save On/Off
	int  iPxSaveYStart;
	int  iPxSaveYEnd;
	char dbgPixelFile[64];
	int  iBmpSaveOnOff;
	char dbgBmpFile[64];

	int iDebugPrintLevel[8];		// Debuging Option for Development. Default "0".
	int iDebugOption[8];			// Debuging Option for Development. Default "0".
	
	int iImgXsz;
	int iImgYsz;
	
	int iLvImgXszTV;
	int iLvImgYszTV;

	int iLvImgXsz;
	int iLvImgYsz;

	int iLCDXsz;
	int iLCDYsz;

	int iOutType;					// Output Type [0]-Main LCD Output.  [1]-TV Output.	

	int iBlkWidth;
	int iBlkHeight;
	
	
	int iShadingOnOff;
	SearchWin_t tShadingArea[5];		
	ProcArea_t tShadingBlk;				/* Block */
	int iShadingRef;
	float fShadingDiff;
	int   iShadingDiff100;
	
	int iShadingResult;

	SGR_t tSgrStatus;
	

	int i4xOnOff;
	float f4xShadingDiff;
	int i4xShadingDiff100;
	int i4xResult;

	Sh4xStatus_t tSh4xStatus;

	int iExposureOnOff;
	int iLumaRefLow;
	int iLumaRefHigh;
	int iExposureResult;

	Expos_t tExposStatus;
	
	int iDustOnOff;	
	SearchWin_t tSearchArea[5];			/* Searching Area */
	int iSmBlkOffset;
	int iBgBlkOffset;
	
	ProcArea_t tExceptBlk;				/* Block */
	SearchWin_t tExceptArea[4];

	ProcArea_t tBlurPercent;			/* Percentage */
	SearchWin_t tBlurArea[5];				
	float fBlurPassRef;					/* Ref. Diff. Value to Pass between Neiber Blocks */
	int   iBlurPassRef100;				/* Ref. Diff. Value to Pass between Neiber Blocks */
	
	/* for Color Shading */
	int iColorShadingOnOff;
	int iWinXStart[3];			// [0]=Left, [1]=Center, [2]=Right
	int iWinXSize[3];			// [0]=Left, [1]=Center, [2]=Right
	int iWinYStart[3];			// [0]=Left, [1]=Center, [2]=Right
	int iWinYSize[3];			// [0]=Left, [1]=Center, [2]=Right
	
	float fShValue;
	float fAlpha;
	int iColorShadingResult;
	ColorShadingStatus_t tColorShadingStatus;
	

	//int tDustPos[32];
	//int  iDustNum;
	int   iDustResult;

	DustStatus_t tDustStatus;

	int   iDustFinalResult;

	unsigned int uiMainCb_Address;
	unsigned int uiMainCr_Address;

	int   i1stResultFlag;

} DustCfg_t, *pDustCfg_t;



PimRet_t ReadDustConfig(char* inCfg, DustCfg_t* pDustCfg, char* strModelName);
PimRet_t RunDustDetection(unsigned char* iImg, int xSz, int ySz, int xStride, ColorSpace_t tCS, DustCfg_t* pDustCfg);

PimRet_t GetSangGaRimResult(int* pSangResult, DustCfg_t* pDustCfg);
PimRet_t Get4xResult(int* p4xResult, DustCfg_t* pDustCfg);
PimRet_t GetExposureResult(int* pExpResult, DustCfg_t* pDustCfg);
PimRet_t GetDustResult(int* pDustResult, DustCfg_t* pDustCfg);
PimRet_t GetDustPosition(pWin_t pDust, int* pDustCnt, DustCfg_t* pDustCfg);
PimRet_t GetSangGaRimPosition(pWin_t pShadingPos, DustCfg_t* pDustCfg);
PimRet_t GetColorShadingResult(int* pColorShading, DustCfg_t* pDustCfg);
PimRet_t GetDustFinalResult(int* pDustFinalResult, DustCfg_t* pDustCfg);

PimRet_t GetRunDustOnOff(int* pRunDustOnOff, DustCfg_t* pDustCfg);
PimRet_t GetDustRawSaveOnOff(int* pOnOff, DustCfg_t* pDustCfg);
PimRet_t GetDustJpegSaveOnOff(int* pOnOff, DustCfg_t* pDustCfg);
PimRet_t SendPtpDustResult(DustCfg_t *pDustCfg); //MIS ////////////////////////////////////////////////

#endif

