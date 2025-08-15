/************************************************************************/
/*                                                                      */
/*  PROJECT : exFAT & FAT12/16/32 File System                           */
/*  FILE    : exfat_ioctl.h                                             */
/*  PURPOSE : Header File for exFAT ioctl System Call                   */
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

#ifndef _EXFAT_IOCTL_H
#define _EXFAT_IOCTL_H

#include <sys/ioctl.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*======================================================================*/
/*                                                                      */
/*                         TYPE DEFINITIONS                             */
/*                  (CHANGE THIS PART IF REQUIRED)                      */
/*                                                                      */
/*======================================================================*/

/* type definitions for primitive types;
   these should be re-defined to meet its size for each OS platform;
   these should be used instead of primitive types for portability. */

typedef char                    INT8;   // 1 byte signed integer
typedef short                   INT16;  // 2 byte signed integer
typedef int                     INT32;  // 4 byte signed integer
typedef long long               INT64;  // 8 byte signed integer

typedef unsigned char           UINT8;  // 1 byte unsigned integer
typedef unsigned short          UINT16; // 2 byte unsigned integer
typedef unsigned int            UINT32; // 4 byte unsigned integer
typedef unsigned long long      UINT64; // 8 byte ussigned integer

typedef unsigned char           BOOL;

/*======================================================================*/
/*                                                                      */
/*                         IOCTL DEFINITIONS                            */
/*                                                                      */
/*======================================================================*/

/*----------------------------------------------------------------------*/
/*  Ioctl Parameters                                                    */
/*----------------------------------------------------------------------*/

#define MAX_CHARSET_SIZE        3       // max size of multi-byte character
#define MAX_PATH_LENGTH         260     // max len of path name including NULL

typedef struct {
    INT8       *PathAdd;
} EXFAT_MMOP_PARA_COMBINE_T;

typedef struct {
    INT8       *PathNew;
    UINT64      Offset;
} EXFAT_MMOP_PARA_DIVIDE_T;

typedef struct {
    UINT32      ClusterOffset;
    UINT32      ClusterCnt;
    void       *Data;
    UINT32      ClusterCntInserted;
} EXFAT_MMOP_PARA_INSCLU_T;

typedef struct {
    UINT32      ClusterOffset;
    UINT32      ClusterCnt;
    UINT32      ClusterCntDeleted;
} EXFAT_MMOP_PARA_DELCLU_T;

/*----------------------------------------------------------------------*/
/*  Ioctl Commands                                                    */
/*----------------------------------------------------------------------*/

#define EXFAT_CMD_GET_VOLUME_ID _IOR('r', 0x100, unsigned int)
#define EXFAT_CMD_GET_CLU_SIZE  _IOR('r', 0x101, unsigned int)
#define EXFAT_MMOP_CMD_COMBINE  _IOW('r', 0x102, EXFAT_MMOP_PARA_COMBINE_T)
#define EXFAT_MMOP_CMD_DIVIDE   _IOW('r', 0x103, EXFAT_MMOP_PARA_DIVIDE_T)
#define EXFAT_MMOP_CMD_INSCLU   _IOWR('r', 0x104, EXFAT_MMOP_PARA_INSCLU_T)
#define EXFAT_MMOP_CMD_DELCLU   _IOWR('r', 0x105, EXFAT_MMOP_PARA_DELCLU_T)

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _EXFAT_IOCTL_H */

/* end of exfat_ioctl.h */
