/* Some of the source code in this file came from "linux/fs/fat/misc.c".  */
/*
 *  linux/fs/fat/misc.c
 *
 *  Written 1992,1993 by Werner Almesberger
 *  22/11/2000 - Fixed fat_date_unix2dos for dates earlier than 01/01/1980
 *         and date_dos2unix for date==0 by Igor Zhbanov(bsg@uniyar.ac.ru)
 */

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
#include <linux/buffer_head.h>

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_data.h"
#include "exfat_oal.h"

#include "exfat_blkdev.h"
#include "exfat_cache.h"
#include "exfat_nls.h"
#include "exfat_api.h"
#include "exfat_super.h"
#include "exfat.h"

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

#define THERE_IS_MBR        0   /* if there is no MBR (e.g. memory card),
                                   set this macro to 0 */

#if (THERE_IS_MBR == 1)
#include "exfat_part.h"
#endif

#define MAX_IO_SIZE         (256 * 1024)

#define DELAYED_SYNC        1

#define ELAPSED_TIME        0

#if (ELAPSED_TIME == 1)
#include <linux/time.h>

static UINT32 __t1, __t2;
static UINT32 get_current_msec(void)
{
    struct timeval tm;
    do_gettimeofday(&tm);
    return((UINT32)(tm.tv_sec*1000000 + tm.tv_usec));
}
#define TIME_START()        do {__t1 = get_current_msec();} while (0)
#define TIME_END()          do {__t2 = get_current_msec();} while (0)
#define PRINT_TIME(n)       do {printk("[EXFAT] Elapsed time %d = %d (usec)\n", n, (__t2 - __t1));} while (0)
#else
#define TIME_START()
#define TIME_END()
#define PRINT_TIME(n)
#endif


/*----------------------------------------------------------------------*/
/*  Global Variable Definitions                                         */
/*----------------------------------------------------------------------*/

extern FS_STRUCT_T fs_struct[];

extern UINT8       uni_upcase[];

/*----------------------------------------------------------------------*/
/*  Local Variable Definitions                                          */
/*----------------------------------------------------------------------*/

static UINT8 name_buf[MAX_NAME_LENGTH*MAX_CHARSET_SIZE];

static INT8 *reserved_names[] = {
                "AUX     ", "CON     ", "NUL     ", "PRN     ", 
    "COM1    ", "COM2    ", "COM3    ", "COM4    ",
    "COM5    ", "COM6    ", "COM7    ", "COM8    ", "COM9    ",
    "LPT1    ", "LPT2    ", "LPT3    ", "LPT4    ",
    "LPT5    ", "LPT6    ", "LPT7    ", "LPT8    ", "LPT9    ",
    NULL
};

static UINT8 free_bit[] = {
    0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, /*   0 ~  19 */ 
    0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 5, 0, 1, 0, 2, 0, 1, 0, 3, /*  20 ~  39 */ 
    0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, /*  40 ~  59 */ 
    0, 1, 0, 6, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, /*  60 ~  79 */ 
    0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 5, 0, 1, 0, 2, /*  80 ~  99 */ 
    0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, /* 100 ~ 119 */ 
    0, 1, 0, 2, 0, 1, 0, 7, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, /* 120 ~ 139 */ 
    0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 5, /* 140 ~ 159 */ 
    0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, /* 160 ~ 179 */ 
    0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 6, 0, 1, 0, 2, 0, 1, 0, 3, /* 180 ~ 199 */ 
    0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, /* 200 ~ 219 */ 
    0, 1, 0, 5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, /* 220 ~ 239 */ 
    0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0                 /* 240 ~ 254 */
};

static UINT8 used_bit[] = {
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, /*   0 ~  19 */
    2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 1, 2, 2, 3, 2, 3, 3, 4, /*  20 ~  39 */
    2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, /*  40 ~  59 */
    4, 5, 5, 6, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, /*  60 ~  79 */
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 2, 3, 3, 4, /*  80 ~  99 */
    3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, /* 100 ~ 119 */
    4, 5, 5, 6, 5, 6, 6, 7, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, /* 120 ~ 139 */
    3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, /* 140 ~ 159 */
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, /* 160 ~ 179 */
    4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7, 2, 3, 3, 4, 3, 4, 4, 5, /* 180 ~ 199 */
    3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, /* 200 ~ 219 */
    5, 6, 6, 7, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7, /* 220 ~ 239 */
    4, 5, 5, 6, 5, 6, 6, 7, 5, 6, 6, 7, 6, 7, 7, 8              /* 240 ~ 255 */
};

/*======================================================================*/
/*  Global Function Definitions                                         */
/*======================================================================*/

/* ffsInit : roll back to the initial state of the file system */
INT32 ffsInit(void)
{
    INT32 ret;
    
    ret = bdev_init();
    if (ret) return(ret);

    ret = fs_init();
    if (ret) return(ret);
    
    ret = buf_init();
    if (ret) return(ret);

    return(FFS_SUCCESS);
} /* end of ffsInit */

/* ffsShutdown : make free all memory-alloced global buffers */
INT32 ffsShutdown(void)
{
    INT32 ret;
    
    ret = buf_shutdown();
    if (ret) return(ret);
    
    ret = fs_shutdown();
    if (ret) return(ret);

    ret = bdev_shutdown();
    if (ret) return(ret);
        
    return(FFS_SUCCESS);
} /* end of ffsShutdown */

/* ffsMountVol : mount the file system volume */
INT32 ffsMountVol(struct super_block *sb, INT32 drv)
{
    INT32 i, ret;
#if (THERE_IS_MBR == 1)
    MBR_SECTOR_T *p_mbr;
    PART_ENTRY_T *p_pte;
#endif
    PBR_SECTOR_T *p_pbr;
    struct buffer_head *tmp_bh = NULL;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    //PRINT("[EXFAT] ===== ffsMountVol =====\n");

    p_fs->drv = drv;
    p_fs->dev_ejected = FALSE;

    /* open the block device */
    if (bdev_open(sb)) return(FFS_MEDIAERR);
    
    if (p_bd->sector_size < sb->s_blocksize) 
        return(FFS_MEDIAERR);
    if (p_bd->sector_size > sb->s_blocksize) 
        sb_set_blocksize(sb, p_bd->sector_size);

    /* read Sector 0 */
    sector_read(sb, 0, &tmp_bh, 1);

#if (THERE_IS_MBR == 1)
    if (buf[0] != 0xEB) { 
        /* MBR is read */
        p_mbr = (MBR_SECTOR_T *) tmp_bh->b_data;

        /* check the validity of MBR */
        if (GET16_A(p_mbr->signature) != MBR_SIGNATURE) {
            brelse(tmp_bh);
            bdev_close(sb);
            return(FFS_FORMATERR);
        }
 
        p_pte = (PART_ENTRY_T *) p_mbr->partition + 0;
        p_fs->PBR_sector = GET32(p_pte->start_sector);
        p_fs->num_sectors = GET32(p_pte->num_sectors);

        if (p_fs->num_sectors == 0) {
            brelse(tmp_bh);
            bdev_close(sb);
            return(FFS_ERROR);
        }

        brelse(tmp_bh);
        
        /* read PBR */
        sector_read(sb, p_fs->PBR_sector, &tmp_bh, 1);
    }
    else {
#endif
        /* PRB is read */
        p_fs->PBR_sector = 0;
#if (THERE_IS_MBR == 1)
    }
#endif

    p_pbr = (PBR_SECTOR_T *) tmp_bh->b_data;

    /* check the validity of PBR */
    if (GET16_A(p_pbr->signature) != PBR_SIGNATURE) {
        brelse(tmp_bh);
        bdev_close(sb);
        return(FFS_FORMATERR);
    }
    
    /* fill fs_stuct */
    for (i = 0; i < 53; i++) if (p_pbr->bpb[i]) break;
    
    if (i < 53) {
        if (GET16(p_pbr->bpb+11)) /* num_fat_sectors */
            ret = fat16_mount(sb, p_pbr);
        else
            ret = fat32_mount(sb, p_pbr);
    }
    else {
        ret = exfat_mount(sb, p_pbr);
    }
    
    brelse(tmp_bh);
    
    if (ret) {
        bdev_close(sb);
        return(ret);
    }

    if (p_fs->vol_type == EXFAT) {
        ret = load_alloc_bitmap(sb);
        if (ret) {
            bdev_close(sb);
            return(ret);
        }
    }

    ret = load_upcase_table(sb);
    if (ret) {
        if (p_fs->vol_type == EXFAT) free_alloc_bitmap(sb);
        bdev_close(sb);
        return(ret);
    }
        
    if (p_fs->dev_ejected) {
        if (p_fs->vol_type == EXFAT) free_alloc_bitmap(sb);
        free_upcase_table(sb);
        bdev_close(sb);
        return(FFS_MEDIAERR);
    }

    return(FFS_SUCCESS);
} /* end of ffsMountVol */

/* ffsUmountVol : umount the file system volume */
INT32 ffsUmountVol(struct super_block *sb)
{
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (EXFAT_SB(sb)->buf_inode) {
        fs_sync(sb, 1);
        fs_set_vol_flags(sb, VOL_CLEAN, 1);
    }
    else {
        fs_sync(sb, 0);
        fs_set_vol_flags(sb, VOL_CLEAN, 0);
    }

    if (p_fs->vol_type == EXFAT) free_alloc_bitmap(sb);
    free_upcase_table(sb);

    FAT_release_all(sb);    
    buf_release_all(sb);
 
    /* close the block device */
    bdev_close(sb);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsUmountVol */

/* ffsGetVolInfo : get the information of a file system volume */
INT32 ffsGetVolInfo(struct super_block *sb, VOL_INFO_T *info)
{
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (p_fs->used_clusters == (UINT32) ~0) 
        p_fs->used_clusters = p_fs->count_used_clusters(sb);

    info->FatType = p_fs->vol_type;
    info->ClusterSize = p_fs->cluster_size;
    info->NumClusters = p_fs->num_clusters - 2; /* clu 0 & 1 */
    info->UsedClusters = p_fs->used_clusters;
    info->FreeClusters = info->NumClusters - info->UsedClusters;

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsGetVolInfo */

/* ffsSyncVol : synchronize all file system volumes */
INT32 ffsSyncVol(struct super_block *sb, INT32 do_sync)
{
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* synchronize the file system */
    fs_sync(sb, do_sync);
    fs_set_vol_flags(sb, VOL_CLEAN, do_sync);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsSyncVol */

/*----------------------------------------------------------------------*/
/*  File Operation Functions                                            */
/*----------------------------------------------------------------------*/

/* ffsLookupFile : lookup a file */
INT32 ffsLookupFile(struct inode *dir_inode, UINT8 *name, FILE_ID_T *fid)
{
    INT32 ret, dentry, num_entries;
    BUFID_T sector;
    CHAIN_T dir;
    UNI_NAME_T uni_name;
    DOS_NAME_T dos_name;
    DENTRY_T *ep;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of directory name in the given pathname */
    ret = resolve_path(dir_inode, name, &dir, &uni_name); 
    if (ret) return(ret);
        
    ret = get_num_entries_and_dos_name(sb, &dir, &uni_name, &num_entries, &dos_name);
    if (ret) return(ret);

    /* search the file name for all file types */
    dentry = p_fs->find_dir_entry(sb, &dir, &uni_name, num_entries, &dos_name, TYPE_ALL);
    if (dentry < -1) return(FFS_NOTFOUND);

    fid->dir.dir = dir.dir;
    fid->dir.size = dir.size;
    fid->dir.flags = dir.flags;
    fid->entry = dentry;

    if (dentry == -1) {
        fid->type = TYPE_DIR;
        fid->rwoffset = 0;
        fid->hint_last_off = -1;

        fid->attr = ATTR_SUBDIR;
        fid->flags = 0x01;
        fid->size = 0;
        fid->start_clu = p_fs->root_dir; 
        
        fid->cur_lookup_tbl_size = 1;
        fid->clu_lookup_tbl[0] = fid->start_clu;       
    }
    else {
        ep = get_entry_in_dir(sb, &dir, dentry, &sector);

        fid->type = p_fs->get_entry_type(ep);
        fid->rwoffset = 0;
        fid->hint_last_off = -1;

        fid->attr = p_fs->get_entry_attr(ep);
    
        if (p_fs->vol_type == EXFAT) {
            buf_unlock(sb, sector);            
            ep = get_entry_in_dir(sb, &dir, dentry+1, &sector);
        }
    
        fid->size = p_fs->get_entry_size(ep);
        
        if ((fid->type == TYPE_FILE) && (fid->size == 0)) {
            fid->start_clu = CLUSTER_32(~0);
            fid->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
            fid->cur_lookup_tbl_size = 0;
        }
        else {
            fid->start_clu = p_fs->get_entry_clu0(ep); 
            fid->flags = p_fs->get_entry_flag(ep);
            fid->cur_lookup_tbl_size = 1;
            fid->clu_lookup_tbl[0] = fid->start_clu;
        }
        buf_unlock(sb, sector);
    }
    
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsLookupFile */

/* ffsCreateFile : create a file */
INT32 ffsCreateFile(struct inode *dir_inode, UINT8 *name, UINT8 mode, FILE_ID_T *fid)
{
    INT32 ret/*, dentry*/;
    CHAIN_T dir;
    UNI_NAME_T uni_name;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of directory name in the given pathname */
    ret = resolve_path(dir_inode, name, &dir, &uni_name);
    if (ret) return(ret);

    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    /* create a new file */
    ret = create_file(dir_inode, &dir, &uni_name, mode, fid);

    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsCreateFile */

/* ffsRemoveFile : remove a file */
INT32 ffsRemoveFile(struct inode *dir_inode, FILE_ID_T *fid)
{
    INT32 dentry;
    BUFID_T sector;
    CHAIN_T dir, clu_to_free;
    DENTRY_T *ep;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    dir.dir = fid->dir.dir;
    dir.size = fid->dir.size;
    dir.flags = fid->dir.flags;
    
    dentry = fid->entry;

    ep = get_entry_in_dir(sb, &dir, dentry, &sector);

    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) {
        buf_unlock(sb, sector);
        return(FFS_PERMISSIONERR);
    }
    buf_unlock(sb, sector);
    
    clu_to_free.dir = fid->start_clu;
    clu_to_free.size = (INT32)((fid->size-1) >> p_fs->cluster_size_bits) + 1;
    clu_to_free.flags = fid->flags;
    
    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    /* (1) update the directory entry */
    remove_file(dir_inode, &dir, dentry);
    
    /* (2) free the clusters */
    p_fs->free_cluster(sb, &clu_to_free, 0);

    fid->start_clu = CLUSTER_32(~0);
    fid->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
    fid->size = 0;

    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsRemoveFile */

/* ffsReadFile : read data from a opened file */
INT32 ffsReadFile(struct inode *dir_inode, FILE_ID_T *fid, void *buffer, UINT64 count, UINT64 *rcount)
{
    INT32 offset, sec_offset, clu_offset;
    UINT32 clu, LogSector;
    UINT64 oneblkread, read_bytes;
    struct buffer_head *tmp_bh = NULL;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    /* check if the given file ID is opened */
    if (fid->type != TYPE_FILE)
        return(FFS_PERMISSIONERR);

    if ((count == 0) || (fid->rwoffset >= fid->size)) {
        if (rcount != NULL) *rcount = 0;
        return(FFS_EOF);
    }
    
    if (count > (fid->size - fid->rwoffset))
        count = fid->size - fid->rwoffset;
    
    read_bytes = 0;

    while (count > 0) {
        clu_offset = (INT32)(fid->rwoffset >> p_fs->cluster_size_bits);
        clu = fid->start_clu;

        if (fid->flags == 0x03) {
            clu += clu_offset;
        }
        else {
            /* hint information */
            if ((clu_offset > 0) && (fid->hint_last_off > 0) &&
                (clu_offset >= fid->hint_last_off)) {
                clu_offset -= fid->hint_last_off;
                clu = fid->hint_last_clu;
            }

            while (clu_offset > 0) {
                clu = FAT_read(sb, clu);
                clu_offset--;
            }            
        }

        /* hint information */
        fid->hint_last_off = (INT32)(fid->rwoffset >> p_fs->cluster_size_bits);
        fid->hint_last_clu = clu;

        offset = (INT32)(fid->rwoffset & (p_fs->cluster_size-1)); /* byte offset in cluster   */
        sec_offset = offset >> p_bd->sector_size_bits;            /* sector offset in cluster */
        offset &= p_bd->sector_size_mask;                         /* byte offset in sector    */

        LogSector = START_SECTOR(clu) + sec_offset;

        oneblkread = (UINT64)(p_bd->sector_size - offset);
        if (oneblkread > count) oneblkread = count;

        if ((offset == 0) && (oneblkread == p_bd->sector_size)) {
            sector_read(sb, LogSector, &tmp_bh, 1);
            MEMCPY(((INT8 *) buffer)+read_bytes, ((INT8 *) tmp_bh->b_data), (INT32) oneblkread);
            brelse(tmp_bh);
        } 
        else {
            sector_read(sb, LogSector, &tmp_bh, 1);
            MEMCPY(((INT8 *) buffer)+read_bytes, ((INT8 *) tmp_bh->b_data)+offset, (INT32) oneblkread);
            brelse(tmp_bh);
        }

        count -= oneblkread;
        read_bytes += oneblkread;
        fid->rwoffset += oneblkread;
    } // while (count > 0)
    
    /* set the size of read bytes */
    if (rcount != NULL) *rcount = read_bytes;

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsReadFile */

/* ffsWriteFile : write data into a opened file */
INT32 ffsWriteFile(struct inode *dir_inode, FILE_ID_T *fid, void *buffer, UINT64 count, UINT64 *wcount)
{
    INT32 modified = FALSE, offset, sec_offset, clu_offset;
    INT32 num_clusters, num_alloc, num_alloced = (INT32) ~0;
    UINT32 clu, last_clu, LogSector;
    UINT64 oneblkwrite, write_bytes;
    BUFID_T sector;
    CHAIN_T new_clu;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    struct buffer_head *tmp_bh = NULL;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    /* check if the given file ID is opened */
    if (fid->type != TYPE_FILE)
        return(FFS_PERMISSIONERR);

    if (count == 0) {
        if (wcount != NULL) *wcount = 0; 
        return(FFS_SUCCESS);
    }

    if (fid->rwoffset > fid->size) 
        fid->rwoffset = fid->size;

    fs_set_vol_flags(sb, VOL_DIRTY, 0);

    if (fid->size == 0) num_clusters = 0;
    else num_clusters = (INT32)((fid->size-1) >> p_fs->cluster_size_bits) + 1;

    write_bytes = 0;

    while (count > 0) { 
        clu_offset = (INT32)(fid->rwoffset >> p_fs->cluster_size_bits);
        clu = last_clu = fid->start_clu;

        if (fid->flags == 0x03) {
            if ((clu_offset > 0) && (clu != CLUSTER_32(~0))) {
                last_clu += clu_offset - 1;
            
                if (clu_offset == num_clusters) 
                    clu = CLUSTER_32(~0); 
                else 
                    clu += clu_offset;
            }
        }
        else {
            /* hint information */
            if ((clu_offset > 0) && (fid->hint_last_off > 0) &&
                (clu_offset >= fid->hint_last_off)) {
                clu_offset -= fid->hint_last_off;
                clu = fid->hint_last_clu;
            }

            while ((clu_offset > 0) && (clu != CLUSTER_32(~0))) {
                last_clu = clu;
                clu = FAT_read(sb, clu);
                clu_offset--;
            }
        }

        if (clu == CLUSTER_32(~0)) {
            num_alloc = (INT32)((count-1) >> p_fs->cluster_size_bits) + 1;
            
            new_clu.dir = (last_clu == CLUSTER_32(~0))? CLUSTER_32(~0): last_clu+1;
            new_clu.size = 0;
            new_clu.flags = fid->flags;
                
            /* (1) allocate a chain of clusters */
            num_alloced = p_fs->alloc_cluster(sb, num_alloc, &new_clu);
            if (num_alloced == 0) break;

            /* (2) append to the FAT chain */
            if (last_clu == CLUSTER_32(~0)) {
                if (new_clu.flags == 0x01) fid->flags = 0x01;
                fid->start_clu = new_clu.dir;
                modified = TRUE;
            }
            else {
                if (new_clu.flags != fid->flags) {
                    exfat_chain_cont_cluster(sb, fid->start_clu, num_clusters);
                    fid->flags = 0x01;
                    modified = TRUE;
                }
                if (new_clu.flags == 0x01) FAT_write(sb, last_clu, new_clu.dir);
            }

            num_clusters += num_alloced;            
            clu = new_clu.dir;
        }

        /* hint information */
        fid->hint_last_off = (INT32)(fid->rwoffset >> p_fs->cluster_size_bits);
        fid->hint_last_clu = clu;

        offset = (INT32)(fid->rwoffset & (p_fs->cluster_size-1)); /* byte offset in cluster   */
        sec_offset = offset >> p_bd->sector_size_bits;            /* sector offset in cluster */
        offset &= p_bd->sector_size_mask;                         /* byte offset in sector    */

        LogSector = START_SECTOR(clu) + sec_offset;

        oneblkwrite = (UINT64)(p_bd->sector_size - offset);
        if (oneblkwrite > count) oneblkwrite = count;

        if ((offset == 0) && (oneblkwrite == p_bd->sector_size)) {
            sector_read(sb, LogSector, &tmp_bh, 0);
            MEMCPY(((INT8 *) tmp_bh->b_data), ((INT8 *) buffer)+write_bytes, (INT32) oneblkwrite);
            sector_write(sb, LogSector, tmp_bh, 0);
            brelse(tmp_bh);
        }
        else {
            if ((offset > 0) || ((fid->rwoffset+oneblkwrite) < fid->size)) 
                sector_read(sb, LogSector, &tmp_bh, 1);
            else
                sector_read(sb, LogSector, &tmp_bh, 0);

            MEMCPY(((INT8 *) tmp_bh->b_data)+offset, ((INT8 *) buffer)+write_bytes, (INT32) oneblkwrite);
            sector_write(sb, LogSector, tmp_bh, 0);
            brelse(tmp_bh);
        }

        count -= oneblkwrite;
        write_bytes += oneblkwrite;
        fid->rwoffset += oneblkwrite;
        
        fid->attr |= ATTR_ARCHIVE;
        
        if (fid->size < fid->rwoffset) { 
            fid->size = fid->rwoffset;
            modified = TRUE;
        }
    } // while (count > 0)
    
    /* (3) update the direcoty entry */
    ep = get_entry_in_dir(sb, &(fid->dir), fid->entry, &sector);

    p_fs->set_entry_attr(ep, fid->attr);
    p_fs->set_entry_time(ep, tm_current(&tm), TM_MODIFY);

    if (modified) {    
        if (p_fs->vol_type == EXFAT) {
            buf_modify(sb, sector);
            ep = get_entry_in_dir(sb, &(fid->dir), fid->entry+1, &sector);
        }

        if (p_fs->get_entry_flag(ep) != fid->flags)
            p_fs->set_entry_flag(ep, fid->flags);
            
        if (p_fs->get_entry_size(ep) != fid->size)
            p_fs->set_entry_size(ep, fid->size);

        if (p_fs->get_entry_clu0(ep) != fid->start_clu)
            p_fs->set_entry_clu0(ep, fid->start_clu);
    }
    
    buf_modify(sb, sector);

    if (p_fs->vol_type == EXFAT) 
        update_dir_checksum(sb, &(fid->dir), fid->entry);

    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    /* set the size of written bytes */
    if (wcount != NULL) *wcount = write_bytes;

    if (num_alloced == 0) return(FFS_FULL);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsWriteFile */

/* ffsMoveFile : move(rename) a old file into a new file */
INT32 ffsMoveFile(struct inode *olddir_inode, FILE_ID_T *fid, struct inode *newdir_inode, UINT8 *new_name)
{
    INT32 ret;
    INT32 dentry;
    BUFID_T sector;
    CHAIN_T olddir, newdir;
    UNI_NAME_T uni_name;
    DENTRY_T *ep;
    struct super_block *sb = olddir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    olddir.dir = fid->dir.dir;
    olddir.size = fid->dir.size;
    olddir.flags = fid->dir.flags;
    
    dentry = fid->entry;

    /* check if the old file is "." or ".." */
    if (p_fs->vol_type != EXFAT) {
        if ((olddir.dir != p_fs->root_dir) && (dentry < 2)) 
            return(FFS_PERMISSIONERR);
    }
    
    ep = get_entry_in_dir(sb, &olddir, dentry, &sector);

    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) {
        buf_unlock(sb, sector);
        return(FFS_PERMISSIONERR);
    }
    buf_unlock(sb, sector);
    
    /* check the validity of directory name in the given new pathname */
    ret = resolve_path(newdir_inode, new_name, &newdir, &uni_name); 
    if (ret) return(ret);

    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    if (olddir.dir == newdir.dir)
        ret = rename_file(newdir_inode, &olddir, dentry, &uni_name, fid);
    else
        ret = move_file(newdir_inode, &olddir, dentry, &newdir, &uni_name, fid);

    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsMoveFile */

/* ffsCombineFile : attach an existing file to the target file */
INT32 ffsCombineFile(struct inode *inode, struct inode *old_inode)
{
    INT32 ret, tarentry, oldentry;
    BUFID_T sector;
    CHAIN_T tardir, olddir;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);
    FILE_ID_T *oldfid = &(EXFAT_I(old_inode)->fid);

    /* check if the given file ID is opened */
    if ((fid->type != TYPE_FILE) || (oldfid->type != TYPE_FILE))
        return(FFS_PERMISSIONERR);

    if ((fid->dir.dir == oldfid->dir.dir) && (fid->entry == oldfid->entry)) 
        return(FFS_INVALIDPATH);

    tardir.dir = fid->dir.dir;
    tardir.size = fid->dir.size;
    tardir.flags = fid->dir.flags;
    
    tarentry = fid->entry;

    ep = get_entry_in_dir(sb, &tardir, tarentry, &sector);
    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) {
        buf_unlock(sb, sector);
        return(FFS_PERMISSIONERR);
    }
    buf_unlock(sb, sector);

    olddir.dir = oldfid->dir.dir;
    olddir.size = oldfid->dir.size;
    olddir.flags = oldfid->dir.flags;
    
    oldentry = oldfid->entry;

    ep = get_entry_in_dir(sb, &olddir, oldentry, &sector);
    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) {
        buf_unlock(sb, sector);
        return(FFS_PERMISSIONERR);
    }
    buf_unlock(sb, sector);

    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    ret = attach_file(inode, &tardir, tarentry, &olddir, oldentry, oldfid);
    
    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsCombineFile */

/* ffsDivideFile : detach a new file from the target file */
INT32 ffsDivideFile(struct inode *inode, struct inode *new_inode, UINT64 offset)
{
    INT32 ret, tarentry, newentry;
    BUFID_T sector;
    CHAIN_T tardir, newdir;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);
    FILE_ID_T *newfid = &(EXFAT_I(new_inode)->fid);

    /* check if the given file ID is opened */
    if ((fid->type != TYPE_FILE) || (newfid->type != TYPE_FILE))
        return(FFS_PERMISSIONERR);

    if ((fid->dir.dir == newfid->dir.dir) && (fid->entry == newfid->entry)) 
        return(FFS_INVALIDPATH);

    tardir.dir = fid->dir.dir;
    tardir.size = fid->dir.size;
    tardir.flags = fid->dir.flags;
    
    tarentry = fid->entry;

    ep = get_entry_in_dir(sb, &tardir, tarentry, &sector);
    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) {
        buf_unlock(sb, sector);
        return(FFS_PERMISSIONERR);
    }
    buf_unlock(sb, sector);

    newdir.dir = newfid->dir.dir;
    newdir.size = newfid->dir.size;
    newdir.flags = newfid->dir.flags;
    
    newentry = newfid->entry;

    ep = get_entry_in_dir(sb, &newdir, newentry, &sector);
    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) {
        buf_unlock(sb, sector);
        return(FFS_PERMISSIONERR);
    }
    buf_unlock(sb, sector);

    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    ret = detach_file(new_inode, &tardir, tarentry, &newdir, newentry, fid, offset);
    
    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);
    
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsDivideFile */

INT32 ffsInsertChain(struct inode *inode, UINT32 clu_offset, UINT32 count, UINT32 *icount)
{
    INT32 dentry;
    BUFID_T sector;
    CHAIN_T dir;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);

    /* check if the given file ID is opened */
    if (fid->type != TYPE_FILE)
        return(FFS_PERMISSIONERR);

    dir.dir = fid->dir.dir;
    dir.size = fid->dir.size;
    dir.flags = fid->dir.flags;
    
    dentry = fid->entry;

    ep = get_entry_in_dir(sb, &dir, dentry, &sector);
    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) {
        buf_unlock(sb, sector);
        return(FFS_PERMISSIONERR);
    }
    buf_unlock(sb, sector);

    if (count == 0) {
        if (icount != NULL) *icount = 0;
        if (p_fs->dev_ejected) return(FFS_MEDIAERR);
        return(FFS_SUCCESS);
    }
        
    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    count = insert_chain(inode, &dir, dentry, clu_offset, count);

    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    if (icount != NULL) *icount = count;
        
    if (count == 0) return(FFS_FULL);
    
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsInsertChain */

INT32 ffsDeleteChain(struct inode *inode, UINT32 clu_offset, UINT32 count, UINT32 *dcount)
{
    INT32 dentry;
    BUFID_T sector;
    CHAIN_T dir;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);

    /* check if the given file ID is opened */
    if (fid->type != TYPE_FILE)
        return(FFS_PERMISSIONERR);

    dir.dir = fid->dir.dir;
    dir.size = fid->dir.size;
    dir.flags = fid->dir.flags;
    
    dentry = fid->entry;

    ep = get_entry_in_dir(sb, &dir, dentry, &sector);
    
    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) {
        buf_unlock(sb, sector);
        return(FFS_PERMISSIONERR);
    }
    buf_unlock(sb, sector);

    if (count == 0) {
        if (dcount != NULL) *dcount = 0;
        if (p_fs->dev_ejected) return(FFS_MEDIAERR);
        return(FFS_SUCCESS);
    }
        
    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    /* (1) update the directory entry */
    count = delete_chain(inode, &dir, dentry, clu_offset, count);

    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);
    
    if (dcount != NULL) *dcount = count;
        
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsDeleteChain */

