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

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_data.h"
#include "exfat_oal.h"

#include "exfat_blkdev.h"
#include "exfat_cache.h"
#include "exfat_part.h"
#include "exfat_nls.h"
#include "exfat_api.h"
#include "exfat.h"

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

#define THERE_IS_MBR        0   /* if there is no MBR (e.g. memory card),
                                   set this macro to 0 */

/*----------------------------------------------------------------------*/
/*  Global Variable Definitions                                         */
/*----------------------------------------------------------------------*/

extern FS_STRUCT_T      fs_struct[];
extern BDEV_INFO_T      bdev_info[];

extern FILE_HDR_T       file_hdr[];
extern OFILE_T          opn_file[];

extern UINT32           *__tmp_buf;
extern UINT8            *tmp_buf;

extern UINT8            uni_upcase[];

/*----------------------------------------------------------------------*/
/*  Local Variable Definitions                                          */
/*----------------------------------------------------------------------*/

static SINT8 *reserved_names[] = {
    "        ", "AUX     ", "CON     ", "NUL     ", "PRN     ", 
    "COM1    ", "COM2    ", "COM3    ", "COM4    ",
    "COM5    ", "COM6    ", "COM7    ", "COM8    ", "COM9    ",
    "LPT1    ", "LPT2    ", "LPT3    ", "LPT4    ",
    "LPT5    ", "LPT6    ", "LPT7    ", "LPT8    ", "LPT9    ",
    NULL
};

INT32 default_device = 0;


/*======================================================================*/
/*  Global Function Definitions                                         */
/*======================================================================*/

/* ffsInit : roll back to the initial state of the file system */
INT32 ffsInit(VOL_OPTS_T *opts)
{
    INT32 ret;
	
    ret = bdev_init();
    if (ret) return(ret);

    ret = fs_init(opts);
    if (ret) return(ret);
    
    ret = buf_init(opts);
    if (ret) return(ret);

    ret = sem_init();
    if (ret) return(ret);

    init_ofile();

    return(FFS_SUCCESS);
} /* end of ffsInit */

/* ffsShutdown : make free all memory-alloced global buffers */
INT32 ffsShutdown(void)
{
    INT32 ret;
	
    ret = sem_shutdown();
    if (ret) return(ret);
    
    ret = buf_shutdown();
    if (ret) return(ret);
    
    ret = fs_shutdown();
    if (ret) return(ret);

    ret = bdev_shutdown();
    if (ret) return(ret);
        
    return(FFS_SUCCESS);
} /* end of ffsShutdown */

/* ffsFormatVol : format the file system volume */
INT32 ffsFormatVol(INT32 dev, INT32 vol, INT32 fat_type, INT32 clu_size, INT32 num_fats, SINT8 *label)
{
    INT32 i, n, ret, drv = MAX_DRIVE; 
    INT32 dev_opened = FALSE;
    UINT32 num_sectors, num_root_sectors;
    UINT32 s, tmp;
    UINT8 *buf;
#if (THERE_IS_MBR == 1)
    MBR_SECTOR_T *p_mbr;
    PART_ENTRY_T *p_pte;
#endif
    FS_STRUCT_T *p_fs;

    /* check if the volume is already mounted */
    for (i = 0; i < MAX_DRIVE; i++) {
        if (!fs_struct[i].mounted) {
        	if (drv == MAX_DRIVE) drv = i;
        	continue;
        } 
        if (fs_struct[i].dev == dev) {
            if (fs_struct[i].vol == vol)
                return(FFS_MOUNTED);
            else
                dev_opened = TRUE;
        }
    }

    p_fs = &(fs_struct[drv]);
    
    p_fs->dev = dev;
    p_fs->vol = vol;
    p_fs->drv = drv;
    p_fs->dev_ejected = FALSE;
    p_fs->p_dev = &(bdev_info[dev]);

    /* open the block device */
    if (!dev_opened) {
//        if (bdev_open(dev)) return(FFS_MEDIAERR);
    }
        
    /* get a 1-sector temporary buffer */
    buf = tmp_buf;

#if (THERE_IS_MBR == 1)
    /* read MBR */
    sector_read(p_fs, 0, buf);
    p_mbr = (MBR_SECTOR_T *) buf;

    /* check the validity of MBR */
    if (GET16_A(p_mbr->signature) != MBR_SIGNATURE) {
//        if (!dev_opened) bdev_close(dev);
        return(FFS_FORMATERR);
    }

    p_pte = (PART_ENTRY_T *) p_mbr->partition + vol;
    p_fs->PBR_sector = GET32(p_pte->start_sector);
    p_fs->num_sectors = GET32(p_pte->num_sectors);
#else
    p_fs->PBR_sector = 0;
    p_fs->num_sectors = bdev_info[dev].num_sectors;     // this value is retrieved during bdev_open()
#endif

    if (p_fs->num_sectors == 0) {
//        if (!dev_opened) bdev_close(dev);
        return(FFS_TOO_FEW_SEC);
    }

    p_fs->vol_type = fat_type;
    p_fs->sectors_per_clu_bits = my_log2(clu_size);
    p_fs->cluster_size_bits = p_fs->sectors_per_clu_bits + p_fs->p_dev->sector_size_bits;

    p_fs->vol_flag = VOL_DIRTY;
    p_fs->clu_srch_ptr = 2;
    p_fs->used_clusters = (UINT32) ~0;

    switch (fat_type) {
        
    case EXFAT:
        num_root_sectors = 0;

        p_fs->FAT1_start_sector = p_fs->PBR_sector + 24;

        tmp = p_fs->FAT1_start_sector & (p_fs->p_dev->block_size - 1);
        if (tmp > 0) p_fs->FAT1_start_sector += p_fs->p_dev->block_size - tmp;
        
        num_sectors = p_fs->num_sectors - (p_fs->FAT1_start_sector - p_fs->PBR_sector);
        
        tmp = ((1 << (p_fs->sectors_per_clu_bits + 8)) + num_fats) >> 1;
        p_fs->num_FAT_sectors = (num_sectors-1) / tmp + 1;
        
        tmp = p_fs->num_FAT_sectors & (p_fs->p_dev->block_size - 1);
        if (tmp > 0) p_fs->num_FAT_sectors += p_fs->p_dev->block_size - tmp;

        num_sectors -= p_fs->num_FAT_sectors;
        
        p_fs->num_clusters = (num_sectors >> p_fs->sectors_per_clu_bits) + 2;
        /* the cluster index starts with 2 */
        
        if (p_fs->num_clusters >= EXFAT_THRESHOLD) {
//            if (!dev_opened) bdev_close(dev);
            return(FFS_TOO_MANY_CLU);
        }

#if (THERE_IS_MBR == 1)
        p_pte->sys_type = EXFAT;
#endif

        p_fs->root_dir = 4;
        p_fs->dentries_in_root = 0;
        p_fs->dentries_per_clu = 1 << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);
        
        break;
        
    case FAT32:
        num_root_sectors = 0;

        p_fs->FAT1_start_sector = p_fs->PBR_sector + 32;

        tmp = p_fs->FAT1_start_sector & (p_fs->p_dev->block_size - 1);
        if (tmp > 0) p_fs->FAT1_start_sector += p_fs->p_dev->block_size - tmp;
        
        num_sectors = p_fs->num_sectors - (p_fs->FAT1_start_sector - p_fs->PBR_sector);
        
        tmp = ((1 << (p_fs->sectors_per_clu_bits + 8)) + num_fats) >> 1;
        p_fs->num_FAT_sectors = (num_sectors-1) / tmp + 1;
        
        tmp = p_fs->num_FAT_sectors & (p_fs->p_dev->block_size - 1);
        if (tmp > 0) p_fs->num_FAT_sectors += p_fs->p_dev->block_size - tmp;

        num_sectors -= p_fs->num_FAT_sectors << 1;
        p_fs->num_clusters = (num_sectors >> p_fs->sectors_per_clu_bits) + 2;
        /* the cluster index starts with 2 */

        if (p_fs->num_clusters >= FAT32_THRESHOLD) {
//            if (!dev_opened) bdev_close(dev);
            return(FFS_TOO_MANY_CLU);
        }
        else if (p_fs->num_clusters < FAT16_THRESHOLD) {
//            if (!dev_opened) bdev_close(dev);
            return(FFS_TOO_FEW_CLU);
        }

#if (THERE_IS_MBR == 1)
        p_pte->sys_type = FAT32;
#endif

        p_fs->root_dir = 2;
        p_fs->dentries_in_root = 0;
        p_fs->dentries_per_clu = 1 << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);

        break;
        
    default:
        num_root_sectors = MAX_DENTRY << DENTRY_SIZE_BITS;
        num_root_sectors = ((num_root_sectors-1) >> p_fs->p_dev->sector_size_bits) + 1;

        tmp = num_root_sectors & (p_fs->p_dev->block_size - 1);
        if (tmp > 0) num_root_sectors += p_fs->p_dev->block_size - tmp;

        p_fs->FAT1_start_sector = p_fs->PBR_sector + 1;

        tmp = p_fs->FAT1_start_sector & (p_fs->p_dev->block_size - 1);
        if (tmp > 0) p_fs->FAT1_start_sector += p_fs->p_dev->block_size - tmp;

        num_sectors = p_fs->num_sectors - num_root_sectors - (p_fs->FAT1_start_sector - p_fs->PBR_sector);

        tmp = (1 << (p_fs->sectors_per_clu_bits + 8)) + num_fats;
        p_fs->num_FAT_sectors = (num_sectors-1) / tmp + 1;

        tmp = p_fs->num_FAT_sectors & (p_fs->p_dev->block_size - 1);
        if (tmp > 0) p_fs->num_FAT_sectors += p_fs->p_dev->block_size - tmp;
        
        num_sectors -= p_fs->num_FAT_sectors << 1;
        p_fs->num_clusters = (num_sectors >> p_fs->sectors_per_clu_bits) + 2; 
        /* the cluster index starts with 2 */
        
        if (fat_type == FAT16) {
            if (p_fs->num_clusters >= FAT16_THRESHOLD) {
//                if (!dev_opened) bdev_close(dev);
                return(FFS_TOO_MANY_CLU);
            }
            else if (p_fs->num_clusters < FAT12_THRESHOLD) {
//                if (!dev_opened) bdev_close(dev);
                return(FFS_TOO_FEW_CLU);
            }

#if (THERE_IS_MBR == 1)
            p_pte->sys_type = FAT16;
#endif
        }
        else {
            if (p_fs->num_clusters >= FAT12_THRESHOLD) {
//                if (!dev_opened) bdev_close(dev);
                return(FFS_TOO_MANY_CLU);
            }
            if (p_fs->num_clusters < 1) {
//                if (!dev_opened) bdev_close(dev);
                return(FFS_TOO_FEW_CLU);
            }

#if (THERE_IS_MBR == 1)
            p_pte->sys_type = FAT12;
#endif
        }
        
        p_fs->root_dir = 0;
        p_fs->dentries_in_root = num_root_sectors << (p_fs->p_dev->sector_size_bits - DENTRY_SIZE_BITS);
        p_fs->dentries_per_clu = 1 << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);
    }

    if (num_fats == 1) p_fs->FAT2_start_sector = p_fs->FAT1_start_sector;
    else p_fs->FAT2_start_sector = p_fs->FAT1_start_sector + p_fs->num_FAT_sectors;
        
    p_fs->root_start_sector = p_fs->FAT2_start_sector + p_fs->num_FAT_sectors;
    p_fs->data_start_sector = p_fs->root_start_sector + num_root_sectors;

#if 0
PRINT("p_fs->num_sectors = %u\n", p_fs->num_sectors);
PRINT("p_fs->num_clusters = %u\n", p_fs->num_clusters);
PRINT("p_fs->sectors_per_clu_bits = %u\n", p_fs->sectors_per_clu_bits);
PRINT("p_fs->PBR_sector = %u\n", p_fs->PBR_sector);
PRINT("p_fs->FAT1_start_sector = %u\n", p_fs->FAT1_start_sector);
PRINT("p_fs->data_start_sector = %u\n", p_fs->data_start_sector);
PRINT("p_fs->num_FAT_sectors = %u\n", p_fs->num_FAT_sectors);
#endif

#if (THERE_IS_MBR == 1)
    /* write MBR sector to the disk */
    sector_write(p_fs, 0, buf);
#endif

    /* initialize reserved area and FAT area of file system */
    MEMSET(buf, 0x0, p_fs->p_dev->block_size << p_fs->p_dev->sector_size_bits);

    s = p_fs->PBR_sector + 1;
    n = p_fs->root_start_sector - s;
    i = p_fs->p_dev->block_size - (s & (p_fs->p_dev->block_size - 1)); 

    while (i < n) {
        multi_sector_write(p_fs, s, buf, i);
        s += i;
        n -= i;
        i = p_fs->p_dev->block_size;
    }
    multi_sector_write(p_fs, s, buf, n);

    /* write PBR sectors to the disk */
    switch (fat_type) {
    case EXFAT: 
        ret = exfat_format(p_fs, label); 
        break;
    case FAT32: 
        ret = fat32_format(p_fs, label); 
        break;
    default:     
        ret = fat16_format(p_fs, label); 
    }

    if (ret) {
        if (p_fs->vol_type == EXFAT) free_alloc_bitmap(p_fs);
        FAT_release_all(p_fs);
        buf_release_all(p_fs);
//        if (!dev_opened) bdev_close(dev);
        return(ret);
    }
    
    fs_sync(p_fs);
    fs_set_vol_flags(p_fs, VOL_CLEAN);

    if (p_fs->vol_type == EXFAT) free_alloc_bitmap(p_fs);    
        
    FAT_release_all(p_fs);
    buf_release_all(p_fs);

    /* close the block device */
//    if (!dev_opened) bdev_close(dev);

#if 0
    PRINT("PBR=%u, FAT=%u, BMAP=%u, ROOT=%u\n", 
           p_fs->PBR_sector, p_fs->FAT1_start_sector, 
           p_fs->data_start_sector, START_SECTOR(p_fs->root_dir));
#endif

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsFormatVol */

/* ffsMountVol : mount the file system volume */
INT32 ffsMountVol(INT32 dev, INT32 vol, INT32 fsck_mode, INT32 rcvr_mode, INT32 name_case)
{
    INT32 i, ret, drv = MAX_DRIVE;
    INT32 dev_opened = FALSE;
    UINT8 *buf;
    MBR_SECTOR_T *p_mbr;
    PART_ENTRY_T *p_pte;
    PBR_SECTOR_T *p_pbr;
    FS_STRUCT_T *p_fs;

    /* check if the volume is already mounted */
    for (i = 0; i < MAX_DRIVE; i++) {
        if (!fs_struct[i].mounted) {
        	if (drv == MAX_DRIVE) drv = i;
        	continue;
        }                
        if (fs_struct[i].dev == dev) { 
            if (fs_struct[i].vol == vol)
                return(FFS_MOUNTED);
            else
                dev_opened = TRUE;
        }
    }
    
    p_fs = &(fs_struct[drv]);

    p_fs->dev = dev;
    p_fs->vol = vol;
    p_fs->drv = drv;
    p_fs->dev_ejected = FALSE;
    p_fs->p_dev = &(bdev_info[dev]);

    p_fs->forced_check = fsck_mode;
    p_fs->auto_recovery = rcvr_mode;
    p_fs->case_sensitive = name_case;
    p_fs->vol_flag = VOL_CLEAN;

    /* open the block device */
    if (!dev_opened) {
//        if (bdev_open(dev)) return(FFS_MEDIAERR);
    }

    /* get a 1-sector temporary buffer */
    buf = tmp_buf;

    /* read Sector 0 */
    sector_read(p_fs, 0, buf);

    if (buf[0] != 0xEB) { 
        /* MBR is read */
        p_mbr = (MBR_SECTOR_T *) buf;

        /* check the validity of MBR */
        if (GET16_A(p_mbr->signature) != MBR_SIGNATURE) {
//            if (!dev_opened) bdev_close(dev);
            return(FFS_FORMATERR);
        }
 
        p_pte = (PART_ENTRY_T *) p_mbr->partition + vol;
        p_fs->PBR_sector = GET32(p_pte->start_sector);
        p_fs->num_sectors = GET32(p_pte->num_sectors);

        if (p_fs->num_sectors == 0) {
//            if (!dev_opened) bdev_close(dev);
            return(FFS_ERROR);
        }

        /* read PBR */
        sector_read(p_fs, p_fs->PBR_sector, buf);
    }
    else { 
        /* PRB is read */
        p_fs->PBR_sector = 0;
    }

    p_pbr = (PBR_SECTOR_T *) buf;

#if 0
    /* check the validity of PBR */
    if (GET16_A(p_pbr->signature) != PBR_SIGNATURE) {
//        if (!dev_opened) bdev_close(dev);
        return(FFS_FORMATERR);
    }
#endif

    /* fill fs_stuct */
    for (i = 0; i < 53; i++) if (p_pbr->bpb[i]) break;
    
    if (i < 53) {
        if (GET16(p_pbr->bpb+11)) /* num_fat_sectors */
            ret = fat16_mount(p_fs, p_pbr);
        else
            ret = fat32_mount(p_fs, p_pbr);
    }
    else {
        ret = exfat_mount(p_fs, p_pbr);
    }
    
    if (ret) {
//        if (!dev_opened) bdev_close(dev);
        return(ret);
    }

    if (p_fs->vol_type == EXFAT) {
        ret = load_alloc_bitmap(p_fs);
        if (ret) {
//            if (!dev_opened) bdev_close(dev);
            return(ret);
        }
    }

    ret = load_upcase_table(p_fs);
    if (ret) {
        if (p_fs->vol_type == EXFAT) free_alloc_bitmap(p_fs);
//        if (!dev_opened) bdev_close(dev);
        return(ret);
    }        

    if (p_fs->dev_ejected) {
        if (p_fs->vol_type == EXFAT) free_alloc_bitmap(p_fs);
        free_upcase_table(p_fs);
//        if (!dev_opened) bdev_close(dev);
        return(FFS_MEDIAERR);
    }

    /* set mount point string */
    fs_set_drv(drv);

    p_fs->mounted = TRUE;
               
    return(FFS_SUCCESS);
} /* end of ffsMountVol */

