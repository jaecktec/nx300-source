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

#include <linux/version.h>
#include <linux/module.h>
#include <linux/init.h>

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_data.h"
#include "exfat_oal.h"

#include "exfat_part.h"
#include "exfat_nls.h"
#include "exfat_api.h"
#include "exfat_super.h"
#include "exfat.h"

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

/*----------------------------------------------------------------------*/
/*  Global Variable Definitions                                         */
/*----------------------------------------------------------------------*/

extern FS_STRUCT_T      fs_struct[];

extern struct semaphore z_sem;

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

INT32 FsInit(void)
{
    INT32 i;
    
    /* initialize all volumes as un-mounted */
    for (i = 0; i < MAX_DRIVE; i++) {
        fs_struct[i].mounted = FALSE;
        fs_struct[i].sb = NULL;
        sm_init(&(fs_struct[i].v_sem));
    }

    return(ffsInit());
}

INT32 FsShutdown(void)
{
    INT32 i;
    
    /* unmount all volumes */
    for (i = 0; i < MAX_DRIVE; i++) {
        if (!fs_struct[i].mounted) continue;
        
        ffsUmountVol(fs_struct[i].sb);
    }
    
    return(ffsShutdown());
}

/*----------------------------------------------------------------------*/
/*  Volume Management Functions                                         */
/*----------------------------------------------------------------------*/

/* FsMountVol : mount the file system volume */
INT32 FsMountVol(struct super_block *sb)
{
    INT32 err, drv;

    sm_P(&z_sem);

    for (drv = 0; drv < MAX_DRIVE; drv++) {
        if (!fs_struct[drv].mounted) break;
    }

    if (drv >= MAX_DRIVE) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[drv].v_sem));

    err = ffsMountVol(sb, drv);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[drv].v_sem));
    
    if (!err) {
        fs_struct[drv].mounted = TRUE;
        fs_struct[drv].sb = sb;
    }
    
    sm_V(&z_sem);

    return(err);
} /* end of FsMountVol */

/* FsUmountVol : unmount the file system volume */
INT32 FsUmountVol(struct super_block *sb)
{
    INT32 err;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    sm_P(&z_sem);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsUmountVol(sb);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    fs_struct[p_fs->drv].mounted = FALSE;
    fs_struct[p_fs->drv].sb = NULL;

    sm_V(&z_sem);

    return(err);
} /* end of FsUmountVol */

