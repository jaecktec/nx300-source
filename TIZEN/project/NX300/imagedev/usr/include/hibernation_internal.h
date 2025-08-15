/**
 * Copyright 2012 by DSC S/W Platform lab, Samsung Electronics, Co., LTD.
 *
 * @file	hibernation_internal.h
 * @brief	DRIMe4 slp hibernation
 * @author	sk99.sohn@samsung.com
 * @date	2012.04.12
 *
 */

#ifndef __hibernation_internal_h__
#define __hibernation_internal_h__

#ifdef __cplusplus
extern "C" {
#endif

#define PAGE_SIZE       4096
#define EXDATA_DEV      "/dev/mtd5"
#define EXDATA_BDEV     "/dev/mtdblock5"
#define MAGIC_EXDATA    "PAGECACHELIST"
#define LEN_MAGIC   16

struct hib_extra_header
{
    char magic[LEN_MAGIC];
    unsigned long file_count;
    unsigned long block_count;   /* total data block count
                                  * block size == PAGE_SIZE
                                  */
    unsigned long long next_sector;
    unsigned long long tail_sector;
};

#define SNAPSHOT_DEV    "/dev/mtdblock9"
#define HIBERNATE_SIG   "S1SUSPEND"

struct hib_swsusp_header 
{
    char pad[PAGE_SIZE - 72];

    unsigned long snapshot_pages;     /* 4 */
    unsigned long cmp_snapshot_pages; /* 4 */

    unsigned long ep0_trb_dma;        /* 4 */
    unsigned long ctrl_buff_dma;      /* 4 */
    unsigned long event_buff_dma;     /* 4 */
    unsigned long sdio_dma;           /* 4 */
    unsigned long sdmmc_dma;          /* 4 */

    long image_tail;                  /* 4  */
    long resume;                      /* 4  */
    long crc32;                       /* 4  */
    unsigned long long image;         /* 8  */
    unsigned int flags;               /* 4  */
    char orig_sig[10];                /* 10 */
    char sig[10];                     /* 10 */
};

#ifdef __cplusplus
}
#endif

#endif //__hibernation_internal_h__