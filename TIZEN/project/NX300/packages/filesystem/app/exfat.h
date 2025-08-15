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

#ifndef _EXFAT_H
#define _EXFAT_H

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_data.h"
#include "exfat_oal.h"

#include "exfat_blkdev.h"
#include "exfat_api.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

#define MAX_VOLUME              4           // max num of volumes per device

#define DENTRY_SIZE             32          // dir entry size
#define DENTRY_SIZE_BITS        5

/* PBR entries */
#define PBR_SIGNATURE           0xAA55
#define EXT_SIGNATURE           0xAA550000
#define VOL_LABEL               "NO NAME    " // size should be 11
#define OEM_NAME                "MSWIN4.1"  // size should be 8
#define STR_FAT12               "FAT12   "  // size should be 8
#define STR_FAT16               "FAT16   "  // size should be 8
#define STR_FAT32               "FAT32   "  // size should be 8
#define STR_EXFAT               "EXFAT   "  // size should be 8
#define VOL_CLEAN               0x0000
#define VOL_DIRTY               0x0002

/* max number of clusters */
#define FAT12_THRESHOLD         4087        // 2^12 - 11 + 2 (clu 0 & 1)
#define FAT16_THRESHOLD         65527       // 2^16 - 11 + 2
#define FAT32_THRESHOLD         268435457   // 2^28 - 11 + 2
#define EXFAT_THRESHOLD         4294967287UL  // 2^32 - 11 + 2

/* file types */
#define TYPE_UNUSED             0x0000
#define TYPE_DELETED            0x0001
#define TYPE_INVALID            0x0002
#define TYPE_CRITICAL_PRI       0x0100
#define TYPE_BITMAP             0x0101
#define TYPE_UPCASE             0x0102
#define TYPE_VOLUME             0x0103
#define TYPE_DIR                0x0104
#define TYPE_FILE               0x011F
#define TYPE_SYMLINK            0x015F
#define TYPE_CRITICAL_SEC       0x0200
#define TYPE_STREAM             0x0201
#define TYPE_EXTEND             0x0202
#define TYPE_ACL                0x0203
#define TYPE_BENIGN_PRI         0x0400
#define TYPE_GUID               0x0401
#define TYPE_PADDING            0x0402
#define TYPE_ACLTAB             0x0403
#define TYPE_BENIGN_SEC         0x0800
#define TYPE_ALL                0x0FFF

/* time modes */
#define TM_CREATE               0
#define TM_MODIFY               1
#define TM_ACCESS               2

/* checksum types */
#define CS_DIR_ENTRY            0
#define CS_PBR_SECTOR           1
#define CS_DEFAULT              2

#define CLUSTER_16(x)           ((UINT16)(x))
#define CLUSTER_32(x)           ((UINT32)(x))

#define START_SECTOR(x) \
        ( (((x)-2) << p_fs->sectors_per_clu_bits) + p_fs->data_start_sector )

#define GET16(p_src) \
        ( ((UINT16)(p_src)[0]) | (((UINT16)(p_src)[1]) << 8) )
#define GET32(p_src) \
        ( ((UINT32)(p_src)[0]) | (((UINT32)(p_src)[1]) << 8) | \
         (((UINT32)(p_src)[2]) << 16) | (((UINT32)(p_src)[3]) << 24) )
#define GET64(p_src) \
        ( ((UINT64)(p_src)[0]) | (((UINT64)(p_src)[1]) << 8) | \
         (((UINT64)(p_src)[2]) << 16) | (((UINT64)(p_src)[3]) << 24) | \
         (((UINT64)(p_src)[4]) << 32) | (((UINT64)(p_src)[5]) << 40) | \
         (((UINT64)(p_src)[6]) << 48) | (((UINT64)(p_src)[7]) << 56) )
            

#define SET16(p_dst,src)                                  \
        do {                                              \
            (p_dst)[0]=(UINT8)(src);                      \
            (p_dst)[1]=(UINT8)(((UINT16)(src)) >> 8);     \
        } while (0)
