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
    OPTS_BLK_DEV = 0,
    OPTS_FAT_TYPE,
    OPTS_SEC_SIZE,
    OPTS_CLU_SIZE,
    OPTS_BLK_SIZE,
    OPTS_NUM_FATS,
    OPTS_VOL_LABEL,
    OPTS_IMG_FNAME,
    OPTS_NUM_SECS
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
    FFS_INVALID_VOL_LABEL,
    FFS_INVALID_IMG_FNAME,
    FFS_INVALID_NUM_SECS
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
    "File not found.\n",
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
    "Root directory image creation failed.\n",
    "Root directory not specified.\n",
    "",
    "Unknown options.\n",
    "Invalid FAT type.\n",
    "Invalid byte-per-sector-shift.\n",
    "Invalid sectors-per-cluster-shift.\n",
    "Invalid sectors-per-boundary-block-shift.\n",
    "Invalid number of FATs.\n",
    "Invalid volume label.\n",
    "Invalid image file name.\n",
    "Invalid number of sectors.\n"
};

static const char *usage_str =
    "       [ -o image-file-name]\n"
    "       [ -t FAT-type (exfat/fat32/fat16/fat12)]\n"
    "       [ -s byte-per-sector-shift (9-12)]\n"
    "       [ -c sectors-per-cluster-shift (exfat: 0-25, others: 0-7)]\n"
    "       [ -b sectors-per-boundary-block-shift]\n"
    "       [ -f number-of-FATs (exfat: 1, others: 1-2)]\n"
    "       [ -n number-of-sectors]\n"
    "       [ -l volume-label (11 characters)]\n"
    "       root-dir-path\n"
;

#define DEFAULT_IMG_NAME "EXFAT_ROOT.IMG"
char *img_file_name = DEFAULT_IMG_NAME;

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
    UINT8 bmap[2] = { 0 };
    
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
            
            else if (!strcmp(*pp, "-n")) {
                if (Bitmap_test(bmap, OPTS_NUM_SECS) == 0)
                    Bitmap_set(bmap, OPTS_NUM_SECS);
                else
                    return FFS_INVALID_NUM_SECS;
                
                i++; pp++; 
                if (*pp == NULL)
                   return FFS_INVALID_NUM_SECS;
                else {
                    opts->NumSecs = atoi(*pp);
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
            
            else if (!strcmp(*pp, "-o")) {
                if (Bitmap_test(bmap, OPTS_IMG_FNAME) == 0)
                    Bitmap_set(bmap, OPTS_IMG_FNAME);
                else
                    return FFS_INVALID_IMG_FNAME;
                
                i++; pp++; 
                if (*pp == NULL)
                    return FFS_INVALID_IMG_FNAME;
                else {
                    img_file_name = *pp;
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

#define BUF_SIZE 1048576 // 1M
char buf[BUF_SIZE];

int make_file(char *src_path, char *dst_path, unsigned char type)
{
    INT32 err, fid1;
    UINT32 mode, fid2;
    UINT64 cnt;

    fid1 = open(src_path, O_RDONLY, 0);
    if (fid1 < 0) return(FFS_NOTFOUND);

    mode = FM_WRITE;
    if (type == DT_LNK) mode |= FM_SYMLINK;

    err = FsCreateFile(&fid2, dst_path, mode);
    if (err) goto error2;

    while ((cnt = read(fid1, buf, BUF_SIZE)) > 0) {
        err = FsWriteFile(fid2, buf, cnt, NULL);
        if (err) goto error;
    }

    FsCloseFile(fid2);
    close(fid1);
    return 0;
    
error:
    FsCloseFile(fid2);
error2:
    close(fid1);
    return(FFS_ERROR);    
}

int make_dir(char *src_path, char *dst_path, char *ptr)
{
    INT32 err, len;
    DIR *did;
    struct dirent *d_ent;

    did = opendir(src_path);
    if (did == NULL) return(FFS_NOTFOUND);

    if (*dst_path) {
        err = FsCreateDir(dst_path, 0);
        if (err) goto error;
    }

    strcpy(ptr, "/"); 
    ptr++;

    while ((d_ent = readdir(did)) != NULL) {
        if (!strcmp(d_ent->d_name, ".") || !strcmp(d_ent->d_name, "..")) continue;

        len = strlen(d_ent->d_name);
        if ((INT32)(ptr+len) > (MAX_PATH_LENGTH*MAX_CHARSET_SIZE)) goto error;

        strcpy(ptr, d_ent->d_name);
        
        if (d_ent->d_type == DT_DIR) {
            err = make_dir(src_path, dst_path, ptr+len);
            if (err) goto error;
        }
        else {
            err = make_file(src_path, dst_path, d_ent->d_type);
            if (err) goto error;
        }
    };
    
    closedir(did);
    return 0;
    
error:
    closedir(did);
    return(FFS_ERROR);
}

int make_img(char *arg_path)
{
    char path[MAX_PATH_LENGTH*MAX_CHARSET_SIZE];
    char *p;

    strcpy(path, arg_path);
    
    /* strip all trailing slashes */
    p = path + strlen(path);
    while (*(--p) == '/') {
        if (p < path) break;
    }
    *(++p) = '\0';
    
    return make_dir(path, p, p);
}

int main(int argc, char **argv)
{
    INT32 err;
    VOL_OPTS_T options;
    CHK_OPTS_T options2;
    
    options.FatType = EXFAT;
    options.SecSize = 512;
    options.CluSize = 64;
    options.BlkSize = 8;
    options.NumFats = 1;
    options.NumSecs = 16777216;   // 8G
    options.VolLabel = NULL;
    
    options2.FsckMode = 0;
    options2.RcvrMode = 0;
    options2.NameCase = 1;

    err = parse_options(argc, argv, &options);
    if (err) goto error;

    err = FsInit(&options);
    if (err) goto error;

    err = bdev_open(0, img_file_name, &options);
    if (err) goto error;
    
    err = FsFormatVol(0, 0, &options);
    if (err) goto error;

    err = FsMountVol(0, 0, &options2);
    if (err) goto error;
    
    err = make_img(*(argv+argc-1));
    if (err) goto error;

    err = FsUmountVol(0,0);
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