/* ffsUmountVol : umount the file system volume */
INT32 ffsUmountVol(INT32 dev, INT32 vol)
{
    INT32 i, drv = MAX_DRIVE;
    INT32 dev_opened = FALSE;
    FS_STRUCT_T *p_fs;

    /* check if the volume is mounted */
    for (i = 0; i < MAX_DRIVE; i++) {
        if (!fs_struct[i].mounted) continue;
        
        if (fs_struct[i].dev == dev) { 
            if (fs_struct[i].vol == vol)
                drv = i;
            else
                dev_opened = TRUE;
        }
    }
    
    if (drv >= MAX_DRIVE) return(FFS_NOTMOUNTED);

    p_fs = &(fs_struct[drv]);

    if (p_fs->vol_flag == VOL_DIRTY) {
        fs_sync(p_fs);
        fs_set_vol_flags(p_fs, VOL_CLEAN);
    }

    free_all_ofile(drv);
    FAT_release_all(p_fs);    
    buf_release_all(p_fs);
    
    if (p_fs->vol_type == EXFAT) free_alloc_bitmap(p_fs);
 
    p_fs->mounted = FALSE;

    /* close the block device */
//    if (!dev_opened) bdev_close(dev);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsUmountVol */

/* ffsCheckVol : check the file system volume */
INT32 ffsCheckVol(INT32 dev, INT32 vol)
{
    INT32 ret = FFS_SUCCESS, drv; 
    FS_STRUCT_T *p_fs;

    /* check if the volume is mounted */
    for (drv = 0; drv < MAX_DRIVE; drv++) {
        if (!fs_struct[drv].mounted) continue;
        
        if ((fs_struct[drv].dev == dev) && 
            (fs_struct[drv].vol == vol)) 
            break;
    }

    if (drv >= MAX_DRIVE) return(FFS_NOTMOUNTED);

    p_fs = &(fs_struct[drv]);

    if ((p_fs->forced_check) || (p_fs->vol_flag == VOL_DIRTY)) {
        ret = fs_check(p_fs);

        if (!ret) {
            fs_sync(p_fs);
            fs_set_vol_flags(p_fs, VOL_CLEAN);
        }
    }

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsCheckVol */

/* ffsGetVolInfo : get the information of a file system volume */
INT32 ffsGetVolInfo(INT32 dev, INT32 vol, VOL_INFO_T *info)
{
    INT32 drv;
    FS_STRUCT_T *p_fs;

    /* check if the volume is mounted */
    for (drv = 0; drv < MAX_DRIVE; drv++) {
        if (!fs_struct[drv].mounted) continue;
        
        if ((fs_struct[drv].dev == dev) && 
            (fs_struct[drv].vol == vol)) 
            break;
    }
    
    if (drv >= MAX_DRIVE) return(FFS_NOTMOUNTED);

    p_fs = &(fs_struct[drv]);

    if (p_fs->used_clusters == (UINT32) ~0) 
        p_fs->used_clusters = p_fs->count_used_clusters(p_fs);

    info->FatType = p_fs->vol_type;
    info->ClusterSize = 1 << p_fs->cluster_size_bits;
    info->NumClusters = p_fs->num_clusters - 2; /* clu 0 & 1 */
    info->UsedClusters = p_fs->used_clusters;
    info->FreeClusters = info->NumClusters - info->UsedClusters;

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsGetVolInfo */

/* ffsCloseAll : close all files and directories open in a file system volume */
INT32 ffsCloseAll(INT32 dev, INT32 vol)
{
    INT32 drv;
    FS_STRUCT_T *p_fs;

    /* check if the volume is mounted */
    for (drv = 0; drv < MAX_DRIVE; drv++) {
        if (!fs_struct[drv].mounted) continue;
        
        if ((fs_struct[drv].dev == dev) && 
            (fs_struct[drv].vol == vol)) 
            break;
    }
    
    if (drv >= MAX_DRIVE) return(FFS_NOTMOUNTED);

    p_fs = &(fs_struct[drv]);

    if (p_fs->vol_flag == VOL_DIRTY) {
        fs_sync(p_fs);
        fs_set_vol_flags(p_fs, VOL_CLEAN);
    }
    
    free_all_ofile(drv);
    
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);    
} /* end of ffsCloseAll */

/* ffsSyncVol : synchronize all file system volumes */
INT32 ffsSyncVol(void)
{
    INT32 drv;
    FS_STRUCT_T *p_fs;

    for (drv = 0; drv < MAX_DRIVE; drv++) {
        if (!fs_struct[drv].mounted) continue;

        p_fs = &(fs_struct[drv]);
        
        /* synchronize the file system */
        if (p_fs->vol_flag == VOL_DIRTY) {
            fs_sync(p_fs);
            fs_set_vol_flags(p_fs, VOL_CLEAN);
        }

        if (p_fs->dev_ejected) return(FFS_MEDIAERR);
    }

    return(FFS_SUCCESS);
} /* end of ffsSyncVol */

/*----------------------------------------------------------------------*/
/*  File Operation Functions                                            */
/*----------------------------------------------------------------------*/

/* ffsCreateFile : create a file */
INT32 ffsCreateFile(UINT32 *fid, SINT8 *path, UINT32 mode)
{
    INT32 drv, ret, dentry;
    CHAIN_T dir;
    UNI_NAME_T uni_name;
    DENTRY_T *ep;    
    FS_STRUCT_T *p_fs;

    ret = fs_get_drv(&path, &drv);
    if (ret) return(ret);
        
    p_fs = &(fs_struct[drv]);
    
    /* check the validity of directory name in the given pathname */
    ret = resolve_path(p_fs, path, &dir, &uni_name);
    if (ret) return(ret);

    /* search the file name for all file types */
    dentry = p_fs->find_dir_entry(p_fs, &dir, &uni_name, TYPE_ALL);
    if (dentry == -1) return(FFS_FILEEXIST);

    if (dentry >= 0) {
        ep = get_entry_in_dir(p_fs, &dir, dentry, NULL);

        /* open an existing file if FM_OVERWRITE mode is used */
        if ((mode & FM_OVERWRITE) && (p_fs->get_entry_type(ep) == TYPE_FILE)) {
            ret = open_file(p_fs, fid, &dir, dentry, mode);
            if (p_fs->dev_ejected) return(FFS_MEDIAERR);
            return(ret);
        }
        else {
            return(FFS_FILEEXIST);
        }
    }

    fs_set_vol_flags(p_fs, VOL_DIRTY);
    
    /* create a new file */
    ret = create_file(p_fs, fid, &dir, &uni_name, mode);
    
    fs_sync(p_fs);
    fs_set_vol_flags(p_fs, VOL_CLEAN);
    
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsCreateFile */

/* ffsOpenFile : open a file */
INT32 ffsOpenFile(UINT32 *fid, SINT8 *path, UINT32 mode)
{
    INT32 drv, ret;
    INT32 dentry;
    CHAIN_T dir;
    UNI_NAME_T uni_name;
    FS_STRUCT_T *p_fs;

    ret = fs_get_drv(&path, &drv);
    if (ret) return(ret);
        
    p_fs = &(fs_struct[drv]);
    
    /* check the validity of directory name in the given pathname */
    ret = resolve_path(p_fs, path, &dir, &uni_name);
    if (ret) return(ret);

    /* search the file name for files */
    dentry = p_fs->find_dir_entry(p_fs, &dir, &uni_name, TYPE_FILE);
    if (dentry < 0) {
        /* create a new file if FM_CREATE mode is used */
        if (mode & FM_CREATE) {
            fs_set_vol_flags(p_fs, VOL_DIRTY);
        	ret = create_file(p_fs, fid, &dir, &uni_name, mode);
        	fs_sync(p_fs);
            fs_set_vol_flags(p_fs, VOL_CLEAN);
        	
        	if (p_fs->dev_ejected) return(FFS_MEDIAERR);
            return(ret);
        }
        else {
            return(FFS_NOTFOUND);
        }
    }

    /* open the file */
    ret = open_file(p_fs, fid, &dir, dentry, mode);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsOpenFile */

/* ffsCloseFile : close a file */
INT32 ffsCloseFile(UINT32 fid)
{
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    of = &(opn_file[fid]);

    /* check if the given file ID is opened */
    if ((!of->used) || (of->type != TYPE_FILE))
        return(FFS_NOTOPENED);

    p_fs = &(fs_struct[of->fp->drv]);

    if (p_fs->vol_flag == VOL_DIRTY) {
        fs_sync(p_fs);
        fs_set_vol_flags(p_fs, VOL_CLEAN);
    }
    
    /* release the ofile structure for the given file id, close it */
    free_ofile(fid);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsCloseFile */

/* ffsReadFile : read data from a opened file */
INT32 ffsReadFile(UINT32 fid, void *buffer, UINT64 count, UINT64 *rcount)
{
    INT32 offset, sec_offset, clu_offset;
    UINT32 clu, next_clu, LogSector, sectors_per_clu, cluster_size_mask;
    UINT32 max_multi_sectors, num_multi_sectors, multi_sectors_in_clu;
    UINT64 oneblkread, read_bytes;
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    of = &(opn_file[fid]);

    /* check if the given file ID is opened */
    if ((!of->used) || (of->type != TYPE_FILE))
        return(FFS_NOTOPENED);

    /* check if the file is opened with FM_READ mode */
    if (!(of->mode & FM_READ))
        return(FFS_PERMISSIONERR);

    if (of->rwoffset > of->fp->size)
        of->rwoffset = of->fp->size;
    
    if (count > (of->fp->size - of->rwoffset))
        count = of->fp->size - of->rwoffset;
    
    if (count == 0) {
        if (rcount != NULL) *rcount = 0;
        return(FFS_EOF);
    }

    p_fs = &(fs_struct[of->fp->drv]);

    sectors_per_clu = 1 << p_fs->sectors_per_clu_bits;
    cluster_size_mask = (1 << p_fs->cluster_size_bits) - 1;
    
    read_bytes = 0;

    while (count > 0) {
        clu_offset = (INT32)(of->rwoffset >> p_fs->cluster_size_bits);
        clu = of->fp->start_clu;

        if (of->fp->flags == 0x03) {
            clu += clu_offset;
        }
        else {
            /* hint information */
            if ((clu_offset > 0) && (of->hint_last_off > 0) &&
                (clu_offset >= of->hint_last_off)) {
                clu_offset -= of->hint_last_off;
                clu = of->hint_last_clu;
            }

            while (clu_offset > 0) {
                clu = FAT_read(p_fs, clu);
                clu_offset--;
            }            
        }

        /* hint information */
        of->hint_last_off = (INT32)(of->rwoffset >> p_fs->cluster_size_bits);
        of->hint_last_clu = clu;

        offset = (INT32)(of->rwoffset & cluster_size_mask);   /* byte offset in cluster   */
        sec_offset = offset >> p_fs->p_dev->sector_size_bits; /* sector offset in cluster */
        offset &= p_fs->p_dev->sector_size_mask;              /* byte offset in sector    */

        LogSector = START_SECTOR(clu) + sec_offset;

        max_multi_sectors = (INT32)(count >> p_fs->p_dev->sector_size_bits);
        if ((offset == 0) && (max_multi_sectors > 1)) {
            /* try to read all the continuous sectors at one time */
            if (of->fp->flags == 0x03) {
                num_multi_sectors = max_multi_sectors;
            }
            else {
                num_multi_sectors = 0;
                multi_sectors_in_clu = sectors_per_clu - sec_offset;
            
                while (1) {
                    if (max_multi_sectors <= multi_sectors_in_clu) {
                        num_multi_sectors += max_multi_sectors;
                        break;
                    }
                    else {
                        num_multi_sectors += multi_sectors_in_clu;
                        max_multi_sectors -= multi_sectors_in_clu;
                
                        /* check if the next cluster is continuous in sector numbers */    
                        next_clu = FAT_read(p_fs, clu);
                        if (next_clu == (clu+1)) {
                            clu = next_clu;
                            multi_sectors_in_clu = sectors_per_clu;
                        
                            of->hint_last_off++;
                            of->hint_last_clu = clu;
                        }
                        else {
                            break;
                        }
                    }
                }
            }
            oneblkread = ((UINT64) num_multi_sectors) << p_fs->p_dev->sector_size_bits;
        }
        else {
            num_multi_sectors = 0;
            oneblkread = (UINT64)(p_fs->p_dev->sector_size - offset);
            if (oneblkread > count) oneblkread = count;
        }

        if (num_multi_sectors > 1) {
            multi_sector_read(p_fs, LogSector, 
                      ((UINT8 *) buffer)+read_bytes, num_multi_sectors);
        }
        else if ((offset == 0) && (oneblkread == p_fs->p_dev->sector_size)) {
            sector_read(p_fs, LogSector, ((UINT8 *) buffer)+read_bytes);
        } 
        else {
            sector_read(p_fs, LogSector, tmp_buf);
            MEMCPY(((SINT8 *) buffer)+read_bytes, tmp_buf+offset, (INT32) oneblkread);
        }

        count -= oneblkread;
        read_bytes += oneblkread;
        of->rwoffset += oneblkread;
    } // while (count > 0)

    /* set the size of read bytes */
    if (rcount != NULL) *rcount = read_bytes;

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsReadFile */

/* ffsWriteFile : write data into a opened file */
INT32 ffsWriteFile(UINT32 fid, void *buffer, UINT64 count, UINT64 *wcount)
{
    INT32 modified = FALSE, offset, sec_offset, clu_offset;
    INT32 num_clusters, num_alloc, num_alloced = (INT32) ~0;
    UINT32 clu, last_clu, next_clu;
    UINT32 LogSector, sector, sectors_per_clu, cluster_size_mask;
    UINT32 max_multi_sectors, num_multi_sectors, multi_sectors_in_clu;
    UINT64 oneblkwrite, write_bytes;
    CHAIN_T new_clu;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    of = &(opn_file[fid]);


    /* check if the given file ID is opened */
    if ((!of->used) || (of->type != TYPE_FILE))
        return(FFS_NOTOPENED);
  
    /* check if the file is opened with FM_WRITE|FM_CREATE|FM_OVERWRITE mode */
    if (!(of->mode & (FM_WRITE | FM_CREATE | FM_OVERWRITE | FM_APPEND)))
        return(FFS_PERMISSIONERR);

    if (of->rwoffset > of->fp->size) 
        of->rwoffset = of->fp->size;

    if (count == 0) {
        if (wcount != NULL) *wcount = 0; 
        return(FFS_SUCCESS);
    }

    p_fs = &(fs_struct[of->fp->drv]);
    
    fs_set_vol_flags(p_fs, VOL_DIRTY);

    if (of->fp->size == 0) num_clusters = 0;
    else num_clusters = (INT32)((of->fp->size-1) >> p_fs->cluster_size_bits) + 1;

    sectors_per_clu = 1 << p_fs->sectors_per_clu_bits;
    cluster_size_mask = (1 << p_fs->cluster_size_bits) - 1;
    
    write_bytes = 0;

    while (count > 0) { 
        clu_offset = (INT32)(of->rwoffset >> p_fs->cluster_size_bits);
        clu = last_clu = of->fp->start_clu;

        if (p_fs->dev_ejected) return(FFS_MEDIAERR);
        if (of->fp->flags == 0x03) {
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
            if ((clu_offset > 0) && (of->hint_last_off > 0) &&
                (clu_offset >= of->hint_last_off)) {
                clu_offset -= of->hint_last_off;
                clu = of->hint_last_clu;
            }

            while ((clu_offset > 0) && (clu != CLUSTER_32(~0))) {
                last_clu = clu;
                clu = FAT_read(p_fs, clu);
                clu_offset--;
            }
        }

        if (clu == CLUSTER_32(~0)) {
            num_alloc = (INT32)((count-1) >> p_fs->cluster_size_bits) + 1;
            new_clu.dir = (last_clu == CLUSTER_32(~0))? CLUSTER_32(~0): last_clu+1;
            new_clu.size = 0;
            new_clu.flags = of->fp->flags;
                
        	/* (1) allocate a chain of clusters */
            num_alloced = p_fs->alloc_cluster(p_fs, num_alloc, &new_clu);
            if (num_alloced == 0) break;
            if (p_fs->dev_ejected) return(FFS_MEDIAERR);

            /* (2) append to the FAT chain */
            if (last_clu == CLUSTER_32(~0)) {
                if (new_clu.flags == 0x01) of->fp->flags = 0x01;
                of->fp->start_clu = new_clu.dir;
                modified = TRUE;
            }
            else {
                if (new_clu.flags != of->fp->flags) {
                    exfat_chain_cont_cluster(p_fs, of->fp->start_clu, num_clusters);
                    of->fp->flags = 0x01;
                    modified = TRUE;
                }
                if (new_clu.flags == 0x01) FAT_write(p_fs, last_clu, new_clu.dir);
            }

            num_clusters += num_alloced;            
            clu = new_clu.dir;
        }

        /* hint information */
        of->hint_last_off = (INT32)(of->rwoffset >> p_fs->cluster_size_bits);
        of->hint_last_clu = clu;

        offset = (INT32)(of->rwoffset & cluster_size_mask);   /* byte offset in cluster   */
        sec_offset = offset >> p_fs->p_dev->sector_size_bits; /* sector offset in cluster */
        offset &= p_fs->p_dev->sector_size_mask;              /* byte offset in sector    */

        LogSector = START_SECTOR(clu) + sec_offset;

        max_multi_sectors = (INT32)(count >> p_fs->p_dev->sector_size_bits);
        if ((offset == 0) && (max_multi_sectors > 1)) {
            /* try to write all the continuous sectors at one time */
            if (of->fp->flags == 0x03) {
                num_multi_sectors 
                        = ((num_clusters-clu_offset) << p_fs->sectors_per_clu_bits) - sec_offset;
                if (num_multi_sectors > max_multi_sectors) num_multi_sectors = max_multi_sectors;
            }
            else {
                num_multi_sectors = 0;
                multi_sectors_in_clu = sectors_per_clu - sec_offset;
            
                while (1) {
                    if (max_multi_sectors <= multi_sectors_in_clu) {
                        num_multi_sectors += max_multi_sectors;
                        break;
                    }
                    else {
                        num_multi_sectors += multi_sectors_in_clu;
                        max_multi_sectors -= multi_sectors_in_clu;
                
                        /* check if the next cluster is continuous in sector numbers */    
                        next_clu = FAT_read(p_fs, clu);
                        if (next_clu == (clu+1)) {
                            clu = next_clu;
                            multi_sectors_in_clu = sectors_per_clu;
                        
                            of->hint_last_off++;
                            of->hint_last_clu = clu;
                        }
                        else {
                            break;
                        }
                    }
                }
            }
            oneblkwrite = ((UINT64) num_multi_sectors) << p_fs->p_dev->sector_size_bits;
        }
        else {
            num_multi_sectors = 0;
            if (p_fs->dev_ejected) return(FFS_MEDIAERR);
            oneblkwrite = (UINT64)(p_fs->p_dev->sector_size - offset);
            if (oneblkwrite > count) oneblkwrite = count;
        }

        if (num_multi_sectors > 1) {
            if (p_fs->dev_ejected) return(FFS_MEDIAERR);
            multi_sector_write(p_fs, LogSector, 
                       ((UINT8 *) buffer)+write_bytes, num_multi_sectors);
        }
        else if ((offset == 0) && (oneblkwrite == p_fs->p_dev->sector_size)) {
            if (p_fs->dev_ejected) return(FFS_MEDIAERR);
            sector_write(p_fs, LogSector, ((UINT8 *) buffer)+write_bytes);
        }
        else {
            if ((offset > 0) || ((of->rwoffset+oneblkwrite) < of->fp->size)) 
                sector_read(p_fs, LogSector, tmp_buf);

            MEMCPY(tmp_buf+offset, ((SINT8 *) buffer)+write_bytes, (INT32) oneblkwrite);
            if (p_fs->dev_ejected) return(FFS_MEDIAERR);
            sector_write(p_fs, LogSector, tmp_buf);
        }

        count -= oneblkwrite;
        write_bytes += oneblkwrite;
        of->rwoffset += oneblkwrite;
        
        of->fp->attr |= ATTR_ARCHIVE;
        
        if (of->fp->size < of->rwoffset) { 
            of->fp->size = of->rwoffset;
            modified = TRUE;
        }
    } // while (count > 0)

    /* (3) update the direcoty entry */
    ep = get_entry_in_dir(p_fs, &(of->fp->dir), of->fp->entry, &sector);

    p_fs->set_entry_time(ep, tm_current(&tm), TM_MODIFY);
    p_fs->set_entry_attr(ep, of->fp->attr);

    buf_modify(p_fs, sector);

    if (modified) {    
        if (p_fs->vol_type == EXFAT)
            ep = get_entry_in_dir(p_fs, &(of->fp->dir), of->fp->entry+1, &sector);

        if (p_fs->get_entry_flag(ep) != of->fp->flags)
            p_fs->set_entry_flag(ep, of->fp->flags);
            
        if (p_fs->get_entry_size(ep) != of->fp->size)
            p_fs->set_entry_size(ep, of->fp->size);

        if (p_fs->get_entry_clu0(ep) != of->fp->start_clu)
            p_fs->set_entry_clu0(ep, of->fp->start_clu);

        buf_modify(p_fs, sector);
    }

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);
    if (p_fs->vol_type == EXFAT) 
        update_dir_checksum(p_fs, &(of->fp->dir), of->fp->entry);

    /* set the size of written bytes */
    if (wcount != NULL) *wcount = write_bytes;

    if (num_alloced == 0) return(FFS_FULL);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsWriteFile */


/* ffsSeekFile : move a file pointer of the opened file */
INT32 ffsSeekFile(UINT32 fid, UINT32 position, INT64 offset, UINT64 *new_pos)
{
    OFILE_T *of;

    of = &(opn_file[fid]);

    /* check if the given file ID is opened */
    if ((!of->used) || (of->type != TYPE_FILE))
        return(FFS_NOTOPENED);

    /* set the new file offset depending on the given parameters
        if the whence is SEEK_END, offset is subtracted from the file size.
        it is different implementation with unix convention */
    if (position == SEEK_SET)
        of->rwoffset = offset;
    else if (position == SEEK_CUR)
        of->rwoffset += offset;
    else if (position == SEEK_END)
        of->rwoffset = of->fp->size - offset;
    else
        return(FFS_ERROR);

    if (of->rwoffset > of->fp->size) of->rwoffset = of->fp->size;
    else if (of->rwoffset < 0) of->rwoffset = 0;
        
    if (new_pos != NULL) *new_pos = of->rwoffset;

    return(FFS_SUCCESS);
} /* end of ffsSeekFile */

/* ffsTruncateFile : resize the file length */
INT32 ffsTruncateFile(UINT32 fid, UINT64 new_size)
{
    INT32 i, num_clusters;
    UINT32 last_clu = CLUSTER_32(0), sector;
    CHAIN_T clu;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    of = &(opn_file[fid]);

    /* check if the given file ID is opened */
    if ((!of->used) || (of->type != TYPE_FILE))
        return(FFS_NOTOPENED);

    /* check if the file is opened with FM_WRITE|FM_CREATE|FM_OVERWRITE mode */
    if (!(of->mode & (FM_WRITE | FM_CREATE | FM_OVERWRITE | FM_APPEND))) 
        return(FFS_PERMISSIONERR);

    if (of->fp->size <= new_size) 
        return(FFS_SUCCESS);

    p_fs = &(fs_struct[of->fp->drv]);

    fs_set_vol_flags(p_fs, VOL_DIRTY);
    
    clu.dir = of->fp->start_clu;
    clu.size = (INT32)((of->fp->size-1) >> p_fs->cluster_size_bits) + 1;
    clu.flags = of->fp->flags;

    if (new_size > 0) {
        num_clusters = (INT32)((new_size-1) >> p_fs->cluster_size_bits) + 1;

        if (clu.flags == 0x03) {
            clu.dir += num_clusters;
        }
        else {
            while (num_clusters > 0) {
                last_clu = clu.dir;
                clu.dir = FAT_read(p_fs, clu.dir);
                num_clusters--;
            }
        }

        clu.size -= num_clusters; 
    }

    of->fp->size = new_size;
    of->fp->attr |= ATTR_ARCHIVE;
    if (new_size == 0) {
        of->fp->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
        of->fp->start_clu = CLUSTER_32(~0);
    }

    /* (1) update the directory entry */
    ep = get_entry_in_dir(p_fs, &(of->fp->dir), of->fp->entry, &sector);

    p_fs->set_entry_time(ep, tm_current(&tm), TM_MODIFY);
    p_fs->set_entry_attr(ep, of->fp->attr);

    buf_modify(p_fs, sector);

    if (p_fs->vol_type == EXFAT)
        ep = get_entry_in_dir(p_fs, &(of->fp->dir), of->fp->entry+1, &sector);

    p_fs->set_entry_size(ep, new_size);
    if (new_size == 0) {
        p_fs->set_entry_flag(ep, 0x01);
        p_fs->set_entry_clu0(ep, CLUSTER_32(0));
    }

    buf_modify(p_fs, sector);
    
    if (p_fs->vol_type == EXFAT) 
        update_dir_checksum(p_fs, &(of->fp->dir), of->fp->entry);

    /* (2) cut off from the FAT chain */
    if (last_clu != CLUSTER_32(0)) {
        if (of->fp->flags == 0x01) FAT_write(p_fs, last_clu, CLUSTER_32(~0));
    }

    /* (3) free the clusters */
    p_fs->free_cluster(p_fs, &clu);

    for (i = 0; i < MAX_OPEN; i++) {
        if ((opn_file[i].used) && (opn_file[i].fp == of->fp)) {
            /* hint information */
            opn_file[i].hint_last_off = -1; 
            if (opn_file[i].rwoffset > of->fp->size)
                opn_file[i].rwoffset = of->fp->size;
        }
    }

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsTruncateFile */

/* ffsGetFileSize : get file size */
INT32 ffsGetFileSize(UINT32 fid, UINT64 *size)
{
    OFILE_T *of;
    
    of = &(opn_file[fid]);

    /* check if the given file ID is opened */
    if ((!of->used) || (of->type != TYPE_FILE))
        return(FFS_NOTOPENED);

    /* get the file size */
    *size = of->fp->size;

    return(FFS_SUCCESS);
} /* end of ffsGetFileSize */

/* ffsMoveFile : move(rename) a old file into a new file */
INT32 ffsMoveFile(SINT8 *old_path, SINT8 *new_path)
{
    INT32 old_drv, new_drv, ret;
    INT32 dentry;
    CHAIN_T olddir, newdir;
    UNI_NAME_T uni_name;
    DENTRY_T *ep;
    FS_STRUCT_T *p_fs;

    ret = fs_get_drv(&old_path, &old_drv);
    if (ret) return(ret);

    ret = fs_get_drv(&new_path, &new_drv);
    if (ret) return(ret);
        
    if (old_drv != new_drv) return(FFS_INVALIDPATH);
        
    p_fs = &(fs_struct[new_drv]);

    /* check the validity of directory name in the given old pathname */
    ret = resolve_path(p_fs, old_path, &olddir, &uni_name); 
    if (ret) return(ret);

    /* search the old file name for all file types */
    dentry = p_fs->find_dir_entry(p_fs, &olddir, &uni_name, TYPE_ALL);
    if (dentry < 0) return(FFS_NOTFOUND);

    /* check if the old file is "." or ".." */
    if (p_fs->vol_type != EXFAT) {
        if ((olddir.dir != p_fs->root_dir) && (dentry < 2)) 
            return(FFS_PERMISSIONERR);
    }
    
    /* New policy for file move :
        File move is not allowed when the file is already opened */
    if (find_hdr(p_fs, olddir.dir, dentry) != NULL) 
        return(FFS_PERMISSIONERR);

    ep = get_entry_in_dir(p_fs, &olddir, dentry, NULL);
    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) 
        return(FFS_PERMISSIONERR);
    
    /* check the validity of directory name in the given new pathname */
    ret = resolve_path(p_fs, new_path, &newdir, &uni_name); 
    if (ret) return(ret);

    /* search the new file name for file */
    if (p_fs->find_dir_entry(p_fs, &newdir, &uni_name, TYPE_ALL) >= 0) 
        return(FFS_FILEEXIST);

    /* check if the source and target directory is the same */
    if ((p_fs->get_entry_type(ep) == TYPE_DIR) && 
        (p_fs->get_entry_clu0(ep) == newdir.dir))
        return(FFS_INVALIDPATH);

    fs_set_vol_flags(p_fs, VOL_DIRTY);
    
    if (olddir.dir == newdir.dir)
        ret = rename_file(p_fs, &olddir, dentry, &uni_name);
    else
        ret = move_file(p_fs, &olddir, dentry, &newdir, &uni_name);
    
    fs_sync(p_fs);
    fs_set_vol_flags(p_fs, VOL_CLEAN);
    
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsMoveFile */

/* ffsRemoveFile : remove a file */
INT32 ffsRemoveFile(SINT8 *path)
{
    INT32 drv, ret;
    INT32 dentry;
    CHAIN_T dir, clu_to_free;
    UNI_NAME_T uni_name;
    DENTRY_T *ep;
    FS_STRUCT_T *p_fs;

    ret = fs_get_drv(&path, &drv);
    if (ret) return(ret);
        
    p_fs = &(fs_struct[drv]);
    
    /* check the validity of directory name in the given pathname */
    ret = resolve_path(p_fs, path, &dir, &uni_name); 
    if (ret) return(ret);

    /* search the file name for files */
    dentry = p_fs->find_dir_entry(p_fs, &dir, &uni_name, TYPE_FILE);
    if (dentry < 0) return(FFS_NOTFOUND);

    /* New policy for file remove :
        File remove is not allowed when the file is already opened */
    if (find_hdr(p_fs, dir.dir, dentry) != NULL) 
        return(FFS_PERMISSIONERR);

    ep = get_entry_in_dir(p_fs, &dir, dentry, NULL);
    if (p_fs->get_entry_attr(ep) & ATTR_READONLY) 
        return(FFS_PERMISSIONERR);
    
    fs_set_vol_flags(p_fs, VOL_DIRTY);
    
    /* (1) update the directory entry */
    remove_file(p_fs, &dir, dentry, &clu_to_free);

    /* (2) free the clusters */
    p_fs->free_cluster(p_fs, &clu_to_free);

    fs_sync(p_fs);
    fs_set_vol_flags(p_fs, VOL_CLEAN);
    
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsRemoveFile */

/* ffsGetAttr : get the attribute of a given file */
INT32 ffsGetAttr(SINT8 *path, UINT32 *attr)
{
    INT32 ret;
    UINT32 fid;
    UINT8 is_dir = FALSE;
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    /* open the file for information */
    ret = ffsOpenFile(&fid, path, FM_READ);
    if (ret) {
        ret = ffsOpenDir(&fid, path);
        if (ret) return(ret);
        is_dir = TRUE;
    } 

    of = &(opn_file[fid]);
    p_fs = &(fs_struct[of->fp->drv]);

    if (is_dir) {
        if ((of->fp->dir.dir == p_fs->root_dir) &&
            (of->fp->entry == -1)) {
            *attr = ATTR_SUBDIR;
            return(ffsCloseDir(fid));
        }
    }

    /* get the file attribute */
    *attr = of->fp->attr;

    /* close the opened file or directory for information */
    if (is_dir) return(ffsCloseDir(fid));
    else return(ffsCloseFile(fid));
} /* end of ffsGetAttr */

/* ffsSetAttr : set the attribute of a given file */
INT32 ffsSetAttr(SINT8 *path, UINT32 attr)
{
    INT32 ret;
    UINT32 fid, type, sector;
    UINT8 is_dir = FALSE;
    DENTRY_T *ep;
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    /* open the file for information */
    ret = ffsOpenFile(&fid, path, FM_READ);
    if (ret) {
        ret = ffsOpenDir(&fid, path);
        if (ret) return(ret);
        is_dir = TRUE;
    } 

    of = &(opn_file[fid]);

    if (of->fp->attr == attr) {
        if (is_dir) return(ffsCloseDir(fid));
        else return(ffsCloseFile(fid));
    }
    
    p_fs = &(fs_struct[of->fp->drv]);

    if (is_dir) {
        if ((of->fp->dir.dir == p_fs->root_dir) && 
            (of->fp->entry == -1)) {
            return(ffsCloseDir(fid));
        }
    }

    /* get the directory entry of given file */
    ep = get_entry_in_dir(p_fs, &(of->fp->dir), of->fp->entry, &sector);
    type = p_fs->get_entry_type(ep);

    if (((type == TYPE_FILE) && (attr & ATTR_SUBDIR)) || 
        ((type == TYPE_DIR) && (!(attr & ATTR_SUBDIR)))) {
        if (is_dir) ffsCloseDir(fid);
        else ffsCloseFile(fid);
        return(FFS_ERROR);    
    }

    fs_set_vol_flags(p_fs, VOL_DIRTY);

    /* set the file attribute */
    of->fp->attr = attr;
    p_fs->set_entry_attr(ep, attr);

    buf_modify(p_fs, sector);
    
    if (p_fs->vol_type == EXFAT) 
        update_dir_checksum(p_fs, &(of->fp->dir), of->fp->entry);

    /* close the opened file or directory for information */
    if (is_dir) return(ffsCloseDir(fid));
    else return(ffsCloseFile(fid));
} /* end of ffsSetAttr */

/* ffsGetStat : get the information of a given file */
INT32 ffsGetStat(SINT8 *path, DIR_ENTRY_T *info)
{
    INT32 ret;
    UINT32 fid, sector;
    UINT8 is_dir = FALSE;
    UNI_NAME_T uni_name;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    /* open the file for information */
    ret = ffsOpenFile(&fid, path, FM_READ);
    if (ret) {
        ret = ffsOpenDir(&fid, path);
        if (ret) return(ret);
        is_dir = TRUE;
    } 

    of = &(opn_file[fid]);
    p_fs = &(fs_struct[of->fp->drv]);

    if (is_dir) {
        if ((of->fp->dir.dir == p_fs->root_dir) &&
            (of->fp->entry == -1)) {
            info->Attr = ATTR_SUBDIR;
            info->Size = 0; 
            info->CreateTimestamp.Year = 0;
            info->CreateTimestamp.Month = 0;
            info->CreateTimestamp.Day = 0;
            info->CreateTimestamp.Hour = 0;
            info->CreateTimestamp.Minute = 0;
            info->CreateTimestamp.Second = 0;
            info->CreateTimestamp.MilliSecond = 0;
            info->ModifyTimestamp.Year = 0;
            info->ModifyTimestamp.Month = 0;
            info->ModifyTimestamp.Day = 0;
            info->ModifyTimestamp.Hour = 0;
            info->ModifyTimestamp.Minute = 0;
            info->ModifyTimestamp.Second = 0;
            info->ModifyTimestamp.MilliSecond = 0;
            STRCPY(info->ShortName, ".");
            STRCPY(info->Name, ".");

            return(ffsCloseDir(fid));
        }
    }

    /* get the directory entry of given file or directory */
    ep = get_entry_in_dir(p_fs, &(of->fp->dir), of->fp->entry, &sector);
    buf_lock(p_fs, sector);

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

    *(uni_name.name) = 0x0;
    p_fs->get_uni_name_from_ext_entry(p_fs, &(of->fp->dir), of->fp->entry, uni_name.name);
    if (*(uni_name.name) == 0x0) 
        get_uni_name_from_dos_entry(p_fs, (DOS_DENTRY_T *) ep, &uni_name, 0x1);
    nls_uniname_to_cstring(p_fs, info->Name, &uni_name);
    buf_unlock(p_fs, sector);

    if (p_fs->vol_type == EXFAT) {
        ep = get_entry_in_dir(p_fs, &(of->fp->dir), of->fp->entry+1, NULL);
    }
    else {
        get_uni_name_from_dos_entry(p_fs, (DOS_DENTRY_T *) ep, &uni_name, 0x0);
        nls_uniname_to_cstring(p_fs, info->ShortName, &uni_name);
    }

    info->Size = p_fs->get_entry_size(ep);

    /* close the opened file or directory for information */
    if (is_dir) return(ffsCloseDir(fid));
    else return(ffsCloseFile(fid));
} /* end of ffsGetStat */

/* ffsSetStat : set the information of a given file */
INT32 ffsSetStat(SINT8 *path, DIR_ENTRY_T *info)
{
    INT32 ret;
    UINT32 fid, sector;
    UINT8 is_dir = FALSE;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    /* open the file for information */
    ret = ffsOpenFile(&fid, path, FM_READ);
    if (ret) {
        ret = ffsOpenDir(&fid, path);
        if (ret) return(ret);
        is_dir = TRUE;
    } 

    of = &(opn_file[fid]);
    
    p_fs = &(fs_struct[of->fp->drv]);

    if (is_dir) {
        if ((of->fp->dir.dir == p_fs->root_dir) &&
            (of->fp->entry == -1)) {
            return(ffsCloseDir(fid));
        }
    }

    fs_set_vol_flags(p_fs, VOL_DIRTY);
    
    /* get the directory entry of given file or directory */
    ep = get_entry_in_dir(p_fs, &(of->fp->dir), of->fp->entry, &sector);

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

    buf_modify(p_fs, sector);

    if (p_fs->vol_type == EXFAT) 
        update_dir_checksum(p_fs, &(of->fp->dir), of->fp->entry);

    /* close the opened file or directory for information */
    if (is_dir) return(ffsCloseDir(fid));
    else return(ffsCloseFile(fid));
} /* end of ffsSetStat */

/*----------------------------------------------------------------------*/
/*  Directory Operation Functions                                       */
/*----------------------------------------------------------------------*/

/* ffsCreateDir : create(make) a directory */
INT32 ffsCreateDir(SINT8 *path, UINT32 mode)
{
    INT32 drv, ret, dentry;
    CHAIN_T dir;
    UNI_NAME_T uni_name;
    FS_STRUCT_T *p_fs;

    ret = fs_get_drv(&path, &drv);
    if (ret) return(ret);
        
    p_fs = &(fs_struct[drv]);
    
    /* check the validity of directory name in the given old pathname */
    ret = resolve_path(p_fs, path, &dir, &uni_name); 
    if (ret) return(ret);

    /* search the file name for directories */
    dentry = p_fs->find_dir_entry(p_fs, &dir, &uni_name, TYPE_ALL);
    if (dentry >= -1) return(FFS_FILEEXIST);

    fs_set_vol_flags(p_fs, VOL_DIRTY);
    
    ret = create_dir(p_fs, &dir, &uni_name, mode);

    fs_sync(p_fs);
    fs_set_vol_flags(p_fs, VOL_CLEAN);
    
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(ret);
} /* end of ffsCreateDir */

/* ffsOpenDir : open a directory */
INT32 ffsOpenDir(UINT32 *did, SINT8 *path)
{
    INT32 i, drv, ret;
    INT32 dentry;
    CHAIN_T dir;
    UNI_NAME_T uni_name;
    DENTRY_T *ep;
    FILE_HDR_T *fp;
    FS_STRUCT_T *p_fs;

    ret = fs_get_drv(&path, &drv);
    if (ret) return(ret);
        
    p_fs = &(fs_struct[drv]);
    
    /* check the validity of directory name in the given old pathname */
    ret = resolve_path(p_fs, path, &dir, &uni_name); 
    if (ret) return(ret);

    /* search the file name for directories */
    dentry = p_fs->find_dir_entry(p_fs, &dir, &uni_name, TYPE_DIR);
    if (dentry < -1) return(FFS_NOTFOUND);

    if (p_fs->vol_type != EXFAT) {
        /* in case of '.' and '..' */
        i = p_fs->cur_path_depth;
        while ((dir.dir != p_fs->root_dir) && (dentry < 2)) {
            if (dentry == 1) {
                dir.dir = p_fs->dir_path[--i].dir.dir;
                
                if (dir.dir == p_fs->root_dir) {
                    dir.flags = 0x01;
                    dentry = -1;
                    break;
                }
            }
            dir.dir = p_fs->dir_path[--i].dir.dir;
            dir.size = p_fs->dir_path[i].dir.size;
            dir.flags = p_fs->dir_path[i].dir.flags;
            dentry = p_fs->dir_path[i].entry;
        }
    }

    *did = alloc_ofile(p_fs, dir.dir, dentry);
    if (*did == (UINT32) ~0) return(FFS_MAXOPENED);

    opn_file[*did].type= TYPE_DIR;
    opn_file[*did].rwoffset = 0;
    opn_file[*did].hint_last_off = -1;

    fp = opn_file[*did].fp;
    if (fp->opencnt == 1) {
        fp->drv = p_fs->drv;
        fp->dir.dir = dir.dir;
        fp->dir.size = dir.size;
        fp->dir.flags = dir.flags;
        fp->entry = dentry;
        
        if (dentry == -1) { // root dir
            fp->attr = ATTR_SUBDIR;
            fp->flags = 0x01;
            fp->size = 0;
            fp->start_clu = p_fs->root_dir;
        }
        else {
            ep = get_entry_in_dir(p_fs, &dir, dentry, NULL);
            fp->attr = p_fs->get_entry_attr(ep);
            
            if (p_fs->vol_type == EXFAT) {
                ep = get_entry_in_dir(p_fs, &dir, dentry+1, NULL);
                opn_file[*did].rwoffset = -2;
            }
            fp->flags = p_fs->get_entry_flag(ep);
            fp->size = p_fs->get_entry_size(ep);
            fp->start_clu = p_fs->get_entry_clu0(ep);
        }
    }

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsOpenDir */

/* ffsCloseDir : close the opened directory */
INT32 ffsCloseDir(UINT32 did)
{
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    of = &(opn_file[did]);
    
    /* check if the given directory is opened */
    if ((!of->used) || (of->type != TYPE_DIR))
        return(FFS_NOTOPENED);

    p_fs = &(fs_struct[of->fp->drv]);

    if (p_fs->vol_flag == VOL_DIRTY) {
        fs_sync(p_fs);
        fs_set_vol_flags(p_fs, VOL_CLEAN);
    }
    
    /* release the ofile structure for the given file id, close it */
    free_ofile(did);

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsCloseDir */

/* ffsReadDir : read a directory entry from the opened directory */
INT32 ffsReadDir(UINT32 did, DIR_ENTRY_T *dir_entry)
{
    INT32 i, dentry, clu_offset;
    INT32 dentries_per_clu, dentries_per_clu_bits;
    UINT32 type, sector;
    CHAIN_T dir, clu;
    UNI_NAME_T uni_name;
    TIMESTAMP_T tm;
    DENTRY_T *ep;
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    of = &(opn_file[did]);

    /* check if the given directory ID is opened */
    if ((!of->used) || (of->type != TYPE_DIR))
        return(FFS_NOTOPENED);

    p_fs = &(fs_struct[of->fp->drv]);

    if (of->fp->entry == -1) {
        dir.dir = p_fs->root_dir;
        dir.flags = 0x01;
    }
    else {
        dir.dir = of->fp->start_clu;
        dir.size = (INT32)(of->fp->size >> p_fs->cluster_size_bits);
        dir.flags = of->fp->flags;
    }

    if (p_fs->vol_type == EXFAT) {
        if (dir.dir != p_fs->root_dir) {
            if (of->rwoffset == -2) {
                dir_entry->Attr = ATTR_SUBDIR;
                dir_entry->Size = 0; 
                dir_entry->CreateTimestamp.Year = 0;
                dir_entry->CreateTimestamp.Month = 0;
                dir_entry->CreateTimestamp.Day = 0;
                dir_entry->CreateTimestamp.Hour = 0;
                dir_entry->CreateTimestamp.Minute = 0;
                dir_entry->CreateTimestamp.Second = 0;
                dir_entry->CreateTimestamp.MilliSecond = 0;
                dir_entry->ModifyTimestamp.Year = 0;
                dir_entry->ModifyTimestamp.Month = 0;
                dir_entry->ModifyTimestamp.Day = 0;
                dir_entry->ModifyTimestamp.Hour = 0;
                dir_entry->ModifyTimestamp.Minute = 0;
                dir_entry->ModifyTimestamp.Second = 0;
                dir_entry->ModifyTimestamp.MilliSecond = 0;
                STRCPY(dir_entry->Name, ".");

                of->rwoffset++;
                return(FFS_SUCCESS);
            }
            if (of->rwoffset == -1) {
                dir_entry->Attr = ATTR_SUBDIR;
                dir_entry->Size = 0; 
                dir_entry->CreateTimestamp.Year = 0;
                dir_entry->CreateTimestamp.Month = 0;
                dir_entry->CreateTimestamp.Day = 0;
                dir_entry->CreateTimestamp.Hour = 0;
                dir_entry->CreateTimestamp.Minute = 0;
                dir_entry->CreateTimestamp.Second = 0;
                dir_entry->CreateTimestamp.MilliSecond = 0;
                dir_entry->ModifyTimestamp.Year = 0;
                dir_entry->ModifyTimestamp.Month = 0;
                dir_entry->ModifyTimestamp.Day = 0;
                dir_entry->ModifyTimestamp.Hour = 0;
                dir_entry->ModifyTimestamp.Minute = 0;
                dir_entry->ModifyTimestamp.Second = 0;
                dir_entry->ModifyTimestamp.MilliSecond = 0;
                STRCPY(dir_entry->Name, "..");

                of->rwoffset++;
                return(FFS_SUCCESS);
            }
        }
    }

    dentry = (INT32) of->rwoffset;
 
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
            if ((clu_offset > 0) && (of->hint_last_off > 0) &&
                (clu_offset >= of->hint_last_off)) {
                 clu_offset -= of->hint_last_off;
                 clu.dir = of->hint_last_clu;
            }

            while (clu_offset > 0) {
                clu.dir = FAT_read(p_fs, clu.dir);
                clu_offset--;
            }
        }
    }

    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;
                        
        if (dir.dir == CLUSTER_32(0)) { /* FAT16 root_dir */  
            i = dentry % dentries_per_clu;
        }
        else {          
            i = dentry & (dentries_per_clu-1);
        }
            
        for ( ; i < dentries_per_clu; i++, dentry++) {
            ep = get_entry_in_dir(p_fs, &clu, i, &sector);  
            type = p_fs->get_entry_type(ep);

            if (type == TYPE_UNUSED) 
                break;  
            if ((type != TYPE_FILE) && (type != TYPE_DIR))
                continue;
                     
            buf_lock(p_fs, sector);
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

            *(uni_name.name) = 0x0;
            p_fs->get_uni_name_from_ext_entry(p_fs, &dir, dentry, uni_name.name);
            if (*(uni_name.name) == 0x0) 
                get_uni_name_from_dos_entry(p_fs, (DOS_DENTRY_T *) ep, &uni_name, 0x1);
            nls_uniname_to_cstring(p_fs, dir_entry->Name, &uni_name);
            buf_unlock(p_fs, sector);

            if (p_fs->vol_type == EXFAT) {
                ep = get_entry_in_dir(p_fs, &clu, i+1, NULL);
            }
            else {
                get_uni_name_from_dos_entry(p_fs, (DOS_DENTRY_T *) ep, &uni_name, 0x0);
                nls_uniname_to_cstring(p_fs, dir_entry->ShortName, &uni_name);
            }

            dir_entry->Size = p_fs->get_entry_size(ep);

            /* hint information */
            if (dir.dir == CLUSTER_32(0)) { /* FAT16 root_dir */
            }
            else {
                of->hint_last_off = dentry >> dentries_per_clu_bits;
                of->hint_last_clu = clu.dir;
            }

            of->rwoffset = (INT64) ++dentry;

            if (p_fs->dev_ejected) return(FFS_MEDIAERR);

            return(FFS_SUCCESS);
        }
        
        if (dir.dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
        
        if (clu.flags == 0x03) {
            if ((--clu.size) > 0) clu.dir++;
            else clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = FAT_read(p_fs, clu.dir);
        }
    }

    *(dir_entry->Name) = '\0';

    of->rwoffset = (INT64) dentry;

    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsReadDir */

/* ffsRewindDir : rewind the directory entry pointer */
INT32 ffsRewindDir(UINT32 did)
{
    OFILE_T *of;
    FS_STRUCT_T *p_fs;

    of = &(opn_file[did]);

    /* check if the given directory ID is opened */
    if ((!of->used) || (of->type != TYPE_DIR))
        return(FFS_NOTOPENED);

    p_fs = &(fs_struct[of->fp->drv]);

    /* reset the directory entry offset to 0 */
    if ((p_fs->vol_type == EXFAT) && (p_fs->root_dir != of->fp->start_clu))
        of->rwoffset = -2;
    else
        of->rwoffset = 0;

    of->hint_last_off = -1;

    return(FFS_SUCCESS);
} /* end of ffsRewindDir */

/* ffsRemoveDir : remove a directory */
INT32 ffsRemoveDir(SINT8 *path)
{
    INT32 drv, ret;
    INT32 dentry;
    UINT32 sector;
    CHAIN_T dir, clu_to_free;
    UNI_NAME_T uni_name;
    DENTRY_T *ep;
    FS_STRUCT_T *p_fs;

    ret = fs_get_drv(&path, &drv);
    if (ret) return(ret);
        
    p_fs = &(fs_struct[drv]);
    
    /* check the validity of directory name in the given old pathname */
    ret = resolve_path(p_fs, path, &dir, &uni_name); 
    if (ret) return(ret);

    /* search the file name for directories */
    dentry = p_fs->find_dir_entry(p_fs, &dir, &uni_name, TYPE_DIR);
    if (dentry < 0) return(FFS_NOTFOUND);

    /* check if the file is "." or ".." */        
    if (p_fs->vol_type != EXFAT) {
        if ((dir.dir != p_fs->root_dir) && (dentry < 2)) 
            return(FFS_PERMISSIONERR);
    }

    /* New policy for directory remove :
        Directory remove is not allowed when the directory is already opened */
    if (find_hdr(p_fs, dir.dir, dentry) != NULL) 
        return(FFS_PERMISSIONERR);

    if (p_fs->vol_type == EXFAT)
        ep = get_entry_in_dir(p_fs, &dir, dentry+1, &sector);
    else
        ep = get_entry_in_dir(p_fs, &dir, dentry, &sector);
        
    buf_lock(p_fs, sector);

    clu_to_free.dir = p_fs->get_entry_clu0(ep);
    clu_to_free.size = (INT32)(p_fs->get_entry_size(ep) >> p_fs->cluster_size_bits);
    clu_to_free.flags = p_fs->get_entry_flag(ep);
    
    if (!is_dir_empty(p_fs, &clu_to_free)) {
        buf_unlock(p_fs, sector);
        return(FFS_FILEEXIST);
    }
    
    buf_unlock(p_fs, sector);

    fs_set_vol_flags(p_fs, VOL_DIRTY);
    
    /* (1) update the directory entry */
    remove_file(p_fs, &dir, dentry, &clu_to_free);

    /* (2) free the clusters */
    p_fs->free_cluster(p_fs, &clu_to_free);

    fs_sync(p_fs);
    fs_set_vol_flags(p_fs, VOL_CLEAN);
    
    if (p_fs->dev_ejected) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
} /* end of ffsRemoveDir */

/*======================================================================*/
/*  Local Function Definitions                                          */
/*======================================================================*/

/*
 *  File System Management Functions
 */

INT32 fs_init(VOL_OPTS_T *opts)
{
    INT32 i;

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

    if (opts)
        __tmp_buf = (UINT32 *) MALLOC(opts->BlkSize << my_log2(opts->SecSize));
    else
        __tmp_buf = (UINT32 *) MALLOC(OPTIMAL_IO_SIZE << SECTOR_BITS);
        
    if (__tmp_buf == NULL) return(FFS_MEMORYERR);
    
    tmp_buf = (UINT8 *) __tmp_buf;
    
    /* initialize all volumes as un-mounted */
    for (i = 0; i < MAX_DRIVE; i++) {
        fs_struct[i].mounted = FALSE;
    }

    return(FFS_SUCCESS);
} /* end of fs_init */

INT32 fs_shutdown(void)
{
    INT32 i, ret;

    /* unmount all volumes */
    for (i = 0; i < MAX_DRIVE; i++) {
    	if (!fs_struct[i].mounted) continue;
    	
    	ret = ffsUmountVol(fs_struct[i].dev, fs_struct[i].vol);
    	if (ret) return(ret);
    }

    FREE(tmp_buf);
    tmp_buf = NULL;
    __tmp_buf = NULL;
    
    return(FFS_SUCCESS);
} /* end of fs_shutdown */

void fs_set_drv(INT32 drv)
{
    FS_STRUCT_T *p_fs;

    p_fs = &(fs_struct[drv]);
            
    if (p_fs->dev == 0 && p_fs->vol == 0) {
        /* set mount point for internal storage */
        STRCPY(p_fs->mount_point, MNTPT_INTERNAL_STORAGE);
    }
    else if (p_fs->dev == 1 && p_fs->vol == 0) {
        /* set mount point for external storage */
        STRCPY(p_fs->mount_point, MNTPT_EXTERNAL_STORAGE);
    }
    else {
        /* undefined mount point */
        p_fs->mount_point[0] = '\0';
    }

    p_fs->mount_point_strlen = STRLEN(p_fs->mount_point);
} /* end of fs_set_drv */

INT32 fs_get_drv(SINT8 **path, INT32 *drv)
{
    INT32 i;
    FS_STRUCT_T *p_fs;

    /* find a matched drive name prefix among the mounted volumes */
    for (i = 0; i < MAX_DRIVE; i++) {
        p_fs = &(fs_struct[i]);
        if (!p_fs->mounted) continue;
            
        if (!STRNCMP(*path, p_fs->mount_point, p_fs->mount_point_strlen)) {
            *path += p_fs->mount_point_strlen;
            break;
        }
    }

    if (i >= MAX_DRIVE) {
        /* search again to check if the default volume is mounted */
        for (i = 0; i < MAX_DRIVE; i++) {
            p_fs = &(fs_struct[i]);
            if (!p_fs->mounted) continue;

            if ((p_fs->dev == default_device) && 
                (p_fs->vol == 0)) 
            break;
        }

        if (i >= MAX_DRIVE) return(FFS_NOTMOUNTED);
    }
    
    if ((*path)[0] != '/' && (*path)[0] != '\\') return(FFS_INVALIDPATH);
    *drv = i;
    
    return(FFS_SUCCESS);
} /* end of fs_get_drv */

void fs_set_vol_flags(FS_STRUCT_T *p_fs, UINT32 new_flag)
{
    UINT8 *buf;
    PBR_SECTOR_T *p_pbr;
    BPBEX_T *p_bpb;

    if (p_fs->vol_flag == new_flag) return;
        
    p_fs->vol_flag = new_flag;

    if (p_fs->vol_type == EXFAT) {            
        buf = tmp_buf;
        sector_read(p_fs, p_fs->PBR_sector, buf);
        
        p_pbr = (PBR_SECTOR_T *) buf;
        p_bpb = (BPBEX_T *) p_pbr->bpb;
        SET16(p_bpb->vol_flags, (UINT16) new_flag);
        
        sector_write(p_fs, p_fs->PBR_sector, buf);
    }
    else if (p_fs->vol_type == FAT32) {
        if (new_flag == VOL_CLEAN)
            FAT_write(p_fs, 1, CLUSTER_32(~0));
        else
            FAT_write(p_fs, 1, CLUSTER_32(0xFFFFFFF7));
        FAT_sync(p_fs);
    }
    else {
        if (new_flag == VOL_CLEAN)
            FAT_write(p_fs, 1, CLUSTER_32(~0));
        else
            FAT_write(p_fs, 1, CLUSTER_32(0xFF7FFFFF));
        FAT_sync(p_fs);
    }
            
} /* end of fs_set_vol_flags */

void fs_sync(FS_STRUCT_T *p_fs)
{
    FAT_sync(p_fs);
    buf_sync(p_fs);
    
    if (p_fs->vol_type == EXFAT) {
        /* sync allocation bitmap */
        sync_alloc_bitmap(p_fs);
    }
} /* end of fs_sync */

/*
 *  File System Checking Functions
 */

INT32 fs_check(FS_STRUCT_T *p_fs)
{
    INT32 i, ret, err = FFS_SUCCESS;
    CHAIN_T clu_to_check;

    p_fs->vol_cmap = (UINT8 *) MALLOC(((p_fs->num_clusters-3) >> 3) + 1);
    if (p_fs->vol_cmap == NULL) {
        PRINT("[fsck] Malloc failed\r\n");
        return(FFS_ERROR);
    }

    Bitmap_clear_all(p_fs->vol_cmap, ((p_fs->num_clusters-3) >> 3) + 1);

    clu_to_check.dir = p_fs->root_dir;
    clu_to_check.flags = 0x01;
    
    if (p_fs->vol_type == EXFAT) {
        /* check directory structure */
        ret = exfat_check_dir(p_fs, &clu_to_check, -1);
        if (ret) {
            if (p_fs->auto_recovery) {
                PRINT("[fsck] Fatal error\r\n");
                PRINT("[fsck] Cannot be recovered\r\n");
                return(FFS_ERROR);
            }
            else {
                err = FFS_ERROR;
            }
        }

        /* check lost clusters */
        for (i = 2; i < p_fs->num_clusters; i++) {
            if ((Bitmap_test(p_fs->vol_cmap, i-2) == 0) && 
                (Bitmap_test(p_fs->vol_amap, i-2) == 1)) {
                PRINT("[fsck] Lost clusters: clu %u\r\n", i);
                if (p_fs->auto_recovery) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    Bitmap_clear(p_fs->vol_amap, i-2);
                    Bitmap_set(p_fs->map_flag, (i-2) >> (p_fs->p_dev->sector_size_bits+3));
                }
                else {
                    err = FFS_ERROR;
                }
            }
        }
    }
    else {
        /* check directory structure */
        ret = fat_check_dir(p_fs, &clu_to_check, -1);
        if (ret) {
            if (p_fs->auto_recovery) {
                PRINT("[fsck] Fatal error\r\n");
                PRINT("[fsck] Cannot be recovered\r\n");
                return(FFS_ERROR);
            }
            else {
                err = FFS_ERROR;
            }
        }

        /* check lost clusters */
        for (i = 2; i < p_fs->num_clusters; i++) {
            if ((Bitmap_test(p_fs->vol_cmap, i-2) == 0) && 
                (FAT_read(p_fs, i) != CLUSTER_32(0))) {
                PRINT("[fsck] Lost clusters: clu %u\r\n", i); 
                if (p_fs->auto_recovery) {          
                    PRINT("[fsck] Successfully recovered\r\n");
                    FAT_write(p_fs, i, CLUSTER_32(0));
                }
                else {
                    err = FFS_ERROR;
                }
            }
        }
    }

    FREE(p_fs->vol_cmap);
    p_fs->vol_cmap = NULL;

    return(err);
} /* end of fs_check */

INT32 fat_check_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry)
{
    INT32 i, ret, err = FFS_SUCCESS, err2, offset;
    INT32 dentry, test_entry, last_checked;
    INT32 num_files, total_entries, num_volm_entries = 0;
    INT32 has_ext_entry, last_ext_entry;
    UINT32 type, sector;
    UINT8 chksum, count; 
    CHAIN_T clu, clu2;   
    DENTRY_T *ep = NULL;
    DOS_DENTRY_T *dos_ep = NULL;
    EXT_DENTRY_T *ext_ep = NULL;

    if ((p_dir->dir == p_fs->root_dir) && (entry == -1)) {
        clu.dir = p_fs->root_dir;
        clu.size = -1;
        clu.flags = 0x01;
    }
    else {
        find_location(p_fs, p_dir, entry, &sector, &offset);
        ep = (DENTRY_T *) get_entry_with_sector(p_fs, sector, offset);
    
        clu.dir = p_fs->get_entry_clu0(ep);
        clu.size = -1;
        clu.flags = 0x01;
    }
    
    /* check invalid FAT chain */
    if ((p_dir->dir == CLUSTER_32(0)) && (entry == -1)) { /* FAT16 root_dir */
    }
    else {
        ret = fat_check_FAT_chain(p_fs, p_dir, entry, &clu, NULL); 
        if (ret) return(FFS_ERROR);
    }

    /* check structural errors for each dir entry set */
    num_files = count_dos_name_entries(p_fs, &clu);

    if ((p_dir->dir == p_fs->root_dir) && (entry == -1)) i = 0;
    else i = 2;

    last_checked = dentry = i - 1;

    for ( ; i < num_files; i++) {
        ep = get_dos_name_entry_in_dir(p_fs, &clu, i, &dentry, &sector);
        if (ep == NULL) continue;

        test_entry = dentry - 1;
        
        if (p_fs->get_entry_type(ep) == TYPE_VOLUME) {
            if ((clu.dir != p_fs->root_dir) || (num_volm_entries > 0)) {
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, dentry);
                PRINT("[fsck] Invalid volume label entry\r\n");
                if (p_fs->auto_recovery) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    p_fs->set_entry_type(ep, TYPE_DELETED);
                    buf_modify(p_fs, sector);
                }
                else {
                    err = FFS_ERROR;
                }
            }
            if (clu.dir == p_fs->root_dir) num_volm_entries++;            
        }
        else { /* TYPE_FILE or TYPE_DIR */
            dos_ep = (DOS_DENTRY_T *) ep;
            chksum = calc_checksum_1byte((void *) dos_ep->name, DOS_NAME_LENGTH, 0);
            
            err2 = FFS_SUCCESS;
            buf_lock(p_fs, sector);
        
            count = 1;
            has_ext_entry = FALSE;
            last_ext_entry = FALSE;
            for ( ; test_entry > last_checked; test_entry--) {
                ep = get_entry_in_dir(p_fs, &clu, test_entry, NULL);
                if (p_fs->get_entry_type(ep) == TYPE_EXTEND) {
                    ext_ep = (EXT_DENTRY_T *) ep;
                    has_ext_entry = TRUE;
                
                    if (ext_ep->checksum != chksum) {
                        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                        PRINT("[fsck] Wrong ext entry checksum\r\n");
                        err2 = FFS_ERROR;
                    }
                    if (ext_ep->order > 0x40) {
                        if ((ext_ep->order - 0x40) != (UINT8) count) {
                            PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                            PRINT("[fsck] Wrong ext entry order\r\n");
                            err2 = FFS_ERROR;
                        }
                        last_ext_entry = TRUE;
                    }
                    else {
                        if (ext_ep->order != (UINT8) count) {
                            PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                            PRINT("[fsck] Wrong ext entry order\r\n");
                            err2 = FFS_ERROR;
                        }
                    }
                }
                else if ((has_ext_entry) && (!last_ext_entry)) {
                    PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                    PRINT("[fsck] No last ext entry mark\r\n");
                    err2 = FFS_ERROR;
                    break;
                }
                count++;
            }

            buf_unlock(p_fs, sector);
            
            if (err2) {
                if (p_fs->auto_recovery) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    fat_delete_dir_entry(p_fs, &clu, dentry, 0, dentry-test_entry);
                    num_files--; i--;
                }
                else {
                    err = FFS_ERROR;
                }
            }
            else {
                if (p_fs->get_entry_type((DENTRY_T *) dos_ep) == TYPE_DIR) {
                    /* check dot and dot-dot entries */
                    clu2.dir = p_fs->get_entry_clu0((DENTRY_T *) dos_ep);
                    clu2.flags = 0x01;
                    
                    ret = fat_check_dir_entry(p_fs, &clu, dentry, &clu2);
                    if (ret) {
                        if (p_fs->auto_recovery) {
                            PRINT("[fsck] Successfully recovered\r\n");
                            fat_delete_dir_entry(p_fs, &clu, dentry, 0, dentry-test_entry);
                            num_files--; i--;
                        }
                        else {
                            err = FFS_ERROR;
                        }
                    }
                    else {
                        /* check dir recursively */
                        ret = fat_check_dir(p_fs, &clu, dentry);
                        if (ret) {
                            if (p_fs->auto_recovery) {
                                PRINT("[fsck] Successfully recovered\r\n");
                                fat_delete_dir_entry(p_fs, &clu, dentry, 0, dentry-test_entry);
                                num_files--; i--;
                            }
                            else {
                                err = FFS_ERROR;
                            }
                        }
                    }
                } 
                else {
                    /* check file */
            	    ret = fat_check_file(p_fs, &clu, dentry);
                    if (ret) {
                        if (p_fs->auto_recovery) {
                            PRINT("[fsck] Successfully recovered\r\n");
                            fat_delete_dir_entry(p_fs, &clu, dentry, 0, dentry-test_entry);
                            num_files--; i--;
                        }
                        else {
                            err = FFS_ERROR;
                        }       
                    }
                }
            }
        }
        
        for ( ; test_entry > last_checked; test_entry--) {
            ep = get_entry_in_dir(p_fs, &clu, test_entry, &sector);
            type = p_fs->get_entry_type(ep);

            if (type != TYPE_DELETED) {
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                PRINT("[fsck] Not deleted entry\r\n");
                if (p_fs->auto_recovery) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    p_fs->set_entry_type(ep, TYPE_DELETED);
                    buf_modify(p_fs, sector);
                }
                else {
                    err = FFS_ERROR;
                }
            }
        }
        
        last_checked = dentry;
    }

#if 0
    /* check duplicated file names */
    if (((p_dir->dir == p_fs->root_dir) && (entry == -1) && (num_files > 0)) ||
        (num_files > 2)) { /* non-empty */
        ret = fat_check_dup_files(p_fs, &clu, num_files);
        if ((ret) && (!p_fs->auto_recovery)) err = FFS_ERROR;
    }
#endif

    /* Now check from last_valid_entry+1 to end_of_cluster */
    dentry++;

    if ((clu.dir == CLUSTER_32(0)) && (entry == -1)) /* FAT16 root_dir */
        total_entries = p_fs->dentries_in_root;
    else
        total_entries = count_num_clusters(p_fs, &clu) << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);

    for (i = dentry; i < total_entries; i++) {
        ep = get_entry_in_dir(p_fs, &clu, i, &sector);
        type = p_fs->get_entry_type(ep);

        if ((type != TYPE_UNUSED) && (type != TYPE_DELETED)) {
            PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, i);
            PRINT("[fsck] Not unused nor deleted entry\r\n");
            if (p_fs->auto_recovery) {
                PRINT("[fsck] Successfully recovered\r\n");
                p_fs->set_entry_type(ep, TYPE_DELETED);
                buf_modify(p_fs, sector);
            }
            else {
                err = FFS_ERROR;
            }
        }
    }

    return(err);
} /* end of fat_check_dir */

INT32 exfat_check_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry)
{
    INT32 i, j, ret, err = FFS_SUCCESS, err2, offset;
    INT32 num_files, dentry, test_entry = 0, last_checked, total_entries;
    INT32 count, has_strm_entry, has_name_entry, has_misc_entry;
    INT32 num_bmap_entries = 0, num_case_entries = 0, num_volm_entries = 0;
    UINT32 type, sector, sector2;
    UINT64 size, new_size;
    UINT16 chksum, upname[15], name_hash;
    UINT8 name_len;
    CHAIN_T clu;    
    DENTRY_T *ep = NULL, *ep2 = NULL;
    FILE_DENTRY_T *file_ep = NULL;
    STRM_DENTRY_T *strm_ep = NULL;
    NAME_DENTRY_T *name_ep = NULL;
    
    if ((p_dir->dir == p_fs->root_dir) && (entry == -1)) {
//        PRINT("here1\n");
        clu.dir = p_fs->root_dir;
        clu.size = -1;
        clu.flags = 0x01;
    }
    else {
//        PRINT("here2\n");
        find_location(p_fs, p_dir, entry+1, &sector, &offset);
        ep = (DENTRY_T *) get_entry_with_sector(p_fs, sector, offset);
    
        clu.dir = p_fs->get_entry_clu0(ep);
        clu.flags = p_fs->get_entry_flag(ep);
    
        if ((size = p_fs->get_entry_size(ep)) == 0) clu.size = 0;
        else clu.size = (INT32)((size-1) >> p_fs->cluster_size_bits) + 1;
    }

    new_size = size;
    
    /* check invalid FAT chain */
    ret = exfat_check_FAT_chain(p_fs, p_dir, entry, &clu, &new_size);
    if (ret) {
        return(FFS_ERROR);
    }
    else if (size != new_size) {
        if (p_fs->auto_recovery) {
            PRINT("[fsck] Successfully recovered\r\n");
            p_fs->set_entry_size(ep, new_size);
            buf_modify(p_fs, sector);
            update_dir_checksum(p_fs, p_dir, entry);
        }
        else {
            return(FFS_ERROR);
        }
    }
    
    /* check structural errors for each dir entry set */
    num_files = count_dos_name_entries(p_fs, &clu);
    last_checked = dentry = -1;

    for (i = 0; i < num_files; i++) {
        ep = get_dos_name_entry_in_dir(p_fs, &clu, i, &dentry, &sector);
        if (ep == NULL) continue;

        test_entry = dentry - 1;

        buf_lock(p_fs, sector);
        for ( ; test_entry > last_checked; test_entry--) {
            ep2 = get_entry_in_dir(p_fs, &clu, test_entry, &sector2);
            type = p_fs->get_entry_type(ep2);

            if (type != TYPE_DELETED) {
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                PRINT("[fsck] Not deleted entry\r\n");
                if (p_fs->auto_recovery) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    p_fs->set_entry_type(ep2, TYPE_DELETED);
                    buf_modify(p_fs, sector2);
                }
                else {
                    err = FFS_ERROR;
                }
            }
        }
        buf_unlock(p_fs, sector);
        
        test_entry = dentry + 1;
        
        if (p_fs->get_entry_type(ep) == TYPE_BITMAP) {
            if ((clu.dir != p_fs->root_dir) || (num_bmap_entries > 0)) {
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, dentry);
                PRINT("[fsck] Invalid allocation bitmap entry\r\n");
                if (p_fs->auto_recovery) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    p_fs->set_entry_type(ep, TYPE_DELETED);
                    buf_modify(p_fs, sector);
                }
                else {
                    err = FFS_ERROR;
                }
            }
            else {
                ret = check_alloc_bitmap(p_fs, &clu, dentry);
                if (ret) {
                    if (p_fs->auto_recovery) return(FFS_ERROR);
                    else err = FFS_ERROR;
                }
            }
            if (clu.dir == p_fs->root_dir) num_bmap_entries++;
            last_checked = dentry;
        }
        else if (p_fs->get_entry_type(ep) == TYPE_UPCASE) {
            if ((clu.dir != p_fs->root_dir) || (num_case_entries > 0)) {
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, dentry);
                PRINT("[fsck] Invalid up-case table entry\r\n");
                if (p_fs->auto_recovery) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    p_fs->set_entry_type(ep, TYPE_DELETED);
                    buf_modify(p_fs, sector);
                }
                else {
                    err = FFS_ERROR;
                }
            }
            else {
                ret = check_upcase_table(p_fs, &clu, dentry);
                if (ret) {
                    if (p_fs->auto_recovery) return(FFS_ERROR);
                    else err = FFS_ERROR;
                }
            }
            if (clu.dir == p_fs->root_dir) num_case_entries++;
            last_checked = dentry;
        }
        else if (p_fs->get_entry_type(ep) == TYPE_VOLUME) {
            if ((clu.dir != p_fs->root_dir) || (num_volm_entries > 0)) {
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, dentry);
                PRINT("[fsck] Invalid volume label entry\r\n");
                if (p_fs->auto_recovery) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    p_fs->set_entry_type(ep, TYPE_DELETED);
                    buf_modify(p_fs, sector);
                }
                else {
                    err = FFS_ERROR;
                }
            }
            if (clu.dir == p_fs->root_dir) num_volm_entries++;
            last_checked = dentry;
        }
        else { /* TYPE_FILE or TYPE_DIR */
            file_ep = (FILE_DENTRY_T *) ep;
            chksum = calc_checksum_2byte((void *) file_ep, DENTRY_SIZE, 0, CS_DIR_ENTRY);

            last_checked = test_entry + file_ep->num_ext;

            err2 = FFS_SUCCESS;
            buf_lock(p_fs, sector);
            
            count = 1;
            name_len = 0;
            name_hash = 0;
            has_strm_entry = FALSE;
            has_name_entry = FALSE;
            has_misc_entry = FALSE;
            for ( ; test_entry < last_checked; test_entry++) {
                ep = get_entry_in_dir(p_fs, &clu, test_entry, NULL);
                type = p_fs->get_entry_type(ep);
                
                if (type == TYPE_STREAM) {
                    if (count != 1) {
                        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                        PRINT("[fsck] Wrong stream ext entry position\r\n");
                        err2 = FFS_ERROR;
                    }
                    else {
                        strm_ep = (STRM_DENTRY_T *) ep;
                        chksum = calc_checksum_2byte((void *) ep, DENTRY_SIZE, chksum, CS_DEFAULT);
                        has_strm_entry = TRUE;
                    }                   
                }
                else if (type == TYPE_EXTEND) {
                    if ((!has_strm_entry) || (has_misc_entry)) {
                        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                        PRINT("[fsck] Wrong name entry position\r\n");
                        err2 = FFS_ERROR;
                    }
                    else {
                        name_ep = (NAME_DENTRY_T *) ep;
                        chksum = calc_checksum_2byte((void *) ep, DENTRY_SIZE, chksum, CS_DEFAULT);
                        
                        for (j = 0; j < 15; j++) {
                            *(upname+j) = nls_upper(p_fs, GET16_A(name_ep->unicode_0_14+(j<<1)));
                            if (*(upname+j) == 0x0) break;
                        }
                        name_len += j;
                        name_hash = calc_checksum_2byte((void *) upname, j<<1, name_hash, CS_DEFAULT);
                        
                        has_name_entry = TRUE;
                    }
                }
                else if ((type & TYPE_CRITICAL_SEC) || (type & TYPE_BENIGN_SEC)) {
                    if ((!has_strm_entry) || (!has_name_entry)) {
                        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                        PRINT("[fsck] Wrong secondary entry position\r\n");
                        err2 = FFS_ERROR;
                    }
                    else {
                        chksum = calc_checksum_2byte((void *) ep, DENTRY_SIZE, chksum, CS_DEFAULT);
                        has_misc_entry = TRUE;
                    }
                }
                else if ((!has_strm_entry) || (!has_name_entry)) {
                    PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, test_entry);
                    PRINT("[fsck] No stream ext or name entries\r\n");
                    err2 = FFS_ERROR;
                    break;
                }
                count++;
            }
            
            if (GET16_A(file_ep->checksum) != chksum) {
                /* check checksum */
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, dentry);
                PRINT("[fsck] Wrong dir entry checksum\r\n");
                err2 = FFS_ERROR;
            }

            buf_unlock(p_fs, sector);

            if (err2) {
                if (p_fs->auto_recovery) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    exfat_delete_dir_entry(p_fs, &clu, dentry, 0, test_entry-dentry);
                    num_files--; i--;
                }
                else {
                    err = FFS_ERROR;
                }
            }
            else {
                /* check dir entry fields */
                ret = exfat_check_dir_entry(p_fs, &clu, dentry, name_len, name_hash);
                if (ret) {
                    if (p_fs->auto_recovery) {
                        PRINT("[fsck] Successfully recovered\r\n");
                        exfat_delete_dir_entry(p_fs, &clu, dentry, 0, test_entry-dentry);
                        num_files--; i--;
                    }
                    else {
                        err = FFS_ERROR;
                    }
                }
                else {
                    if (p_fs->get_entry_type((DENTRY_T *) file_ep) == TYPE_DIR) {
                        /* check dir recursively */
                        ret = exfat_check_dir(p_fs, &clu, dentry);
                        if (ret) {
                            if (p_fs->auto_recovery) {
                                PRINT("[fsck] Successfully recovered\r\n");
                                exfat_delete_dir_entry(p_fs, &clu, dentry, 0, test_entry-dentry);
                                num_files--; i--;
                            }
                            else {
                                err = FFS_ERROR;
                            }
                        }
                    } 
                    else {
                        /* check file */
                    	ret = exfat_check_file(p_fs, &clu, dentry);
                        if (ret) {
                            if (p_fs->auto_recovery) {
                                PRINT("[fsck] Successfully recovered\r\n");
                                exfat_delete_dir_entry(p_fs, &clu, dentry, 0, test_entry-dentry);
                                num_files--; i--;
                            }
                            else {
                                err = FFS_ERROR;
                            }
                        }
                    }
                }       
            }
            
            last_checked = test_entry - 1;            
       }
    }

    /* check special dir entries in root dir */
    if ((p_dir->dir == p_fs->root_dir) && (entry == -1)) {
        if (num_bmap_entries == 0) {
            PRINT("[fsck] Invalid root dir\r\n");
            PRINT("[fsck] No bitmap allocation entry\r\n");
            err = FFS_ERROR;
        }
        if (num_case_entries == 0) {
            PRINT("[fsck] Invalid root dir\r\n");
            PRINT("[fsck] No up-case table entry\r\n");
            err = FFS_ERROR;
        }
        if (err) return(FFS_ERROR);
    }

