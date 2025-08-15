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

#include "exfat_cache.h"
#include "exfat_api.h"
#include "exfat.h"

/*----------------------------------------------------------------------*/
/*  Global Variable Definitions                                         */
/*----------------------------------------------------------------------*/

extern FS_STRUCT_T      fs_struct[];
extern BDEV_INFO_T      bdev_info[];

/*----------------------------------------------------------------------*/
/*  Local Variable Definitions                                          */
/*----------------------------------------------------------------------*/

extern UINT32 *__FAT_cache_buf;
extern UINT8  *FAT_cache_buf;
extern BUF_CACHE_T FAT_cache_array[];
extern BUF_CACHE_T FAT_cache_lru_list; 
extern BUF_CACHE_T FAT_cache_hash_list[];
extern DIRTY_LIST_T FAT_cache_dirty_list;

extern UINT32 *__buf_cache_buf;
extern UINT8  *buf_cache_buf;
extern BUF_CACHE_T buf_cache_array[];
extern BUF_CACHE_T buf_cache_lru_list;
extern BUF_CACHE_T buf_cache_hash_list[];
extern DIRTY_LIST_T buf_cache_dirty_list;

static INT32 buf_cache_blk_size;
static INT32 buf_cache_blk_size_bits;

/*----------------------------------------------------------------------*/
/*  Local Function Declarations                                         */
/*----------------------------------------------------------------------*/

static BUF_CACHE_T *FAT_cache_find(FS_STRUCT_T *p_fs, UINT32 sec);
static BUF_CACHE_T *FAT_cache_get(FS_STRUCT_T *p_fs, UINT32 sec);
static void FAT_cache_insert_hash(BUF_CACHE_T *bp);
static void FAT_cache_remove_hash(BUF_CACHE_T *bp);

static BUF_CACHE_T *buf_cache_find(FS_STRUCT_T *p_fs, UINT32 sec);
static BUF_CACHE_T *buf_cache_get(FS_STRUCT_T *p_fs, UINT32 sec);
static void buf_cache_insert_hash(BUF_CACHE_T *bp);
static void buf_cache_remove_hash(BUF_CACHE_T *bp);

static void push_to_mru(BUF_CACHE_T *bp, BUF_CACHE_T *list);
static void push_to_lru(BUF_CACHE_T *bp, BUF_CACHE_T *list);
static void move_to_mru(BUF_CACHE_T *bp, BUF_CACHE_T *list);
static void move_to_lru(BUF_CACHE_T *bp, BUF_CACHE_T *list);

/*======================================================================*/
/*  Cache Initialization Functions                                      */
/*======================================================================*/