/* ffsTruncateFile : resize the file length */
INT32 ffsTruncateFile(struct inode *inode, UINT64 new_size)
{
    INT32 num_clusters;
    UINT32 last_clu = CLUSTER_32(0);
    BUFID_T sector;
    CHAIN_T clu_to_free;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);

    /* check if the given file ID is opened */
    if (fid->type != TYPE_FILE)
        return(FFS_PERMISSIONERR);

    if (fid->size <= new_size) 
        return(FFS_SUCCESS);

    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    clu_to_free.dir = fid->start_clu;
    clu_to_free.size = (INT32)((fid->size-1) >> p_fs->cluster_size_bits) + 1;
    clu_to_free.flags = fid->flags;

    if (new_size > 0) {
        num_clusters = (INT32)((new_size-1) >> p_fs->cluster_size_bits) + 1;

        if (clu_to_free.flags == 0x03) {
            if (num_clusters == clu_to_free.size)
                clu_to_free.dir = CLUSTER_32(~0);
            else
                clu_to_free.dir += num_clusters;
        }
        else {
            last_clu = clu_to_free.dir;
            while ((--num_clusters) > 0) {
                last_clu = FAT_read(sb, last_clu);
            }
            clu_to_free.dir = FAT_read(sb, last_clu);
        }

        clu_to_free.size -= num_clusters; 
    }

    /* (1) update the directory entry */
    ep = get_entry_in_dir(sb, &(fid->dir), fid->entry, &sector);

    fid->attr |= ATTR_ARCHIVE;
    p_fs->set_entry_attr(ep, fid->attr);
    p_fs->set_entry_time(ep, tm_current(&tm), TM_MODIFY);

    if (p_fs->vol_type == EXFAT) {
        buf_modify(sb, sector);
        ep = get_entry_in_dir(sb, &(fid->dir), fid->entry+1, &sector);
    }

    p_fs->set_entry_size(ep, new_size);
    if (new_size == 0) {
        p_fs->set_entry_clu0(ep, CLUSTER_32(0));
        p_fs->set_entry_flag(ep, 0x01);
    }

    buf_modify(sb, sector);

    if (p_fs->vol_type == EXFAT) 
        update_dir_checksum(sb, &(fid->dir), fid->entry);

    /* (2) cut off from the FAT chain */
    if (last_clu != CLUSTER_32(0)) {
        if (fid->flags == 0x01) FAT_write(sb, last_clu, CLUSTER_32(~0));
    }

    /* (3) free the clusters */
    p_fs->free_cluster(sb, &clu_to_free, 0);

    fid->size = new_size;
    if (new_size == 0) {
        fid->start_clu = CLUSTER_32(~0);
        fid->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
        fid->cur_lookup_tbl_size = 0;
    }
    else {
        fid->cur_lookup_tbl_size = 1;
    }

    /* hint information */
    fid->hint_last_off = -1; 
    if (fid->rwoffset > fid->size) {
        fid->rwoffset = fid->size;
    }

    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsTruncateFile */

/* ffsSetAttr : set the attribute of a given file */
INT32 ffsSetAttr(struct inode *inode, UINT32 attr)
{
    UINT32 type;
    BUFID_T sector;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);
    UINT8 is_dir = (fid->type == TYPE_DIR)? 1: 0;

    if (fid->attr == attr) {
        if (p_fs->dev_ejected) return(FFS_MEDIAERR);
        return(FFS_SUCCESS);
    }
    
    if (is_dir) {
        if ((fid->dir.dir == p_fs->root_dir) && 
            (fid->entry == -1)) {
            if (p_fs->dev_ejected) return(FFS_MEDIAERR);
            return(FFS_SUCCESS);
        }
    }

    /* get the directory entry of given file */
    ep = get_entry_in_dir(sb, &(fid->dir), fid->entry, &sector);
    type = p_fs->get_entry_type(ep);

    if (((type == TYPE_FILE) && (attr & ATTR_SUBDIR)) || 
        ((type == TYPE_DIR) && (!(attr & ATTR_SUBDIR)))) {
        buf_unlock(sb, sector);
        return(FFS_ERROR);    
    }

    fs_set_vol_flags(sb, VOL_DIRTY, 0);

    /* set the file attribute */
    fid->attr = attr;
    p_fs->set_entry_attr(ep, attr);

    buf_modify(sb, sector);
    
    if (p_fs->vol_type == EXFAT) 
        update_dir_checksum(sb, &(fid->dir), fid->entry);

    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsSetAttr */

/* ffsGetStat : get the information of a given file */
INT32 ffsGetStat(struct inode *inode, DIR_ENTRY_T *info)
{
    BUFID_T sector;
    CHAIN_T dir;
    UNI_NAME_T uni_name;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);
    UINT8 is_dir = (fid->type == TYPE_DIR)? 1: 0;

    if (is_dir) {
        if ((fid->dir.dir == p_fs->root_dir) &&
            (fid->entry == -1)) {
            info->Attr = ATTR_SUBDIR;
            MEMSET((INT8 *) &info->CreateTimestamp, 0, sizeof(DATE_TIME_T));
            MEMSET((INT8 *) &info->ModifyTimestamp, 0, sizeof(DATE_TIME_T));
            MEMSET((INT8 *) &info->AccessTimestamp, 0, sizeof(DATE_TIME_T));
            STRCPY(info->ShortName, ".");
            STRCPY(info->Name, ".");

            dir.dir = p_fs->root_dir;
            dir.flags = 0x01;
                
            if (p_fs->root_dir == CLUSTER_32(0)) /* FAT16 root_dir */
                info->Size = p_fs->dentries_in_root << DENTRY_SIZE_BITS;
            else
                info->Size = count_num_clusters(sb, &dir) << p_fs->cluster_size_bits;

            info->NumSubdirs = count_dos_name_entries(sb, &dir, TYPE_DIR);

            if (p_fs->dev_ejected) return(FFS_MEDIAERR);
            return(FFS_SUCCESS);
        }
    }

    /* get the directory entry of given file or directory */
    ep = get_entry_in_dir(sb, &(fid->dir), fid->entry, &sector);

    /* set FILE_INFO structure using the acquired DENTRY_T */
    info->Attr = p_fs->get_entry_attr(ep);

    p_fs->get_entry_time(ep, &tm, TM_CREATE);
    info->CreateTimestamp.Year = tm.year;
    info->CreateTimestamp.Month = tm.mon;
    info->CreateTimestamp.Day = tm.day;
    info->CreateTimestamp.Hour = tm.hour;
    info->CreateTimestamp.Minute = tm.min;
    info->CreateTimestamp.Second = tm.sec;
    info->CreateTimestamp.MilliSecond = 0;
    
    p_fs->get_entry_time(ep, &tm, TM_MODIFY);
    info->ModifyTimestamp.Year = tm.year;
    info->ModifyTimestamp.Month = tm.mon;
    info->ModifyTimestamp.Day = tm.day;
    info->ModifyTimestamp.Hour = tm.hour;
    info->ModifyTimestamp.Minute = tm.min;
    info->ModifyTimestamp.Second = tm.sec;
    info->ModifyTimestamp.MilliSecond = 0;

    MEMSET((INT8 *) &info->AccessTimestamp, 0, sizeof(DATE_TIME_T));

    *(uni_name.name) = 0x0;
    p_fs->get_uni_name_from_ext_entry(sb, &(fid->dir), fid->entry, uni_name.name);
    if (*(uni_name.name) == 0x0) 
        get_uni_name_from_dos_entry(sb, (DOS_DENTRY_T *) ep, &uni_name, 0x1);
    nls_uniname_to_cstring(sb, (UINT8 *) info->Name, &uni_name);

    if (p_fs->vol_type == EXFAT) {
        buf_unlock(sb, sector);       
        ep = get_entry_in_dir(sb, &(fid->dir), fid->entry+1, &sector);
        info->NumSubdirs = 2;
    }
    else {
        get_uni_name_from_dos_entry(sb, (DOS_DENTRY_T *) ep, &uni_name, 0x0);
        nls_uniname_to_cstring(sb, (UINT8 *) info->ShortName, &uni_name);
        info->NumSubdirs = 0;
    }

    info->Size = p_fs->get_entry_size(ep);
    buf_unlock(sb, sector);
    
    if (is_dir) {
        dir.dir = fid->start_clu;
        dir.flags = 0x01;
        
        if (info->Size == 0)
            info->Size = (UINT64) count_num_clusters(sb, &dir) << p_fs->cluster_size_bits;
        
        info->NumSubdirs += count_dos_name_entries(sb, &dir, TYPE_DIR);
    }

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsGetStat */

/* ffsSetStat : set the information of a given file */
INT32 ffsSetStat(struct inode *inode, DIR_ENTRY_T *info)
{
    BUFID_T sector;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);
    UINT8 is_dir = (fid->type == TYPE_DIR)? 1: 0;

    if (is_dir) {
        if ((fid->dir.dir == p_fs->root_dir) &&
            (fid->entry == -1)) {
            if (p_fs->dev_ejected) return(FFS_MEDIAERR);
            return(FFS_SUCCESS);
        }
    }

    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    /* get the directory entry of given file or directory */
    ep = get_entry_in_dir(sb, &(fid->dir), fid->entry, &sector);
    
    p_fs->set_entry_attr(ep, info->Attr);

    /* set FILE_INFO structure using the acquired DENTRY_T */
    tm.sec  = info->CreateTimestamp.Second;
    tm.min  = info->CreateTimestamp.Minute;
    tm.hour = info->CreateTimestamp.Hour;
    tm.day  = info->CreateTimestamp.Day;
    tm.mon  = info->CreateTimestamp.Month;
    tm.year = info->CreateTimestamp.Year;
    p_fs->set_entry_time(ep, &tm, TM_CREATE);

    tm.sec  = info->ModifyTimestamp.Second;
    tm.min  = info->ModifyTimestamp.Minute;
    tm.hour = info->ModifyTimestamp.Hour;
    tm.day  = info->ModifyTimestamp.Day;
    tm.mon  = info->ModifyTimestamp.Month;
    tm.year = info->ModifyTimestamp.Year;
    p_fs->set_entry_time(ep, &tm, TM_MODIFY);

    if (p_fs->vol_type == EXFAT) {
        buf_modify(sb, sector);        
        ep = get_entry_in_dir(sb, &(fid->dir), fid->entry+1, &sector);
        p_fs->set_entry_size(ep, info->Size);
    }
    else if (!is_dir) {
        p_fs->set_entry_size(ep, info->Size);
    }

    buf_modify(sb, sector);

    if (p_fs->vol_type == EXFAT) 
        update_dir_checksum(sb, &(fid->dir), fid->entry);

#if (FFS_CONFIG_DELAYED_SYNC == 0)
    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);
#endif

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsSetStat */

