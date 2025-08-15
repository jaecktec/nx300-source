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

#ifndef _EXFAT_NLS_H
#define _EXFAT_NLS_H

#include "exfat_config.h"
#include "exfat_global.h"
#include "exfat_api.h"
#include "exfat.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------------------------*/
/*  Constant & Macro Definitions                                        */
/*----------------------------------------------------------------------*/

#define NLS_CP1250              1250
#define NLS_CP1251              1251
#define NLS_CP1252              1252
#define NLS_CP1253              1253
#define NLS_CP1254              1254
#define NLS_CP1255              1255
#define NLS_CP1256              1256
#define NLS_CP1257              1257
#define NLS_CP1258              1258
#define NLS_CP874               874
#define NLS_CP932               932
#define NLS_CP936               936
#define NLS_CP949               949
#define NLS_CP950               950
#define NLS_UTF8                8

#define NLS_CP1250_TBL          "SD:0:/NLS/CP1250.TBL"
#define NLS_CP1251_TBL          "SD:0:/NLS/CP1251.TBL"
#define NLS_CP1252_TBL          "SD:0:/NLS/CP1252.TBL"
#define NLS_CP1253_TBL          "SD:0:/NLS/CP1253.TBL"
#define NLS_CP1254_TBL          "SD:0:/NLS/CP1254.TBL"
#define NLS_CP1255_TBL          "SD:0:/NLS/CP1255.TBL"
#define NLS_CP1256_TBL          "SD:0:/NLS/CP1256.TBL"
#define NLS_CP1257_TBL          "SD:0:/NLS/CP1257.TBL"
#define NLS_CP1258_TBL          "SD:0:/NLS/CP1258.TBL"
#define NLS_CP874_TBL           "SD:0:/NLS/CP874.TBL"
#define NLS_CP932_TBL           "SD:0:/NLS/CP932.TBL"
#define NLS_CP936_TBL           "SD:0:/NLS/CP936.TBL"
#define NLS_CP949_TBL           "SD:0:/NLS/CP949.TBL"
#define NLS_CP950_TBL           "SD:0:/NLS/CP950.TBL"

#if (FFS_CONFIG_SUPPORT_CP1250 == 1)
#define	NUM_CP1250	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP1251 == 1)
#define NUM_CP1251	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP1252 == 1)
#define	NUM_CP1252	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP1253 == 1)
#define	NUM_CP1253	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP1254 == 1)
#define	NUM_CP1254	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP1255 == 1)
#define	NUM_CP1255	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP1256 == 1)
#define	NUM_CP1256	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP1257 == 1)
#define	NUM_CP1257	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP1258 == 1)
#define	NUM_CP1258	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP874 == 1)
#define NUM_CP874	            128
#endif

#if (FFS_CONFIG_SUPPORT_CP932 == 1)
#define	NUM_CP932_1             756     /* ch[0] = 81~84, ch[1] = 40~FC */
#define	NUM_CP932_2             4725    /* ch[0] = 87~9F, ch[1] = 40~FC */
#define	NUM_CP932_3             2079    /* ch[0] = E0~EA, ch[1] = 40~FC */
#define	NUM_CP932_4             378     /* ch[0] = ED~EE, ch[1] = 40~FC */
#define	NUM_CP932_5             567     /* ch[0] = FA~FC, ch[1] = 40~FC */

#define NUM_CP932_c             6716    /* CJK's : 4E00~9FFF, F900~FAFF */
#define NUM_CP932_s             610     /* symbols */
#endif

#if (FFS_CONFIG_SUPPORT_CP936 == 1)
#define	NUM_CP936_1             6112    /* ch[0] = 81~A0, ch[1] = 40~FE */
#define NUM_CP936_2             846     /* ch[0] = A1~A9, ch[1] = A1~FE */
#define	NUM_CP936_3             194     /* ch[0] = A8~A9, ch[1] = 40~A0 */
#define	NUM_CP936_4             8245    /* ch[0] = AA~FE, ch[1] = 40~A0 */
#define	NUM_CP936_5             6768    /* ch[0] = B0~F7, ch[1] = A1~FE */