#define SET32(p_dst,src)                                  \
        do {                                              \
            (p_dst)[0]=(UINT8)(src);                      \
            (p_dst)[1]=(UINT8)(((UINT32)(src)) >> 8);     \
            (p_dst)[2]=(UINT8)(((UINT32)(src)) >> 16);    \
            (p_dst)[3]=(UINT8)(((UINT32)(src)) >> 24);    \
        } while (0)
#define SET64(p_dst,src)                                  \
        do {                                              \
            (p_dst)[0]=(UINT8)(src);                      \
            (p_dst)[1]=(UINT8)(((UINT64)(src)) >> 8);     \
            (p_dst)[2]=(UINT8)(((UINT64)(src)) >> 16);    \
            (p_dst)[3]=(UINT8)(((UINT64)(src)) >> 24);    \
            (p_dst)[4]=(UINT8)(((UINT64)(src)) >> 32);    \
            (p_dst)[5]=(UINT8)(((UINT64)(src)) >> 40);    \
            (p_dst)[6]=(UINT8)(((UINT64)(src)) >> 48);    \
            (p_dst)[7]=(UINT8)(((UINT64)(src)) >> 56);    \
        } while (0)

#if (FFS_CONFIG_LITTLE_ENDIAN == 1)
#define GET16_A(p_src)          (*((UINT16 *)(p_src)))
#define GET32_A(p_src)          (*((UINT32 *)(p_src)))
#define GET64_A(p_src)          (*((UINT64 *)(p_src)))
#define SET16_A(p_dst,src)      *((UINT16 *)(p_dst)) = (UINT16)(src)
#define SET32_A(p_dst,src)      *((UINT32 *)(p_dst)) = (UINT32)(src)
#define SET64_A(p_dst,src)      *((UINT64 *)(p_dst)) = (UINT64)(src)
#else
#define GET16_A(p_src)          GET16(p_src)
#define GET32_A(p_src)          GET32(p_src)
#define GET64_A(p_src)          GET64(p_src)
#define SET16_A(p_dst,src)      SET16(p_dst, src)
#define SET32_A(p_dst,src)      SET32(p_dst, src)
#define SET64_A(p_dst,src)      SET64(p_dst, src)
#endif

/*----------------------------------------------------------------------*/
/*  Type Definitions                                                    */
/*----------------------------------------------------------------------*/

/* MS_DOS FAT partition boot record (512 bytes) */
typedef struct {
    UINT8       jmp_boot[3];
    UINT8       oem_name[8];
    UINT8       bpb[109];
    UINT8       boot_code[390];
    UINT8       signature[2];
} PBR_SECTOR_T;

/* MS-DOS FAT12/16 BIOS parameter block (51 bytes) */
typedef struct {
    UINT8       sector_size[2];
    UINT8       sectors_per_clu;
    UINT8       num_reserved[2];
    UINT8       num_fats;
    UINT8       num_root_entries[2];
    UINT8       num_sectors[2];
    UINT8       media_type;
    UINT8       num_fat_sectors[2];
    UINT8       sectors_in_track[2];
    UINT8       num_heads[2];
    UINT8       num_hid_sectors[4];
    UINT8       num_huge_sectors[4];

    UINT8       phy_drv_no;
    UINT8       reserved;
    UINT8       ext_signature;
    UINT8       vol_serial[4];
    UINT8       vol_label[11];
    UINT8       vol_type[8];
} BPB16_T;

/* MS-DOS FAT32 BIOS parameter block (79 bytes) */
typedef struct {
    UINT8       sector_size[2];
    UINT8       sectors_per_clu;
    UINT8       num_reserved[2];
    UINT8       num_fats;
    UINT8       num_root_entries[2];
    UINT8       num_sectors[2];
    UINT8       media_type;
    UINT8       num_fat_sectors[2];
    UINT8       sectors_in_track[2];
    UINT8       num_heads[2];
    UINT8       num_hid_sectors[4];
    UINT8       num_huge_sectors[4];
    UINT8       num_fat32_sectors[4];
    UINT8       ext_flags[2];
    UINT8       fs_version[2];
    UINT8       root_cluster[4];
    UINT8       fsinfo_sector[2];
    UINT8       backup_sector[2];
    UINT8       reserved[12];

    UINT8       phy_drv_no;
    UINT8       ext_reserved;
    UINT8       ext_signature;
    UINT8       vol_serial[4];
    UINT8       vol_label[11];
    UINT8       vol_type[8];
} BPB32_T;