INT32 buf_init(VOL_OPTS_T *opts)
{
    INT32 i;

    if (opts)
        buf_cache_blk_size = opts->BlkSize << my_log2(opts->SecSize);
    else
        buf_cache_blk_size = OPTIMAL_IO_SIZE << SECTOR_BITS;

    buf_cache_blk_size_bits = my_log2(buf_cache_blk_size);
    
    __FAT_cache_buf = (UINT32 *) MALLOC(FAT_CACHE_SIZE << buf_cache_blk_size_bits);
    if (__FAT_cache_buf == NULL) return(FFS_MEMORYERR);
    
    FAT_cache_buf = (UINT8 *) __FAT_cache_buf;

    __buf_cache_buf = (UINT32 *) MALLOC(BUF_CACHE_SIZE << buf_cache_blk_size_bits);
    if (__buf_cache_buf == NULL) return(FFS_MEMORYERR);
    
    buf_cache_buf = (UINT8 *) __buf_cache_buf;
    
    /* LRU list */    
    FAT_cache_lru_list.next = FAT_cache_lru_list.prev = &FAT_cache_lru_list;

    for (i = 0; i < FAT_CACHE_SIZE; i++) {
        FAT_cache_array[i].drv = -1;
        FAT_cache_array[i].sec = ~0;
        FAT_cache_array[i].flag = 0;       
        FAT_cache_array[i].buf_sector = FAT_cache_buf + (i << buf_cache_blk_size_bits);
        FAT_cache_array[i].prev = FAT_cache_array[i].next = NULL;
        push_to_mru(&(FAT_cache_array[i]), &FAT_cache_lru_list);
    }

    buf_cache_lru_list.next = buf_cache_lru_list.prev = &buf_cache_lru_list;

    for (i = 0; i < BUF_CACHE_SIZE; i++) {
        buf_cache_array[i].drv = -1;
        buf_cache_array[i].sec = ~0;
        buf_cache_array[i].flag = 0;       
        buf_cache_array[i].buf_sector = buf_cache_buf + (i << buf_cache_blk_size_bits);
        buf_cache_array[i].prev = buf_cache_array[i].next = NULL;
        push_to_mru(&(buf_cache_array[i]), &buf_cache_lru_list);
    }

    /* HASH list */
    if (opts)
        buf_cache_blk_size = opts->BlkSize;
    else
        buf_cache_blk_size = OPTIMAL_IO_SIZE;

    buf_cache_blk_size_bits = my_log2(buf_cache_blk_size);

    for (i = 0; i < FAT_CACHE_HASH_SIZE; i++) {
        FAT_cache_hash_list[i].drv = -1;
        FAT_cache_hash_list[i].sec = ~0;
        FAT_cache_hash_list[i].hash_next = FAT_cache_hash_list[i].hash_prev = &(FAT_cache_hash_list[i]);
    }

    for (i = 0; i < FAT_CACHE_SIZE; i++) {
        FAT_cache_insert_hash(&(FAT_cache_array[i]));
    }

    for (i = 0; i < BUF_CACHE_HASH_SIZE; i++) {
        buf_cache_hash_list[i].drv = -1;
        buf_cache_hash_list[i].sec = ~0;
        buf_cache_hash_list[i].hash_next = buf_cache_hash_list[i].hash_prev = &(buf_cache_hash_list[i]);
    }

    for (i = 0; i < BUF_CACHE_SIZE; i++) {
        buf_cache_insert_hash(&(buf_cache_array[i]));
    }

    return(FFS_SUCCESS);
} /* end of buf_init */

INT32 buf_shutdown(void)
{
    FREE(FAT_cache_buf);
    FAT_cache_buf = NULL;
    __FAT_cache_buf = NULL;
    
    FREE(buf_cache_buf);
    buf_cache_buf = NULL;
    __buf_cache_buf = NULL;
    
    return(FFS_SUCCESS);
} /* end of buf_shutdown */

/*======================================================================*/
/*  FAT Read/Write Functions                                            */
/*======================================================================*/

UINT32 FAT_read(FS_STRUCT_T *p_fs, UINT32 loc)
{
    INT32 off;
    UINT32 sec, content;
    UINT8 *fat_sector, *fat_entry;

    if (p_fs->vol_type == FAT12) {
    
        sec = p_fs->FAT1_start_sector + ((loc + (loc >> 1)) >> p_fs->p_dev->sector_size_bits);
        off = (loc + (loc >> 1)) & p_fs->p_dev->sector_size_mask;
        
        if (off == (p_fs->p_dev->sector_size-1)) {
            fat_sector = FAT_getblk(p_fs, sec);
            content  = (UINT32) fat_sector[off];
                
            fat_sector = FAT_getblk(p_fs, ++sec);
            content |= (UINT32) fat_sector[0] << 8;
        }
        else {
            fat_sector = FAT_getblk(p_fs, sec);
            fat_entry = &(fat_sector[off]);
            
            content = GET16(fat_entry);                
        }            
        
        if (loc & 1) content >>= 4;

        content &= 0x00000FFF;

        if (content >= CLUSTER_16(0x0FF8))
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }
    
    else if (p_fs->vol_type == FAT16) {

        sec = p_fs->FAT1_start_sector + (loc >> (p_fs->p_dev->sector_size_bits-1));
        off = (loc << 1) & p_fs->p_dev->sector_size_mask;

        fat_sector = FAT_getblk(p_fs, sec);
        fat_entry = &(fat_sector[off]);
        
        content = GET16_A(fat_entry);

        content &= 0x0000FFFF;

        if (content >= CLUSTER_16(0xFFF8)) 
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }

    else if (p_fs->vol_type == FAT32) {

        sec = p_fs->FAT1_start_sector + (loc >> (p_fs->p_dev->sector_size_bits-2));
        off = (loc << 2) & p_fs->p_dev->sector_size_mask;

        fat_sector = FAT_getblk(p_fs, sec);
        fat_entry = &(fat_sector[off]);

        content = GET32_A(fat_entry);
              
        content &= 0x0FFFFFFF;

        if (content >= CLUSTER_32(0x0FFFFFF8))
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }
    
    else { /* p_fs->vol_type == EXFAT */

        sec = p_fs->FAT1_start_sector + (loc >> (p_fs->p_dev->sector_size_bits-2));
        off = (loc << 2) & p_fs->p_dev->sector_size_mask;

        fat_sector = FAT_getblk(p_fs, sec);
        fat_entry = &(fat_sector[off]);

        content = GET32_A(fat_entry);
              
        if (content >= CLUSTER_32(0xFFFFFFF8))
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }

    return(CLUSTER_32(~0));
} /* end of FAT_read */

