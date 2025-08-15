/*
 *  Copyright (C) 2012-2013 Samsung Electronics Co., Ltd.
 *
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License
 *  as published by the Free Software Foundation; either version 2
 *  of the License, or (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 */

#ifndef _EXFAT_API_H
#define _EXFAT_API_H

#include "exfat_config.h"
#include "exfat_global.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

/* FAT types */
#define FAT12                   0x01    // FAT12
#define FAT16                   0x0E    // Win95 FAT16 (LBA)
#define FAT32                   0x0C    // Win95 FAT32 (LBA)
#define EXFAT                   0x07    // exFAT

/* file name lengths */
#define MAX_CHARSET_SIZE        3       // max size of multi-byte character
#define MAX_PATH_DEPTH          15      // max depth of path name
#define MAX_NAME_LENGTH         256     // max len of file name including NULL
#define MAX_PATH_LENGTH         260     // max len of path name including NULL
#define DOS_NAME_LENGTH         11      // DOS file name length excluding NULL
#define DOS_PATH_LENGTH         80      // DOS path name length excluding NULL

/* file creation & open modes */
#define FM_CREATE               0x01
#define FM_READ                 0x02
#define FM_WRITE                0x04
#define FM_OVERWRITE            0x08
#define FM_APPEND               0x10
#define FM_SYMLINK              0x40

/* file attributes */
#define ATTR_NORMAL             0x0000
#define ATTR_READONLY           0x0001
#define ATTR_HIDDEN             0x0002
#define ATTR_SYSTEM             0x0004
#define ATTR_VOLUME             0x0008
#define ATTR_SUBDIR             0x0010
#define ATTR_ARCHIVE            0x0020
#define ATTR_SYMLINK            0x0040
#define ATTR_EXTEND             0x000F

/* seek positions */
#ifdef SEEK_SET
	#undef SEEK_SET
#endif	
#define SEEK_SET                0x00
#ifdef SEEK_CUR
	#undef SEEK_CUR
#endif	
#define SEEK_CUR                0x01
#ifdef SEEK_END
	#undef SEEK_END
#endif	
#define SEEK_END                0x02

/* return values */
#define FFS_SUCCESS             0
#define FFS_MEDIAERR            1
#define FFS_FORMATERR           2
#define FFS_MOUNTED             3
#define FFS_NOTMOUNTED          4
#define FFS_ALIGNMENTERR        5
#define FFS_SEMAPHOREERR        6
#define FFS_INVALIDPATH         7
#define FFS_INVALIDFID          8
#define FFS_NOTFOUND            9
#define FFS_FILEEXIST           10
#define FFS_PERMISSIONERR       11
#define FFS_NOTOPENED           12
#define FFS_MAXOPENED           13
#define FFS_FULL                14
#define FFS_EOF                 15
#define FFS_DIRBUSY             16
#define FFS_MEMORYERR           17
#define FFS_TOO_FEW_SEC         18
#define FFS_TOO_FEW_CLU         19
#define FFS_TOO_MANY_CLU        20
#define FFS_ERROR               21      // generic error code

/*----------------------------------------------------------------------*/
/*  Type Definitions                                                    */
/*----------------------------------------------------------------------*/

typedef struct{
    UINT16      Year;
    UINT16      Month;
    UINT16      Day;
    UINT16      Hour;
    UINT16      Minute;
    UINT16      Second;
    UINT16      MilliSecond;
} DATE_TIME_T;

typedef struct {
    UINT32       Offset;    // start sector number of the partition
    UINT32       Size;      // in sectors
} PART_INFO_T;

typedef struct {
    UINT32      SecSize;    // sector size in bytes
    UINT32      DevSize;    // block device size in sectors
} DEV_INFO_T;

typedef struct {
    UINT32      FatType;
    UINT32      ClusterSize;
    UINT32      NumClusters;
    UINT32      FreeClusters;
    UINT32      UsedClusters;
} VOL_INFO_T;

typedef struct {
    SINT8       Name[MAX_NAME_LENGTH * MAX_CHARSET_SIZE];
    SINT8       ShortName[DOS_NAME_LENGTH + 2];     // used only for FAT12/16/32, not used for exFAT
    UINT32      Attr;
    UINT64      Size;
    DATE_TIME_T CreateTimestamp;
    DATE_TIME_T ModifyTimestamp;
    DATE_TIME_T AccessTimestamp;
} DIR_ENTRY_T;

