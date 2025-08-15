#ifndef __PIM_PLATFORM_H__
#define __PIM_PLATFORM_H__

#if defined(__VXWORKS_PLATFORM__)
///////////////////////////////////////////////////////////////////////////////////////////////////////
#include <FileManagement/CSFileAPI.h>
#include <TimerManagement/CFLTime.h>
#include <OSAbstraction.h>
#include <PCDebug.h>
#include "PCFile.h"
#include <semLib.h>


/* add Mot/Makefile.vxWorks */
#include "USLCommon/CUSLCommonFileManager.h"
#include "CCapInfoReader.h"

#include "PCRamDisk.h"

#include "CEventDispatcher.h"
#include "CSAFKeyEvent.h"
#include "CProductionModeOSD.h"

#include "Focus_Driver.h"
#include "DDMode.h"
#include "CProductionMode.h"


typedef PCFile *								FILEfp;
typedef PCFile 									FILEf;
typedef unsigned long *							FILEfpState;
typedef long long int 							tINT64;

#define CPPINST(fp)						 		= new fp
#define OBJ_INFO(info)

#define BINARY_READ 							FILEf::MODE_READ_ONLY
#define BINARY_WRITE							FILEf::MODE_WRITE_ONLY
#define TEXT_READ								FILEf::MODE_READ_ONLY
#define TEXT_WRITE								FILEf::MODE_WRITE_ONLY
#define TEXT_APPEND 							FILEf::MODE_APPEND

#define PIM_FILE_OPEN(fps, fp, path, args)		{ if((fp->Create((char*)path, args))!=NULL) fps=(FILEfpState)fp; else fps=NULL; }
#define PIM_FILE_CLOSE(fps, fp)					{ fp->Destroy(); fps=NULL; }
#define PIM_FILE_END(n, fp) 					{ if(n==DBG_PRN)  { if(CheckDbgPrintOnOff()) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); if((gsz=strlen(pDbgData))>0) { gmotfp->Write( pDbgData, (unsigned long*)&gsz); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); } } } } if(n==RST_PRN) { if((gsz=strlen(pRstData))>0) { fp->Write( pRstData, (unsigned long*)&gsz); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); } } if(n==LOG_PRN) { if((gsz=strlen(pLogData))>0) { fp->Write( pLogData, (unsigned long*)&gsz); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); } }}

#define PIM_MEM_ALLOC(sz)						malloc(sz)
#define PIM_MEM_FREE(mp)						free(mp)
#define FILE_GETSTRING(buf, n, fp)				{gsz = n; fp->ReadLine((char*)buf, (unsigned long*)&gsz); }

#define PIM_FILE_WRITE(buf,s1,s2, fp)			{ gsz = s1*s2; fp->Write(buf, (unsigned long*)&gsz); }
#define FILE_PRINT(fp, fmt, args...)			{ memset(tLn,0x00,sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn);  fp->Write(tLn, (unsigned long*)&gsz); }
#define RST_FILE_PRINT(fp, fmt, args...)		{ if(gRstPrintOpt==0) {if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gRstCnt+gsz)>= sizeof(pRstData))  { gsz = gRstCnt; fp->Write(pRstData, (unsigned long*)&gsz); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); } gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz;} else if(gRstPrintOpt==1) {FILE_PRINT(fp, fmt, ##args);} else if(gRstPrintOpt==2) {if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz;} }
#define DBG_FILE_PRINT(fp, fmt, args...)		{ if(gDbgCnt==0) { memset(pDbgData, 0x00, sizeof(pDbgData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gDbgCnt+gsz)>= sizeof(pDbgData))  { gsz = gDbgCnt; fp->Write(pDbgData, (unsigned long*)&gsz); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); } gsz=strlen(tLn); strncat(pDbgData, tLn, gsz); gDbgCnt += gsz; }
#define LOG_FILE_PRINT(fp, fmt, args...)		{ if(gLogCnt==0) { memset(pLogData, 0x00, sizeof(pLogData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gLogCnt+gsz)>= sizeof(pLogData))  { gsz = gLogCnt; fp->Write(pLogData, (unsigned long*)&gsz); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); } gsz=strlen(tLn); strncat(pLogData, tLn, gsz); gLogCnt += gsz; }	

#define DBG_PRINT(fmt, args...) 				{ gtmp=CheckDbgPrintOnOff(); if(gtmp==1) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); DBG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }
#define ERR_PRINT(fmt, args...) 				DBG_PRINT(fmt, ##args)
#define LOG_PRINT(fmt, args...)					{ gtmp=CheckLogPrintOnOff(); if(gtmp==1) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); LOG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }

#define FILE_GETSIZE(fsz, fi, fn)				{ fsz = fi->GetSize(fn); }
#define FILE_READ(fi,fsz, dst)					{ gsz = fsz;  fi->Read(dst,(unsigned long*)&gsz); }
#define PIM_MEMCPY(d, s , sz)					memcpy(d, s, sz)
#define PIM_STRCPY(d,s)							strcpy(d,s)
#define PIM_FILE_SEEK(f,o,w)					
#define PIM_STRCAT(d,s)                         strcat(d,s)

