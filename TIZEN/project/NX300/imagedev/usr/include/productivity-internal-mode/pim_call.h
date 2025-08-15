void CheckAvcs(unsigned int Vaddress,
				int GWidth,
				int width,
				int height,
				int stepValue
				);
void CheckMain(int mainGWidth,
				int mainGHeight,
				int mainWidth,
				int mainHeight,
				int mainYAddr,
				int mainCAddr,
				int screenGWidth,
				int screenGHeight,
				int screenWidth,
				int screenHeight,
				int screenYAddr,
				int screenCAddr,
				int stepValue,
				int afStep
				);
void CheckMovie(void* addr, int width, int height, int frame);
int SendReadConfig(const char* modelName, const char* modelNameSmall);
void SendSetRange(int iChart, int iStart, int iEnd, int iCover, int iSize);
void SendSetAvcs(int value);

void SetPIMode(int mode);
void GetPIMode(int *pMode);
void GetMotResult1(int* FinalResult, int* WideResult, int* TeleResult, int* MidResult);
void GetMotResult2(int* WideAfStep, int* TeleAfStep, int* MidAfStep);
void GetMotResult3(int* AvcsResult, int* CmResult1, int* CmResult2, int* CmResult3, int* CmResult4);
void GetMotResult4(int iCmNum, int* x, int* y, int* xlen, int* ylen);
void GetDustResultAll(int *final);
void GetDustResultPart(int *corner, int *shading, int *exposure, int *dust, int *colorShading);
void GetDustResultCornerPosition(int *sx, int *sy, int *ex, int *ey);
void GetDustResultDustPosition(void* DustCoordinates, int* dustCnt);
void GetNoiseResultAll(int *final);
void GetNoiseResultPart(int *dot, int *color, int *line);
void GetNoiseResultLinePosition(void* test, int *lineCount);
void GetMovieTestFrameInfo(int *redStart, int *redFrame, int *redDiff, int *blueStart, int *blueFrame, int *blueDiff);
void GetMovieResult(int *pResult, int *pResultCase);
void GetCsvResult(void* ptpTitle, void* ptpData);
void SendExifInfoToPim(char* filename, int FNumberNum, int FNumberDen, int ExposureTimeNum, int ExposureTimeDen, int ISOValue, int FocalLengthIn35mmFilm, int afStep);
void SendNoiseIso(int iso);

int GetDebugValue();