void FAT_write(FS_STRUCT_T *p_fs, UINT32 loc, UINT32 content)
{
    INT32 off;
    UINT32 sec;
    UINT8 *fat_sector, *fat_entry;

    if (p_fs->vol_type == FAT12) {
 
        content &= 0x00000FFF;

        sec = p_fs->FAT1_start_sector + ((loc + (loc >> 1)) >> p_fs->p_dev->sector_size_bits);
        off = (loc + (loc >> 1)) & p_fs->p_dev->sector_size_mask;

        fat_sector = FAT_getblk(p_fs, sec);
        
        if (loc & 1) { /* odd */

            content <<= 4;
            
            if (off == (p_fs->p_dev->sector_size-1)) {
                fat_sector[off] = (UINT8)(content | (fat_sector[off] & 0x0F));
                FAT_modify(p_fs, sec);

                fat_sector = FAT_getblk(p_fs, ++sec);
                fat_sector[0] = (UINT8)(content >> 8);
            }
            else {
                fat_entry = &(fat_sector[off]);
                content |= GET16(fat_entry) & 0x000F;
                
                SET16(fat_entry, content);
            }
        }
        else { /* even */
            fat_sector[off] = (UINT8)(content);
            
            if (off == (p_fs->p_dev->sector_size-1)) {
                fat_sector[off] = (UINT8)(content);
                FAT_modify(p_fs, sec);

                fat_sector = FAT_getblk(p_fs, ++sec);
                fat_sector[0] = (UINT8)((fat_sector[0] & 0xF0) | (content >> 8));
            }
            else {   
                fat_entry = &(fat_sector[off]);
                content |= GET16(fat_entry) & 0xF000;
                
                SET16(fat_entry, content);
            }
        }
    }            
    
    else if (p_fs->vol_type == FAT16) {

        content &= 0x0000FFFF;

        sec = p_fs->FAT1_start_sector + (loc >> (p_fs->p_dev->sector_size_bits-1));
        off = (loc << 1) & p_fs->p_dev->sector_size_mask;            

        fat_sector = FAT_getblk(p_fs, sec);
        fat_entry = &(fat_sector[off]);
        
        SET16_A(fat_entry, content);
    }

    else if (p_fs->vol_type == FAT32) {

        content &= 0x0FFFFFFF;

        sec = p_fs->FAT1_start_sector + (loc >> (p_fs->p_dev->sector_size_bits-2));
        off = (loc << 2) & p_fs->p_dev->sector_size_mask;

        fat_sector = FAT_getblk(p_fs, sec);
        fat_entry = &(fat_sector[off]);

        content |= GET32_A(fat_entry) & 0xF0000000;

        SET32_A(fat_entry, content);
    }
    
    else { /* p_fs->vol_type == EXFAT */

        sec = p_fs->FAT1_start_sector + (loc >> (p_fs->p_dev->sector_size_bits-2));
        off = (loc << 2) & p_fs->p_dev->sector_size_mask;

        fat_sector = FAT_getblk(p_fs, sec);
        fat_entry = &(fat_sector[off]);

        SET32_A(fat_entry, content);
    }

    FAT_modify(p_fs, sec);
} /* end of FAT_write */

UINT8 *FAT_getblk(FS_STRUCT_T *p_fs, UINT32 sec)
{
    INT32 off;
    BUF_CACHE_T *bp;

    off = sec & (buf_cache_blk_size - 1);
    sec -= off;
    
    bp = FAT_cache_find(p_fs, sec);
    if (bp != NULL) {
        move_to_mru(bp, &FAT_cache_lru_list);
        return(bp->buf_sector + (off << p_fs->p_dev->sector_size_bits));
    }
    
    bp = FAT_cache_get(p_fs, sec);

    FAT_cache_remove_hash(bp);
    
    bp->drv = p_fs->drv;
    bp->sec = sec;
    bp->flag = 0;
    
    FAT_cache_insert_hash(bp);
    
    multi_sector_read(p_fs, sec, bp->buf_sector, buf_cache_blk_size);

    return(bp->buf_sector + (off << p_fs->p_dev->sector_size_bits));
} /* end of FAT_getblk */

