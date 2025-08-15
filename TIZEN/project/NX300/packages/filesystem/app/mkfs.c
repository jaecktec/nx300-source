/************************************************************************/
/*                                                                      */
/*  PROJECT : exFAT & FAT12/16/32 File System                           */
/*  FILE    : main.c                                                    */
/*  PURPOSE : mkfs utility tool                                         */
/*                                                                      */
/*----------------------------------------------------------------------*/
/*  NOTES                                                               */
/*                                                                      */
/*----------------------------------------------------------------------*/
/*  REVISION HISTORY (Ver 0.9)                                          */
/*                                                                      */
/*  - 2010.11.15 [Joosun Hahn] : first writing                          */
/*                                                                      */
/************************************************************************/

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_blkdev.h"
#include "exfat_api.h"

#define  VERSION    "mkfs.exfat 1.0.2 (5 Sept 2011)\n"

enum opts_bits
{
    OPTS_BLK_DEV = 0,
    OPTS_FAT_TYPE,
    OPTS_SEC_SIZE,
    OPTS_CLU_SIZE,
    OPTS_BLK_SIZE,
    OPTS_NUM_FATS,
    OPTS_VOL_LABEL
};

enum error_code
{
    FFS_NO_BLK_DEV = FFS_ERROR+1,
    FFS_WRONG_USAGE,
    FFS_UNKNOWN_OPTS,
    FFS_INVALID_FAT_TYPE,
    FFS_INVALID_SEC_SIZE,
    FFS_INVALID_CLU_SIZE,
    FFS_INVALID_BLK_SIZE,
    FFS_INVALID_NUM_FATS,
    FFS_INVALID_VOL_LABEL
};

static const char *error_str[] =
{
    "No errors\n",
    "Device I/O error.\n",
    "Invalid Master Boot Record.\n",
    "Device mounted.\n",
    "Device not mounted.\n",
    "Invalid data structure.\n",
    "Semaphore error.\n",
    "Invalid file name.\n",
    "Invalid file ID.\n",
    "Device not found.\n",
    "File exists.\n",
    "Permission error.\n",
    "File not opened.\n",
    "Too many files opened.\n",
    "File system full.\n",
    "End of file.\n",
    "Directory busy.\n",
    "Memory allocation failed.\n",
    "File system size zero.\n",
    "Too few clusters.\n",
    "Too many clusters.\n",
    "Format failed.\n",
    "Device not specified.\n",
    "",
    "Unknown options.\n",
    "Invalid FAT type.\n",
    "Invalid byte-per-sector-shift.\n",
    "Invalid sectors-per-cluster-shift.\n",
    "Invalid sectors-per-boundary-block-shift.\n",
    "Invalid number of FATs.\n",
    "Invalid volume label.\n"
};

static const char *usage_str =
    "       [ -t FAT-type (exfat/fat32/fat16/fat12)]\n"
    "       [ -s byte-per-sector-shift (9-12)]\n"
    "       [ -c sectors-per-cluster-shift (exfat: 0-25, others: 0-7)]\n"
    "       [ -b sectors-per-boundary-block-shift]\n"
    "       [ -f number-of-FATs (exfat: 1, others: 1-2)]\n"
    "       [ -l volume-label (11 characters)]\n"
    "       /dev/name\n"
;

static void print_version()
{
    printf(VERSION);
}

static void print_error(int err)
{
    printf("%s", error_str[err]);
}

static void print_usage(char *prog)
{
    printf("Usage: %s\n%s", prog, usage_str);
}