#define NUM_CP936_c             6763    /* CJK's : 4E00~9FFF, F900~FAFF */
#define	NUM_CP936_s             868     /* symbols */
#endif

#if (FFS_CONFIG_SUPPORT_CP949 == 1)
#define NUM_CP949_1 	        6720    /* ch[0] = 81~C6, ch[1] = 41~A0 */
#define NUM_CP949_2 	        3008    /* ch[0] = 81~A0, ch[1] = A1~FE */
#define NUM_CP949_3             1128    /* ch[0] = A1~AC, ch[1] = A1~FE */
#define NUM_CP949_4             2350    /* ch[0] = B0~C8, ch[1] = A1~FE */
#define NUM_CP949_5             4888    /* ch[0] = CA~FD, ch[1] = A1~FE */

#define NUM_CP949_c             4888    /* CJK's : 4E00~9FFF, F900~FAFF */
#define NUM_CP949_s             988     /* symbols */
#endif

#if (FFS_CONFIG_SUPPORT_CP950 == 1)
#define NUM_CP950_1             2394    /* ch[0] = A1~C6, ch[1] = 40~7E */
#define	NUM_CP950_2             3478    /* ch[0] = A1~C5, ch[1] = A1~FE */
#define NUM_CP950_3             3087    /* ch[0] = C9~F9, ch[1] = 40~7E */
#define NUM_CP950_4             4606    /* ch[0] = C9~F9, ch[1] = A1~FE */

#define NUM_CP950_c             13070   /* CJK's : 4E00~9FFF, F900~FAFF */
#define NUM_CP950_s             423     /* symbols */
#endif

#define NUM_UPCASE              2918

#define DOS_CUR_DIR_NAME        ".          "
#define DOS_PAR_DIR_NAME        "..         "

#if (FFS_CONFIG_LITTLE_ENDIAN == 1)
#define UNI_CUR_DIR_NAME        ".\0"
#define UNI_PAR_DIR_NAME        ".\0.\0"
#else
#define UNI_CUR_DIR_NAME        "\0."
#define UNI_PAR_DIR_NAME        "\0.\0."
#endif


/*----------------------------------------------------------------------*/
/*  Type Definitions                                                    */
/*----------------------------------------------------------------------*/

struct map_1 {
    UINT16 uni;
    UINT8  ch;
};

struct map_2 {
    UINT16 uni;
    UINT16 ch;
};