INT32 ffsMapCluster(struct inode *inode, INT32 clu_offset, UINT32 *clu)
{
    INT32 num_clusters, num_alloced, modified = FALSE;
    INT32 i, lookup_tbl_off;
    UINT32 last_clu, lookup_tbl_clu;
    BUFID_T sector;
    CHAIN_T new_clu;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);

    fid->rwoffset = (INT64)(clu_offset) << p_fs->cluster_size_bits;
    
    if (EXFAT_I(inode)->mmu_private == 0) num_clusters = 0;
    else num_clusters = (INT32)((EXFAT_I(inode)->mmu_private-1) >> p_fs->cluster_size_bits) + 1;

    *clu = last_clu = fid->start_clu;

    if (clu_offset > 0) {
        lookup_tbl_clu = fid->clu_lookup_tbl[fid->cur_lookup_tbl_size - 1];
        lookup_tbl_off = fid->cur_lookup_tbl_size << CC_LUT_DIST_BITS;

        if (fid->flags == 0x03) {
            /* hint information */
            while ((fid->cur_lookup_tbl_size < CC_LUT_SIZE) &&
                   (lookup_tbl_off < clu_offset)) {

                lookup_tbl_clu += CC_LUT_DIST;
                lookup_tbl_off += CC_LUT_DIST;
                
                fid->clu_lookup_tbl[fid->cur_lookup_tbl_size] = lookup_tbl_clu;
                fid->cur_lookup_tbl_size++;
            }

            if ((clu_offset > 0) && (*clu != CLUSTER_32(~0))) {
                last_clu += clu_offset - 1;

                if (clu_offset == num_clusters) 
                    *clu = CLUSTER_32(~0); 
                else 
                    *clu += clu_offset;
            }
        }
        else {
            /* hint information */
            while ((fid->cur_lookup_tbl_size < CC_LUT_SIZE) &&
                   (lookup_tbl_off < clu_offset)) {

                for (i = 0; i < CC_LUT_DIST; i++) {
                    lookup_tbl_clu = FAT_read(sb, lookup_tbl_clu);
                    lookup_tbl_off++;
                }
                
                fid->clu_lookup_tbl[fid->cur_lookup_tbl_size] = lookup_tbl_clu;
                fid->cur_lookup_tbl_size++;
            }
            
            if ((clu_offset >> CC_LUT_DIST_BITS) < fid->cur_lookup_tbl_size)
                lookup_tbl_off = clu_offset & ~(CC_LUT_DIST - 1);
            else
                lookup_tbl_off = (fid->cur_lookup_tbl_size - 1) << CC_LUT_DIST_BITS;
        
            if ((fid->hint_last_off > 0) &&
                (clu_offset >= fid->hint_last_off) &&
                (fid->hint_last_off >= lookup_tbl_off)) {

                clu_offset -= fid->hint_last_off;
                *clu = fid->hint_last_clu;
            }
            else {
                clu_offset -= lookup_tbl_off;
                *clu = fid->clu_lookup_tbl[lookup_tbl_off >> CC_LUT_DIST_BITS];
            }
        
            while ((clu_offset > 0) && (*clu != CLUSTER_32(~0))) {
                last_clu = *clu; 
                *clu = FAT_read(sb, last_clu);
                clu_offset--;
            }
        }
    }

    if (*clu == CLUSTER_32(~0)) {
        fs_set_vol_flags(sb, VOL_DIRTY, 0);
        
        new_clu.dir = (last_clu == CLUSTER_32(~0))? CLUSTER_32(~0): last_clu+1;
        new_clu.size = 0;
        new_clu.flags = fid->flags;

        /* (1) allocate a cluster */
        num_alloced = p_fs->alloc_cluster(sb, 1, &new_clu);
        if (num_alloced < 1) return(FFS_FULL);

        /* (2) append to the FAT chain */
        if (last_clu == CLUSTER_32(~0)) {
            if (new_clu.flags == 0x01) fid->flags = 0x01;
            fid->start_clu = new_clu.dir;
            modified = TRUE;
        }
        else {
            if (new_clu.flags != fid->flags) {
                exfat_chain_cont_cluster(sb, fid->start_clu, num_clusters);
                fid->flags = 0x01;
                modified = TRUE;
            }
            if (new_clu.flags == 0x01) FAT_write(sb, last_clu, new_clu.dir);
        }

        num_clusters += num_alloced;            
        *clu = new_clu.dir;

        /* (3) update directory entry */
        if (modified) {    
            if (p_fs->vol_type == EXFAT)
                ep = get_entry_in_dir(sb, &(fid->dir), fid->entry+1, &sector);
            else
                ep = get_entry_in_dir(sb, &(fid->dir), fid->entry, &sector);
                
            if (p_fs->get_entry_flag(ep) != fid->flags)
                p_fs->set_entry_flag(ep, fid->flags);
            
            if (p_fs->get_entry_clu0(ep) != fid->start_clu)
                p_fs->set_entry_clu0(ep, fid->start_clu);

            buf_modify(sb, sector);
        }

        if (p_fs->vol_type == EXFAT) 
            update_dir_checksum(sb, &(fid->dir), fid->entry);

#if (FFS_CONFIG_DELAYED_SYNC == 0)
        fs_sync(sb, 0);
        fs_set_vol_flags(sb, VOL_CLEAN, 0);
#endif
    }
    
    /* hint information */
    fid->hint_last_off = (INT32)(fid->rwoffset >> p_fs->cluster_size_bits);
    fid->hint_last_clu = *clu;

    if ((fid->cur_lookup_tbl_size < CC_LUT_SIZE) &&
        ((fid->hint_last_off & (CC_LUT_DIST - 1)) == 0) &&
        ((fid->hint_last_off >> CC_LUT_DIST_BITS) == fid->cur_lookup_tbl_size)) {
        fid->clu_lookup_tbl[fid->cur_lookup_tbl_size] = *clu;
        fid->cur_lookup_tbl_size++;
    }

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsMapCluster */

/*----------------------------------------------------------------------*/
/*  Directory Operation Functions                                       */
/*----------------------------------------------------------------------*/

/* ffsCreateDir : create(make) a directory */
INT32 ffsCreateDir(struct inode *dir_inode, UINT8 *name, FILE_ID_T *fid)
{
    INT32 ret/*, dentry*/;
    CHAIN_T dir;
    UNI_NAME_T uni_name;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    /* check the validity of directory name in the given old pathname */
    ret = resolve_path(dir_inode, name, &dir, &uni_name); 
    if (ret) return(ret);

    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    ret = create_dir(dir_inode, &dir, &uni_name, fid);

    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsCreateDir */

/* ffsRemoveDir : remove a directory */
INT32 ffsRemoveDir(struct inode *dir_inode, FILE_ID_T *fid)
{
    INT32 dentry;
    CHAIN_T dir, clu_to_free;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    dir.dir = fid->dir.dir;
    dir.size = fid->dir.size;
    dir.flags = fid->dir.flags;
    
    dentry = fid->entry;

    /* check if the file is "." or ".." */        
    if (p_fs->vol_type != EXFAT) {
        if ((dir.dir != p_fs->root_dir) && (dentry < 2)) 
            return(FFS_PERMISSIONERR);
    }

    clu_to_free.dir = fid->start_clu;
    clu_to_free.size = (INT32)((fid->size-1) >> p_fs->cluster_size_bits) + 1;
    clu_to_free.flags = fid->flags;

    if (!is_dir_empty(sb, &clu_to_free))
        return(FFS_FILEEXIST);

    fs_set_vol_flags(sb, VOL_DIRTY, 0);
    
    /* (1) update the directory entry */
    remove_file(dir_inode, &dir, dentry);

    /* (2) free the clusters */
    p_fs->free_cluster(sb, &clu_to_free, 1);

    fid->start_clu = CLUSTER_32(~0);
    fid->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
    fid->size = 0;
    
    fs_sync(sb, 0);
    fs_set_vol_flags(sb, VOL_CLEAN, 0);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsRemoveDir */

/* ffsReadDir : read a directory entry from the opened directory */
INT32 ffsReadDir(struct inode *inode, DIR_ENTRY_T *dir_entry)
{
    INT32 i, dentry, clu_offset;
    INT32 dentries_per_clu, dentries_per_clu_bits = 0;
    UINT32 type;
    BUFID_T sector;
    CHAIN_T dir, clu;
    UNI_NAME_T uni_name;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);

    /* check if the given file ID is opened */
    if (fid->type != TYPE_DIR)
        return(FFS_PERMISSIONERR);

    if (fid->entry == -1) {
        dir.dir = p_fs->root_dir;
        dir.flags = 0x01;
    }
    else {
        dir.dir = fid->start_clu;
        dir.size = (INT32)(fid->size >> p_fs->cluster_size_bits);
        dir.flags = fid->flags;
    }

    dentry = (INT32) fid->rwoffset;

    if (dir.dir == CLUSTER_32(0)) { /* FAT16 root_dir */  
        dentries_per_clu = p_fs->dentries_in_root;

        if (dentry == dentries_per_clu) {
            clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = dir.dir;
            clu.size = dir.size;
            clu.flags = dir.flags;
        }
    }
    else {
        dentries_per_clu = p_fs->dentries_per_clu;
        dentries_per_clu_bits = my_log2(dentries_per_clu);

        clu_offset = dentry >> dentries_per_clu_bits;
        clu.dir = dir.dir;
        clu.size = dir.size;
        clu.flags = dir.flags;

        if (clu.flags == 0x03) {
            clu.dir += clu_offset;
            clu.size -= clu_offset;
        }
        else {
            /* hint_information */
            if ((clu_offset > 0) && (fid->hint_last_off > 0) &&
                (clu_offset >= fid->hint_last_off)) {
                 clu_offset -= fid->hint_last_off;
                 clu.dir = fid->hint_last_clu;
            }

            while (clu_offset > 0) {
                clu.dir = FAT_read(sb, clu.dir);
                clu_offset--;
            }
        }
    }

    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;
                        
        if (dir.dir == CLUSTER_32(0)) /* FAT16 root_dir */  
            i = dentry % dentries_per_clu;
        else
            i = dentry & (dentries_per_clu-1);
            
        for ( ; i < dentries_per_clu; i++, dentry++) {
            ep = get_entry_in_dir(sb, &clu, i, &sector);
            type = p_fs->get_entry_type(ep);

            if (type == TYPE_UNUSED) {
                buf_unlock(sb, sector);
                break;
            }
            if ((type != TYPE_FILE) && (type != TYPE_DIR)) {
                buf_unlock(sb, sector);
                continue;
            }

            dir_entry->Attr = p_fs->get_entry_attr(ep);

            p_fs->get_entry_time(ep, &tm, TM_CREATE);
            dir_entry->CreateTimestamp.Year = tm.year;
            dir_entry->CreateTimestamp.Month = tm.mon;
            dir_entry->CreateTimestamp.Day = tm.day;
            dir_entry->CreateTimestamp.Hour = tm.hour;
            dir_entry->CreateTimestamp.Minute = tm.min;
            dir_entry->CreateTimestamp.Second = tm.sec;
            dir_entry->CreateTimestamp.MilliSecond = 0;
                
            p_fs->get_entry_time(ep, &tm, TM_MODIFY);
            dir_entry->ModifyTimestamp.Year = tm.year;
            dir_entry->ModifyTimestamp.Month = tm.mon;
            dir_entry->ModifyTimestamp.Day = tm.day;
            dir_entry->ModifyTimestamp.Hour = tm.hour;
            dir_entry->ModifyTimestamp.Minute = tm.min;
            dir_entry->ModifyTimestamp.Second = tm.sec;
            dir_entry->ModifyTimestamp.MilliSecond = 0;

            MEMSET((INT8 *) &dir_entry->AccessTimestamp, 0, sizeof(DATE_TIME_T));

            *(uni_name.name) = 0x0;
            p_fs->get_uni_name_from_ext_entry(sb, &dir, dentry, uni_name.name);
            if (*(uni_name.name) == 0x0) 
                get_uni_name_from_dos_entry(sb, (DOS_DENTRY_T *) ep, &uni_name, 0x1);
            nls_uniname_to_cstring(sb, (UINT8 *) dir_entry->Name, &uni_name);

            if (p_fs->vol_type == EXFAT) {
                buf_unlock(sb, sector);                
                ep = get_entry_in_dir(sb, &clu, i+1, &sector);
            }
            else {
                get_uni_name_from_dos_entry(sb, (DOS_DENTRY_T *) ep, &uni_name, 0x0);
                nls_uniname_to_cstring(sb, (UINT8 *) dir_entry->ShortName, &uni_name);
            }

            dir_entry->Size = p_fs->get_entry_size(ep);
            buf_unlock(sb, sector);

            /* hint information */
            if (dir.dir == CLUSTER_32(0)) { /* FAT16 root_dir */
            }
            else {
                fid->hint_last_off = dentry >> dentries_per_clu_bits;
                fid->hint_last_clu = clu.dir;
            }

            fid->rwoffset = (INT64) ++dentry;

            if (p_fs->dev_ejected) return(FFS_MEDIAERR);

            return(FFS_SUCCESS);
        }
        
        if (dir.dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
        
        if (clu.flags == 0x03) {
            if ((--clu.size) > 0) clu.dir++;
            else clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = FAT_read(sb, clu.dir);
        }
    }

    *(dir_entry->Name) = '\0';

    fid->rwoffset = (INT64) ++dentry;

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsReadDir */

/*======================================================================*/
/*  Local Function Definitions                                          */
/*======================================================================*/

/*
 *  File System Management Functions
 */

INT32 fs_init(void)
{
    /* critical check for system requirement on size of DENTRY_T structure */
    if (sizeof(DENTRY_T) != DENTRY_SIZE) {
        return(FFS_ALIGNMENTERR);
    }
    
    if (sizeof(DOS_DENTRY_T) != DENTRY_SIZE) {
        return(FFS_ALIGNMENTERR);
    }

    if (sizeof(EXT_DENTRY_T) != DENTRY_SIZE) {
        return(FFS_ALIGNMENTERR);
    }

    if (sizeof(FILE_DENTRY_T) != DENTRY_SIZE) {
        return(FFS_ALIGNMENTERR);
    }

    if (sizeof(STRM_DENTRY_T) != DENTRY_SIZE) {
        return(FFS_ALIGNMENTERR);
    }

    if (sizeof(NAME_DENTRY_T) != DENTRY_SIZE) {
        return(FFS_ALIGNMENTERR);
    }

    if (sizeof(BMAP_DENTRY_T) != DENTRY_SIZE) {
        return(FFS_ALIGNMENTERR);
    }

    if (sizeof(CASE_DENTRY_T) != DENTRY_SIZE) {
        return(FFS_ALIGNMENTERR);
    }

    if (sizeof(VOLM_DENTRY_T) != DENTRY_SIZE) {
        return(FFS_ALIGNMENTERR);
    }

    return(FFS_SUCCESS);
} /* end of fs_init */

INT32 fs_shutdown(void)
{
    return(FFS_SUCCESS);
} /* end of fs_shutdown */

void fs_set_vol_flags(struct super_block *sb, UINT32 new_flag, INT32 do_sync)
{
    PBR_SECTOR_T *p_pbr;
    BPBEX_T *p_bpb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (p_fs->vol_flag == new_flag) return;

    p_fs->vol_flag = new_flag;

    if (p_fs->vol_type == EXFAT) {            
        if (p_fs->pbr_bh == NULL) {
            if (sector_read(sb, p_fs->PBR_sector, &(p_fs->pbr_bh), 1) != FFS_SUCCESS) {
				pr_info("sector_read fail \n");
				return;
            }
        }
		
        p_pbr = (PBR_SECTOR_T *) p_fs->pbr_bh->b_data;
        p_bpb = (BPBEX_T *) p_pbr->bpb;
        SET16(p_bpb->vol_flags, (UINT16) new_flag);
        
        if (do_sync || ((new_flag == VOL_DIRTY) && (!buffer_dirty(p_fs->pbr_bh))))
            sector_write(sb, p_fs->PBR_sector, p_fs->pbr_bh, 1);
        else
            sector_write(sb, p_fs->PBR_sector, p_fs->pbr_bh, 0);
    }
} /* end of fs_set_vol_flags */

void fs_sync(struct super_block *sb, INT32 do_sync)
{
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    FAT_sync(sb);
    buf_sync(sb);
    
    if (p_fs->vol_type == EXFAT) {
        /* sync allocation bitmap */
        sync_alloc_bitmap(sb);
    }

    if (do_sync) sector_sync(sb);

    sb->s_dirt = 0;
} /* end of fs_sync */

void fs_error(struct super_block *sb)
{
	struct exfat_mount_options *opts = &EXFAT_SB(sb)->options;

	if (opts->errors == EXFAT_ERRORS_PANIC)
		panic("EXFAT: fs panic from previous error\n");
	else if ((opts->errors == EXFAT_ERRORS_RO) && !(sb->s_flags & MS_RDONLY)) {
		sb->s_flags |= MS_RDONLY;
		printk(KERN_ERR "EXFAT: Filesystem has been set read-only\n");
	}
}

BOOL is_FAT_range_OK(struct super_block *sb, UINT32 clu, UINT8 is_root)
{
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (is_root) {
        if ((clu > p_fs->root_dir) && (clu < p_fs->num_clusters)) return(TRUE);
    }
    else {
        if ((clu >= 2) && (clu < p_fs->num_clusters)) return(TRUE);
    }
    if (clu == CLUSTER_32(~0)) return(TRUE);
    return(FALSE);
} /* end of is_root_FAT_chain_OK */


/*
 *  Cluster Management Functions
 */

void clear_cluster(struct super_block *sb, UINT32 clu)
{
    UINT32 s, n;
    struct buffer_head *tmp_bh = NULL;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (clu == CLUSTER_32(0)) { /* FAT16 root_dir */
        s = p_fs->root_start_sector;
        n = p_fs->data_start_sector;
    }
    else {
        s = START_SECTOR(clu);
        n = s + p_fs->sectors_per_clu;     
    }    
    
    for ( ; s < n; s++) {
#if 0
        buf_release(sb, s);
#endif
        sector_read(sb, s, &tmp_bh, 0);
        MEMSET((INT8 *) tmp_bh->b_data, 0x0, p_bd->sector_size);
        sector_write(sb, s, tmp_bh, 0);
        brelse(tmp_bh);
    }
} /* end of clear_cluster */

INT32 fat_alloc_cluster(struct super_block *sb, INT32 num_alloc, CHAIN_T *p_chain)
{
    INT32 i, num_clusters = 0;
    UINT32 new_clu, last_clu = CLUSTER_32(~0);
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    new_clu = p_chain->dir;
    if (new_clu == CLUSTER_32(~0)) new_clu = p_fs->clu_srch_ptr;
    else if ((new_clu < 2) || (new_clu >= p_fs->num_clusters)) new_clu = 2;
        
    p_chain->dir = CLUSTER_32(~0);
    
    for (i = 2; i < p_fs->num_clusters; i++) {
        if (FAT_read(sb, new_clu) == CLUSTER_32(0)) {
            FAT_write(sb, new_clu, CLUSTER_32(~0));
            num_clusters++;
            
            if (p_chain->dir == CLUSTER_32(~0))
                p_chain->dir = new_clu;
            else
                FAT_write(sb, last_clu, new_clu);
            
            last_clu = new_clu;

            if ((--num_alloc) == 0) {
                p_fs->clu_srch_ptr = new_clu;
                if (p_fs->used_clusters != (UINT32) ~0) 
                    p_fs->used_clusters += num_clusters;                

                p_chain->size += num_clusters;
                return(num_clusters);
            }
        }
        if ((++new_clu) >= p_fs->num_clusters)
            new_clu = 2;
    }

    p_fs->clu_srch_ptr = new_clu;
    if (p_fs->used_clusters != (UINT32) ~0) 
        p_fs->used_clusters += num_clusters;                

    p_chain->size += num_clusters;
    return(num_clusters);
} /* end of fat_alloc_cluster */

INT32 exfat_alloc_cluster(struct super_block *sb, INT32 num_alloc, CHAIN_T *p_chain)
{
    INT32 num_clusters = 0;
    UINT32 hint_clu, new_clu, last_clu = CLUSTER_32(~0);
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    
    hint_clu = p_chain->dir;
    if (hint_clu == CLUSTER_32(~0)) {
        hint_clu = test_alloc_bitmap(sb, p_fs->clu_srch_ptr-2);
        if (hint_clu == CLUSTER_32(~0)) return(0);
    }
    else if ((hint_clu < 2) || (hint_clu >= p_fs->num_clusters)) {
        hint_clu = 2;
        p_chain->flags = 0x01;
    }

    p_chain->dir = CLUSTER_32(~0);

    while ((new_clu = test_alloc_bitmap(sb, hint_clu-2)) != CLUSTER_32(~0)) {
        if (new_clu != hint_clu) {
            if (p_chain->flags == 0x03) {
                exfat_chain_cont_cluster(sb, p_chain->dir, num_clusters);
                p_chain->flags = 0x01;
            }
        }
        
        set_alloc_bitmap(sb, new_clu-2);
        num_clusters++;

        if (p_chain->flags == 0x01) FAT_write(sb, new_clu, CLUSTER_32(~0));

        if (p_chain->dir == CLUSTER_32(~0)) {
            p_chain->dir = new_clu;
        }
        else {
            if (p_chain->flags == 0x01) FAT_write(sb, last_clu, new_clu);
        }
        last_clu = new_clu;
        
        if ((--num_alloc) == 0) {
            p_fs->clu_srch_ptr = hint_clu;
            if (p_fs->used_clusters != (UINT32) ~0) 
                p_fs->used_clusters += num_clusters;

            p_chain->size += num_clusters;
            return(num_clusters);
        }
        
        hint_clu = new_clu + 1;
        if (hint_clu >= p_fs->num_clusters) {
            hint_clu = 2;
            
            if (p_chain->flags == 0x03) {
                exfat_chain_cont_cluster(sb, p_chain->dir, num_clusters);
                p_chain->flags = 0x01;
            }
        }
    }

    p_fs->clu_srch_ptr = hint_clu;
    if (p_fs->used_clusters != (UINT32) ~0) 
        p_fs->used_clusters += num_clusters;

    p_chain->size += num_clusters;
    return(num_clusters);
} /* end of exfat_alloc_cluster */

void fat_free_cluster(struct super_block *sb, CHAIN_T *p_chain, INT32 do_relse)
{
    INT32 num_clusters = 0;
    UINT32 clu, prev;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
#if (FFS_CONFIG_CACHE_ENABLED == 1)
    INT32 i;
    UINT32 sector;
#endif

    if ((p_chain->dir == CLUSTER_32(0)) || (p_chain->dir == CLUSTER_32(~0))) 
        return;

    clu = p_chain->dir;
    
    do {
        if (p_fs->dev_ejected) break;

#if (FFS_CONFIG_CACHE_ENABLED == 1)
        if (do_relse) {
            sector = START_SECTOR(clu);
            for (i = 0; i < p_fs->sectors_per_clu; i++) {
                buf_release(sb, sector+i);
            }
        }
#endif
        prev = clu;
        clu = FAT_read(sb, clu);

        FAT_write(sb, prev, CLUSTER_32(0));
        num_clusters++;

    } while ((clu != CLUSTER_32(0)) && (clu != CLUSTER_32(~0) && (num_clusters < p_chain->size)));
    
    if (p_fs->used_clusters != (UINT32) ~0) 
        p_fs->used_clusters -= num_clusters;        
} /* end of fat_free_cluster */

void exfat_free_cluster(struct super_block *sb, CHAIN_T *p_chain, INT32 do_relse)
{
    INT32 num_clusters = 0;
    UINT32 clu;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
#if (FFS_CONFIG_CACHE_ENABLED == 1)
    INT32 i;
    UINT32 sector;
#endif
    
    if ((p_chain->dir == CLUSTER_32(0)) || (p_chain->dir == CLUSTER_32(~0)))
        return;

    clu = p_chain->dir;

    if (p_chain->flags == 0x03) {
        do {
#if (FFS_CONFIG_CACHE_ENABLED == 1)
            if (do_relse) {
                sector = START_SECTOR(clu);
                for (i = 0; i < p_fs->sectors_per_clu; i++) {
                    buf_release(sb, sector+i);
                }
            }
#endif
            clr_alloc_bitmap(sb, clu-2);
            clu++;
            
            num_clusters++;
        } while (num_clusters < p_chain->size);
    }
    else {
        do {
            if (p_fs->dev_ejected) break;

#if (FFS_CONFIG_CACHE_ENABLED == 1)
            if (do_relse) {
                sector = START_SECTOR(clu);
                for (i = 0; i < p_fs->sectors_per_clu; i++) {
                    buf_release(sb, sector+i);
                }
            }
#endif
            clr_alloc_bitmap(sb, clu-2);
            clu = FAT_read(sb, clu);
            num_clusters++;                  
        } while ((clu != CLUSTER_32(0)) && (clu != CLUSTER_32(~0)) && (num_clusters < p_chain->size));
    }

    if (p_fs->used_clusters != (UINT32) ~0) 
        p_fs->used_clusters -= num_clusters;
} /* end of exfat_free_cluster */

UINT32 find_last_cluster(struct super_block *sb, CHAIN_T *p_chain)
{
    UINT32 clu, next;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    clu = p_chain->dir;
    
    if (p_chain->flags == 0x03) {
        clu += p_chain->size - 1;
    }
    else {
        while ((next = FAT_read(sb, clu)) != CLUSTER_32(~0)) {
            if (p_fs->dev_ejected) break;
            clu = next;
        }
    }

    return(clu);
} /* end of find_last_cluster */

INT32 count_num_clusters(struct super_block *sb, CHAIN_T *p_chain)
{
    INT32 i, count = 0;
    UINT32 clu;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if ((p_chain->dir == CLUSTER_32(0)) || (p_chain->dir == CLUSTER_32(~0)))
        return(0);

    clu = p_chain->dir;

    if (p_chain->flags == 0x03) {
        count = p_chain->size;
    }
    else {
        for (i = 2; i < p_fs->num_clusters; i++) { 
            count++;
            if ((clu = FAT_read(sb, clu)) == CLUSTER_32(~0)) break;
        }
    }

    return(count);
} /* end of count_num_clusters */

INT32 fat_count_used_clusters(struct super_block *sb)
{
    INT32 i, j, n, r, ra, block_size, count = 0;
    UINT32 s, cont;
    struct buffer_head *tmp_bh = NULL;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (p_fs->vol_type == FAT12) {
        i = 2;
        while (i < p_fs->num_clusters) {
            if (FAT_read(sb, i) != CLUSTER_32(0)) {
                count++;
            }
            if (((++i) & p_bd->sector_size_mask) == 0) {
                //sm_V(&(fs_struct[p_fs->drv].v_sem));
                //sm_P(&(fs_struct[p_fs->drv].v_sem));
            }
        }
    
        return(count);
    }
    else {
        s = p_fs->FAT1_start_sector;
        n = p_fs->num_FAT_sectors;

        i = 2;
        j = (p_fs->vol_type == FAT16)? 4: 8;

        block_size = (MAX_IO_SIZE >> p_bd->sector_size_bits) -
                     (s & ((MAX_IO_SIZE >> p_bd->sector_size_bits) - 1));

        while (n > 0) {
            if (i >= p_fs->num_clusters) break;

            ra = MIN(block_size, n);

            for (r = 0; r < ra; r++) {
                sb_breadahead(sb, s+r);
            }
           
            for (r = 0; r < ra; r++) {
                sector_read(sb, s, &tmp_bh, 1);
     
                if (p_fs->vol_type == FAT16) {
                    while ((i < p_fs->num_clusters) && (j < p_bd->sector_size)) {
                        cont = GET16_A(((UINT8 *) tmp_bh->b_data)+j) & 0x0000FFFF;
                        if (cont != CLUSTER_32(0)) count++;
                        j += 2; i++;
                    }
                }
                else { /* p_fs->vol_type == FAT32 */
                    while ((i < p_fs->num_clusters) && (j < p_bd->sector_size)) {
                        cont = GET32_A(((UINT8 *) tmp_bh->b_data)+j) & 0x7FFFFFFF;
                        if (cont != CLUSTER_32(0)) count++;
                        j += 4; i++;
                    }
                }
    
                brelse(tmp_bh);
    
                //sm_V(&(fs_struct[p_fs->drv].v_sem));
                //sm_P(&(fs_struct[p_fs->drv].v_sem));

                s++;
                j = 0;
            }
            
            n -= ra;
            block_size = MAX_IO_SIZE >> p_bd->sector_size_bits;
        }

        return(count);
    }
} /* end of fat_count_used_clusters */

INT32 exfat_count_used_clusters(struct super_block *sb)
{
    INT32 i, map_i, map_b, count = 0;
    UINT8 k;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);    

    map_i = map_b = 0;
    
    for (i = 2; i < p_fs->num_clusters; i += 8) {
        k = *(((UINT8 *) p_fs->vol_amap[map_i].map_bh->b_data) + map_b);
        count += used_bit[k];
        
        if ((++map_b) >= p_bd->sector_size) {
            //sm_V(&(fs_struct[p_fs->drv].v_sem));
            //sm_P(&(fs_struct[p_fs->drv].v_sem));
            
            map_i++; map_b = 0;
        }
    }

    return(count);
} /* end of exfat_count_used_clusters */

void exfat_chain_cont_cluster(struct super_block *sb, UINT32 chain, INT32 len)
{
    if (len == 0) return;

    while (len > 1) {
        FAT_write(sb, chain, chain+1);
        chain++;
        len--;
    }    
    FAT_write(sb, chain, CLUSTER_32(~0));
} /* end of exfat_chain_cont_cluster */

/*
 *  Allocation Bitmap Management Functions
 */

INT32 load_alloc_bitmap(struct super_block *sb)
{
    INT32 i, j;
    UINT32 map_size;
    UINT32 type, map_sector;
    BUFID_T sector;
    CHAIN_T clu;
    BMAP_DENTRY_T *ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    clu.dir = p_fs->root_dir;
    clu.flags = 0x01;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < p_fs->dentries_per_clu; i++) {
            ep = (BMAP_DENTRY_T *) get_entry_in_dir(sb, &clu, i, &sector);
            type = p_fs->get_entry_type((DENTRY_T *) ep);

            if (type == TYPE_UNUSED) {
                buf_unlock(sb, sector);
                break;
            }
            if (type != TYPE_BITMAP) {
                buf_unlock(sb, sector);
                continue;
            }
            
            if (ep->flags == 0x0) {
                p_fs->map_clu  = GET32_A(ep->start_clu);
                map_size = (UINT32) GET64_A(ep->size);
                buf_unlock(sb, sector);
                
                p_fs->map_sectors = ((map_size-1) >> p_bd->sector_size_bits) + 1;
                
                p_fs->vol_amap = (ALLOC_BMAP_T *) MALLOC(sizeof(ALLOC_BMAP_T) * p_fs->map_sectors);
                if (p_fs->vol_amap == NULL) return(FFS_MEMORYERR);

                map_sector = START_SECTOR(p_fs->map_clu);
                
                for (j = 0; j < p_fs->map_sectors; j++) {
                    sector_read(sb, map_sector+j, &(p_fs->vol_amap[j].map_bh), 1);
                    p_fs->vol_amap[j].flag = 0;
                }

                p_fs->pbr_bh = NULL;
                return(FFS_SUCCESS);
            }
            
            buf_unlock(sb, sector);
        }
        
        clu.dir = FAT_read(sb, clu.dir);
    }
    
    return(FFS_FORMATERR);    
} /* end of load_alloc_bitmap */

