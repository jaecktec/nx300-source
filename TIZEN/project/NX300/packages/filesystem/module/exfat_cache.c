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
#include "exfat_super.h"
#include "exfat.h"

/*----------------------------------------------------------------------*/
/*  Global Variable Definitions                                         */
/*----------------------------------------------------------------------*/

extern FS_STRUCT_T      fs_struct[];
extern struct semaphore f_sem;
extern struct semaphore b_sem;

/*----------------------------------------------------------------------*/
/*  Local Variable Definitions                                          */
/*----------------------------------------------------------------------*/

#if (FFS_CONFIG_CACHE_ENABLED == 1)
extern BUF_CACHE_T      FAT_cache_array[];
extern BUF_CACHE_T      FAT_cache_lru_list; 
extern BUF_CACHE_T      FAT_cache_hash_list[];

extern BUF_CACHE_T      buf_cache_array[];
extern BUF_CACHE_T      buf_cache_lru_list;
extern BUF_CACHE_T      buf_cache_hash_list[];
#endif

/*----------------------------------------------------------------------*/
/*  Local Function Declarations                                         */
/*----------------------------------------------------------------------*/

#if (FFS_CONFIG_CACHE_ENABLED == 1)

static UINT8 *__FAT_getblk(struct super_block *sb, UINT32 sec);

static UINT8 *FAT_getblk(struct super_block *sb, UINT32 sec);
static void FAT_modify(struct super_block *sb, UINT32 sec);
static void FAT_unlock(struct super_block *sb, UINT32 sec);
static BUF_CACHE_T *FAT_cache_find(struct super_block *sb, UINT32 sec);
static BUF_CACHE_T *FAT_cache_get(struct super_block *sb, UINT32 sec);
static void FAT_cache_insert_hash(struct super_block *sb, BUF_CACHE_T *bp);
static void FAT_cache_remove_hash(BUF_CACHE_T *bp);

static UINT8 *__buf_getblk(struct super_block *sb, UINT32 sec);

static BUF_CACHE_T *buf_cache_find(struct super_block *sb, UINT32 sec);
static BUF_CACHE_T *buf_cache_get(struct super_block *sb, UINT32 sec);
static void buf_cache_insert_hash(struct super_block *sb, BUF_CACHE_T *bp);
static void buf_cache_remove_hash(BUF_CACHE_T *bp);

static void push_to_mru(BUF_CACHE_T *bp, BUF_CACHE_T *list);
static void push_to_lru(BUF_CACHE_T *bp, BUF_CACHE_T *list);
static void move_to_mru(BUF_CACHE_T *bp, BUF_CACHE_T *list);
static void move_to_lru(BUF_CACHE_T *bp, BUF_CACHE_T *list);

#else

static struct buffer_head *FAT_getblk(struct super_block *sb, UINT32 sec);
static void FAT_modify(struct super_block *sb, struct buffer_head *fat_bh);
static void FAT_unlock(struct super_block *sb, struct buffer_head *fat_bh);

#endif

/*======================================================================*/
/*  Cache Initialization Functions                                      */
/*======================================================================*/

