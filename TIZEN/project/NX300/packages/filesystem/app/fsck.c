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

enum opts_bits
{
    OPTS_BLK_DEV = 0
};

enum error_code
{
    FFS_NO_BLK_DEV = FFS_ERROR+1,
    FFS_UNKNOWN_OPTS,
    FFS_WRONG_USAGE
};

static const char *error_str[] =
{
    "No errors\n",
    "Device I/O error.\n",
    "Partition Boot Record currupted.\n",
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
    "File system corruption found.\n",
    "Device not specified.\n",
    "Unknown options.\n",
    ""
};

static const char *usage_str =
    " [-cfR] /dev/name\n"
    "  -c     file name is case sensitive\n"
    "  -f     file system check is forced\n"
    "  -R     file system is automatically recovered\n"
;

static void print_error(int err)
{
    printf("%s", error_str[err]);
}

static void print_usage(char *prog)
{
    printf("Usage: %s%s", prog, usage_str);
}

static int parse_options(int argc, char **argv, CHK_OPTS_T *opts)
{
    INT32 i;
    SINT8 **pp, *c;
    UINT8 bmap[1] = { 0 };

    if (argc < 2)
        return FFS_NO_BLK_DEV;
        
    for (i = 1, pp = argv+1; i < argc; i++, pp++) {

        if (**pp == '-') {
            for (c = ++(*pp); *c; c++) {
                if (*c == 'c') {
                    opts->NameCase = 1;
                }
            
                else if (*c == 'f') {
                    opts->FsckMode = 1;
                }
            
                else if (*c == 'R') {
                    opts->RcvrMode = 1;
                }
            
                else {
                    return FFS_UNKNOWN_OPTS;
                }
            }
        }
               
        else if (i == (argc-1)) {
                Bitmap_set(bmap, OPTS_BLK_DEV);
        }
        
        else {
            return FFS_WRONG_USAGE;
        }
    }

    if (Bitmap_test(bmap, OPTS_BLK_DEV) == 0)
        return FFS_NO_BLK_DEV;
           
    return 0;
}

int main(int argc, char **argv)
{
    INT32 err;
    CHK_OPTS_T options;

    options.FsckMode = 0;
    options.RcvrMode = 0;
    options.NameCase = 0;
    
    err = parse_options(argc, argv, &options);
    if (err) goto error;
    
    err = FsInit(NULL);
    if (err) goto error;
        
    err = bdev_open(0, *(argv+argc-1), NULL);
    if (err) goto error;
    
    err = FsMountVol(0, 0, &options);
    if (err) goto error;
        
    err = FsCheckVol(0, 0);
    if (err) {
        goto error;
    }
    
    err = FsUmountVol(0, 0);
    if (err) goto error;

    err = bdev_close(0);
    if (err) goto error;
    
    err = FsShutdown();
    if (err) goto error;
    
    return 0;
    
error:
    print_error(err);
    print_usage(argv[0]);
    return -1;
}