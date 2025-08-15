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

#include <linux/fs.h>
#include <linux/blkdev.h>
#include <linux/buffer_head.h>

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_blkdev.h"
#include "exfat_data.h"
#include "exfat_api.h"
#include "exfat_super.h"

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
    return(FFS_SUCCESS);
}

INT32 bdev_shutdown(void)
{
    return(FFS_SUCCESS);
}

INT32 bdev_open(struct super_block *sb)
{    
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);
    
    if (p_bd->opened) return(FFS_SUCCESS);

    p_bd->sector_size      = bdev_logical_block_size(sb->s_bdev);
    p_bd->sector_size_bits = my_log2(p_bd->sector_size);
    p_bd->sector_size_mask = p_bd->sector_size - 1;
    p_bd->num_sectors      = i_size_read(sb->s_bdev->bd_inode) >> p_bd->sector_size_bits;
    p_bd->err_bh.b_data    = MALLOC(p_bd->sector_size);

    if (p_bd->err_bh.b_data == NULL) return(FFS_MEDIAERR);
          
    p_bd->opened = TRUE;
    
    return(FFS_SUCCESS);
}

INT32 bdev_close(struct super_block *sb)
{
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);

    if (!p_bd->opened) return(FFS_SUCCESS);

    FREE(p_bd->err_bh.b_data);
    p_bd->opened = FALSE;
    return(FFS_SUCCESS);
}

INT32 bdev_read(struct super_block *sb, UINT32 secno, struct buffer_head **bh, INT32 read)
{
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);
    
    if (!p_bd->opened) return(FFS_MEDIAERR);
        
    if (read)
        *bh = sb_bread(sb, secno);
    else
        *bh = sb_getblk(sb, secno);
        
    if (*bh == NULL) {
        *bh = &(p_bd->err_bh);
        get_bh(*bh);
        return(FFS_MEDIAERR);
    }
    
    return(FFS_SUCCESS);
}

INT32 bdev_write(struct super_block *sb, UINT32 secno, struct buffer_head *bh, INT32 sync)
{
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);
    
    if (!p_bd->opened) return(FFS_MEDIAERR);

    set_buffer_uptodate(bh);
#if (FFS_CONFIG_CACHE_ENABLED == 1)
    mark_buffer_dirty_inode(bh, EXFAT_SB(sb)->buf_inode);
#else
    mark_buffer_dirty(bh);
#endif
    if (sync) sync_dirty_buffer(bh);

    return(FFS_SUCCESS);
}

INT32 bdev_sync(struct super_block *sb)
{
    BD_INFO_T *p_bd = &(EXFAT_SB(sb)->bd_info);
    
    if (!p_bd->opened) return(FFS_MEDIAERR);

#if (FFS_CONFIG_CACHE_ENABLED == 1)
    return(sync_mapping_buffers(EXFAT_SB(sb)->buf_inode->i_mapping));
#else
    return(sync_blockdev(sb->s_bdev));
#endif
}

/* end of exfat_blkdev.c */