INT32 buf_init()
{
#if (FFS_CONFIG_CACHE_ENABLED == 1)
    INT32 i;

    /* LRU list */    
    FAT_cache_lru_list.next = FAT_cache_lru_list.prev = &FAT_cache_lru_list;

    for (i = 0; i < FAT_CACHE_SIZE; i++) {
        FAT_cache_array[i].drv = -1;
        FAT_cache_array[i].sec = ~0;
        FAT_cache_array[i].flag = 0;       
        FAT_cache_array[i].buf_bh = NULL;
        FAT_cache_array[i].prev = FAT_cache_array[i].next = NULL;
        push_to_mru(&(FAT_cache_array[i]), &FAT_cache_lru_list);
    }

    buf_cache_lru_list.next = buf_cache_lru_list.prev = &buf_cache_lru_list;

    for (i = 0; i < BUF_CACHE_SIZE; i++) {
        buf_cache_array[i].drv = -1;
        buf_cache_array[i].sec = ~0;
        buf_cache_array[i].flag = 0;       
        buf_cache_array[i].buf_bh = NULL;
        buf_cache_array[i].prev = buf_cache_array[i].next = NULL;
        push_to_mru(&(buf_cache_array[i]), &buf_cache_lru_list);
    }

    /* HASH list */
    for (i = 0; i < FAT_CACHE_HASH_SIZE; i++) {
        FAT_cache_hash_list[i].drv = -1;
        FAT_cache_hash_list[i].sec = ~0;
        FAT_cache_hash_list[i].hash_next = FAT_cache_hash_list[i].hash_prev = &(FAT_cache_hash_list[i]);
    }

    for (i = 0; i < FAT_CACHE_SIZE; i++) {
        FAT_cache_insert_hash(NULL, &(FAT_cache_array[i]));
    }

    for (i = 0; i < BUF_CACHE_HASH_SIZE; i++) {
        buf_cache_hash_list[i].drv = -1;
        buf_cache_hash_list[i].sec = ~0;
        buf_cache_hash_list[i].hash_next = buf_cache_hash_list[i].hash_prev = &(buf_cache_hash_list[i]);
    }

    for (i = 0; i < BUF_CACHE_SIZE; i++) {
        buf_cache_insert_hash(NULL, &(buf_cache_array[i]));
    }
#endif

    return(FFS_SUCCESS);
} /* end of buf_init */

INT32 buf_shutdown(void)
{
    return(FFS_SUCCESS);
} /* end of buf_shutdown */

/*======================================================================*/
/*  FAT Read/Write Functions                                            */
/*======================================================================*/

#if (FFS_CONFIG_CACHE_ENABLED == 1)

UINT32 FAT_read(struct super_block *sb, UINT32 loc)
{
    INT32 off;
    UINT32 sec, content;
    UINT8 *fat_sector, *fat_entry;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (p_fs->vol_type == FAT12) {
    
        sec = p_fs->FAT1_start_sector + ((loc + (loc >> 1)) >> p_bd->sector_size_bits);
        off = (loc + (loc >> 1)) & p_bd->sector_size_mask;

        fat_sector = FAT_getblk(sb, sec);
        if (!fat_sector) {
			pr_info("%s: fat_sector is NULL \n", __func__);
			return -1;
        }
		
        if (off == (p_bd->sector_size-1)) {
            content = (UINT32) fat_sector[off];
            FAT_unlock(sb, sec);
                
            fat_sector = FAT_getblk(sb, ++sec);
            content |= (UINT32) fat_sector[0] << 8;
        }
        else {
            fat_entry = &(fat_sector[off]);
            
            content = GET16(fat_entry);
        }            

        FAT_unlock(sb, sec);                
        
        if (loc & 1) content >>= 4;

        content &= 0x00000FFF;

        if (content >= CLUSTER_16(0x0FF8))
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }
    
    else if (p_fs->vol_type == FAT16) {

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-1));
        off = (loc << 1) & p_bd->sector_size_mask;

        fat_sector = FAT_getblk(sb, sec);
        if (!fat_sector) {
			pr_info("%s: fat_sector is NULL \n", __func__);
			return -1;
        }
		
        fat_entry = &(fat_sector[off]);
        
        content = GET16_A(fat_entry);
        FAT_unlock(sb, sec);

        content &= 0x0000FFFF;

        if (content >= CLUSTER_16(0xFFF8)) 
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }

    else if (p_fs->vol_type == FAT32) {

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-2));
        off = (loc << 2) & p_bd->sector_size_mask;

        fat_sector = FAT_getblk(sb, sec);
        if (!fat_sector) {
			pr_info("%s: fat_sector is NULL \n", __func__);
			return -1;
        }
		
        fat_entry = &(fat_sector[off]);

        content = GET32_A(fat_entry);
        FAT_unlock(sb, sec);
              
        content &= 0x0FFFFFFF;

        if (content >= CLUSTER_32(0x0FFFFFF8))
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }
    
    else { /* p_fs->vol_type == EXFAT */

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-2));
        off = (loc << 2) & p_bd->sector_size_mask;

        fat_sector = FAT_getblk(sb, sec);
        if (!fat_sector) {
			pr_info("%s: fat_sector is NULL \n", __func__);
			return -1;
        }
		
        fat_entry = &(fat_sector[off]);

        content = GET32_A(fat_entry);
        FAT_unlock(sb, sec);
              
        if (content >= CLUSTER_32(0xFFFFFFF8))
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }

    return(CLUSTER_32(~0));
} /* end of FAT_read */