#if 0
    /* check duplicated file names */
    if (((p_dir->dir == p_fs->root_dir) && (entry == -1) && (num_files > 2)) ||
        (num_files > 0)) { /* non-empty */
        ret = exfat_check_dup_files(p_fs, &clu, num_files);
        if ((ret) && (!p_fs->auto_recovery)) err = FFS_ERROR;
    }
#endif    

    /* Now check from last_valid_entry+1 to end_of_cluster */
    total_entries = count_num_clusters(p_fs, &clu) << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);
    
    for (i = test_entry; i < total_entries; i++) {
        ep = get_entry_in_dir(p_fs, &clu, i, &sector);
        type = p_fs->get_entry_type(ep);

        if ((type != TYPE_UNUSED) && (type != TYPE_DELETED)) {
            PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", clu.dir, i);
            PRINT("[fsck] Not unused nor deleted entry\r\n");
            if (p_fs->auto_recovery) {
                PRINT("[fsck] Successfully recovered\r\n");
                p_fs->set_entry_type(ep, TYPE_DELETED);
                buf_modify(p_fs, sector);
            }
            else {
                err = FFS_ERROR;
            }
        }
    }

    return(err);
} /* end of exfat_check_dir */

INT32 fat_check_file(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry)
{
    INT32 offset, ret;
    UINT32 sector;
    UINT64 size, new_size;
    CHAIN_T clu;
    DENTRY_T *ep = NULL;

    find_location(p_fs, p_dir, entry, &sector, &offset);    
    ep = get_entry_with_sector(p_fs, sector, offset);

    clu.dir = p_fs->get_entry_clu0(ep);

    if ((size = p_fs->get_entry_size(ep)) == 0) clu.size = 0;
    else clu.size = (INT32)((size-1) >> p_fs->cluster_size_bits) + 1;

    new_size = size;
    
    /* check invalid FAT chain */
    ret = fat_check_FAT_chain(p_fs, p_dir, entry, &clu, &new_size);
    if (ret) {
        if (p_fs->auto_recovery) {
            PRINT("[fsck] Successfully recovered\r\n");
            p_fs->set_entry_clu0(ep, CLUSTER_32(0));
            p_fs->set_entry_size(ep, 0);
            buf_modify(p_fs, sector);
        }
        else {
            return(FFS_ERROR);
        }
    }
    else if (size != new_size) {
        if (p_fs->auto_recovery) {
            PRINT("[fsck] Successfully recovered\r\n");
            p_fs->set_entry_size(ep, new_size);
            buf_modify(p_fs, sector);
        }
        else {
            return(FFS_ERROR);
        }
    }

    return(FFS_SUCCESS);
} /* end of fat_check_file */

