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

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

#if (FFS_CONFIG_CACHE_ENABLED == 1)

#define LOCKBIT                 0x01
#define DIRTYBIT                0x02

#endif

/*----------------------------------------------------------------------*/
/*  Type Definitions                                                    */
/*----------------------------------------------------------------------*/

#if (FFS_CONFIG_CACHE_ENABLED == 1)

typedef struct __BUF_CACHE_T {
    struct __BUF_CACHE_T *next;
    struct __BUF_CACHE_T *prev;
    struct __BUF_CACHE_T *hash_next;
    struct __BUF_CACHE_T *hash_prev;	
    INT32                drv;
    UINT32               sec;
    UINT32               flag;
    struct buffer_head   *buf_bh;
} BUF_CACHE_T;

#endif

#if (FFS_CONFIG_CACHE_ENABLED == 1)

typedef UINT32 BUFID_T;

#else

typedef struct buffer_head *BUFID_T;

#endif

/*----------------------------------------------------------------------*/
/*  External Function Declarations                                      */
/*----------------------------------------------------------------------*/

#if (FFS_CONFIG_CACHE_ENABLED == 1)

INT32  buf_init(void);
INT32  buf_shutdown(void);
UINT32 FAT_read(struct super_block *sb, UINT32 loc);
void   FAT_write(struct super_block *sb, UINT32 loc, UINT32 content);
void   FAT_release_all(struct super_block *sb);
void   FAT_sync(struct super_block *sb);
UINT8 *buf_getblk(struct super_block *sb, UINT32 sec);
void   buf_modify(struct super_block *sb, UINT32 sec);
void   buf_unlock(struct super_block *sb, UINT32 sec);
void   buf_release(struct super_block *sb, UINT32 sec);
void   buf_release_all(struct super_block *sb);
void   buf_sync(struct super_block *sb);

#else

INT32  buf_init(void);
INT32  buf_shutdown(void);
UINT32 FAT_read(struct super_block *sb, UINT32 loc);
void   FAT_write(struct super_block *sb, UINT32 loc, UINT32 content);
void   FAT_release_all(struct super_block *sb);
void   FAT_sync(struct super_block *sb);
struct buffer_head *buf_getblk(struct super_block *sb, UINT32 sec);
void   buf_modify(struct super_block *sb, struct buffer_head *buf_bh);
void   buf_unlock(struct super_block *sb, struct buffer_head *buf_bh);
void   buf_release_all(struct super_block *sb);
void   buf_sync(struct super_block *sb);

#endif

#ifdef __cplusplus
}
#endif /* __cplusplus  */

#endif /* _EXFAT_CACHE_H */

/* end of exfat_cache.h */