void free_alloc_bitmap(struct super_block *sb)
{
    INT32 i;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    brelse(p_fs->pbr_bh);
    
    for (i = 0; i < p_fs->map_sectors; i++) {
        brelse(p_fs->vol_amap[i].map_bh);
    }
    
    FREE(p_fs->vol_amap);
    p_fs->vol_amap = NULL;
} /* end of free_alloc_bitmap */

void set_alloc_bitmap(struct super_block *sb, UINT32 clu)
{
    INT32 i, b;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);
    
    i = clu >> (p_bd->sector_size_bits + 3);
    b = clu & ((p_bd->sector_size << 3) - 1);

    Bitmap_set((UINT8 *) p_fs->vol_amap[i].map_bh->b_data, b);
    p_fs->vol_amap[i].flag = 1;

    sb->s_dirt = 1;
} /* end of set_alloc_bitmap */

void clr_alloc_bitmap(struct super_block *sb, UINT32 clu)
{
    INT32 i, b;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);
    
    i = clu >> (p_bd->sector_size_bits + 3);
    b = clu & ((p_bd->sector_size << 3) - 1);

    Bitmap_clear((UINT8 *) p_fs->vol_amap[i].map_bh->b_data, b);
    p_fs->vol_amap[i].flag = 1;
    
    sb->s_dirt = 1;
} /* end of clr_alloc_bitmap */

UINT32 test_alloc_bitmap(struct super_block *sb, UINT32 clu)
{
    INT32 i, map_i, map_b;
    UINT32 clu_base, clu_free;
    UINT8 k, clu_mask;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    clu_base = (clu & ~(0x7)) + 2; 
    clu_mask = (1 << (clu - clu_base + 2)) - 1;

    map_i = clu >> (p_bd->sector_size_bits + 3);
    map_b = (clu >> 3) & p_bd->sector_size_mask;

    for (i = 2; i < p_fs->num_clusters; i += 8) {
        k = *(((UINT8 *) p_fs->vol_amap[map_i].map_bh->b_data) + map_b);
        if (clu_mask > 0) {
            k |= clu_mask;
            clu_mask = 0;
        }
        if (k < 0xFF) {
            clu_free = clu_base + free_bit[k];
            if (clu_free < p_fs->num_clusters) return(clu_free);
        }
        clu_base += 8;

        if (((++map_b) >= p_bd->sector_size) || (clu_base >= p_fs->num_clusters)) {
            if ((++map_i) >= p_fs->map_sectors) {
                clu_base = 2;
                map_i = 0;
            }
            map_b = 0;
        }
    }
    
    return(CLUSTER_32(~0));
} /* end of test_alloc_bitmap */

void sync_alloc_bitmap(struct super_block *sb)
{
    INT32 i;
    UINT32 map_sector;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (p_fs->vol_amap == NULL) return;

    map_sector = START_SECTOR(p_fs->map_clu);
    
    for (i = 0; i < p_fs->map_sectors; i++) {
        if (p_fs->vol_amap[i].flag) {
            sector_write(sb, map_sector+i, p_fs->vol_amap[i].map_bh, 0);
            p_fs->vol_amap[i].flag = 0;
        }
    }
} /* end of sync_alloc_bitmap */

/*
 *  Upcase table Management Functions
 */
INT32 load_upcase_table(struct super_block *sb)
{
    INT32 i, j, num_sectors;
    UINT32 tbl_clu, tbl_size;
    UINT32 type, tbl_sector, s, d;
    UINT16 uni, k;
    BUFID_T sector;
    CHAIN_T clu;
    CASE_DENTRY_T *ep;
    struct buffer_head *tmp_bh = NULL;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    p_fs->vol_utbl = (UINT8 *) MALLOC(0x20000); // 0x0000 ~ 0xFFFF
    if (p_fs->vol_utbl == NULL) return(FFS_MEMORYERR);

    if (p_fs->vol_type == EXFAT) {
        clu.dir = p_fs->root_dir;
        clu.flags = 0x01;
        
        while (clu.dir != CLUSTER_32(~0)) {
            if (p_fs->dev_ejected) break;
    
            for (i = 0; i < p_fs->dentries_per_clu; i++) {
                ep = (CASE_DENTRY_T *) get_entry_in_dir(sb, &clu, i, &sector);
                type = p_fs->get_entry_type((DENTRY_T *) ep);
    
                if (type == TYPE_UNUSED) {
                    buf_unlock(sb, sector);
                    break;
                }
                if (type != TYPE_UPCASE) {
                    buf_unlock(sb, sector);
                    continue;
                }
                
                tbl_clu  = GET32_A(ep->start_clu);
                tbl_size = (UINT32) GET64_A(ep->size);
                buf_unlock(sb, sector);
    
                tbl_sector = START_SECTOR(tbl_clu);
                num_sectors = ((tbl_size-1) >> p_bd->sector_size_bits) + 1;
                
                d = 0; uni = 0;
                for (j = 0; j < num_sectors; j++) {
                    sector_read(sb, tbl_sector+j, &tmp_bh, 1);
                    
                    for (s = 0; s < p_bd->sector_size; s += 2) {
                        if (uni == 0xFFFF) {
                            uni = GET16(((UINT8 *) tmp_bh->b_data)+s);
                            d -= 2;
                            for (k = 0; k < uni; k++) {
                                SET16(p_fs->vol_utbl+d, d >> 1); 
                                d += 2;
                                if (d >= 0x20000) {
                                    brelse(tmp_bh);
                                    return(FFS_SUCCESS);
                                }
                            }
                        }
                        else {
                            uni = GET16(((UINT8 *) tmp_bh->b_data)+s);
                            SET16(p_fs->vol_utbl+d, uni); 
                            d += 2;
                            if (d >= 0x20000) {
                                brelse(tmp_bh);
                                return(FFS_SUCCESS);
                            }
                        }
                    }
                    
                    brelse(tmp_bh);
                }
                break; /* upcase table error */
            }
            
            clu.dir = FAT_read(sb, clu.dir);
        }
    }
    
    /* load default upcase table */
    d = 0; uni = 0;
    for (s = 0; s < (NUM_UPCASE<<1); s += 2) {
        if (uni == 0xFFFF) {
            uni = GET16(uni_upcase+s); 
            d -= 2;
            for (k = 0; k < uni; k++) {
                SET16(p_fs->vol_utbl+d, d >> 1); 
                d += 2;
                if (d >= 0x20000) {
                    return(FFS_SUCCESS);
                }
            }
        }
        else {
            uni = GET16(uni_upcase+s);
            SET16(p_fs->vol_utbl+d, uni); 
            d += 2;
            if (d >= 0x20000) {
                return(FFS_SUCCESS);
            }
        }
    }

    return(FFS_ERROR);
} /* end of load_upcase_table */

void free_upcase_table(struct super_block *sb)
{
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    
    FREE(p_fs->vol_utbl);
    p_fs->vol_utbl = NULL;
} /* end of free_upcase_table */

/*
 *  Directory Entry Management Functions
 */

UINT32 fat_get_entry_type(DENTRY_T *p_entry)
{
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    
    if (*(ep->name) == 0x0) 
        return(TYPE_UNUSED);

    else if (*(ep->name) == 0xE5) 
        return(TYPE_DELETED);

    else if (ep->attr == ATTR_EXTEND) 
        return(TYPE_EXTEND);

    else if ((ep->attr & (ATTR_SUBDIR|ATTR_VOLUME)) == ATTR_VOLUME) 
        return(TYPE_VOLUME);

    else if ((ep->attr & (ATTR_SUBDIR|ATTR_VOLUME)) == ATTR_SUBDIR) 
        return(TYPE_DIR);

    return(TYPE_FILE);
} /* end of fat_get_entry_type */

UINT32 exfat_get_entry_type(DENTRY_T *p_entry)
{
    FILE_DENTRY_T *ep = (FILE_DENTRY_T *) p_entry;

    if (ep->type == 0x0) {
        return(TYPE_UNUSED);
    }
    else if (ep->type < 0x80) {
        return(TYPE_DELETED);
    }
    else if (ep->type == 0x80) {
        return(TYPE_INVALID);
    }
    else if (ep->type < 0xA0) {
             if (ep->type == 0x81) {
            return(TYPE_BITMAP);
        }
        else if (ep->type == 0x82) {
            return(TYPE_UPCASE);
        }
        else if (ep->type == 0x83) {
            return(TYPE_VOLUME);
        }
        else if (ep->type == 0x85) {
            if (GET16_A(ep->attr) & ATTR_SUBDIR)
                return(TYPE_DIR);
            else
                return(TYPE_FILE);
        }
        return(TYPE_CRITICAL_PRI);
    }
    else if (ep->type < 0xC0) {
             if (ep->type == 0xA0) {
            return(TYPE_GUID);
        }
        else if (ep->type == 0xA1) {
            return(TYPE_PADDING);        
        }
        else if (ep->type == 0xA2) {
            return(TYPE_ACLTAB);
        }        
        return(TYPE_BENIGN_PRI);    
    }
    else if (ep->type < 0xE0) {
             if (ep->type == 0xC0) {
            return(TYPE_STREAM);
        }
        else if (ep->type == 0xC1) {
            return(TYPE_EXTEND);        
        }
        else if (ep->type == 0xC2) {
            return(TYPE_ACL);        
        }
        return(TYPE_CRITICAL_SEC);
    }
    
    return(TYPE_BENIGN_SEC);
} /* end of exfat_get_entry_type */

void fat_set_entry_type(DENTRY_T *p_entry, UINT32 type)
{
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    
    if (type == TYPE_UNUSED) 
        *(ep->name) = 0x0;

    else if (type == TYPE_DELETED)
        *(ep->name) = 0xE5;

    else if (type == TYPE_EXTEND)
        ep->attr = ATTR_EXTEND;

    else if (type == TYPE_DIR)
        ep->attr = ATTR_SUBDIR;
        
    else if (type == TYPE_FILE)
        ep->attr = ATTR_ARCHIVE;

    else if (type == TYPE_SYMLINK)
        ep->attr = ATTR_ARCHIVE | ATTR_SYMLINK;
} /* end of fat_set_entry_type */

void exfat_set_entry_type(DENTRY_T *p_entry, UINT32 type)
{
    FILE_DENTRY_T *ep = (FILE_DENTRY_T *) p_entry;
    
    if (type == TYPE_UNUSED) {
        ep->type = 0x0;
    }
    else if (type == TYPE_DELETED) {
        ep->type &= ~0x80;
    }
    else if (type == TYPE_STREAM) {
        ep->type = 0xC0;
    }
    else if (type == TYPE_EXTEND) {
        ep->type = 0xC1;
    }
    else if (type == TYPE_BITMAP) {
        ep->type = 0x81;
    }
    else if (type == TYPE_UPCASE) {
        ep->type = 0x82;
    }
    else if (type == TYPE_VOLUME) {
        ep->type = 0x83;
    }
    else if (type == TYPE_DIR) {
        ep->type = 0x85;
        SET16_A(ep->attr, ATTR_SUBDIR);
    }
    else if (type == TYPE_FILE) {
        ep->type = 0x85;
        SET16_A(ep->attr, ATTR_ARCHIVE);
    }
    else if (type == TYPE_SYMLINK) {
        ep->type = 0x85;
        SET16_A(ep->attr, ATTR_ARCHIVE | ATTR_SYMLINK);
    }
} /* end of exfat_set_entry_type */

UINT32 fat_get_entry_attr(DENTRY_T *p_entry)
{
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    return((UINT32) ep->attr);
} /* end of fat_get_entry_attr */

UINT32 exfat_get_entry_attr(DENTRY_T *p_entry)
{
    FILE_DENTRY_T *ep = (FILE_DENTRY_T *) p_entry;
    return((UINT32) GET16_A(ep->attr));
} /* end of exfat_get_entry_attr */

void fat_set_entry_attr(DENTRY_T *p_entry, UINT32 attr)
{
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    ep->attr = (UINT8) attr;    
} /* end of fat_set_entry_attr */

void exfat_set_entry_attr(DENTRY_T *p_entry, UINT32 attr)
{
    FILE_DENTRY_T *ep = (FILE_DENTRY_T *) p_entry;
    SET16_A(ep->attr, (UINT16) attr);    
} /* end of exfat_set_entry_attr */

UINT8 fat_get_entry_flag(DENTRY_T *p_entry)
{
    return(0x01);
} /* end of fat_get_entry_flag */

UINT8 exfat_get_entry_flag(DENTRY_T *p_entry)
{
    STRM_DENTRY_T *ep = (STRM_DENTRY_T *) p_entry;
    return(ep->flags);
} /* end of exfat_get_entry_flag */

void fat_set_entry_flag(DENTRY_T *p_entry, UINT8 flags)
{
} /* end of fat_set_entry_flag */

void exfat_set_entry_flag(DENTRY_T *p_entry, UINT8 flags)
{
    STRM_DENTRY_T *ep = (STRM_DENTRY_T *) p_entry;
    ep->flags = flags;
} /* end of exfat_set_entry_flag */

UINT32 fat_get_entry_clu0(DENTRY_T *p_entry)
{
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    return((GET32_A(ep->start_clu_hi) << 16) | GET16_A(ep->start_clu_lo));
} /* end of fat_get_entry_clu0 */

UINT32 exfat_get_entry_clu0(DENTRY_T *p_entry)
{
    STRM_DENTRY_T *ep = (STRM_DENTRY_T *) p_entry;
    return(GET32_A(ep->start_clu));
} /* end of exfat_get_entry_clu0 */

void fat_set_entry_clu0(DENTRY_T *p_entry, UINT32 clu0)
{
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    SET16_A(ep->start_clu_lo, CLUSTER_16(clu0));
    SET16_A(ep->start_clu_hi, CLUSTER_16(clu0 >> 16));
} /* end of fat_set_entry_clu0 */

void exfat_set_entry_clu0(DENTRY_T *p_entry, UINT32 clu0)
{
    STRM_DENTRY_T *ep = (STRM_DENTRY_T *) p_entry;
    SET32_A(ep->start_clu, clu0);    
} /* end of exfat_set_entry_clu0 */

UINT64 fat_get_entry_size(DENTRY_T *p_entry)
{
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    return((UINT64) GET32_A(ep->size));
} /* end of fat_get_entry_size */

UINT64 exfat_get_entry_size(DENTRY_T *p_entry)
{
    STRM_DENTRY_T *ep = (STRM_DENTRY_T *) p_entry;
    return(GET64_A(ep->valid_size));
} /* end of exfat_get_entry_size */

void fat_set_entry_size(DENTRY_T *p_entry, UINT64 size)
{
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    SET32_A(ep->size, (UINT32) size);    
} /* end of fat_set_entry_size */

void exfat_set_entry_size(DENTRY_T *p_entry, UINT64 size)
{
    STRM_DENTRY_T *ep = (STRM_DENTRY_T *) p_entry;
    SET64_A(ep->valid_size, size);    
    SET64_A(ep->size, size);    
} /* end of exfat_set_entry_size */

