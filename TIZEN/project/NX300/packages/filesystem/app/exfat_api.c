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

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_data.h"
#include "exfat_oal.h"

#include "exfat_part.h"
#include "exfat_nls.h"
#include "exfat_api.h"
#include "exfat.h"

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

/*----------------------------------------------------------------------*/
/*  Global Variable Definitions                                         */
/*----------------------------------------------------------------------*/

/*----------------------------------------------------------------------*/
/*  Local Variable Definitions                                          */
/*----------------------------------------------------------------------*/

/*----------------------------------------------------------------------*/
/*  Local Function Declarations                                         */
/*----------------------------------------------------------------------*/

/*======================================================================*/
/*  Global Function Definitions                                         */
/*    - All functions for global use have same return value format,     */
/*      that is, FFS_SUCCESS on success and several FS error code on    */
/*      various error condition.                                        */
/*======================================================================*/

/*----------------------------------------------------------------------*/
/*  exFAT Filesystem Init & Exit Functions                              */
/*----------------------------------------------------------------------*/

INT32 FsInit(VOL_OPTS_T *opts)
{
    return(ffsInit(opts));
}

INT32 FsShutdown(void)
{
    return(ffsShutdown());
}

/*----------------------------------------------------------------------*/
/*  Volume Management Functions                                         */
/*----------------------------------------------------------------------*/