void FAT_write(struct super_block *sb, UINT32 loc, UINT32 content)
{
    INT32 off;
    UINT32 sec;
    UINT8 *fat_sector, *fat_entry;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (p_fs->vol_type == FAT12) {
 
        content &= 0x00000FFF;

        sec = p_fs->FAT1_start_sector + ((loc + (loc >> 1)) >> p_bd->sector_size_bits);
        off = (loc + (loc >> 1)) & p_bd->sector_size_mask;

        fat_sector = FAT_getblk(sb, sec);
        if (!fat_sector) {
			pr_info("%s: fat_sector is NULL \n", __func__);
			return;
        }
        
        if (loc & 1) { /* odd */

            content <<= 4;
            
            if (off == (p_bd->sector_size-1)) {
                fat_sector[off] = (UINT8)(content | (fat_sector[off] & 0x0F));
                FAT_modify(sb, sec);

                fat_sector = FAT_getblk(sb, ++sec);
				if (!fat_sector) {
					pr_info("%s: fat_sector is NULL \n", __func__);
					return;
				}
				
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
            
            if (off == (p_bd->sector_size-1)) {
                fat_sector[off] = (UINT8)(content);
                FAT_modify(sb, sec);

                fat_sector = FAT_getblk(sb, ++sec);
				if (!fat_sector) {
					pr_info("%s: fat_sector is NULL \n", __func__);	
					return;
				}
				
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

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-1));
        off = (loc << 1) & p_bd->sector_size_mask;            

        fat_sector = FAT_getblk(sb, sec);
        if (!fat_sector) {
			pr_info("%s: fat_sector is NULL \n", __func__);
			return;
        }
		
        fat_entry = &(fat_sector[off]);
        
        SET16_A(fat_entry, content);
    }

    else if (p_fs->vol_type == FAT32) {

        content &= 0x0FFFFFFF;

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-2));
        off = (loc << 2) & p_bd->sector_size_mask;

        fat_sector = FAT_getblk(sb, sec);
        if (!fat_sector) {
			pr_info("%s: fat_sector is NULL \n", __func__);
			return;
        }
		
        fat_entry = &(fat_sector[off]);

        content |= GET32_A(fat_entry) & 0xF0000000;

        SET32_A(fat_entry, content);
    }
    
    else { /* p_fs->vol_type == EXFAT */

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-2));
        off = (loc << 2) & p_bd->sector_size_mask;

        fat_sector = FAT_getblk(sb, sec);
        if (!fat_sector) {
			pr_info("%s: fat_sector is NULL \n", __func__);
			return;
        }
		
        fat_entry = &(fat_sector[off]);

        SET32_A(fat_entry, content);
    }

    FAT_modify(sb, sec);
} /* end of FAT_write */

static UINT8 *FAT_getblk(struct super_block *sb, UINT32 sec)
{
    UINT8 *buf;
    
    sm_P(&f_sem);
        
    buf = __FAT_getblk(sb, sec);
    
    sm_V(&f_sem);
    
    return(buf);
} /* end of buf_getblk */