typedef struct {
    union {
#if (FFS_CONFIG_SUPPORT_CP1250 == 1)
        struct {
            UINT16 uni[NUM_CP1250];
            struct map_1 map[NUM_CP1250-5];
        } cp1250;
#endif
#if (FFS_CONFIG_SUPPORT_CP1251 == 1)
        struct {
            UINT16 uni[NUM_CP1251];
            struct map_1 map[NUM_CP1251-1];
        } cp1251;
#endif
#if (FFS_CONFIG_SUPPORT_CP1252 == 1)
        struct {
            UINT16 uni[NUM_CP1252];
            struct map_1 map[NUM_CP1252-5];
        } cp1252;
#endif
#if (FFS_CONFIG_SUPPORT_CP1253 == 1)
        struct {
            UINT16 uni[NUM_CP1253];
            struct map_1 map[NUM_CP1253-17];
        } cp1253;
#endif
#if (FFS_CONFIG_SUPPORT_CP1254 == 1)
        struct {
            UINT16 uni[NUM_CP1254];
            struct map_1 map[NUM_CP1254-7];
        } cp1254;
#endif
#if (FFS_CONFIG_SUPPORT_CP1255 == 1)
        struct {
            UINT16 uni[NUM_CP1255];
            struct map_1 map[NUM_CP1255-23];
        } cp1255;
#endif
#if (FFS_CONFIG_SUPPORT_CP1256 == 1)
        struct {
            UINT16 uni[NUM_CP1256];
            struct map_1 map[NUM_CP1256];
        } cp1256;
#endif
#if (FFS_CONFIG_SUPPORT_CP1257 == 1)
        struct {
            UINT16 uni[NUM_CP1257];
            struct map_1 map[NUM_CP1257-12];
        } cp1257;
#endif
#if (FFS_CONFIG_SUPPORT_CP1258 == 1)
        struct {
            UINT16 uni[NUM_CP1258];
            struct map_1 map[NUM_CP1258-9];
        } cp1258;
#endif
#if (FFS_CONFIG_SUPPORT_CP874 == 1)
        struct {
            UINT16 uni[NUM_CP874];
            struct map_1 map[NUM_CP874-31];
        } cp874;
#endif
#if (FFS_CONFIG_SUPPORT_CP932 == 1)
        struct {
            UINT16 uni_1[NUM_CP932_1];
            UINT16 uni_2[NUM_CP932_2];
            UINT16 uni_3[NUM_CP932_3];
            UINT16 uni_4[NUM_CP932_4];
            UINT16 uni_5[NUM_CP932_5];
            struct map_2 map_c[NUM_CP932_c];
            struct map_2 map_s[NUM_CP932_s];
        } cp932;
#endif
#if (FFS_CONFIG_SUPPORT_CP936 == 1)
        struct {
            UINT16 uni_1[NUM_CP936_1];
            UINT16 uni_2[NUM_CP936_2];
            UINT16 uni_3[NUM_CP936_3];
            UINT16 uni_4[NUM_CP936_4];
            UINT16 uni_5[NUM_CP936_5];
            struct map_2 map_c[NUM_CP936_c];
            struct map_2 map_s[NUM_CP936_s];
        } cp936;
#endif
#if (FFS_CONFIG_SUPPORT_CP949 == 1)
        struct {
            UINT16 uni_1[NUM_CP949_1];
            UINT16 uni_2[NUM_CP949_2];
            UINT16 uni_3[NUM_CP949_3];
            UINT16 uni_4[NUM_CP949_4];
            UINT16 uni_5[NUM_CP949_5];
            struct map_2 map_c[NUM_CP949_c];
            struct map_2 map_s[NUM_CP949_s];
        } cp949;
#endif
#if (FFS_CONFIG_SUPPORT_CP950 == 1)
        struct {
            UINT16 uni_1[NUM_CP950_1];
            UINT16 uni_2[NUM_CP950_2];
            UINT16 uni_3[NUM_CP950_3];
            UINT16 uni_4[NUM_CP950_4];
            struct map_2 map_c[NUM_CP950_c];
            struct map_2 map_s[NUM_CP950_s];
        } cp950;
#endif
    } u;
} NLS_TABLE_T;

/*----------------------------------------------------------------------*/
/*  External Function Declarations                                      */
/*----------------------------------------------------------------------*/

/* NLS management function */
INT32  ffsSetCodepage(INT32 nls, INT32 utf8);

UINT16 nls_upper(FS_STRUCT_T *p_fs, UINT16 a);
INT32  nls_dosname_cmp(FS_STRUCT_T *p_fs, UINT8 *a, UINT8 *b);
INT32  nls_uniname_cmp(FS_STRUCT_T *p_fs, UINT16 *a, UINT16 *b);
void   nls_uniname_to_dosname(FS_STRUCT_T *p_fs, DOS_NAME_T *p_dosname, UNI_NAME_T *p_uniname, INT32 *p_lossy);
void   nls_dosname_to_uniname(FS_STRUCT_T *p_fs, UNI_NAME_T *p_uniname, DOS_NAME_T *p_dosname);
void   nls_uniname_to_cstring(FS_STRUCT_T *p_fs, SINT8 *p_cstring, UNI_NAME_T *p_uniname);
void   nls_cstring_to_uniname(FS_STRUCT_T *p_fs, UNI_NAME_T *p_uniname, SINT8 *p_cstring, INT32 *p_lossy);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _EXFAT_NLS_H */

/* end of exfat_nls.h */