void FAT_modify(FS_STRUCT_T *p_fs, UINT32 sec)
{
    BUF_CACHE_T *bp;

    sec &= ~(buf_cache_blk_size - 1);
    
    bp = FAT_cache_find(p_fs, sec);
    if (bp != NULL) bp->flag |= DIRTYBIT;
} /* end of FAT_modify */

void FAT_release_all(FS_STRUCT_T *p_fs)
{
    BUF_CACHE_T *bp;

    bp = FAT_cache_lru_list.next;
    while (bp != &FAT_cache_lru_list) {
        if (bp->drv == p_fs->drv) {
            bp->drv = -1;
            bp->sec = ~0;
            bp->flag = 0;
        }
        bp = bp->next;
    }
} /* end of FAT_release_all */

void FAT_sync(FS_STRUCT_T *p_fs)
{
    INT32 i, next = -1, tmp, num_sectors;
    UINT32 sec;
    UINT8 *buf, *buf_next = NULL;
    BUF_CACHE_T *bp;
    DIRTY_LIST_T *dp;

    bp = &(FAT_cache_array[0]);
    dp = &(FAT_cache_dirty_list);
    
    for (i = 0; i < FAT_CACHE_SIZE; i++, bp++) {
        if ((bp->drv == p_fs->drv) && (bp->flag & DIRTYBIT)) {
            if ((next == bp->sec) && (buf_next == bp->buf_sector)) {
                /* append to the previous entry */
                dp->num_sectors += buf_cache_blk_size;
                next += buf_cache_blk_size;
                buf_next += buf_cache_blk_size << p_fs->p_dev->sector_size_bits;
            }
            else {
                if (next >= 0) {
                    if (dp->sec < p_fs->FAT1_start_sector) {
                        tmp = p_fs->FAT1_start_sector - dp->sec;
                        
                        sec = p_fs->FAT1_start_sector;
                        buf = dp->buf + (tmp << p_fs->p_dev->sector_size_bits);
                        num_sectors = dp->num_sectors - tmp;
                    }
                    else {
                    	sec = dp->sec;
                    	buf = dp->buf;
                    	num_sectors = dp->num_sectors;
                    }
                    if ((sec+num_sectors) > (p_fs->FAT1_start_sector+p_fs->num_FAT_sectors)) {
                    	num_sectors = p_fs->FAT1_start_sector + p_fs->num_FAT_sectors - sec;
                    }
                    multi_sector_write(p_fs, sec, buf, num_sectors);
                }
                /* insert a new entry */
                dp->sec = bp->sec;
                dp->buf = bp->buf_sector;
                dp->num_sectors = buf_cache_blk_size;

                next = dp->sec + buf_cache_blk_size;
                buf_next = dp->buf + (buf_cache_blk_size << p_fs->p_dev->sector_size_bits);
            }
            bp->flag &= ~(DIRTYBIT);
        } 
    } 
    if (next >= 0) {
        if (dp->sec < p_fs->FAT1_start_sector) {
            tmp = p_fs->FAT1_start_sector - dp->sec;

            sec = p_fs->FAT1_start_sector;
            buf = dp->buf + (tmp << p_fs->p_dev->sector_size_bits);
            num_sectors = dp->num_sectors - tmp;
        }
        else {
            sec = dp->sec;
            buf = dp->buf;
            num_sectors = dp->num_sectors;
        }
        if ((sec+num_sectors) > (p_fs->FAT1_start_sector+p_fs->num_FAT_sectors)) {
            num_sectors = p_fs->FAT1_start_sector + p_fs->num_FAT_sectors - sec;
        }
        multi_sector_write(p_fs, sec, buf, num_sectors);
    }
} /* end of FAT_sync */

