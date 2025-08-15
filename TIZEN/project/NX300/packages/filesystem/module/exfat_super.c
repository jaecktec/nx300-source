/* Some of the source code in this file came from "linux/fs/fat/file.c","linux/fs/fat/inode.c" and "linux/fs/fat/misc.c".  */
/*
 *  linux/fs/fat/file.c
 *
 *  Written 1992,1993 by Werner Almesberger
 *
 *  regular file handling primitives for fat-based filesystems
 */

/*
 *  linux/fs/fat/inode.c
 *
 *  Written 1992,1993 by Werner Almesberger
 *  VFAT extensions by Gordon Chaffee, merged with msdos fs by Henrik Storner
 *  Rewritten for the constant inumbers support by Al Viro
 *
 *  Fixes:
 *
 *    Max Cohan: Fixed invalid FSINFO offset when info_sector is 0
 */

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
#include <linux/module.h>
#include <linux/init.h>
#include <linux/time.h>
#include <linux/slab.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,37)
#include <linux/smp_lock.h>
#endif
#include <linux/seq_file.h>
#include <linux/pagemap.h>
#include <linux/mpage.h>
#include <linux/buffer_head.h>
#include <linux/exportfs.h>
#include <linux/mount.h>
#include <linux/vfs.h>
#include <linux/parser.h>
#include <linux/uio.h>
#include <linux/writeback.h>
#include <linux/log2.h>
#include <linux/hash.h>
#include <linux/backing-dev.h>
#include <linux/sched.h>
#include <linux/fs_struct.h>
#include <linux/namei.h>
#include <asm/current.h>
#include <asm/unaligned.h>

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

#include "exfat_super.h"

//#define ENABLE_DEBUG_MSG_FS

#ifdef ENABLE_DEBUG_MSG_FS
#define DEBUG_FS_MSG(fmt, ...) printk(KERN_EMERG fmt, ##__VA_ARGS__)
#else
#define DEBUG_FS_MSG(...)
#endif


static struct kmem_cache *exfat_inode_cachep;

static int exfat_default_codepage = DEFAULT_CODEPAGE;
static char exfat_default_iocharset[] = DEFAULT_IOCHARSET;

extern struct timezone sys_tz;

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

#define SECS_PER_MIN    (60)
#define SECS_PER_HOUR   (60 * 60)
#define SECS_PER_DAY    (SECS_PER_HOUR * 24)
#define UNIX_SECS_1980    315532800L
#if BITS_PER_LONG == 64
#define UNIX_SECS_2108    4354819200L
#endif

#define DAYS_DELTA    (365 * 10 + 2)

#define YEAR_2100    120
#define IS_LEAP_YEAR(y)    (!((y) & 3) && (y) != YEAR_2100)

static time_t days_in_year[] = {
    0,   0,  31,  59,  90, 120, 151, 181, 212, 243, 273, 304, 334, 0, 0, 0,
};

void exfat_time_fat2unix(struct exfat_sb_info *sbi, struct timespec *ts,
                         DATE_TIME_T *tp)
{
    time_t second, day, leap_day, month, year;

    year  = tp->Year;
    month = tp->Month;
    day   = tp->Day - 1;

    leap_day = (year + 3) / 4;
    if (year > YEAR_2100)        /* 2100 isn't leap year */
        leap_day--;
    if (IS_LEAP_YEAR(year) && month > 2)
        leap_day++;

    second =  tp->Second;
    second += tp->Minute * SECS_PER_MIN;
    second += tp->Hour * SECS_PER_HOUR;
    second += (year * 365 + leap_day
           + days_in_year[month] + day
           + DAYS_DELTA) * SECS_PER_DAY;

    second += sys_tz.tz_minuteswest * SECS_PER_MIN;

    ts->tv_sec = second;
    ts->tv_nsec = 0;
}

void exfat_time_unix2fat(struct exfat_sb_info *sbi, struct timespec *ts,
                         DATE_TIME_T *tp)
{
    time_t second = ts->tv_sec;
    time_t day, leap_day, month, year;

    second -= sys_tz.tz_minuteswest * SECS_PER_MIN;

    if (second < UNIX_SECS_1980) {
        tp->Second  = 0;
        tp->Minute  = 0;
        tp->Hour = 0;
        tp->Day  = 1;
        tp->Month  = 1;
        tp->Year = 0;
        return;
    }
#if BITS_PER_LONG == 64
    if (second >= UNIX_SECS_2108) {
        tp->Second  = 59;
        tp->Minute  = 59;
        tp->Hour = 23;
        tp->Day  = 31;
        tp->Month  = 12;
        tp->Year = 127;
        return;
    }
#endif

    day = second / SECS_PER_DAY - DAYS_DELTA;
    year = day / 365;
    leap_day = (year + 3) / 4;
    if (year > YEAR_2100)
        leap_day--;
    if (year * 365 + leap_day > day)
        year--;
    leap_day = (year + 3) / 4;
    if (year > YEAR_2100)
        leap_day--;
    day -= year * 365 + leap_day;

    if (IS_LEAP_YEAR(year) && day == days_in_year[3]) {
        month = 2;
    } else {
        if (IS_LEAP_YEAR(year) && day > days_in_year[3])
            day--;
        for (month = 1; month < 12; month++) {
            if (days_in_year[month + 1] > day)
                break;
        }
    }
    day -= days_in_year[month];

    tp->Second  = second % SECS_PER_MIN;
    tp->Minute  = (second / SECS_PER_MIN) % 60;
    tp->Hour = (second / SECS_PER_HOUR) % 24;
    tp->Day  = day + 1;
    tp->Month  = month;
    tp->Year = year;
}

static struct inode *exfat_iget(struct super_block *sb, loff_t i_pos);
static int exfat_get_block(struct inode *inode, sector_t iblock, struct buffer_head *bh_result, int create);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,36)
static int exfat_generic_ioctl(struct inode *inode, struct file *filp, unsigned int cmd, unsigned long arg);
#else
static long exfat_generic_ioctl(struct file *filp, unsigned int cmd, unsigned long arg);
#endif
static int exfat_sync_inode(struct inode *inode);
static struct inode *exfat_build_inode(struct super_block *sb, FILE_ID_T *fid, loff_t i_pos);
static void exfat_detach(struct inode *inode);
static void exfat_attach(struct inode *inode, loff_t i_pos);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,35)
static void exfat_truncate(struct inode *inode);
#else
static void exfat_truncate(struct inode *inode, loff_t offset);
#endif
static int exfat_write_inode(struct inode *inode, struct writeback_control *wbc);
static void exfat_write_super(struct super_block *sb);


static int exfat_readdir(struct file *filp, void *dirent, filldir_t filldir)
{
    struct inode *inode = filp->f_path.dentry->d_inode;
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    DIR_ENTRY_T de;
    unsigned long inum;
    loff_t cpos;
    int err = 0;

    lock_super(sb);

    cpos = filp->f_pos;
    if ((p_fs->vol_type == EXFAT) || (inode->i_ino == EXFAT_ROOT_INO)) {
        while (cpos < 2) {
            if (inode->i_ino == EXFAT_ROOT_INO)
                inum = EXFAT_ROOT_INO;
            else if (cpos == 0)
                inum = inode->i_ino;
            else
                inum = parent_ino(filp->f_path.dentry);

            if (filldir(dirent, "..", cpos+1, cpos, inum, DT_DIR) < 0)
                goto out;
            cpos++;
            filp->f_pos++;
        }
        if (cpos == 2) {
            cpos = 0;
        }
    }
    if (cpos & (DENTRY_SIZE - 1)) {
        err = -ENOENT;
        goto out;
    }

get_new:
    EXFAT_I(inode)->fid.size = i_size_read(inode); 
    EXFAT_I(inode)->fid.rwoffset = cpos >> DENTRY_SIZE_BITS;
    
    err = FsReadDir(inode, &de);
    if (err) {
        err = -EIO;
        goto end_of_dir;
    }

    cpos = EXFAT_I(inode)->fid.rwoffset << DENTRY_SIZE_BITS;

    if (!de.Name[0])
        goto end_of_dir;

    if (!memcmp(de.ShortName, DOS_CUR_DIR_NAME, DOS_NAME_LENGTH)) {
        inum = inode->i_ino;
    }
    else if (!memcmp(de.ShortName, DOS_PAR_DIR_NAME, DOS_NAME_LENGTH)) {
        inum = parent_ino(filp->f_path.dentry);
    } 
    else {
        loff_t i_pos = ((loff_t) EXFAT_I(inode)->fid.start_clu << 32) | 
                        ((EXFAT_I(inode)->fid.rwoffset-1) & 0xffffffff);
                        
        struct inode *tmp = exfat_iget(sb, i_pos);
        if (tmp) {
            inum = tmp->i_ino;
            iput(tmp);
        } 
        else {
            inum = iunique(sb, EXFAT_ROOT_INO);
        }
    }

    if (filldir(dirent, de.Name, strlen(de.Name), cpos-1, inum,
            (de.Attr & ATTR_SUBDIR) ? DT_DIR : DT_REG) < 0)
        goto out;

    filp->f_pos = cpos;
    goto get_new;
    
end_of_dir:
    filp->f_pos = cpos;
out:
    unlock_super(sb);
    return err;
}

static struct page *exfat_get_locked_page(struct address_space *mapping, pgoff_t index)
{
    struct page *page = NULL;

    page = find_lock_page(mapping, index);
    if (!page) {
        page = read_mapping_page(mapping, index, NULL);
        if ((!page) || (page == ERR_PTR(-ENOMEM)) )goto out;
            
        lock_page(page);
        
        if (page->mapping == NULL) {
            unlock_page(page);
            page_cache_release(page);
            page = NULL;
            goto out;
        }
        
        if (!PageUptodate(page) || PageError(page)) {
            unlock_page(page);
            page_cache_release(page);
            page = ERR_PTR(-EIO);
            goto out;
        }
    }
                  
out:
    return page;
}