INT32 exfat_check_file(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry)
{
    INT32 offset, ret;
    UINT32 sector;
    UINT64 size, new_size;
    CHAIN_T clu;
    DENTRY_T *ep = NULL;

//    PRINT("here3\n");
    
    find_location(p_fs, p_dir, entry+1, &sector, &offset);    
    ep = get_entry_with_sector(p_fs, sector, offset);

    clu.dir = p_fs->get_entry_clu0(ep);
    clu.flags = p_fs->get_entry_flag(ep);

    if ((size = p_fs->get_entry_size(ep)) == 0) clu.size = 0;
    else clu.size = (INT32)((size-1) >> p_fs->cluster_size_bits) + 1;

    new_size = size;
    
    /* check invalid FAT chain */
    ret = exfat_check_FAT_chain(p_fs, p_dir, entry, &clu, &new_size);
    if (ret) {
        if (p_fs->auto_recovery) {
            PRINT("[fsck] Successfully recovered\r\n");
            p_fs->set_entry_clu0(ep, CLUSTER_32(0));
            p_fs->set_entry_size(ep, 0);
            buf_modify(p_fs, sector);
            update_dir_checksum(p_fs, p_dir, entry);
        }
        else {
            return(FFS_ERROR);
        }
    }
    else if (size != new_size) {
        if (p_fs->auto_recovery) {
            PRINT("[fsck] Successfully recovered\r\n");
            p_fs->set_entry_size(ep, new_size);
            buf_modify(p_fs, sector);
            update_dir_checksum(p_fs, p_dir, entry);
        }
        else {
            return(FFS_ERROR);
        }
    }

    return(FFS_SUCCESS);
} /* end of exfat_check_file */

INT32 fat_check_FAT_chain(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, CHAIN_T *p_chain, UINT64 *new_size)
{
    INT32 err = FFS_SUCCESS;
    UINT32 clu_to_check, prev = CLUSTER_32(~0);
    UINT64 size = 0;
    
    if ((clu_to_check = p_chain->dir) == CLUSTER_32(0))
        clu_to_check = CLUSTER_32(~0);

    /* check invalid FAT chain */
    while (clu_to_check != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;
            
        if (!is_FAT_range_OK(p_fs, clu_to_check)) {
            PRINT("[fsck] Invalid FAT chain: start clu %u\r\n", p_chain->dir);
            PRINT("[fsck] Pointing to invalid clu %u\r\n", clu_to_check);
            err = FFS_ERROR;
            break;
        }
        if (FAT_read(p_fs, clu_to_check) == CLUSTER_32(0)) {
            PRINT("[fsck] Invalid FAT chain: start clu %u\r\n", p_chain->dir);
            PRINT("[fsck] Poining to unused clu %u\r\n", clu_to_check);
            err = FFS_ERROR;
            break;
        }
        if (Bitmap_test(p_fs->vol_cmap, clu_to_check-2) == 1) {
            PRINT("[fsck] Invalid FAT chain: start clu %u\r\n", p_chain->dir);
            PRINT("[fsck] Cross-linked on clu %u\r\n", clu_to_check);
            err = FFS_ERROR;
            break;
        }
        if (p_chain->size == 0) {
            PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, entry);
            PRINT("[fsck] Too small dir/file size\r\n");
            err = FFS_ERROR;
            break;
        }
        Bitmap_set(p_fs->vol_cmap, clu_to_check-2);
        p_chain->size--;
        size++;

        prev = clu_to_check;
        clu_to_check = FAT_read(p_fs, clu_to_check);
    } 
    
    if (err) {
        if ((p_fs->auto_recovery) && (prev != CLUSTER_32(~0))) {
            PRINT("[fsck] Successfully recovered\r\n");
            FAT_write(p_fs, prev, CLUSTER_32(~0));
        }
        else {
            return(FFS_ERROR);
        }
    }

    if (p_chain->size > 0) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, entry);
        PRINT("[fsck] Too large dir/file size\r\n");
        if (p_fs->auto_recovery) {
            if (new_size != NULL) *new_size = size << p_fs->cluster_size_bits;
        }
        else {
            return(FFS_ERROR);
        }
    }

    p_chain->size = (INT32) size;
    
    return(FFS_SUCCESS);
} /* end of fat_check_FAT_chain */

INT32 exfat_check_FAT_chain(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, CHAIN_T *p_chain, UINT64 *new_size)
{
    INT32 err = FFS_SUCCESS;
    UINT32 clu_to_check, prev = CLUSTER_32(~0);
    UINT64 size = 0;

//    PRINT("here4\n");
    
    if ((clu_to_check = p_chain->dir) == CLUSTER_32(0))
        clu_to_check = CLUSTER_32(~0);

    /* check invalid FAT chain */
    while (clu_to_check != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;
            
        if (!is_FAT_range_OK(p_fs, clu_to_check)) {
            PRINT("[fsck] Invalid FAT chain: start clu %u\r\n", p_chain->dir);
            PRINT("[fsck] Pointing to invalid clu %u\r\n", clu_to_check);
            err = FFS_ERROR;
            break;
        }
        if (Bitmap_test(p_fs->vol_amap, clu_to_check-2) == 0) {
            PRINT("[fsck] Invalid FAT chain: start clu %u\r\n", p_chain->dir);
            PRINT("[fsck] Poining to unused clu %u\r\n", clu_to_check);
            err = FFS_ERROR;
            break;
        }
        if (Bitmap_test(p_fs->vol_cmap, clu_to_check-2) == 1) {
            PRINT("[fsck] Invalid FAT chain: start clu %u\r\n", p_chain->dir);
            PRINT("[fsck] Cross-linked on clu %u\r\n", clu_to_check);
            err = FFS_ERROR;
            break;
        }
        if (p_chain->size == 0) {
            PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, entry);
            PRINT("[fsck] Too small dir/file size\r\n");
            err = FFS_ERROR;
            break;
        }
        Bitmap_set(p_fs->vol_cmap, clu_to_check-2);
        p_chain->size--;
        size++;

        prev = clu_to_check;
        if (p_chain->flags == 0x03) {
            if (p_chain->size > 0) clu_to_check++;
            else clu_to_check = CLUSTER_32(~0);
        }
        else {
            clu_to_check = FAT_read(p_fs, clu_to_check);
        }        
    } 

    if (err) {
        if ((p_fs->auto_recovery) && (prev != CLUSTER_32(~0))) {
            PRINT("[fsck] Successfully recovered\r\n");
            if (p_chain->flags == 0x01) FAT_write(p_fs, prev, CLUSTER_32(~0));
        }
        else {
            return(FFS_ERROR);
        }
    }

    if (p_chain->size > 0) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, entry);
        PRINT("[fsck] Too large dir/file size\r\n");
        if (p_fs->auto_recovery) {
            if (new_size != NULL) *new_size = size << p_fs->cluster_size_bits;
        }
        else {
            return(FFS_ERROR);
        }
    }

    p_chain->size = (INT32) size;

    return(FFS_SUCCESS);
} /* end of exfat_check_FAT_chain */