typedef struct {
    INT32       FatType;
    INT32       SecSize;
    INT32       CluSize;
    INT32       BlkSize;
    INT32       NumFats;
    UINT32      NumSecs;
    SINT8      *VolLabel;
} VOL_OPTS_T;

typedef struct {
    INT32       FsckMode;
    INT32       RcvrMode;
    INT32       NameCase;
} CHK_OPTS_T;
/*======================================================================*/
/*                                                                      */
/*                     API FUNCTION DECLARATIONS                        */
/*                  (CHANGE THIS PART IF REQUIRED)                      */
/*                                                                      */
/*======================================================================*/

/*----------------------------------------------------------------------*/
/*  External Function Declarations                                      */
/*----------------------------------------------------------------------*/

/* file system initialization & shutdown functions */
INT32 FsInit(VOL_OPTS_T *opts);
INT32 FsShutdown(void);

/* volume management functions */
INT32 FsFormatVol(INT32 dev, INT32 vol, VOL_OPTS_T *opts);
INT32 FsMountVol(INT32 dev, INT32 vol, CHK_OPTS_T *opts);
INT32 FsUmountVol(INT32 dev, INT32 vol);
INT32 FsCheckVol(INT32 dev, INT32 vol);
INT32 FsGetVolInfo(INT32 dev, INT32 vol, VOL_INFO_T *info);
INT32 FsCloseAll(INT32 dev, INT32 vol);
INT32 FsSyncVol(void);

/* file management functions */
INT32 FsCreateFile(UINT32 *fid, SINT8 *path, UINT32 mode);
INT32 FsOpenFile(UINT32 *fid, SINT8 *path, UINT32 mode);
INT32 FsCloseFile(UINT32 fid);

#if (FFS_CONFIG_LEGACY_32BIT_API == 1)
INT32 FsReadFile(UINT32 fid, void *buffer, UINT32 count, UINT32 *rcount);
INT32 FsReadFile64(UINT32 fid, void *buffer, UINT64 count, UINT64 *rcount);
INT32 FsWriteFile(UINT32 fid, void *buffer, UINT32 count, UINT32 *wcount);
INT32 FsWriteFile64(UINT32 fid, void *buffer, UINT64 count, UINT64 *wcount);
INT32 FsSeekFile(UINT32 fid, UINT32 position, INT32 offset, UINT32 *new_pos);
INT32 FsSeekFile64(UINT32 fid, UINT32 position, INT64 offset, UINT64 *new_pos);
INT32 FsGetFileSize(UINT32 fid, UINT32 *size);
INT32 FsGetFileSize64(UINT32 fid, UINT64 *size);
#else
INT32 FsReadFile(UINT32 fid, void *buffer, UINT64 count, UINT64 *rcount);
INT32 FsWriteFile(UINT32 fid, void *buffer, UINT64 count, UINT64 *wcount);
INT32 FsSeekFile(UINT32 fid, UINT32 position, INT64 offset, UINT64 *new_pos);
INT32 FsGetFileSize(UINT32 fid, UINT64 *size);
#endif

INT32 FsTruncateFile(UINT32 fid, UINT64 new_size);
INT32 FsMoveFile(SINT8 *old_path, SINT8 *new_path);
INT32 FsRemoveFile(SINT8 *path);
INT32 FsGetAttr(SINT8 *path, UINT32 *attr);
INT32 FsSetAttr(SINT8 *path, UINT32 attr);
INT32 FsReadStat(SINT8 *path, DIR_ENTRY_T *info);
INT32 FsWriteStat(SINT8 *path, DIR_ENTRY_T *info);

/* directory management functions */
INT32 FsCreateDir(SINT8 *path, UINT32 mode);
INT32 FsOpenDir(UINT32 *did, SINT8 *path);
INT32 FsCloseDir(UINT32 did);
INT32 FsReadDir(UINT32 did, DIR_ENTRY_T *dir_entry);
INT32 FsRewindDir(UINT32 did);
INT32 FsRemoveDir(SINT8 *path);

/* partition management functions */
INT32 FsSetPartition(INT32 dev, INT32 num_vol, PART_INFO_T *vol_spec);
INT32 FsGetPartition(INT32 dev, INT32 *num_vol, PART_INFO_T *vol_spec);
INT32 FsGetDevInfo(INT32 dev, DEV_INFO_T *info);

/* NLS management function */
INT32 FsSetCodepage(INT32 fs_nls, INT32 utf8);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _EXFAT_API_H */

/* end of exfat_api.h */
