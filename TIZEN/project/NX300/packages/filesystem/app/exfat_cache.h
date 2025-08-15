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

#ifndef _EXFAT_CACHE_H
#define _EXFAT_CACHE_H

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_api.h"
#include "exfat.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

#define LOCKBIT                 0x01
#define DIRTYBIT                0x02

/*----------------------------------------------------------------------*/
/*  Type Definitions                                                    */
/*----------------------------------------------------------------------*/

typedef struct __BUF_CACHE_T {
    struct __BUF_CACHE_T *next;
    struct __BUF_CACHE_T *prev;
    struct __BUF_CACHE_T *hash_next;
    struct __BUF_CACHE_T *hash_prev;	
    INT32                drv;
    UINT32               sec;
    UINT32               flag;
    UINT8                *buf_sector;
} BUF_CACHE_T;

typedef struct {
    INT32                sec;
    UINT8                *buf;
    INT32                num_sectors;
} DIRTY_LIST_T;

/*----------------------------------------------------------------------*/
/*  External Function Declarations                                      */
/*----------------------------------------------------------------------*/

INT32  buf_init(VOL_OPTS_T *opts);
INT32  buf_shutdown(void);
UINT32 FAT_read(FS_STRUCT_T *p_fs, UINT32 loc);
void   FAT_write(FS_STRUCT_T *p_fs, UINT32 loc, UINT32 content);
UINT8 *FAT_getblk(FS_STRUCT_T *p_fs, UINT32 sec);
void   FAT_modify(FS_STRUCT_T *p_fs, UINT32 sec);
void   FAT_release_all(FS_STRUCT_T *p_fs);
void   FAT_sync(FS_STRUCT_T *p_fs);
UINT8 *buf_getblk(FS_STRUCT_T *p_fs, UINT32 sec);
void   buf_modify(FS_STRUCT_T *p_fs, UINT32 sec);
void   buf_lock(FS_STRUCT_T *p_fs, UINT32 sec);
void   buf_unlock(FS_STRUCT_T *p_fs, UINT32 sec);
void   buf_release(FS_STRUCT_T *p_fs, UINT32 sec);
void   buf_release_all(FS_STRUCT_T *p_fs);
void   buf_sync(FS_STRUCT_T *p_fs);

#ifdef __cplusplus
}
#endif /* __cplusplus  */

#endif /* _EXFAT_CACHE_H */

/* end of exfat_cache.h */