INT32 fat_check_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_pardir, INT32 entry, CHAIN_T *p_dir)
{
    INT32 err = FFS_SUCCESS;
    UINT32 clu, sector;
    DENTRY_T *ep;
    
    /* check dot entry */
    ep = get_entry_in_dir(p_fs, p_dir, 0, NULL);

    if (nls_dosname_cmp(p_fs, ((DOS_DENTRY_T *) ep)->name, (UINT8 *) DOS_CUR_DIR_NAME)) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, 0);
        PRINT("[fsck] No dot entry\r\n");
        return(FFS_ERROR); 
    }
    
    /* check dot-dot entry */
    ep = get_entry_in_dir(p_fs, p_dir, 1, &sector);
    
    if (nls_dosname_cmp(p_fs, ((DOS_DENTRY_T *) ep)->name, (UINT8 *) DOS_PAR_DIR_NAME)) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, 1);
        PRINT("[fsck] No dot-dot entry\r\n");
        return(FFS_ERROR); 
    }
    
    /* check parent dir pointer */
    clu = p_fs->get_entry_clu0(ep);

    if (((p_pardir->dir == p_fs->root_dir) && (clu != CLUSTER_32(0))) ||
        ((p_pardir->dir != p_fs->root_dir) && (clu != p_pardir->dir))) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, 1);
        PRINT("[fsck] Wrong parent dir pointer\r\n");
  
        if (p_fs->auto_recovery) {  
            PRINT("[fsck] Successfully recovered\r\n");
            if (p_pardir->dir == p_fs->root_dir) 
                p_fs->set_entry_clu0(ep, CLUSTER_32(0));
            else 
                p_fs->set_entry_clu0(ep, p_pardir->dir);
        }
        err = FFS_ERROR;
    }

    if ((err) && (p_fs->auto_recovery)) {
        buf_modify(p_fs, sector);
        err = FFS_SUCCESS;
    }

    return(err);
} /* end of fat_check_dir_entry */

INT32 exfat_check_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT8 name_len, UINT16 name_hash)
{
    INT32 err = FFS_SUCCESS;
    UINT32 clu, sector;
    UINT64 size;
    UINT8 flags;
    DENTRY_T *ep;

    ep = get_entry_in_dir(p_fs, p_dir, entry+1, &sector);

    /* check start_clu */
    clu = p_fs->get_entry_clu0(ep);
    if (clu == CLUSTER_32(0)) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, entry);
        PRINT("[fsck] Wrong dir entry start cluster\r\n");
        return(FFS_ERROR);
    }
            
    /* check flags */
    flags = p_fs->get_entry_flag(ep);
    if ((flags != 0x01) && (flags != 0x03)) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, entry);
        PRINT("[fsck] Wrong dir entry flags\r\n");
        return(FFS_ERROR);
    }

    size = p_fs->get_entry_size(ep);
    if ((size == 0) && (flags == 0x03)) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, entry);
        PRINT("[fsck] Wrong dir entry flags\r\n");
        if (p_fs->auto_recovery) {
            PRINT("[fsck] Successfully recovered\r\n");
            p_fs->set_entry_flag(ep, 0x01);
        }
        err = FFS_ERROR;
    }

    /* check name_len */
    if (name_len != ((STRM_DENTRY_T *) ep)->name_len) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, entry);
        PRINT("[fsck] Wrong dir entry name length\r\n");
        if (p_fs->auto_recovery) {
            PRINT("[fsck] Successfully recovered\r\n");
            ((STRM_DENTRY_T *) ep)->name_len = name_len;
        }
        err = FFS_ERROR;
    }
    
    /* check name_hash */
    if (name_hash != GET16_A(((STRM_DENTRY_T *) ep)->name_hash)) {
        PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, entry);
        PRINT("[fsck] Wrong dir entry name hash\r\n");
        if (p_fs->auto_recovery) {
            PRINT("[fsck] Successfully recovered\r\n");
            SET16_A(((STRM_DENTRY_T *) ep)->name_hash, name_hash);
        }
        err = FFS_ERROR;
    }
    
    if ((err) && (p_fs->auto_recovery)) {
        buf_modify(p_fs, sector);
        update_dir_checksum(p_fs, p_dir, entry);
        err = FFS_SUCCESS;
    }
        
    return(err);
} /* end of exfat_check_dir_entry */

INT32 fat_check_dup_files(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 num_files)
{
    INT32 i, j, k, err = FFS_SUCCESS, ret;
    INT32 dentry, dentry2;
    UINT32 type, sector, sector2;
    UINT8 chksum;
    DOS_NAME_T dos_name;
    DOS_DENTRY_T *ep, *ep2;
    EXT_DENTRY_T *ext_ep;

    if (p_dir->dir == p_fs->root_dir) i = 0;
    else i = 2;

    for ( ; i < num_files; i++) {
        ep = (DOS_DENTRY_T *) get_dos_name_entry_in_dir(p_fs, p_dir, i, &dentry, &sector);
        if (ep == NULL) continue;

        buf_lock(p_fs, sector);

        for (j = i+1; j < num_files; j++) {
            ep2 = (DOS_DENTRY_T *) get_dos_name_entry_in_dir(p_fs, p_dir, j, &dentry2, NULL);
            if (ep2 == NULL) continue;

            type = p_fs->get_entry_type((DENTRY_T *) ep2);
            if ((type != TYPE_FILE) && (type != TYPE_DIR)) continue;
                
            if (!nls_dosname_cmp(p_fs, ep->name, ep2->name)) {
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, dentry);
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, dentry2);
                PRINT("[fsck] Duplicated DOS names\r\n");
                
                if (p_fs->auto_recovery) {
                    MEMCPY(dos_name.name, ep->name, DOS_NAME_LENGTH);
                
                    ret = fat_generate_dos_name(p_fs, p_dir, &dos_name);
                    if (ret) {
                        buf_unlock(p_fs, sector);
                        return(FFS_ERROR);
                    }
                    PRINT("[fsck] Successfully recovered\r\n");
                    MEMCPY(ep->name, dos_name.name, DOS_NAME_LENGTH);
                    buf_modify(p_fs, sector);
                    
                    chksum = calc_checksum_1byte((void *) ep->name, DOS_NAME_LENGTH, 0);
                    
                    for (k = i-1; k >= 0; k--) {
                        ext_ep = (EXT_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, k, &sector2);
                        if (p_fs->get_entry_type((DENTRY_T *) ext_ep) == TYPE_EXTEND) {
                            ext_ep->checksum = chksum;
                            buf_modify(p_fs, sector2);
                            if (ext_ep->order > 0x40) break;
                        }
                        else {
                            break;
                        }
                    }
                    
                    break;
                }
                else {
                    err = FFS_ERROR;
                }
            }
        }
        buf_unlock(p_fs, sector);
    }
    
    return(err);
} /* end of fat_check_dup_files */

INT32 exfat_check_dup_files(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 num_files)
{
    INT32 i, j, k, err = FFS_SUCCESS, ret;
    INT32 dentry, dentry2;
    UINT32 type, sector, sector2;
    UINT8 chksum;
    DOS_NAME_T dos_name;
    DOS_DENTRY_T *ep, *ep2;
    EXT_DENTRY_T *ext_ep;

    if (p_dir->dir == p_fs->root_dir) i = 0;
    else i = 2;

    for ( ; i < num_files; i++) {
        ep = (DOS_DENTRY_T *) get_dos_name_entry_in_dir(p_fs, p_dir, i, &dentry, &sector);
        if (ep == NULL) continue;

        buf_lock(p_fs, sector);

        for (j = i+1; j < num_files; j++) {
            ep2 = (DOS_DENTRY_T *) get_dos_name_entry_in_dir(p_fs, p_dir, j, &dentry2, NULL);
            if (ep2 == NULL) continue;

            type = p_fs->get_entry_type((DENTRY_T *) ep2);
            if ((type != TYPE_FILE) && (type != TYPE_DIR)) continue;
                
            if (!nls_dosname_cmp(p_fs, ep->name, ep2->name)) {
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, dentry);
                PRINT("[fsck] Invalid dir entry: (%u,%d)\r\n", p_dir->dir, dentry2);
                PRINT("[fsck] Duplicated DOS names\r\n");
                
                if (p_fs->auto_recovery) {
                    MEMCPY(dos_name.name, ep->name, DOS_NAME_LENGTH);
                
                    ret = fat_generate_dos_name(p_fs, p_dir, &dos_name);
                    if (ret) {
                        buf_unlock(p_fs, sector);
                        return(FFS_ERROR);
                    }
                    PRINT("[fsck] Successfully recovered\r\n");
                    MEMCPY(ep->name, dos_name.name, DOS_NAME_LENGTH);
                    buf_modify(p_fs, sector);
                    
                    chksum = calc_checksum_1byte((void *) ep->name, DOS_NAME_LENGTH, 0);
                    
                    for (k = i-1; k >= 0; k--) {
                        ext_ep = (EXT_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, k, &sector2);
                        if (p_fs->get_entry_type((DENTRY_T *) ext_ep) == TYPE_EXTEND) {
                            ext_ep->checksum = chksum;
                            buf_modify(p_fs, sector2);
                            if (ext_ep->order > 0x40) break;
                        }
                        else {
                            break;
                        }
                    }
                    
                    break;
                }
                else {
                    err = FFS_ERROR;
                }
            }
        }
        buf_unlock(p_fs, sector);
    }
    
    return(err);
} /* end of exfat_check_dup_files */

INT32 fat_check_PBR(FS_STRUCT_T *p_fs, PBR_SECTOR_T *p_pbr)
{
    UINT8 *buf;
    PBR_SECTOR_T *p_backup;

    /* check signature */
    if (GET16_A(p_pbr->signature) != PBR_SIGNATURE) {
        PRINT("[fsck] Invalid PBR signature\r\n");
        
        if (p_fs->auto_recovery) {
            /* read BACKUP PBR sector */
            buf = tmp_buf + p_fs->p_dev->sector_size;
            sector_read(p_fs, p_fs->PBR_sector+6, buf);

            p_backup = (PBR_SECTOR_T *) buf;

            if (GET16_A(p_backup->signature) == PBR_SIGNATURE) {
                PRINT("[fsck] Successfully recovered\r\n");
                MEMCPY((SINT8 *) p_pbr, buf, p_fs->p_dev->sector_size);
                sector_write(p_fs, p_fs->PBR_sector, buf);
                return(FFS_SUCCESS);
            }
            else {
                PRINT("[fsck] Cannot be recovered\r\n");
                return(FFS_FORMATERR);
            }
        }
        else {
            return(FFS_FORMATERR);
        }
    }
        
    return(FFS_SUCCESS);
    
} /* end of fat_check_PBR */

INT32 exfat_check_PBR(FS_STRUCT_T *p_fs, PBR_SECTOR_T *p_pbr)
{
    INT32 i, err = FFS_SUCCESS;
    UINT32 chksum, entry_chksum;
    UINT8 *buf, *buf2;
    PBR_SECTOR_T *p_backup;

    /* check signature */
    if (GET16_A(p_pbr->signature) != PBR_SIGNATURE) {
        PRINT("[fsck] Invalid PBR signature\r\n");
        err = FFS_FORMATERR;
    }
    
    /* check checksum validity */
    if (!err) {
        buf = tmp_buf + p_fs->p_dev->sector_size;
        sector_read(p_fs, p_fs->PBR_sector+11, buf);
        
        entry_chksum = GET32_A(buf);
        for (i = 4; i < p_fs->p_dev->sector_size; i += 4) {
            if (entry_chksum != GET32_A(buf+i)) {
                PRINT("[fsck] Invalid PBR checksum\r\n");
                err = FFS_FORMATERR;
                break;
            }
        }
    }
        
    /* check checksum correctness */
    if (!err) {
        chksum = calc_checksum_4byte((void *) p_pbr, p_fs->p_dev->sector_size, 0, CS_PBR_SECTOR);
    
        for (i = 1; i < 11; i++) {
            sector_read(p_fs, p_fs->PBR_sector+i, buf);
            chksum = calc_checksum_4byte((void *) buf, p_fs->p_dev->sector_size, chksum, CS_DEFAULT);
        }
        
        if (chksum != entry_chksum) {
            PRINT("[fsck] Wrong PBR checksum\r\n");
            err = FFS_FORMATERR;
        }
    }
    
    if ((err) && (p_fs->auto_recovery)) {
        buf = tmp_buf + p_fs->p_dev->sector_size;
        sector_read(p_fs, p_fs->PBR_sector+12, buf);
        
        p_backup = (PBR_SECTOR_T *) buf;
        
        if (GET16_A(p_backup->signature) == PBR_SIGNATURE) {
            buf2 = buf + p_fs->p_dev->sector_size;
            sector_read(p_fs, p_fs->PBR_sector+23, buf2);
            
            entry_chksum = GET32_A(buf2);
            for (i = 4; i < p_fs->p_dev->sector_size; i += 4) {
                if (entry_chksum != GET32_A(buf2+i)) break;
            }
            
            if (i >= p_fs->p_dev->sector_size) {
                chksum = calc_checksum_4byte((void *) p_backup, p_fs->p_dev->sector_size, 0, CS_PBR_SECTOR);
            
                for (i = 13; i < 23; i++) {
                    sector_read(p_fs, p_fs->PBR_sector+i, buf2);
                    chksum = calc_checksum_4byte((void *) buf2, p_fs->p_dev->sector_size, chksum, CS_DEFAULT);
                }
                
                if (chksum == entry_chksum) {
                    PRINT("[fsck] Successfully recovered\r\n");
                    MEMCPY((SINT8 *) p_pbr, buf, p_fs->p_dev->sector_size);
                    sector_write(p_fs, p_fs->PBR_sector, buf);
                    for (i = 1; i < 12; i++) {
                        sector_read(p_fs, p_fs->PBR_sector+12+i, buf2);
                        sector_write(p_fs, p_fs->PBR_sector+i, buf2);
                    }
                    p_fs->vol_flag = VOL_DIRTY;
                    err = FFS_SUCCESS;
                }
            }
        }
    }

    if ((err) && (p_fs->auto_recovery)) {
        PRINT("[fsck] Cannot be recovered\r\n");
    }
    
    return(err);

} /* end of exfat_check_PBR */

INT32 count_dos_name_entries(FS_STRUCT_T *p_fs, CHAIN_T *p_dir)
{
    INT32 i, count = 0;
    INT32 dentries_per_clu;
    UINT32 type;
    CHAIN_T clu;
    DENTRY_T *ep;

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
            ep = get_entry_in_dir(p_fs, &clu, i, NULL);
            type = p_fs->get_entry_type(ep);

            if (type == TYPE_UNUSED)
                return(count);
            if (!(type & TYPE_CRITICAL_PRI) && !(type & TYPE_BENIGN_PRI))
                continue;
                    
            count++;
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
            
        if (clu.flags == 0x03) {
            if ((--clu.size) > 0) clu.dir++;
            else clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = FAT_read(p_fs, clu.dir);
        }
    }
    
    return(count);
} /* end of count_dos_name_entries */

DENTRY_T *get_dos_name_entry_in_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 count, INT32 *entry, UINT32 *sector)
{
    INT32 i, dentry = 0, short_count = 0;
    INT32 dentries_per_clu;
    UINT32 type;
    CHAIN_T clu;
    DENTRY_T *ep;

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
    	dentries_per_clu = p_fs->dentries_per_clu;
    	
    clu.dir = p_dir->dir;
    clu.size = p_dir->size;
    clu.flags = p_dir->flags;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < dentries_per_clu; i++, dentry++) {
            ep = get_entry_in_dir(p_fs, &clu, i, sector);
            type = p_fs->get_entry_type(ep);

            if (type == TYPE_UNUSED)
                break;
            if (!(type & TYPE_CRITICAL_PRI) && !(type & TYPE_BENIGN_PRI))
                continue;
                    
            if (short_count == count) {
                if (entry != NULL) *entry = dentry;
                return(ep);
            }
            short_count++;
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
        
        if (clu.flags == 0x03) {
            if ((--clu.size) > 0) clu.dir++;
            else clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = FAT_read(p_fs, clu.dir);
        }
    }

    if (entry != NULL) *entry = -1;
    return(NULL);
} /* end of get_dos_name_entry_in_dir */

BOOLEAN is_FAT_range_OK(FS_STRUCT_T *p_fs, UINT32 clu)
{
    if ((clu >= 2) && (clu < p_fs->num_clusters)) return(TRUE);
    return(FALSE);
} /* end of is_FAT_range_OK */

/*
 *  Cluster Management Functions
 */

void clear_cluster(FS_STRUCT_T *p_fs, UINT32 clu)
{
    INT32 i, j, n;
    UINT32 s;
    UINT8 *buf;
    
    buf = tmp_buf;
    MEMSET(buf, 0x0, p_fs->p_dev->block_size << p_fs->p_dev->sector_size_bits);

    if (clu == CLUSTER_32(0)) { /* FAT16 root_dir */
        s = p_fs->root_start_sector;
        n = p_fs->data_start_sector - s;
    }
    else {
        s = START_SECTOR(clu);
        n = 1 << p_fs->sectors_per_clu_bits; 	
    }    
    
    i = p_fs->p_dev->block_size - (s & (p_fs->p_dev->block_size - 1));

    while (i < n) {
        for (j = 0; j < i; j++) buf_release(p_fs, s + j);
        multi_sector_write(p_fs, s, buf, i);
        s += i;
        n -= i;
        i = p_fs->p_dev->block_size;
    }
    
    for (j = 0; j < n; j++) buf_release(p_fs, s + j);
    multi_sector_write(p_fs, s, buf, n);
} /* end of clear_cluster */

INT32 fat_alloc_cluster(FS_STRUCT_T *p_fs, INT32 num_alloc, CHAIN_T *p_chain)
{
    INT32 num_clusters = 0;
    UINT32 i, new_clu, last_clu;

    if ((new_clu = p_chain->dir) == CLUSTER_32(~0)) new_clu = p_fs->clu_srch_ptr;
    else if (new_clu >= p_fs->num_clusters) new_clu = 2;
        
    p_chain->dir = CLUSTER_32(~0);
    
    for (i = 2; i < p_fs->num_clusters; i++) {
        if (FAT_read(p_fs, new_clu) == CLUSTER_32(0)) {
            FAT_write(p_fs, new_clu, CLUSTER_32(~0));
            num_clusters++;
            
            if (p_chain->dir == CLUSTER_32(~0))
                p_chain->dir = new_clu;
            else
                FAT_write(p_fs, last_clu, new_clu);
            
            last_clu = new_clu;

            if ((--num_alloc) == 0) {
                p_fs->clu_srch_ptr = new_clu;
                if (p_fs->used_clusters != (UINT32) ~0) 
                    p_fs->used_clusters += num_clusters;                

                return(num_clusters);
            }
        }
        if ((++new_clu) >= p_fs->num_clusters)
            new_clu = 2;
    }

    p_fs->clu_srch_ptr = new_clu;
    if (p_fs->used_clusters != (UINT32) ~0) 
        p_fs->used_clusters += num_clusters;                

    return(num_clusters);
} /* end of fat_alloc_cluster */

INT32 exfat_alloc_cluster(FS_STRUCT_T *p_fs, INT32 num_alloc, CHAIN_T *p_chain)
{
    INT32 num_clusters = 0;
    UINT32 i, new_clu, last_clu;

    if ((new_clu = p_chain->dir) == CLUSTER_32(~0)) {
        new_clu = p_fs->clu_srch_ptr;
        for (i = 2; i < p_fs->num_clusters; i++) {
            if (Bitmap_test(p_fs->vol_amap, new_clu-2) == 0) 
                break;
            if ((++new_clu) >= p_fs->num_clusters)
                new_clu = 2;
        }
        if (i >= p_fs->num_clusters) return(0); 
    }
    else if (new_clu >= p_fs->num_clusters) {
        new_clu = 2;
        p_chain->flags = 0x01;
    }

    p_chain->dir = CLUSTER_32(~0);

    for (i = 2; i < p_fs->num_clusters; i++) {
        if (Bitmap_test(p_fs->vol_amap, new_clu-2) == 0) {
            Bitmap_set(p_fs->vol_amap, new_clu-2);
            Bitmap_set(p_fs->map_flag, (new_clu-2) >> (p_fs->p_dev->sector_size_bits+3));

            if (p_chain->flags == 0x01) FAT_write(p_fs, new_clu, CLUSTER_32(~0));
            num_clusters++;
            
            if (p_chain->dir == CLUSTER_32(~0)) {
                p_chain->dir = new_clu;
            }
            else {
                if (p_chain->flags == 0x01) FAT_write(p_fs, last_clu, new_clu);
            }
            
            last_clu = new_clu;

            if ((--num_alloc) == 0) {
                p_fs->clu_srch_ptr = new_clu;
                if (p_fs->used_clusters != (UINT32) ~0) 
                    p_fs->used_clusters += num_clusters;

                p_chain->size += num_clusters;
                return(num_clusters);
            }
        }
        else {
            if (p_chain->flags == 0x03) {
                exfat_chain_cont_cluster(p_fs, p_chain->dir, num_clusters);
                p_chain->flags = 0x01;
            }
        }
        
        if ((++new_clu) >= p_fs->num_clusters) {
            new_clu = 2;

            if (p_chain->flags == 0x03) {
                exfat_chain_cont_cluster(p_fs, p_chain->dir, num_clusters);
                p_chain->flags = 0x01;
            }
        }
    }

    p_fs->clu_srch_ptr = new_clu;
    if (p_fs->used_clusters != (UINT32) ~0) 
        p_fs->used_clusters += num_clusters;

    p_chain->size += num_clusters;  
    return(num_clusters);
} /* end of exfat_alloc_cluster */

void fat_free_cluster(FS_STRUCT_T *p_fs, CHAIN_T *p_chain)
{
    INT32 num_clusters = 0;
    UINT32 clu, prev;

    if ((p_chain->dir == CLUSTER_32(0)) || (p_chain->dir == CLUSTER_32(~0))) 
        return;

    clu = p_chain->dir;
    
    do {
        if (p_fs->dev_ejected) break;

        prev = clu;
        clu = FAT_read(p_fs, clu);

        FAT_write(p_fs, prev, CLUSTER_32(0));
        num_clusters++;
            
    } while (clu != CLUSTER_32(~0));
    
    if (p_fs->used_clusters != (UINT32) ~0) 
        p_fs->used_clusters -= num_clusters;
} /* end of fat_free_cluster */

void exfat_free_cluster(FS_STRUCT_T *p_fs, CHAIN_T *p_chain)
{
    INT32 num_clusters = 0;
    UINT32 clu, prev;

    if ((p_chain->dir == CLUSTER_32(0)) || (p_chain->dir == CLUSTER_32(~0))) 
        return;
        
    clu = p_chain->dir;

    if (p_chain->flags == 0x03) {
        prev = clu;
        clu += p_chain->size - 1;
        
        Bitmap_nbits_clear(p_fs->vol_amap, prev-2, p_chain->size);
        
        prev = (prev-2) >> (p_fs->p_dev->sector_size_bits+3);
        clu = (clu-2) >> (p_fs->p_dev->sector_size_bits+3);
        
        Bitmap_nbits_set(p_fs->map_flag, prev, clu-prev+1);
        
        num_clusters = p_chain->size;
    }
    else {
        do {
            if (p_fs->dev_ejected) break;

            prev = clu;
            clu = FAT_read(p_fs, clu);
 
            Bitmap_clear(p_fs->vol_amap, prev-2);
            Bitmap_set(p_fs->map_flag, (prev-2) >> (p_fs->p_dev->sector_size_bits+3));
        
            num_clusters++;                  
        
        } while (clu != CLUSTER_32(~0));
    }

    if (p_fs->used_clusters != (UINT32) ~0) 
        p_fs->used_clusters -= num_clusters;
} /* end of exfat_free_cluster */

UINT32 find_last_cluster(FS_STRUCT_T *p_fs, CHAIN_T *p_chain)
{
    UINT32 clu, next;

    clu = p_chain->dir;
    
    if (p_chain->flags == 0x03) {
        clu += p_chain->size - 1;
    }
    else {
        while ((next = FAT_read(p_fs, clu)) != CLUSTER_32(~0)) {
            if (p_fs->dev_ejected) break;
            clu = next;
        }
    }
    
    return(clu);
} /* end of find_last_cluster */

INT32 count_num_clusters(FS_STRUCT_T *p_fs, CHAIN_T *p_chain)
{
    INT32 count = 0;
    UINT32 i, clu;

    if ((p_chain->dir == CLUSTER_32(0)) || (p_chain->dir == CLUSTER_32(~0)))
        return(0);

    clu = p_chain->dir;
    
    if (p_chain->flags == 0x03) {
        count = p_chain->size;
    }
    else {
        for (i = 2; i < p_fs->num_clusters; i++) { 
            count++;
            if ((clu = FAT_read(p_fs, clu)) == CLUSTER_32(~0)) break;
        }
    }
    return(count);
} /* end of count_num_clusters */

INT32 fat_count_used_clusters(FS_STRUCT_T *p_fs)
{
    INT32 count = 0;
    UINT32 i;

    for (i = 2; i < p_fs->num_clusters; i++) {
        if (FAT_read(p_fs, i) != CLUSTER_32(0)) 
            count++;
    }
    
    return(count);
} /* end of fat_count_used_clusters */

INT32 exfat_count_used_clusters(FS_STRUCT_T *p_fs)
{
    INT32 count = 0;
    UINT32 i;

    for (i = 2; i < p_fs->num_clusters; i++) {
        if (Bitmap_test(p_fs->vol_amap, i-2) == 1) 
            count++;
    }
    
    return(count);
} /* end of exfat_count_used_clusters */