/* MS-DOS EXFAT BIOS parameter block (109 bytes) */
typedef struct {
    UINT8       reserved1[53]; 
    UINT8       vol_offset[8];
    UINT8       vol_length[8];
    UINT8       fat_offset[4];
    UINT8       fat_length[4];
    UINT8       clu_offset[4];
    UINT8       clu_count[4];
    UINT8       root_cluster[4];
    UINT8       vol_serial[4];
    UINT8       fs_version[2];
    UINT8       vol_flags[2];
    UINT8       sector_size_bits;
    UINT8       sectors_per_clu_bits;
    UINT8       num_fats;
    UINT8       phy_drv_no;
    UINT8       perc_in_use;
    UINT8       reserved2[7];
} BPBEX_T;

/* MS-DOS FAT file system information sector (512 bytes) */
typedef struct {
    UINT8       signature1[4];              // aligned
    UINT8       reserved1[480];
    UINT8       signature2[4];              // aligned
    UINT8       free_cluster[4];            // aligned
    UINT8       next_cluster[4];            // aligned
    UINT8       reserved2[14];
    UINT8       signature3[2];
} FSI_SECTOR_T;

/* MS-DOS FAT directory entry (32 bytes) */
typedef struct {
    UINT8       dummy[32];
} DENTRY_T;

typedef struct {
    UINT8       name[DOS_NAME_LENGTH];
    UINT8       attr;
    UINT8       lcase;
    UINT8       create_time_ms;
    UINT8       create_time[2];             // aligned
    UINT8       create_date[2];             // aligned
    UINT8       access_date[2];             // aligned
    UINT8       start_clu_hi[2];            // aligned
    UINT8       modify_time[2];             // aligned
    UINT8       modify_date[2];             // aligned
    UINT8       start_clu_lo[2];            // aligned
    UINT8       size[4];                    // aligned
} DOS_DENTRY_T;

/* MS-DOS FAT extended directory entry (32 bytes) */
typedef struct {
    UINT8       order;
    UINT8       unicode_0_4[10];
    UINT8       attr;
    UINT8       sysid;
    UINT8       checksum;
    UINT8       unicode_5_10[12];           // aligned
    UINT8       start_clu[2];               // aligned
    UINT8       unicode_11_12[4];           // aligned
} EXT_DENTRY_T;

/* MS-DOS EXFAT file directory entry (32 bytes) */
typedef struct {
    UINT8       type;
    UINT8       num_ext;
    UINT8       checksum[2];                // aligned
    UINT8       attr[2];                    // aligned
    UINT8       reserved1[2];
    UINT8       create_time[2];             // aligned
    UINT8       create_date[2];             // aligned
    UINT8       modify_time[2];             // aligned
    UINT8       modify_date[2];             // aligned
    UINT8       access_time[2];             // aligned
    UINT8       access_date[2];             // aligned
    UINT8       create_time_ms;
    UINT8       modify_time_ms;
    UINT8       access_time_ms;
    UINT8       reserved2[9];
} FILE_DENTRY_T;

/* MS-DOS EXFAT stream extension directory entry (32 bytes) */
typedef struct {
    UINT8       type;
    UINT8       flags;
    UINT8       reserved1;
    UINT8       name_len;
    UINT8       name_hash[2];               // aligned
    UINT8       reserved2[2];
    UINT8       valid_size[8];              // aligned
    UINT8       reserved3[4];               // aligned
    UINT8       start_clu[4];               // aligned
    UINT8       size[8];                    // aligned
} STRM_DENTRY_T;

/* MS-DOS EXFAT file name directory entry (32 bytes) */
typedef struct {
    UINT8       type;
    UINT8       flags;
    UINT8       unicode_0_14[30];           // aligned 
} NAME_DENTRY_T;