#define DEFINE_TIMEVARIABLE(t)					time_t ct; struct tm *t
#define GET_DATETIME(t) 						time(&ct); t = localtime(&ct)
#define GET_YEAR(t) 							t->tm_year + 1900
#define GET_MONTH(t)							t->tm_mon
#define GET_DAY(t)								t->tm_mday
#define GET_HOUR(t) 							t->tm_hour
#define GET_MINUTE(t)							t->tm_min
#define GET_SECOND(t)							t->tm_sec

#define GET_FILENAME(buf)						{ memset(buf,0x00,sizeof(buf)); if(i1stFlag==0) {	strcpy(buf,CUSLCommonFileManager::getLastFileName()); gMotExifInfo.iExifCnt = 0; if(strcpy(buf, strstr(buf,"SAM_"))!=NULL) { strcpy(buf, strstr(buf,"SAM_"));  memset(tLn,0x00,sizeof(tLn)); strncpy(tLn,(char*)(strchr(buf,'_')+1), 4); sscanf(tLn,"%d",&gMotExifInfo.iExifCnt); printf("...%d\n",gMotExifInfo.iExifCnt); gMotExifInfo.iExifCnt--; } } gMotExifInfo.iExifCnt++; strcpy(buf,"SAM_"); sprintf(tLn,"%04d",gMotExifInfo.iExifCnt); strcat(buf, tLn ); strcat(buf, ".JPG" ); }
#define GET_FNo(buf)							{ memset(buf,0x00,sizeof(buf)); CCapInfoReader::getFNumber((unsigned int*)&gsz,(unsigned int*)&gtmp); sprintf(buf,"F%d.%d",gsz/gtmp, gsz%gtmp);}
#define GET_SHUTTER(buf)						{ memset(buf, 0x00, sizeof(buf)); CCapInfoReader::getShutterSpeed((unsigned int*)&gsz,(unsigned int*)&gtmp); sprintf(buf,"%d/%ds",gsz,gtmp);}
#define GET_ISO(buf)							{ memset(buf, 0x00, sizeof(buf)); CCapInfoReader::getISO((unsigned int*)&gsz);                sprintf(buf,"ISO%d",gsz);}
#define GET_35FNo(buf)							{ memset(buf, 0x00, sizeof(buf)); CCapInfoReader::getFocalLength((unsigned int*)&gsz,(unsigned int*)&gtmp);  sprintf(buf,"%d",gtmp);}
#define GET_AFSTEP(v)							v=FcsDrv_Get_CurPos()

#define DFN_STATIC								
#define PIM_STRING_END							0

#define PIM_PTPCSVFile(fn, pT, pD)				PMMakeCSVFile(fn, pT, pD)

#define PIM_SSHORT_SWPENDIAN(v)					/* (short int)(v>>8)|(v<<8) */
#define PIM_USHORT_SWPENDIAN(v)					/* (unsigned short int)(v>>8)|(v<<8) */
#define PIM_SINT_SWPENDIAN(v)					/* (int)((v&0x000000FF)<<24)|((v&0x0000FF00)<<8)|((v&0x00FF0000)>>8)|((v&0xFF000000)>>24) */
#define PIM_UINT_SWPENDIAN(v)					/* (unsigned int)((v&0x000000FF)<<24)|((v&0x0000FF00)<<8)|((v&0x00FF0000)>>8)|((v&0xFF000000)>>24) */

#define PIM_SEEK_SET							FILEf::POS_BEGIN
#define PIM_SEEK_CUR							FILEf::POS_CURRENT
#define PIM_SEEK_END							FILEf::POS_END

///////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

#if defined(__FUJITSU_PLATFORM__)
///////////////////////////////////////////////////////////////////////////////////////////////////////
#include "Typedef.h"
#include "sf_defs.h"
#include "mdf_wrapper.h"

#include "CProductionMain.h"
#include "ICamInterface.h"
#include "3a_if/CamAe_Interface.h"
#include "3a_if/CamAf_Interface.h"
#include "fmedia/sf_fmedia.h"
#include "utils/CAutoPtr.h"
#include "af/include/Af_Type.h"
#include "af/include/Af_LensDrvMain.h"
#include "IQ_Common/ProductMode/IQProductMode.h"

typedef unsigned long							FILEfp;
typedef unsigned long							FILEf;
typedef unsigned long							FILEfpState;
typedef long long int 							tINT64;

#define CPPINST(fp)
#define OBJ_INFO(info)

#define BINARY_READ 							IQ_FS_READ
#define BINARY_WRITE							IQ_FS_WRITE
#define TEXT_READ								IQ_FS_READ
#define TEXT_WRITE								IQ_FS_WRITE
#define TEXT_APPEND 							IQ_FS_ADD|IQ_FS_MAKE

#define PIM_FILE_OPEN(fps, fp, path, args...)	{ if((fp = IQfopen(path,##args))!=NULL) fps=(FILEfpState)fp; else fps=NULL; }
#define PIM_FILE_CLOSE(fps, fp) 				{ IQfclose(fp); fps=NULL; }
#define PIM_FILE_END(n, fp) 					{if(n==DBG_PRN) {if((gsz=strlen(pDbgData))>0) { IQfwrite((FILEfp)fp, (const void*)pDbgData, (unsigned int)gsz); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); }} if(n==RST_PRN) {if((gsz=strlen(pRstData))>0) { IQfwrite((FILEfp)fp, (const void*)pRstData, (unsigned int)gsz); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); }}	if(n==LOG_PRN) { if((gsz=strlen(pLogData))>0) { IQfwrite((FILEfp)fp, (const void*)pLogData, (unsigned int)gsz); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); }} }