static int exfat_copy_data_range(struct file *sfilp, loff_t sstart, struct file *dfilp, loff_t dstart, unsigned int len)
{
    struct inode *sinode = sfilp->f_mapping->host;
    struct inode *dinode = dfilp->f_mapping->host;
    struct page *spage = NULL, *dpage = NULL;
    struct buffer_head *sbh = NULL, *dbh = NULL;
    struct buffer_head *head = NULL;
    void *kaddr0 = NULL, *kaddr1 = NULL;
    unsigned int blocks_per_page = PAGE_CACHE_SIZE >> sinode->i_blkbits;
    pgoff_t sindex, dindex, last_index;
    loff_t end, off1, off2;
    int err = 0;

    if (len == 0) return 0;
        
    sindex = sstart >> PAGE_CACHE_SHIFT;
    dindex = dstart >> PAGE_CACHE_SHIFT;
    
    last_index = (end = (sstart + len - 1)) >> PAGE_CACHE_SHIFT;
    
    while (sindex <= last_index) {
        off1 = sstart & ~PAGE_CACHE_MASK;
        
        if (sindex == last_index)
            off2 = end & ~PAGE_CACHE_MASK;
        else
            off2 = PAGE_CACHE_SIZE - 1;

        len = off2 - off1 + 1;
       
        spage = exfat_get_locked_page(sinode->i_mapping, sindex);
        if (IS_ERR(spage)) {
            err = PTR_ERR(spage);
            break;
        }

        if (page_has_buffers(spage)) {
            err = block_write_begin(dinode->i_mapping, dstart, len, AOP_FLAG_UNINTERRUPTIBLE, &dpage, exfat_get_block);
            if (err) {
                unlock_page(spage);
                page_cache_release(spage);
                break;
            }
                    
            sbh = page_buffers(spage);
            if (!page_has_buffers(dpage))
                create_empty_buffers(dpage, sbh->b_size, 0);

            dbh = head = page_buffers(dpage);
            do {
                lock_buffer(sbh);
                lock_buffer(dbh);
                dbh->b_bdev = sbh->b_bdev;
                dbh->b_state = sbh->b_state & ((1UL << BH_Uptodate) | (1UL << BH_Mapped));
                dbh->b_blocknr &= ~(blocks_per_page - 1); 
                dbh->b_blocknr += sbh->b_blocknr - (sbh->b_blocknr & ~(blocks_per_page - 1));
                sbh = sbh->b_this_page;
                dbh = dbh->b_this_page;
            } while (dbh != head);
         
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
            kaddr0 = kmap_atomic(spage, KM_USER0);
            kaddr1 = kmap_atomic(dpage, KM_USER1);
            MEMCPY(kaddr1+off1, kaddr0+off1, len);
            kunmap_atomic(kaddr1, KM_USER1);
            kunmap_atomic(kaddr0, KM_USER0);
#else
            kaddr0 = kmap_atomic(spage);
            kaddr1 = kmap_atomic(dpage);
            MEMCPY(kaddr1+off1, kaddr0+off1, len);
            kunmap_atomic(kaddr1);
            kunmap_atomic(kaddr0);
#endif

            SetPageDirty(dpage);
        
            if (PageUptodate(spage))
                SetPageUptodate(dpage);
            else
                ClearPageUptodate(dpage);
   
            if (PageMappedToDisk(spage))
                SetPageMappedToDisk(dpage);
            else
                ClearPageMappedToDisk(dpage);

            do {
                unlock_buffer(sbh);
                unlock_buffer(dbh);
                sbh = sbh->b_this_page;
                dbh = dbh->b_this_page;
            } while (dbh != head);

            mark_page_accessed(dpage);

            block_write_end(dfilp, dinode->i_mapping, dstart, len, len, dpage, NULL);

            unlock_page(dpage);
            page_cache_release(dpage);

            balance_dirty_pages_ratelimited(dinode->i_mapping);
        }

        unlock_page(spage);
        page_cache_release(spage);
         
        sstart += len;
        dstart += len;

        sindex++;
        dindex++;
    }

    return err;
}

static int exfat_clear_data_range(struct file *filp, loff_t start, loff_t end)
{
    struct inode *inode = filp->f_mapping->host;
    struct page *page = NULL;
    void *kaddr = NULL;
    pgoff_t index, last_index;
    loff_t off1, off2;
    unsigned int len;
    int err = 0;

    if (start > end) return 0;

    index = start >> PAGE_CACHE_SHIFT;
    last_index = end >> PAGE_CACHE_SHIFT;
    
    while (index <= last_index) {
        off1 = start & ~PAGE_CACHE_MASK;
        
        if (index == last_index)
            off2 = end & ~PAGE_CACHE_MASK;
        else
            off2 = PAGE_CACHE_SIZE - 1;

        len = off2 - off1 + 1;

        err = block_write_begin(inode->i_mapping, start, len, AOP_FLAG_UNINTERRUPTIBLE, &page, exfat_get_block);
        if (err) break;

#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
        kaddr = kmap_atomic(page, KM_USER0);
        MEMSET(kaddr+off1, 0, len);
        kunmap_atomic(kaddr, KM_USER0);
#else
        kaddr = kmap_atomic(page);
        MEMSET(kaddr+off1, 0, len);
        kunmap_atomic(kaddr);
#endif

        mark_page_accessed(page);

        block_write_end(filp, inode->i_mapping, start, len, len, page, NULL);
        
        unlock_page(page);
        page_cache_release(page);

        balance_dirty_pages_ratelimited(inode->i_mapping);
        
        start += len;
        index++;
    }
    
    return err;
}