static UINT8 *__FAT_getblk(struct super_block *sb, UINT32 sec)
{
    BUF_CACHE_T *bp;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    bp = FAT_cache_find(sb, sec);
    if (bp != NULL) {
        bp->flag |= LOCKBIT;                // lock
        move_to_mru(bp, &FAT_cache_lru_list);
        return((UINT8 *) bp->buf_bh->b_data);
    }

    bp = FAT_cache_get(sb, sec);

    FAT_cache_remove_hash(bp);
    
    bp->drv = p_fs->drv;
    bp->sec = sec;
    bp->flag = LOCKBIT;                     // lock
    
    FAT_cache_insert_hash(sb, bp);

    if (sector_read(sb, sec, &(bp->buf_bh), 1) != FFS_SUCCESS) {
		pr_info("%s: sector_read failed \n", __func__);
		FAT_cache_remove_hash(bp);
		bp->drv = -1;
		bp->sec = ~0;
		bp->flag = 0;
		bp->buf_bh = NULL;		

		move_to_lru(bp, &FAT_cache_lru_list);
		return NULL;
    }

    return((UINT8 *) bp->buf_bh->b_data);
} /* end of FAT_getblk */

static void FAT_modify(struct super_block *sb, UINT32 sec)
{
    BUF_CACHE_T *bp;

    sm_P(&f_sem);

    bp = FAT_cache_find(sb, sec);
    if (bp != NULL) bp->flag = DIRTYBIT;    // modify and unlock
        
    sb->s_dirt = 1;

    sm_V(&f_sem);
} /* end of FAT_modify */

static void FAT_unlock(struct super_block *sb, UINT32 sec)
{
    BUF_CACHE_T *bp;

    sm_P(&f_sem);

    bp = FAT_cache_find(sb, sec);
    if (bp != NULL) bp->flag &= ~(LOCKBIT); // unlock

    sm_V(&f_sem);
} /* end of buf_unlock */

void FAT_release_all(struct super_block *sb)
{
	BUF_CACHE_T *bp;
	FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

	sm_P(&f_sem);

	bp = FAT_cache_lru_list.next;
	while (bp != &FAT_cache_lru_list) {
		if (bp->drv == p_fs->drv) {
			bp->drv = -1;
			bp->sec = ~0;
			bp->flag = 0;                   // clear and unlock

			if(bp->buf_bh) {
				brelse(bp->buf_bh);  
				bp->buf_bh = NULL;
			}
			else {
				pr_info("%s: buf_bh is null \n", __func__);
			}
		}
		bp = bp->next;
	}

	sm_V(&f_sem);
} /* end of FAT_release_all */

void FAT_sync(struct super_block *sb)
{
    BUF_CACHE_T *bp;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    sm_P(&f_sem);

    bp = FAT_cache_lru_list.prev;
    while (bp != &FAT_cache_lru_list) {
        if ((bp->drv == p_fs->drv) && (bp->flag & DIRTYBIT)) {
            sector_write(sb, bp->sec, bp->buf_bh, 0);
            bp->flag &= ~(DIRTYBIT);        // clear
        }
        bp = bp->prev;
    }
    
    sm_V(&f_sem);
} /* end of FAT_sync */

static BUF_CACHE_T *FAT_cache_find(struct super_block *sb, UINT32 sec)
{
    INT32 off;
    BUF_CACHE_T *bp, *hp;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    off = (sec + (sec >> p_fs->sectors_per_clu_bits)) & (FAT_CACHE_HASH_SIZE - 1);
    
    hp = &(FAT_cache_hash_list[off]);
    for (bp = hp->hash_next; bp != hp; bp = bp->hash_next) {
        if ((bp->drv == p_fs->drv) && (bp->sec == sec)) {
            if (!p_fs->dev_ejected) touch_buffer(bp->buf_bh);
            return(bp);
        }
    }
    return(NULL);
} /* end of FAT_cache_find */

static BUF_CACHE_T *FAT_cache_get(struct super_block *sb, UINT32 sec)
{
    BUF_CACHE_T *bp;

    bp = FAT_cache_lru_list.prev;

    if (bp->flag & DIRTYBIT) {
        sector_write(fs_struct[bp->drv].sb, bp->sec, bp->buf_bh, 0);
    }

	if(bp->buf_bh) {
	    brelse(bp->buf_bh);
	    bp->buf_bh = NULL;
	}
	else {
		pr_info("%s: buf_bh is null \n", __func__);
	}
	
    move_to_mru(bp, &FAT_cache_lru_list);
    return(bp);
} /* end of FAT_cache_get */