void exfat_chain_cont_cluster(FS_STRUCT_T *p_fs, UINT32 chain, INT32 len)
{
    if (len == 0) return;

    while (len > 1) {
        FAT_write(p_fs, chain, chain+1);
        chain++;
        len--;
    }    
    FAT_write(p_fs, chain, CLUSTER_32(~0));
} /* end of exfat_chain_cont_cluster */

/*
 *  Allocation Bitmap Management Functions
 */

INT32 make_alloc_bitmap(FS_STRUCT_T *p_fs)
{
    INT32 ret, num_alloc, num_sectors;
    UINT32 map_flag_size;
    CHAIN_T clu;
    
    p_fs->map_size = ((p_fs->num_clusters-3) >> 3) + 1;
    
    num_sectors = ((p_fs->map_size-1) >> p_fs->p_dev->sector_size_bits) + 1;
    map_flag_size = ((num_sectors-1) >> 3) + 1;
    
    p_fs->vol_amap = (UINT8 *) MALLOC(num_sectors << p_fs->p_dev->sector_size_bits);
    p_fs->map_flag = (UINT8 *) MALLOC(map_flag_size);

    if ((p_fs->vol_amap == NULL) || (p_fs->map_flag == NULL)) {
        free_alloc_bitmap(p_fs);
        return(FFS_MEMORYERR);
    }

    Bitmap_clear_all(p_fs->vol_amap, p_fs->map_size);
    Bitmap_set_all(p_fs->map_flag, map_flag_size);

    /* (1) allocate a chain of clusters */
    num_alloc = ((p_fs->map_size-1) >> p_fs->cluster_size_bits) + 1;
    clu.dir = CLUSTER_32(~0);
    clu.flags = 0x01;
    
    ret = exfat_alloc_cluster(p_fs, num_alloc, &clu);
    if (ret < num_alloc) {
        free_alloc_bitmap(p_fs);
        return(FFS_FULL);
    }

    p_fs->map_clu = clu.dir;
    
    return(FFS_SUCCESS);
} /* end of make_alloc_bitmap */

INT32 load_alloc_bitmap(FS_STRUCT_T *p_fs)
{
    INT32 i, num_sectors;
    UINT32 type, map_flag_size;
    CHAIN_T clu;
    BMAP_DENTRY_T *ep;

    clu.dir = p_fs->root_dir;
    clu.flags = 0x01;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < p_fs->dentries_per_clu; i++) {
            ep = (BMAP_DENTRY_T *) get_entry_in_dir(p_fs, &clu, i, NULL);
            type = p_fs->get_entry_type((DENTRY_T *) ep);

            if (type == TYPE_UNUSED)
                break;
            if (type != TYPE_BITMAP)
                continue;
            
            if (ep->flags == 0x0) {
                p_fs->map_clu  = GET32_A(ep->start_clu);
                p_fs->map_size = (UINT32) GET64_A(ep->size);

                num_sectors = ((p_fs->map_size-1) >> p_fs->p_dev->sector_size_bits) + 1;
                map_flag_size = ((num_sectors-1) >> 3) + 1;
                                
                p_fs->vol_amap = (UINT8 *) MALLOC(num_sectors << p_fs->p_dev->sector_size_bits);
                p_fs->map_flag = (UINT8 *) MALLOC(map_flag_size);
 
                if ((p_fs->vol_amap == NULL) || (p_fs->map_flag == NULL)) {
                    free_alloc_bitmap(p_fs);
                    return(FFS_MEMORYERR);
                }

                multi_sector_read(p_fs, START_SECTOR(p_fs->map_clu), p_fs->vol_amap, num_sectors);
                Bitmap_clear_all(p_fs->map_flag, map_flag_size);
                return(FFS_SUCCESS);
            }
        }
        
        clu.dir = FAT_read(p_fs, clu.dir);
    }
    
    return(FFS_FORMATERR);    
} /* end of load_alloc_bitmap */

void free_alloc_bitmap(FS_STRUCT_T *p_fs)
{
    FREE(p_fs->vol_amap);
    p_fs->vol_amap = NULL;
    
    FREE(p_fs->map_flag);
    p_fs->map_flag = NULL;
} /* end of free_alloc_bitmap */

void sync_alloc_bitmap(FS_STRUCT_T *p_fs)
{
    INT32 i, n, num_sectors;
    UINT32 sec, map_flag_size;
    UINT8 *buf;

    if (p_fs->vol_amap == NULL) return;
        
    num_sectors = ((p_fs->map_size-1) >> p_fs->p_dev->sector_size_bits) + 1;
    map_flag_size = ((num_sectors-1) >> 3) + 1;
    
    sec = START_SECTOR(p_fs->map_clu);
    buf = p_fs->vol_amap;
    n = 0;
    
    for (i = 0; i < num_sectors; i++) {
        if (Bitmap_test(p_fs->map_flag, i) == 1) {
            Bitmap_clear(p_fs->map_flag, i);
            n++;
        }
        else {
            if (n > 0) {
                multi_sector_write(p_fs, sec, buf, n);
            
                sec += n;
                buf += n << p_fs->p_dev->sector_size_bits;
                n = 0;
            }
            sec++;
            buf += p_fs->p_dev->sector_size;
        }
    }
    
    if (n > 0) multi_sector_write(p_fs, sec, buf, n);
} /* end of sync_alloc_bitmap */

INT32 check_alloc_bitmap(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry)
{
    INT32 offset, ret;
    UINT32 sector;
    UINT64 size;
    CHAIN_T clu;
    BMAP_DENTRY_T *ep;

    find_location(p_fs, p_dir, entry, &sector, &offset);
    ep = (BMAP_DENTRY_T *) get_entry_with_sector(p_fs, sector, offset);

    clu.dir = GET32_A(ep->start_clu);
    clu.flags = 0x03;
    
    if ((size = GET64_A(ep->size)) == 0) clu.size = 0;
    else clu.size = (INT32)((size-1) >> p_fs->cluster_size_bits) + 1;
        
    /* check invalid FAT chain */
    ret = exfat_check_FAT_chain(p_fs, p_dir, entry, &clu, NULL);
    if (ret) return(FFS_ERROR);

    return(FFS_SUCCESS);
}

/*
 *  Upcase Table Management Functions
 */

INT32 make_upcase_table(FS_STRUCT_T *p_fs)
{
    INT32 ret, num_alloc, num_sectors;
    CHAIN_T clu;

    p_fs->tbl_size = NUM_UPCASE << 1;
    
    /* (1) allocate a chain of clusters */
    num_alloc = ((p_fs->tbl_size-1) >> p_fs->cluster_size_bits) + 1;
    clu.dir = CLUSTER_32(~0);
    clu.flags = 0x01;

    ret = exfat_alloc_cluster(p_fs, num_alloc, &clu);
    if (ret < num_alloc) return(FFS_FULL);

    p_fs->tbl_clu = clu.dir;
        
    num_sectors = ((p_fs->tbl_size-1) >> p_fs->p_dev->sector_size_bits) + 1;  
    multi_sector_write(p_fs, START_SECTOR(p_fs->tbl_clu), uni_upcase, num_sectors);
    
    return(FFS_SUCCESS);
}

INT32 load_upcase_table(FS_STRUCT_T *p_fs)
{
    INT32 i, j, num_sectors;
    UINT32 sector, s, s_min, s_max, d;
    UINT16 uni, k;
    UINT8 type, *buf;
    CHAIN_T clu;
    CASE_DENTRY_T *ep;

    p_fs->vol_utbl = (UINT8 *) MALLOC(0x20000); // 0x0000 ~ 0xFFFF
    if (p_fs->vol_utbl == NULL) return(FFS_MEMORYERR);

    if (p_fs->vol_type == EXFAT) {
        clu.dir = p_fs->root_dir;
        clu.flags = 0x01;
    
        while (clu.dir != CLUSTER_32(~0)) {
            if (p_fs->dev_ejected) break;

            for (i = 0; i < p_fs->dentries_per_clu; i++) {
                ep = (CASE_DENTRY_T *) get_entry_in_dir(p_fs, &clu, i, NULL);
                type = p_fs->get_entry_type((DENTRY_T *) ep);

                if (type == TYPE_UNUSED)
                    break;
                if (type != TYPE_UPCASE)
                    continue;

                p_fs->tbl_clu  = GET32_A(ep->start_clu);
                p_fs->tbl_size = (UINT32) GET64_A(ep->size);

                sector = START_SECTOR(p_fs->tbl_clu);
                num_sectors = ((p_fs->tbl_size-1) >> p_fs->p_dev->sector_size_bits) + 1;

                /* read & interpret */
                buf = tmp_buf;
                uni = 0; d = 0;
                s_min = p_fs->tbl_size;

                for (j = 0; j < num_sectors; j += p_fs->p_dev->block_size) {
                    if ((num_sectors-j) <= p_fs->p_dev->block_size) {
                        multi_sector_read(p_fs, sector+j, buf, num_sectors-j);
                        s_max = s_min;
                    }
                    else {
                        multi_sector_read(p_fs, sector+j, buf, p_fs->p_dev->block_size);
                        s_max = p_fs->p_dev->block_size << p_fs->p_dev->sector_size_bits; 
                    }
                    
                    for (s = 0; s < s_max; s += 2) {
                        if (uni == 0xFFFF) {
                            uni = GET16(buf+s); d -= 2;
                            for (k = 0; k < uni; k++) {
                                SET16(p_fs->vol_utbl+d, d >> 1); d += 2;
                                if (d >= 0x20000) return(FFS_SUCCESS);
                            }
                        }
                        else {
                            uni = GET16(buf+s);
                            SET16(p_fs->vol_utbl+d, uni); d += 2;
                            if (d >= 0x20000) return(FFS_SUCCESS);
                        }
                    }
                    s_min -= s; 
                }
                break; /* upcase table error */
            }
        
            clu.dir = FAT_read(p_fs, clu.dir);
        }
    }
    
    /* load default upcase table */
    uni = 0; d = 0;
    for (s = 0; s < (NUM_UPCASE<<1); s += 2) {
        if (uni == 0xFFFF) {
            uni = GET16(uni_upcase+s); d -= 2;
            for (k = 0; k < uni; k++) {
                SET16(p_fs->vol_utbl+d, d >> 1); d += 2;
                if (d >= 0x20000) return(FFS_SUCCESS);
            }
        }
        else {
            uni = GET16(uni_upcase+s);
            SET16(p_fs->vol_utbl+d, uni); d += 2;
            if (d >= 0x20000) return(FFS_SUCCESS);
        }
    }
    
    return(FFS_ERROR);    
} /* end of load_upcase_table */

void free_upcase_table(FS_STRUCT_T *p_fs)
{
    FREE(p_fs->vol_utbl);
    p_fs->vol_utbl = NULL;
} /* end of free_upcase_table */

INT32 check_upcase_table(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry)
{
    INT32 offset, ret;
    UINT32 sector;
    UINT64 size;
    CHAIN_T clu;
    CASE_DENTRY_T *ep;

    find_location(p_fs, p_dir, entry, &sector, &offset);
    ep = (CASE_DENTRY_T *) get_entry_with_sector(p_fs, sector, offset);

    clu.dir = GET32_A(ep->start_clu);
    clu.flags = 0x03;
    
    if ((size = GET64_A(ep->size)) == 0) clu.size = 0;
    else clu.size = (INT32)((size-1) >> p_fs->cluster_size_bits) + 1;

    /* check invalid FAT chain */
    ret = exfat_check_FAT_chain(p_fs, p_dir, entry, &clu, NULL);
    if (ret) return(FFS_ERROR);

    return(FFS_SUCCESS);    
}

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

void fat_set_entry_clu0(DENTRY_T *p_entry, UINT32 start_clu)
{
    DOS_DENTRY_T *ep = (DOS_DENTRY_T *) p_entry;
    SET16_A(ep->start_clu_lo, CLUSTER_16(start_clu));
    SET16_A(ep->start_clu_hi, CLUSTER_16(start_clu >> 16));
} /* end of fat_set_entry_clu0 */

void exfat_set_entry_clu0(DENTRY_T *p_entry, UINT32 start_clu)
{
    STRM_DENTRY_T *ep = (STRM_DENTRY_T *) p_entry;
    SET32_A(ep->start_clu, start_clu);    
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
    UINT16 t, d;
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
    UINT16 t, d;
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

void fat_init_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT32 type,
                        UINT32 start_clu, UINT64 size)
{
    UINT32 sector;
    DOS_DENTRY_T *dos_ep;
   
    dos_ep = (DOS_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry, &sector);
    init_dos_entry(dos_ep, type, start_clu);
    buf_modify(p_fs, sector);
} /* end of fat_init_dir_entry */

void exfat_init_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT32 type,
                        UINT32 start_clu, UINT64 size)
{
    UINT32 sector;
    UINT8 flags;
    FILE_DENTRY_T *file_ep;
    STRM_DENTRY_T *strm_ep;

    flags = (type == TYPE_FILE)? 0x01: 0x03;
        
    file_ep = (FILE_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry, &sector);
    init_file_entry(file_ep, type);
    buf_modify(p_fs, sector);

    strm_ep = (STRM_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry+1, &sector);
    init_strm_entry(strm_ep, flags, start_clu, size);
    buf_modify(p_fs, sector);
} /* end of exfat_init_dir_entry */

void fat_init_ext_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 num_entries,
                        UNI_NAME_T *p_uniname, DOS_NAME_T *p_dosname)
{
    INT32 i;
    UINT32 sector;
    UINT8 chksum;
    UINT16 *uniname = p_uniname->name;
    DOS_DENTRY_T *dos_ep;
    EXT_DENTRY_T *ext_ep;
   
    dos_ep = (DOS_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry, &sector);
    dos_ep->lcase = p_dosname->name_case;
    MEMCPY(dos_ep->name, p_dosname->name, DOS_NAME_LENGTH);
    buf_modify(p_fs, sector);

    if ((--num_entries) > 0) {
        chksum = calc_checksum_1byte((void *) dos_ep->name, DOS_NAME_LENGTH, 0);
    
        for (i = 1; i < num_entries; i++) {
            ext_ep = (EXT_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry-i, &sector);
            init_ext_entry(ext_ep, i, chksum, uniname);
            buf_modify(p_fs, sector);
            uniname += 13;
        }
    
        ext_ep = (EXT_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry-i, &sector);
        init_ext_entry(ext_ep, i+0x40, chksum, uniname);
        buf_modify(p_fs, sector);
    }
} /* end of fat_init_ext_entry */

void exfat_init_ext_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 num_entries,
                        UNI_NAME_T *p_uniname, DOS_NAME_T *p_dosname)
{
    INT32 i;
    UINT32 sector;
    UINT16 *uniname = p_uniname->name;
    FILE_DENTRY_T *file_ep;
    STRM_DENTRY_T *strm_ep;
    NAME_DENTRY_T *name_ep;

    file_ep = (FILE_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry, &sector);
    file_ep->num_ext = (UINT8)(num_entries - 1);
    buf_modify(p_fs, sector);
   
    strm_ep = (STRM_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry+1, &sector);
    strm_ep->name_len = p_uniname->name_len;
    SET16_A(strm_ep->name_hash, p_uniname->name_hash);
    buf_modify(p_fs, sector);

    for (i = 2; i < num_entries; i++) {
        name_ep = (NAME_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry+i, &sector);
        init_name_entry(name_ep, uniname);
        buf_modify(p_fs, sector);
        uniname += 15;
    }
    
    update_dir_checksum(p_fs, p_dir, entry);
} /* end of exfat_init_ext_entry */

void init_dos_entry(DOS_DENTRY_T *ep, UINT32 type, UINT32 start_clu)
{
    TIMESTAMP_T tm, *tp;
    
    fat_set_entry_type((DENTRY_T *) ep, type);
    SET16_A(ep->start_clu_lo, CLUSTER_16(start_clu));
    SET16_A(ep->start_clu_hi, CLUSTER_16(start_clu >> 16));
    SET32_A(ep->size, 0);    
    
    tp = tm_current(&tm);
    fat_set_entry_time((DENTRY_T *) ep, tp, TM_CREATE);
    fat_set_entry_time((DENTRY_T *) ep, tp, TM_MODIFY);
    SET16_A(ep->access_date, 0);
    ep->create_time_ms = 0;
} /* end of init_dos_entry */

void init_ext_entry(EXT_DENTRY_T *ep, INT32 order, UINT8 chksum, UINT16 *uniname)
{
    INT32 i;
    UINT8 end = FALSE;

    fat_set_entry_type((DENTRY_T *) ep, TYPE_EXTEND);
    ep->order = (UINT8) order;
    ep->sysid = 0;
    ep->checksum = chksum;
    SET16_A(ep->start_clu, 0);

    for (i = 0; i < 10; i++, i++) {
        if (!end) {
            SET16(ep->unicode_0_4+i, *uniname);
            if (*uniname == 0x0) end = TRUE;
            else uniname++;
        }
        else {
            SET16(ep->unicode_0_4+i, 0xFFFF);
        }
    }

    for (i = 0; i < 12; i++, i++) {
        if (!end) {
            SET16_A(ep->unicode_5_10+i, *uniname);
            if (*uniname == 0x0) end = TRUE;
            else uniname++;
        }
        else {
            SET16_A(ep->unicode_5_10+i, 0xFFFF);
        }
    }

    for (i = 0; i < 4; i++, i++) {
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

void init_file_entry(FILE_DENTRY_T *ep, UINT32 type)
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

void init_strm_entry(STRM_DENTRY_T *ep, UINT8 flags, UINT32 start_clu, UINT64 size)
{
    exfat_set_entry_type((DENTRY_T *) ep, TYPE_STREAM);
    ep->flags = flags;
    SET32_A(ep->start_clu, start_clu);    
    SET64_A(ep->valid_size, size);    
    SET64_A(ep->size, size);
} /* end of init_strm_entry */

void init_name_entry(NAME_DENTRY_T *ep, UINT16 *uniname)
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

void fat_delete_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 order, INT32 num_entries)
{
    INT32 i;
    UINT32 sector;
    DENTRY_T *ep;

    for (i = num_entries-1; i >= order; i--) {
        ep = get_entry_in_dir(p_fs, p_dir, entry-i, &sector);
        p_fs->set_entry_type(ep, TYPE_DELETED);        
        buf_modify(p_fs, sector);
    }
} /* end of fat_delete_dir_entry */

void exfat_delete_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 order, INT32 num_entries)
{
    INT32 i;
    UINT32 sector;
    DENTRY_T *ep;

    for (i = order; i < num_entries; i++) {
        ep = get_entry_in_dir(p_fs, p_dir, entry+i, &sector);
        p_fs->set_entry_type(ep, TYPE_DELETED);        
        buf_modify(p_fs, sector);
    }
} /* end of exfat_delete_dir_entry */

void update_dir_checksum(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry)
{
    INT32 i, num_entries;
    UINT32 sector;
    UINT16 chksum;
    FILE_DENTRY_T *file_ep;
    DENTRY_T *ep;
    
    file_ep = (FILE_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry, &sector);
    buf_lock(p_fs, sector);
    
    num_entries = (INT32) file_ep->num_ext + 1;
    chksum = calc_checksum_2byte((void *) file_ep, DENTRY_SIZE, 0, CS_DIR_ENTRY);
    
    for (i = 1; i < num_entries; i++) {
        ep = get_entry_in_dir(p_fs, p_dir, entry+i, NULL);
        chksum = calc_checksum_2byte((void *) ep, DENTRY_SIZE, chksum, CS_DEFAULT);
    }

    SET16_A(file_ep->checksum, chksum);
    buf_modify(p_fs, sector);
    buf_unlock(p_fs, sector);
} /* end of update_dir_checksum */

void find_location(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT32 *sector, INT32 *offset)
{
    INT32 off, clu_offset;
    UINT32 clu;

    off = entry << DENTRY_SIZE_BITS;

    if (p_dir->dir == CLUSTER_32(0)) { /* FAT16 root_dir */
        *offset = off & p_fs->p_dev->sector_size_mask;
        *sector = off >> p_fs->p_dev->sector_size_bits;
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
                clu = FAT_read(p_fs, clu);
                clu_offset--;
            }
        }

        off &= (1 << p_fs->cluster_size_bits) - 1;      /* byte offset in cluster */

        *offset = off & p_fs->p_dev->sector_size_mask;  /* byte offset in sector    */
        *sector = off >> p_fs->p_dev->sector_size_bits; /* sector offset in cluster */
        *sector += START_SECTOR(clu);
    }
} /* end of find_location */

DENTRY_T *get_entry_with_sector(FS_STRUCT_T *p_fs, UINT32 sector, INT32 offset)
{
    UINT8 *buf;

    buf = buf_getblk(p_fs, sector);
    return((DENTRY_T *)(buf + offset));
} /* end of get_entry_with_sector */

DENTRY_T *get_entry_in_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT32 *sector)
{
    INT32 off;
    UINT32 sec;
    UINT8 *buf;

    find_location(p_fs, p_dir, entry, &sec, &off);
    buf = buf_getblk(p_fs, sec);
    
    if (sector != NULL) *sector = sec;
    return((DENTRY_T *)(buf + off));
} /* end of get_entry_in_dir */

/* search EMPTY CONTINUOUS "num_entries" entries */
INT32 search_deleted_or_unused_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 num_entries)
{
    INT32 i, dentry = 0, num_empty = 0;
    INT32 dentries_per_clu;
    UINT32 type;
    CHAIN_T clu;
    DENTRY_T *ep;

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
        dentries_per_clu = p_fs->dentries_per_clu;
    
    clu.dir = p_dir->dir;
    clu.size = p_dir->size;
    clu.flags = p_dir->flags;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < dentries_per_clu; i++, dentry++) {
            ep = get_entry_in_dir(p_fs, &clu, i, NULL);
            type = p_fs->get_entry_type(ep);

            if ((type == TYPE_UNUSED) || (type == TYPE_DELETED))
                num_empty++;
            else 
                num_empty = 0;
               
            if (num_empty >= num_entries) {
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
            clu.dir = FAT_read(p_fs, clu.dir);
        }
    }
    
    return(-1);
} /* end of search_deleted_or_unused_entry */

INT32 find_empty_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 num_entries)
{
    INT32 ret, dentry, par_entry;
    UINT32 last_clu, sector;
    UINT64 size;
    CHAIN_T clu, par_dir;
    DENTRY_T *ep;

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        return(search_deleted_or_unused_entry(p_fs, p_dir, num_entries));

    while ((dentry = search_deleted_or_unused_entry(p_fs, p_dir, num_entries)) < 0) {
        if (p_fs->dev_ejected) break;

        if (p_fs->vol_type == EXFAT) {
            if (p_dir->dir != p_fs->root_dir) {
                par_dir.dir = p_fs->dir_path[p_fs->cur_path_depth-1].dir.dir;
                par_dir.flags = p_fs->dir_path[p_fs->cur_path_depth-1].dir.flags;
                par_entry = p_fs->dir_path[p_fs->cur_path_depth-1].entry;
                
                ep = get_entry_in_dir(p_fs, &par_dir, par_entry+1, &sector);
                size = p_fs->get_entry_size(ep);
            }
        }
        
        last_clu = find_last_cluster(p_fs, p_dir);
        clu.dir = last_clu + 1;
        clu.size = 0;
        clu.flags = p_dir->flags;

        /* (1) allocate a cluster */
        ret = p_fs->alloc_cluster(p_fs, 1, &clu);
        if (ret < 1) return(-1);

        clear_cluster(p_fs, clu.dir);

        /* (2) append to the FAT chain */
        if (clu.flags != p_dir->flags) {
            exfat_chain_cont_cluster(p_fs, p_dir->dir, p_dir->size);
            p_dir->flags = 0x01;
        }
        if (clu.flags == 0x01) FAT_write(p_fs, last_clu, clu.dir);
        
        p_dir->size++;
        
        /* (3) update the directory entry */
        if (p_fs->vol_type == EXFAT) {
            if (p_dir->dir != p_fs->root_dir) {                
                size += 1 << p_fs->cluster_size_bits;
                p_fs->set_entry_size(ep, size);
                p_fs->set_entry_flag(ep, p_dir->flags);
                buf_modify(p_fs, sector);

                update_dir_checksum(p_fs, &par_dir, par_entry);
            }
        }
    }
    
    return(dentry);
} /* end of find_empty_entry */

/* return values of fat_find_dir_entry()
   >= 0 : return dir entiry position with the name in dir
   -1 : (root dir, ".") it is the root dir itself
   -2 : entry with the name does not exist */
INT32 fat_find_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT32 type)
{
    INT32 i, dentry = 0, lossy = FALSE;
    INT32 order, is_feasible_entry = TRUE, has_ext_entry = FALSE;
    INT32 dentries_per_clu;
    UINT32 entry_type;
    UINT16 entry_uniname[14], *uniname, unichar;
    CHAIN_T clu;
    DOS_NAME_T dos_name;
    DENTRY_T *ep;
    DOS_DENTRY_T *dos_ep;
    EXT_DENTRY_T *ext_ep;

    if (p_dir->dir == p_fs->root_dir) {
        if ((!nls_uniname_cmp(p_fs, p_uniname->name, (UINT16 *) UNI_CUR_DIR_NAME)) || 
            (!nls_uniname_cmp(p_fs, p_uniname->name, (UINT16 *) UNI_PAR_DIR_NAME)))
            return(-1); // special case, root directory itself
    }

    nls_uniname_to_dosname(p_fs, &dos_name, p_uniname, &lossy);

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
        dentries_per_clu = p_fs->dentries_per_clu;
        
    clu.dir = p_dir->dir;
    clu.flags = p_dir->flags;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < dentries_per_clu; i++, dentry++) {
            ep = get_entry_in_dir(p_fs, &clu, i, NULL);
            entry_type = p_fs->get_entry_type(ep);

            if ((entry_type == TYPE_FILE) || (entry_type == TYPE_DIR)) {
                if ((type == TYPE_ALL) || (type == entry_type)) {
                    if (is_feasible_entry && has_ext_entry)
                        return(dentry);

                    dos_ep = (DOS_DENTRY_T *) ep;
                    if ((!lossy) && (!nls_dosname_cmp(p_fs, dos_name.name, dos_ep->name))) 
                        return(dentry);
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
                    else { 
                        order = (INT32) ext_ep->order;
                        uniname -= 13;
                        
                        unichar = *(uniname+13);
                        *(uniname+13) = 0x0;
                    }

                    extract_uni_name_from_ext_entry(ext_ep, entry_uniname, order);
   
                    if (nls_uniname_cmp(p_fs, uniname, entry_uniname)) {
                        is_feasible_entry = FALSE;
                    }
                        
                    if (unichar > 0x0) {
                        *(uniname+13) = unichar;
                    }
                }
                has_ext_entry = TRUE;
            }
            else if (entry_type == TYPE_UNUSED) {
                return(-2);
            }
            else {
                is_feasible_entry = TRUE;
                has_ext_entry = FALSE;
            }
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */

        clu.dir = FAT_read(p_fs, clu.dir);
    }
    
    return(-2);
} /* end of fat_find_dir_entry */