/* FsFormatVol : format the file system volume */
INT32 FsFormatVol(INT32 dev, INT32 vol, VOL_OPTS_T *opts)
{
    INT32 err; 

    /* check the validity of the given drive volume number */
    if ((vol < 0) || (vol >= MAX_VOLUME)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsFormatVol(dev, vol, opts->FatType, opts->CluSize, opts->NumFats, opts->VolLabel);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsFormatVol */

/* FsMountVol : mount the file system volume */
INT32 FsMountVol(INT32 dev, INT32 vol, CHK_OPTS_T *opts)
{
    INT32 err;

    /* check the validity of the given drive volume number */
    if ((vol < 0) || (vol >= MAX_VOLUME)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsMountVol(dev, vol, opts->FsckMode, opts->RcvrMode, opts->NameCase);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsMountVol */

/* FsUmountVol : unmount the file system volume */
INT32 FsUmountVol(INT32 dev, INT32 vol)
{
    INT32 err;

    /* check the validity of the given drive volume number */
    if ((vol < 0) || (vol >= MAX_VOLUME)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsUmountVol(dev, vol);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsUmountVol */

/* FsCheckVol : check the file system volume */
INT32 FsCheckVol(INT32 dev, INT32 vol)
{
    INT32 err; 

    /* check the validity of the given drive volume number */
    if ((vol < 0) || (vol >= MAX_VOLUME)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsCheckVol(dev, vol);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsCheckVol */

/* FsGetVolInfo : get the information of a file system volume */
INT32 FsGetVolInfo(INT32 dev, INT32 vol, VOL_INFO_T *info)
{
    INT32 err;

    /* check the validity of the given drive volume number */
    if ((vol < 0) || (vol >= MAX_VOLUME)) return(FFS_ERROR);

    /* check the validity of pointer parameters */
    if (info == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsGetVolInfo(dev, vol, info);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsGetVolInfo */

/* FsCloseAll : close all files and directories open in a file system volume */
INT32 FsCloseAll(INT32 dev, INT32 vol)
{
   INT32 err;

    /* check the validity of the given drive volume number */
    if ((vol < 0) || (vol >= MAX_VOLUME)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsCloseAll(dev, vol);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsCloseAll */

/* FsSyncVol : synchronize all file system volumes */
INT32 FsSyncVol(void)
{
    INT32 err;

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsSyncVol();

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsSyncVol */


/*----------------------------------------------------------------------*/
/*  File Operation Functions                                            */
/*----------------------------------------------------------------------*/

/* FsCreateFile : create a file */
INT32 FsCreateFile(UINT32 *fid, SINT8 *path, UINT32 mode)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((fid == NULL) || (path == NULL) || (STRLEN(path) == 0))
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsCreateFile(fid, path, mode);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsCreateFile */

/* FsOpenFile : open a file */
INT32 FsOpenFile(UINT32 *fid, SINT8 *path, UINT32 mode)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((fid == NULL) || (path == NULL) || (STRLEN(path) == 0)) 
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);
        
    err = ffsOpenFile(fid, path, mode);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsOpenFile */

/* FsCloseFile : close a file */
INT32 FsCloseFile(UINT32 fid)
{
    INT32 err;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsCloseFile(fid);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsCloseFile */

#if (FFS_CONFIG_LEGACY_32BIT_API == 1)

/* FsReadFile : read data from a opened file */
INT32 FsReadFile(UINT32 fid, void *buffer, UINT32 count, UINT32 *rcount)
{
    INT32 err;
    UINT64 __rcount;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (buffer == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsReadFile(fid, buffer, count, &__rcount);
    *rcount = (UINT32)__rcount;

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsReadFile */

INT32 FsReadFile64(UINT32 fid, void *buffer, UINT64 count, UINT64 *rcount)
{
    INT32 err;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (buffer == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsReadFile(fid, buffer, count, rcount);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsReadFile */

/* FsWriteFile : write data into a opened file */
INT32 FsWriteFile(UINT32 fid, void *buffer, UINT32 count, UINT32 *wcount)
{
    INT32 err;
    UINT64 __wcount;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (buffer == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsWriteFile(fid, buffer, count, &__wcount);
    *wcount = (UINT32)__wcount;

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsWriteFile */

INT32 FsWriteFile64(UINT32 fid, void *buffer, UINT64 count, UINT64 *wcount)
{
    INT32 err;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (buffer == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsWriteFile(fid, buffer, count, wcount);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsWriteFile */

/* FsSeekFile : move a file pointer of the opened file */
INT32 FsSeekFile(UINT32 fid, UINT32 position, INT32 offset, UINT32 *new_pos)
{
    INT32 err;
    UINT64 __new_pos;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsSeekFile(fid, position, offset, &__new_pos);
    *new_pos = (UINT32)__new_pos;

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsSeekFile */

INT32 FsSeekFile64(UINT32 fid, UINT32 position, INT64 offset, UINT64 *new_pos)
{
    INT32 err;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsSeekFile(fid, position, offset, new_pos);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsSeekFile */

/* FsGetFileSize : get file size */
INT32 FsGetFileSize(UINT32 fid, UINT32 *size)
{
    INT32 err;
    UINT64 __size;
    
    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (size == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsGetFileSize(fid, &__size);
    *size = (UINT32)__size;

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsGetFileSize */

INT32 FsGetFileSize64(UINT32 fid, UINT64 *size)
{
    INT32 err;
    
    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (size == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsGetFileSize(fid, size);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsGetFileSize */

#else /* (FFS_CONFIG_LEGACY_32BIT_API == 0) */

INT32 FsReadFile(UINT32 fid, void *buffer, UINT64 count, UINT64 *rcount)
{
    INT32 err;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (buffer == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsReadFile(fid, buffer, count, rcount);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsReadFile */

INT32 FsWriteFile(UINT32 fid, void *buffer, UINT64 count, UINT64 *wcount)
{
    INT32 err;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (buffer == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsWriteFile(fid, buffer, count, wcount);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsWriteFile */

INT32 FsSeekFile(UINT32 fid, UINT32 position, INT64 offset, UINT64 *new_pos)
{
    INT32 err;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsSeekFile(fid, position, offset, new_pos);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsSeekFile */

INT32 FsGetFileSize(UINT32 fid, UINT64 *size)
{
    INT32 err;
    
    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (size == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsGetFileSize(fid, size);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsGetFileSize */

#endif /* (FFS_CONFIG_LEGACY_32BIT_API == 1) */

/* FsTruncateFile : resize the file length */
INT32 FsTruncateFile(UINT32 fid, UINT64 new_size)
{
    INT32 err;

    /* check the validity of the given file id */
    if (fid >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsTruncateFile(fid, new_size);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsTruncateFile */

/* FsMoveFile : move(rename) a old file into a new file */
INT32 FsMoveFile(SINT8 *old_name, SINT8 *new_name)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((old_name == NULL) || (STRLEN(old_name) == 0)) return(FFS_ERROR);

    /* check the validity of pointer parameters */
    if ((new_name == NULL) || (STRLEN(new_name) == 0)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsMoveFile(old_name, new_name);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsMoveFile */

/* FsRemoveFile : remove a file */
INT32 FsRemoveFile(SINT8 *path)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((path == NULL) || (STRLEN(path) == 0)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsRemoveFile(path);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsRemoveFile */

/* FsGetAttr : get the attribute of a given file */
INT32 FsGetAttr(SINT8 *path, UINT32 *attr)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((path == NULL) || (attr == NULL) || (STRLEN(path) == 0)) 
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsGetAttr(path, attr);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsGetAttr */

/* FsSetAttr : set the attribute of a given file */
INT32 FsSetAttr(SINT8 *path, UINT32 attr)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((path == NULL) || (STRLEN(path) == 0)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsSetAttr(path, attr);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsSetAttr */

/* FsReadStat : get the information of a given file */
INT32 FsReadStat(SINT8 *path, DIR_ENTRY_T *info)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((path == NULL) || (info == NULL) || (STRLEN(path) == 0)) 
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsGetStat(path, info);
    
    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsReadStat */

/* FsWriteStat : set the information of a given file */
INT32 FsWriteStat(SINT8 *path, DIR_ENTRY_T *info)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((path == NULL) || (info == NULL) || (STRLEN(path) == 0)) 
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsSetStat(path, info);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsWriteStat */

/*----------------------------------------------------------------------*/
/*  Directory Operation Functions                                       */
/*----------------------------------------------------------------------*/

/* FsCreateDir : create(make) a directory */
INT32 FsCreateDir(SINT8 *path, UINT32 mode)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((path == NULL) || (STRLEN(path) == 0)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsCreateDir(path, mode);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsCreateDir */

/* FsOpenDir : open a directory */
INT32 FsOpenDir(UINT32 *did, SINT8 *path)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((did == NULL) || (path == NULL) || (STRLEN(path) == 0)) 
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsOpenDir(did, path);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsOpenDir */

/* FsCloseDir : close the opened directory */
INT32 FsCloseDir(UINT32 did)
{
    INT32 err;

    /* check the validity of the given directory id */
    if (did > (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsCloseDir(did);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsCloseDir */

/* FsReadDir : read a directory entry from the opened directory */
INT32 FsReadDir(UINT32 did, DIR_ENTRY_T *dir_entry)
{
    INT32 err;

    /* check the validity of the given directory id */
    if (did > (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (dir_entry == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsReadDir(did, dir_entry);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsReadDir */

/* FsRewindDir : rewind the directory entry pointer */
INT32 FsRewindDir(UINT32 did)
{
    INT32 err;

    /* check the validity of the given directory id */
    if (did >= (UINT32)(MAX_OPEN)) return(FFS_INVALIDFID);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsRewindDir(did);
    
    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsRewindDir */

/* FsRemoveDir : remove a directory */
INT32 FsRemoveDir(SINT8 *path)
{
    INT32 err;

    /* check the validity of pointer parameters */
    if ((path == NULL) || (STRLEN(path) == 0)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsRemoveDir(path);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsRemoveDir */


/*----------------------------------------------------------------------*/
/*  Functions for NLS (National Language Support)                       */
/*----------------------------------------------------------------------*/

/* FsSetCodePage : set current nls */
INT32 FsSetCodepage(INT32 nls, INT32 utf8)
{
    INT32 err;

    /* check the validity of the given codepage number */
    if ((nls > 1258) || ((nls < 1250) && 
        (nls != 874) &&  (nls != 932) && 
        (nls != 936) &&  (nls != 949) && 
        (nls != 950)))
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    if (sem_P() != FFS_SUCCESS) return(FFS_SEMAPHOREERR);

    err = ffsSetCodepage(nls, utf8);

    /* release the lock for file system critical section */
    sem_V();

    return(err);
} /* end of FsSetCodepage */

/*======================================================================*/
/*  Local Function Definitions                                          */
/*======================================================================*/

/* end of exfat_api.c */