void fat_get_entry_time(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode)
{
    UINT16 t = 0x00, d = 0x21;
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    
    switch (mode) {
    case TM_CREATE:
        t = GET16_A(ep->create_time);
        d = GET16_A(ep->create_date);
        break;
    case TM_MODIFY:
        t = GET16_A(ep->modify_time);
        d = GET16_A(ep->modify_date);
        break;
    }        
    
    tp->sec  = (t & 0x001F) << 1;
    tp->min  = (t >> 5) & 0x003F;
    tp->hour = (t >> 11);
    tp->day  = (d & 0x001F);
    tp->mon  = (d >> 5) & 0x000F;
    tp->year = (d >> 9); 
} /* end of fat_get_entry_time */

void exfat_get_entry_time(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode)
{
    UINT16 t = 0x00, d = 0x21;
    FILE_DENTRY_T *ep = (FILE_DENTRY_T *) p_entry;
    
    switch (mode) {
    case TM_CREATE:
        t = GET16_A(ep->create_time);
        d = GET16_A(ep->create_date);
        break;
    case TM_MODIFY:
        t = GET16_A(ep->modify_time);
        d = GET16_A(ep->modify_date);
        break;
    case TM_ACCESS:
        t = GET16_A(ep->access_time);
        d = GET16_A(ep->access_date);
        break;
    }        
    
    tp->sec  = (t & 0x001F) << 1;
    tp->min  = (t >> 5) & 0x003F;
    tp->hour = (t >> 11);
    tp->day  = (d & 0x001F);
    tp->mon  = (d >> 5) & 0x000F;
    tp->year = (d >> 9);
} /* end of exfat_get_entry_time */

void fat_set_entry_time(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode)
{
    UINT16 t, d;
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;

    t = (tp->hour << 11) | (tp->min << 5) | (tp->sec >> 1); 
    d = (tp->year <<  9) | (tp->mon << 5) |  tp->day;

    switch (mode) {
    case TM_CREATE:
        SET16_A(ep->create_time, t);
        SET16_A(ep->create_date, d);
        break;
    case TM_MODIFY:
        SET16_A(ep->modify_time, t);
        SET16_A(ep->modify_date, d);
        break;
    }
} /* end of fat_set_entry_time */

void exfat_set_entry_time(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode)
{
    UINT16 t, d;
    FILE_DENTRY_T *ep = (FILE_DENTRY_T *) p_entry;

    t = (tp->hour << 11) | (tp->min << 5) | (tp->sec >> 1); 
    d = (tp->year <<  9) | (tp->mon << 5) |  tp->day;

    switch (mode) {
    case TM_CREATE:
        SET16_A(ep->create_time, t);
        SET16_A(ep->create_date, d);
        break;
    case TM_MODIFY:
        SET16_A(ep->modify_time, t);
        SET16_A(ep->modify_date, d);
        break;
    case TM_ACCESS:
        SET16_A(ep->access_time, t);
        SET16_A(ep->access_date, d);
        break;
    }
} /* end of exfat_set_entry_time */

void fat_init_dir_entry(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, UINT32 type,
                        UINT32 start_clu, UINT8 flags, UINT64 size)
{
    BUFID_T sector;
    DOS_DENTRY_T *dos_ep;
   
    dos_ep = (DOS_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry, &sector);
    fill_dos_entry(dos_ep, type, start_clu, (UINT32) size);
    buf_modify(sb, sector);
} /* end of fat_init_dir_entry */

void exfat_init_dir_entry(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, UINT32 type,
                        UINT32 start_clu, UINT8 flags, UINT64 size)
{
    BUFID_T sector;
    FILE_DENTRY_T *file_ep;
    STRM_DENTRY_T *strm_ep;

    file_ep = (FILE_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry, &sector);
    fill_file_entry(file_ep, type);
    buf_modify(sb, sector);

    strm_ep = (STRM_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry+1, &sector);
    fill_strm_entry(strm_ep, flags, start_clu, size);
    buf_modify(sb, sector);
} /* end of exfat_init_dir_entry */

void fat_init_ext_entry(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, INT32 num_entries,
                        UNI_NAME_T *p_uniname, DOS_NAME_T *p_dosname)
{
    INT32 i;
    UINT8 chksum;
    UINT16 *uniname = p_uniname->name;
    BUFID_T sector;
    DOS_DENTRY_T *dos_ep;
    EXT_DENTRY_T *ext_ep;
   
    dos_ep = (DOS_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry, &sector);
    dos_ep->lcase = p_dosname->name_case;
    MEMCPY(dos_ep->name, p_dosname->name, DOS_NAME_LENGTH);

    if ((--num_entries) > 0) {
        chksum = calc_checksum_1byte((void *) dos_ep->name, DOS_NAME_LENGTH, 0);
        buf_modify(sb, sector);
    
        for (i = 1; i < num_entries; i++) {
            ext_ep = (EXT_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry-i, &sector);            
            fill_ext_entry(ext_ep, i, chksum, uniname);
            buf_modify(sb, sector);
            uniname += 13;
        }
    
        ext_ep = (EXT_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry-i, &sector);
        fill_ext_entry(ext_ep, i+0x40, chksum, uniname);
        buf_modify(sb, sector);
    }
    else {
        buf_modify(sb, sector);
    }
} /* end of fat_init_ext_entry */

void exfat_init_ext_entry(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, INT32 num_entries,
                        UNI_NAME_T *p_uniname, DOS_NAME_T *p_dosname)
{
    INT32 i;
    UINT16 *uniname = p_uniname->name;
    BUFID_T sector;
    FILE_DENTRY_T *file_ep;
    STRM_DENTRY_T *strm_ep;
    NAME_DENTRY_T *name_ep;

    file_ep = (FILE_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry, &sector);
    file_ep->num_ext = (UINT8)(num_entries - 1);
    buf_modify(sb, sector);
   
    strm_ep = (STRM_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry+1, &sector);
    strm_ep->name_len = p_uniname->name_len;
    SET16_A(strm_ep->name_hash, p_uniname->name_hash);
    buf_modify(sb, sector);

    for (i = 2; i < num_entries; i++) {
        name_ep = (NAME_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry+i, &sector);
        fill_name_entry(name_ep, uniname);
        buf_modify(sb, sector);
        uniname += 15;
    }
    
    update_dir_checksum(sb, p_dir, entry);
} /* end of exfat_init_ext_entry */

void fill_dos_entry(DOS_DENTRY_T *ep, UINT32 type, UINT32 start_clu, UINT32 size)
{
    TIMESTAMP_T tm, *tp;
    
    fat_set_entry_type((DENTRY_T *) ep, type);
    SET16_A(ep->start_clu_lo, CLUSTER_16(start_clu));
    SET16_A(ep->start_clu_hi, CLUSTER_16(start_clu >> 16));
    SET32_A(ep->size, size);    
    
    tp = tm_current(&tm);
    fat_set_entry_time((DENTRY_T *) ep, tp, TM_CREATE);
    fat_set_entry_time((DENTRY_T *) ep, tp, TM_MODIFY);
    SET16_A(ep->access_date, 0);
    ep->create_time_ms = 0;
} /* end of init_dos_entry */

void fill_ext_entry(EXT_DENTRY_T *ep, INT32 order, UINT8 chksum, UINT16 *uniname)
{
    INT32 i;
    UINT8 end = FALSE;

    fat_set_entry_type((DENTRY_T *) ep, TYPE_EXTEND);
    ep->order = (UINT8) order;
    ep->sysid = 0;
    ep->checksum = chksum;
    SET16_A(ep->start_clu, 0);

    for (i = 0; i < 10; i += 2) {
        if (!end) {
            SET16(ep->unicode_0_4+i, *uniname);
            if (*uniname == 0x0) end = TRUE;
            else uniname++;
        }
        else {
            SET16(ep->unicode_0_4+i, 0xFFFF);
        }
    }

    for (i = 0; i < 12; i += 2) {
        if (!end) {
            SET16_A(ep->unicode_5_10+i, *uniname);
            if (*uniname == 0x0) end = TRUE;
            else uniname++;
        }
        else {
            SET16_A(ep->unicode_5_10+i, 0xFFFF);
        }
    }

    for (i = 0; i < 4; i += 2) {
        if (!end) {
            SET16_A(ep->unicode_11_12+i, *uniname);
            if (*uniname == 0x0) end = TRUE;
            else uniname++;
        }
        else {
            SET16_A(ep->unicode_11_12+i, 0xFFFF);
        }
    }
} /* end of init_ext_entry */

void fill_file_entry(FILE_DENTRY_T *ep, UINT32 type)
{
    TIMESTAMP_T tm, *tp;
    
    exfat_set_entry_type((DENTRY_T *) ep, type);
    
    tp = tm_current(&tm);
    exfat_set_entry_time((DENTRY_T *) ep, tp, TM_CREATE);
    exfat_set_entry_time((DENTRY_T *) ep, tp, TM_MODIFY);
    exfat_set_entry_time((DENTRY_T *) ep, tp, TM_ACCESS);
    ep->create_time_ms = 0;
    ep->modify_time_ms = 0;
    ep->access_time_ms = 0;
} /* end of init_file_entry */

void fill_strm_entry(STRM_DENTRY_T *ep, UINT8 flags, UINT32 start_clu, UINT64 size)
{
    exfat_set_entry_type((DENTRY_T *) ep, TYPE_STREAM);
    ep->flags = flags;
    SET32_A(ep->start_clu, start_clu);    
    SET64_A(ep->valid_size, size);    
    SET64_A(ep->size, size);
} /* end of init_strm_entry */

void fill_name_entry(NAME_DENTRY_T *ep, UINT16 *uniname)
{
    INT32 i;

    exfat_set_entry_type((DENTRY_T *) ep, TYPE_EXTEND);
    ep->flags = 0x0;
    
    for (i = 0; i < 30; i++, i++) {
        SET16_A(ep->unicode_0_14+i, *uniname);
        if (*uniname == 0x0) break;
        uniname++;
    }
} /* end of init_name_entry */

void fat_delete_dir_entry(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, INT32 order, INT32 num_entries)
{
    INT32 i;
    BUFID_T sector;
    DENTRY_T *ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    for (i = num_entries-1; i >= order; i--) {
        ep = get_entry_in_dir(sb, p_dir, entry-i, &sector);
        p_fs->set_entry_type(ep, TYPE_DELETED);        
        buf_modify(sb, sector);
    }
} /* end of fat_delete_dir_entry */

void exfat_delete_dir_entry(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, INT32 order, INT32 num_entries)
{
    INT32 i;
    BUFID_T sector;
    DENTRY_T *ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    for (i = order; i < num_entries; i++) {
        ep = get_entry_in_dir(sb, p_dir, entry+i, &sector);
        p_fs->set_entry_type(ep, TYPE_DELETED);
        buf_modify(sb, sector);
    }
} /* end of exfat_delete_dir_entry */

void update_dir_checksum(struct super_block *sb, CHAIN_T *p_dir, INT32 entry)
{
    INT32 i, num_entries;
    UINT16 chksum;
    BUFID_T sector_fil, sector_ext;
    FILE_DENTRY_T *file_ep;
    DENTRY_T *ep;
    
    file_ep = (FILE_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry, &sector_fil);
    
    num_entries = (INT32) file_ep->num_ext + 1;
    chksum = calc_checksum_2byte((void *) file_ep, DENTRY_SIZE, 0, CS_DIR_ENTRY);
    
    for (i = 1; i < num_entries; i++) {
        ep = get_entry_in_dir(sb, p_dir, entry+i, &sector_ext);
        chksum = calc_checksum_2byte((void *) ep, DENTRY_SIZE, chksum, CS_DEFAULT);
        buf_unlock(sb, sector_ext);
    }

    SET16_A(file_ep->checksum, chksum);
    buf_modify(sb, sector_fil);
} /* end of update_dir_checksum */

void find_location(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, UINT32 *sector, INT32 *offset)
{
    INT32 off, clu_offset;
    UINT32 clu;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    off = entry << DENTRY_SIZE_BITS;

    if (p_dir->dir == CLUSTER_32(0)) { /* FAT16 root_dir */
        *offset = off & p_bd->sector_size_mask;
        *sector = off >> p_bd->sector_size_bits;
        *sector += p_fs->root_start_sector;
    }
    else {
        clu_offset = off >> p_fs->cluster_size_bits;
        clu = p_dir->dir;

        if (p_dir->flags == 0x03) {
            clu += clu_offset;
        }
        else {
            while (clu_offset > 0) {
                clu = FAT_read(sb, clu);
                clu_offset--;
            }
        }

        off &= p_fs->cluster_size - 1;                  /* byte offset in cluster */

        *offset = off & p_bd->sector_size_mask;  /* byte offset in sector    */
        *sector = off >> p_bd->sector_size_bits; /* sector offset in cluster */
        *sector += START_SECTOR(clu);
    }
} /* end of find_location */

DENTRY_T *get_entry_in_dir(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, BUFID_T *sector)
{
    INT32 off;
    UINT32 sec;
    UINT8 *buf;

    find_location(sb, p_dir, entry, &sec, &off);

#if (FFS_CONFIG_CACHE_ENABLED == 1)
    buf = buf_getblk(sb, sec);
    *sector = sec;
#else
    *sector = buf_getblk(sb, sec);
    buf = (UINT8 *) (*sector)->b_data;
#endif
    
    return((DENTRY_T *)(buf + off));
} /* end of get_entry_in_dir */

/* search EMPTY CONTINUOUS "num_entries" entries */
INT32 search_deleted_or_unused_entry(struct super_block *sb, CHAIN_T *p_dir, INT32 num_entries)
{
    INT32 i, dentry, num_empty = 0;
    INT32 dentries_per_clu;
    UINT32 type;
    BUFID_T sector;
    CHAIN_T clu;
    DENTRY_T *ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
        dentries_per_clu = p_fs->dentries_per_clu;

    if (p_fs->hint_uentry.dir == p_dir->dir) {
        if (p_fs->hint_uentry.entry == -1) return(-1);
            
        clu.dir = p_fs->hint_uentry.clu.dir;
        clu.size = p_fs->hint_uentry.clu.size;
        clu.flags = p_fs->hint_uentry.clu.flags;
    
        dentry = p_fs->hint_uentry.entry;
    }
    else {
        p_fs->hint_uentry.entry = -1;
        
        clu.dir = p_dir->dir;
        clu.size = p_dir->size;
        clu.flags = p_dir->flags;
        
        dentry = 0;
    }
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
            i = dentry % dentries_per_clu;
        else
            i = dentry & (dentries_per_clu-1);
        
        for ( ; i < dentries_per_clu; i++, dentry++) {
            ep = get_entry_in_dir(sb, &clu, i, &sector);
            type = p_fs->get_entry_type(ep);
            buf_unlock(sb, sector);

            if (type == TYPE_UNUSED) {
                num_empty++;
                if (p_fs->hint_uentry.entry == -1) {
                    p_fs->hint_uentry.dir = p_dir->dir;
                    p_fs->hint_uentry.entry = dentry;
                    
                    p_fs->hint_uentry.clu.dir = clu.dir;
                    p_fs->hint_uentry.clu.size = clu.size;
                    p_fs->hint_uentry.clu.flags = clu.flags;
                }
            }
            else if (type == TYPE_DELETED) {
                num_empty++;
            }
            else { 
                num_empty = 0;
            }

            if (num_empty >= num_entries) {
                p_fs->hint_uentry.dir = CLUSTER_32(~0);
                p_fs->hint_uentry.entry = -1;
                
                if (p_fs->vol_type == EXFAT)
                    return(dentry - (num_entries-1));
                else
                    return(dentry);
            }
        }
            
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
        
        if (clu.flags == 0x03) {
            if ((--clu.size) > 0) clu.dir++;
            else clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = FAT_read(sb, clu.dir);
        }
    }
    
    return(-1);
} /* end of search_deleted_or_unused_entry */

INT32 find_empty_entry(struct inode *dir_inode, CHAIN_T *p_dir, INT32 num_entries)
{
    INT32 ret, dentry;
    UINT32 last_clu;
    UINT64 size = 0;
    BUFID_T sector;
    CHAIN_T clu;
    DENTRY_T *ep = NULL;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(dir_inode)->fid);

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        return(search_deleted_or_unused_entry(sb, p_dir, num_entries));

    while ((dentry = search_deleted_or_unused_entry(sb, p_dir, num_entries)) < 0) {
        if (p_fs->dev_ejected) break;

        if (p_fs->vol_type == EXFAT) {
            if (p_dir->dir != p_fs->root_dir) {
                size = i_size_read(dir_inode); 
            }
        }
        
        last_clu = find_last_cluster(sb, p_dir);
        
        clu.dir = last_clu + 1;
        clu.size = 0;
        clu.flags = p_dir->flags;

        /* (1) allocate a cluster */
        ret = p_fs->alloc_cluster(sb, 1, &clu);
        if (ret < 1) return(-1);

        clear_cluster(sb, clu.dir);

        /* (2) append to the FAT chain */
        if (clu.flags != p_dir->flags) {
            exfat_chain_cont_cluster(sb, p_dir->dir, p_dir->size);
            p_dir->flags = 0x01;
            p_fs->hint_uentry.clu.flags = 0x01;
        }
        if (clu.flags == 0x01) FAT_write(sb, last_clu, clu.dir);
        
        if (p_fs->hint_uentry.entry == -1) {
            p_fs->hint_uentry.dir = p_dir->dir;
            p_fs->hint_uentry.entry = p_dir->size << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);
            
            p_fs->hint_uentry.clu.dir = clu.dir;
            p_fs->hint_uentry.clu.size = 0;
            p_fs->hint_uentry.clu.flags = clu.flags;            
        }
        p_fs->hint_uentry.clu.size++;
        p_dir->size++;

        /* (3) update the directory entry */
        if (p_fs->vol_type == EXFAT) {
            if (p_dir->dir != p_fs->root_dir) {                
                size += p_fs->cluster_size;

                EXFAT_I(dir_inode)->fid.size = size;
                EXFAT_I(dir_inode)->fid.flags = p_dir->flags;
                
                ep = get_entry_in_dir(sb, &(fid->dir), fid->entry+1, &sector);
                p_fs->set_entry_size(ep, size);
                p_fs->set_entry_flag(ep, p_dir->flags);
                buf_modify(sb, sector);

                update_dir_checksum(sb, &(fid->dir), fid->entry);
            }
        }
        
        i_size_write(dir_inode, size);
        EXFAT_I(dir_inode)->mmu_private = size;
        dir_inode->i_blocks += 1 << (p_fs->cluster_size_bits - dir_inode->i_blkbits);
    }

    return(dentry);
} /* end of find_empty_entry */

/* return values of fat_find_dir_entry()
   >= 0 : return dir entiry position with the name in dir
   -1 : (root dir, ".") it is the root dir itself
   -2 : entry with the name does not exist */
INT32 fat_find_dir_entry(struct super_block *sb, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, INT32 num_entries, DOS_NAME_T *p_dosname, UINT32 type)
{
    INT32 i, dentry = 0, lossy = FALSE;
    INT32 order = 0, is_feasible_entry = TRUE, has_ext_entry = FALSE;
    INT32 dentries_per_clu, num_empty = 0;
    UINT32 entry_type;
    UINT16 entry_uniname[14], *uniname = NULL, unichar;
    BUFID_T sector;
    CHAIN_T clu;
    DENTRY_T *ep;
    DOS_DENTRY_T *dos_ep;
    EXT_DENTRY_T *ext_ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (p_dir->dir == p_fs->root_dir) {
        if ((!nls_uniname_cmp(sb, p_uniname->name, (UINT16 *) UNI_CUR_DIR_NAME)) || 
            (!nls_uniname_cmp(sb, p_uniname->name, (UINT16 *) UNI_PAR_DIR_NAME))) {
            return(-1); // special case, root directory itself
        }
    }

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
        dentries_per_clu = p_fs->dentries_per_clu;
        
    clu.dir = p_dir->dir;
    clu.flags = p_dir->flags;
    
    p_fs->hint_uentry.dir = p_dir->dir;
    p_fs->hint_uentry.entry = -1;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < dentries_per_clu; i++, dentry++) {
            ep = get_entry_in_dir(sb, &clu, i, &sector);
            entry_type = p_fs->get_entry_type(ep);

            if ((entry_type == TYPE_UNUSED) || (entry_type == TYPE_DELETED)) {
                is_feasible_entry = TRUE;
                has_ext_entry = FALSE;
                
                if (p_fs->hint_uentry.entry == -1) {
                    num_empty++;
                    
                    if (num_empty == 1) {
                        p_fs->hint_uentry.clu.dir = clu.dir;
                        p_fs->hint_uentry.clu.flags = clu.flags;
                    }
                    if ((num_empty >= num_entries) || (entry_type == TYPE_UNUSED)) {
                        p_fs->hint_uentry.entry = dentry - (num_empty-1);
                    }
                }
                
                if (entry_type == TYPE_UNUSED) {
                    buf_unlock(sb, sector);
                    return(-2);
                }
            }
            else {
                num_empty = 0;
                
                if ((entry_type == TYPE_FILE) || (entry_type == TYPE_DIR)) {
                    if ((type == TYPE_ALL) || (type == entry_type)) {
                        if (is_feasible_entry && has_ext_entry) {
                            p_fs->hint_uentry.dir = CLUSTER_32(~0);
                            p_fs->hint_uentry.entry = -1;
                            buf_unlock(sb, sector);
                            return(dentry);
                        }
    
                        dos_ep = (DOS_DENTRY_T *) ep;
                        if ((!lossy) && (!nls_dosname_cmp(sb, p_dosname->name, dos_ep->name))) {
                            p_fs->hint_uentry.dir = CLUSTER_32(~0);
                            p_fs->hint_uentry.entry = -1;
                            buf_unlock(sb, sector);
                            return(dentry);
                        }
                    }
                    is_feasible_entry = TRUE;
                    has_ext_entry = FALSE;
                }
                else if (entry_type == TYPE_EXTEND) {
                    if (is_feasible_entry) {
                        ext_ep = (EXT_DENTRY_T *) ep;
                        if (ext_ep->order > 0x40) {
                            order = (INT32)(ext_ep->order - 0x40);
                            uniname = p_uniname->name + 13 * (order-1);
                            /* last ext entry */
                            unichar = 0x0;
                        }
                        else if(uniname != NULL){ 
				
                            order = (INT32) ext_ep->order;
                            uniname -= 13;

                            unichar = *(uniname+13);
                            *(uniname+13) = 0x0;
                        }
				if(uniname != NULL)    
				{
					extract_uni_name_from_ext_entry(ext_ep, entry_uniname, order);

					if (nls_uniname_cmp(sb, uniname, entry_uniname)) {
						is_feasible_entry = FALSE;
					}

					if (unichar > 0x0) {
						*(uniname+13) = unichar;                        
					}
				}
                    }
                    has_ext_entry = TRUE;
                }
                else {
                    is_feasible_entry = TRUE;
                    has_ext_entry = FALSE;
                }
            }
            buf_unlock(sb, sector);
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */

        clu.dir = FAT_read(sb, clu.dir);
    }
    
    return(-2);
} /* end of fat_find_dir_entry */