#define PIM_MEM_ALLOC(sz)						malloc(sz)
#define PIM_MEM_FREE(mp)						free(mp)
#define FILE_GETSTRING(buf, n, fp)				fgets(buf, n, fp)

#define PIM_FILE_WRITE(buf,s1,s2, fp)			IQfwrite(fp, buf, s1*s2)
#define FILE_PRINT(fp, fmt, args...)			IQfprintf((IQFILEHANDLE)fp, fmt, ##args)
#define RST_FILE_PRINT(fp, fmt, args...)		{ if(gRstPrintOpt==0) { if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gRstCnt+gsz)>= sizeof(pRstData))  { gsz = gRstCnt; IQfwrite((FILEfp)fp, (const void*)pRstData,(unsigned int)gsz); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); } gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz; } else if(gRstPrintOpt==1) {FILE_PRINT(fp, fmt, ##args);} else if(gRstPrintOpt==2) { if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz; } }
#define DBG_FILE_PRINT(fp, fmt, args...)		{ if(gDbgCnt==0) { memset(pDbgData, 0x00, sizeof(pDbgData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gDbgCnt+gsz)>= sizeof(pDbgData))  { gsz = gDbgCnt; IQfwrite((FILEfp)fp, (const void*)pDbgData,(unsigned int)gsz); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); } gsz=strlen(tLn); strncat(pDbgData, tLn, gsz); gDbgCnt += gsz; }
#define LOG_FILE_PRINT(fp, fmt, args...)		{ if(gLogCnt==0) { memset(pLogData, 0x00, sizeof(pLogData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gLogCnt+gsz)>= sizeof(pLogData))  { gsz = gLogCnt; IQfwrite((FILEfp)fp, (const void*)pLogData,(unsigned int)gsz); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); } gsz=strlen(tLn); strncat(pLogData, tLn, gsz); gLogCnt += gsz; }	

#define DBG_PRINT(fmt, args...) 				{ gtmp=CheckDbgPrintOnOff(); if(gtmp==1) { if((gmotfp = GetDbgFp())!=NULL) { DBG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { if((gmotfp = GetDbgFp())!=NULL) { FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }
#define ERR_PRINT(fmt, args...) 				DBG_PRINT(fmt, ##args)
#define LOG_PRINT(fmt, args...)					{ gtmp=CheckLogPrintOnOff(); if(gtmp==1) { if((gmotfp = GetLogFp())!=NULL) { LOG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { if((gmotfp = GetLogFp())!=NULL) { FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }

#define FILE_GETSIZE(fsz, fi, fn)				{ T_BF_FS_IF_STAT fstat; FJ_DirectFsFStat((ULONG)fi, &fstat); fsz = (int)(fstat.fileSize); }
#define FILE_READ(fi,fsz, dst)					{ FJ_DirectFsFileRead((ULONG)fi, (BYTE*)dst, (ULONG)fsz);}
#define PIM_MEMCPY(d, s , sz)					memcpy(d, s, sz)
#define PIM_STRCPY(d,s)							strcpy(d,s)
#define PIM_FILE_SEEK(f,o,w)					{ ULONG len=NULL; BF_Fs_Controller_Lseek(f,o,w, (ULONG*)len); }
#define PIM_STRCAT(d,s)                         strcat(d,s)

#define DEFINE_TIMEVARIABLE(t)					FJ_RTC_DATA t
#define GET_DATETIME(t) 						FJ_GetClock(&t)
#define GET_YEAR(t) 							t.year
#define GET_MONTH(t)							t.month
#define GET_DAY(t)								t.day
#define GET_HOUR(t) 							t.hour
#define GET_MINUTE(t)							t.minute
#define GET_SECOND(t)							t.second

#define GET_FILENAME(buf)						{ memset(buf, 0x00, sizeof(buf)); memset(tLn,0x00,sizeof(tLn)); if(i1stFlag==0) { SF_DcfGetLastFileName(FMEDIA_ID_EXTERNAL, buf); if(strstr(buf,"SAM_")==NULL) {gMotExifInfo.iExifCnt=0;} else {PIM_STRCPY(buf,strstr(buf,"SAM_")); strncpy(tLn,(char*)(strchr(buf,'_')+1), 4); sscanf(tLn,"%d",&gMotExifInfo.iExifCnt);} } gMotExifInfo.iExifCnt++; PIM_STRCPY(buf,"SAM_"); sprintf(tLn,"%04d",gMotExifInfo.iExifCnt); strcat(buf, tLn ); strcat(buf, ".JPG" ); }
#define GET_FNo(buf)							{ memset(buf, 0x00, sizeof(buf)); theAE->getFNoValue(&gsz, &gtmp); sprintf(buf,"F%d.%d",gsz/gtmp, gsz%gtmp);}
#define GET_SHUTTER(buf)						{ memset(buf, 0x00, sizeof(buf)); theAE->getShutterSpeedValue(&gsz, &gtmp); sprintf(buf,"%d/%ds",gsz,gtmp);}
#define GET_ISO(buf)							{ memset(buf, 0x00, sizeof(buf)); theAE->getIsoValue(&gsz); sprintf(buf,"ISO%d",gsz);}
#define GET_35FNo(buf)							{ memset(buf, 0x00, sizeof(buf)); theAF->getFocalLength_35mm(&gsz, &gtmp); sprintf(buf,"%d",gsz); }
#define GET_AFSTEP(v)							v=Af_GetFcsStp()