static int parse_options(int argc, char **argv, VOL_OPTS_T *opts)
{
    INT32 i;
    SINT8 **pp;
    UINT8 bmap[1] = { 0 };
    
    if (argc < 2)
        return FFS_NO_BLK_DEV;
    
    for (i = 1, pp = argv+1; i < argc; i++, pp++) {
        
        if (**pp == '-') {      
            if (!strcmp(*pp, "-t")) {
                if (Bitmap_test(bmap, OPTS_FAT_TYPE) == 0)
                    Bitmap_set(bmap, OPTS_FAT_TYPE);
                else
                    return FFS_INVALID_FAT_TYPE;
    
                i++; pp++; 
                if (*pp == NULL) {
                    return FFS_INVALID_FAT_TYPE;
                }
                else if (!strcmp(*pp, "exfat")) {
                    opts->FatType = EXFAT;
                }
                else if (!strcmp(*pp, "fat32")) {
                    opts->FatType = FAT32;
                    if (Bitmap_test(bmap, OPTS_CLU_SIZE) == 0)
                        opts->CluSize = 32;
                    if (Bitmap_test(bmap, OPTS_NUM_FATS) == 0)
                        opts->NumFats = 2;
                }
                else if (!strcmp(*pp, "fat16")) {
                    opts->FatType = FAT16;
                    if (Bitmap_test(bmap, OPTS_CLU_SIZE) == 0)
                        opts->CluSize = 16;
                    if (Bitmap_test(bmap, OPTS_NUM_FATS) == 0)
                        opts->NumFats = 2;
                }
                else if (!strcmp(*pp, "fat12")) {
                    opts->FatType = FAT12;
                    if (Bitmap_test(bmap, OPTS_CLU_SIZE) == 0)
                        opts->CluSize = 8;
                    if (Bitmap_test(bmap, OPTS_NUM_FATS) == 0)
                        opts->NumFats = 2;
                }
                else { 
                    return FFS_INVALID_FAT_TYPE;
                }
            }
            
            else if (!strcmp(*pp, "-s")) {
                if (Bitmap_test(bmap, OPTS_SEC_SIZE) == 0)
                    Bitmap_set(bmap, OPTS_SEC_SIZE);
                else
                    return FFS_INVALID_SEC_SIZE;
                
                i++; pp++; 
                if (*pp == NULL)
                    return FFS_INVALID_SEC_SIZE;
                else {
                    opts->SecSize = 1 << atoi(*pp);
                }
            }
            
            else if (!strcmp(*pp, "-c")) {
                if (Bitmap_test(bmap, OPTS_CLU_SIZE) == 0)
                    Bitmap_set(bmap, OPTS_CLU_SIZE);
                else
                    return FFS_INVALID_CLU_SIZE;
                
                i++; pp++; 
                if (*pp == NULL)
                    return FFS_INVALID_CLU_SIZE;
                else {
                    opts->CluSize = 1 << atoi(*pp);
                }
            }
            
            else if (!strcmp(*pp, "-b")) {
                if (Bitmap_test(bmap, OPTS_BLK_SIZE) == 0)
                    Bitmap_set(bmap, OPTS_BLK_SIZE);
                else
                    return FFS_INVALID_BLK_SIZE;
                
                i++; pp++; 
                if (*pp == NULL)
                    return FFS_INVALID_BLK_SIZE;
                else {
                    opts->BlkSize = 1 << atoi(*pp);
                }
            }
            
            else if (!strcmp(*pp, "-f")) {
                if (Bitmap_test(bmap, OPTS_NUM_FATS) == 0)
                    Bitmap_set(bmap, OPTS_NUM_FATS);
                else
                    return FFS_INVALID_NUM_FATS;
                
                i++; pp++; 
                if (*pp == NULL)
                    return FFS_INVALID_NUM_FATS;
                else {
                    opts->NumFats = atoi(*pp);
                }
            }
            
            else if (!strcmp(*pp, "-l")) {
                if (Bitmap_test(bmap, OPTS_VOL_LABEL) == 0)
                    Bitmap_set(bmap, OPTS_VOL_LABEL);
                else
                    return FFS_INVALID_VOL_LABEL;
                
                i++; pp++; 
                if (*pp == NULL)
                    return FFS_INVALID_VOL_LABEL;
                else {
                    opts->VolLabel = *pp;
                }
            }
            
            else {
                return FFS_UNKNOWN_OPTS;
            }
        }
        
        else if (i == (argc-1)) {
            Bitmap_set(bmap, OPTS_BLK_DEV);
        }
        
        else {
            return FFS_WRONG_USAGE;
        }
    }

    if ((opts->SecSize < (1 << 9)) || (opts->SecSize > (1 << 12)))
        return FFS_INVALID_SEC_SIZE;

    if (opts->FatType == EXFAT) {
        if ((opts->CluSize < 1) || (opts->CluSize > (1 << 25)))
            return FFS_INVALID_CLU_SIZE;
        if (opts->NumFats != 1)
            return FFS_INVALID_NUM_FATS;
    }
    else {
        if ((opts->CluSize < 1) || (opts->CluSize > (1 << 7)))
            return FFS_INVALID_CLU_SIZE;
        if ((opts->NumFats != 1) && (opts->NumFats != 2))
            return FFS_INVALID_NUM_FATS;
    }
    
    if (Bitmap_test(bmap, OPTS_BLK_DEV) == 0)
        return FFS_NO_BLK_DEV;
   
    return 0;
}

int main(int argc, char **argv)
{
    INT32 err;
    VOL_OPTS_T options;
    
    options.FatType = EXFAT;
    options.SecSize = 512;
    options.CluSize = 64;
    options.BlkSize = 8;
    options.NumFats = 1;
    options.NumSecs = 0;
    options.VolLabel = NULL;

    err = parse_options(argc, argv, &options);
    if (err) goto error;

    err = FsInit(&options);
    if (err) goto error;

    err = bdev_open(0, *(argv+argc-1), &options);
    if (err) goto error;
    
    err = FsFormatVol(0, 0, &options);
    if (err) goto error;
    
    err = bdev_close(0);
    if (err) goto error;
    
    err = FsShutdown();
    if (err) goto error;
    
    return 0;
    
error:
    print_version();
    print_error(err);
    print_usage(argv[0]);
    return -1;
}