/* FsGetVolInfo : get the information of a file system volume */
INT32 FsGetVolInfo(struct super_block *sb, VOL_INFO_T *info)
{
    INT32 err;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of pointer parameters */
    if (info == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsGetVolInfo(sb, info);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsGetVolInfo */

/* FsSyncVol : synchronize a file system volume */
INT32 FsSyncVol(struct super_block *sb, INT32 do_sync)
{
    INT32 err;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsSyncVol(sb, do_sync);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsSyncVol */

/*----------------------------------------------------------------------*/
/*  File Operation Functions                                            */
/*----------------------------------------------------------------------*/

/* FsCreateFile : create a file */
INT32 FsLookupFile(struct inode *dir_inode, UINT8 *name, FILE_ID_T *fid)
{
    INT32 err;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of pointer parameters */
    if ((fid == NULL) || (name == NULL) || (STRLEN((INT8 *) name) == 0))
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsLookupFile(dir_inode, name, fid);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsLookupFile */

/* FsCreateFile : create a file */
INT32 FsCreateFile(struct inode *dir_inode, UINT8 *name, UINT8 mode, FILE_ID_T *fid)
{
    INT32 err;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of pointer parameters */
    if ((fid == NULL) || (name == NULL) || (STRLEN((INT8 *) name) == 0))
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsCreateFile(dir_inode, name, mode, fid);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsCreateFile */

/* FsRemoveFile : remove a file */
INT32 FsRemoveFile(struct inode *dir_inode, FILE_ID_T *fid)
{
    INT32 err;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of the given file id */
    if (fid == NULL) return(FFS_INVALIDFID);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsRemoveFile(dir_inode, fid);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsRemoveFile */

INT32 FsReadFile(struct inode *dir_inode, FILE_ID_T *fid, void *buffer, UINT64 count, UINT64 *rcount)
{
    INT32 err;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of the given file id */
    if (fid == NULL) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (buffer == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsReadFile(dir_inode, fid, buffer, count, rcount);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsWriteFile */

INT32 FsWriteFile(struct inode *dir_inode, FILE_ID_T *fid, void *buffer, UINT64 count, UINT64 *wcount)
{
    INT32 err;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of the given file id */
    if (fid == NULL) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if (buffer == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsWriteFile(dir_inode, fid, buffer, count, wcount);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsWriteFile */

/* FsMoveFile : move(rename) a old file into a new file */
INT32 FsMoveFile(struct inode *olddir_inode, FILE_ID_T *fid, struct inode *newdir_inode, UINT8 *new_name)
{
    INT32 err;
    struct super_block *sb = olddir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of the given file id */
    if (fid == NULL) return(FFS_INVALIDFID);

    /* check the validity of pointer parameters */
    if ((new_name == NULL) || (STRLEN((INT8 *) new_name) == 0)) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsMoveFile(olddir_inode, fid, newdir_inode, new_name);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsMoveFile */

/* FsCombineFile : attach an existing file to the target file */
INT32 FsCombineFile(struct inode *inode, struct inode *old_inode)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsCombineFile(inode, old_inode);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsCombineFile */

/* FsDivideFile : detach a new file from the target file */
INT32 FsDivideFile(struct inode *inode, struct inode *new_inode, UINT64 offset)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsDivideFile(inode, new_inode, offset);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsDivideFile */

INT32 FsInsertChain(struct inode *inode, UINT32 clu_offset, UINT32 count, UINT32 *icount)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of pointer parameters */
    if (icount == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsInsertChain(inode, clu_offset, count, icount);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsInsertChain */

INT32 FsDeleteChain(struct inode *inode, UINT32 clu_offset, UINT32 count, UINT32 *dcount)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of pointer parameters */
    if (dcount == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsDeleteChain(inode, clu_offset, count, dcount);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsDeleteChain */

/* FsTruncateFile : resize the file length */
INT32 FsTruncateFile(struct inode *inode, UINT64 new_size)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsTruncateFile(inode, new_size);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsTruncateFile */

/* FsSetAttr : set the attribute of a given file */
INT32 FsSetAttr(struct inode *inode, UINT32 attr)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsSetAttr(inode, attr);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsSetAttr */

/* FsReadStat : get the information of a given file */
INT32 FsReadStat(struct inode *inode, DIR_ENTRY_T *info)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsGetStat(inode, info);
    
    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsReadStat */

/* FsWriteStat : set the information of a given file */
INT32 FsWriteStat(struct inode *inode, DIR_ENTRY_T *info)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsSetStat(inode, info);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsWriteStat */

/* FsMapCluster : return the cluster number in the given cluster offset */
INT32 FsMapCluster(struct inode *inode, INT32 clu_offset, UINT32 *clu)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of pointer parameters */
    if (clu == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsMapCluster(inode, clu_offset, clu);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);    
} /* end of FsMapCluster */

/*----------------------------------------------------------------------*/
/*  Directory Operation Functions                                       */
/*----------------------------------------------------------------------*/

/* FsCreateDir : create(make) a directory */
INT32 FsCreateDir(struct inode *inode, UINT8 *path, FILE_ID_T *fid)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of pointer parameters */
    if ((fid == NULL) || (path == NULL) || (STRLEN((INT8 *) path) == 0)) 
        return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsCreateDir(inode, path, fid);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsCreateDir */

/* FsRemoveDir : remove a directory */
INT32 FsRemoveDir(struct inode *dir_inode, FILE_ID_T *fid)
{
    INT32 err;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of the given file id */
    if (fid == NULL) return(FFS_INVALIDFID);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsRemoveDir(dir_inode, fid);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsRemoveDir */

/* FsReadDir : read a directory entry from the opened directory */
INT32 FsReadDir(struct inode *inode, DIR_ENTRY_T *dir_entry)
{
    INT32 err;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of pointer parameters */
    if (dir_entry == NULL) return(FFS_ERROR);

    /* acquire the lock for file system critical section */
    sm_P(&(fs_struct[p_fs->drv].v_sem));

    err = ffsReadDir(inode, dir_entry);

    /* release the lock for file system critical section */
    sm_V(&(fs_struct[p_fs->drv].v_sem));

    return(err);
} /* end of FsReadDir */

EXPORT_SYMBOL(FsMountVol);
EXPORT_SYMBOL(FsUmountVol);
EXPORT_SYMBOL(FsGetVolInfo);
EXPORT_SYMBOL(FsSyncVol);
EXPORT_SYMBOL(FsLookupFile);
EXPORT_SYMBOL(FsCreateFile);
EXPORT_SYMBOL(FsRemoveFile);
EXPORT_SYMBOL(FsReadFile);
EXPORT_SYMBOL(FsWriteFile);
EXPORT_SYMBOL(FsMoveFile);
EXPORT_SYMBOL(FsCombineFile);
EXPORT_SYMBOL(FsDivideFile);
EXPORT_SYMBOL(FsInsertChain);
EXPORT_SYMBOL(FsDeleteChain);
EXPORT_SYMBOL(FsTruncateFile);
EXPORT_SYMBOL(FsSetAttr);
EXPORT_SYMBOL(FsReadStat);
EXPORT_SYMBOL(FsWriteStat);
EXPORT_SYMBOL(FsMapCluster);
EXPORT_SYMBOL(FsCreateDir);
EXPORT_SYMBOL(FsRemoveDir);
EXPORT_SYMBOL(FsReadDir);

static int __init init_exfat_core(void)
{
    int err;

    err = FsInit();
    if (err) {
        if (err == FFS_MEMORYERR) 
            return -ENOMEM;
        else 
            return -EIO;
    }

    return 0;
}

static void __exit exit_exfat_core(void)
{
    FsShutdown();
}

module_init(init_exfat_core);
module_exit(exit_exfat_core);

MODULE_LICENSE("GPL");

/*======================================================================*/
/*  Local Function Definitions                                          */
/*======================================================================*/

/* end of exfat_api.c */