/* return values of exfat_find_dir_entry()
   >= 0 : return dir entiry position with the name in dir
   -1 : (root dir, ".") it is the root dir itself
   -2 : entry with the name does not exist */
INT32 exfat_find_dir_entry(struct super_block *sb, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, INT32 num_entries, DOS_NAME_T *p_dosname, UINT32 type)
{
    INT32 i, dentry = 0, num_ext_entries = 0;
    INT32 order = 0, is_feasible_entry = FALSE;
    INT32 dentries_per_clu, num_empty = 0;
    UINT32 entry_type;
    UINT16 entry_uniname[16], *uniname = NULL, unichar;
    BUFID_T sector;
    CHAIN_T clu;
    DENTRY_T *ep;
    FILE_DENTRY_T *file_ep;
    STRM_DENTRY_T *strm_ep;
    NAME_DENTRY_T *name_ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (p_dir->dir == p_fs->root_dir) {
        if ((!nls_uniname_cmp(sb, p_uniname->name, (UINT16 *) UNI_CUR_DIR_NAME)) || 
            (!nls_uniname_cmp(sb, p_uniname->name, (UINT16 *) UNI_PAR_DIR_NAME)))
            return(-1); // special case, root directory itself
    }

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
        dentries_per_clu = p_fs->dentries_per_clu;
        
    clu.dir = p_dir->dir;
    clu.size = p_dir->size;
    clu.flags = p_dir->flags;
    
    p_fs->hint_uentry.dir = p_dir->dir;
    p_fs->hint_uentry.entry = -1;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < dentries_per_clu; i++, dentry++) {
            ep = get_entry_in_dir(sb, &clu, i, &sector);
            entry_type = p_fs->get_entry_type(ep);

            if ((entry_type == TYPE_UNUSED) || (entry_type == TYPE_DELETED)) {
                is_feasible_entry = FALSE;
                
                if (p_fs->hint_uentry.entry == -1) {
                    num_empty++;
                    
                    if (num_empty == 1) {
                        p_fs->hint_uentry.clu.dir = clu.dir;
                        p_fs->hint_uentry.clu.size = clu.size;
                        p_fs->hint_uentry.clu.flags = clu.flags;
                    }
                    if ((num_empty >= num_entries) || (entry_type == TYPE_UNUSED)) {
                        p_fs->hint_uentry.entry = dentry - (num_empty-1);
                    }
                }
                
                if (entry_type == TYPE_UNUSED) {
                    buf_unlock(sb, sector);
                    return(-2);
                }
            }
            else {
                num_empty = 0;
                
                if ((entry_type == TYPE_FILE) || (entry_type == TYPE_DIR)) {
                    if ((type == TYPE_ALL) || (type == entry_type)) {
                        file_ep = (FILE_DENTRY_T *) ep;
                        num_ext_entries = file_ep->num_ext;
                        is_feasible_entry = TRUE;
                    }
                    else {
                        is_feasible_entry = FALSE;
                    }
                }
                else if (entry_type == TYPE_STREAM) {
                    if (is_feasible_entry) {
                        strm_ep = (STRM_DENTRY_T *) ep;
                        if ((p_uniname->name_hash == GET16_A(strm_ep->name_hash)) &&
                            (p_uniname->name_len == strm_ep->name_len)) {
                            order = 1;
                        }
                        else {
                            is_feasible_entry = FALSE;
                        }
                    }
                }
                else if (entry_type == TYPE_EXTEND) {
                    if (is_feasible_entry) {
                        name_ep = (NAME_DENTRY_T *) ep;

                        if ((++order) == 2) uniname = p_uniname->name;
                        else uniname += 15;
                            
                        if (order == num_ext_entries) {
                            /* last ext entry */
                            unichar = 0x0;
                        }
                        else {
                            unichar = *(uniname+15);
                            *(uniname+15) = 0x0;
                        }

                        extract_uni_name_from_name_entry(name_ep, entry_uniname, order);

                        if (nls_uniname_cmp(sb, uniname, entry_uniname)) {
                            is_feasible_entry = FALSE;
                        }
                        else if (order == num_ext_entries) {
                            p_fs->hint_uentry.dir = CLUSTER_32(~0);
                            p_fs->hint_uentry.entry = -1;
                            buf_unlock(sb, sector);
                            return(dentry - (num_ext_entries));
                        }
                        
                        if (unichar > 0x0) { 
                            *(uniname+15) = unichar;
                        }
                    }
                }
                else {
                    is_feasible_entry = FALSE;
                }
            }
            buf_unlock(sb, sector);
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
        
        if (clu.flags == 0x03) {
            if ((--clu.size) > 0) clu.dir++;
            else clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = FAT_read(sb, clu.dir);
        }
    }
    
    return(-2);
} /* end of exfat_find_dir_entry */

INT32 fat_count_ext_entries(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, DENTRY_T *p_entry)
{
    INT32 count = 0;
    UINT8 chksum;
    BUFID_T sector;
    DOS_DENTRY_T *dos_ep = (DOS_DENTRY_T *) p_entry;
    EXT_DENTRY_T *ext_ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    chksum = calc_checksum_1byte((void *) dos_ep->name, DOS_NAME_LENGTH, 0);
    
    for (entry--; entry >= 0; entry--) {
        ext_ep = (EXT_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry, &sector);
        
        if ((p_fs->get_entry_type((DENTRY_T *) ext_ep) == TYPE_EXTEND) && 
            (ext_ep->checksum == chksum)) {
            count++;
            if (ext_ep->order > 0x40) {
                buf_unlock(sb, sector);
                return(count);
            }
        }
        else {
            buf_unlock(sb, sector);
            return(count);
        }
        
        buf_unlock(sb, sector);
    }

    return(count);
} /* end of fat_count_ext_entries */

INT32 exfat_count_ext_entries(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, DENTRY_T *p_entry)
{
    INT32 i, count = 0;
    UINT32 type;
    BUFID_T sector;
    FILE_DENTRY_T *file_ep = (FILE_DENTRY_T *) p_entry;
    DENTRY_T *ext_ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    for (i = 0, entry++; i < file_ep->num_ext; i++, entry++) {
        ext_ep = get_entry_in_dir(sb, p_dir, entry, &sector);
        type = p_fs->get_entry_type(ext_ep);
        buf_unlock(sb, sector);

        if ((type == TYPE_EXTEND) || (type == TYPE_STREAM)) {
            count++;
        }
        else {
            return(count);
        }
    }
    
    return(count);
} /* end of exfat_count_ext_entries */

INT32 count_dos_name_entries(struct super_block *sb, CHAIN_T *p_dir, UINT32 type)
{
    INT32 i, count = 0;
    INT32 dentries_per_clu;
    UINT32 entry_type;
    BUFID_T sector;
    CHAIN_T clu;
    DENTRY_T *ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
        dentries_per_clu = p_fs->dentries_per_clu;
    
    clu.dir = p_dir->dir;
    clu.size = p_dir->size;
    clu.flags = p_dir->flags;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < dentries_per_clu; i++) {
            ep = get_entry_in_dir(sb, &clu, i, &sector);
            entry_type = p_fs->get_entry_type(ep);
            buf_unlock(sb, sector);

            if (entry_type == TYPE_UNUSED)
                return(count);
            if (!(type & TYPE_CRITICAL_PRI) && !(type & TYPE_BENIGN_PRI))
                continue;
                    
            if ((type == TYPE_ALL) || (type == entry_type)) count++;
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
            
        if (clu.flags == 0x03) {
            if ((--clu.size) > 0) clu.dir++;
            else clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = FAT_read(sb, clu.dir);
        }
    }
    
    return(count);
} /* end of count_dos_name_entries */

BOOL is_dir_empty(struct super_block *sb, CHAIN_T *p_dir)
{
    INT32 i, count = 0;
    INT32 dentries_per_clu;
    UINT32 type;
    BUFID_T sector;
    CHAIN_T clu;
    DENTRY_T *ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
        dentries_per_clu = p_fs->dentries_per_clu;
        
    clu.dir = p_dir->dir;
    clu.size = p_dir->size;
    clu.flags = p_dir->flags;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < dentries_per_clu; i++) {
            ep = get_entry_in_dir(sb, &clu, i, &sector);
            type = p_fs->get_entry_type(ep);
            buf_unlock(sb, sector);

            if (type == TYPE_UNUSED)
                return(TRUE);
            if ((type != TYPE_FILE) && (type != TYPE_DIR))
                continue;

            if (p_dir->dir == CLUSTER_32(0)) { /* FAT16 root_dir */
                return(FALSE);
            }
            else {
                if (p_fs->vol_type == EXFAT)
                    return(FALSE);
                if ((p_dir->dir == p_fs->root_dir) || ((++count) > 2))
                    return(FALSE);
            }
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
        
        if (clu.flags == 0x03) {
            if ((--clu.size) > 0) clu.dir++;
            else clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = FAT_read(sb, clu.dir);
        }
    }
    
    return(TRUE);
} /* end of is_dir_empty */

/*
 *  Name Conversion Functions
 */

/* input  : dir, uni_name
   output : num_of_entry, dos_name(format : aaaaaa~1.bbb) */
INT32 get_num_entries_and_dos_name(struct super_block *sb, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, INT32 *entries, DOS_NAME_T *p_dosname)
{
    INT32 ret, num_entries, lossy = FALSE;
    INT8 **r;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    num_entries = p_fs->calc_num_entries(p_uniname);
    if (num_entries == 0) return(FFS_INVALIDPATH);
        
    if (p_fs->vol_type != EXFAT) {
        nls_uniname_to_dosname(sb, p_dosname, p_uniname, &lossy);
        
        if (lossy) { 
            ret = fat_generate_dos_name(sb, p_dir, p_dosname);
            if (ret) return(ret);
        }
        else {
            for (r = reserved_names; *r; r++) {
                if (!STRNCMP((void *) p_dosname->name, *r, 8)) return(FFS_INVALIDPATH);
            }
            
            if (p_dosname->name_case != 0xFF) num_entries = 1; 
        }
        
        if (num_entries > 1) p_dosname->name_case = 0x0;
    }

    *entries = num_entries;

    return(FFS_SUCCESS);
} /* end of get_num_entries_and_dos_name */

void get_uni_name_from_dos_entry(struct super_block *sb, DOS_DENTRY_T *ep, UNI_NAME_T *p_uniname, UINT8 mode)
{
    DOS_NAME_T dos_name;
    
    if (mode == 0x0)
        dos_name.name_case = 0x0;
    else
        dos_name.name_case = ep->lcase;
    
    MEMCPY(dos_name.name, ep->name, DOS_NAME_LENGTH);
    nls_dosname_to_uniname(sb, p_uniname, &dos_name);
} /* end of get_uni_name_from_dos_entry */

void fat_get_uni_name_from_ext_entry(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, UINT16 *uniname)
{
    INT32 i;
    BUFID_T sector;
    EXT_DENTRY_T *ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    for (entry--, i = 1; entry >= 0; entry--, i++) {
        ep = (EXT_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry, &sector);
        
        if (p_fs->get_entry_type((DENTRY_T *) ep) == TYPE_EXTEND) {
            extract_uni_name_from_ext_entry(ep, uniname, i);
            if (ep->order > 0x40) {
                buf_unlock(sb, sector);
                return;
            }
        }
        else {
            buf_unlock(sb, sector);
            return;
        }
        
        buf_unlock(sb, sector);
        uniname += 13;
    }
} /* end of fat_get_uni_name_from_ext_entry */

void exfat_get_uni_name_from_ext_entry(struct super_block *sb, CHAIN_T *p_dir, INT32 entry, UINT16 *uniname)
{
    INT32 i, num_entries;
    BUFID_T sector;
    FILE_DENTRY_T *file_ep;
    NAME_DENTRY_T *name_ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    
    file_ep = (FILE_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry, &sector);
    num_entries = file_ep->num_ext;
    buf_unlock(sb, sector);

    for (entry+=2, i = 1; i < num_entries; entry++, i++) {
        name_ep = (NAME_DENTRY_T *) get_entry_in_dir(sb, p_dir, entry, &sector);
        
        if (p_fs->get_entry_type((DENTRY_T *) name_ep) == TYPE_EXTEND) {
            extract_uni_name_from_name_entry(name_ep, uniname, i);
        }
        else {
            buf_unlock(sb, sector);
            return;
        }

        buf_unlock(sb, sector);
        uniname += 15;
    }
} /* end of exfat_get_uni_name_from_ext_entry */

void extract_uni_name_from_ext_entry(EXT_DENTRY_T *ep, UINT16 *uniname, INT32 order)
{
    INT32 i;

    for (i = 0; i < 10; i += 2) {
        *uniname = GET16(ep->unicode_0_4+i); 
        if (*uniname == 0x0) return;
        uniname++;
    }
        
    if (order < 20) {
        for (i = 0; i < 12; i += 2) {
            *uniname = GET16_A(ep->unicode_5_10+i); 
            if (*uniname == 0x0) return;
            uniname++;
        }
    }
    else {
        for (i = 0; i < 8; i += 2) {
            *uniname = GET16_A(ep->unicode_5_10+i); 
            if (*uniname == 0x0) return;
            uniname++;
        }
        *uniname = 0x0; /* uniname[MAX_NAME_LENGTH-1] */
        return; 
    }
    
    for (i = 0; i < 4; i += 2) {
        *uniname = GET16_A(ep->unicode_11_12+i); 
        if (*uniname == 0x0) return;
        uniname++;
    }

    *uniname = 0x0;
} /* end of extract_uni_name_from_ext_entry */

void extract_uni_name_from_name_entry(NAME_DENTRY_T *ep, UINT16 *uniname, INT32 order)
{
    INT32 i;

    for (i = 0; i < 30; i += 2) {
        *uniname = GET16_A(ep->unicode_0_14+i); 
        if (*uniname == 0x0) return;
        uniname++;
    }

    *uniname = 0x0;
} /* end of extract_uni_name_from_name_entry */

INT32 fat_generate_dos_name(struct super_block *sb, CHAIN_T *p_dir, DOS_NAME_T *p_dosname)
{
    INT32 i, j, count = 0, count_begin = FALSE;
    INT32 dentries_per_clu;
    UINT32 type;
    UINT8 bmap[128/* 1 ~ 1023 */];
    BUFID_T sector;
    CHAIN_T clu;
    DOS_DENTRY_T *ep;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    Bitmap_clear_all(bmap, 128);
    Bitmap_set(bmap, 0);

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
        dentries_per_clu = p_fs->dentries_per_clu;
        
    clu.dir = p_dir->dir;
    clu.flags = p_dir->flags;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < dentries_per_clu; i++) {
            ep = (DOS_DENTRY_T *) get_entry_in_dir(sb, &clu, i, &sector);
            type = p_fs->get_entry_type((DENTRY_T *) ep);

            if (type == TYPE_UNUSED) {
                buf_unlock(sb, sector);
                break;
            }
            if ((type != TYPE_FILE) && (type != TYPE_DIR)) {
                buf_unlock(sb, sector);
                continue;
            }
                
            count = 0;
            count_begin = FALSE;
            
            for (j = 0; j < 8; j++) {
                if (ep->name[j] == ' ') 
                    break;
                    
                if (ep->name[j] == '~') {
                    count_begin = TRUE;
                }
                else if (count_begin) {
                    if ((ep->name[j] >= '0') && (ep->name[j] <= '9')) {
                        count = count * 10 + (ep->name[j] - '0');
                    }
                    else {
                        count = 0;
                        count_begin = FALSE;
                    }
                }
            }

            if ((count > 0) && (count < 1024))
                Bitmap_set(bmap, count);
                
            buf_unlock(sb, sector);
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
        
        clu.dir = FAT_read(sb, clu.dir);
    }
    
    count = 0;
    for (i = 0; i < 128; i++) {
        if (bmap[i] != 0xFF) {
            for (j = 0; j < 8; j++) {
                if (Bitmap_test(&(bmap[i]), j) == 0) {
                    count = (i << 3) + j;
                    break;
                }
            }
            if (count != 0) break;
        }
    }
    
    if ((count == 0) || (count >= 1024)) 
        return(FFS_FILEEXIST);
    else 
        fat_attach_count_to_dos_name(p_dosname->name, count);

    /* Now dos_name has DOS~????.EXT */
    return(FFS_SUCCESS);    
} /* end of generate_dos_name */

void fat_attach_count_to_dos_name(UINT8 *dosname, INT32 count)
{
    INT32 i, j, length;
    INT8 str_count[6];

    str_count[0] = '~';
    str_count[1] = '\0';
    my_itoa(&(str_count[1]), count);
    length = STRLEN(str_count);

    i = j = 0;
    while (j <= (8 - length)) {
        i = j;
        if (dosname[j] == ' ') break;
        if (dosname[j] & 0x80) j += 2;
        else j++;
    }

    for (j = 0; j < length; i++, j++) 
        dosname[i] = (UINT8) str_count[j];

    if (i == 7) dosname[7] = ' ';

} /* end of attach_count_to_dos_name */

INT32 fat_calc_num_entries(UNI_NAME_T *p_uniname)
{
    INT32 len;
    
    len = p_uniname->name_len;
    if (len == 0) return(0);
    
    /* 1 dos name entry + extended entries */        
    return((len-1) / 13 + 2);

} /* end of calc_num_enties */

INT32 exfat_calc_num_entries(UNI_NAME_T *p_uniname)
{
    INT32 len;
    
    len = p_uniname->name_len;
    if (len == 0) return(0);
    
    /* 1 file entry + 1 stream entry + name entries */
    return((len-1) / 15 + 3);

} /* end of exfat_calc_num_enties */

UINT8 calc_checksum_1byte(void *data, INT32 len, UINT8 chksum)
{
    INT32 i;
    UINT8 *c = (UINT8 *) data;

    for (i = 0; i < len; i++, c++) 
        chksum = (((chksum & 1) << 7) | ((chksum & 0xFE) >> 1)) + *c;
 
    return(chksum);
} /* end of calc_checksum_1byte */

UINT16 calc_checksum_2byte(void *data, INT32 len, UINT16 chksum, INT32 type)
{
    INT32 i;
    UINT8 *c = (UINT8 *) data;

    switch (type) {
    case CS_DIR_ENTRY:
        for (i = 0; i < len; i++, c++) {
            if ((i == 2) || (i == 3)) continue;
            chksum = (((chksum & 1) << 15) | ((chksum & 0xFFFE) >> 1)) + (UINT16) *c;
        }
        break;
    default:
        for (i = 0; i < len; i++, c++) {
            chksum = (((chksum & 1) << 15) | ((chksum & 0xFFFE) >> 1)) + (UINT16) *c;
        }
    }
    
    return(chksum);
} /* end of calc_checksum_2byte */

UINT32 calc_checksum_4byte(void *data, INT32 len, UINT32 chksum, INT32 type)
{
    INT32 i;
    UINT8 *c = (UINT8 *) data;

    switch (type) {
    case CS_PBR_SECTOR:
        for (i = 0; i < len; i++, c++) {
            if ((i == 106) || (i == 107) || (i == 112)) continue;
            chksum = (((chksum & 1) << 31) | ((chksum & 0xFFFFFFFE) >> 1)) + (UINT32) *c;
        }
        break;
    default:
        for (i = 0; i < len; i++, c++) {
            chksum = (((chksum & 1) << 31) | ((chksum & 0xFFFFFFFE) >> 1)) + (UINT32) *c;
        }
    }
    
    return(chksum);
} /* end of calc_checksum_4byte */

/*
 *  Name Resolution Functions
 */

INT32 resolve_path(struct inode *dir_inode, UINT8 *path, CHAIN_T *p_dir, UNI_NAME_T *p_uniname)
{
    INT32 lossy = FALSE;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *did = &(EXFAT_I(dir_inode)->fid);

    if (STRLEN(path) >= (MAX_NAME_LENGTH * MAX_CHARSET_SIZE))
        return(FFS_INVALIDPATH);
        
    STRCPY(name_buf, path);

    /* file name conversion */
    nls_cstring_to_uniname(sb, p_uniname, name_buf, &lossy);
    if (lossy) return(FFS_INVALIDPATH);
    
    /* check if this path name violates the name length limit */            
    if (p_uniname->name_len >= MAX_NAME_LENGTH) 
        return(FFS_INVALIDPATH);

    if (p_fs->vol_type == EXFAT)
        did->size = i_size_read(dir_inode);

    p_dir->dir = did->start_clu;
    p_dir->size = (INT32)(i_size_read(dir_inode) >> p_fs->cluster_size_bits);
    p_dir->flags = did->flags;
            
    return(FFS_SUCCESS);
} /* end of resolve_path */

/*
 *  File Operation Functions
 */