/* return values of exfat_find_dir_entry()
   >= 0 : return dir entiry position with the name in dir
   -1 : (root dir, ".") it is the root dir itself
   -2 : entry with the name does not exist */
INT32 exfat_find_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT32 type)
{
    INT32 i, dentry = 0, num_ext_entries;
    INT32 order, is_feasible_entry = FALSE;
    INT32 dentries_per_clu;
    UINT32 entry_type;
    UINT16 entry_uniname[16], *uniname, unichar;
    CHAIN_T clu;
    DENTRY_T *ep;
    FILE_DENTRY_T *file_ep;
    STRM_DENTRY_T *strm_ep;
    NAME_DENTRY_T *name_ep;

    if (p_dir->dir == p_fs->root_dir) {
        if ((!nls_uniname_cmp(p_fs, p_uniname->name, (UINT16 *) UNI_CUR_DIR_NAME)) || 
            (!nls_uniname_cmp(p_fs, p_uniname->name, (UINT16 *) UNI_PAR_DIR_NAME)))
            return(-1); // special case, root directory itself
    }

    if (p_dir->dir == CLUSTER_32(0)) /* FAT16 root_dir */
        dentries_per_clu = p_fs->dentries_in_root;
    else
        dentries_per_clu = p_fs->dentries_per_clu;
        
    clu.dir = p_dir->dir;
    clu.size = p_dir->size;
    clu.flags = p_dir->flags;
    
    while (clu.dir != CLUSTER_32(~0)) {
        if (p_fs->dev_ejected) break;

        for (i = 0; i < dentries_per_clu; i++, dentry++) {
            ep = get_entry_in_dir(p_fs, &clu, i, NULL);
            entry_type = p_fs->get_entry_type(ep);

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
                            
                    if (nls_uniname_cmp(p_fs, uniname, entry_uniname)) {
                        is_feasible_entry = FALSE;
                    }
                    else if (order == num_ext_entries) {
                        return(dentry - (num_ext_entries));
                    }
                        
                    if (unichar > 0x0) {
                        *(uniname+15) = unichar;
                    }
                }
            }
            else if (entry_type == TYPE_UNUSED) {
                return(-2);
            }
            else {
                is_feasible_entry = FALSE;
            }
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
        
        if (clu.flags == 0x03) {
            if ((--clu.size) > 0) clu.dir++;
            else clu.dir = CLUSTER_32(~0);
        }
        else {
            clu.dir = FAT_read(p_fs, clu.dir);
        }
    }
    
    return(-2);
} /* end of exfat_find_dir_entry */

INT32 fat_count_ext_entries(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, DENTRY_T *p_entry)
{
    INT32 count = 0;
    UINT8 chksum;
    DOS_DENTRY_T *dos_ep = (DOS_DENTRY_T *) p_entry;
    EXT_DENTRY_T *ext_ep;

    chksum = calc_checksum_1byte((void *) dos_ep->name, DOS_NAME_LENGTH, 0);
    
    for (entry--; entry >= 0; entry--) {
        ext_ep = (EXT_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry, NULL);
        if ((p_fs->get_entry_type((DENTRY_T *) ext_ep) == TYPE_EXTEND) && 
            (ext_ep->checksum == chksum)) {
            count++;
            if (ext_ep->order > 0x40) return(count);
        }
        else {
            return(count);
        }
    }
    
    return(count);
} /* end of fat_count_ext_entries */

INT32 exfat_count_ext_entries(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, DENTRY_T *p_entry)
{
    INT32 i, count = 0;
    UINT32 type;
    FILE_DENTRY_T *file_ep = (FILE_DENTRY_T *) p_entry;
    DENTRY_T *ext_ep;

    for (i = 0, entry++; i < file_ep->num_ext; i++, entry++) {
        ext_ep = get_entry_in_dir(p_fs, p_dir, entry, NULL);
        type = p_fs->get_entry_type(ext_ep);
        if ((type == TYPE_EXTEND) || (type == TYPE_STREAM)) {
            count++;
        }
        else {
            return(count);
        }
    }
    
    return(count);
} /* end of exfat_count_ext_entries */

BOOLEAN is_dir_empty(FS_STRUCT_T *p_fs, CHAIN_T *p_dir)
{
    INT32 i, count = 0;
    INT32 dentries_per_clu;
    UINT32 type;
    CHAIN_T clu;
    DENTRY_T *ep;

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
            ep = get_entry_in_dir(p_fs, &clu, i, NULL);
            type = p_fs->get_entry_type(ep);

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
            clu.dir = FAT_read(p_fs, clu.dir);
        }
    }
    
    return(TRUE);
} /* end of is_dir_empty */

/*
 *  Name Conversion Functions
 */

/* input  : dir, uni_name
   output : num_of_entry, dos_name(format : aaaaaa~1.bbb) */
