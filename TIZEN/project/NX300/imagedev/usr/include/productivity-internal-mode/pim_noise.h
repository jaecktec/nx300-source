#ifndef __PIM_NOISE_H__
#define __PIM_NOISE_H__



typedef struct _LnDef
{
	int iDeStart;
	int iDeEnd;
} LnDefect_t, *pLnDefect_t;

typedef struct _DotN
{
	float fY;
	float fYmax;
	float fYmin;
	float fYn;
	float fYnMax;
	float fYnMin;
	int iResult;
} DotNsStatus_t, *pDotNsStatus_t;

typedef struct _ColorN
{
	float fY;
	float fR;
	float fG;
	float fB;

	float fRmG;
	float fBmG;
	
	float fRmGMaxMin;
	float fBmGMaxMin;
	int iResult;

} ColorNsStatus_t, *pColorNsStatus_t;


typedef struct _LineN
{
	int iX[32];
	int iLum[32];
	int iLnNum;

	int iResult;
} LineNsStatus_t, *pLineNsStatus_t;


typedef struct _nstCfg
{
 	char outFile[64];
	char dbgFile[64];

	int  iDbgPrintOnOff;			// 1=ON, 0=OFF
	int  iRstPrintOpt;				// 1=Direct Print 0=Buffer Print
	char strModelName[16];	

	int  iRunNoiseOnOff;			
	int  iJpegSaveOnOff;
	int  iRawSaveOnOff;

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

	
	/* Common Spec */
	int iLowIsoDef;
	int iHighIsoDef;
	int iISO;
	int iIsoIndex;		
	int iNsNX;
	int iNsNY;	
	int iNsDX;
	int iNsDY;
	int iNormalizeBase;

	/* for Dot Noise */
	int iDotNoiseOnOff;
	float fDotNsSpec[2];
	float fDotNsMaxMinSpec[2];	
	float fDotNsYnormalMaxMin[2];	
	int   iDotNoiseResult;
	DotNsStatus_t tDotNsStatus;

	/* for Color Noise */
	int iColorNoiseOnOff;	
	float fYSpec[2];
	float fRSpec[2];
	float fGSpec[2];
	float fBSpec[2];
	float fRmGSpec[2];
	float fBmGSpec[2];
	float fRmGMaxMinSpec[2];
	float fBmGMaxMinSpec[2];
	int   iColorNoiseResult;
	ColorNsStatus_t tColorNsStatus;

	/* for Line Noise */
	int iLineNoiseOnOff;
	float fLnDiff[2];
	int   iPixDifft[2];
	int   iLnDefNum;
	int   iLnNoise[32];
	int   iLineNoiseResult;
	LineNsStatus_t tLineNsStatus;

	int iNoiseFinalResult;
	
	unsigned int uiMainCb_Address;
	unsigned int uiMainCr_Address;

	int i1stResultFlag;
	

} NoiseCfg_t, *pNoiseCfg_t;


PimRet_t RunNoiseDetection(unsigned char* iImg, int xSz, int ySz, int xStride, ColorSpace_t tCS, NoiseCfg_t* pNsCfg);
PimRet_t ReadNoiseConfig(char* inCfg, NoiseCfg_t* pNstCfg, char* strModelName);

PimRet_t GetDotNoiseResult(int* pDotNoise, NoiseCfg_t* pNsCfg);
PimRet_t GetColorNoiseResult(int* pColorNoise, NoiseCfg_t* pNsCfg);
PimRet_t GetLineNoiseResult(int* pResult, NoiseCfg_t* pNsCfg);
PimRet_t GetLineNoisePosition(int* pLnNoise, int* pLnDefNum, NoiseCfg_t* pNsCfg);
PimRet_t GetTotalNoiseResult(int* pTotNoise, NoiseCfg_t* pNsCfg);

PimRet_t GetNoiseIso(int* pIso, NoiseCfg_t *pNsCfg);
PimRet_t SetNoiseIso(int iIso, NoiseCfg_t *pNsCfg);

PimRet_t GetLineNoiseDiff(float* pDiff1, float* pDiff2, NoiseCfg_t *pNsCfg);
PimRet_t SetLineNoiseDiff(float fDiff1, float fDiff2, NoiseCfg_t *pNsCfg);

PimRet_t GetRmGNsDiff(float* pDiff1, float *pDiff2, NoiseCfg_t *pNsCfg);
PimRet_t SetRmGNsDiff(float fDiff1, float fDiff2,  NoiseCfg_t *pNsCfg);
PimRet_t GetBmGNsDiff(float* pDiff1, float* pDiff2, NoiseCfg_t *pNsCfg);
PimRet_t SetBmGNsDiff(float fDiff1, float fDiff2, NoiseCfg_t *pNsCfg);

PimRet_t GetDotNoiseDiff(float* pDiff1, float* pDiff2, NoiseCfg_t *pNsCfg);
PimRet_t SetDotNoiseDiff(float fDiff1, float fDiff2, NoiseCfg_t *pNsCfg);
PimRet_t GetRunNoiseOnOff(int* pOnOff,  NoiseCfg_t *pNsCfg);

PimRet_t GetNoiseRawSaveOnOff(int* pOnOff,  NoiseCfg_t *pNsCfg);
PimRet_t GetNoiseJpegSaveOnOff(int* pOnOff, NoiseCfg_t *pNsCfg);

PimRet_t SendPtpNoiseResult(NoiseCfg_t *pNsCfg);

#endif