INT32 fat16_mount(struct super_block *sb, PBR_SECTOR_T *p_pbr)
{
    INT32 num_reserved, num_root_sectors;
    BPB16_T *p_bpb = (BPB16_T *) p_pbr->bpb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (p_bpb->num_fats == 0) return(FFS_FORMATERR);

    num_root_sectors = GET16(p_bpb->num_root_entries) << DENTRY_SIZE_BITS;
    num_root_sectors = ((num_root_sectors-1) >> p_bd->sector_size_bits) + 1;

    p_fs->sectors_per_clu = p_bpb->sectors_per_clu;
    p_fs->sectors_per_clu_bits = my_log2(p_bpb->sectors_per_clu);
    p_fs->cluster_size_bits = p_fs->sectors_per_clu_bits + p_bd->sector_size_bits;
    p_fs->cluster_size = 1 << p_fs->cluster_size_bits;

    p_fs->num_FAT_sectors = GET16(p_bpb->num_fat_sectors);

    p_fs->FAT1_start_sector = p_fs->PBR_sector + GET16(p_bpb->num_reserved);
    if (p_bpb->num_fats == 1) p_fs->FAT2_start_sector = p_fs->FAT1_start_sector;
    else p_fs->FAT2_start_sector = p_fs->FAT1_start_sector + p_fs->num_FAT_sectors;

    p_fs->root_start_sector = p_fs->FAT2_start_sector + p_fs->num_FAT_sectors;
    p_fs->data_start_sector = p_fs->root_start_sector + num_root_sectors;

    p_fs->num_sectors = GET16(p_bpb->num_sectors);
    if (p_fs->num_sectors == 0) p_fs->num_sectors = GET32(p_bpb->num_huge_sectors);

    num_reserved = p_fs->data_start_sector - p_fs->PBR_sector;
    p_fs->num_clusters = ((p_fs->num_sectors - num_reserved) >> p_fs->sectors_per_clu_bits) + 2; 
    /* because the cluster index starts with 2 */

    if (p_fs->num_clusters < FAT12_THRESHOLD) p_fs->vol_type = FAT12;
    else p_fs->vol_type = FAT16;
    p_fs->vol_id = GET32(p_bpb->vol_serial);

    p_fs->root_dir = 0;
    p_fs->dentries_in_root = GET16(p_bpb->num_root_entries);
    p_fs->dentries_per_clu = 1 << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);

    p_fs->vol_flag = VOL_CLEAN;
    p_fs->clu_srch_ptr = 2;
    p_fs->used_clusters = (UINT32) ~0;

    p_fs->alloc_cluster = fat_alloc_cluster;
    p_fs->free_cluster = fat_free_cluster;
    p_fs->count_used_clusters = fat_count_used_clusters;
    
    p_fs->init_dir_entry = fat_init_dir_entry;
    p_fs->init_ext_entry = fat_init_ext_entry;
    p_fs->find_dir_entry = fat_find_dir_entry;
    p_fs->delete_dir_entry = fat_delete_dir_entry;
    p_fs->get_uni_name_from_ext_entry = fat_get_uni_name_from_ext_entry;
    p_fs->count_ext_entries = fat_count_ext_entries;
    p_fs->calc_num_entries = fat_calc_num_entries;
        
    p_fs->get_entry_type = fat_get_entry_type;
    p_fs->set_entry_type = fat_set_entry_type;
    p_fs->get_entry_attr = fat_get_entry_attr;
    p_fs->set_entry_attr = fat_set_entry_attr;
    p_fs->get_entry_flag = fat_get_entry_flag;
    p_fs->set_entry_flag = fat_set_entry_flag;
    p_fs->get_entry_clu0 = fat_get_entry_clu0;
    p_fs->set_entry_clu0 = fat_set_entry_clu0;
    p_fs->get_entry_size = fat_get_entry_size;
    p_fs->set_entry_size = fat_set_entry_size;
    p_fs->get_entry_time = fat_get_entry_time;
    p_fs->set_entry_time = fat_set_entry_time;
    
    return(FFS_SUCCESS);
} /* end of fat16_mount */

INT32 fat32_mount(struct super_block *sb, PBR_SECTOR_T *p_pbr)
{
    INT32 num_reserved;
    BPB32_T *p_bpb = (BPB32_T *) p_pbr->bpb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (p_bpb->num_fats == 0) return(FFS_FORMATERR);

    p_fs->sectors_per_clu = p_bpb->sectors_per_clu;
    p_fs->sectors_per_clu_bits = my_log2(p_bpb->sectors_per_clu);
    p_fs->cluster_size_bits = p_fs->sectors_per_clu_bits + p_bd->sector_size_bits;
    p_fs->cluster_size = 1 << p_fs->cluster_size_bits;

    p_fs->num_FAT_sectors = GET32(p_bpb->num_fat32_sectors);

    p_fs->FAT1_start_sector = p_fs->PBR_sector + GET16(p_bpb->num_reserved);
    if (p_bpb->num_fats == 1) p_fs->FAT2_start_sector = p_fs->FAT1_start_sector;
    else p_fs->FAT2_start_sector = p_fs->FAT1_start_sector + p_fs->num_FAT_sectors;

    p_fs->root_start_sector = p_fs->FAT2_start_sector + p_fs->num_FAT_sectors;
    p_fs->data_start_sector = p_fs->root_start_sector;

    p_fs->num_sectors = GET32(p_bpb->num_huge_sectors);
    num_reserved = p_fs->data_start_sector - p_fs->PBR_sector;

    p_fs->num_clusters = ((p_fs->num_sectors-num_reserved) >> p_fs->sectors_per_clu_bits) + 2; 
    /* because the cluster index starts with 2 */

    p_fs->vol_type = FAT32;
    p_fs->vol_id = GET32(p_bpb->vol_serial);
    
    p_fs->root_dir = GET32(p_bpb->root_cluster);
    p_fs->dentries_in_root = 0;
    p_fs->dentries_per_clu = 1 << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);

    if (!is_FAT_range_OK(sb, FAT_read(sb, p_fs->root_dir), 1)) return(FFS_FORMATERR);
        
    p_fs->vol_flag = VOL_CLEAN;
    p_fs->clu_srch_ptr = 2;
    p_fs->used_clusters = (UINT32) ~0;

    p_fs->alloc_cluster = fat_alloc_cluster;
    p_fs->free_cluster = fat_free_cluster;
    p_fs->count_used_clusters = fat_count_used_clusters;
    
    p_fs->init_dir_entry = fat_init_dir_entry;
    p_fs->init_ext_entry = fat_init_ext_entry;
    p_fs->find_dir_entry = fat_find_dir_entry;
    p_fs->delete_dir_entry = fat_delete_dir_entry;
    p_fs->get_uni_name_from_ext_entry = fat_get_uni_name_from_ext_entry;
    p_fs->count_ext_entries = fat_count_ext_entries;
    p_fs->calc_num_entries = fat_calc_num_entries;
        
    p_fs->get_entry_type = fat_get_entry_type;
    p_fs->set_entry_type = fat_set_entry_type;
    p_fs->get_entry_attr = fat_get_entry_attr;
    p_fs->set_entry_attr = fat_set_entry_attr;
    p_fs->get_entry_flag = fat_get_entry_flag;
    p_fs->set_entry_flag = fat_set_entry_flag;
    p_fs->get_entry_clu0 = fat_get_entry_clu0;
    p_fs->set_entry_clu0 = fat_set_entry_clu0;
    p_fs->get_entry_size = fat_get_entry_size;
    p_fs->set_entry_size = fat_set_entry_size;
    p_fs->get_entry_time = fat_get_entry_time;
    p_fs->set_entry_time = fat_set_entry_time;
        
    return(FFS_SUCCESS);
} /* end of fat32_mount */

INT32 exfat_mount(struct super_block *sb, PBR_SECTOR_T *p_pbr)
{
    BPBEX_T *p_bpb = (BPBEX_T *) p_pbr->bpb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (p_bpb->num_fats == 0) return(FFS_FORMATERR);

    p_fs->sectors_per_clu = 1 << p_bpb->sectors_per_clu_bits;
    p_fs->sectors_per_clu_bits = p_bpb->sectors_per_clu_bits;
    p_fs->cluster_size_bits = p_fs->sectors_per_clu_bits + p_bd->sector_size_bits;
    p_fs->cluster_size = 1 << p_fs->cluster_size_bits;

    p_fs->num_FAT_sectors = GET32(p_bpb->fat_length);
    
    p_fs->FAT1_start_sector = p_fs->PBR_sector + GET32(p_bpb->fat_offset);
    if (p_bpb->num_fats == 1) p_fs->FAT2_start_sector = p_fs->FAT1_start_sector;
    else p_fs->FAT2_start_sector = p_fs->FAT1_start_sector + p_fs->num_FAT_sectors;

    p_fs->root_start_sector = p_fs->PBR_sector + GET32(p_bpb->clu_offset);
    p_fs->data_start_sector = p_fs->root_start_sector;

    p_fs->num_sectors = GET64(p_bpb->vol_length);
    p_fs->num_clusters = GET32(p_bpb->clu_count) + 2; 
    /* because the cluster index starts with 2 */

    p_fs->vol_type = EXFAT;
    p_fs->vol_id = GET32(p_bpb->vol_serial);
        
    p_fs->root_dir = GET32(p_bpb->root_cluster);
    p_fs->dentries_in_root = 0;
    p_fs->dentries_per_clu = 1 << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);

    if (!is_FAT_range_OK(sb, FAT_read(sb, p_fs->root_dir), 1)) return(FFS_FORMATERR);

    p_fs->vol_flag = (UINT32) GET16(p_bpb->vol_flags);
    p_fs->clu_srch_ptr = 2;
    p_fs->used_clusters = (UINT32) ~0;

    p_fs->alloc_cluster = exfat_alloc_cluster;
    p_fs->free_cluster = exfat_free_cluster;
    p_fs->count_used_clusters = exfat_count_used_clusters;
    
    p_fs->init_dir_entry = exfat_init_dir_entry;
    p_fs->init_ext_entry = exfat_init_ext_entry;
    p_fs->find_dir_entry = exfat_find_dir_entry;
    p_fs->delete_dir_entry = exfat_delete_dir_entry;
    p_fs->get_uni_name_from_ext_entry = exfat_get_uni_name_from_ext_entry;
    p_fs->count_ext_entries = exfat_count_ext_entries;
    p_fs->calc_num_entries = exfat_calc_num_entries;
        
    p_fs->get_entry_type = exfat_get_entry_type;
    p_fs->set_entry_type = exfat_set_entry_type;
    p_fs->get_entry_attr = exfat_get_entry_attr;
    p_fs->set_entry_attr = exfat_set_entry_attr;
    p_fs->get_entry_flag = exfat_get_entry_flag;
    p_fs->set_entry_flag = exfat_set_entry_flag;
    p_fs->get_entry_clu0 = exfat_get_entry_clu0;
    p_fs->set_entry_clu0 = exfat_set_entry_clu0;
    p_fs->get_entry_size = exfat_get_entry_size;
    p_fs->set_entry_size = exfat_set_entry_size;
    p_fs->get_entry_time = exfat_get_entry_time;
    p_fs->set_entry_time = exfat_set_entry_time;

    return(FFS_SUCCESS);
} /* end of exfat_mount */

INT32 create_dir(struct inode *dir_inode, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, FILE_ID_T *fid)
{
    INT32 ret, dentry, num_entries;
    UINT8 flags;
    UINT64 size;
    CHAIN_T clu;
    DOS_NAME_T dos_name, dot_name;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    ret = get_num_entries_and_dos_name(sb, p_dir, p_uniname, &num_entries, &dos_name);
    if (ret) return(ret);

    /* find_empty_entry must be called before alloc_cluster */
    dentry = find_empty_entry(dir_inode, p_dir, num_entries);
    if (dentry < 0) return(FFS_FULL);

    clu.dir = CLUSTER_32(~0);
    clu.size = 0;
    clu.flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
    
    /* (1) allocate a cluster */
    ret = p_fs->alloc_cluster(sb, 1, &clu);
    if (ret < 1) return(FFS_FULL);

    clear_cluster(sb, clu.dir);
    
    if (p_fs->vol_type == EXFAT) {
        size = p_fs->cluster_size;
        flags = 0x03;
    }
    else {
        size = 0;
        flags = 0x01;
        
        /* initialize the . and .. entry
           Information for . points to itself
           Information for .. points to parent dir */

        dot_name.name_case = 0x0;
        MEMCPY(dot_name.name, DOS_CUR_DIR_NAME, DOS_NAME_LENGTH);

        p_fs->init_dir_entry(sb, &clu, 0, TYPE_DIR, clu.dir, 0x01, 0);
        p_fs->init_ext_entry(sb, &clu, 0, 1, NULL, &dot_name);

        MEMCPY(dot_name.name, DOS_PAR_DIR_NAME, DOS_NAME_LENGTH);

        if (p_dir->dir == p_fs->root_dir) 
            p_fs->init_dir_entry(sb, &clu, 1, TYPE_DIR, CLUSTER_32(0), 0x01, 0);
        else
            p_fs->init_dir_entry(sb, &clu, 1, TYPE_DIR, p_dir->dir, 0x01, 0);

        p_fs->init_ext_entry(sb, &clu, 1, 1, NULL, &dot_name);
    }

    /* (2) update the directory entry */
    /* make sub-dir entry in parent directory */
    p_fs->init_dir_entry(sb, p_dir, dentry, TYPE_DIR, clu.dir, flags, size);
    p_fs->init_ext_entry(sb, p_dir, dentry, num_entries, p_uniname, &dos_name);

    fid->dir.dir = p_dir->dir;
    fid->dir.size = p_dir->size;
    fid->dir.flags = p_dir->flags;
    fid->entry = dentry;
        
    fid->attr = ATTR_SUBDIR;
    fid->flags = flags;
    fid->size = size;
    fid->start_clu = clu.dir;

    fid->type = TYPE_DIR;
    fid->rwoffset = 0;
    fid->hint_last_off = -1;
    fid->cur_lookup_tbl_size = 1;
    fid->clu_lookup_tbl[0] = fid->start_clu;

    return(FFS_SUCCESS);
} /* end of create_dir */

INT32 create_file(struct inode *dir_inode, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT8 mode, FILE_ID_T *fid)
{
    INT32 ret, dentry, num_entries;
    DOS_NAME_T dos_name;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    
    ret = get_num_entries_and_dos_name(sb, p_dir, p_uniname, &num_entries, &dos_name);
    if (ret) return(ret);

    /* find_empty_entry must be called before alloc_cluster() */
    dentry = find_empty_entry(dir_inode, p_dir, num_entries);
    if (dentry < 0) return(FFS_FULL);
    
    /* (1) update the directory entry */
    /* fill the dos name directory entry information of the created file.
       the first cluster is not determined yet. (0) */   
    p_fs->init_dir_entry(sb, p_dir, dentry, TYPE_FILE | mode, CLUSTER_32(0), 0x01, 0);
    p_fs->init_ext_entry(sb, p_dir, dentry, num_entries, p_uniname, &dos_name);

    fid->dir.dir = p_dir->dir;
    fid->dir.size = p_dir->size;
    fid->dir.flags = p_dir->flags;
    fid->entry = dentry;
    
    fid->attr = ATTR_ARCHIVE | mode;
    fid->start_clu = CLUSTER_32(~0);
    fid->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
    fid->size = 0;

    fid->type= TYPE_FILE;
    fid->rwoffset = 0;
    fid->hint_last_off = -1;
    fid->cur_lookup_tbl_size = 0;
    
    return(FFS_SUCCESS);
} /* end of create_file */

void remove_file(struct inode *dir_inode, CHAIN_T *p_dir, INT32 entry)
{
    INT32 num_entries;
    BUFID_T sector;
    DENTRY_T *ep;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    ep = get_entry_in_dir(sb, p_dir, entry, &sector);

    num_entries = 1 + p_fs->count_ext_entries(sb, p_dir, entry, ep);
    buf_unlock(sb, sector);

    /* (1) update the directory entry */
    p_fs->delete_dir_entry(sb, p_dir, entry, 0, num_entries);
} /* end of remove_file */

INT32 rename_file(struct inode *dir_inode, CHAIN_T *p_dir, INT32 oldentry, UNI_NAME_T *p_uniname, FILE_ID_T *fid)
{
    INT32 ret, newentry = -1, num_old_entries, num_new_entries;
    BUFID_T sector_old, sector_new;
    DOS_NAME_T dos_name;
    DENTRY_T *epold, *epnew;
    struct super_block *sb = dir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    epold = get_entry_in_dir(sb, p_dir, oldentry, &sector_old);

    num_old_entries = 1 + p_fs->count_ext_entries(sb, p_dir, oldentry, epold);

    ret = get_num_entries_and_dos_name(sb, p_dir, p_uniname, &num_new_entries, &dos_name);
    if (ret) {
        buf_unlock(sb, sector_old);
        return(ret);
    }

    if (num_old_entries < num_new_entries) {
        newentry = find_empty_entry(dir_inode, p_dir, num_new_entries);
        if (newentry < 0) {
            buf_unlock(sb, sector_old);
            return(FFS_FULL);
        }

        epnew = get_entry_in_dir(sb, p_dir, newentry, &sector_new);
        
        MEMCPY((void *) epnew, (void *) epold, DENTRY_SIZE);
        if (p_fs->get_entry_type(epnew) == TYPE_FILE) {
            fid->attr |= ATTR_ARCHIVE;
            p_fs->set_entry_attr(epnew, fid->attr);
        }

        if (p_fs->vol_type == EXFAT) {
            buf_modify(sb, sector_new);
            buf_unlock(sb, sector_old);
            
            epold = get_entry_in_dir(sb, p_dir, oldentry+1, &sector_old);
            epnew = get_entry_in_dir(sb, p_dir, newentry+1, &sector_new);
            MEMCPY((void *) epnew, (void *) epold, DENTRY_SIZE);
        }
        buf_modify(sb, sector_new);
        buf_unlock(sb, sector_old);
        
        p_fs->init_ext_entry(sb, p_dir, newentry, num_new_entries, p_uniname, &dos_name);
        p_fs->delete_dir_entry(sb, p_dir, oldentry, 0, num_old_entries);
        
        fid->entry = newentry;
    }
    else {
        if (p_fs->get_entry_type(epold) == TYPE_FILE) {
            fid->attr |= ATTR_ARCHIVE;
            p_fs->set_entry_attr(epold, fid->attr);
            buf_modify(sb, sector_old);
        }
        else {
            buf_unlock(sb, sector_old);
        }

        p_fs->init_ext_entry(sb, p_dir, oldentry, num_new_entries, p_uniname, &dos_name);
        p_fs->delete_dir_entry(sb, p_dir, oldentry, num_new_entries, num_old_entries);
    }

    return(FFS_SUCCESS);
} /* end of rename_file */

INT32 move_file(struct inode *newdir_inode, CHAIN_T *p_olddir, INT32 oldentry, CHAIN_T *p_newdir, UNI_NAME_T *p_uniname, FILE_ID_T *fid)
{
    INT32 ret, newentry, num_new_entries, num_old_entries;
    BUFID_T sector_mov, sector_new;
    CHAIN_T clu;
    DOS_NAME_T dos_name;
    DENTRY_T *epmov, *epnew;
    struct super_block *sb = newdir_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    epmov = get_entry_in_dir(sb, p_olddir, oldentry, &sector_mov);
    
    /* check if the source and target directory is the same */
    if (p_fs->get_entry_type(epmov) == TYPE_DIR &&
        p_fs->get_entry_clu0(epmov) == p_newdir->dir) {
        buf_unlock(sb, sector_mov);
        return(FFS_INVALIDPATH);
    }

    num_old_entries = 1 + p_fs->count_ext_entries(sb, p_olddir, oldentry, epmov);

    ret = get_num_entries_and_dos_name(sb, p_newdir, p_uniname, &num_new_entries, &dos_name);
    if (ret) {
        buf_unlock(sb, sector_mov);
        return(ret);
    }

    newentry = find_empty_entry(newdir_inode, p_newdir, num_new_entries);
    if (newentry < 0) {
        buf_unlock(sb, sector_mov);
        return(FFS_FULL);
    }

    epnew = get_entry_in_dir(sb, p_newdir, newentry, &sector_new);
    
    MEMCPY((void *) epnew, (void *) epmov, DENTRY_SIZE);
    if (p_fs->get_entry_type(epnew) == TYPE_FILE) {
        fid->attr |= ATTR_ARCHIVE;
        p_fs->set_entry_attr(epnew, fid->attr);
    }

    if (p_fs->vol_type == EXFAT) {
        buf_modify(sb, sector_new);
        buf_unlock(sb, sector_mov);

        epmov = get_entry_in_dir(sb, p_olddir, oldentry+1, &sector_mov);
        epnew = get_entry_in_dir(sb, p_newdir, newentry+1, &sector_new);        
        MEMCPY((void *) epnew, (void *) epmov, DENTRY_SIZE);
    }
    else if (p_fs->get_entry_type(epnew) == TYPE_DIR) {
        /* change ".." pointer to new parent dir */
        clu.dir = p_fs->get_entry_clu0(epnew);
        clu.flags = 0x01;
        buf_modify(sb, sector_new);

        epnew = get_entry_in_dir(sb, &clu, 1, &sector_new);
        
        if (p_newdir->dir == p_fs->root_dir) 
            p_fs->set_entry_clu0(epnew, CLUSTER_32(0));
        else
            p_fs->set_entry_clu0(epnew, p_newdir->dir);
    }
    buf_modify(sb, sector_new);
    buf_unlock(sb, sector_mov);
    
    p_fs->init_ext_entry(sb, p_newdir, newentry, num_new_entries, p_uniname, &dos_name);
    p_fs->delete_dir_entry(sb, p_olddir, oldentry, 0, num_old_entries);

    fid->dir.dir = p_newdir->dir;
    fid->dir.size = p_newdir->size;
    fid->dir.flags = p_newdir->flags;
    
    fid->entry = newentry;

    return(FFS_SUCCESS);
} /* end of move_file */