static BUF_CACHE_T *FAT_cache_find(FS_STRUCT_T *p_fs, UINT32 sec)
{
    INT32 off;
    UINT32 blk;
    BUF_CACHE_T *bp, *hp;

    blk = sec >> buf_cache_blk_size_bits;
    off = blk & (FAT_CACHE_HASH_SIZE - 1);
    
    hp = &(FAT_cache_hash_list[off]);
    for (bp = hp->hash_next; bp != hp; bp = bp->hash_next) {
        if ((bp->drv == p_fs->drv) && (bp->sec == sec)) return(bp);
    }
    return(NULL);
} /* end of FAT_cache_find */

static BUF_CACHE_T *FAT_cache_get(FS_STRUCT_T *p_fs, UINT32 sec)
{
    INT32 tmp, num_sectors;
    UINT8 *buf;
    BUF_CACHE_T *bp;

    bp = FAT_cache_lru_list.prev;

    if (bp->flag & DIRTYBIT) {
        p_fs = &(fs_struct[bp->drv]);
        
        if (bp->sec < p_fs->FAT1_start_sector) {
            tmp = p_fs->FAT1_start_sector - bp->sec;
            
            sec = p_fs->FAT1_start_sector;
            buf = bp->buf_sector + (tmp << p_fs->p_dev->sector_size_bits);
            num_sectors = buf_cache_blk_size - tmp;
        }
        else {
            sec = bp->sec;
            buf = bp->buf_sector;
            num_sectors = buf_cache_blk_size;
        }
        if ((sec+num_sectors) > (p_fs->FAT1_start_sector+p_fs->num_FAT_sectors)) {
            num_sectors = p_fs->FAT1_start_sector + p_fs->num_FAT_sectors - sec;
        }
        multi_sector_write(p_fs, sec, buf, num_sectors);
    }
    
    move_to_mru(bp, &FAT_cache_lru_list);
    return(bp);
} /* end of FAT_cache_get */

static void FAT_cache_insert_hash(BUF_CACHE_T *bp)
{
    INT32 off;
    UINT32 blk;
    BUF_CACHE_T *hp;

    blk = bp->sec >> buf_cache_blk_size_bits;
    off = blk & (FAT_CACHE_HASH_SIZE-1);

    hp = &(FAT_cache_hash_list[off]);
    bp->hash_next = hp->hash_next;
    bp->hash_prev = hp;
    hp->hash_next->hash_prev = bp;
    hp->hash_next = bp;
} /* end of FAT_cache_insert_hash */

static void FAT_cache_remove_hash(BUF_CACHE_T *bp)
{
    (bp->hash_prev)->hash_next = bp->hash_next;
    (bp->hash_next)->hash_prev = bp->hash_prev;
} /* end of FAT_cache_remove_hash */

/*======================================================================*/
/*  Buffer Read/Write Functions                                         */
/*======================================================================*/

UINT8 *buf_getblk(FS_STRUCT_T *p_fs, UINT32 sec)
{
    INT32 off;
    BUF_CACHE_T *bp;

    off = sec & (buf_cache_blk_size - 1);
    sec -= off;
    
    bp = buf_cache_find(p_fs, sec);
    if (bp != NULL) {
        move_to_mru(bp, &buf_cache_lru_list);
        return(bp->buf_sector + (off << p_fs->p_dev->sector_size_bits));
    }
    
    bp = buf_cache_get(p_fs, sec);

    buf_cache_remove_hash(bp);
    
    bp->drv = p_fs->drv;
    bp->sec = sec;
    bp->flag = 0;
    
    buf_cache_insert_hash(bp);
    
    multi_sector_read(p_fs, sec, bp->buf_sector, buf_cache_blk_size);
    
    return(bp->buf_sector + (off << p_fs->p_dev->sector_size_bits));

} /* end of buf_getblk */

void buf_modify(FS_STRUCT_T *p_fs, UINT32 sec)
{
    BUF_CACHE_T *bp;

    sec &= ~(buf_cache_blk_size - 1);
    
    bp = buf_cache_find(p_fs, sec);
    if (bp != NULL) bp->flag |= DIRTYBIT;
} /* end of buf_modify */

void buf_lock(FS_STRUCT_T *p_fs, UINT32 sec)
{
    BUF_CACHE_T *bp;

    sec &= ~(buf_cache_blk_size - 1);
    
    bp = buf_cache_find(p_fs, sec);
    if (bp != NULL) bp->flag |= LOCKBIT;
    
} /* end of buf_lock */