/* MS-DOS EXFAT allocation bitmap directory entry (32 bytes) */
typedef struct {
    UINT8       type;
    UINT8       flags;
    UINT8       reserved[18];
    UINT8       start_clu[4];               // aligned
    UINT8       size[8];                    // aligned
} BMAP_DENTRY_T;

/* MS-DOS EXFAT up-case table directory entry (32 bytes) */
typedef struct {
    UINT8       type;
    UINT8       reserved1[3];
    UINT8       checksum[4];                // aligned
    UINT8       reserved2[12];
    UINT8       start_clu[4];               // aligned
    UINT8       size[8];                    // aligned
} CASE_DENTRY_T;

/* MS-DOS EXFAT volume label directory entry (32 bytes) */
typedef struct {
    UINT8       type;
    UINT8       label_len;
    UINT8       unicode_0_10[22];           // aligned
    UINT8       reserved[8];
} VOLM_DENTRY_T;

/* directory structure */
typedef struct {
    UINT32      dir;
    INT32       size;
    UINT8       flags;
} CHAIN_T;

/* file header structure */
typedef struct {
    UINT8       used;
    UINT8       flags;
    INT32       drv;
    CHAIN_T     dir;
    INT32       entry;
    UINT32      attr;
    UINT32      start_clu;
    UINT64      size;
    INT32       opencnt;
} FILE_HDR_T;

/* open file structure */
typedef struct {
    UINT8       used;
    UINT32      type;
    UINT32      mode;
    INT64       rwoffset;
    INT32       hint_last_off;
    UINT32      hint_last_clu;
    FILE_HDR_T  *fp;
} OFILE_T;

/* directory path structure */
typedef struct {
    CHAIN_T     dir;
    INT32       entry;
} DIR_PATH_T;

/* DOS name stucture */
typedef struct {
    UINT8       name[DOS_NAME_LENGTH];
    UINT8       name_case;
} DOS_NAME_T;

/* unicode name stucture */
typedef struct {
    UINT16      name[MAX_NAME_LENGTH];
    UINT16      name_hash;
    UINT8       name_len;
} UNI_NAME_T;