INT32 attach_file(struct inode *inode, CHAIN_T *p_tardir, INT32 tarentry, CHAIN_T *p_olddir, INT32 oldentry, FILE_ID_T *oldfid)
{
    INT32 num_clusters;
    UINT32 last_clu;
    BUFID_T sector;
    CHAIN_T tar_clu;
    TIMESTAMP_T tm;
    DENTRY_T *eptar, *epold;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);

    if (oldfid->size > 0) {
        if (fid->size > 0) {
            tar_clu.dir = fid->start_clu; 
            tar_clu.size = (INT32)((fid->size-1) >> p_fs->cluster_size_bits) + 1;
            tar_clu.flags = fid->flags;
            
            last_clu = find_last_cluster(sb, &tar_clu);

            /* (1) append to the end of the target file's FAT chain */
            if ((fid->flags != oldfid->flags) || ((last_clu+1) != oldfid->start_clu)) {
                if (oldfid->flags == 0x03) {
                    num_clusters = (INT32)((oldfid->size-1) >> p_fs->cluster_size_bits) + 1;
                    exfat_chain_cont_cluster(sb, oldfid->start_clu, num_clusters);
                }
                if (fid->flags == 0x03) {
                    exfat_chain_cont_cluster(sb, tar_clu.dir, tar_clu.size);
                    fid->flags = 0x01;
                }
            }
            if (fid->flags == 0x01) FAT_write(sb, last_clu, oldfid->start_clu);

            fid->size = oldfid->size + (tar_clu.size << p_fs->cluster_size_bits);
        }
        else {
            fid->start_clu = oldfid->start_clu;
            fid->flags = oldfid->flags;
            fid->size = oldfid->size;
            
            fid->cur_lookup_tbl_size = 1;
            fid->clu_lookup_tbl[0] = fid->start_clu;
        }
        
        /* (2) update the existing file's directory entry */
        if (p_fs->vol_type == EXFAT)
            epold = get_entry_in_dir(sb, p_olddir, oldentry+1, &sector);
        else
            epold = get_entry_in_dir(sb, p_olddir, oldentry, &sector);

        p_fs->set_entry_clu0(epold, CLUSTER_32(0));
        p_fs->set_entry_flag(epold, 0x01);
        p_fs->set_entry_size(epold, 0);

        buf_modify(sb, sector);

        if (p_fs->vol_type == EXFAT) 
            update_dir_checksum(sb, p_olddir, oldentry);

        oldfid->start_clu = CLUSTER_32(~0);
        oldfid->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
        oldfid->size = 0;

        /* hint information */
        oldfid->rwoffset = 0;
        oldfid->hint_last_off = -1;
        oldfid->cur_lookup_tbl_size = 0;

        /* (3) update the target file's directory entry */
        eptar = get_entry_in_dir(sb, p_tardir, tarentry, &sector);

        fid->attr |= ATTR_ARCHIVE;
        p_fs->set_entry_attr(eptar, fid->attr);
        p_fs->set_entry_time(eptar, tm_current(&tm), TM_MODIFY);

        if (p_fs->vol_type == EXFAT) {
            buf_modify(sb, sector);
            eptar = get_entry_in_dir(sb, p_tardir, tarentry+1, &sector);
        }

        p_fs->set_entry_clu0(eptar, fid->start_clu);
        p_fs->set_entry_flag(eptar, fid->flags);
        p_fs->set_entry_size(eptar, fid->size);

        buf_modify(sb, sector);

        if (p_fs->vol_type == EXFAT) 
            update_dir_checksum(sb, p_tardir, tarentry);
    }

    return(FFS_SUCCESS);
} /* end of attach_file */

INT32 detach_file(struct inode *new_inode, CHAIN_T *p_tardir, INT32 tarentry, CHAIN_T *p_newdir, INT32 newentry, FILE_ID_T *fid, UINT64 offset)
{
    INT32 off, num_clusters;
    UINT32 last_clu, next_clu;
    BUFID_T sector;
    TIMESTAMP_T tm;
    DENTRY_T *eptar, *epnew;
    struct super_block *sb = new_inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *newfid = &(EXFAT_I(new_inode)->fid);

    if (fid->size > offset) {
        if (offset == 0) {
            /* new file */
            newfid->start_clu = fid->start_clu; 
            newfid->flags = fid->flags;
            newfid->size = fid->size;
            
            newfid->cur_lookup_tbl_size = 1;
            newfid->clu_lookup_tbl[0] = newfid->start_clu;

            /* target file: truncated to a zero-sized file */
            eptar = get_entry_in_dir(sb, p_tardir, tarentry, &sector);
            
            fid->attr |= ATTR_ARCHIVE;
            p_fs->set_entry_attr(eptar, fid->attr);
            p_fs->set_entry_time(eptar, tm_current(&tm), TM_MODIFY);

            if (p_fs->vol_type == EXFAT) {
                buf_modify(sb, sector);
                eptar = get_entry_in_dir(sb, p_tardir, tarentry+1, &sector);
            }

            p_fs->set_entry_clu0(eptar, CLUSTER_32(0));
            p_fs->set_entry_flag(eptar, 0x01);
            p_fs->set_entry_size(eptar, 0);
            
            buf_modify(sb, sector);

            if (p_fs->vol_type == EXFAT) 
                update_dir_checksum(sb, p_tardir, tarentry);
            
            fid->start_clu = CLUSTER_32(~0);
            fid->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
            fid->size = 0;

            /* hint information */
            fid->rwoffset = 0;
            fid->hint_last_off = -1;
            fid->cur_lookup_tbl_size = 0;
        }
        else {
            /* new file */
            num_clusters = (INT32)((offset-1) >> p_fs->cluster_size_bits) + 1;

            if (fid->flags == 0x03) {
                last_clu = fid->start_clu + num_clusters - 1;
                if (num_clusters == (((fid->size-1) >> p_fs->cluster_size_bits) + 1))
                    /* offset is located in the last cluster */
                    next_clu = CLUSTER_32(~0);
                else 
                    next_clu = last_clu + 1;
            }
            else {
                last_clu = fid->start_clu;
                while ((--num_clusters) > 0) {
                    last_clu = FAT_read(sb, last_clu);
                }
                next_clu = FAT_read(sb, last_clu);
            }

            if ((off = (INT32)(offset & (p_fs->cluster_size - 1))) == 0) {
                /* no new cluster pre-allocated */
                newfid->start_clu = next_clu;
                newfid->flags = fid->flags;
                newfid->size = fid->size - offset;
            }
            else {
                /* a new cluster pre-allocated */
                newfid->size = fid->size - offset + off;
            }
            newfid->cur_lookup_tbl_size = 1;
            newfid->clu_lookup_tbl[0] = newfid->start_clu;

            /* (1) update the target file's directory entry */
            eptar = get_entry_in_dir(sb, p_tardir, tarentry, &sector);
            
            fid->attr |= ATTR_ARCHIVE;
            p_fs->set_entry_attr(eptar, fid->attr);
            p_fs->set_entry_time(eptar, tm_current(&tm), TM_MODIFY);
            
            if (p_fs->vol_type == EXFAT) {
                buf_modify(sb, sector);
                eptar = get_entry_in_dir(sb, p_tardir, tarentry+1, &sector);
            }

            p_fs->set_entry_size(eptar, offset);
            
            buf_modify(sb, sector);

            if (p_fs->vol_type == EXFAT) 
                update_dir_checksum(sb, p_tardir, tarentry);        

            fid->size = offset;

            /* hint information */
            if (fid->rwoffset > fid->size) {
                fid->rwoffset = fid->size;
            }
            fid->hint_last_off = -1;
            fid->cur_lookup_tbl_size = 1;

            /* (2) cut off the target file's FAT chain */
            if (fid->flags == 0x01) FAT_write(sb, last_clu, CLUSTER_32(~0));

            if (off > 0) {
                /* (3) append to the new clu */
                if (next_clu != CLUSTER_32(~0)) { 
                    if ((newfid->flags != fid->flags) || ((newfid->start_clu+1) != next_clu)) {
                        if (newfid->flags == 0x03) {
                            exfat_chain_cont_cluster(sb, newfid->start_clu, 1);
                            newfid->flags = 0x01;
                        }
                        if (fid->flags == 0x03) {
                            num_clusters = (INT32)((newfid->size-1) >> p_fs->cluster_size_bits) + 1;
                            exfat_chain_cont_cluster(sb, next_clu, num_clusters-1);
                        }
                    }
                    if (newfid->flags == 0x01) FAT_write(sb, newfid->start_clu, next_clu);
                }
            }
        }

        /* (4) update the new file's directory entry */
        epnew = get_entry_in_dir(sb, p_newdir, newentry, &sector);
        
        newfid->attr |= ATTR_ARCHIVE;
        p_fs->set_entry_attr(epnew, newfid->attr);
        p_fs->set_entry_time(epnew, tm_current(&tm), TM_MODIFY);
        
        if (p_fs->vol_type == EXFAT) {
            buf_modify(sb, sector);
            epnew = get_entry_in_dir(sb, p_newdir, newentry+1, &sector);
        }
    
        p_fs->set_entry_clu0(epnew, newfid->start_clu);
        p_fs->set_entry_flag(epnew, newfid->flags);
        p_fs->set_entry_size(epnew, newfid->size);
        
        buf_modify(sb, sector);
    
        if (p_fs->vol_type == EXFAT) 
            update_dir_checksum(sb, p_newdir, newentry);
    }    
    
    return(FFS_SUCCESS);
} /* end of detach_file */

INT32 insert_chain(struct inode *inode, CHAIN_T *p_dir, INT32 dentry, UINT32 clu_off, UINT32 clu_cnt)
{
    INT32 i, num_clusters;
    UINT32 last_clu, last_new_clu, next_clu;
    BUFID_T sector;
    CHAIN_T clu, new_clu;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);

    if (fid->size > 0) {
        num_clusters = (INT32)((fid->size-1) >> p_fs->cluster_size_bits) + 1;

        if (clu_off == 0) {
            /* prepend */
            last_clu = CLUSTER_32(~0);
            next_clu = fid->start_clu;
        }
        else if (clu_off >= num_clusters) {
            /* append */
            clu.dir = fid->start_clu;
            clu.size = num_clusters;
            clu.flags = fid->flags;
            
            last_clu = find_last_cluster(sb, &clu);
            next_clu = CLUSTER_32(~0);
        }
        else {
            /* insert */
            if (fid->flags == 0x03) {
                last_clu = fid->start_clu + clu_off - 1;
                next_clu = last_clu + 1;
            }
            else {
                last_clu = fid->start_clu;
                for (i = 1; i < clu_off; i++) {
                    last_clu = FAT_read(sb, last_clu);
                }
                next_clu = FAT_read(sb, last_clu);
            }
        }
    }
    else {
        /* first write */
        num_clusters = 0;
        last_clu = CLUSTER_32(~0);
        next_clu = CLUSTER_32(~0);
    }

    /* (1) allocate a chain of new clusters */
    new_clu.dir = (last_clu == CLUSTER_32(~0))? CLUSTER_32(~0): last_clu+1;
    new_clu.size = 0;
    new_clu.flags = fid->flags;
    
    clu_cnt = p_fs->alloc_cluster(sb, clu_cnt, &new_clu);
    if (clu_cnt < 1) return(0);

    last_new_clu = find_last_cluster(sb, &new_clu);

    /* (2) insert in the existing FAT chain */
    if (fid->size > 0) {
        if (clu_off == 0) {
            /* prepend */
            fid->start_clu = new_clu.dir;
            
            if ((new_clu.flags != fid->flags) || ((last_new_clu+1) != next_clu)) {
                if (new_clu.flags == 0x03) {
                    exfat_chain_cont_cluster(sb, new_clu.dir, new_clu.size);
                }
                if (fid->flags == 0x03) {
                    exfat_chain_cont_cluster(sb, next_clu, num_clusters);
                    fid->flags = 0x01;
                }
            }
            if (fid->flags == 0x01) FAT_write(sb, last_new_clu, next_clu);
        }
        else if (clu_off >= num_clusters) {
            /* append */
            if (new_clu.flags != fid->flags) {
                exfat_chain_cont_cluster(sb, fid->start_clu, num_clusters);
                fid->flags = 0x01;
            }
            if (fid->flags == 0x01) FAT_write(sb, last_clu, new_clu.dir);
            
            fid->size = num_clusters << p_fs->cluster_size_bits;
        }
        else {
            /* insert */
            if (fid->flags == 0x03) {
                exfat_chain_cont_cluster(sb, fid->start_clu, num_clusters);
                fid->flags = 0x01;
            }
            FAT_write(sb, last_new_clu, next_clu);
            FAT_write(sb, last_clu, new_clu.dir);
        }
        
        fid->size += clu_cnt << p_fs->cluster_size_bits;
        
        /* hint information */
        fid->hint_last_off = -1;
        fid->cur_lookup_tbl_size = 1;
        fid->clu_lookup_tbl[0] = fid->start_clu;
    }
    else {
        /* first write */
        fid->start_clu = new_clu.dir;
        fid->flags = new_clu.flags;
        fid->size = clu_cnt << p_fs->cluster_size_bits;
        
        fid->cur_lookup_tbl_size = 1;
        fid->clu_lookup_tbl[0] = fid->start_clu;
    }

    /* (3) update the directory entry */
    ep = get_entry_in_dir(sb, p_dir, dentry, &sector);
    
    fid->attr |= ATTR_ARCHIVE;
    p_fs->set_entry_attr(ep, fid->attr);
    p_fs->set_entry_time(ep, tm_current(&tm), TM_MODIFY);

    if (p_fs->vol_type == EXFAT) {
        buf_modify(sb, sector);
        ep = get_entry_in_dir(sb, p_dir, dentry+1, &sector);
    }

    p_fs->set_entry_clu0(ep, fid->start_clu);
    p_fs->set_entry_flag(ep, fid->flags);
    p_fs->set_entry_size(ep, fid->size);
    
    buf_modify(sb, sector);

    if (p_fs->vol_type == EXFAT) 
        update_dir_checksum(sb, p_dir, dentry);
    
    return(clu_cnt);
} /* end of insert_chain */

INT32 delete_chain(struct inode *inode, CHAIN_T *p_dir, INT32 dentry, UINT32 clu_off, UINT32 clu_cnt)
{
    INT32 i, num_clusters;
    UINT32 last_clu, next_clu;
    BUFID_T sector;
    CHAIN_T clu_to_free;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    struct super_block *sb = inode->i_sb;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    FILE_ID_T *fid = &(EXFAT_I(inode)->fid);

    if (fid->size == 0) return(0);
    
    num_clusters = (INT32)((fid->size-1) >> p_fs->cluster_size_bits) + 1;
    
    if ((clu_off >= num_clusters)) return(0);

    if (clu_cnt > (num_clusters - clu_off))
        clu_cnt = num_clusters - clu_off;

    if (clu_off == 0) {
        /* clu_to_free */
        clu_to_free.dir = fid->start_clu;
        clu_to_free.size = clu_cnt;
        clu_to_free.flags = fid->flags;
        
        /* target file */
        if (clu_cnt == num_clusters) {
            /* truncated to a zero-sized file */
            ep = get_entry_in_dir(sb, p_dir, dentry, &sector);
            
            fid->attr |= ATTR_ARCHIVE;
            p_fs->set_entry_attr(ep, fid->attr);
            p_fs->set_entry_time(ep, tm_current(&tm), TM_MODIFY);

            if (p_fs->vol_type == EXFAT) {
                buf_modify(sb, sector);
                ep = get_entry_in_dir(sb, p_dir, dentry+1, &sector);
            }

            p_fs->set_entry_clu0(ep, CLUSTER_32(0));
            p_fs->set_entry_flag(ep, 0x01);
            p_fs->set_entry_size(ep, 0);
            
            buf_modify(sb, sector);

            if (p_fs->vol_type == EXFAT) 
                update_dir_checksum(sb, p_dir, dentry);
            
            fid->start_clu = CLUSTER_32(~0);
            fid->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
            fid->size = 0;

            /* hint information */
            fid->rwoffset = 0;
            fid->hint_last_off = -1;
            fid->cur_lookup_tbl_size = 0;
        }
        else {
            if (fid->flags == 0x03) {
                fid->start_clu += clu_cnt;
            }
            else {
                for (i = 0; i < clu_cnt; i++) {
                    fid->start_clu = FAT_read(sb, fid->start_clu);
                }
            }
            fid->size -= clu_cnt << p_fs->cluster_size_bits;

            /* (1) update the directory entry */
            ep = get_entry_in_dir(sb, p_dir, dentry, &sector);
            
            fid->attr |= ATTR_ARCHIVE;
            p_fs->set_entry_attr(ep, fid->attr);
            p_fs->set_entry_time(ep, tm_current(&tm), TM_MODIFY);
            
            if (p_fs->vol_type == EXFAT) {
                buf_modify(sb, sector);
                ep = get_entry_in_dir(sb, p_dir, dentry+1, &sector);
            }

            p_fs->set_entry_clu0(ep, fid->start_clu);
            p_fs->set_entry_size(ep, fid->size);
            
            buf_modify(sb, sector);

            if (p_fs->vol_type == EXFAT) 
                update_dir_checksum(sb, p_dir, dentry);        

            /* hint information */
            if (fid->rwoffset > fid->size) {
                fid->rwoffset = fid->size;
            }
            fid->hint_last_off = -1;
            fid->cur_lookup_tbl_size = 1;
            fid->clu_lookup_tbl[0] = fid->start_clu;
        }
    }
    else {
        /* clu_to_free */
        if (fid->flags == 0x03) {
            last_clu = fid->start_clu + clu_off - 1;
            clu_to_free.dir = last_clu + 1;
        }
        else {
            last_clu = fid->start_clu;
            for (i = 1; i < clu_off; i++) {
                last_clu = FAT_read(sb, last_clu);
            }
            clu_to_free.dir = FAT_read(sb, last_clu);
        }
        clu_to_free.size = clu_cnt;
        clu_to_free.flags = fid->flags;

        /* target file */
        if ((clu_off+clu_cnt) == num_clusters) {
            next_clu = CLUSTER_32(~0);
            fid->size = (num_clusters - clu_cnt) << p_fs->cluster_size_bits;
        }
        else {
            if (fid->flags == 0x03) {
                next_clu = clu_to_free.dir + clu_cnt;
                exfat_chain_cont_cluster(sb, fid->start_clu, clu_off);
                exfat_chain_cont_cluster(sb, next_clu, num_clusters-clu_off-clu_cnt);
                fid->flags = 0x01;
            }
            else {
                next_clu = clu_to_free.dir;
                for (i = 0; i < clu_cnt; i++) {
                    next_clu = FAT_read(sb, next_clu);
                }
            }
            fid->size -= clu_cnt << p_fs->cluster_size_bits;
        }
            
        /* (1) update the directory entry */
        ep = get_entry_in_dir(sb, p_dir, dentry, &sector);
        
        fid->attr |= ATTR_ARCHIVE;
        p_fs->set_entry_attr(ep, fid->attr);
        p_fs->set_entry_time(ep, tm_current(&tm), TM_MODIFY);
        
        if (p_fs->vol_type == EXFAT) {
            buf_modify(sb, sector);
            ep = get_entry_in_dir(sb, p_dir, dentry+1, &sector);
        }

        p_fs->set_entry_flag(ep, fid->flags);
        p_fs->set_entry_size(ep, fid->size);
        
        buf_modify(sb, sector);

        if (p_fs->vol_type == EXFAT) 
            update_dir_checksum(sb, p_dir, dentry);        

        /* hint information */
        if (fid->rwoffset > fid->size) {
            fid->rwoffset = fid->size;
        }
        fid->hint_last_off = -1;
        fid->cur_lookup_tbl_size = 1;

        /* (2) cut off the FAT chain */
        if (fid->flags == 0x01) FAT_write(sb, last_clu, next_clu);
    }

    /* (3) free the clusters */
    p_fs->free_cluster(sb, &clu_to_free, 0);
            
    return(clu_cnt);
} /* end of delete_chain */

/*
 *  Sector Read/Write Functions
 */

INT32 sector_read(struct super_block *sb, UINT32 sec, struct buffer_head **bh, INT32 read)
{ 
    INT32 ret = FFS_MEDIAERR;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (!p_fs->dev_ejected) {
#if 1
        if ((sec >= (p_fs->PBR_sector+p_fs->num_sectors)) && (p_fs->num_sectors > 0)) {
            pr_info("sector_read: out of range error! (sec = %d)\n", sec);
            fs_error(sb);
			return ret;
        }
#endif
        ret = bdev_read(sb, sec, bh, read);
        if (ret) p_fs->dev_ejected = TRUE;
    }
    else {
        *bh = &(p_bd->err_bh);
        get_bh(*bh);
    }

	return ret;
} /* end of sector_read */

INT32 sector_write(struct super_block *sb, UINT32 sec, struct buffer_head *bh, INT32 sync)
{
    INT32 ret = FFS_MEDIAERR;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (!p_fs->dev_ejected) {
#if 1
        if (sec >= (p_fs->PBR_sector+p_fs->num_sectors) && (p_fs->num_sectors > 0)) {
            pr_info("sector_write: out of range error! (sec = %d)\n", sec);
            fs_error(sb);
			return ret;
        }
        if (bh == NULL) {
            pr_info("sector_write: bh is NULL!\n");
            fs_error(sb);
			return ret;
        }
		
		if (bh->b_bdev == NULL) {
			pr_info("sector_write: bh->b_bdev is NULL!\n");
			fs_error(sb);
			return ret;
		}
			
#endif
        ret = bdev_write(sb, sec, bh, sync);
        if (ret) p_fs->dev_ejected = TRUE;
    }

	return ret;
} /* end of sector_write */

void sector_sync(struct super_block *sb)
{
    INT32 ret;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (!p_fs->dev_ejected) {
        ret = bdev_sync(sb);
        if (ret) p_fs->dev_ejected = TRUE;
    }
} /* end of multi_sector_sync */

/* end of exfat.c */
