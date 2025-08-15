#ifndef __PIM_MOVIE_H__
#define __PIM_MOVIE_H__


typedef struct _rng
{
	int iStart;
	int iEnd;
} RangeS_t, *pRangeS_t;

typedef struct _mvState
{
	int iFrameNum;
	Color_t tColor;

	int iX1;
	int iY1;
	int iLum1;

	int iX2;
	int iY2;
	int iLum2;

	int iX3;
	int iY3;
	int iLum3;

	int iDiff1;
	int iDiff2;
		
	int iResult;
} MvState_t, pMvState_t;


typedef struct _mvtCfg
{
 	char outFile[64];
	char dbgFile[64];

	int  iDbgPrintOnOff;			// 1=ON, 0=OFF
	int  iRstPrintOpt;				// 1=Direct Print 0=Buffer Print
	char strModelName[16];	

	int  iRunMovieOnOff;			
	int  iRawSaveOnOff;
	int  iErrRawSaveOnOff;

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


	/* for Movie */
	RangeS_t  tRedRange;
	RangeS_t  tBlueRange;

	float fField;

	int   iRedStartFrame;
	int   iRedFrameNum;
	int   iRedFrameInc;

	int   iRedXoffset;
	int   iRedYoffset;
	int   iRedXdiff;
	int   iRedYdiff;
	
	int   iRedReReYdiff;
	
	int   iBlueStartFrame;
	int   iBlueFrameNum;	
	int   iBlueFrameInc;

	int   iBlueXoffset;
	int   iBlueYoffset;
	int   iBlueXdiff;
	int   iBlueYdiff;

	int   iTotFrameNum;
	int   iTotFrameCnt;
	int   iTotFrameRstOK;
	int   iTotMovieResult;

	MvState_t   tFrameState[64];

	unsigned int uiMainY_Address;
	unsigned int uiMainCb_Address;
	unsigned int uiMainCr_Address;

	int i1stResultFlag;

} MovieCfg_t, *pMovieCfg_t;

PimRet_t RunMovie(int iFrameCnt, unsigned char* iImg, int xSz, int ySz, int xStride, ColorSpace_t tCS, MovieCfg_t* pMvCfg);
PimRet_t ReadMovieConfig(char* inCfg, MovieCfg_t* pMovieCfg, char* strModelName);

PimRet_t GetMovieFrameResult(int *pResult, Color_t *pColor, int iFrameNum, MovieCfg_t* pMvCfg);
PimRet_t GetMovieFinalResult(int *pResult, int *pRedResult, int *pBlueResult, MovieCfg_t* pMvCfg);

PimRet_t GetRunMovieOnOff(int* pOnOff, MovieCfg_t* pMvCfg);
PimRet_t GetMovieRawSaveOnOff(int* pOnOff, MovieCfg_t* pMvCfg);
PimRet_t GetMovieErrRawSaveOnOff(int* pOnOff, MovieCfg_t* pMvCfg);
PimRet_t GetMovieDisplayMode(int* pMode, MovieCfg_t* pMvCfg);
PimRet_t SendPtpMovieResult(MovieCfg_t* pMvCfg);

#endif