#define DFN_STATIC								static
#define PIM_STRING_END							0

#define PIM_PTPCSVFile(fn, pT, pD)				PM_MAKE_CSV_FILE(fn, pT, pD)

#define PIM_SSHORT_SWPENDIAN(v)					(short int)((v>>8)|(v<<8))
#define PIM_USHORT_SWPENDIAN(v)					(unsigned short int)((v>>8)|(v<<8))
#define PIM_SINT_SWPENDIAN(v)					(int)(((v&0x000000FF)<<24)|((v&0x0000FF00)<<8)|((v&0x00FF0000)>>8)|((v&0xFF000000)>>24))
#define PIM_UINT_SWPENDIAN(v)					(unsigned int)(((v&0x000000FF)<<24)|((v&0x0000FF00)<<8)|((v&0x00FF0000)>>8)|((v&0xFF000000)>>24))

#define PIM_SEEK_SET							D_BF_FS_IF_SEEK_SET
#define PIM_SEEK_CUR							D_BF_FS_IF_SEEK_CUR
#define PIM_SEEK_END							D_BF_FS_IF_SEEK_END

void ResolutionEEPROMClean(int start, int end, short* iPimaResol, int* pCnt);
void ResolutionEEPROMWrite(int chart, int start, int end, short* iPimaResol, int* pCnt);
void ResolutionEEPROMWriteCSVFile(char* header, int* pCnt);
///////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

#if defined(__LINUX_PLATFORM__)
///////////////////////////////////////////////////////////////////////////////////////////////////////
typedef FILE *									FILEfp;
typedef FILE 									FILEf;
typedef FILE *									FILEfpState;
typedef long long int 							tINT64;

#define  CPPINST(fp)
#define OBJ_INFO(info)

#define BINARY_READ 							"rb"
#define BINARY_WRITE							"wb"
#define TEXT_READ								"r"
#define TEXT_WRITE								"w"
#define TEXT_APPEND 							"a"

#define PIM_FILE_OPEN(fps, fp, path, args...)	{ if((fp = fopen(path, ##args))!=NULL) fps=(FILEfpState)fp; else fps=NULL; }
#define PIM_FILE_CLOSE(fps, fp) 				{ fclose(fp); fps=NULL; }
#define PIM_FILE_END(n, fp)						{if(n==DBG_PRN) {if((gsz=strlen(pDbgData))>0) { fwrite( pDbgData, 1, gsz, fp); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); }} if(n==RST_PRN) {if((gsz=strlen(pRstData))>0) { fwrite( pRstData, 1, gsz, fp); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); }} if(n==LOG_PRN) { if((gsz=strlen(pLogData))>0) { fwrite( pLogData, 1, gsz, fp); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); }} }

#define PIM_MEM_ALLOC(sz)						malloc(sz)
#define PIM_MEM_FREE(mp)						free(mp)
#define FILE_GETSTRING(buf, n, fp)				fgets(buf, n, fp)

#define PIM_FILE_WRITE(buf,s1,s2, fp)			fwrite(buf, s1, s2, fp)
#define FILE_PRINT(fp, fmt, args...)			fprintf(fp, fmt, ##args)
#define RST_FILE_PRINT(fp, fmt, args...)        {if(gRstPrintOpt==0) { if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gRstCnt+gsz)>= sizeof(pRstData))  { gsz = gRstCnt; fwrite(pRstData, 1, gsz, fp); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); } gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz; } else if(gRstPrintOpt==1) {FILE_PRINT(fp, fmt, ##args);} else if(gRstPrintOpt==2) { if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz; }}
#define DBG_FILE_PRINT(fp, fmt, args...)		{if(gDbgCnt==0) { memset(pDbgData, 0x00, sizeof(pDbgData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gDbgCnt+gsz)>= sizeof(pDbgData))  { gsz = gDbgCnt; fwrite(pDbgData, 1, gsz, fp); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); } gsz=strlen(tLn); strncat(pDbgData, tLn, gsz); gDbgCnt += gsz; }
#define LOG_FILE_PRINT(fp, fmt, args...)		{if(gLogCnt==0) { memset(pLogData, 0x00, sizeof(pLogData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gLogCnt+gsz)>= sizeof(pLogData))  { gsz = gLogCnt; fwrite(pLogData, 1, gsz, fp); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); } gsz=strlen(tLn); strncat(pLogData, tLn, gsz); gLogCnt += gsz; }	
#if 1 
#define DBG_PRINT(fmt, args...) 				{ gtmp=CheckDbgPrintOnOff(); if(gtmp==1) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); DBG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }
#define ERR_PRINT(fmt, args...) 				DBG_PRINT(fmt, ##args)
#define LOG_PRINT(fmt, args...)					{ gtmp=CheckLogPrintOnOff(); if(gtmp==1) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); LOG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }
#else
#define DBG_PRINT(fmt, args...) 				printf(fmt, ##args)
#define ERR_PRINT(fmt, args...) 				printf(fmt, ##args)
#define LOG_PRINT(fmt, args...) 				printf(fmt, ##args)
#endif


