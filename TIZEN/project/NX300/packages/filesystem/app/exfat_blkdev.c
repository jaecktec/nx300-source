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
#include "exfat_api.h"
#include "exfat_blkdev.h"
#include "exfat_data.h"

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

/*----------------------------------------------------------------------*/
/*  Global Variable Definitions                                         */
/*----------------------------------------------------------------------*/

/*----------------------------------------------------------------------*/
/*  Local Variable Definitions                                          */
/*----------------------------------------------------------------------*/

/*======================================================================*/
/*  Function Definitions                                                */
/*======================================================================*/

INT32 bdev_init(void)
{
    INT32 i;
    
    for (i = 0; i < MAX_DEVICE; i++)
        bdev_info[i].opened = FALSE;

    return(FFS_SUCCESS);
}

INT32 bdev_shutdown(void)
{
    return(FFS_SUCCESS);
}

INT32 bdev_open(INT32 dev, SINT8 *path, VOL_OPTS_T *opts)
{
    INT32 err, fid;
    
    if (bdev_info[dev].opened) return(FFS_SUCCESS);

    if (opts) {
        if (opts->NumSecs == 0) {
            /* mkfs */
            fid = open(path, O_RDWR, 0);
            if (fid < 0) return(FFS_NOTFOUND);

            err = ioctl(fid, BLKBSZSET, &(opts->SecSize));    
            if (err) {
                close(fid);
                if (err == -EPERM)
                    return(FFS_MOUNTED);
                else
                    return(FFS_MEDIAERR);
            }

            err = ioctl(fid, BLKGETSIZE, &(bdev_info[dev].num_sectors));
            if (err) {
                close(fid);
                return(FFS_MEDIAERR);
            }
        }
        else {
            /* mkimg */
            fid = open(path, O_RDWR|O_TRUNC|O_CREAT, 0x644);
            if (fid < 0) return(FFS_ERROR);

            bdev_info[dev].num_sectors = opts->NumSecs;
        }

        bdev_info[dev].fid              = fid;
        bdev_info[dev].sector_size      = opts->SecSize;
        bdev_info[dev].sector_size_bits = my_log2(opts->SecSize);
        bdev_info[dev].sector_size_mask = opts->SecSize - 1;
        bdev_info[dev].block_size       = opts->BlkSize;
    }
    else {
        /* fsck */
        fid = open(path, O_RDWR, 0);
        if (fid < 0) return(FFS_NOTFOUND);

        err = ioctl(fid, BLKSSZGET, &(bdev_info[dev].sector_size));    
        if (err) {
            close(fid);
            if (err == -EPERM)
                return(FFS_MOUNTED);
            else
                return(FFS_MEDIAERR);
        }

        err = ioctl(fid, BLKGETSIZE, &(bdev_info[dev].num_sectors));
        if (err) {
            close(fid);
            return(FFS_MEDIAERR);
        }

        bdev_info[dev].fid              = fid;
        bdev_info[dev].sector_size_bits = my_log2(bdev_info[dev].sector_size);
        bdev_info[dev].sector_size_mask = bdev_info[dev].sector_size - 1;
        bdev_info[dev].block_size       = OPTIMAL_IO_SIZE;
    }

    bdev_info[dev].opened = TRUE;
    return(FFS_SUCCESS);
}

INT32 bdev_close(INT32 dev)
{
    if (!bdev_info[dev].opened) return(FFS_SUCCESS);

    close(bdev_info[dev].fid);
    
    bdev_info[dev].opened = FALSE;
    return(FFS_SUCCESS);
}

INT32 bdev_read(INT32 dev, UINT32 secno, UINT8 *buf, UINT32 num_secs)
{
    INT64 pos, cnt, rcnt;
    
    if (! bdev_info[dev].opened) return(FFS_MEDIAERR);
    if (buf == NULL) return(FFS_MEMORYERR);

    pos = ((INT64) secno) << bdev_info[dev].sector_size_bits;
    cnt = ((INT64) num_secs) << bdev_info[dev].sector_size_bits;

    pos = lseek64(bdev_info[dev].fid, pos, 0);
    if (pos < 0) return(FFS_MEDIAERR);
    
    rcnt = read(bdev_info[dev].fid, buf, cnt);
    if (rcnt < 0) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
}

INT32 bdev_write(INT32 dev, UINT32 secno, UINT8 *buf, UINT32 num_secs)
{
    INT64 pos, cnt, wcnt;
    
    if (! bdev_info[dev].opened) return(FFS_MEDIAERR);
    if (buf == NULL) return(FFS_MEMORYERR);

    pos = ((INT64) secno) << bdev_info[dev].sector_size_bits;
    cnt = ((INT64) num_secs) << bdev_info[dev].sector_size_bits;
    
    pos = lseek64(bdev_info[dev].fid, pos, 0);
    if (pos < 0) return(FFS_MEDIAERR);
        
    wcnt = write(bdev_info[dev].fid, buf, cnt);
    if (wcnt != cnt) return(FFS_MEDIAERR);

    return(FFS_SUCCESS);
}

/* end of exfat_blkdev.c */