INT32 get_num_entries_and_dos_name(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, INT32 *entries, DOS_NAME_T *p_dosname)
{
    INT32 ret, num_entries, lossy = FALSE;
    SINT8 **r;

    num_entries = p_fs->calc_num_entries(p_uniname);
    if (num_entries == 0) return(FFS_INVALIDPATH);
        
    if (p_fs->vol_type != EXFAT) {
        nls_uniname_to_dosname(p_fs, p_dosname, p_uniname, &lossy);
        
        if (lossy) { 
            ret = fat_generate_dos_name(p_fs, p_dir, p_dosname);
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

void get_uni_name_from_dos_entry(FS_STRUCT_T *p_fs, DOS_DENTRY_T *ep, UNI_NAME_T *p_uniname, UINT8 mode)
{
    DOS_NAME_T dos_name;
    
    if (mode == 0x0)
        dos_name.name_case = 0x0;
    else
        dos_name.name_case = ep->lcase;
    
    MEMCPY(dos_name.name, ep->name, DOS_NAME_LENGTH);
    nls_dosname_to_uniname(p_fs, p_uniname, &dos_name);
} /* end of get_uni_name_from_dos_entry */

void fat_get_uni_name_from_ext_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT16 *uniname)
{
    INT32 i;
    EXT_DENTRY_T *ep;

    for (entry--, i = 1; entry >= 0; entry--, i++) {
        ep = (EXT_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry, NULL);
        
        if (p_fs->get_entry_type((DENTRY_T *) ep) == TYPE_EXTEND) {
            extract_uni_name_from_ext_entry(ep, uniname, i);
            if (ep->order > 0x40) return;
        }
        else {
            return;
        }
        
        uniname += 13;
    }
} /* end of fat_get_uni_name_from_ext_entry */

void exfat_get_uni_name_from_ext_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT16 *uniname)
{
    INT32 i;
    FILE_DENTRY_T *file_ep;
    NAME_DENTRY_T *name_ep;

    file_ep = (FILE_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry, NULL);
    
    for (entry+=2, i = 1; i < file_ep->num_ext; entry++, i++) {
        name_ep = (NAME_DENTRY_T *) get_entry_in_dir(p_fs, p_dir, entry, NULL);
        
        if (p_fs->get_entry_type((DENTRY_T *) name_ep) == TYPE_EXTEND) {
            extract_uni_name_from_name_entry(name_ep, uniname, i);
        }
        else {
            return;
        }

        uniname += 15;
    }
} /* end of exfat_get_uni_name_from_ext_entry */

void extract_uni_name_from_ext_entry(EXT_DENTRY_T *ep, UINT16 *uniname, INT32 order)
{
    INT32 i;

    for (i = 0; i < 10; i++, i++) {
        *uniname = GET16(ep->unicode_0_4+i); 
        if (*uniname == 0x0) return;
        uniname++;
    }
        
    if (order < 20) {
        for (i = 0; i < 12; i++, i++) {
            *uniname = GET16_A(ep->unicode_5_10+i); 
            if (*uniname == 0x0) return;
            uniname++;
        }
    }
    else {
        for (i = 0; i < 8; i++, i++) {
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

    for (i = 0; i < 30; i++, i++) {
        *uniname = GET16_A(ep->unicode_0_14+i); 
        if (*uniname == 0x0) return;
        uniname++;
    }

    *uniname = 0x0;
} /* end of extract_uni_name_from_name_entry */

INT32 fat_generate_dos_name(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, DOS_NAME_T *p_dosname)
{
    INT32 i, j, count = 0, count_begin = FALSE;
    INT32 dentries_per_clu;
    UINT32 type;
    UINT8 bmap[128/* 1 ~ 1023 */];
    CHAIN_T clu;
    DOS_DENTRY_T *ep;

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
            ep = (DOS_DENTRY_T *) get_entry_in_dir(p_fs, &clu, i, NULL);
            type = p_fs->get_entry_type((DENTRY_T *) ep);

            if (type == TYPE_UNUSED) 
                break;  
            if ((type != TYPE_FILE) && (type != TYPE_DIR))
                continue;
                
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
        }
        
        if (p_dir->dir == CLUSTER_32(0)) break; /* FAT16 root_dir */
        
        clu.dir = FAT_read(p_fs, clu.dir);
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
    SINT8 str_count[6];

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

/* return values of resolve_path()
   > 0 : return the length of the path
   < 0 : return error */
INT32 resolve_path(FS_STRUCT_T *p_fs, SINT8 *path, CHAIN_T *p_dir, UNI_NAME_T *p_uniname)
{
    INT32 i, dentry, num_names;
    INT32 path_len = 0, lossy = FALSE;
    SINT8 *name_ptr[MAX_PATH_DEPTH+1];
    CHAIN_T tmp_dir;
    DENTRY_T *ep;

    /* extract each names int the path */
    num_names = resolve_name(path, name_ptr);
    if (num_names < 1) return(FFS_INVALIDPATH);

    p_fs->cur_path_depth = 0;
    
    tmp_dir.dir = p_fs->root_dir;
    tmp_dir.flags = 0x01;
    
    path_len = 0;

    for (i = 1; i < (num_names-1); i++) {
        nls_cstring_to_uniname(p_fs, p_uniname, name_ptr[i], &lossy);
        if (lossy) return(FFS_INVALIDPATH);
        
        /* check if this directory really exists */
        dentry = p_fs->find_dir_entry(p_fs, &tmp_dir, p_uniname, TYPE_DIR);
        if (dentry < -1) return(FFS_NOTFOUND);

        path_len += p_uniname->name_len + 1;
        
        if (dentry == -1) 
            continue;
        
        if (p_fs->vol_type != EXFAT) {
            if ((tmp_dir.dir != p_fs->root_dir) && (dentry < 2)) {
                if (dentry == 1) {
                    p_fs->cur_path_depth--;
                    tmp_dir.dir = p_fs->dir_path[p_fs->cur_path_depth].dir.dir;
                    tmp_dir.size = p_fs->dir_path[p_fs->cur_path_depth].dir.size;
                    tmp_dir.flags = p_fs->dir_path[p_fs->cur_path_depth].dir.flags;
                }
                continue;
            }
        }

        p_fs->dir_path[p_fs->cur_path_depth].dir.dir = tmp_dir.dir;
        p_fs->dir_path[p_fs->cur_path_depth].dir.size = tmp_dir.size;        
        p_fs->dir_path[p_fs->cur_path_depth].dir.flags = tmp_dir.flags;
        p_fs->dir_path[p_fs->cur_path_depth].entry = dentry;
        p_fs->cur_path_depth++;
        
        if (p_fs->vol_type == EXFAT)
            ep = get_entry_in_dir(p_fs, &tmp_dir, dentry+1, NULL);
        else
            ep = get_entry_in_dir(p_fs, &tmp_dir, dentry, NULL);
        
        tmp_dir.dir = p_fs->get_entry_clu0(ep);
        tmp_dir.size = (INT32)(p_fs->get_entry_size(ep) >> p_fs->cluster_size_bits);
        tmp_dir.flags = p_fs->get_entry_flag(ep);
    }
    
    /* the last name of the path */
    nls_cstring_to_uniname(p_fs, p_uniname, name_ptr[num_names-1], &lossy);
    if (lossy) return(FFS_INVALIDPATH);
    
    path_len += p_uniname->name_len + 1;
    
    /* check if this path name violates the name length limit */            
    if (path_len >= MAX_PATH_LENGTH) return(FFS_INVALIDPATH);

    p_dir->dir = tmp_dir.dir;
    p_dir->size = tmp_dir.size;
    p_dir->flags = tmp_dir.flags;
            
    return(FFS_SUCCESS);
} /* end of resolve_path */

INT32 resolve_name(SINT8 *name, SINT8 **arg)
{
    INT32 i = 0, narg = 0;
    SINT8 *src, *dst;

    src = name;
    dst = (SINT8 *) tmp_buf;
    
    while ((*src == ' ') || (*src == '\t')) {
        if ((++i) >= (MAX_PATH_LENGTH*MAX_CHARSET_SIZE)) return(-1);
        src++;
    }

    if (*src == '\0') return(-1);    /* resolve fail */

    if ((*src == '/') || (*src == '\\')) {
        arg[narg++] = dst;
        if ((++i) >= (MAX_PATH_LENGTH*MAX_CHARSET_SIZE)) return(-1);
        *dst++ = '.'; src++;
        *dst++ = '\0';
    }

    while (1) {
        while ((*src == ' ') || (*src == '\t') ||
               (*src == '/') || (*src == '\\')) {
            if ((++i) >= (MAX_PATH_LENGTH*MAX_CHARSET_SIZE)) return(-1);
            src++;
        }
        
        if (*src == '\0') break;
        if (narg > MAX_PATH_DEPTH) return(-1);
            
        arg[narg++] = dst;
        while ((*src != '/') && (*src != '\\') && (*src != '\0')) {
            if ((++i) >= (MAX_PATH_LENGTH*MAX_CHARSET_SIZE)) return(-1);
            *dst++ = *src++;
        }
        
        while (*(dst-1) == ' ') dst--;
        *dst++ = '\0';
    }

    return(narg);
} /* end of resolve_name */

/*
 *  OFILE Structure Manipulating Functions
 */

void init_ofile(void)
{
    INT32 i;

    for (i = 0; i < MAX_OPEN; i++)
        opn_file[i].used = file_hdr[i].used = FALSE;

} /* end of init_ofile */

UINT32 alloc_ofile(FS_STRUCT_T *p_fs, UINT32 dir, INT32 entry)
{
    INT32 i;

    for (i = 0;  i < MAX_OPEN; i++) {
        if (!opn_file[i].used) {
            opn_file[i].used = TRUE;
            opn_file[i].fp = find_hdr(p_fs, dir, entry);
            if (opn_file[i].fp == NULL) {
                opn_file[i].fp = alloc_hdr();
                opn_file[i].fp->opencnt = 1;
            } 
            else {
                opn_file[i].fp->opencnt++;
            }
            return((UINT32) i);
        }
    }

    return((UINT32) ~0);
} /* end of alloc_ofile */

void free_ofile(INT32 i)
{
    if ((--opn_file[i].fp->opencnt) == 0) free_hdr(opn_file[i].fp);
    opn_file[i].used = FALSE;
} /* end of free_ofile */

void free_all_ofile(INT32 drv)
{
    INT32 i;

    for (i = 0; i < MAX_OPEN; i++) {
        if ((opn_file[i].used) && (opn_file[i].fp->drv == drv)) 
            opn_file[i].used = opn_file[i].fp->used = FALSE;
    }
} /* end of free_all_ofile */

/*
 *  FILE_HDR_T Structure Manipulating Functions
 */

FILE_HDR_T *alloc_hdr(void)
{
    INT32 i;

    for (i = 0; i < MAX_OPEN; i++) {
        if (!file_hdr[i].used) {
            file_hdr[i].used = TRUE;
            return(&(file_hdr[i]));
        }
    }

    return(NULL);
} /* end of alloc_hdr */

FILE_HDR_T *find_hdr(FS_STRUCT_T *p_fs, UINT32 dir, INT32 entry)
{
    INT32 i;

    for (i = 0; i < MAX_OPEN; i++) {
        if ((file_hdr[i].used) && (file_hdr[i].drv == p_fs->drv) &&
            (file_hdr[i].dir.dir == dir) && (file_hdr[i].entry == entry))
            return(&(file_hdr[i]));
    }

    return(NULL);
} /* end of find_hdr */

void free_hdr(FILE_HDR_T *p_fh)
{
    p_fh->used = FALSE;
} /* end of free_hdr */

/*
 *  File Operation Functions
 */

INT32 fat16_format(FS_STRUCT_T *p_fs, SINT8 *label)
{
    INT32 num_reserved;
    UINT8 *buf, vol_label[DOS_NAME_LENGTH];
    PBR_SECTOR_T *p_pbr;
    BPB16_T *p_bpb;

    /* format FAT area of file system */
    FAT_write(p_fs, 0, CLUSTER_32(0xFFFFFFF8));
    FAT_write(p_fs, 1, CLUSTER_32(~0));

    /* format root directory area of file system */
    clear_cluster(p_fs, p_fs->root_dir);
    
    if (label) make_vol_label(p_fs, label, vol_label);

    /* PBR */
    num_reserved = p_fs->FAT1_start_sector - p_fs->PBR_sector;
        
    /* get a 1-sector temporary buffer */
    buf = tmp_buf;
    MEMSET(buf, 0x0, p_fs->p_dev->sector_size);

    /* set PBR values */
    p_pbr = (PBR_SECTOR_T *) buf;
    p_pbr->jmp_boot[0] = 0xEB;
    p_pbr->jmp_boot[1] = 0x3C;
    p_pbr->jmp_boot[2] = 0x90;
    MEMCPY(p_pbr->oem_name, OEM_NAME, 8);
    SET16_A(p_pbr->signature, PBR_SIGNATURE);

    p_bpb = (BPB16_T *) p_pbr->bpb;
    p_bpb->sectors_per_clu = 1 << p_fs->sectors_per_clu_bits;
    p_bpb->num_fats = 2;
    p_bpb->media_type = 0xF8;
    SET16(p_bpb->sector_size, p_fs->p_dev->sector_size);
    SET16(p_bpb->num_reserved, num_reserved);
    SET16(p_bpb->num_root_entries, p_fs->dentries_in_root);
    SET16(p_bpb->num_fat_sectors, p_fs->num_FAT_sectors);
    SET16(p_bpb->sectors_in_track, 0x0000);
    SET16(p_bpb->num_heads, 0x0000);
    SET32(p_bpb->num_hid_sectors, p_fs->PBR_sector);
    
    if (p_fs->num_sectors < 0x10000)
        SET16(p_bpb->num_sectors, p_fs->num_sectors);
    else
        SET32(p_bpb->num_huge_sectors, p_fs->num_sectors);

    p_bpb->phy_drv_no = 0x80;
    p_bpb->ext_signature = 0x29;
    SET32(p_bpb->vol_serial, my_rand());
    
    if (p_fs->vol_type == FAT16)
        MEMCPY(p_bpb->vol_type, STR_FAT16, 8);
    else
        MEMCPY(p_bpb->vol_type, STR_FAT12, 8);

    if (label) 
        MEMCPY(p_bpb->vol_label, vol_label, DOS_NAME_LENGTH);
    else
        MEMCPY(p_bpb->vol_label, VOL_LABEL, DOS_NAME_LENGTH);
    
    /* write PBR sector to the disk */
    sector_write(p_fs, p_fs->PBR_sector, buf);

    return(FFS_SUCCESS);
} /* end of fat16_format */

INT32 fat32_format(FS_STRUCT_T *p_fs, SINT8 *label)
{
    INT32 num_reserved;
    UINT8 *buf, *buf2, vol_label[DOS_NAME_LENGTH];
    PBR_SECTOR_T *p_pbr;
    FSI_SECTOR_T *fsi_p;
    BPB32_T *p_bpb;

    /* format FAT area of file system */
    FAT_write(p_fs, 0, CLUSTER_32(0xFFFFFFF8));
    FAT_write(p_fs, 1, CLUSTER_32(~0));

    /* format root directory area of file system */
    FAT_write(p_fs, p_fs->root_dir, CLUSTER_32(~0));
    clear_cluster(p_fs, p_fs->root_dir);

    if (label) make_vol_label(p_fs, label, vol_label);
    
   /* PBR */
    num_reserved = p_fs->FAT1_start_sector - p_fs->PBR_sector;

    /* get a 1-sector temporary buffer */
    buf = tmp_buf;
    MEMSET(buf, 0x0, p_fs->p_dev->sector_size);

    /* set PBR values */
    p_pbr = (PBR_SECTOR_T *) buf;
    p_pbr->jmp_boot[0] = 0xEB;
    p_pbr->jmp_boot[1] = 0x58;
    p_pbr->jmp_boot[2] = 0x90;
    MEMCPY(p_pbr->oem_name, OEM_NAME, 8);
    SET16_A(p_pbr->signature, PBR_SIGNATURE);

    p_bpb = (BPB32_T *) p_pbr->bpb;
    p_bpb->sectors_per_clu = 1 << p_fs->sectors_per_clu_bits;
    p_bpb->num_fats = 2;
    p_bpb->media_type = 0xF8;
    SET16(p_bpb->sector_size, p_fs->p_dev->sector_size);
    SET16(p_bpb->num_reserved, num_reserved);
    SET16(p_bpb->num_root_entries, 0);
    SET16(p_bpb->num_sectors, 0);
    SET16(p_bpb->num_fat_sectors, 0);
    SET16(p_bpb->sectors_in_track, 0x0000);
    SET16(p_bpb->num_heads, 0x0000);
    SET32(p_bpb->num_hid_sectors, p_fs->PBR_sector);
    SET32(p_bpb->num_huge_sectors, p_fs->num_sectors);

    SET32(p_bpb->num_fat32_sectors, p_fs->num_FAT_sectors);
    SET16(p_bpb->ext_flags, 0);
    SET16(p_bpb->fs_version, 0);
    SET32(p_bpb->root_cluster, 2);
    SET16(p_bpb->fsinfo_sector, 1);
    SET16(p_bpb->backup_sector, 6);

    p_bpb->phy_drv_no = 0x80;
    p_bpb->ext_signature = 0x29;
    SET32(p_bpb->vol_serial, my_rand());
    MEMCPY(p_bpb->vol_type, STR_FAT32, 8);

    if (label) 
        MEMCPY(p_bpb->vol_label, vol_label, DOS_NAME_LENGTH);
    else
        MEMCPY(p_bpb->vol_label, VOL_LABEL, DOS_NAME_LENGTH);

    /* get a 1-sector temporary buffer */
    buf2 = tmp_buf + p_fs->p_dev->sector_size;
    MEMSET(buf2, 0x0, p_fs->p_dev->sector_size);

    /* set FSI values */
    fsi_p = (FSI_SECTOR_T *) buf2;
    SET32_A(fsi_p->signature1, 0x41615252);
    SET32_A(fsi_p->signature2, 0x61417272);
    SET32_A(fsi_p->free_cluster, 0xFFFFFFFF);
    SET32_A(fsi_p->next_cluster, 0xFFFFFFFF);
    SET16_A(fsi_p->signature3, PBR_SIGNATURE);

    /* write BACKUP PBR and FSI sectors to the disk */
    multi_sector_write(p_fs, p_fs->PBR_sector+6, buf, 2);
    
    /* write PBR and FSI sectors to the disk */
    multi_sector_write(p_fs, p_fs->PBR_sector, buf, 2);

    return(FFS_SUCCESS);
} /* end of fat32_format */

INT32 exfat_format(FS_STRUCT_T *p_fs, SINT8 *label)
{
    INT32 i, n, ret, num_clusters;
    UINT32 fat_offset, clu_offset, chksum;
    UINT8 *buf, *buf2, *buf3, *p_sig;
    PBR_SECTOR_T *p_pbr;
    BPBEX_T *p_bpb;

    /* format FAT area of file system */
#if 1
    FAT_write(p_fs, 0, CLUSTER_32(0xFFFFFFF8));     // MS recommendation
#else
    FAT_write(p_fs, 0, CLUSTER_32(0x0FFFFFF8));     // work-around code to comply with Samsung F/W
#endif
    FAT_write(p_fs, 1, CLUSTER_32(~0));

    ret = make_alloc_bitmap(p_fs);
    if (ret) return(ret);
        
    ret = make_upcase_table(p_fs);
    if (ret) return(ret);

    /* format root directory area of file system */
    ret = make_root_dir(p_fs, label);
    if (ret) return(ret);

    /* PBR */
    num_clusters = p_fs->num_clusters - 2;
    
    fat_offset = p_fs->FAT1_start_sector - p_fs->PBR_sector;
    clu_offset = p_fs->data_start_sector - p_fs->PBR_sector;

    /* get a 1-sector temporary buffer */
    buf = tmp_buf;
    MEMSET(buf, 0x0, p_fs->p_dev->sector_size);

    /* set PBR values */
    p_pbr = (PBR_SECTOR_T *) buf;
    p_pbr->jmp_boot[0] = 0xEB;
    p_pbr->jmp_boot[1] = 0x76;
    p_pbr->jmp_boot[2] = 0x90;
    MEMCPY(p_pbr->oem_name, STR_EXFAT, 8);
    MEMSET(p_pbr->boot_code, 0xF4, 390);
    SET16_A(p_pbr->signature, PBR_SIGNATURE);

    p_bpb = (BPBEX_T *) p_pbr->bpb;
    p_bpb->sector_size_bits = p_fs->p_dev->sector_size_bits;
    p_bpb->sectors_per_clu_bits = p_fs->sectors_per_clu_bits;
    p_bpb->num_fats = 1;
    p_bpb->phy_drv_no = 0x80;
    p_bpb->perc_in_use = 0xFF;    
    SET64(p_bpb->vol_offset, p_fs->PBR_sector);
    SET64(p_bpb->vol_length, p_fs->num_sectors);
    SET32(p_bpb->fat_offset, fat_offset);
    SET32(p_bpb->fat_length, p_fs->num_FAT_sectors);
    SET32(p_bpb->clu_offset, clu_offset);
    SET32(p_bpb->clu_count, num_clusters);
    SET32(p_bpb->root_cluster, p_fs->root_dir);
    SET32(p_bpb->vol_serial, my_rand());
    SET16(p_bpb->fs_version, 0x0100);
    SET16(p_bpb->vol_flags, VOL_DIRTY);

    /* compute the Boot Checksum value */
    chksum = calc_checksum_4byte((void *) buf, p_fs->p_dev->sector_size, 0, CS_PBR_SECTOR);

    /* write Main Boot and Backup Boot sectors to the disk */
    sector_write(p_fs, p_fs->PBR_sector, buf);
    sector_write(p_fs, p_fs->PBR_sector+12, buf);

    /* get a max 8-sector temporary buffer */
    buf2 = tmp_buf;
    n = MIN(p_fs->p_dev->block_size, 8);
    MEMSET(buf2, 0x0, n << p_fs->p_dev->sector_size_bits);

    /* set Extended Boot values */
    p_sig = buf2 + p_fs->p_dev->sector_size - 4;
    for (i = 0; i < n; i++) {
        SET32_A(p_sig, EXT_SIGNATURE);
        p_sig += p_fs->p_dev->sector_size;
    }

    for (i = 0; i < 8; i += n) {
        /* compute the Boot Checksum value */
        chksum = calc_checksum_4byte((void *) buf2, n << p_fs->p_dev->sector_size_bits, chksum, CS_DEFAULT);

        /* write Main Extended Boot, Backup Extended Boot sectors to the disk */
        multi_sector_write(p_fs, p_fs->PBR_sector+1+i, buf2, n);
        multi_sector_write(p_fs, p_fs->PBR_sector+13+i, buf2, n);
    }

    /* get a 1-sector temporary buffer       */
    /* Main OEM parameters and Main Reserved */
    buf3 = tmp_buf;
    MEMSET(buf3, 0x0, p_fs->p_dev->sector_size);

    /* compute the Boot Checksum value */
    chksum = calc_checksum_4byte((void *) buf3, p_fs->p_dev->sector_size, chksum, CS_DEFAULT);
    chksum = calc_checksum_4byte((void *) buf3, p_fs->p_dev->sector_size, chksum, CS_DEFAULT);
    
    /* set Boot Checksum values */
    for (i = 0; i < p_fs->p_dev->sector_size; i += 4) SET32_A(buf3+i, chksum);

    /* write Main Boot Checksum and Backup Boot Checksum sectors to the disk */
    sector_write(p_fs, p_fs->PBR_sector+11, buf3);
    sector_write(p_fs, p_fs->PBR_sector+23, buf3);
    
    return(FFS_SUCCESS);
} /* end of exfat_format */

INT32 fat16_mount(FS_STRUCT_T *p_fs, PBR_SECTOR_T *p_pbr)
{
    INT32 num_reserved, num_root_sectors;
    BPB16_T *p_bpb = (BPB16_T *) p_pbr->bpb;

    if (GET16_A(p_pbr->signature) != PBR_SIGNATURE) return(FFS_FORMATERR);

    if (p_bpb->num_fats == 0) return(FFS_FORMATERR);

    num_root_sectors = GET16(p_bpb->num_root_entries) << DENTRY_SIZE_BITS;
    num_root_sectors = ((num_root_sectors-1) >> p_fs->p_dev->sector_size_bits) + 1;

    p_fs->sectors_per_clu_bits = my_log2(p_bpb->sectors_per_clu);
    p_fs->cluster_size_bits = p_fs->sectors_per_clu_bits + p_fs->p_dev->sector_size_bits;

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

    p_fs->root_dir = 0;
    p_fs->dentries_in_root = GET16(p_bpb->num_root_entries);
    p_fs->dentries_per_clu = 1 << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);

    p_fs->clu_srch_ptr = 2;
    p_fs->used_clusters = (UINT32) ~0;

    if (!(FAT_read(p_fs, 1) & 0x00800000))
        p_fs->vol_flag = VOL_DIRTY;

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

INT32 fat32_mount(FS_STRUCT_T *p_fs, PBR_SECTOR_T *p_pbr)
{
    INT32 ret, num_reserved;
    BPB32_T *p_bpb = (BPB32_T *) p_pbr->bpb;

    ret = fat_check_PBR(p_fs, p_pbr);
    if (ret) return(ret);
        
    if (p_bpb->num_fats == 0) return(FFS_FORMATERR);

    p_fs->sectors_per_clu_bits = my_log2(p_bpb->sectors_per_clu);
    p_fs->cluster_size_bits = p_fs->sectors_per_clu_bits + p_fs->p_dev->sector_size_bits;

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
    
    p_fs->root_dir = GET32(p_bpb->root_cluster);
    p_fs->dentries_in_root = 0;
    p_fs->dentries_per_clu = 1 << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);

    p_fs->clu_srch_ptr = 2;
    p_fs->used_clusters = (UINT32) ~0;

    if (!(FAT_read(p_fs, 1) & 0x00000008))
        p_fs->vol_flag = VOL_DIRTY;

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

INT32 exfat_mount(FS_STRUCT_T *p_fs, PBR_SECTOR_T *p_pbr)
{
    INT32 ret;
    BPBEX_T *p_bpb = (BPBEX_T *) p_pbr->bpb;

    ret = exfat_check_PBR(p_fs, p_pbr);
    if (ret) return(ret);
        
    if (p_bpb->num_fats == 0) return(FFS_FORMATERR);

    p_fs->sectors_per_clu_bits = p_bpb->sectors_per_clu_bits;
    p_fs->cluster_size_bits = p_fs->sectors_per_clu_bits + p_fs->p_dev->sector_size_bits;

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
    
    p_fs->root_dir = GET32(p_bpb->root_cluster);
    p_fs->dentries_in_root = 0;
    p_fs->dentries_per_clu = 1 << (p_fs->cluster_size_bits - DENTRY_SIZE_BITS);

    p_fs->clu_srch_ptr = 2;
    p_fs->used_clusters = (UINT32) ~0;
    
    if (p_fs->vol_flag == VOL_CLEAN)
        p_fs->vol_flag = (UINT32) GET16(p_bpb->vol_flags);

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

INT32 make_root_dir(FS_STRUCT_T *p_fs, SINT8 *label)
{
    INT32 i, ret;
    UINT32 sector;
    CHAIN_T clu;
    BMAP_DENTRY_T *bmap_ep;
    CASE_DENTRY_T *case_ep;
    VOLM_DENTRY_T *volm_ep;
    
    clu.dir = CLUSTER_32(~0);
    clu.flags = 0x01;
    
    ret = exfat_alloc_cluster(p_fs, 1, &clu);
    if (ret < 1) return(FFS_FULL);

    p_fs->root_dir = clu.dir;
    
    clear_cluster(p_fs, p_fs->root_dir);

    bmap_ep = (BMAP_DENTRY_T *) get_entry_in_dir(p_fs, &clu, 0, &sector);
    exfat_set_entry_type((DENTRY_T *) bmap_ep, TYPE_BITMAP);
    bmap_ep->flags = 0x0;
    SET32_A(bmap_ep->start_clu, p_fs->map_clu);    
    SET64_A(bmap_ep->size, (UINT64) p_fs->map_size);
    buf_modify(p_fs, sector);

    case_ep = (CASE_DENTRY_T *) get_entry_in_dir(p_fs, &clu, 1, &sector);
    exfat_set_entry_type((DENTRY_T *) case_ep, TYPE_UPCASE);
    SET64_A(case_ep->checksum, 0xE619D30D);
    SET32_A(case_ep->start_clu, p_fs->tbl_clu);    
    SET64_A(case_ep->size, (UINT64) p_fs->tbl_size);
    buf_modify(p_fs, sector);

    if (label) {
        volm_ep = (VOLM_DENTRY_T *) get_entry_in_dir(p_fs, &clu, 2, &sector);
        exfat_set_entry_type((DENTRY_T *) volm_ep, TYPE_VOLUME);
        volm_ep->label_len = (UINT8) STRLEN(label);
        for (i = 0; i < volm_ep->label_len; i++) {
            SET16_A(volm_ep->unicode_0_10+(i<<1), *(label+i));
        }
        for ( ; i < 11; i++) {
            SET16_A(volm_ep->unicode_0_10+(i<<1), ' ');
        }
        buf_modify(p_fs, sector); 
    }

    return(FFS_SUCCESS);    
}
/* end of make_root_dir */

void make_vol_label(FS_STRUCT_T *p_fs, SINT8 *str_label, UINT8 *vol_label)
{
    INT32 i = 0;
    UINT32 sector;
    CHAIN_T clu;
    DOS_DENTRY_T *ep;

    for ( ; i < 11; i++) {
        if (*(str_label+i) == '\0') break;
        *(vol_label+i) = (UINT8) *(str_label+i);
    }
    for ( ; i < 11; i++) {
        *(vol_label+i) = ' ';
    }
    
    clu.dir = p_fs->root_dir;
    clu.flags = 0x01;
    
    ep = (DOS_DENTRY_T *) get_entry_in_dir(p_fs, &clu, 0, &sector);
    init_dos_entry(ep, TYPE_VOLUME, 0x0);
    ep->lcase = 0x0;
    MEMCPY(ep->name, vol_label, DOS_NAME_LENGTH);
    buf_modify(p_fs, sector);    
}

INT32 create_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT32 mode)
{
    INT32 ret, dentry, num_entries;
    UINT64 size;
    CHAIN_T clu;
    DOS_NAME_T dos_name, dot_name;

    ret = get_num_entries_and_dos_name(p_fs, p_dir, p_uniname, &num_entries, &dos_name);
    if (ret) return(ret);

    /* find_empty_entry must be called before alloc_cluster */
    dentry = find_empty_entry(p_fs, p_dir, num_entries);
    if (dentry < 0) return(FFS_FULL);

    clu.dir = CLUSTER_32(~0);
    clu.size = 0;
    clu.flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
    
    /* (1) allocate a cluster */
    ret = p_fs->alloc_cluster(p_fs, 1, &clu);
    if (ret < 1) return(FFS_FULL);

    clear_cluster(p_fs, clu.dir);
    
    if (p_fs->vol_type == EXFAT) {
        size = 1 << p_fs->cluster_size_bits;
    }
    else {
        size = 0;
        
        /* initialize the . and .. entry
           Information for . points to itself
           Information for .. points to parent dir */

        dot_name.name_case = 0x0;
        MEMCPY(dot_name.name, DOS_CUR_DIR_NAME, DOS_NAME_LENGTH);

        p_fs->init_dir_entry(p_fs, &clu, 0, TYPE_DIR, clu.dir, 0);
        p_fs->init_ext_entry(p_fs, &clu, 0, 1, NULL, &dot_name);

        MEMCPY(dot_name.name, DOS_PAR_DIR_NAME, DOS_NAME_LENGTH);

        if (p_dir->dir == p_fs->root_dir) 
            p_fs->init_dir_entry(p_fs, &clu, 1, TYPE_DIR, CLUSTER_32(0), 0);
        else
            p_fs->init_dir_entry(p_fs, &clu, 1, TYPE_DIR, p_dir->dir, 0);

        p_fs->init_ext_entry(p_fs, &clu, 1, 1, NULL, &dot_name);
    }

    /* (2) update the directory entry */
    /* make sub-dir entry in parent directory */
    p_fs->init_dir_entry(p_fs, p_dir, dentry, TYPE_DIR, clu.dir, size);
    p_fs->init_ext_entry(p_fs, p_dir, dentry, num_entries, p_uniname, &dos_name);

    return(FFS_SUCCESS);
} /* end of create_dir */

INT32 create_file(FS_STRUCT_T *p_fs, UINT32 *fid, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT32 mode)
{
    INT32 ret, dentry, num_entries;
    DOS_NAME_T dos_name;
    FILE_HDR_T *fp;
	
    ret = get_num_entries_and_dos_name(p_fs, p_dir, p_uniname, &num_entries, &dos_name);
    if (ret) return(ret);

    /* find_empty_entry must be called before alloc_cluster() */
    dentry = find_empty_entry(p_fs, p_dir, num_entries);
    if (dentry < 0) return(FFS_FULL);

	*fid = alloc_ofile(p_fs, p_dir->dir, dentry);
    if (*fid == (UINT32) ~0) return(FFS_MAXOPENED);

    /* (1) update the directory entry */
    /* fill the dos name directory entry information of the created file.
       the first cluster is not determined yet. (0) */   
    p_fs->init_dir_entry(p_fs, p_dir, dentry, TYPE_FILE | mode, CLUSTER_32(0), 0);
    p_fs->init_ext_entry(p_fs, p_dir, dentry, num_entries, p_uniname, &dos_name);

    opn_file[*fid].type= TYPE_FILE;
    opn_file[*fid].rwoffset = 0;
    opn_file[*fid].mode = mode;
    opn_file[*fid].hint_last_off = -1;

    fp = opn_file[*fid].fp;
    
    fp->drv = p_fs->drv;
    fp->dir.dir = p_dir->dir;
    fp->dir.size = p_dir->size;
    fp->dir.flags = p_dir->flags;
    fp->entry = dentry;
    fp->attr = p_fs->get_entry_attr(get_entry_in_dir(p_fs, p_dir, dentry, NULL));
    fp->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
    fp->size = 0;
    fp->start_clu = CLUSTER_32(~0);

    return(FFS_SUCCESS);
} /* end of create_file */

INT32 open_file(FS_STRUCT_T *p_fs, UINT32 *fid, CHAIN_T *p_dir, INT32 entry, UINT32 mode)
{
    UINT32 attr;
    DENTRY_T *ep;
    FILE_HDR_T *fp;

    *fid = alloc_ofile(p_fs, p_dir->dir, entry);
    if (*fid == (UINT32) ~0) return(FFS_MAXOPENED);

    ep = get_entry_in_dir(p_fs, p_dir, entry, NULL);
    
    attr = p_fs->get_entry_attr(ep);
    
    if ((mode & (FM_WRITE | FM_CREATE | FM_OVERWRITE | FM_APPEND)) &&
        (attr & ATTR_READONLY)) {
        return(FFS_PERMISSIONERR);
    }
    
    if (p_fs->vol_type == EXFAT)
        ep = get_entry_in_dir(p_fs, p_dir, entry+1, NULL);
    
    opn_file[*fid].type = TYPE_FILE;
    opn_file[*fid].mode = mode;
    opn_file[*fid].hint_last_off = -1;

    fp = opn_file[*fid].fp;
    if (fp->opencnt == 1) {
        fp->drv = p_fs->drv;
        fp->dir.dir = p_dir->dir;
        fp->dir.size = p_dir->size;
        fp->dir.flags = p_dir->flags;
        fp->entry = entry;
        fp->attr = attr;
        fp->size = p_fs->get_entry_size(ep);
        if (fp->size == 0) {
            fp->flags = (p_fs->vol_type == EXFAT)? 0x03: 0x01;
            fp->start_clu = CLUSTER_32(~0);
        }
        else {
            fp->flags = p_fs->get_entry_flag(ep);
            fp->start_clu = p_fs->get_entry_clu0(ep); 
        }
    }

    if (mode & FM_APPEND)
        opn_file[*fid].rwoffset = fp->size;
    else
        opn_file[*fid].rwoffset = 0;

    return(FFS_SUCCESS);
} /* end of open_file */

void remove_file(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, CHAIN_T *p_clu_to_free)
{
    INT32 num_entries;
    UINT32 sector;
    UINT64 size;
    DENTRY_T *ep;

    ep = get_entry_in_dir(p_fs, p_dir, entry, &sector);
    buf_lock(p_fs, sector);

    /* buf_lock() before call count_ext_entries() */
    num_entries = 1 + p_fs->count_ext_entries(p_fs, p_dir, entry, ep);
    buf_unlock(p_fs, sector);

    if (p_fs->vol_type == EXFAT)
        ep = get_entry_in_dir(p_fs, p_dir, entry+1, NULL);

    p_clu_to_free->dir = p_fs->get_entry_clu0(ep);
    p_clu_to_free->flags = p_fs->get_entry_flag(ep);

    if ((size = p_fs->get_entry_size(ep)) == 0)
        p_clu_to_free->size = 0;
    else
        p_clu_to_free->size = (INT32)((size-1) >> p_fs->cluster_size_bits) + 1;
        
    /* (1) update the directory entry */
    p_fs->delete_dir_entry(p_fs, p_dir, entry, 0, num_entries);
} /* end of remove_file */

INT32 rename_file(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 oldentry, UNI_NAME_T *p_uniname)
{
    INT32 ret, newentry = -1, num_old_entries, num_new_entries;
    UINT32 sector_old, sector_new;
    DOS_NAME_T dos_name;
    DENTRY_T *epold, *epnew;

    epold = get_entry_in_dir(p_fs, p_dir, oldentry, &sector_old);
    buf_lock(p_fs, sector_old);

    /* buf_lock() before call count_ext_entries() */
    num_old_entries = 1 + p_fs->count_ext_entries(p_fs, p_dir, oldentry, epold);

    ret = get_num_entries_and_dos_name(p_fs, p_dir, p_uniname, &num_new_entries, &dos_name);
    if (ret) {
        buf_unlock(p_fs, sector_old);
        return(ret);
    }

    if (num_old_entries < num_new_entries) {
        newentry = find_empty_entry(p_fs, p_dir, num_new_entries);
        if (newentry < 0) {
            buf_unlock(p_fs, sector_old);
            return(FFS_FULL);
        }

        epnew = get_entry_in_dir(p_fs, p_dir, newentry, &sector_new);
        MEMCPY((void *) epnew, (void *) epold, DENTRY_SIZE);
        if (p_fs->get_entry_type(epnew) == TYPE_FILE)
            p_fs->set_entry_attr(epnew, p_fs->get_entry_attr(epnew) | ATTR_ARCHIVE);
        buf_modify(p_fs, sector_new);
        buf_unlock(p_fs, sector_old);

        if (p_fs->vol_type == EXFAT) {
            epold = get_entry_in_dir(p_fs, p_dir, oldentry+1, &sector_old);
            buf_lock(p_fs, sector_old);
            
            epnew = get_entry_in_dir(p_fs, p_dir, newentry+1, &sector_new);
            MEMCPY((void *) epnew, (void *) epold, DENTRY_SIZE);
            buf_modify(p_fs, sector_new);
            buf_unlock(p_fs, sector_old);    
        }
        
        p_fs->init_ext_entry(p_fs, p_dir, newentry, num_new_entries, p_uniname, &dos_name);
        p_fs->delete_dir_entry(p_fs, p_dir, oldentry, 0, num_old_entries);
    }
    else {
        if (p_fs->get_entry_type(epold) == TYPE_FILE)
            p_fs->set_entry_attr(epold, p_fs->get_entry_attr(epold) | ATTR_ARCHIVE);
        buf_modify(p_fs, sector_old);
        buf_unlock(p_fs, sector_old);

        p_fs->init_ext_entry(p_fs, p_dir, oldentry, num_new_entries, p_uniname, &dos_name);
        p_fs->delete_dir_entry(p_fs, p_dir, oldentry, num_new_entries, num_old_entries);
    }

    return(FFS_SUCCESS);
} /* end of rename_file */

INT32 move_file(FS_STRUCT_T *p_fs, CHAIN_T *p_olddir, INT32 oldentry, CHAIN_T *p_newdir, UNI_NAME_T *p_uniname)
{
    INT32 ret, newentry, num_new_entries, num_old_entries;
    UINT32 sector_mov, sector_new;
    CHAIN_T clu;
    DOS_NAME_T dos_name;
    DENTRY_T *epmov, *epnew;

    epmov = get_entry_in_dir(p_fs, p_olddir, oldentry, &sector_mov);
    
    /* check if the source and target directory is the same */
    if (p_fs->get_entry_type(epmov) == TYPE_DIR &&
        p_fs->get_entry_clu0(epmov) == p_newdir->dir)
        return(FFS_INVALIDPATH);

    buf_lock(p_fs, sector_mov);

    /* buf_lock() before call count_ext_entries() */
    num_old_entries = 1 + p_fs->count_ext_entries(p_fs, p_olddir, oldentry, epmov);

    ret = get_num_entries_and_dos_name(p_fs, p_newdir, p_uniname, &num_new_entries, &dos_name);
    if (ret) {
        buf_unlock(p_fs, sector_mov);
        return(ret);
    }

    newentry = find_empty_entry(p_fs, p_newdir, num_new_entries);
    if (newentry < 0) {
        buf_unlock(p_fs, sector_mov);
        return(FFS_FULL);
    }

    epnew = get_entry_in_dir(p_fs, p_newdir, newentry, &sector_new);
    MEMCPY((void *) epnew, (void *) epmov, DENTRY_SIZE);
    if (p_fs->get_entry_type(epnew) == TYPE_FILE)
        p_fs->set_entry_attr(epnew, p_fs->get_entry_attr(epnew) | ATTR_ARCHIVE);
    buf_modify(p_fs, sector_new);
    buf_unlock(p_fs, sector_mov);

    if (p_fs->vol_type == EXFAT) {
        epmov = get_entry_in_dir(p_fs, p_olddir, oldentry+1, &sector_mov);
        buf_lock(p_fs, sector_mov);
        
        epnew = get_entry_in_dir(p_fs, p_newdir, newentry+1, &sector_new);
        MEMCPY((void *) epnew, (void *) epmov, DENTRY_SIZE);
        buf_modify(p_fs, sector_new);
        buf_unlock(p_fs, sector_mov);    
    }
    else if (p_fs->get_entry_type(epnew) == TYPE_DIR) {
        /* change ".." pointer to new parent dir */
        clu.dir = p_fs->get_entry_clu0(epnew);
        clu.flags = 0x01;
        
        epnew = get_entry_in_dir(p_fs, &clu, 1, &sector_new);
        if (p_newdir->dir == p_fs->root_dir) 
            p_fs->set_entry_clu0(epnew, CLUSTER_32(0));
        else
            p_fs->set_entry_clu0(epnew, p_newdir->dir);
        buf_modify(p_fs, sector_new);
    }
    
    p_fs->init_ext_entry(p_fs, p_newdir, newentry, num_new_entries, p_uniname, &dos_name);
    p_fs->delete_dir_entry(p_fs, p_olddir, oldentry, 0, num_old_entries);

    return(FFS_SUCCESS);
} /* end of move_file */

/*
 *  Sector Read/Write Functions
 */

void sector_read(FS_STRUCT_T *p_fs, UINT32 sec, UINT8 *buf)
{
    INT32 ret;

#if 1
    if ((sec >= (p_fs->PBR_sector+p_fs->num_sectors)) && (p_fs->num_sectors > 0)) {
        PRINT("sector_read: out of range error! (sec = %d)\r\n", sec);
    }
    if (buf == NULL) {
        PRINT("sector_read: buf is NULL!\r\n");
    }
#endif

    if (!p_fs->dev_ejected) {
        ret = bdev_read(p_fs->dev, sec, buf, 1);
        if (ret) p_fs->dev_ejected = TRUE;
    }
} /* end of sector_read */

void sector_write(FS_STRUCT_T *p_fs, UINT32 sec, UINT8 *buf)
{
    INT32 ret;

#if 1
    if ((sec >= (p_fs->PBR_sector+p_fs->num_sectors)) && (p_fs->num_sectors > 0)) {
        PRINT("sector_write: out of range error! (sec = %d)\r\n", sec);
    }
    if (buf == NULL) {
        PRINT("sector_write: buf is NULL!\r\n");
    }
#endif

    if (!p_fs->dev_ejected) {
        ret = bdev_write(p_fs->dev, sec, buf, 1);
        if (ret) p_fs->dev_ejected = TRUE;
    }
} /* end of sector_write */

void multi_sector_read(FS_STRUCT_T *p_fs, UINT32 sec, UINT8 *buf, INT32 num_secs)
{
    INT32 ret;

#if 1
    if (((sec + num_secs) > (p_fs->PBR_sector+p_fs->num_sectors)) && (p_fs->num_sectors > 0)) {
        PRINT("multi_sector_read: out of range error! (sec = %d, num_secs = %d)\r\n", sec, num_secs);
    }
    if (buf == NULL) {
        PRINT("multi_sector_read: buf is NULL!\r\n");
    }
#endif

    if (!p_fs->dev_ejected) {
        ret = bdev_read(p_fs->dev, sec, buf, num_secs);
        if (ret) p_fs->dev_ejected = TRUE;
    }
} /* end of multi_sector_read */

void multi_sector_write(FS_STRUCT_T *p_fs, UINT32 sec, UINT8 *buf, INT32 num_secs)
{
    INT32 ret;

#if 1
    if (((sec + num_secs) > (p_fs->PBR_sector+p_fs->num_sectors)) && (p_fs->num_sectors > 0)) {
        PRINT("multi_sector_write: out of range error! (sec = %d, num_secs = %d)\r\n", sec, num_secs);
    }
    if (buf == NULL) {
        PRINT("multi_sector_write: buf is NULL!\r\n");
    }
#endif

    if (!p_fs->dev_ejected) {
        ret = bdev_write(p_fs->dev, sec, buf, num_secs);
        if (ret) p_fs->dev_ejected = TRUE;
    }
} /* end of multi_sector_write */

/* end of exfat.c */