#define FILE_GETSIZE(fsz, fi, fn)				{ fseek(fi,0, SEEK_END); fsz = ftell(fi); rewind(fi); }
#define FILE_READ(fi,fsz, dst)					{ fread(dst,1, fsz, fi); }
#define PIM_MEMCPY(d, s , sz)					memcpy(d, s, sz)
#define PIM_STRCPY(d,s)							strcpy(d,s)
#define PIM_FILE_SEEK(f,o,w)					fseek(f,o,w)
#define PIM_STRCAT(d,s)                         strcat(d,s)

#define DEFINE_TIMEVARIABLE(t)					struct timeval stval; struct tm* t
#define GET_DATETIME(t) 						gettimeofday(&stval, 0); t = localtime(&stval.tv_sec)
#define GET_YEAR(t) 							t->tm_year
#define GET_MONTH(t)							t->tm_mon
#define GET_DAY(t)								t->tm_mday
#define GET_HOUR(t) 							t->tm_hour
#define GET_MINUTE(t)							t->tm_min
#define GET_SECOND(t)							t->tm_sec

#define GET_FILENAME(fn)						{ PIM_STRCPY(fn, "SAM_0001.JPG"); }
#define GET_FNo(buf)							{ PIM_STRCPY(buf, "F6.3"); }
#define GET_SHUTTER(buf)						{ PIM_STRCPY(buf, "1/8s"); }
#define GET_ISO(buf)							{ PIM_STRCPY(buf, "ISO1600"); }
#define GET_35FNo(buf)							{ PIM_STRCPY(buf, "24"); }
#define GET_AFSTEP(v)							

#define DFN_STATIC								
#define PIM_STRING_END							0

#define PIM_PTPCSVFile(fn, pT, pD)				{ printf("FN = %s \n", fn); printf(" PTP TITLE = %s \n", pT); printf(" PTP Data = %s \n", pD); }

#define PIM_SSHORT_SWPENDIAN(v)					(short int)v
#define PIM_USHORT_SWPENDIAN(v)					(unsigned short int)v
#define PIM_SINT_SWPENDIAN(v)					(int)v
#define PIM_UINT_SWPENDIAN(v)					(unsigned int)v

#define PIM_SEEK_SET							SEEK_SET
#define PIM_SEEK_CUR							SEEK_CUR
#define PIM_SEEK_END							SEEK_END

///////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

#if defined(__WIN32_PLATFORM__)
///////////////////////////////////////////////////////////////////////////////////////////////////////
typedef FILE *									FILEfp;
typedef FILE 									FILEf;
typedef FILE *									FILEfpState;
typedef __int64									tINT64;

#define CPPINST(fp)
#define OBJ_INFO(info)

#define BINARY_READ 							"rb"
#define BINARY_WRITE							"wb"
#define TEXT_READ								"r"
#define TEXT_WRITE								"w"
#define TEXT_APPEND 							"a"

#define PIM_FILE_OPEN(fps, fp, path, arg)		{ if((fp=fopen(path, arg))!=NULL) fps=(FILEfpState)fp; else fps=(FILEfpState)NULL; }
#define PIM_FILE_CLOSE(fps, fp) 				{ fclose(fp); fps=NULL; }
#if 0
#define PIM_FILE_END(n, fp)						{if(n==DBG_PRN) {if((gsz=strlen(pDbgData))>0) { fwrite( pDbgData, 1, gsz, fp); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); }} if(n==RST_PRN) {if((gsz=strlen(pRstData))>0) { fwrite( pRstData, 1, gsz, fp); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); }} if(n==LOG_PRN) { if((gsz=strlen(pLogData))>0) { fwrite( pLogData, 1, gsz, fp); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); }} }
#else
#define PIM_FILE_END(n, fp)						
#endif

#define PIM_MEM_ALLOC(sz)						malloc(sz)
#define PIM_MEM_FREE(mp)						free(mp)
#define FILE_GETSTRING(buf, n, fp)				fgets(buf, n, fp)

#define PIM_FILE_WRITE(buf,s1,s2, fp)			fwrite(buf, s1, s2, fp)
#if 0
#define FILE_PRINT(fp, fmt, arg)				fprintf(fp, fmt, arg)
#define RST_FILE_PRINT(fp, fmt, arg)        	{if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,arg); gsz=strlen(tLn); if((gRstCnt+gsz)>= sizeof(pRstData))  { gsz = gRstCnt; fwrite(pRstData, 1, gsz, fp); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); } gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz; }
#define DBG_FILE_PRINT(fp, fmt, arg)			{if(gDbgCnt==0) { memset(pDbgData, 0x00, sizeof(pDbgData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,arg); gsz=strlen(tLn); if((gDbgCnt+gsz)>= sizeof(pDbgData))  { gsz = gDbgCnt; fwrite(pDbgData, 1, gsz, fp); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); } gsz=strlen(tLn); strncat(pDbgData, tLn, gsz); gDbgCnt += gsz; }
#define LOG_FILE_PRINT(fp, fmt, arg)			{if(gLogCnt==0) { memset(pLogData, 0x00, sizeof(pLogData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,arg); gsz=strlen(tLn); if((gLogCnt+gsz)>= sizeof(pLogData))  { gsz = gLogCnt; fwrite(pLogData, 1, gsz, fp); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); } gsz=strlen(tLn); strncat(pLogData, tLn, gsz); gLogCnt += gsz; }	