/* file system volume information structure */
typedef struct __FS_STRUCT_T {
	UINT8       mounted;                // fs volume mount flag
    UINT8       dev_ejected;            // block device operation error flag
	
    INT32       drv;                    // drive ID    
    INT32       dev;                    // block device ID
    INT32       vol;                    // volume ID    
    UINT32      vol_type;               // volume FAT type

    UINT32      sectors_per_clu_bits;   // cluster size in sectors
    UINT32      cluster_size_bits;      // cluster size in bytes
    UINT32      num_clusters;           // num of clusters in volume
    UINT32      num_sectors;            // num of sectors in volume

    UINT32      PBR_sector;             // PBR sector
    UINT32      FAT1_start_sector;      // FAT1 start sector
    UINT32      FAT2_start_sector;      // FAT2 start sector
    UINT32      root_start_sector;      // root dir start sector
    UINT32      data_start_sector;      // data area start sector
    UINT32      num_FAT_sectors;        // num of FAT sectors

    UINT32      root_dir;               // root dir cluster
    UINT32      dentries_in_root;       // num of dentries in root dir
    UINT32      dentries_per_clu;       // num of dentries per cluster

    BDEV_INFO_T *p_dev;                 // pointer to block device information

    UINT32      clu_srch_ptr;           // cluster search pointer
    UINT32      used_clusters;          // number of used clusters
    
    UINT32      vol_flag;               // fs volume dirty flag
    UINT8      *vol_cmap;               // fs volume check bitmap
    
    UINT32      map_clu;                // allocation bitmap start cluster
    UINT32      map_size;               // allocation bitmap size
    UINT8      *vol_amap;               // fs volume allocation bitmap
    UINT8      *map_flag;               // allocation bitmap dirty flag

    UINT32      tbl_clu;                // upcase table start cluster
    UINT32      tbl_size;               // upcase table size
    UINT8      *vol_utbl;               // fs volume upcase table

    DIR_PATH_T  dir_path[MAX_PATH_DEPTH];
    INT32       cur_path_depth;
    
    SINT8       mount_point[MAX_MNTPT_STRLEN];
    INT32       mount_point_strlen;
    
    INT32       forced_check;
    INT32       auto_recovery;
    INT32       case_sensitive;
    
    INT32       (*alloc_cluster)(struct __FS_STRUCT_T *p_fs, INT32 num_alloc, CHAIN_T *p_chain);
    void        (*free_cluster)(struct __FS_STRUCT_T *p_fs, CHAIN_T *p_chain);
    INT32       (*count_used_clusters)(struct __FS_STRUCT_T *p_fs);

    void        (*init_dir_entry)(struct __FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT32 type,
                                  UINT32 start_clu, UINT64 size);
    void        (*init_ext_entry)(struct __FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 num_entries,
                                  UNI_NAME_T *p_uniname, DOS_NAME_T *p_dosname);
    INT32       (*find_dir_entry)(struct __FS_STRUCT_T *p_fs, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT32 type);
    void        (*delete_dir_entry)(struct __FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 offset, INT32 num_entries);
    void        (*get_uni_name_from_ext_entry)(struct __FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT16 *uniname);
    INT32       (*count_ext_entries)(struct __FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, DENTRY_T *p_entry);
    INT32       (*calc_num_entries)(UNI_NAME_T *p_uniname);
        
    UINT32      (*get_entry_type)(DENTRY_T *p_entry);
    void        (*set_entry_type)(DENTRY_T *p_entry, UINT32 type);
    UINT32      (*get_entry_attr)(DENTRY_T *p_entry);
    void        (*set_entry_attr)(DENTRY_T *p_entry, UINT32 attr);
    UINT8       (*get_entry_flag)(DENTRY_T *p_entry);
    void        (*set_entry_flag)(DENTRY_T *p_entry, UINT8 flag);
    UINT32      (*get_entry_clu0)(DENTRY_T *p_entry);
    void        (*set_entry_clu0)(DENTRY_T *p_entry, UINT32 clu0);
    UINT64      (*get_entry_size)(DENTRY_T *p_entry);
    void        (*set_entry_size)(DENTRY_T *p_entry, UINT64 size);
    void        (*get_entry_time)(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode);
    void        (*set_entry_time)(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode);
   
} FS_STRUCT_T;

/*----------------------------------------------------------------------*/
/*  External Function Declarations                                      */
/*----------------------------------------------------------------------*/

/* file system initialization & shutdown functions */
INT32 ffsInit(VOL_OPTS_T *opts);
INT32 ffsShutdown(void);

/* volume management functions */
INT32 ffsFormatVol(INT32 dev, INT32 vol, INT32 fat_type, INT32 clu_size, INT32 num_fats, SINT8 *label);
INT32 ffsMountVol(INT32 dev, INT32 vol, INT32 fsck_mode, INT32 rcvr_mode, INT32 name_case);
INT32 ffsUmountVol(INT32 dev, INT32 vol);
INT32 ffsCheckVol(INT32 dev, INT32 vol);
INT32 ffsGetVolInfo(INT32 dev, INT32 vol, VOL_INFO_T *info);
INT32 ffsCloseAll(INT32 dev, INT32 vol);
INT32 ffsSyncVol(void);

/* file management functions */
INT32 ffsCreateFile(UINT32 *fid, SINT8 *path, UINT32 mode);
INT32 ffsOpenFile(UINT32 *fid, SINT8 *path, UINT32 mode);
INT32 ffsCloseFile(UINT32 fid);
INT32 ffsReadFile(UINT32 fid, void *buffer, UINT64 count, UINT64 *rcount);
INT32 ffsWriteFile(UINT32 fid, void *buffer, UINT64 count, UINT64 *wcount);
INT32 ffsSeekFile(UINT32 fid, UINT32 position, INT64 offset, UINT64 *new_pos);
INT32 ffsTruncateFile(UINT32 fid, UINT64 new_size);
INT32 ffsGetFileSize(UINT32 fid, UINT64 *size);
INT32 ffsMoveFile(SINT8 *old_path, SINT8 *new_path);
INT32 ffsRemoveFile(SINT8 *path);
INT32 ffsGetAttr(SINT8 *path, UINT32 *attr);
INT32 ffsSetAttr(SINT8 *path, UINT32 attr);
INT32 ffsGetStat(SINT8 *path, DIR_ENTRY_T *info);
INT32 ffsSetStat(SINT8 *path, DIR_ENTRY_T *info);

