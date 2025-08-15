
#ifndef __PIM_COMMON_H__
#define __PIM_COMMON_H__


#define PIM_ERR 	-1
#define PIM_SUCC 	 0

#define DBG_BUF_SZ	(8*1024)
#define RST_BUF_SZ  (4*1024)
#define tLn_BUF_SZ  (256+2)

#define MACROSTR(k) #k

#define PIM_PI		3.1415926536

#if defined(__LINUX_PLATFORM__)
#define BABO 							{ printf("\e[42m [ %s ] [ %d ] \e[0m \n", __FUNCTION__, __LINE__); getchar(); }
#define BABO_PRINT(fmt,args...)			{ printf("\e[42m [ %s ] [ %d ] \e[0m \n", __FUNCTION__, __LINE__); printf( fmt, ##args); getchar(); }	 					
#else
#define BABO 							printf(" >>> [ %d ] <<< \n", __LINE__)
//#define BABO_PRINT(fmt,args...)		printf(" >>> [ %d ] <<< \n", __LINE__)
#endif


typedef struct {
	unsigned short int type;	    		//Magick indentifier
	unsigned short int size1;			    //file size in bytes
	unsigned short int size2;			    //file size in bytes
	unsigned short int reserved1, reserved2;
	unsigned short int offset1;		   		//Offset to image data 
	unsigned short int offset2;		   		//Offset to image data 
} BITMAPFILEHEADERm;

typedef struct {
	unsigned int size;			    		//header size in bytes
	int width, height;			    		//Width, Height of image
	unsigned short int planes;	    		//Number of Colour planes
	unsigned short int bits;	            //Bit per pixel
	unsigned int compression;	    		//Compression type
	unsigned int imagesize;	    			//Image size
	int xresolution, yresolution;	    	//Pixel per meter
	unsigned int ncolours;		    		//Number of Colours
	unsigned int importantcolours;			//Important Colours
} BITMAPFILEINFOHEADERm;


enum _PRNT_TYPE
{
	DBG_PRN = 1,
	RST_PRN,
	LOG_PRN,
};

typedef int PimRet_t;

typedef enum _inColorSpace
{
	CS420_Y_ONLY,	/* 00 */
	CS420_Y_Cb_Cr,  /* 01 */
	CS420_Y_CbCr,	/* 02 */
	CS420_Y_CrCb,	/* 03 */ /* GC100-Liveview */
	CS420_YCbCr,	/* 04 */
	CS420_YCbYCr,	/* 05 */
	CS420_CbYCrY,	/* 06 */
	CS422_Y_ONLY,	/* 07 */
	CS422_Y_Cb_Cr,	/* 08 */
	CS422_Y_CbCr,	/* 09 */
	CS422_Y_CrCb,	/* 10 */
	CS422_YCbCr,	/* 11 */
	CS422_YCbYCr,	/* 12 */ /* GC100-Screen, Full */
	CS422_CbYCrY,	/* 13 */
	CS422_YYCbCrCbCr, 	/* 14 */ /* F1-Full */
	CS444_Y_ONLY,		/* 15 */
	CS444_Y_Cb_Cr,		/* 16 */	
	CS444_Y_CbCr,		/* 17*/
	CS444_Y_CrCb,		/* 18 */
	CS444_YCbCr,		/* 19 */
	CS444_YCbYCr,		/* 20 */
	CS444_CbYCrY,		/* 21 */
	CS_MAX,
} ColorSpace_t, *pColorSpace_t;

typedef enum _COLOR
{
	PIM_COLOR_Y = 0,
	PIM_COLOR_BLUE,
	PIM_COLOR_RED,
	PIM_COLOR_MAX,
} Color_t, *pColor_t;


typedef enum _PIM_IMG
{
	PIM_IMG_LV=0,
	PIM_IMG_SCR,
	PIM_IMG_MAIN,
	PIM_IMG_MAX,
} PimImgType_t, *pPimImgType_t;

typedef struct _MOT_EXIF_INFO
{	char chFileName[64];
	char chFNo[32];
	char chStrSpeed[32];
	char chISO[32];
	char ch35mmF[32];
	int  iAfStep;
	int  iExifCnt;
} MotExifInfo, *pMotExifInfo;

typedef struct _ColorSearchRange
{
	int iColorRangeLow;
	int iColorRangeHigh;
} ColorRange_t, *pColorRange_t;