static void FAT_cache_insert_hash(struct super_block *sb, BUF_CACHE_T *bp)
{
    INT32 off;
    BUF_CACHE_T *hp;
    FS_INFO_T *p_fs;

    if (sb) {
        p_fs = &(EXFAT_SB(sb)->fs_info);
        off = (bp->sec + (bp->sec >> p_fs->sectors_per_clu_bits)) & (FAT_CACHE_HASH_SIZE-1);
    }
    else {
        off = bp->sec & (FAT_CACHE_HASH_SIZE-1);
    }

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

#else /* (FFS_CONFIG_CACHE_ENABLED == 0) */

UINT32 FAT_read(struct super_block *sb, UINT32 loc)
{
    INT32 off;
    UINT32 sec, content;
    UINT8 *fat_sector, *fat_entry;
    struct buffer_head *fat_bh;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (p_fs->vol_type == FAT12) {
    
        sec = p_fs->FAT1_start_sector + ((loc + (loc >> 1)) >> p_bd->sector_size_bits);
        off = (loc + (loc >> 1)) & p_bd->sector_size_mask;

        fat_bh = FAT_getblk(sb, sec);
        fat_sector = (UINT8 *) fat_bh->b_data;
        
        if (off == (p_bd->sector_size-1)) {
            content = (UINT32) fat_sector[off];
            FAT_unlock(sb, fat_bh);
                
            fat_bh = FAT_getblk(sb, ++sec);
            fat_sector = (UINT8 *) fat_bh->b_data;
            content |= (UINT32) fat_sector[0] << 8;
        }
        else {
            fat_entry = &(fat_sector[off]);
            
            content = GET16(fat_entry);
        }            

        FAT_unlock(sb, fat_bh);                
        
        if (loc & 1) content >>= 4;

        content &= 0x00000FFF;

        if (content >= CLUSTER_16(0x0FF8))
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }
    
    else if (p_fs->vol_type == FAT16) {

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-1));
        off = (loc << 1) & p_bd->sector_size_mask;

        fat_bh = FAT_getblk(sb, sec);
        fat_sector = (UINT8 *) fat_bh->b_data;
        fat_entry = &(fat_sector[off]);
        
        content = GET16_A(fat_entry);
        FAT_unlock(sb, fat_bh);

        content &= 0x0000FFFF;

        if (content >= CLUSTER_16(0xFFF8)) 
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }

    else if (p_fs->vol_type == FAT32) {

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-2));
        off = (loc << 2) & p_bd->sector_size_mask;

        fat_bh = FAT_getblk(sb, sec);
        fat_sector = (UINT8 *) fat_bh->b_data;
        fat_entry = &(fat_sector[off]);

        content = GET32_A(fat_entry);
        FAT_unlock(sb, fat_bh);
              
        content &= 0x0FFFFFFF;

        if (content >= CLUSTER_32(0x0FFFFFF8))
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }
    
    else { /* p_fs->vol_type == EXFAT */

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-2));
        off = (loc << 2) & p_bd->sector_size_mask;

        fat_bh = FAT_getblk(sb, sec);
        fat_sector = (UINT8 *) fat_bh->b_data;
        fat_entry = &(fat_sector[off]);

        content = GET32_A(fat_entry);
        FAT_unlock(sb, fat_bh);
              
        if (content >= CLUSTER_32(0xFFFFFFF8))
            return(CLUSTER_32(~0)); // return 0xFFFFFFFF to simplify code
        else 
            return(CLUSTER_32(content));
    }

    return(CLUSTER_32(~0));
} /* end of FAT_read */