#define DBG_PRINT(fmt, arg) 					{if(CheckDbgPrintOnOff()) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); DBG_FILE_PRINT(gmotfp, fmt, arg); }}}
#define ERR_PRINT(fmt, arg) 					{ gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); /* fprintf(gmotfp,"ERROR : [ %s() ] [ #%d ] : ", __FUNCTION__, __LINE__);*/	DBG_FILE_PRINT(gmotfp,fmt,arg); }else { /* printf("ERROR : [ %s() ] [ #%d ] : ", __FUNCTION__, __LINE__); */}}
#define LOG_PRINT(fmt, arg)					    { gtmp=CheckLogPrintOnOff(); if(gtmp==1) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); LOG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }
#else
#define FILE_PRINT								WIN_FILE_PRINT
#define RST_FILE_PRINT					       	WIN_RST_FILE_PRINT
#define DBG_FILE_PRINT							WIN_DBG_FILE_PRINT
#define LOG_FILE_PRINT							WIN_LOG_FILE_PRINT

#define DBG_PRINT 								WIN_DBG_PRINT
#define ERR_PRINT 								WIN_ERR_PRINT
#define LOG_PRINT								WIN_LOG_PRINT
#endif
#define FILE_GETSIZE(fsz, fi, fn)				{ fseek(fi,0, SEEK_END); fsz = ftell(fi); rewind(fi); }
#define FILE_READ(fi,fsz, dst)					{ fread(dst,1, fsz, fi); }
#define PIM_MEMCPY(d, s , sz)					memcpy(d, s, sz)
#define PIM_STRCPY(d,s)							strcpy(d,s)
#define PIM_FILE_SEEK(f,o,w)					fseek(f,o,w)
#define PIM_STRCAT(d,s)                         strcat(d,s)

#define DEFINE_TIMEVARIABLE(t)					
#define GET_DATETIME(t) 						
#define GET_YEAR(t) 							2012
#define GET_MONTH(t)							07
#define GET_DAY(t)								26
#define GET_HOUR(t) 							11
#define GET_MINUTE(t)							27
#define GET_SECOND(t)							45

#define GET_FILENAME(fn)						{ PIM_STRCPY(fn, "SAM_0001.JPG"); }
#define GET_FNo(buf)							{ PIM_STRCPY(buf, "F6.3"); }
#define GET_SHUTTER(buf)						{ PIM_STRCPY(buf, "1/8s"); }
#define GET_ISO(buf)							{ PIM_STRCPY(buf, "ISO1600"); }
#define GET_35FNo(buf)							{ PIM_STRCPY(buf, "24"); }
#define GET_AFSTEP(v)							

#define DFN_STATIC								
#define PIM_STRING_END							1

#define PIM_PTPCSVFile(fn, pT, pD)				{ printf("FN = %s \n", fn); printf(" PTP TITLE = %s \n", pT); printf(" PTP Data = %s \n", pD); }

#define PIM_SSHORT_SWPENDIAN(v)					(short int)v
#define PIM_USHORT_SWPENDIAN(v)					(unsigned short int)v
#define PIM_SINT_SWPENDIAN(v)					(int)v
#define PIM_UINT_SWPENDIAN(v)					(unsigned int)v

#define PIM_SEEK_SET							SEEK_SET
#define PIM_SEEK_CUR							SEEK_CUR
#define PIM_SEEK_END							SEEK_END

///////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

#if defined(__ANDROID_PLATFORM__)
///////////////////////////////////////////////////////////////////////////////////////////////////////
#define __ANDROID_NDK_VER__
#define __ANDROID_NDK_DEBUG__

#if defined(__ANDROID_NDK_DEBUG__)
#include <android/log.h>
#define LOG_TAG "NTI_ALGORITH_TEST"
#endif

typedef FILE *									FILEfp;
typedef FILE 									FILEf;
typedef FILE *									FILEfpState;
typedef long long int 							tINT64;

#define  CPPINST(fp)
#define OBJ_INFO(info)

#define BINARY_READ 							"rb"
#define BINARY_WRITE							"wb"
#define TEXT_READ								"r"
#define TEXT_WRITE								"w"
#define TEXT_APPEND 							"a"

#define PIM_FILE_OPEN(fps, fp, path, args...)	{ if((fp = fopen(path, ##args))!=NULL) fps=(FILEfpState)fp; else fps=NULL; }
#define PIM_FILE_CLOSE(fps, fp) 				{ fclose(fp); fps=NULL; }
#define PIM_FILE_END(n, fp)						{if(n==DBG_PRN) {if((gsz=strlen(pDbgData))>0) { fwrite( pDbgData, 1, gsz, fp); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); }} if(n==RST_PRN) {if((gsz=strlen(pRstData))>0) { fwrite( pRstData, 1, gsz, fp); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); }} if(n==LOG_PRN) { if((gsz=strlen(pLogData))>0) { fwrite( pLogData, 1, gsz, fp); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); }} }

#define PIM_MEM_ALLOC(sz)						malloc(sz)
#define PIM_MEM_FREE(mp)						free(mp)
#define FILE_GETSTRING(buf, n, fp)				fgets(buf, n, fp)