static int exfat_mmop_combine(struct file *filp, EXFAT_MMOP_PARA_COMBINE_T *para)
{
    struct inode *inode = filp->f_path.dentry->d_inode;
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    struct path path;
    struct dentry *old_dentry = NULL;
    struct inode *old_inode = NULL;
    struct timespec ts;
    loff_t off1, off2;
    char *s = getname(para->PathAdd);
    int err;

    ts = CURRENT_TIME_SEC;

    if (IS_ERR(s)) return PTR_ERR(s);

    err = kern_path(s, LOOKUP_FOLLOW, &path);
    if (err) goto out2;
    
    mutex_lock_nested(&path.dentry->d_parent->d_inode->i_mutex, I_MUTEX_PARENT);
    
    old_dentry = path.dentry;
    if (IS_ERR(old_dentry)) {
        err = PTR_ERR(old_dentry);
        goto out;
    }

    old_inode = old_dentry->d_inode;
    if (IS_ERR(old_inode)) {
        err = -ENOENT;
        goto out;
    }
    ihold(old_inode);

    mutex_lock(&old_inode->i_mutex);
    filemap_write_and_wait(&old_inode->i_data);
    truncate_inode_pages(&old_inode->i_data, 0);
    mutex_unlock(&old_inode->i_mutex);

    EXFAT_I(inode)->fid.size = off1 = i_size_read(inode);
    EXFAT_I(old_inode)->fid.size = i_size_read(old_inode);
    
    err = FsCombineFile(inode, old_inode);
    if (err) {
        if (err == FFS_PERMISSIONERR)
            err = -EPERM;
        else if (err == FFS_INVALIDPATH)
            err = -EINVAL;
        else if (err == FFS_FILEEXIST)
            err = -EEXIST;
        else if (err == FFS_NOTFOUND)
            err = -ENOENT;
        else
            err = -EIO;
        goto out;
    }
    
    i_size_write(old_inode, 0);
    EXFAT_I(old_inode)->mmu_private = 0;
    old_inode->i_blocks = 0;

    old_inode->i_mtime = old_inode->i_atime = ts;
    /* timestamp is already written, so mark_inode_dirty() is unneeded. */

    i_size_write(inode, EXFAT_I(inode)->fid.size);
    EXFAT_I(inode)->mmu_private = i_size_read(inode);
    inode->i_blocks = ((i_size_read(inode)+(p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1)) >> inode->i_blkbits;
     
    inode->i_mtime = inode->i_atime = ts;
    /* timestamp is already written, so mark_inode_dirty() is unneeded. */

    if ((off1 & (p_fs->cluster_size-1)) > 0) {
        off2 = (off1 + (p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1);
        err = exfat_clear_data_range(filp, off1, off2-1);
        if (err) goto out;
    }
    
    err = vfs_unlink(path.dentry->d_parent->d_inode, old_dentry);
    
out:
    mutex_unlock(&path.dentry->d_parent->d_inode->i_mutex);
    path_put(&path);
    if (old_inode)
        iput(old_inode);
out2:
    putname(s);
    return err;
}

static int exfat_mmop_divide(struct file *filp, EXFAT_MMOP_PARA_DIVIDE_T *para)
{
    struct inode *inode = filp->f_path.dentry->d_inode;
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    struct file *new_filp = NULL;
    struct inode *new_inode = NULL;
    struct timespec ts;
    loff_t offset;
    char *s = getname(para->PathNew);
    int err;

    ts = CURRENT_TIME_SEC;

    if (IS_ERR(s)) return PTR_ERR(s);

    new_filp = filp_open(s, O_CREAT|O_WRONLY|O_TRUNC, 0);
    if (IS_ERR(new_filp)) {
        err = PTR_ERR(new_filp);
        goto out2;
    }
    
    new_inode = new_filp->f_path.dentry->d_inode; //new_filp->f_mapping->host

    filemap_write_and_wait(&inode->i_data);

    if ((para->Offset < i_size_read(inode)) && ((para->Offset & (p_fs->cluster_size-1)) > 0)) {
        offset = para->Offset - (para->Offset & ~(p_fs->cluster_size-1));

        err = exfat_clear_data_range(new_filp, 0, offset-1);
        if (err) goto out;

        err = exfat_copy_data_range(filp, para->Offset, new_filp, offset, p_fs->cluster_size-offset);
        if (err) goto out;
    }
   
    EXFAT_I(inode)->fid.size = i_size_read(inode);
    EXFAT_I(new_inode)->fid.size = i_size_read(new_inode);
    
    err = FsDivideFile(inode, new_inode, para->Offset);
    if (err) {
        if (err == FFS_PERMISSIONERR)
            err = -EPERM;
        else if (err == FFS_INVALIDPATH)
            err = -EINVAL;
        else if (err == FFS_FILEEXIST)
            err = -EEXIST;
        else if (err == FFS_FULL)
            err = -ENOSPC;
        else
            err = -EIO;
        goto out;
    }

    i_size_write(new_inode, EXFAT_I(new_inode)->fid.size);
    EXFAT_I(new_inode)->mmu_private = i_size_read(new_inode);
    new_inode->i_blocks = ((i_size_read(new_inode)+(p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1)) >> new_inode->i_blkbits;
     
    new_inode->i_mtime = new_inode->i_atime = ts;

    mutex_lock(&inode->i_mutex);
    truncate_inode_pages(&inode->i_data, para->Offset);
    mutex_unlock(&inode->i_mutex);

    i_size_write(inode, EXFAT_I(inode)->fid.size);
    EXFAT_I(inode)->mmu_private = i_size_read(inode);
    inode->i_blocks = ((i_size_read(inode)+(p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1)) >> inode->i_blkbits;
     
    inode->i_mtime = inode->i_atime = ts;

out:
    filp_close(new_filp, NULL);
out2:
    putname(s);
    return err;    
}

static int exfat_mmop_insclu(struct file *filp, EXFAT_MMOP_PARA_INSCLU_T *para)
{
    struct inode *inode = filp->f_path.dentry->d_inode;
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    loff_t pos;
    size_t cnt;
    int err;
    
    pos = para->ClusterOffset << p_fs->cluster_size_bits;
    
    if (pos < i_size_read(inode)) {
        mutex_lock(&inode->i_mutex);
        filemap_write_and_wait(&inode->i_data);
        truncate_inode_pages(&inode->i_data, pos);
        mutex_unlock(&inode->i_mutex);
    }
    else {
        pos = ((i_size_read(inode)+(p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1));
    }

    EXFAT_I(inode)->fid.size = i_size_read(inode);

    err = FsInsertChain(inode, para->ClusterOffset, para->ClusterCnt, &(para->ClusterCntInserted));
    if (err) {
        if (err == FFS_PERMISSIONERR)
            err = -EPERM;
        else if (err == FFS_FULL)
            err = -ENOSPC;
        else
            err = -EIO;
        goto out;
    }

    i_size_write(inode, EXFAT_I(inode)->fid.size);
    EXFAT_I(inode)->mmu_private = i_size_read(inode);
    inode->i_blocks = ((i_size_read(inode)+(p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1)) >> inode->i_blkbits;
    
    inode->i_mtime = inode->i_atime = CURRENT_TIME_SEC;
    /* timestamp is already written, so mark_inode_dirty() is unneeded. */
     
    cnt = para->ClusterCntInserted << p_fs->cluster_size_bits;

    if (cnt > 0) {
        if (para->Data)
            vfs_write(filp, para->Data, cnt, &pos);
        else
            err = exfat_clear_data_range(filp, pos, pos+cnt-1);
    }

out:
    return err;    
}

static int exfat_mmop_delclu(struct file *filp, EXFAT_MMOP_PARA_DELCLU_T *para)
{
    struct inode *inode = filp->f_path.dentry->d_inode;
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    loff_t pos;
    int err;

    pos = para->ClusterOffset << p_fs->cluster_size_bits;
    
    if (pos < i_size_read(inode)) {
        mutex_lock(&inode->i_mutex);
        filemap_write_and_wait(&inode->i_data);
        truncate_inode_pages(&inode->i_data, pos);
        mutex_unlock(&inode->i_mutex);
    }

    EXFAT_I(inode)->fid.size = i_size_read(inode);
    
    err = FsDeleteChain(inode, para->ClusterOffset, para->ClusterCnt, &(para->ClusterCntDeleted));
    if (err) {
        if (err == FFS_PERMISSIONERR)
            err = -EPERM;
        else
            err = -EIO;
        goto out;
    }

    i_size_write(inode, EXFAT_I(inode)->fid.size);
    EXFAT_I(inode)->mmu_private = i_size_read(inode);
    inode->i_blocks = ((i_size_read(inode)+(p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1)) >> inode->i_blkbits;
     
    inode->i_mtime = inode->i_atime = CURRENT_TIME_SEC;

out:
    return err;    
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,36)
static int exfat_generic_ioctl(struct inode *inode, struct file *filp,
                               unsigned int cmd, unsigned long arg)
{
    switch (cmd) {
    case EXFAT_CMD_GET_CLU_SIZE:
    {
        return put_user(EXFAT_SB(inode->i_sb)->fs_info.cluster_size, (unsigned int *) arg);
    }
    case EXFAT_MMOP_CMD_COMBINE:
    {
        EXFAT_MMOP_PARA_COMBINE_T para;
        int err;
        
        err = copy_from_user((INT8 *) &para, (INT8 *) arg, sizeof(EXFAT_MMOP_PARA_COMBINE_T));
        if (err) return(err);
            
        err = exfat_mmop_combine(filp, &para);
        if (err) return(err);

        return 0;
    }
    case EXFAT_MMOP_CMD_DIVIDE:
    {
        EXFAT_MMOP_PARA_DIVIDE_T para;
        int err;
        
        err = copy_from_user((INT8 *) &para, (INT8 *) arg, sizeof(EXFAT_MMOP_PARA_DIVIDE_T));
        if (err) return(err);
            
        err = exfat_mmop_divide(filp, &para);
        if (err) return(err);

        return 0;
    }
    case EXFAT_MMOP_CMD_INSCLU:
    {
        EXFAT_MMOP_PARA_INSCLU_T para;
        int err;
        
        err = copy_from_user((INT8 *) &para, (INT8 *) arg, sizeof(EXFAT_MMOP_PARA_INSCLU_T));
        if (err) return(err);
            
        err = exfat_mmop_insclu(filp, &para);
        if (err) return(err);

        return copy_to_user((INT8 *) arg, (INT8 *) &para, sizeof(EXFAT_MMOP_PARA_INSCLU_T));
    }
    case EXFAT_MMOP_CMD_DELCLU:
    {
        EXFAT_MMOP_PARA_DELCLU_T para;
        int err;
        
        err = copy_from_user((INT8 *) &para, (INT8 *) arg, sizeof(EXFAT_MMOP_PARA_DELCLU_T));
        if (err) return(err);
            
        err = exfat_mmop_delclu(filp, &para);
        if (err) return(err);

        return copy_to_user((INT8 *) arg, (INT8 *) &para, sizeof(EXFAT_MMOP_PARA_DELCLU_T));
    }
    default:
        return -ENOTTY;    /* Inappropriate ioctl for device */
    }
}

static int exfat_dir_ioctl(struct inode *inode, struct file *filp,
                           unsigned int cmd, unsigned long arg)
{
    switch (cmd) {
    case EXFAT_CMD_GET_VOLUME_ID:
        return put_user(EXFAT_SB(inode->i_sb)->fs_info.vol_id, (unsigned int *) arg);
    default:
        return exfat_generic_ioctl(inode, filp, cmd, arg);
    }
}
#else
static long exfat_generic_ioctl(struct file *filp,
                                unsigned int cmd, unsigned long arg) 
{
    struct inode *inode = filp->f_path.dentry->d_inode;

    switch (cmd) {
    case EXFAT_CMD_GET_CLU_SIZE:
    {
        return put_user(EXFAT_SB(inode->i_sb)->fs_info.cluster_size, (unsigned int *) arg);
    }
    case EXFAT_MMOP_CMD_COMBINE:
    {
        EXFAT_MMOP_PARA_COMBINE_T para;
        int err;
        
        err = copy_from_user((INT8 *) &para, (INT8 *) arg, sizeof(EXFAT_MMOP_PARA_COMBINE_T));
        if (err) return(err);

        err = exfat_mmop_combine(filp, &para);
        if (err) return(err);

        return 0;
    }
    case EXFAT_MMOP_CMD_DIVIDE:
    {
        EXFAT_MMOP_PARA_DIVIDE_T para;
        int err;
        
        err = copy_from_user((INT8 *) &para, (INT8 *) arg, sizeof(EXFAT_MMOP_PARA_DIVIDE_T));
        if (err) return(err);
            
        err = exfat_mmop_divide(filp, &para);
        if (err) return(err);

        return 0;
    }
    case EXFAT_MMOP_CMD_INSCLU:
    {
        EXFAT_MMOP_PARA_INSCLU_T para;
        int err;
        
        err = copy_from_user((INT8 *) &para, (INT8 *) arg, sizeof(EXFAT_MMOP_PARA_INSCLU_T));
        if (err) return(err);
            
        err = exfat_mmop_insclu(filp, &para);
        if (err) return(err);
        
        return copy_to_user((INT8 *) arg, (INT8 *) &para, sizeof(EXFAT_MMOP_PARA_INSCLU_T));
    }
    case EXFAT_MMOP_CMD_DELCLU:
    {
        EXFAT_MMOP_PARA_DELCLU_T para;
        int err;
        
        err = copy_from_user((INT8 *) &para, (INT8 *) arg, sizeof(EXFAT_MMOP_PARA_DELCLU_T));
        if (err) return(err);
            
        err = exfat_mmop_delclu(filp, &para);
        if (err) return(err);

        return copy_to_user((INT8 *) arg, (INT8 *) &para, sizeof(EXFAT_MMOP_PARA_DELCLU_T));
    }
    default:
        return -ENOTTY;    /* Inappropriate ioctl for device */
    }
}

static long exfat_dir_ioctl(struct file *filp,
                            unsigned int cmd, unsigned long arg) 
{
    struct inode *inode = filp->f_path.dentry->d_inode;

    switch (cmd) {
    case EXFAT_CMD_GET_VOLUME_ID:
        return put_user(EXFAT_SB(inode->i_sb)->fs_info.vol_id, (unsigned int *) arg);
    default:
        return exfat_generic_ioctl(filp, cmd, arg);
    }
}
#endif

#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
static int exfat_file_fsync(struct file *filp, int datasync)
{
    struct inode *inode = filp->f_mapping->host;
    struct super_block *sb = inode->i_sb;
    int res, err;

    res = generic_file_fsync(filp, datasync);
    err = FsSyncVol(sb, 1);

    return res ? res : err;
}
#else
static int exfat_file_fsync(struct file *filp, loff_t start, loff_t end, int datasync)
{
    struct inode *inode = filp->f_mapping->host;
    struct super_block *sb = inode->i_sb;
    int res, err;

	DEBUG_FS_MSG("sync (0x%x, %08d, %08d, %d)\n", filp, start, end, datasync);

    res = generic_file_fsync(filp, start, end, datasync);
    err = FsSyncVol(sb, 1);

    return res ? res : err;
}
#endif

const struct file_operations exfat_dir_operations = {
    .llseek     = generic_file_llseek,
    .read       = generic_read_dir,
    .readdir    = exfat_readdir,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,35)
    .ioctl      = exfat_dir_ioctl,
#else
    .unlocked_ioctl = exfat_dir_ioctl,
#endif
    .fsync      = exfat_file_fsync,
};

static int exfat_create(struct inode *dir, struct dentry *dentry,
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
                         int mode, struct nameidata *nd)
#else
                         umode_t mode, bool excl)
#endif
{
    struct super_block *sb = dir->i_sb;
    struct inode *inode;
    struct timespec ts;
    FILE_ID_T *fid;
    loff_t i_pos;
    int err;

    lock_super(sb);

    ts = CURRENT_TIME_SEC;
    
    fid = MALLOC(sizeof(FILE_ID_T));
    if (!fid) {
        err = -ENOMEM;
        goto out2;
    }

	DEBUG_FS_MSG("open (%s, 0x%x) ---------------------------- \n", dentry->d_name.name, mode);

    err = FsCreateFile(dir, (UINT8 *) dentry->d_name.name, FM_REGULAR, fid);
    if (err) {
        if (err == FFS_INVALIDPATH)
            err = -EINVAL;
        else if (err == FFS_FILEEXIST)
            err = -EEXIST;
        else if (err == FFS_FULL)
            err = -ENOSPC;
        else
            err = -EIO;
        goto out;
    }
    dir->i_version++;
    dir->i_ctime = dir->i_mtime = dir->i_atime = ts;
    if (IS_DIRSYNC(dir))
        (void) exfat_sync_inode(dir);
    else
        mark_inode_dirty(dir);
    
    i_pos = ((loff_t) fid->dir.dir << 32) | (fid->entry & 0xffffffff);
    
    inode = exfat_build_inode(sb, fid, i_pos);
    if (IS_ERR(inode)) {
        err = PTR_ERR(inode);
        goto out;
    }
    inode->i_version++;
    inode->i_mtime = inode->i_atime = inode->i_ctime = ts;

    dentry->d_time = dentry->d_parent->d_inode->i_version;
    d_instantiate(dentry, inode);

out:
    FREE(fid);
out2:
    unlock_super(sb);
    return err;
}

static int exfat_find(struct inode *dir, struct qstr *qname,
                      FILE_ID_T *fid)
{
    int err;

    if (qname->len == 0)
        return -ENOENT;

    err = FsLookupFile(dir, (UINT8 *) qname->name, fid);
    if (err)
       return -ENOENT;

    return 0;
}

static struct dentry *exfat_lookup(struct inode *dir, struct dentry *dentry,
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
                                   struct nameidata *nd)
#else
                                   unsigned int flags)
#endif
{
    struct super_block *sb = dir->i_sb;
    struct inode *inode;
    struct dentry *alias;
    FILE_ID_T *fid;
    loff_t i_pos;
    int err;

    lock_super(sb);
    
    fid = MALLOC(sizeof(FILE_ID_T));
    if (!fid) {
        err = -ENOMEM;
        goto out_fail2;
    }

    err = exfat_find(dir, &dentry->d_name, fid);
    if (err) {
        if (err == -ENOENT) {
            inode = NULL;
            goto out;
        }
        goto out_fail;
    }

    i_pos = ((loff_t) fid->dir.dir << 32) | (fid->entry & 0xffffffff);
    
    inode = exfat_build_inode(sb, fid, i_pos);
    if (IS_ERR(inode)) {
        err = PTR_ERR(inode);
        goto out_fail;
    }

    if (S_ISLNK(inode->i_mode) && (!EXFAT_I(inode)->target)) {
        EXFAT_I(inode)->target = MALLOC(i_size_read(inode)+1); 
        if (!EXFAT_I(inode)->target) {
            iput(inode);
            err = -ENOMEM;
            goto out_fail;
        }
        FsReadFile(dir, fid, EXFAT_I(inode)->target, i_size_read(inode), NULL); 
        *(EXFAT_I(inode)->target + i_size_read(inode)) = '\0'; 
    }

    alias = d_find_alias(inode);
    if (alias && !(alias->d_flags & DCACHE_DISCONNECTED)) {
        BUG_ON(d_unhashed(alias));
        if (!S_ISDIR(inode->i_mode))
            d_move(alias, dentry);
        iput(inode);

        FREE(fid);
        unlock_super(sb);
        return alias;
    }
    
out:
    FREE(fid);
    unlock_super(sb);
    dentry->d_op = sb->s_root->d_op;
    dentry->d_time = dentry->d_parent->d_inode->i_version;
    dentry = d_splice_alias(inode, dentry);
    if (dentry) {
        dentry->d_op = sb->s_root->d_op;
        dentry->d_time = dentry->d_parent->d_inode->i_version;
    }
    return dentry;

out_fail:
    FREE(fid);
out_fail2:
    unlock_super(sb);
    return ERR_PTR(err);
}

static int exfat_unlink(struct inode *dir, struct dentry *dentry)
{
    struct inode *inode = dentry->d_inode;
    struct super_block *sb = dir->i_sb;
    struct timespec ts;
    int err;

    lock_super(sb);

    ts = CURRENT_TIME_SEC;

    EXFAT_I(inode)->fid.size = i_size_read(inode); 

    err = FsRemoveFile(dir, &(EXFAT_I(inode)->fid));
    if (err) {
        if (err == FFS_PERMISSIONERR)
            err = -EPERM;
        else
            err = -EIO;
        goto out;
    }
    dir->i_version++;
    dir->i_mtime = dir->i_atime = ts;
    if (IS_DIRSYNC(dir))
        (void) exfat_sync_inode(dir);
    else
        mark_inode_dirty(dir);

    clear_nlink(inode);
    inode->i_mtime = inode->i_atime = ts;
    exfat_detach(inode);
    remove_inode_hash(inode); 

out:
    unlock_super(sb);
    return err;
}

static int exfat_symlink(struct inode *dir, struct dentry *dentry, const char *target)
{
    struct super_block *sb = dir->i_sb;
    struct inode *inode;
    struct timespec ts;
    FILE_ID_T *fid;
    UINT64 len = (UINT64) strlen(target);
    loff_t i_pos;
    int err;

    lock_super(sb);

    ts = CURRENT_TIME_SEC;
    
    fid = MALLOC(sizeof(FILE_ID_T));
    if (!fid) {
        err = -ENOMEM;
        goto out2;
    }

    err = FsCreateFile(dir, (UINT8 *) dentry->d_name.name, FM_SYMLINK, fid);
    if (err) {
        if (err == FFS_INVALIDPATH)
            err = -EINVAL;
        else if (err == FFS_FILEEXIST)
            err = -EEXIST;
        else if (err == FFS_FULL)
            err = -ENOSPC;
        else
            err = -EIO;
        goto out;
    }
    
    err = FsWriteFile(dir, fid, (char *) target, len, NULL);

    if (err) {
        FsRemoveFile(dir, fid);
        
        if (err == FFS_FULL)
            err = -ENOSPC;
        else
            err = -EIO;
        goto out;
    }

    dir->i_version++;
    dir->i_ctime = dir->i_mtime = dir->i_atime = ts;
    if (IS_DIRSYNC(dir))
        (void) exfat_sync_inode(dir);
    else
        mark_inode_dirty(dir);
    
    i_pos = ((loff_t) fid->dir.dir << 32) | (fid->entry & 0xffffffff);
    
    inode = exfat_build_inode(sb, fid, i_pos);
    if (IS_ERR(inode)) {
        err = PTR_ERR(inode);
        goto out;
    }
    inode->i_version++;
    inode->i_mtime = inode->i_atime = inode->i_ctime = ts;

    EXFAT_I(inode)->target = MALLOC(len+1);
    if (!EXFAT_I(inode)->target) {
        iput(inode);    
        err = -ENOMEM;
        goto out;
    }
    MEMCPY(EXFAT_I(inode)->target, target, len+1);
        
    dentry->d_time = dentry->d_parent->d_inode->i_version;
    d_instantiate(dentry, inode);

out:
    FREE(fid);
out2:
    unlock_super(sb);
    return err;
}

#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
static int exfat_mkdir(struct inode *dir, struct dentry *dentry, int mode)
{
    struct super_block *sb = dir->i_sb;
    struct inode *inode;
    struct timespec ts;
    FILE_ID_T *fid;
    loff_t i_pos;
    int err;

    lock_super(sb);

    ts = CURRENT_TIME_SEC;
    
    fid = MALLOC(sizeof(FILE_ID_T));
    if (!fid) {
        err = -ENOMEM;
        goto out2;
    }

    err = FsCreateDir(dir, (UINT8 *) dentry->d_name.name, fid);
    if (err) {
        if (err == FFS_INVALIDPATH)
            err = -EINVAL;
        else if (err == FFS_FILEEXIST)
            err = -EEXIST;
        else if (err == FFS_FULL)
            err = -ENOSPC;
        else
            err = -EIO;
        goto out;
    }
    dir->i_version++;
    dir->i_ctime = dir->i_mtime = dir->i_atime = ts;
    if (IS_DIRSYNC(dir))
        (void) exfat_sync_inode(dir);
    else
        mark_inode_dirty(dir);
    inc_nlink(dir);

    i_pos = ((loff_t) fid->dir.dir << 32) | (fid->entry & 0xffffffff);
    
    inode = exfat_build_inode(sb, fid, i_pos);
    if (IS_ERR(inode)) {
        err = PTR_ERR(inode);
        goto out;
    }
    inode->i_version++;
    inode->i_mtime = inode->i_atime = inode->i_ctime = ts;

    dentry->d_time = dentry->d_parent->d_inode->i_version;
    d_instantiate(dentry, inode);

out:
    FREE(fid);
out2:
    unlock_super(sb);
    return err;
}
#else
static int exfat_mkdir(struct inode *dir, struct dentry *dentry, umode_t mode)
{
    struct super_block *sb = dir->i_sb;
    struct inode *inode;
    struct timespec ts;
    FILE_ID_T *fid;
    loff_t i_pos;
    int err;

    lock_super(sb);

    ts = CURRENT_TIME_SEC;
    
    fid = MALLOC(sizeof(FILE_ID_T));
    if (!fid) {
        err = -ENOMEM;
        goto out2;
    }

    err = FsCreateDir(dir, (UINT8 *) dentry->d_name.name, fid);
    if (err) {
        if (err == FFS_INVALIDPATH)
            err = -EINVAL;
        else if (err == FFS_FILEEXIST)
            err = -EEXIST;
        else if (err == FFS_FULL)
            err = -ENOSPC;
        else
            err = -EIO;
        goto out;
    }
    dir->i_version++;
    dir->i_ctime = dir->i_mtime = dir->i_atime = ts;
    if (IS_DIRSYNC(dir))
        (void) exfat_sync_inode(dir);
    else
        mark_inode_dirty(dir);
    inc_nlink(dir);

    i_pos = ((loff_t) fid->dir.dir << 32) | (fid->entry & 0xffffffff);
    
    inode = exfat_build_inode(sb, fid, i_pos);
    if (IS_ERR(inode)) {
        err = PTR_ERR(inode);
        goto out;
    }
    inode->i_version++;
    inode->i_mtime = inode->i_atime = inode->i_ctime = ts;

    dentry->d_time = dentry->d_parent->d_inode->i_version;
    d_instantiate(dentry, inode);

out:
    FREE(fid);
out2:
    unlock_super(sb);
    return err;
}
#endif

static int exfat_rmdir(struct inode *dir, struct dentry *dentry)
{
    struct inode *inode = dentry->d_inode;
    struct super_block *sb = dir->i_sb;
    struct timespec ts;
    int err;

    lock_super(sb);

    ts = CURRENT_TIME_SEC;

    EXFAT_I(inode)->fid.size = i_size_read(inode); 

    err = FsRemoveDir(dir, &(EXFAT_I(inode)->fid));
    if (err) {
        if (err == FFS_INVALIDPATH)
            err = -EINVAL;
        else if (err == FFS_FILEEXIST) 
            err = -ENOTEMPTY;
        else if (err == FFS_NOTFOUND) 
            err = -ENOENT;
        else if (err == FFS_DIRBUSY)
            err = -EBUSY;
        else 
            err = -EIO;
        goto out;
    }
    dir->i_version++;
    dir->i_mtime = dir->i_atime = ts;
    if (IS_DIRSYNC(dir))
        (void) exfat_sync_inode(dir);
    else
        mark_inode_dirty(dir);
    drop_nlink(dir);

    clear_nlink(inode);
    inode->i_mtime = inode->i_atime = ts;
    exfat_detach(inode);
    remove_inode_hash(inode); 

out:
    unlock_super(sb);
    return err;
}

static int exfat_rename(struct inode *old_dir, struct dentry *old_dentry,
                        struct inode *new_dir, struct dentry *new_dentry)
{
    struct inode *old_inode, *new_inode;
    struct super_block *sb = old_dir->i_sb;
    struct timespec ts;
    loff_t i_pos;
    int err;

    lock_super(sb);

    old_inode = old_dentry->d_inode;
    new_inode = new_dentry->d_inode;

    ts = CURRENT_TIME_SEC;

    EXFAT_I(old_inode)->fid.size = i_size_read(old_inode); 

    err = FsMoveFile(old_dir, &(EXFAT_I(old_inode)->fid), new_dir, (UINT8 *) new_dentry->d_name.name);
    if (err) {
        if (err == FFS_PERMISSIONERR)
            err = -EPERM;
        else if (err == FFS_INVALIDPATH)
            err = -EINVAL;
        else if (err == FFS_FILEEXIST)
            err = -EEXIST;
        else if (err == FFS_NOTFOUND)
            err = -ENOENT;
        else if (err == FFS_FULL)
            err = -ENOSPC;
        else
            err = -EIO;
        goto out;
    }
    new_dir->i_version++;
    new_dir->i_ctime = new_dir->i_mtime = new_dir->i_atime = ts;
    if (IS_DIRSYNC(new_dir))
        (void) exfat_sync_inode(new_dir);
    else
        mark_inode_dirty(new_dir);
                
    i_pos = ((loff_t) EXFAT_I(old_inode)->fid.dir.dir << 32) | 
                     (EXFAT_I(old_inode)->fid.entry & 0xffffffff);

    exfat_detach(old_inode);
    exfat_attach(old_inode, i_pos);
    if (IS_DIRSYNC(new_dir))
        (void) exfat_sync_inode(old_inode);
    else
        mark_inode_dirty(old_inode);

    if ((S_ISDIR(old_inode->i_mode)) && (old_dir != new_dir)) {
        drop_nlink(old_dir);
        if (!new_inode) inc_nlink(new_dir);
    }

    old_dir->i_version++;
    old_dir->i_ctime = old_dir->i_mtime = ts;
    if (IS_DIRSYNC(old_dir))
        (void) exfat_sync_inode(old_dir);
    else
        mark_inode_dirty(old_dir);

    if (new_inode) {
        exfat_detach(new_inode);
        drop_nlink(new_inode);
        if (S_ISDIR(new_inode->i_mode))
            drop_nlink(new_inode);
        new_inode->i_ctime = ts;
        (void) exfat_sync_inode(new_inode);
    }

out:
    unlock_super(sb);
    return err;
}

static int exfat_cont_expand(struct inode *inode, loff_t size)
{
    struct address_space *mapping = inode->i_mapping;
    loff_t start = i_size_read(inode), count = size - i_size_read(inode);
    int err;

    err = generic_cont_expand_simple(inode, size);
    if (err)
        goto out;

    inode->i_ctime = inode->i_mtime = CURRENT_TIME_SEC;
    mark_inode_dirty(inode);
    
    if (IS_SYNC(inode)) {
        int err2;

        err = filemap_fdatawrite_range(mapping, start,
                                       start + count - 1);
        err2 = sync_mapping_buffers(mapping);
        if (!err)
                err = err2;
        err2 = write_inode_now(inode, 1);
        if (!err)
                err = err2;
        if (!err) {
                err =  filemap_fdatawait_range(mapping, start,
                                               start + count - 1);
        }
    }
out:
    return err;
}

static int exfat_allow_set_time(struct exfat_sb_info *sbi, struct inode *inode)
{
    mode_t allow_utime = sbi->options.allow_utime;

    if (current_fsuid() != inode->i_uid) {
        if (in_group_p(inode->i_gid))
            allow_utime >>= 3;
        if (allow_utime & MAY_WRITE)
            return 1;
    }

    return 0;    
}

static int exfat_sanitize_mode(const struct exfat_sb_info *sbi,
                               struct inode *inode, umode_t *mode_ptr)
{
    mode_t mask, perm;

    if (S_ISREG(inode->i_mode) || S_ISLNK(inode->i_mode))
        mask = sbi->options.fs_fmask;
    else
        mask = sbi->options.fs_dmask;

    perm = *mode_ptr & ~(S_IFMT | mask);

    if ((perm & (S_IRUGO | S_IXUGO)) != (inode->i_mode & (S_IRUGO|S_IXUGO)))
        return -EPERM;
    if (exfat_mode_can_hold_ro(inode)) {
        if ((perm & S_IWUGO) && ((perm & S_IWUGO) != (S_IWUGO & ~mask)))
            return -EPERM;
    } else {
        if ((perm & S_IWUGO) != (S_IWUGO & ~mask))
            return -EPERM;
    }

    *mode_ptr &= S_IFMT | perm;

    return 0;
}

static int exfat_setattr(struct dentry *dentry, struct iattr *ia)
{

    struct exfat_sb_info *sbi = EXFAT_SB(dentry->d_sb);
    struct inode *inode = dentry->d_inode;
    unsigned int ia_valid;
    umode_t perm, sticky;
    UINT32 attr;
    int err;

    if (ia->ia_valid & ATTR_SIZE) {
        if (ia->ia_size > i_size_read(inode)) {
            err = exfat_cont_expand(inode, ia->ia_size);
            if (err || ia->ia_valid == ATTR_SIZE)
                goto out;
            ia->ia_valid &= ~ATTR_SIZE;
        }
    }

    ia_valid = ia->ia_valid;
	if (ia_valid & (ATTR_MTIME_SET | ATTR_ATIME_SET | ATTR_TIMES_SET)) {
		if (exfat_allow_set_time(sbi, inode))
			ia->ia_valid &= ~(ATTR_MTIME_SET | ATTR_ATIME_SET | ATTR_TIMES_SET);
	}

    err = inode_change_ok(inode, ia);
    ia->ia_valid = ia_valid;
    if (err) {
        goto out;
    }

    if (((ia->ia_valid & ATTR_UID) &&
         (ia->ia_uid != sbi->options.fs_uid)) ||
        ((ia->ia_valid & ATTR_GID) &&
         (ia->ia_gid != sbi->options.fs_gid)) ||
        ((ia->ia_valid & ATTR_MODE) &&
         (ia->ia_mode & ~(S_IFREG | S_IFLNK | S_IFDIR | S_ISVTX | S_IRWXUGO))))
        err = -EPERM;

    if (err) {
        goto out;
    }

    if (ia->ia_valid & ATTR_MODE) {
        if (exfat_sanitize_mode(sbi, inode, &ia->ia_mode) < 0)
            ia->ia_valid &= ~ATTR_MODE;
    }

    if (ia->ia_valid & ATTR_MODE) {
        attr = EXFAT_I(inode)->fid.attr;
        perm = ia->ia_mode & S_IRWXUGO;
        sticky = ia->ia_mode & S_ISVTX;
        
        if (perm & S_IWUGO)
            attr &= ~ATTR_READONLY;
        else
            attr |= ATTR_READONLY;

        if (sticky & S_ISVTX)
            attr |= ATTR_HIDDEN | ATTR_SYSTEM;
        else
            attr &= ~(ATTR_HIDDEN | ATTR_SYSTEM);
            
        err = FsSetAttr(inode, attr);
        if (err) goto out;
    }

    EXFAT_I(inode)->fid.size = i_size_read(inode);  

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,35)
    if (ia->ia_valid) {
        err = inode_setattr(inode, ia);
    }
#elif LINUX_VERSION_CODE < KERNEL_VERSION(2,6,36)
    if (ia->ia_valid & ATTR_SIZE) {
        err = simple_setsize(inode, ia->ia_size);
        if (err) goto out;
        exfat_truncate(inode, ia->ia_size);
    }
    generic_setattr(inode, ia);
    mark_inode_dirty(inode);
#else
    if (ia->ia_valid & ATTR_SIZE) {
        truncate_setsize(inode, ia->ia_size);
        exfat_truncate(inode, ia->ia_size);
    }
    setattr_copy(inode, ia);
    mark_inode_dirty(inode);
#endif

out:
    return err;
}

static int exfat_getattr(struct vfsmount *mnt, struct dentry *dentry, struct kstat *stat)
{
    struct inode *inode = dentry->d_inode;
    generic_fillattr(inode, stat);
    return 0;
}

const struct inode_operations exfat_dir_inode_operations = {
    .create        = exfat_create,
    .lookup        = exfat_lookup,
    .unlink        = exfat_unlink,
    .symlink       = exfat_symlink,
    .mkdir         = exfat_mkdir,
    .rmdir         = exfat_rmdir,
    .rename        = exfat_rename,
    .setattr       = exfat_setattr,
    .getattr       = exfat_getattr,
};

static void *exfat_follow_link(struct dentry *dentry, struct nameidata *nd)
{
    struct exfat_inode_info *ei = EXFAT_I(dentry->d_inode);

    nd_set_link(nd, (char *)(ei->target));
    return NULL;
}

const struct inode_operations exfat_symlink_inode_operations = {
    .readlink    = generic_readlink,
    .follow_link = exfat_follow_link,
};

static int exfat_file_release(struct inode *inode, struct file *filp)
{
#if (FFS_CONFIG_DELAYED_SYNC == 0)
    EXFAT_I(inode)->fid.size = i_size_read(inode);
    return 0;
#else
    struct super_block *sb = inode->i_sb;
    int err = 0;

	DEBUG_FS_MSG("close(0x%x) \n", filp);
	
    EXFAT_I(inode)->fid.size = i_size_read(inode);
    err = FsSyncVol(sb, 0);
    
    return err;
#endif
}

const struct file_operations exfat_file_operations = {
    .llseek      = generic_file_llseek,
    .read        = do_sync_read,
    .write       = do_sync_write,
    .aio_read    = generic_file_aio_read,
    .aio_write   = generic_file_aio_write,
    .mmap        = generic_file_mmap,
    .release     = exfat_file_release,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,35)
    .ioctl       = exfat_generic_ioctl,
#else
    .unlocked_ioctl  = exfat_generic_ioctl,
#endif
    .fsync       = exfat_file_fsync,
    .splice_read = generic_file_splice_read,
};

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,35)
static void exfat_truncate(struct inode *inode)
{
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    int err;

//    lock_super(sb);

    if (EXFAT_I(inode)->mmu_private > i_size_read(inode)) 
        EXFAT_I(inode)->mmu_private = i_size_read(inode);

    if (EXFAT_I(inode)->fid.start_clu == 0) return;

    err = FsTruncateFile(inode, i_size_read(inode)); 
    if (err) return;

    inode->i_ctime = inode->i_mtime = CURRENT_TIME_SEC;
    if (IS_DIRSYNC(inode)) 
        (void) exfat_sync_inode(inode);
    else 
        mark_inode_dirty(inode);

    inode->i_blocks = ((i_size_read(inode)+(p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1)) >> inode->i_blkbits;
//    unlock_super(sb);
}
#else
static void exfat_truncate(struct inode *inode, loff_t offset)
{
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    int err;

//    lock_super(sb);

    if (EXFAT_I(inode)->mmu_private > offset) 
        EXFAT_I(inode)->mmu_private = offset;

    if (EXFAT_I(inode)->fid.start_clu == 0) return;

    err = FsTruncateFile(inode, offset); 
    if (err) return;

    inode->i_ctime = inode->i_mtime = CURRENT_TIME_SEC;
    if (IS_DIRSYNC(inode)) 
        (void) exfat_sync_inode(inode);
    else 
        mark_inode_dirty(inode);

    inode->i_blocks = ((offset + (p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1)) >> inode->i_blkbits;
//    unlock_super(sb);
}
#endif

const struct inode_operations exfat_file_inode_operations = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,35)
    .truncate    = exfat_truncate,
#endif
    .setattr     = exfat_setattr,
    .getattr     = exfat_getattr,
};


static int exfat_bmap(struct inode *inode, sector_t sector, sector_t *phys,
                      unsigned long *mapped_blocks, int *create)
{
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    BD_INFO_T *p_bd = &(sbi->bd_info);
    const unsigned long blocksize = sb->s_blocksize;
    const unsigned char blocksize_bits = sb->s_blocksize_bits;
    sector_t last_block;
    int err, clu_offset, sec_offset;
    unsigned int cluster;

    *phys = 0;
    *mapped_blocks = 0;

    if ((p_fs->vol_type == FAT12) || (p_fs->vol_type == FAT16)) { 
        if (inode->i_ino == EXFAT_ROOT_INO) {
            if (sector < (p_fs->dentries_in_root >> (p_bd->sector_size_bits-DENTRY_SIZE_BITS))) {
                *phys = sector + p_fs->root_start_sector;
                *mapped_blocks = 1;
            }
            return 0;
        }
    }

    last_block = (i_size_read(inode) + (blocksize - 1)) >> blocksize_bits;
    if (sector >= last_block) {
        if (*create == 0) return 0;
    }
    else {
        *create = 0;
    }

    clu_offset = sector >> p_fs->sectors_per_clu_bits;  /* cluster offset */
    sec_offset = sector & (p_fs->sectors_per_clu - 1);  /* sector offset in cluster */

    EXFAT_I(inode)->fid.size = i_size_read(inode); 

    err = FsMapCluster(inode, clu_offset, &cluster);
    
    if (err) {
        if (err == FFS_FULL) 
            return -ENOSPC;
        else 
            return -EIO;
    }
    else if (cluster != CLUSTER_32(~0)) {
        *phys = START_SECTOR(cluster) + sec_offset;
        *mapped_blocks = p_fs->sectors_per_clu - sec_offset;
    }
    
    return 0;
}

static int exfat_get_block(struct inode *inode, sector_t iblock,
                           struct buffer_head *bh_result, int create)
{
    struct super_block *sb = inode->i_sb;
    unsigned long max_blocks = bh_result->b_size >> inode->i_blkbits;
    int err;
    unsigned long mapped_blocks;
    sector_t phys;

//    lock_super(sb);
    
    err = exfat_bmap(inode, iblock, &phys, &mapped_blocks, &create);
    if (err) {
//        unlock_super(sb);
        return err;
    }

    if (phys) {
        max_blocks = min(mapped_blocks, max_blocks);
        if (create) {
            EXFAT_I(inode)->mmu_private += max_blocks << sb->s_blocksize_bits;
            set_buffer_new(bh_result);
        }
        map_bh(bh_result, sb, phys);
    }

//    unlock_super(sb);
        
    bh_result->b_size = max_blocks << sb->s_blocksize_bits;
    return 0;
}

static int exfat_readpage(struct file *file, struct page *page)
{
    int ret;
    ret = block_read_full_page(page, exfat_get_block);
    return ret;
}

static int exfat_readpages(struct file *file, struct address_space *mapping,
                           struct list_head *pages, unsigned nr_pages)
{
    int ret;
    ret = mpage_readpages(mapping, pages, nr_pages, exfat_get_block);
    return ret;
}

static int exfat_writepage(struct page *page, struct writeback_control *wbc)
{
    int ret;
    ret = block_write_full_page(page, exfat_get_block, wbc);
    return ret;
}

static int exfat_writepages(struct address_space *mapping,
                            struct writeback_control *wbc)
{
    int ret;
    ret = mpage_writepages(mapping, wbc, exfat_get_block);
    return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(2,6,34)
static void exfat_write_failed(struct address_space *mapping, loff_t to)
{
    struct inode *inode = mapping->host;
 
    if (to > i_size_read(inode)) {
        truncate_pagecache(inode, to, i_size_read(inode));
        EXFAT_I(inode)->fid.size = to;
        exfat_truncate(inode, i_size_read(inode));
    }
}
#endif

static int exfat_write_begin(struct file *file, struct address_space *mapping,
                             loff_t pos, unsigned len, unsigned flags,
                             struct page **pagep, void **fsdata)
{
    int err;

    *pagep = NULL;
#if LINUX_VERSION_CODE == KERNEL_VERSION(2,6,35)
    err = cont_write_begin_newtrunc(file, mapping, pos, len, flags, pagep, fsdata,
                exfat_get_block,
                &EXFAT_I(mapping->host)->mmu_private);
#else
    err = cont_write_begin(file, mapping, pos, len, flags, pagep, fsdata,
                exfat_get_block,
                &EXFAT_I(mapping->host)->mmu_private);
#endif
#if LINUX_VERSION_CODE > KERNEL_VERSION(2,6,34)
    if (err < 0)
        exfat_write_failed(mapping, pos+len);
#endif

    return err;
}

static int exfat_write_end(struct file *file, struct address_space *mapping,
                           loff_t pos, unsigned len, unsigned copied,
                           struct page *pagep, void *fsdata)
{
    struct inode *inode = mapping->host;
    int err;

    err = generic_write_end(file, mapping, pos, len, copied, pagep, fsdata);
#if LINUX_VERSION_CODE > KERNEL_VERSION(2,6,34)
    if (err < len)
        exfat_write_failed(mapping, pos+len);
#endif

    if (!(err < 0) && !(EXFAT_I(inode)->fid.attr & ATTR_ARCHIVE)) {
        inode->i_mtime = inode->i_ctime = CURRENT_TIME_SEC;
        EXFAT_I(inode)->fid.attr |= ATTR_ARCHIVE;
        mark_inode_dirty(inode);
    }
    return err;
}

static ssize_t exfat_direct_IO(int rw, struct kiocb *iocb,
                               const struct iovec *iov,
                               loff_t offset, unsigned long nr_segs)
{
    struct file *file = iocb->ki_filp;
    struct address_space *mapping = file->f_mapping;
    struct inode *inode = file->f_mapping->host;
    ssize_t ret;

    if (rw == WRITE) {
        loff_t size = offset + iov_length(iov, nr_segs);
        if (EXFAT_I(inode)->mmu_private < size) {
            return 0;
        }
    }

#if LINUX_VERSION_CODE == KERNEL_VERSION(2,6,35)
    ret = blockdev_direct_IO_newtrunc(rw, iocb, inode, inode->i_sb->s_bdev, iov,
                  offset, nr_segs, exfat_get_block, NULL);
#elif LINUX_VERSION_CODE > KERNEL_VERSION(2,6,39)
    ret = blockdev_direct_IO(rw, iocb, inode, iov,
                  offset, nr_segs, exfat_get_block);
#else
    ret = blockdev_direct_IO(rw, iocb, inode, inode->i_sb->s_bdev, iov,
                  offset, nr_segs, exfat_get_block, NULL);
#endif
#if LINUX_VERSION_CODE > KERNEL_VERSION(2,6,34)
    if ((ret < 0) && (rw & WRITE))
        exfat_write_failed(mapping, offset+iov_length(iov, nr_segs));
#endif
    return ret;
}

static sector_t _exfat_bmap(struct address_space *mapping, sector_t block)
{
    sector_t blocknr;

#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
    down_read(&mapping->host->i_alloc_sem);
#else
    down_read(&EXFAT_I(mapping->host)->truncate_lock);
#endif
    blocknr = generic_block_bmap(mapping, block, exfat_get_block);
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
    up_read(&mapping->host->i_alloc_sem);
#else
    up_read(&EXFAT_I(mapping->host)->truncate_lock);
#endif

    return blocknr;
}

const struct address_space_operations exfat_aops = {
    .readpage    = exfat_readpage,
    .readpages   = exfat_readpages,
    .writepage   = exfat_writepage,
    .writepages  = exfat_writepages,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,39)
    .sync_page   = block_sync_page,
#endif
    .write_begin = exfat_write_begin,
    .write_end   = exfat_write_end,
    .direct_IO   = exfat_direct_IO,
    .bmap        = _exfat_bmap
};

static inline unsigned long exfat_hash(loff_t i_pos)
{
    return hash_32(i_pos, EXFAT_HASH_BITS);
}

static struct inode *exfat_iget(struct super_block *sb, loff_t i_pos)
{
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    struct hlist_node *node;
    struct exfat_inode_info *info;
    struct inode *inode = NULL;
    struct hlist_head *head = sbi->inode_hashtable + exfat_hash(i_pos);

    spin_lock(&sbi->inode_hash_lock);
    hlist_for_each_entry(info, node, head, i_fat_hash)
    {
        BUG_ON(info->vfs_inode.i_sb != sb);
        if (i_pos != info->i_pos)
            continue;
        inode = igrab(&info->vfs_inode);
        if (inode)
            break;
    }
    spin_unlock(&sbi->inode_hash_lock);
    return inode;
}

static void exfat_attach(struct inode *inode, loff_t i_pos)
{
    struct exfat_sb_info *sbi = EXFAT_SB(inode->i_sb);
    struct hlist_head *head = sbi->inode_hashtable + exfat_hash(i_pos);

    spin_lock(&sbi->inode_hash_lock);
    EXFAT_I(inode)->i_pos = i_pos;
    hlist_add_head(&EXFAT_I(inode)->i_fat_hash, head);
    spin_unlock(&sbi->inode_hash_lock);
}

static void exfat_detach(struct inode *inode)
{
    struct exfat_sb_info *sbi = EXFAT_SB(inode->i_sb);

    spin_lock(&sbi->inode_hash_lock);
    EXFAT_I(inode)->i_pos = 0;
    hlist_del_init(&EXFAT_I(inode)->i_fat_hash);
    spin_unlock(&sbi->inode_hash_lock);
}

static int exfat_fill_inode(struct inode *inode, FILE_ID_T *fid)
{
    struct exfat_sb_info *sbi = EXFAT_SB(inode->i_sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    DIR_ENTRY_T info;

    memcpy(&(EXFAT_I(inode)->fid), fid, sizeof(FILE_ID_T));

    FsReadStat(inode, &info);

    EXFAT_I(inode)->i_pos = 0;
    EXFAT_I(inode)->target = NULL;
    inode->i_uid = sbi->options.fs_uid;
    inode->i_gid = sbi->options.fs_gid;
    inode->i_version++;
    inode->i_generation = get_seconds();
    
    if (info.Attr & ATTR_SUBDIR) { /* directory */
        inode->i_generation &= ~1;
        inode->i_mode = exfat_make_mode(sbi, info.Attr, S_IRWXUGO);
        inode->i_op = &exfat_dir_inode_operations;
        inode->i_fop = &exfat_dir_operations;

        i_size_write(inode, info.Size);
        EXFAT_I(inode)->mmu_private = i_size_read(inode);
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
        inode->i_nlink = info.NumSubdirs;
#else
		set_nlink(inode, info.NumSubdirs);
#endif
    } else if (info.Attr & ATTR_SYMLINK) { /* symbolic link */
        inode->i_generation |= 1;
        inode->i_mode = exfat_make_mode(sbi, info.Attr, S_IRWXUGO);
        inode->i_op = &exfat_symlink_inode_operations;

        i_size_write(inode, info.Size);
        EXFAT_I(inode)->mmu_private = i_size_read(inode); 
    } else { /* regular file */
        inode->i_generation |= 1;
        inode->i_mode = exfat_make_mode(sbi, info.Attr, S_IRWXUGO);
        inode->i_op = &exfat_file_inode_operations;
        inode->i_fop = &exfat_file_operations;
        inode->i_mapping->a_ops = &exfat_aops;
        inode->i_mapping->nrpages = 0;

        i_size_write(inode, info.Size);
        EXFAT_I(inode)->mmu_private = i_size_read(inode); 
    }
    inode->i_blocks = ((i_size_read(inode)+(p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1)) >> inode->i_blkbits;

    exfat_save_attr(inode, info.Attr);
    exfat_time_fat2unix(sbi, &inode->i_mtime, &info.ModifyTimestamp);
    exfat_time_fat2unix(sbi, &inode->i_ctime, &info.CreateTimestamp);
    exfat_time_fat2unix(sbi, &inode->i_atime, &info.AccessTimestamp);

    return 0;
}

static struct inode *exfat_build_inode(struct super_block *sb,
                                       FILE_ID_T *fid, loff_t i_pos)
{
    struct inode *inode;
    int err;

    inode = exfat_iget(sb, i_pos);
    if (inode)
        goto out;
    inode = new_inode(sb);
    if (!inode) {
        inode = ERR_PTR(-ENOMEM);
        goto out;
    }
    inode->i_ino = iunique(sb, EXFAT_ROOT_INO);
    inode->i_version = 1;
    err = exfat_fill_inode(inode, fid);
    if (err) {
        iput(inode);
        inode = ERR_PTR(err);
        goto out;
    }
    exfat_attach(inode, i_pos);
    insert_inode_hash(inode);
out:
    return inode;
}

static int exfat_sync_inode(struct inode *inode)
{
    return exfat_write_inode(inode, NULL);
}


static struct inode *exfat_alloc_inode(struct super_block *sb)
{
    struct exfat_inode_info *ei;

    ei = kmem_cache_alloc(exfat_inode_cachep, GFP_NOFS);
    if (!ei) {
        return NULL;
    }
    return &ei->vfs_inode;
}

static void exfat_destroy_inode(struct inode *inode)
{
    FREE(EXFAT_I(inode)->target);
    EXFAT_I(inode)->target = NULL;
    
    kmem_cache_free(exfat_inode_cachep, EXFAT_I(inode));
}

static int exfat_write_inode(struct inode *inode, struct writeback_control *wbc)
{
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    DIR_ENTRY_T info;

    if (inode->i_ino == EXFAT_ROOT_INO) {
        return 0;
    }
        
    info.Attr = exfat_make_attr(inode); 
    info.Size = i_size_read(inode); 
    
    exfat_time_unix2fat(sbi, &inode->i_mtime, &info.ModifyTimestamp);
    exfat_time_unix2fat(sbi, &inode->i_ctime, &info.CreateTimestamp);
    exfat_time_unix2fat(sbi, &inode->i_atime, &info.AccessTimestamp);

    FsWriteStat(inode, &info);
    return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,36)
static void exfat_delete_inode(struct inode *inode)
{
    truncate_inode_pages(&inode->i_data, 0);
    i_size_write(inode, 0); 
    clear_inode(inode);
}

static void exfat_clear_inode(struct inode *inode)
{
    exfat_detach(inode);
    remove_inode_hash(inode); 
}
#elif LINUX_VERSION_CODE < KERNEL_VERSION(2,6,37)
static void exfat_evict_inode(struct inode *inode)
{
    if (inode->i_data.nrpages)
        truncate_inode_pages(&inode->i_data, 0);
        
    if (!inode->i_nlink)
        i_size_write(inode, 0); 
        
    invalidate_inode_buffers(inode);
    end_writeback(inode);
    exfat_detach(inode);
    remove_inode_hash(inode); 
}
#elif LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
static void exfat_evict_inode(struct inode *inode)
{
    if (inode->i_data.nrpages)
        truncate_inode_pages(&inode->i_data, 0);
        
    if (!inode->i_nlink)
        i_size_write(inode, 0); 
        
    invalidate_inode_buffers(inode);
    end_writeback(inode);
    exfat_detach(inode);
}
#else
static void exfat_evict_inode(struct inode *inode)
{
    if (inode->i_data.nrpages)
        truncate_inode_pages(&inode->i_data, 0);
        
    if (!inode->i_nlink)
        i_size_write(inode, 0); 
        
    invalidate_inode_buffers(inode);
    clear_inode(inode);
    exfat_detach(inode);
}
#endif


static void exfat_put_super(struct super_block *sb)
{
    struct exfat_sb_info *sbi = EXFAT_SB(sb);

    FsUmountVol(sb);

    sb->s_dirt = 0;

    iput(sbi->buf_inode);

    if (sbi->nls_disk) {
        unload_nls(sbi->nls_disk);
    }
    if (sbi->nls_io) {
        unload_nls(sbi->nls_io);
    }
    if (sbi->options.iocharset != exfat_default_iocharset) {
        kfree(sbi->options.iocharset);
    }

    sb->s_fs_info = NULL;
    kfree(sbi);
}

static void exfat_write_super(struct super_block *sb)
{
    lock_super(sb);

    if (!(sb->s_flags & MS_RDONLY))
        FsSyncVol(sb, 0);

    unlock_super(sb);
}

static int exfat_sync_fs(struct super_block *sb, int wait)
{
    int err = 0;

    if (sb->s_dirt) {
        lock_super(sb);
        err = FsSyncVol(sb, 0);
        unlock_super(sb);
    }
    return err;
}

static int exfat_statfs(struct dentry *dentry, struct kstatfs *buf)
{
    struct super_block *sb = dentry->d_sb;
    u64 id = huge_encode_dev(sb->s_bdev->bd_dev);
    VOL_INFO_T info;

    FsGetVolInfo(dentry->d_sb, &info);

    buf->f_type = dentry->d_sb->s_magic;
    buf->f_bsize = info.ClusterSize;
    buf->f_blocks = info.NumClusters;
    buf->f_bfree = info.FreeClusters;
    buf->f_bavail = info.FreeClusters;
    buf->f_fsid.val[0] = (u32)id;
    buf->f_fsid.val[1] = (u32)(id >> 32);
    buf->f_namelen = MAX_NAME_LENGTH * MAX_CHARSET_SIZE;

    return 0;
}

static int exfat_remount(struct super_block *sb, int *flags, char *data)
{
    *flags |= MS_NODIRATIME;
    return 0;
}

#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
static int exfat_show_options(struct seq_file *m, struct vfsmount *mnt)
{
    struct exfat_sb_info *sbi = EXFAT_SB(mnt->mnt_sb);
    struct exfat_mount_options *opts = &sbi->options;

    if (opts->fs_uid != 0)
        seq_printf(m, ",uid=%u", opts->fs_uid);
    if (opts->fs_gid != 0)
        seq_printf(m, ",gid=%u", opts->fs_gid);
    seq_printf(m, ",fmask=%04o", opts->fs_fmask);
    seq_printf(m, ",dmask=%04o", opts->fs_dmask);
    if (opts->allow_utime)
        seq_printf(m, ",allow_utime=%04o", opts->allow_utime);
    if (sbi->nls_disk)
        seq_printf(m, ",codepage=%s", sbi->nls_disk->charset);
    if (sbi->nls_io)
        seq_printf(m, ",iocharset=%s", sbi->nls_io->charset);
    seq_printf(m, ",namecase=%u", opts->casesensitive);
    if (opts->errors == EXFAT_ERRORS_CONT)
        seq_puts(m, ",errors=continue");
    else if (opts->errors == EXFAT_ERRORS_PANIC)
        seq_puts(m, ",errors=panic");
    else
        seq_puts(m, ",errors=remount-ro");

    return 0;
}
#else
static int exfat_show_options(struct seq_file *m, struct dentry *root)
{
    struct exfat_sb_info *sbi = EXFAT_SB(root->d_sb);
    struct exfat_mount_options *opts = &sbi->options;

    if (opts->fs_uid != 0)
        seq_printf(m, ",uid=%u", opts->fs_uid);
    if (opts->fs_gid != 0)
        seq_printf(m, ",gid=%u", opts->fs_gid);
    seq_printf(m, ",fmask=%04o", opts->fs_fmask);
    seq_printf(m, ",dmask=%04o", opts->fs_dmask);
    if (opts->allow_utime)
        seq_printf(m, ",allow_utime=%04o", opts->allow_utime);
    if (sbi->nls_disk)
        seq_printf(m, ",codepage=%s", sbi->nls_disk->charset);
    if (sbi->nls_io)
        seq_printf(m, ",iocharset=%s", sbi->nls_io->charset);
    seq_printf(m, ",namecase=%u", opts->casesensitive);
    if (opts->errors == EXFAT_ERRORS_CONT)
        seq_puts(m, ",errors=continue");
    else if (opts->errors == EXFAT_ERRORS_PANIC)
        seq_puts(m, ",errors=panic");
    else
        seq_puts(m, ",errors=remount-ro");

    return 0;
}
#endif

const struct super_operations exfat_sops = {
    .alloc_inode   = exfat_alloc_inode,
    .destroy_inode = exfat_destroy_inode,
    .write_inode   = exfat_write_inode,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,36)
    .delete_inode  = exfat_delete_inode,
    .clear_inode   = exfat_clear_inode,
#else
    .evict_inode  = exfat_evict_inode,
#endif
    .put_super     = exfat_put_super,
    .write_super   = exfat_write_super,
    .sync_fs       = exfat_sync_fs,
    .statfs        = exfat_statfs,
    .remount_fs    = exfat_remount,
    .show_options  = exfat_show_options,
};


enum {
    Opt_uid, 
    Opt_gid, 
    Opt_umask, 
    Opt_dmask, 
    Opt_fmask, 
    Opt_allow_utime,
    Opt_codepage, 
    Opt_charset,
    Opt_namecase, 
    Opt_debug,
    Opt_err_cont,
    Opt_err_panic,
    Opt_err_ro, 
    Opt_err
};

static const match_table_t exfat_tokens = {
    {Opt_uid, "uid=%u"},
    {Opt_gid, "gid=%u"},
    {Opt_umask, "umask=%o"},
    {Opt_dmask, "dmask=%o"},
    {Opt_fmask, "fmask=%o"},
    {Opt_allow_utime, "allow_utime=%o"},
    {Opt_codepage, "codepage=%u"},
    {Opt_charset, "iocharset=%s"},
    {Opt_namecase, "namecase=%u"},
    {Opt_debug, "debug"},
    {Opt_err_cont, "errors=continue"},
    {Opt_err_panic, "errors=panic"},
    {Opt_err_ro, "errors=remount-ro"},
    {Opt_err, NULL}
};

static int parse_options(char *options, int silent, int *debug,
                         struct exfat_mount_options *opts)
{
    char *p;
    substring_t args[MAX_OPT_ARGS];
    int option;
    char *iocharset;

    opts->fs_uid = current_uid();
    opts->fs_gid = current_gid();
    opts->fs_fmask = opts->fs_dmask = current->fs->umask;
    opts->allow_utime = (unsigned short) -1;
    opts->codepage = exfat_default_codepage;
    opts->iocharset = exfat_default_iocharset;
    opts->casesensitive = 0;
    opts->errors = EXFAT_ERRORS_RO;
    *debug = 0;

    if (!options)
        goto out;

    while ((p = strsep(&options, ",")) != NULL) {
        int token;
        if (!*p)
            continue;

        token = match_token(p, exfat_tokens, args);
        switch (token) {
        case Opt_uid:
            if (match_int(&args[0], &option))
                return 0;
            opts->fs_uid = option;
            break;
        case Opt_gid:
            if (match_int(&args[0], &option))
                return 0;
            opts->fs_gid = option;
            break;
        case Opt_umask:
        case Opt_dmask:
        case Opt_fmask:
            if (match_octal(&args[0], &option))
                return 0;
			if (token != Opt_dmask)
            opts->fs_fmask = option;
			if (token != Opt_fmask)
				opts->fs_dmask = option;
            break;
        case Opt_allow_utime:
            if (match_octal(&args[0], &option))
                return 0;
            opts->allow_utime = option & (S_IWGRP | S_IWOTH);
            break;            
        case Opt_codepage:
            if (match_int(&args[0], &option))
                return 0;
            opts->codepage = option;
            break;
        case Opt_charset:
            if (opts->iocharset != exfat_default_iocharset)
                kfree(opts->iocharset);
            iocharset = match_strdup(&args[0]);
            if (!iocharset)
                return -ENOMEM;
            opts->iocharset = iocharset;
            break;
        case Opt_namecase:
            if (match_int(&args[0], &option))
                return 0;
            opts->casesensitive = option;
            break;
        case Opt_err_cont:
            opts->errors = EXFAT_ERRORS_CONT;
            break;
        case Opt_err_panic:
            opts->errors = EXFAT_ERRORS_PANIC;
            break;
        case Opt_err_ro:
            opts->errors = EXFAT_ERRORS_RO;
            break;
        case Opt_debug:
            *debug = 1;
            break;
        default:
            if (!silent) {
                printk(KERN_ERR "EXFAT: Unrecognized mount option %s or missing value\n", p);
            }
            return -EINVAL;
        }
    }

out: 
    if (opts->allow_utime == (unsigned short) -1)
        opts->allow_utime = ~opts->fs_dmask & (S_IWGRP | S_IWOTH);

    return 0;
}

static void exfat_hash_init(struct super_block *sb)
{
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    int i;

    spin_lock_init(&sbi->inode_hash_lock);
    for (i = 0; i < EXFAT_HASH_SIZE; i++)
        INIT_HLIST_HEAD(&sbi->inode_hashtable[i]);
}

static int exfat_read_root(struct inode *inode, loff_t *i_pos)
{
    struct super_block *sb = inode->i_sb;
    struct exfat_sb_info *sbi = EXFAT_SB(sb);
    FS_INFO_T *p_fs = &(sbi->fs_info);
    DIR_ENTRY_T info;

    EXFAT_I(inode)->fid.dir.dir = p_fs->root_dir;
    EXFAT_I(inode)->fid.dir.flags = 0x01;
    EXFAT_I(inode)->fid.entry = -1;
    EXFAT_I(inode)->fid.start_clu = p_fs->root_dir;
    EXFAT_I(inode)->fid.flags = 0x01;
    EXFAT_I(inode)->fid.type = TYPE_DIR;
    EXFAT_I(inode)->fid.rwoffset = 0;
    EXFAT_I(inode)->fid.hint_last_off = -1;
    
    EXFAT_I(inode)->i_pos = 0;
    EXFAT_I(inode)->target = NULL;
    
    FsReadStat(inode, &info);
    
    inode->i_uid = sbi->options.fs_uid;
    inode->i_gid = sbi->options.fs_gid;
    inode->i_version++;
    inode->i_generation = 0;
    inode->i_mode = exfat_make_mode(sbi, ATTR_SUBDIR, S_IRWXUGO);
    inode->i_op = &exfat_dir_inode_operations;
    inode->i_fop = &exfat_dir_operations;

    i_size_write(inode, info.Size);
    EXFAT_I(inode)->mmu_private = i_size_read(inode); 
    inode->i_blocks = ((i_size_read(inode)+(p_fs->cluster_size-1)) & ~(p_fs->cluster_size-1)) >> inode->i_blkbits;  

    exfat_save_attr(inode, ATTR_SUBDIR);
    inode->i_mtime = inode->i_atime = inode->i_ctime = CURRENT_TIME_SEC;
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
    inode->i_nlink = info.NumSubdirs + 2;
#else
    set_nlink(inode, info.NumSubdirs + 2);
#endif
    
    *i_pos = ((loff_t) p_fs->root_dir << 32) | 0xffffffff;
    
    return 0;
}

static int exfat_fill_super(struct super_block *sb, void *data, int silent)
{
    struct inode *buf_inode = NULL, *root_inode = NULL;
    struct exfat_sb_info *sbi;
    int debug, ret;
    loff_t i_pos;
    long err;
    char buf[50];
    
    sbi = kzalloc(sizeof(struct exfat_sb_info), GFP_KERNEL);
    if (!sbi)
        return -ENOMEM;
    sb->s_fs_info = sbi;

    sb->s_flags |= MS_NODIRATIME;
    sb->s_magic = EXFAT_SUPER_MAGIC;
    sb->s_op = &exfat_sops;

    err = parse_options(data, silent, &debug, &sbi->options);
    if (err)
        goto out_fail;

    err = -EIO;
    sb_min_blocksize(sb, 512);
    sb->s_maxbytes = 0x7fffffffffffffffLL;    // maximum file size
    
    ret = FsMountVol(sb);
    if (ret) {
        if (!silent)
            printk(KERN_ERR "EXFAT: FsMountVol failed\n");
            
        goto out_fail;
    }

    exfat_hash_init(sb);


    err = -EINVAL;
    sprintf(buf, "cp%d", sbi->options.codepage);
    sbi->nls_disk = load_nls(buf);
    if (!sbi->nls_disk) {
        printk(KERN_ERR "EXFAT: Codepage %s not found\n", buf);
        goto out_fail2;
    }

    sbi->nls_io = load_nls(sbi->options.iocharset);
    if (!sbi->nls_io) {
        printk(KERN_ERR "EXFAT: IO charset %s not found\n",
               sbi->options.iocharset);
        goto out_fail2;
    }

    err = -ENOMEM;
    buf_inode = new_inode(sb);
    if (!buf_inode)
    	goto out_fail2;
    EXFAT_I(buf_inode)->i_pos = 0;
    EXFAT_I(buf_inode)->target = NULL;
    sbi->buf_inode = buf_inode;
    root_inode = new_inode(sb);
    if (!root_inode)
        goto out_fail2;
    root_inode->i_ino = EXFAT_ROOT_INO;
    root_inode->i_version = 1;
    err = exfat_read_root(root_inode, &i_pos);
    if (err < 0)
        goto out_fail2;
    err = -ENOMEM;
    exfat_attach(root_inode, i_pos);
    insert_inode_hash(root_inode);
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2,6,39)
    sb->s_root = d_alloc_root(root_inode);
#else
    sb->s_root = d_make_root(root_inode);
#endif

    if (!sb->s_root) {
        printk(KERN_ERR "EXFAT: Getting the root inode failed\n");
        goto out_fail2;
    }

    return 0;

out_fail2:
    FsUmountVol(sb);
out_fail:
    if (buf_inode)
        iput(buf_inode);
    if (root_inode)
        iput(root_inode);
    if (sbi->nls_io)
        unload_nls(sbi->nls_io);
    if (sbi->nls_disk)
        unload_nls(sbi->nls_disk);
    if (sbi->options.iocharset != exfat_default_iocharset)
        kfree(sbi->options.iocharset);
    sb->s_fs_info = NULL;
    kfree(sbi);
    return err;
}
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,37)
static int exfat_get_sb(struct file_system_type *fs_type,
                        int flags, const char *dev_name,
                        void *data, struct vfsmount *mnt)
{
    return get_sb_bdev(fs_type, flags, dev_name, data, exfat_fill_super, mnt);
}
#else
static struct dentry *exfat_fs_mount(struct file_system_type *fs_type,
		                             int flags, const char *dev_name,
		                             void *data)
{
	return mount_bdev(fs_type, flags, dev_name, data, exfat_fill_super);
}
#endif