void buf_unlock(FS_STRUCT_T *p_fs, UINT32 sec)
{
    BUF_CACHE_T *bp;

    sec &= ~(buf_cache_blk_size - 1);
    
    bp = buf_cache_find(p_fs, sec);
    if (bp != NULL) bp->flag &= ~(LOCKBIT);
} /* end of buf_unlock */

void buf_release(FS_STRUCT_T *p_fs, UINT32 sec)
{
    INT32 tmp, num_sectors;
    UINT8 *buf;
    BUF_CACHE_T *bp;

    sec &= ~(buf_cache_blk_size - 1);

    bp = buf_cache_find(p_fs, sec);
    if (bp != NULL) {
        if (bp->flag & DIRTYBIT) {
            if (sec < p_fs->root_start_sector) {
                tmp = p_fs->root_start_sector - sec;

                sec = p_fs->root_start_sector;
                buf = bp->buf_sector + (tmp << p_fs->p_dev->sector_size_bits);
                num_sectors = buf_cache_blk_size - tmp;
            }
            else {
                buf = bp->buf_sector;
                num_sectors = buf_cache_blk_size;
            }
            if ((sec+num_sectors) > (p_fs->PBR_sector+p_fs->num_sectors)) {
                num_sectors = p_fs->PBR_sector + p_fs->num_sectors - sec;
            }
            multi_sector_write(p_fs, sec, buf, num_sectors);
        }
        bp->drv = -1;
        bp->sec = ~0;
        bp->flag = 0;
        move_to_lru(bp, &buf_cache_lru_list);
    }
} /* end of buf_release */

void buf_release_all(FS_STRUCT_T *p_fs)
{
    BUF_CACHE_T *bp;

    bp = buf_cache_lru_list.next;
    while (bp != &buf_cache_lru_list) {
        if (bp->drv == p_fs->drv) {
            bp->drv = -1;
            bp->sec = ~0;
            bp->flag = 0;
        }
        bp = bp->next;
    }
    
} /* end of buf_release_all */

void buf_sync(FS_STRUCT_T *p_fs)
{
    INT32 i, next = -1, tmp, num_sectors;
    UINT32 sec;
    UINT8 *buf, *buf_next = NULL;
    BUF_CACHE_T *bp;
    DIRTY_LIST_T *dp;

    bp = &(buf_cache_array[0]);
    dp = &(buf_cache_dirty_list);
    
    for (i = 0; i < BUF_CACHE_SIZE; i++, bp++) {
        if ((bp->drv == p_fs->drv) && (bp->flag & DIRTYBIT)) {
            if ((next == bp->sec) && (buf_next == bp->buf_sector)) {
                /* append to the previous entry */
                dp->num_sectors += buf_cache_blk_size;
                next += buf_cache_blk_size;
                buf_next += buf_cache_blk_size << p_fs->p_dev->sector_size_bits;
            }
            else {
                if (next >= 0) {
                    if (dp->sec < p_fs->root_start_sector) {
                        tmp = p_fs->root_start_sector - dp->sec;
                        
                        sec = p_fs->root_start_sector;
                        buf = dp->buf + (tmp << p_fs->p_dev->sector_size_bits);
                        num_sectors = dp->num_sectors - tmp;
                    }
                    else {
                    	sec = dp->sec;
                    	buf = dp->buf;
                    	num_sectors = dp->num_sectors;
                    }
                    if ((sec+num_sectors) > (p_fs->PBR_sector+p_fs->num_sectors)) {
                        num_sectors = p_fs->PBR_sector + p_fs->num_sectors - sec;
                    }
                    multi_sector_write(p_fs, sec, buf, num_sectors);
                }
                /* insert a new entry */
                dp->sec = bp->sec;
                dp->buf = bp->buf_sector;
                dp->num_sectors = buf_cache_blk_size;

                next = dp->sec + buf_cache_blk_size;
                buf_next = dp->buf + (buf_cache_blk_size << p_fs->p_dev->sector_size_bits);
            }
            bp->flag &= ~(DIRTYBIT);
        } 
    } 
    if (next >= 0) {
        if (dp->sec < p_fs->root_start_sector) {
            tmp = p_fs->root_start_sector - dp->sec;

            sec = p_fs->root_start_sector;
            buf = dp->buf + (tmp << p_fs->p_dev->sector_size_bits);
            num_sectors = dp->num_sectors - tmp;
        }
        else {
            sec = dp->sec;
            buf = dp->buf;
            num_sectors = dp->num_sectors;
        }
        if ((sec+num_sectors) > (p_fs->PBR_sector+p_fs->num_sectors)) {
            num_sectors = p_fs->PBR_sector + p_fs->num_sectors - sec;
        }
        multi_sector_write(p_fs, sec, buf, num_sectors);
    }
} /* end of buf_sync */