#define PIM_FILE_WRITE(buf,s1,s2, fp)			fwrite(buf, s1, s2, fp)
#define FILE_PRINT(fp, fmt, args...)			fprintf(fp, fmt, ##args)
#define RST_FILE_PRINT(fp, fmt, args...)        {if(gRstPrintOpt==0) { if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gRstCnt+gsz)>= sizeof(pRstData))  { gsz = gRstCnt; fwrite(pRstData, 1, gsz, fp); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); } gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz; } else if(gRstPrintOpt==1) {FILE_PRINT(fp, fmt, ##args);} else if(gRstPrintOpt==2) { if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz; }}
#define DBG_FILE_PRINT(fp, fmt, args...)		{if(gDbgCnt==0) { memset(pDbgData, 0x00, sizeof(pDbgData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gDbgCnt+gsz)>= sizeof(pDbgData))  { gsz = gDbgCnt; fwrite(pDbgData, 1, gsz, fp); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); } gsz=strlen(tLn); strncat(pDbgData, tLn, gsz); gDbgCnt += gsz; }
#define LOG_FILE_PRINT(fp, fmt, args...)		{if(gLogCnt==0) { memset(pLogData, 0x00, sizeof(pLogData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gLogCnt+gsz)>= sizeof(pLogData))  { gsz = gLogCnt; fwrite(pLogData, 1, gsz, fp); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); } gsz=strlen(tLn); strncat(pLogData, tLn, gsz); gLogCnt += gsz; }	

#if 1
#define DBG_PRINT(fmt, args...) 				{ gtmp=CheckDbgPrintOnOff(); if(gtmp==1) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); DBG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }
#define ERR_PRINT(fmt, args...) 				DBG_PRINT(fmt, ##args)
#define LOG_PRINT(fmt, args...)					{ gtmp=CheckLogPrintOnOff(); if(gtmp==1) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); LOG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }
#else
#define DBG_PRINT(fmt, args...) 				printf(fmt, ##args)
#define ERR_PRINT(fmt, args...) 				printf(fmt, ##args)
#define LOG_PRINT(fmt, args...)					printf(fmt, ##args)
#endif


#define FILE_GETSIZE(fsz, fi, fn)				{ fseek(fi,0, SEEK_END); fsz = ftell(fi); rewind(fi); }
#define FILE_READ(fi,fsz, dst)					{ fread(dst,1, fsz, fi); }
#define PIM_MEMCPY(d, s , sz)					memcpy(d, s, sz)
#define PIM_STRCPY(d,s)							strcpy(d,s)
#define PIM_FILE_SEEK(f,o,w)					fseek(f,o,w)
#define PIM_STRCAT(d,s)                         strcat(d,s)

#define DEFINE_TIMEVARIABLE(t)					struct timeval stval; struct tm* t
#define GET_DATETIME(t) 						gettimeofday(&stval, 0); t = localtime(&stval.tv_sec)
#define GET_YEAR(t) 							t->tm_year
#define GET_MONTH(t)							t->tm_mon
#define GET_DAY(t)								t->tm_mday
#define GET_HOUR(t) 							t->tm_hour
#define GET_MINUTE(t)							t->tm_min
#define GET_SECOND(t)							t->tm_sec

#define GET_FILENAME(fn)						
#define GET_FNo(buf)							
#define GET_SHUTTER(buf)						
#define GET_ISO(buf)							
#define GET_35FNo(buf)							
#define GET_AFSTEP(v)							v = gMotExifInfo.iAfStep

#define DFN_STATIC								
#define PIM_STRING_END							0

#define PIM_PTPCSVFile(fn, pT, pD)				

#define PIM_SSHORT_SWPENDIAN(v)					(short int)v
#define PIM_USHORT_SWPENDIAN(v)					(unsigned short int)v
#define PIM_SINT_SWPENDIAN(v)					(int)v
#define PIM_UINT_SWPENDIAN(v)					(unsigned int)v

#define PIM_SEEK_SET							SEEK_SET
#define PIM_SEEK_CUR							SEEK_CUR
#define PIM_SEEK_END							SEEK_END

///////////////////////////////////////////////////////////////////////////////////////////////////////
#endif


#if defined(__TIZEN_PLATFORM__)
///////////////////////////////////////////////////////////////////////////////////////////////////////
typedef FILE *								FILEfp;
typedef FILE 									FILEf;
typedef FILE *								FILEfpState;
typedef long long int 							tINT64;

#define CPPINST(fp)
#define OBJ_INFO(info)

#define BINARY_READ 							"rb"
#define BINARY_WRITE							"wb"
#define TEXT_READ								"r"
#define TEXT_WRITE								"w"
#define TEXT_APPEND 							"a"

#define PIM_FILE_OPEN(fps, fp, path, args...)	{ if((fp = fopen(path, ##args))!=NULL) fps=(FILEfpState)fp; else fps=NULL; }
#define PIM_FILE_CLOSE(fps, fp) 				{ fclose(fp); fps=NULL; }
#define PIM_FILE_END(n, fp)						{if(n==DBG_PRN) {if((gsz=strlen(pDbgData))>0) { fwrite( pDbgData, 1, gsz, fp); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); }} if(n==RST_PRN) {if((gsz=strlen(pRstData))>0) { fwrite( pRstData, 1, gsz, fp); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); }} if(n==LOG_PRN) { if((gsz=strlen(pLogData))>0) { fwrite( pLogData, 1, gsz, fp); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); }} }

#define PIM_MEM_ALLOC(sz)						malloc(sz)
#define PIM_MEM_FREE(mp)						free(mp)
#define FILE_GETSTRING(buf, n, fp)				fgets(buf, n, fp)