void FAT_write(struct super_block *sb, UINT32 loc, UINT32 content)
{
    INT32 off;
    UINT32 sec;
    UINT8 *fat_sector, *fat_entry;
    struct buffer_head *fat_bh;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (p_fs->vol_type == FAT12) {
 
        content &= 0x00000FFF;

        sec = p_fs->FAT1_start_sector + ((loc + (loc >> 1)) >> p_bd->sector_size_bits);
        off = (loc + (loc >> 1)) & p_bd->sector_size_mask;

        fat_bh = FAT_getblk(sb, sec);
        fat_sector = (UINT8 *) fat_bh->b_data;
        
        if (loc & 1) { /* odd */

            content <<= 4;
            
            if (off == (p_bd->sector_size-1)) {
                fat_sector[off] = (UINT8)(content | (fat_sector[off] & 0x0F));
                FAT_modify(sb, fat_bh);

                fat_bh = FAT_getblk(sb, ++sec);
                fat_sector = (UINT8 *) fat_bh->b_data;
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
            
            if (off == (p_bd->sector_size-1)) {
                fat_sector[off] = (UINT8)(content);
                FAT_modify(sb, fat_bh);

                fat_bh = FAT_getblk(sb, ++sec);
                fat_sector = (UINT8 *) fat_bh->b_data;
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

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-1));
        off = (loc << 1) & p_bd->sector_size_mask;            

        fat_bh = FAT_getblk(sb, sec);
        fat_sector = (UINT8 *) fat_bh->b_data;
        fat_entry = &(fat_sector[off]);
        
        SET16_A(fat_entry, content);
    }

    else if (p_fs->vol_type == FAT32) {

        content &= 0x0FFFFFFF;

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-2));
        off = (loc << 2) & p_bd->sector_size_mask;

        fat_bh = FAT_getblk(sb, sec);
        fat_sector = (UINT8 *) fat_bh->b_data;
        fat_entry = &(fat_sector[off]);

        content |= GET32_A(fat_entry) & 0xF0000000;

        SET32_A(fat_entry, content);
    }
    
    else { /* p_fs->vol_type == EXFAT */

        sec = p_fs->FAT1_start_sector + (loc >> (p_bd->sector_size_bits-2));
        off = (loc << 2) & p_bd->sector_size_mask;

        fat_bh = FAT_getblk(sb, sec);
        fat_sector = (UINT8 *) fat_bh->b_data;
        fat_entry = &(fat_sector[off]);

        SET32_A(fat_entry, content);
    }

    FAT_modify(sb, fat_bh);
} /* end of FAT_write */

static struct buffer_head *FAT_getblk(struct super_block *sb, UINT32 sec)
{
    struct buffer_head *fat_bh;
    
    sector_read(sb, sec, &fat_bh, 1);               // lock
    return(fat_bh);
} /* end of buf_getblk */

static void FAT_modify(struct super_block *sb, struct buffer_head *fat_bh)
{
    sector_write(sb, fat_bh->b_blocknr, fat_bh, 0); // modify and unlock
    brelse(fat_bh);

    sb->s_dirt = 1;
} /* end of FAT_modify */

static void FAT_unlock(struct super_block *sb, struct buffer_head *fat_bh)
{
    brelse(fat_bh);                                 // unlock
} /* end of buf_unlock */

void FAT_release_all(struct super_block *sb)
{
}

void FAT_sync(struct super_block *sb)
{
}

#endif

/*======================================================================*/
/*  Buffer Read/Write Functions                                         */
/*======================================================================*/

#if (FFS_CONFIG_CACHE_ENABLED == 1)

UINT8 *buf_getblk(struct super_block *sb, UINT32 sec)
{
    UINT8 *buf;
    
    sm_P(&b_sem);
        
    buf = __buf_getblk(sb, sec);
    
    sm_V(&b_sem);
    
    return(buf);
} /* end of buf_getblk */