typedef enum _ePimMode
{
	PIM_MOT = 1,
	PIM_DUST,
	PIM_NOISE,
	PIM_MOVIE,
	PIM_CIMG,
	PIM_JPG2YCC,
	PIM_MTF,
	PIM_MAX
} PimMode_t, *pPimMode_t;

typedef struct _XY
{
	int x;
	int y;
} XY_t, *pXY_t;

typedef struct _winPOS
{
	int iSx;
	int iSy;
	int iEx;
	int iEy;
} WinPOS_t, *pWinPOS_t;

typedef struct _WinXY
{
	int sx;
	int sy;
	int ex;
	int ey;
	int xOfst;
	int yOfst;
	int xlen;
	int ylen;
} WinXY_t, *pWinXY_t;

typedef enum _Chart
{
	CHART_WIDE = 0,
	CHART_TELE,
	CHART_MID,
	CHART_MAX,
} Chart_t, *pChart_t;


#if defined(__WIN32_PLATFORM__)

#define VScanf1(src, fmt, arg1)	 \
{\
	memset(tLn, 0x00, sizeof(tLn));\
\
	strncpy(tLn, src, 256);\
	src += 256;\
\
	while(CheckValidString(tLn))\
	{\
		memset(tLn, 0x00, sizeof(tLn));\
		strncpy(tLn, src, 256);\
		src += 256;\
	}\
\
	sscanf(tLn, fmt, arg1);\
}

#define VScanf2(src, fmt, arg1, arg2)	 \
{\
	memset(tLn, 0x00, sizeof(tLn));\
\
	strncpy(tLn, src, 256);\
	src += 256;\
\
	while(CheckValidString(tLn))\
	{\
		memset(tLn, 0x00, sizeof(tLn));\
		strncpy(tLn, src, 256);\
		src += 256;\
	}\
\
	sscanf(tLn, fmt,arg1, arg2); \
}

#define VScanf3(src, fmt, arg1, arg2, arg3)	 \
{\
	memset(tLn, 0x00, sizeof(tLn));\
\
	strncpy(tLn, src, 256);\
	src += 256;\
\
	while(CheckValidString(tLn))\
	{\
		memset(tLn, 0x00, sizeof(tLn));\
		strncpy(tLn, src, 256);\
		src += 256;\
	}\
\
	sscanf(tLn, fmt,arg1, arg2, arg3); \
}

#define VScanf4(src, fmt, arg1, arg2, arg3, arg4) \
{\
	memset(tLn, 0x00, sizeof(tLn));\
\
	strncpy(tLn, src, 256);\
	src += 256;\
\
	while(CheckValidString(tLn))\
	{\
		memset(tLn, 0x00, sizeof(tLn));\
		strncpy(tLn, src, 256);\
		src += 256;\
	}\
\
	sscanf(tLn, fmt,arg1, arg2, arg3, arg4); \
}


#define VScanf5(src, fmt, arg1, arg2, arg3, arg4, arg5)	 \
{\
	memset(tLn, 0x00, sizeof(tLn));\
\
	strncpy(tLn, src, 256);\
	src += 256;\
\
	while(CheckValidString(tLn))\
	{\
		memset(tLn, 0x00, sizeof(tLn));\
		strncpy(tLn, src, 256);\
		src += 256;\
	}\
\
	sscanf(tLn, fmt, arg1, arg2, arg3, arg4, arg5); \
}

#define VScanf6(src, fmt, arg1, arg2, arg3, arg4, arg5, arg6)	 \
{\
	memset(tLn, 0x00, sizeof(tLn));\
\
	strncpy(tLn, src, 256);\
	src += 256;\
\
	while(CheckValidString(tLn))\
	{\
		memset(tLn, 0x00, sizeof(tLn));\
		strncpy(tLn, src, 256);\
		src += 256;\
	}\
\
	sscanf(tLn, fmt, arg1, arg2, arg3, arg4, arg5, arg6); \
}

#define VScanf7(src, fmt, arg1, arg2, arg3, arg4, arg5, arg6, arg7)	 \
{\
	memset(tLn, 0x00, sizeof(tLn));\
\
	strncpy(tLn, src, 256);\
	src += 256;\
\
	while(CheckValidString(tLn))\
	{\
		memset(tLn, 0x00, sizeof(tLn));\
		strncpy(tLn, src, 256);\
		src += 256;\
	}\
\
	sscanf(tLn, fmt, arg1, arg2, arg3, arg4, arg5, arg6, arg7); \
}