#define PIM_FILE_WRITE(buf,s1,s2, fp)			fwrite(buf, s1, s2, fp)
#define FILE_PRINT(fp, fmt, args...)			fprintf(fp, fmt, ##args)
#define RST_FILE_PRINT(fp, fmt, args...)        {if(gRstPrintOpt==0) { if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gRstCnt+gsz)>= sizeof(pRstData))  { gsz = gRstCnt; fwrite(pRstData, 1, gsz, fp); gRstCnt=0; memset(pRstData, 0x00, sizeof(pRstData)); } gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz; } else if(gRstPrintOpt==1) {FILE_PRINT(fp, fmt, ##args);} else if(gRstPrintOpt==2) { if(gRstCnt==0) { memset(pRstData, 0x00, sizeof(pRstData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); strncat(pRstData, tLn, gsz); gRstCnt += gsz; }}
#define DBG_FILE_PRINT(fp, fmt, args...)		{if(gDbgCnt==0) { memset(pDbgData, 0x00, sizeof(pDbgData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gDbgCnt+gsz)>= sizeof(pDbgData))  { gsz = gDbgCnt; fwrite(pDbgData, 1, gsz, fp); gDbgCnt=0; memset(pDbgData, 0x00, sizeof(pDbgData)); } gsz=strlen(tLn); strncat(pDbgData, tLn, gsz); gDbgCnt += gsz; }
#define LOG_FILE_PRINT(fp, fmt, args...)		{if(gLogCnt==0) { memset(pLogData, 0x00, sizeof(pLogData)); } memset(tLn,0x00, sizeof(tLn)); sprintf(tLn,fmt,##args); gsz=strlen(tLn); if((gLogCnt+gsz)>= sizeof(pLogData))  { gsz = gLogCnt; fwrite(pLogData, 1, gsz, fp); gLogCnt=0; memset(pLogData, 0x00, sizeof(pLogData)); } gsz=strlen(tLn); strncat(pLogData, tLn, gsz); gLogCnt += gsz; }	

#define DBG_PRINT(fmt, args...) 				{ gtmp=CheckDbgPrintOnOff(); if(gtmp==1) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); DBG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { gmotfps=GetDbgFpState(); if(gmotfps) { gmotfp=GetDbgFp(); FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }
#define ERR_PRINT(fmt, args...) 				DBG_PRINT(fmt, ##args)
#define LOG_PRINT(fmt, args...)					{ gtmp=CheckLogPrintOnOff(); if(gtmp==1) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); LOG_FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==2) { gmotfps=GetLogFpState(); if(gmotfps) { gmotfp=GetLogFp(); FILE_PRINT(gmotfp, fmt, ##args); }} if(gtmp==4) { printf(fmt, ##args);}  }

#define FILE_GETSIZE(fsz, fi, fn)				{ fseek(fi,0, SEEK_END); fsz = ftell(fi); rewind(fi); }
#define FILE_READ(fi,fsz, dst)					{ fread(dst,1, fsz, fi); }
#define PIM_MEMCPY(d, s , sz)					memcpy(d, s, sz)
#define PIM_STRCPY(d,s)							strcpy(d,s)
#define PIM_FILE_SEEK(f,o,w)					fseek(f,o,w)
#define PIM_STRCAT(d,s)                         strcat(d,s)

#define DEFINE_TIMEVARIABLE(t)					struct timeval stval; struct tm* t
#define GET_DATETIME(t) 						gettimeofday(&stval, 0); t = localtime(&stval.tv_sec)
#define GET_YEAR(t) 							t->tm_year
#define GET_MONTH(t)							t->tm_mon
#define GET_DAY(t)								t->tm_mday
#define GET_HOUR(t) 							t->tm_hour
#define GET_MINUTE(t)							t->tm_min
#define GET_SECOND(t)							t->tm_sec

#define GET_FILENAME(fn)						sprintf(fn, "%s",gMotExifInfo.chFileName)
#define GET_FNo(buf)							sprintf(buf,"%s",gMotExifInfo.chFNo)
#define GET_SHUTTER(buf)						sprintf(buf,"%s",gMotExifInfo.chStrSpeed)
#define GET_ISO(buf)							sprintf(buf,"%s",gMotExifInfo.chISO)
#define GET_35FNo(buf)							sprintf(buf,"%s",gMotExifInfo.ch35mmF)
#define GET_AFSTEP(v)							v = gMotExifInfo.iAfStep

#define DFN_STATIC								
#define PIM_STRING_END							0

#define PIM_PTPCSVFile(fn, pT, pD)				//{ CProdctionCSV CsvFile; CsvFile.Create(fn, pT); CsvFile.Write("%s", pD); CsvFile.Close(); }

#define PIM_SSHORT_SWPENDIAN(v)					(short int)v
#define PIM_USHORT_SWPENDIAN(v)					(unsigned short int)v
#define PIM_SINT_SWPENDIAN(v)					(int)v
#define PIM_UINT_SWPENDIAN(v)					(unsigned int)v

#define PIM_SEEK_SET							SEEK_SET
#define PIM_SEEK_CUR							SEEK_CUR
#define PIM_SEEK_END							SEEK_END

///////////////////////////////////////////////////////////////////////////////////////////////////////
#endif



#endif