static UINT8 *__buf_getblk(struct super_block *sb, UINT32 sec)
{
    INT32 i, block_size;
    BUF_CACHE_T *bp;
    struct buffer_head *tmp_bh = NULL;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    bp = buf_cache_find(sb, sec);
    if (bp != NULL) {
        bp->flag |= LOCKBIT;                // lock
        move_to_mru(bp, &buf_cache_lru_list);
        return((UINT8 *) bp->buf_bh->b_data);
    }
    
    if (sec < p_fs->data_start_sector) {
        if (sec == p_fs->root_start_sector) {
            tmp_bh = sb_find_get_block(sb, sec);
            if ((tmp_bh == NULL) || !buffer_uptodate(tmp_bh)) {
                block_size = p_fs->data_start_sector - p_fs->root_start_sector;
                for (i = 0; i < block_size; i++)
                    sb_breadahead(sb, sec+i);
            }
            brelse(tmp_bh);
        }
    }
    else {
        if (((sec - p_fs->data_start_sector) & (p_fs->sectors_per_clu - 1)) == 0) {
            tmp_bh = sb_find_get_block(sb, sec);
            if ((tmp_bh == NULL) || !buffer_uptodate(tmp_bh)) {
                block_size = p_fs->sectors_per_clu;
                for (i = 0; i < block_size; i++)
                    sb_breadahead(sb, sec+i);
            }
            brelse(tmp_bh);
        }
    }
    
    bp = buf_cache_get(sb, sec);

    buf_cache_remove_hash(bp);
    
    bp->drv = p_fs->drv;
    bp->sec = sec;
    bp->flag = LOCKBIT;                     // lock
    
    buf_cache_insert_hash(sb, bp);

    sector_read(sb, sec, &(bp->buf_bh), 1);

    return((UINT8 *) bp->buf_bh->b_data);

} /* end of __buf_getblk */

void buf_modify(struct super_block *sb, UINT32 sec)
{
    BUF_CACHE_T *bp;

    sm_P(&b_sem);

    bp = buf_cache_find(sb, sec);
    if (bp != NULL) bp->flag = DIRTYBIT;    // modify and unlock

    sb->s_dirt = 1;
    
    sm_V(&b_sem);
} /* end of buf_modify */

void buf_unlock(struct super_block *sb, UINT32 sec)
{
    BUF_CACHE_T *bp;

    sm_P(&b_sem);
    
    bp = buf_cache_find(sb, sec);
    if (bp != NULL) bp->flag &= ~(LOCKBIT); // unlock
        
    sm_V(&b_sem);
} /* end of buf_unlock */

void buf_release(struct super_block *sb, UINT32 sec)
{
	BUF_CACHE_T *bp;

	sm_P(&b_sem);

	bp = buf_cache_find(sb, sec);
	if (bp != NULL) {
		bp->drv = -1;
		bp->sec = ~0;
		bp->flag = 0;                       // clear and unlock        

		if(bp->buf_bh) {
			brelse(bp->buf_bh);
			bp->buf_bh = NULL;
		}
		else {
			pr_info("%s: buf_bh is null \n", __func__);
		}

		move_to_lru(bp, &buf_cache_lru_list);
	}

	sm_V(&b_sem);
} /* end of buf_release */

void buf_release_all(struct super_block *sb)
{
	BUF_CACHE_T *bp;
	FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

	sm_P(&b_sem);

	bp = buf_cache_lru_list.next;
	while (bp != &buf_cache_lru_list) {
		if (bp->drv == p_fs->drv) {
			bp->drv = -1;
			bp->sec = ~0;
			bp->flag = 0;                   // clear and unlock

			if(bp->buf_bh) {
				brelse(bp->buf_bh);
				bp->buf_bh = NULL;
			}
			else {
				pr_info("%s: buf_bh is null \n", __func__);
			}
			
		}
		bp = bp->next;
	}

	sm_V(&b_sem);
} /* end of buf_release_all */

void buf_sync(struct super_block *sb)
{
    BUF_CACHE_T *bp;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    sm_P(&b_sem);

    bp = buf_cache_lru_list.prev;
    while (bp != &buf_cache_lru_list) {
        if ((bp->drv == p_fs->drv) && (bp->flag & DIRTYBIT)) {
            sector_write(sb, bp->sec, bp->buf_bh, 0);
            bp->flag &= ~(DIRTYBIT);        // clear
        }
        bp = bp->prev;
    }

    sm_V(&b_sem);
} /* end of buf_sync */