/* directory management functions */
INT32 ffsCreateDir(SINT8 *path, UINT32 mode);
INT32 ffsOpenDir(UINT32 *did, SINT8 *path);
INT32 ffsCloseDir(UINT32 did);
INT32 ffsReadDir(UINT32 did, DIR_ENTRY_T *dir_ent);
INT32 ffsRewindDir(UINT32 did);
INT32 ffsRemoveDir(SINT8 *path);

/*----------------------------------------------------------------------*/
/*  External Function Declarations (NOT TO UPPER LAYER)                 */
/*----------------------------------------------------------------------*/

/* fs management functions */
INT32  fs_init(VOL_OPTS_T *opts);
INT32  fs_shutdown(void);
void   fs_set_drv(INT32 drv);
INT32  fs_get_drv(SINT8 **path, INT32 *drv);
void   fs_set_vol_flags(FS_STRUCT_T *p_fs, UINT32 new_flag);
void   fs_sync(FS_STRUCT_T *p_fs);

/* fs checking functions */
INT32  fs_check(FS_STRUCT_T *p_fs);
INT32  fat_check_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entr);
INT32  exfat_check_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry);
INT32  fat_check_file(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry);
INT32  exfat_check_file(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry);
INT32  fat_check_FAT_chain(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, CHAIN_T *p_chain, UINT64 *new_size);
INT32  exfat_check_FAT_chain(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, CHAIN_T *p_chain, UINT64 *new_size);
INT32  fat_check_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_pardir, INT32 entry, CHAIN_T *p_dir);
INT32  exfat_check_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT8 name_len, UINT16 name_hash);
INT32  fat_check_dup_files(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 num_files);
INT32  exfat_check_dup_files(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 num_files);
INT32  count_dos_name_entries(FS_STRUCT_T *p_fs, CHAIN_T *p_dir);
DENTRY_T *get_dos_name_entry_in_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 count, INT32 *entry, UINT32 *sector);
BOOLEAN is_FAT_range_OK(FS_STRUCT_T *p_fs, UINT32 clu);

/* cluster management functions */
void   clear_cluster(FS_STRUCT_T *p_fs, UINT32 clu);
INT32  fat_alloc_cluster(FS_STRUCT_T *p_fs, INT32 num_alloc, CHAIN_T *p_chain);
INT32  exfat_alloc_cluster(FS_STRUCT_T *p_fs, INT32 num_alloc, CHAIN_T *p_chain);
void   fat_free_cluster(FS_STRUCT_T *p_fs, CHAIN_T *p_chain);
void   exfat_free_cluster(FS_STRUCT_T *p_fs, CHAIN_T *p_chain);
UINT32 find_last_cluster(FS_STRUCT_T *p_fs, CHAIN_T *p_chain);
INT32  count_num_clusters(FS_STRUCT_T *p_fs, CHAIN_T *p_chain);
INT32  fat_count_used_clusters(FS_STRUCT_T *p_fs);
INT32  exfat_count_used_clusters(FS_STRUCT_T *p_fs);
void   exfat_chain_cont_cluster(FS_STRUCT_T *p_fs, UINT32 chain, INT32 len);

/* allocation bitmap management functions */ 
INT32  make_alloc_bitmap(FS_STRUCT_T *p_fs);
INT32  load_alloc_bitmap(FS_STRUCT_T *p_fs);
void   free_alloc_bitmap(FS_STRUCT_T *p_fs);
void   sync_alloc_bitmap(FS_STRUCT_T *p_fs);
INT32  check_alloc_bitmap(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry);

/* upcase table management functions */
INT32  make_upcase_table(FS_STRUCT_T *p_fs);
INT32  load_upcase_table(FS_STRUCT_T *p_fs);
void   free_upcase_table(FS_STRUCT_T *p_fs);
INT32  check_upcase_table(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry);

