/**
* This program is subject to copyright protection in
* accordance with the applicable law. It must not, except
* where allowed by law, by any means or in any form be
* reproduced, distributed or lent. Moreover, no part
* of the program may be used, viewed, printed, disassembled
* or otherwise interfered with in any form, except where
* allowed by law, without the express written consent
* of the copyright holder.
*
* Copyright (C) 2004 Samsung Elec
* All Rights Reserved.
*/

/*! @file		upnp_fileio.h
*	@brief		Header file for file io functions
*	@version	1.0
*	@date		2/2006
*/

#ifndef UPNP_FILEIO_H
#define UPNP_FILEIO_H

#include "upnp_compatibility_layer.h"

#if defined(_VXWORKS)
#if defined( _USE_TFS4_FILE_SYSTEM_)
	#include "DataType.h"
	#include "tfs4_api.h"
#elif defined(_USE_FMEDIA_FILE_SYSTEM_)
#include "DataType.h"
#include <fmedia_IO.h>
#else
#include <OSAbstraction.h>
#endif
#endif

typedef struct st_UPNP_PARTIALFILE {
	char *strFilename;
	longlong tv_size;
	struct st_UPNP_PARTIALFILE *pNext;
} UPNP_PARTIALFILE;

typedef struct st_UPNP_FILE {

#if defined TV_OSCL
	Oscl_File *fd;
#elif defined TV_WINCE
	HANDLE	fd;
#elif defined _EXCAM && (defined(_USE_TFS4_FILE_SYSTEM_) || defined(_USE_FMEDIA_FILE_SYSTEM_))
//	HANDLE fd;
	int fd;
#elif defined _EXCAM && (!defined(_USE_TFS4_FILE_SYSTEM_) || !defined(_USE_FMEDIA_FILE_SYSTEM_))
        PCFile* fd;
#elif defined(_USE_TFS4_FILE_SYSTEM_) || defined(_USE_TFS4_FILE_SYSTEM_)
	int fd;
#elif defined(_VXWORKS)
        PCFile* fd;
#elif defined(_LINUX)
// edward 2012.08.06 code fix for porting from D3 to linux
	int fd;
#endif
	int bStaticFile; // set to 0 for dynamic / growing files
	longlong tv_size;
	longlong tv_pos;
	UPNP_PARTIALFILE *pPartial; // for video files which consist of smaller parts (e.g. DVD / vob)
	UPNP_PARTIALFILE *pCurrentPartial;
} UPNP_FILE;

typedef struct st_UPNP_FILE_STAT {
	upnp_time_t tv_ctime;
	upnp_time_t tv_mtime;
	upnp_time_t tv_atime;
	longlong tv_size;
	int tv_mode;
} UPNP_FILE_STAT;

typedef struct st_UPNP_FINDFILE {
#if defined TV_OSCL
	Oscl_FileFind *filefind;
#else
	long nHandle;
#endif
	char *strPath;
	char *strFilename;
	char *strShortFilename;
	int bIsDir;
	int bIsLink;
} UPNP_FINDFILE;

UPNP_FILE *upnp_file_open_read(char *strFilename);

UPNP_FILE *upnp_file_open_write(char *strFilename);

UPNP_FILE *upnp_file_open_append(char *strFilename);

void upnp_file_close(UPNP_FILE *pFile);

int upnp_file_stat(char *strFilename,UPNP_FILE_STAT *pUPnPFileStat);

longlong upnp_file_seek(UPNP_FILE *pFile,longlong nDestination,seek_t nSeekFlag);

int upnp_file_read(UPNP_FILE *pFile,char *strBuffer,unsigned int nBytes);

int upnp_file_write(UPNP_FILE *pFile,char *strBuffer,unsigned int nBytes);

int upnp_file_eof(UPNP_FILE *pFile);

char *upnp_file_gets(char *strLine,unsigned int nLen,UPNP_FILE *pFile);

int upnp_file_mkdir(char *strDir);

int upnp_file_unlink(char *strFilename);

//int upnp_file_rename(char *oldname, char *newname);


//UPNP_FINDFILE *upnp_file_find_first_file(char *strDir);

//UPNP_FINDFILE *upnp_file_find_next_file(UPNP_FINDFILE *nHandle);

void upnp_file_find_close(UPNP_FINDFILE *nHandle);

#ifdef UPNP_MEDIASERVER

// media file functions which treat e.g. DVDs as one big file
int upnp_mediafile_stat(char *strFilename,UPNP_FILE_STAT *pUPnPFileStat);

UPNP_FILE *upnp_mediafile_open_read(char *strFilename);

longlong upnp_mediafile_seek(UPNP_FILE *pFile,longlong nDestination,seek_t nSeekFlag);

int upnp_mediafile_read(UPNP_FILE *pFile,char *strBuffer,unsigned int nBytes);

#endif

//char *upnp_file_fullpath(char *strFile);

void upnp_file_empty_dir(char *strDir);

#endif