static void init_once(void *foo)
{
    struct exfat_inode_info *ei = (struct exfat_inode_info *)foo;

    INIT_HLIST_NODE(&ei->i_fat_hash);
    inode_init_once(&ei->vfs_inode);
}

static int __init exfat_init_inodecache(void)
{
    exfat_inode_cachep = kmem_cache_create("exfat_inode_cache",
                         sizeof(struct exfat_inode_info),
                         0, (SLAB_RECLAIM_ACCOUNT|
                         SLAB_MEM_SPREAD),
                         init_once);
    if (exfat_inode_cachep == NULL)
        return -ENOMEM;
    return 0;
}

static void __exit exfat_destroy_inodecache(void)
{
    kmem_cache_destroy(exfat_inode_cachep);
}

static struct file_system_type exfat_fs_type = {
    .owner       = THIS_MODULE,
    .name        = "exfat",
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,37)
    .get_sb      = exfat_get_sb,
#else
	.mount       = exfat_fs_mount,
#endif
    .kill_sb     = kill_block_super,
    .fs_flags    = FS_REQUIRES_DEV,
};

static int __init init_exfat_fs(void)
{
    int err;

    err = exfat_init_inodecache();
    if (err) return err;

    return register_filesystem(&exfat_fs_type);
}

static void __exit exit_exfat_fs(void)
{
    exfat_destroy_inodecache();
    unregister_filesystem(&exfat_fs_type);
}

module_init(init_exfat_fs);
module_exit(exit_exfat_fs);

MODULE_LICENSE("GPL");