/* dir entry management functions */
UINT32 fat_get_entry_type(DENTRY_T *p_entry);
UINT32 exfat_get_entry_type(DENTRY_T *p_entry);
void   fat_set_entry_type(DENTRY_T *p_entry, UINT32 type);
void   exfat_set_entry_type(DENTRY_T *p_entry, UINT32 type);
UINT32 fat_get_entry_attr(DENTRY_T *p_entry);
UINT32 exfat_get_entry_attr(DENTRY_T *p_entry);
void   fat_set_entry_attr(DENTRY_T *p_entry, UINT32 attr);
void   exfat_set_entry_attr(DENTRY_T *p_entry, UINT32 attr);
UINT8  fat_get_entry_flag(DENTRY_T *p_entry);
UINT8  exfat_get_entry_flag(DENTRY_T *p_entry);
void   fat_set_entry_flag(DENTRY_T *p_entry, UINT8 flag);
void   exfat_set_entry_flag(DENTRY_T *p_entry, UINT8 flag);
UINT32 fat_get_entry_clu0(DENTRY_T *p_entry);
UINT32 exfat_get_entry_clu0(DENTRY_T *p_entry);
void   fat_set_entry_clu0(DENTRY_T *p_entry, UINT32 start_clu);
void   exfat_set_entry_clu0(DENTRY_T *p_entry, UINT32 start_clu);
UINT64 fat_get_entry_size(DENTRY_T *p_entry);
UINT64 exfat_get_entry_size(DENTRY_T *p_entry);
void   fat_set_entry_size(DENTRY_T *p_entry, UINT64 size);
void   exfat_set_entry_size(DENTRY_T *p_entry, UINT64 size);
void   fat_get_entry_time(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode);
void   exfat_get_entry_time(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode);
void   fat_set_entry_time(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode);
void   exfat_set_entry_time(DENTRY_T *p_entry, TIMESTAMP_T *tp, UINT8 mode);
void   fat_init_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT32 type, UINT32 start_clu, UINT64 size);
void   exfat_init_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT32 type, UINT32 start_clu, UINT64 size);
void   fat_init_ext_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 num_entries, UNI_NAME_T *p_uniname, DOS_NAME_T *p_dosname);
void   exfat_init_ext_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 num_entries, UNI_NAME_T *p_uniname, DOS_NAME_T *p_dosname);
void   init_dos_entry(DOS_DENTRY_T *ep, UINT32 type, UINT32 start_clu);
void   init_ext_entry(EXT_DENTRY_T *ep, INT32 order, UINT8 chksum, UINT16 *uniname);
void   init_file_entry(FILE_DENTRY_T *ep, UINT32 type);
void   init_strm_entry(STRM_DENTRY_T *ep, UINT8 flags, UINT32 start_clu, UINT64 size);
void   init_name_entry(NAME_DENTRY_T *ep, UINT16 *uniname);
void   fat_delete_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 order, INT32 num_entries);
void   exfat_delete_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, INT32 order, INT32 num_entries);

void   find_location(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT32 *sector, INT32 *offset);
DENTRY_T *get_entry_with_sector(FS_STRUCT_T *p_fs, UINT32 sector, INT32 offset);
DENTRY_T *get_entry_in_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT32 *sector);
INT32  search_deleted_or_unused_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 num_entries);
INT32  find_empty_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 num_entries);
INT32  fat_find_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT32 type);
INT32  exfat_find_dir_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT32 type);
INT32  fat_count_ext_entries(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, DENTRY_T *p_entry);
INT32  exfat_count_ext_entries(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, DENTRY_T *p_entry);
void   update_dir_checksum(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry);
BOOLEAN   is_dir_empty(FS_STRUCT_T *p_fs, CHAIN_T *p_dir);