#define VScanf8(src, fmt, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8)	 \
{\
	memset(tLn, 0x00, sizeof(tLn));\
\
	strncpy(tLn, src, 256);\
	src += 256;\
\
	while(CheckValidString(tLn))\
	{\
		memset(tLn, 0x00, sizeof(tLn));\
		strncpy(tLn, src, 256);\
		src += 256;\
	}\
\
	sscanf(tLn, fmt, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8); \
}

#else 

#define VScanf(src, fmt, args...)	 \
{\
	memset(tLn, 0x00, sizeof(tLn));\
\
	strncpy(tLn, src, 256);\
	src += 256;\
\
	while(CheckValidString(tLn))\
	{\
		memset(tLn, 0x00, sizeof(tLn));\
		strncpy(tLn, src, 256);\
		src += 256;\
	}\
\
	sscanf(tLn, fmt, ##args);\
}

#define VScanf1(src, fmt, args...)	VScanf(src, fmt, ##args)
#define VScanf2(src, fmt, args...)	VScanf(src, fmt, ##args)
#define VScanf3(src, fmt, args...)	VScanf(src, fmt, ##args)
#define VScanf4(src, fmt, args...)	VScanf(src, fmt, ##args)
#define VScanf5(src, fmt, args...)	VScanf(src, fmt, ##args)
#define VScanf6(src, fmt, args...)	VScanf(src, fmt, ##args)
#define VScanf7(src, fmt, args...)	VScanf(src, fmt, ##args)
#define VScanf8(src, fmt, args...)	VScanf(src, fmt, ##args)
#endif



int CheckValidString(char * str);
int CheckDbgPrintOnOff(void);
FILEfp GetDbgFp(void);
FILEfpState GetDbgFpState(void);

int CheckLogPrintOnOff(void);
FILEfp 		GetLogFp(void);
FILEfpState GetLogFpState(void);

void CvtYuv2Bmp(FILEfp fo, unsigned char* img, int xSz, int ySz, int xStride);
void CvtYuv2BmpLine(FILEfp fo, unsigned char* img, int xSz, int ySz, int xStride, int y);
PimRet_t ReadSubImage(unsigned int fImg, unsigned char** sImg, int imgX, int imgY, int sx, int sy, int ex, int ey, int lineJump, ColorSpace_t tCS);
PimRet_t ReadSubImageSum(unsigned int fImg, int imgX, int imgY, int sx, int sy, int ex, int ey, int lineJump, ColorSpace_t tCS, tINT64* pSum, int* pCnt);
PimRet_t ReadSubImageSumWAve(unsigned int fImg, int* pAimg, int imgX, int imgY, int sx, int sy, int ex, int ey, int lineJump, ColorSpace_t tCS, tINT64* pSum, int* pCnt, int xpv, int iPave);
PimRet_t GetSumAvefromSubImage(unsigned int iImg, int sx, int sy, int xlen, int ylen, int iLineJump,  Color_t tColor, ColorSpace_t iCS, int iCOffset, tINT64 *pSum, float *pAve);
void OutFileNum(char* inFile, char* inStr, char* strOutFileName, int postFix, char* ext);
void GetFileName(char* inFile, char* outFile, int iDigit);
void GetColorImg2(PimImgType_t imgType, unsigned int fImg, unsigned char* poImg, int sx, int sy, int xlen, int ylen, int iLineJump,  Color_t tColor, ColorSpace_t iCS, int iCOffset);
ColorSpace_t CvtCS(char* pCS);
char* CvtCS2String(ColorSpace_t pCS);


PimRet_t SetExifInfo(char* strFN, char* strFNo, char* strShutter, char* strISO, char* str35mF, int iAfStep);

void InitPim(void);

#if defined(__WIN32_PLATFORM__)

void WIN_FILE_PRINT(FILEfp fp, const char* fmt, ...);
void WIN_RST_FILE_PRINT(FILEfp fp, const char* fmt, ...);
void WIN_DBG_FILE_PRINT(FILEfp fp, const char* fmt, ...);
void WIN_LOG_FILE_PRINT(FILEfp fp, const char* fmt, ...);
void WIN_DBG_PRINT(const char* fmt, ...);
void WIN_ERR_PRINT(const char* fmt, ...);
void WIN_LOG_PRINT(const char* fmt, ...);

#endif //#if defined(__WIN32_PLATFORM__)

#endif