static BUF_CACHE_T *buf_cache_find(struct super_block *sb, UINT32 sec)
{
    INT32 off;
    BUF_CACHE_T *bp, *hp;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    off = (sec + (sec >> p_fs->sectors_per_clu_bits)) & (BUF_CACHE_HASH_SIZE - 1);
    
    hp = &(buf_cache_hash_list[off]);
    for (bp = hp->hash_next; bp != hp; bp = bp->hash_next) {
        if ((bp->drv == p_fs->drv) && (bp->sec == sec)) {
            if (!p_fs->dev_ejected) touch_buffer(bp->buf_bh);
            return(bp);
        }
    }
    return(NULL);
} /* end of buf_cache_find */

static BUF_CACHE_T *buf_cache_get(struct super_block *sb, UINT32 sec)
{
	BUF_CACHE_T *bp;

	bp = buf_cache_lru_list.prev;
	while (bp->flag & LOCKBIT) bp = bp->prev;

	if (bp->flag & DIRTYBIT) {
		sector_write(fs_struct[bp->drv].sb, bp->sec, bp->buf_bh, 0);
	}

	if(bp->buf_bh) {
		brelse(bp->buf_bh);
		bp->buf_bh = NULL;
	}
	else {
		pr_info("%s: buf_bh is null \n", __func__);
	}

	move_to_mru(bp, &buf_cache_lru_list);
	return(bp);
} /* end of buf_cache_get */

static void buf_cache_insert_hash(struct super_block *sb, BUF_CACHE_T *bp)
{
    INT32 off;
    BUF_CACHE_T *hp;
    FS_INFO_T *p_fs;
    
    if (sb) {
        p_fs = &(EXFAT_SB(sb)->fs_info);
        off = (bp->sec + (bp->sec >> p_fs->sectors_per_clu_bits)) & (BUF_CACHE_HASH_SIZE-1);
    }
    else {
        off = bp->sec & (BUF_CACHE_HASH_SIZE-1);
    }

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

#else /* (FFS_CONFIG_CACHE_ENABLED == 0) */

struct buffer_head *buf_getblk(struct super_block *sb, UINT32 sec)
{
    INT32 i, block_size;
    struct buffer_head *buf_bh;
    struct buffer_head *tmp_bh;
    FS_INFO_T *p_fs = &(EXFAT_SB(sb)->fs_info);

    if (sec < p_fs->data_start_sector) {
        if (sec == p_fs->root_start_sector) {
            tmp_bh = sb_find_get_block(sb, sec);
            if ((tmp_bh == NULL) || !buffer_uptodate(tmp_bh)) {
                block_size = p_fs->data_start_sector - p_fs->root_start_sector;
                for (i = 0; i < block_size; i++)
                    sb_breadahead(sb, sec+i);
            }
            brelse(tmp_bh);
        }
    }
    else {
        if (((sec - p_fs->data_start_sector) & (p_fs->sectors_per_clu - 1)) == 0) {
            tmp_bh = sb_find_get_block(sb, sec);
            if ((tmp_bh == NULL) || !buffer_uptodate(tmp_bh)) {
                block_size = p_fs->sectors_per_clu;
                for (i = 0; i < block_size; i++)
                    sb_breadahead(sb, sec+i);
            }
            brelse(tmp_bh);
        }
    }
    
    sector_read(sb, sec, &buf_bh, 1);               // lock
    return(buf_bh);
} /* end of buf_getblk */

void buf_modify(struct super_block *sb, struct buffer_head *buf_bh)
{
    sector_write(sb, buf_bh->b_blocknr, buf_bh, 0); // modify and unlock
    brelse(buf_bh);

    sb->s_dirt = 1;
} /* end of buf_modify */

void buf_unlock(struct super_block *sb, struct buffer_head *buf_bh)
{
    brelse(buf_bh);                                 // unlock
} /* end of buf_unlock */

void buf_release_all(struct super_block *sb)
{
}

void buf_sync(struct super_block *sb)
{
}

#endif

/*======================================================================*/
/*  Local Function Definitions                                          */
/*======================================================================*/

#if (FFS_CONFIG_CACHE_ENABLED == 1)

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

#endif

/* end of exfat_cache.c */
