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

#ifndef _EXFAT_BLKDEV_H
#define _EXFAT_BLKDEV_H

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_api.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions (Non-Configurable)                     */
/*----------------------------------------------------------------------*/

/*----------------------------------------------------------------------*/
/*  Type Definitions                                                    */
/*----------------------------------------------------------------------*/

typedef struct {
    INT32  fid;
    INT32  sector_size;      // in bytes
    INT32  sector_size_bits;
    INT32  sector_size_mask;
    INT32  block_size;       // optimal I/O block size in sectors
    UINT32 num_sectors;      // total number of sectors in this volume
    BOOLEAN  opened;         // opened or not
} BDEV_INFO_T;

/*----------------------------------------------------------------------*/
/*  External Variable Declarations                                      */
/*----------------------------------------------------------------------*/

extern BDEV_INFO_T bdev_info[];

/*----------------------------------------------------------------------*/
/*  External Function Declarations                                      */
/*----------------------------------------------------------------------*/

INT32 bdev_init(void);
INT32 bdev_shutdown(void);
INT32 bdev_open(INT32 dev, SINT8 *path, VOL_OPTS_T *opts);
INT32 bdev_close(INT32 dev);
INT32 bdev_read(INT32 dev, UINT32 secno, UINT8 *buf, UINT32 num_secs);
INT32 bdev_write(INT32 dev, UINT32 secno, UINT8 *buf, UINT32 num_secs);

#ifdef __cplusplus
}
#endif /* __cplusplus  */

#endif /* _EXFAT_BLKDEV_H */

/* end of exfat_blkdev.h */