static BUF_CACHE_T *buf_cache_find(FS_STRUCT_T *p_fs, UINT32 sec)
{
    INT32 off;
    UINT32 blk;
    BUF_CACHE_T *bp, *hp;

    blk = sec >> buf_cache_blk_size_bits;
    off = blk & (BUF_CACHE_HASH_SIZE - 1);
    
    hp = &(buf_cache_hash_list[off]);
    for (bp = hp->hash_next; bp != hp; bp = bp->hash_next) {
        if ((bp->drv == p_fs->drv) && (bp->sec == sec)) return(bp);
    }
    return(NULL);
} /* end of buf_cache_find */

static BUF_CACHE_T *buf_cache_get(FS_STRUCT_T *p_fs, UINT32 sec)
{
    INT32 tmp, num_sectors;
    UINT8 *buf;
    BUF_CACHE_T *bp;

    bp = buf_cache_lru_list.prev;
    while (bp->flag & LOCKBIT) bp = bp->prev;

    if (bp->flag & DIRTYBIT) {
        p_fs = &(fs_struct[bp->drv]);
        
        if (bp->sec < p_fs->root_start_sector) {
            tmp = p_fs->root_start_sector - bp->sec;
            
            sec = p_fs->root_start_sector;
            buf = bp->buf_sector + (tmp << p_fs->p_dev->sector_size_bits);
            num_sectors = buf_cache_blk_size - tmp;
        }
        else {
            sec = bp->sec;
            buf = bp->buf_sector;
            num_sectors = buf_cache_blk_size;
        }
        if ((sec+num_sectors) > (p_fs->PBR_sector+p_fs->num_sectors)) {
            num_sectors = p_fs->PBR_sector + p_fs->num_sectors - sec;
        }
        multi_sector_write(p_fs, sec, buf, num_sectors);
    }
    
    move_to_mru(bp, &buf_cache_lru_list);
    return(bp);
} /* end of buf_cache_get */

static void buf_cache_insert_hash(BUF_CACHE_T *bp)
{
    INT32 off;
    UINT32 blk;
    BUF_CACHE_T *hp;

    blk = bp->sec >> buf_cache_blk_size_bits;
    off = blk & (BUF_CACHE_HASH_SIZE-1);

    hp = &(buf_cache_hash_list[off]);
    bp->hash_next = hp->hash_next;
    bp->hash_prev = hp;
    hp->hash_next->hash_prev = bp;
    hp->hash_next = bp;
} /* end of buf_cache_insert_hash */

static void buf_cache_remove_hash(BUF_CACHE_T *bp)
{
    (bp->hash_prev)->hash_next = bp->hash_next;
    (bp->hash_next)->hash_prev = bp->hash_prev;
} /* end of buf_cache_remove_hash */

/*======================================================================*/
/*  Local Function Definitions                                          */
/*======================================================================*/

static void push_to_mru(BUF_CACHE_T *bp, BUF_CACHE_T *list)
{
    bp->next = list->next;
    bp->prev = list;
    list->next->prev = bp;
    list->next = bp;
} /* end of buf_cache_push_to_mru */

static void push_to_lru(BUF_CACHE_T *bp, BUF_CACHE_T *list)
{
    bp->prev = list->prev;
    bp->next = list;
    list->prev->next = bp;
    list->prev = bp;
} /* end of buf_cache_push_to_lru */

static void move_to_mru(BUF_CACHE_T *bp, BUF_CACHE_T *list)
{
    bp->prev->next = bp->next;
    bp->next->prev = bp->prev;
    push_to_mru(bp, list);
} /* end of buf_cache_move_to_mru */

static void move_to_lru(BUF_CACHE_T *bp, BUF_CACHE_T *list)
{
    bp->prev->next = bp->next;
    bp->next->prev = bp->prev;
    push_to_lru(bp, list);
} /* end of buf_cache_move_to_lru */

/* end of exfat_cache.c */