/* name conversion functions */
INT32  get_num_entries_and_dos_name(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, INT32 *entries, DOS_NAME_T *p_dosname);
void   get_uni_name_from_dos_entry(FS_STRUCT_T *p_fs, DOS_DENTRY_T *ep, UNI_NAME_T *p_uniname, UINT8 mode);
void   fat_get_uni_name_from_ext_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT16 *uniname);
void   exfat_get_uni_name_from_ext_entry(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, UINT16 *uniname);
void   extract_uni_name_from_ext_entry(EXT_DENTRY_T *ep, UINT16 *uniname, INT32 order);
void   extract_uni_name_from_name_entry(NAME_DENTRY_T *ep, UINT16 *uniname, INT32 order);
INT32  fat_generate_dos_name(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, DOS_NAME_T *p_dosname);
void   fat_attach_count_to_dos_name(UINT8 *dosname, INT32 count);
INT32  fat_calc_num_entries(UNI_NAME_T *p_uniname);
INT32  exfat_calc_num_entries(UNI_NAME_T *p_uniname);
UINT8  calc_checksum_1byte(void *data, INT32 len, UINT8 chksum);
UINT16 calc_checksum_2byte(void *data, INT32 len, UINT16 chksum, INT32 type);
UINT32 calc_checksum_4byte(void *data, INT32 len, UINT32 chksum, INT32 type);

/* name resolution functions */
INT32  resolve_path(FS_STRUCT_T *p_fs, SINT8 *path, CHAIN_T *p_dir, UNI_NAME_T *p_uniname);
INT32  resolve_name(SINT8 *name, SINT8 **arg);

/* ofile manipulating functions */
void   init_ofile(void);
UINT32 alloc_ofile(FS_STRUCT_T *p_fs, UINT32 dir, INT32 entry);
void   free_ofile(INT32 i);
void   free_all_ofile(INT32 drv);

/* file_hdr manipulating functions */
FILE_HDR_T *alloc_hdr(void);
FILE_HDR_T *find_hdr(FS_STRUCT_T *p_fs, UINT32 dir, INT32 entry);
void   free_hdr(FILE_HDR_T *p_fh);

/* file operation functions */
INT32  fat16_format(FS_STRUCT_T *p_fs, SINT8 *label);
INT32  fat32_format(FS_STRUCT_T *p_fs, SINT8 *label);
INT32  exfat_format(FS_STRUCT_T *p_fs, SINT8 *label);
INT32  fat16_mount(FS_STRUCT_T *p_fs, PBR_SECTOR_T *p_pbr);
INT32  fat32_mount(FS_STRUCT_T *p_fs, PBR_SECTOR_T *p_pbr);
INT32  exfat_mount(FS_STRUCT_T *p_fs, PBR_SECTOR_T *p_pbr);
INT32  make_root_dir(FS_STRUCT_T *p_fs, SINT8 *label);
void   make_vol_label(FS_STRUCT_T *p_fs, SINT8 *str_label, UINT8 *vol_label);
INT32  create_dir(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT32 mode);
INT32  create_file(FS_STRUCT_T *p_fs, UINT32 *fid, CHAIN_T *p_dir, UNI_NAME_T *p_uniname, UINT32 mode);
INT32  open_file(FS_STRUCT_T *p_fs, UINT32 *fid, CHAIN_T *p_dir, INT32 entry, UINT32 mode);
void   remove_file(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 entry, CHAIN_T *p_clu_to_free);
INT32  rename_file(FS_STRUCT_T *p_fs, CHAIN_T *p_dir, INT32 old_entry, UNI_NAME_T *p_uniname);
INT32  move_file(FS_STRUCT_T *p_fs, CHAIN_T *p_olddir, INT32 oldentry, CHAIN_T *p_newdir, UNI_NAME_T *p_uniname);

/* sector read/write functions */
void   sector_read(FS_STRUCT_T *p_fs, UINT32 sector, UINT8 *buf);
void   sector_write(FS_STRUCT_T *p_fs, UINT32 sector, UINT8 *buf);
void   multi_sector_read(FS_STRUCT_T *p_fs, UINT32 sector, UINT8 *buf, INT32 num_sectors);
void   multi_sector_write(FS_STRUCT_T *p_fs, UINT32 sector, UINT8 *buf, INT32 num_sectors);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _EXFAT_H */

/* end of exfat.h */
