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

#include "exfat_nls.h"
#include "exfat_api.h"
#include "exfat.h"

/*----------------------------------------------------------------------*/
/*  Global Variable Definitions                                         */
/*----------------------------------------------------------------------*/

extern UINT32 fs_nls_io;
extern UINT32 fs_nls_disk;

extern NLS_TABLE_T fs_nls_tbl;

extern UINT8  uni_upcase[];

/*----------------------------------------------------------------------*/
/*  Local Variable Definitions                                          */
/*----------------------------------------------------------------------*/

static UINT16 bad_dos_chars[] = {
    /* + , ; = [ ] */
    0x002B, 0x002C, 0x003B, 0x003D, 0x005B, 0x005D,
    0xFF0B, 0xFF0C, 0xFF1B, 0xFF1D, 0xFF3B, 0xFF3D,
    0
};

static UINT16 bad_uni_chars[] = {
    /* " * / : < > ? \ | */
    0x0022,         0x002A, 0x002F, 0x003A,
    0x003C, 0x003E, 0x003F, 0x005C, 0x007C,
    0x201C, 0x201D, 0xFF0A, 0xFF0F, 0xFF1A,
    0xFF1C, 0xFF1E, 0xFF1F, 0xFF3C, 0xFF5C,
    0
};

/*----------------------------------------------------------------------*/
/*  Local Function Declarations                                         */
/*----------------------------------------------------------------------*/

static INT32  convert_uni_to_ch(UINT32 nls, UINT8 *ch, UINT16 uni);
static INT32  convert_ch_to_uni(UINT32 nls, UINT16 *uni, UINT8 *ch);

static UINT8  bin_search1(struct map_1 *map, INT32 num, UINT16 uni);
static UINT16 bin_search2(struct map_2 *map, INT32 num, UINT16 uni);
static INT32  bin_search3(UINT16* map, INT32 num, UINT16 uni);

/*======================================================================*/
/*  Global Function Definitions                                         */
/*======================================================================*/

/* ffsSetCodepage : set system nls */
INT32 ffsSetCodepage(INT32 nls, INT32 utf8)
{
    INT32 ret;
    UINT32 fid;
    UINT64 rcount;

    if (utf8) {
        fs_nls_io = NLS_UTF8;
        fs_nls_disk = nls;
    }
    else {
        fs_nls_io = nls;
        fs_nls_disk = nls;
    }

    switch (nls) {
#if (FFS_CONFIG_SUPPORT_CP1250 == 1)
    case NLS_CP1250:
        ret = ffsOpenFile(&fid, NLS_CP1250_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1250.uni, NUM_CP1250<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1250<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1250.map, (NUM_CP1250-5)<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != ((NUM_CP1250-5)<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1251 == 1)
    case NLS_CP1251:
        ret = ffsOpenFile(&fid, NLS_CP1251_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1251.uni, NUM_CP1251<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1251<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1251.map, (NUM_CP1251-1)<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != ((NUM_CP1251-1)<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1252 == 1)
    case NLS_CP1252:
        ret = ffsOpenFile(&fid, NLS_CP1252_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1252.uni, NUM_CP1252<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1252<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1252.map, (NUM_CP1252-5)<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != ((NUM_CP1252-5)<<2)) return(FFS_ERROR);        
       break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1253 == 1)
    case NLS_CP1253:
        ret = ffsOpenFile(&fid, NLS_CP1253_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1253.uni, NUM_CP1253<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1253<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1253.map, (NUM_CP1253-17)<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != ((NUM_CP1253-17)<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1254 == 1)
    case NLS_CP1254:
        ret = ffsOpenFile(&fid, NLS_CP1254_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1254.uni, NUM_CP1254<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1254<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1254.map, (NUM_CP1254-7)<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != ((NUM_CP1254-7)<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1255 == 1)
    case NLS_CP1255:
        ret = ffsOpenFile(&fid, NLS_CP1255_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1255.uni, NUM_CP1255<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1255<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1255.map, (NUM_CP1255-23)<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != ((NUM_CP1255-23)<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1256 == 1)
    case NLS_CP1256:
        ret = ffsOpenFile(&fid, NLS_CP1256_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1256.uni, NUM_CP1256<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1256<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1256.map, NUM_CP1256<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1256<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1257 == 1)
    case NLS_CP1257:
        ret = ffsOpenFile(&fid, NLS_CP1257_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1257.uni, NUM_CP1257<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1257<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1257.map, (NUM_CP1257-12)<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != ((NUM_CP1257-12)<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1258 == 1)
    case NLS_CP1258:
        ret = ffsOpenFile(&fid, NLS_CP1258_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1258.uni, NUM_CP1258<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP1258<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp1258.map, (NUM_CP1258-9)<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != ((NUM_CP1258-9)<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP874 == 1)
    case NLS_CP874:
        ret = ffsOpenFile(&fid, NLS_CP874_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp874.uni, NUM_CP874<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP874<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp874.map, (NUM_CP874-31)<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != ((NUM_CP874-31)<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP932 == 1)
    case NLS_CP932:
        ret = ffsOpenFile(&fid, NLS_CP932_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp932.uni_1, NUM_CP932_1<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP932_1<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp932.uni_2, NUM_CP932_2<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP932_2<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp932.uni_3, NUM_CP932_3<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP932_3<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp932.uni_4, NUM_CP932_4<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP932_4<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp932.uni_5, NUM_CP932_5<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP932_5<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp932.map_c, NUM_CP932_c<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP932_c<<2)) return(FFS_ERROR);        

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp932.map_s, NUM_CP932_s<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP932_s<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP936 == 1)
    case NLS_CP936:
        ret = ffsOpenFile(&fid, NLS_CP936_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp936.uni_1, NUM_CP936_1<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP936_1<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp936.uni_2, NUM_CP936_2<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP936_2<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp936.uni_3, NUM_CP936_3<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP936_3<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp936.uni_4, NUM_CP936_4<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP936_4<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp936.uni_5, NUM_CP936_5<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP936_5<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp936.map_c, NUM_CP936_c<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP936_c<<2)) return(FFS_ERROR);        

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp936.map_s, NUM_CP936_s<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP936_s<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP949 == 1)
    case NLS_CP949:
        ret = ffsOpenFile(&fid, NLS_CP949_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp949.uni_1, NUM_CP949_1<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP949_1<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp949.uni_2, NUM_CP949_2<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP949_2<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp949.uni_3, NUM_CP949_3<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP949_3<<1)) return(FFS_ERROR);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp949.uni_4, NUM_CP949_4<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP949_4<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp949.uni_5, NUM_CP949_5<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP949_5<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp949.map_c, NUM_CP949_c<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP949_c<<2)) return(FFS_ERROR);        

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp949.map_s, NUM_CP949_s<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP949_s<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP950 == 1)
    case NLS_CP950:
        ret = ffsOpenFile(&fid, NLS_CP950_TBL, FM_READ);
        if (ret != FFS_SUCCESS) return(ret);
        
        ret = ffsReadFile(fid, fs_nls_tbl.u.cp950.uni_1, NUM_CP950_1<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP950_1<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp950.uni_2, NUM_CP950_2<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP950_2<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp950.uni_3, NUM_CP950_3<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP950_3<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp950.uni_4, NUM_CP950_4<<1, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP950_4<<1)) return(FFS_ERROR);

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp950.map_c, NUM_CP950_c<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP950_c<<2)) return(FFS_ERROR);        

        ret = ffsReadFile(fid, fs_nls_tbl.u.cp950.map_s, NUM_CP950_s<<2, &rcount);
        if (ret != FFS_SUCCESS) return(ret);
        if (rcount != (NUM_CP950_s<<2)) return(FFS_ERROR);        
        break;
#endif
#if (FFS_CONFIG_SUPPORT_UTF8 == 1)
    case NLS_UTF8:
        return(FFS_SUCCESS);
#endif
    }

    return(ffsCloseFile(fid));
} /* end of ffsSetCodepage */

UINT16 nls_upper(FS_STRUCT_T *p_fs, UINT16 a)
{
    if (p_fs->case_sensitive) 
        return(a);

    return(GET16(p_fs->vol_utbl + (a << 1)));
}

INT32 nls_dosname_cmp(FS_STRUCT_T *p_fs, UINT8 *a, UINT8 *b)
{
    return(STRNCMP((void *) a, (void *) b, DOS_NAME_LENGTH));
} /* end of nls_dosname_cmp */

INT32 nls_uniname_cmp(FS_STRUCT_T *p_fs, UINT16 *a, UINT16 *b) 
{
    INT32 i;

    for (i = 0; i < MAX_NAME_LENGTH; i++, a++, b++) {
        if (nls_upper(p_fs, *a) != nls_upper(p_fs, *b)) return(1);
        if (*a == 0x0) return(0);
    }
    return(0);
} /* end of nls_uniname_cmp */

void nls_uniname_to_dosname(FS_STRUCT_T *p_fs, DOS_NAME_T *p_dosname, UNI_NAME_T *p_uniname, INT32 *p_lossy)
{
    INT32 i, j, len, lossy = FALSE;
    UINT8 buf[MAX_CHARSET_SIZE];
    UINT8 lower = 0, upper = 0;
    UINT8 *dosname = p_dosname->name;
    UINT16 *uniname = p_uniname->name;
    UINT16 *p, *last_period;

    for (i = 0; i < DOS_NAME_LENGTH; i++) {
        *(dosname+i) = ' ';
    }

    if (!nls_uniname_cmp(p_fs, uniname, (UINT16*) UNI_CUR_DIR_NAME)) {
        *(dosname) = '.';
        p_dosname->name_case = 0x0;
        if (p_lossy != NULL) *p_lossy = FALSE;
        return;
    }

    if (!nls_uniname_cmp(p_fs, uniname, (UINT16 *) UNI_PAR_DIR_NAME)) {
        *(dosname) = '.';
        *(dosname+1) = '.';
        p_dosname->name_case = 0x0;
        if (p_lossy != NULL) *p_lossy = FALSE;
        return;
    }
    
    /* search for the last embedded period */
    last_period = NULL;
    for (p = uniname; *p; p++) {
        if (*p == (UINT16) '.') last_period = p;
    }

    i = 0;
    while (i < DOS_NAME_LENGTH) {
        if (i == 8) {
            if (last_period == NULL) break;

            if (uniname <= last_period) {
                if (uniname < last_period) lossy = TRUE;
                uniname = last_period + 1;
            }
        }

        if (*uniname == (UINT16) '\0') {
            break;
        }
        else if (*uniname == (UINT16) ' ') {
            lossy = TRUE;
        }
        else if (*uniname == (UINT16) '.') {
            if (uniname < last_period) lossy = TRUE;
            else i = 8;
        }
        else if (WSTRCHR(bad_dos_chars, *uniname)) {
            lossy = TRUE;
            *(dosname+i) = '_';
            i++;
        }
        else {
            len = convert_uni_to_ch(fs_nls_disk, buf, *uniname);

            if (len > 1) {
                if ((i >= 8) && ((i+len) > DOS_NAME_LENGTH)) {
                    break;
                }
                if ((i <  8) && ((i+len) > 8)) {
                    i = 8; continue;
                }

                lower = 0xFF;

                for (j = 0; j < len; j++, i++) {
                    *(dosname+i) = *(buf+j);
                }
            }
            else { /* len == 1 */
                if ((*buf >= 'a') && (*buf <= 'z')) {
                    *(dosname+i) = *buf - ('a' - 'A'); 
    
                    if (i < 8) lower |= 0x08;
                    else lower |= 0x10;
                }
                else if ((*buf >= 'A') && (*buf <= 'Z')) {
                    *(dosname+i) = *buf;

                    if (i < 8) upper |= 0x08;
                    else upper |= 0x10;
                }
                else {
                    *(dosname+i) = *buf;
                }
                i++;
            }
        }
        
        uniname++; 
    }

    if (*dosname == 0xE5) *dosname = 0x05;
    if (*uniname != 0x0) lossy = TRUE;

    if (upper & lower) p_dosname->name_case = 0xFF;
    else p_dosname->name_case = lower;

    if (p_lossy != NULL) *p_lossy = lossy;
} /* end of nls_uniname_to_dosname */

void nls_dosname_to_uniname(FS_STRUCT_T *p_fs, UNI_NAME_T *p_uniname, DOS_NAME_T *p_dosname)
{
    INT32 i = 0, j, n = 0;
    UINT8 buf[DOS_NAME_LENGTH+2]; 
    UINT8 *dosname = p_dosname->name;
    UINT16 *uniname = p_uniname->name;

    if (*dosname == 0x05) {
        *buf = 0xE5;
        i++; n++;
    }
    
    for ( ; i < 8; i++, n++) {
        if (*(dosname+i) == ' ') break;

        if ((*(dosname+i) >= 'A') && (*(dosname+i) <= 'Z') && (p_dosname->name_case & 0x08)) 
            *(buf+n) = *(dosname+i) + ('a' - 'A');
        else
            *(buf+n) = *(dosname+i);
    }
    if (*(dosname+8) != ' ') {
        *(buf+n) = '.';
        n++;
    }

    for (i = 8; i < DOS_NAME_LENGTH; i++, n++) {
        if (*(dosname+i) == ' ') break;

        if ((*(dosname+i) >= 'A') && (*(dosname+i) <= 'Z') && (p_dosname->name_case & 0x10)) 
            *(buf+n) = *(dosname+i) + ('a' - 'A');
        else
            *(buf+n) = *(dosname+i);
    }
    *(buf+n) = '\0';

    i = j = 0;
    while (j < (MAX_NAME_LENGTH-1)) {
        if (*(buf+i) == '\0') break;

        i += convert_ch_to_uni(fs_nls_disk, uniname, (buf+i));

        uniname++;
        j++;
    }

    *uniname = (UINT16) '\0';
} /* end of nls_dosname_to_uniname */

void nls_uniname_to_cstring(FS_STRUCT_T *p_fs, SINT8 *p_cstring, UNI_NAME_T *p_uniname)
{
    INT32 i, j, len;
    UINT8 buf[MAX_CHARSET_SIZE];
    UINT16 *uniname = p_uniname->name;

    i = 0;
    while (i < (MAX_NAME_LENGTH-1)) {
        if (*uniname == (UINT16) '\0') break;

        len = convert_uni_to_ch(fs_nls_io, buf, *uniname);

        if (len > 1) {
            for (j = 0; j < len; j++)
                *p_cstring++ = (SINT8) *(buf+j);
        }
        else { /* len == 1 */
            *p_cstring++ = (SINT8) *buf;
        }

        uniname++;
        i++;
    }

    *p_cstring = '\0';
} /* end of nls_uniname_to_cstring */

void nls_cstring_to_uniname(FS_STRUCT_T *p_fs, UNI_NAME_T *p_uniname, SINT8 *p_cstring, INT32 *p_lossy)
{
    INT32 i, j, lossy = FALSE;
    SINT8 *end_of_name;
    UINT16 upname[MAX_NAME_LENGTH];
    UINT16 *uniname = p_uniname->name;


    /* strip all leading spaces */
    while (*p_cstring == ' ') p_cstring++;

    /* strip all trailing spaces */
    end_of_name = p_cstring + STRLEN(p_cstring);
    
    while (*(--end_of_name) == ' ') {
        if (end_of_name < p_cstring) break;
    }
    *(++end_of_name) = '\0';
    
    if (STRCMP(p_cstring, ".") && STRCMP(p_cstring, "..")) {
        if (*p_cstring == '.') lossy = TRUE;
            
        /* strip all trailing periods */
        while (*(--end_of_name) == '.') {
            if (end_of_name < p_cstring) break;
        }
    }
    *(++end_of_name) = '\0';

    if (*p_cstring == '\0') lossy = TRUE;

    i = j = 0;
    while (j < (MAX_NAME_LENGTH-1)) {
        if (*(p_cstring+i) == '\0') break;

        i += convert_ch_to_uni(fs_nls_io, uniname, (UINT8 *)(p_cstring+i));
        
        if ((*uniname < 0x0020) || WSTRCHR(bad_uni_chars, *uniname)) {
            lossy = TRUE;
        }
        
        *(upname+j) = nls_upper(p_fs, *uniname);

        uniname++;
        j++;
    }
    
    if (*(p_cstring+i) != '\0') lossy = TRUE;
    *uniname = (UINT16) '\0';

    p_uniname->name_len = j;
    p_uniname->name_hash = calc_checksum_2byte((void *) upname, j<<1, 0, CS_DEFAULT);

    if (p_lossy != NULL) *p_lossy = lossy;
} /* end of nls_cstring_to_uniname */

/*======================================================================*/
/*  Local Function Definitions                                          */
/*======================================================================*/

static INT32 convert_ch_to_uni(UINT32 nls, UINT16 *uni, UINT8 *ch)
{
    *uni = 0x0;

    if (ch[0] < 0x80) {
        *uni = (UINT16) ch[0];
        return(1);
    }

    switch (nls) {
#if (FFS_CONFIG_SUPPORT_CP1250 == 1)
    case NLS_CP1250:
        *uni = fs_nls_tbl.u.cp1250.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1251 == 1)
    case NLS_CP1251:
        *uni = fs_nls_tbl.u.cp1251.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1252 == 1)
    case NLS_CP1252:
        *uni = fs_nls_tbl.u.cp1252.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1253 == 1)
    case NLS_CP1253:
        *uni = fs_nls_tbl.u.cp1253.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1254 == 1)
    case NLS_CP1254:
        *uni = fs_nls_tbl.u.cp1254.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1255 == 1)
    case NLS_CP1255:
        *uni = fs_nls_tbl.u.cp1255.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1256 == 1)
    case NLS_CP1256:
        *uni = fs_nls_tbl.u.cp1256.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1257 == 1)
    case NLS_CP1257:
        *uni = fs_nls_tbl.u.cp1257.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1258 == 1)
    case NLS_CP1258:
        *uni = fs_nls_tbl.u.cp1258.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP874 == 1)
    case NLS_CP874:
        *uni = fs_nls_tbl.u.cp874.uni[ch[0]-0x80];
        if (*uni != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP932 == 1)
    case NLS_CP932:
    {
        UINT16 idx;

        if ((0xA1 <= ch[0]) && (ch[0] <= 0xDF)) {
            *uni = (ch[0] - 0xA1) + 0xFF61; 
            if (*uni != 0x0) return(1);
            break;
        }
        if ((0x40 <= ch[1]) && (ch[1] <= 0xFC)) {
            if ((0x81 <= ch[0]) && (ch[0] <= 0x84)) {
                idx = (ch[0] - 0x81) * 189 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp932.uni_1[idx];
            } 
            else if ((0x87 <= ch[0]) && (ch[0] <= 0x9F)) {
                idx = (ch[0] - 0x87) * 189 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp932.uni_2[idx];
            }
            else if ((0xE0 <= ch[0]) && (ch[0] <= 0xEA)) {
                idx = (ch[0] - 0xE0) * 189 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp932.uni_3[idx];
            }
            else if ((0xED <= ch[0]) && (ch[0] <= 0xEE)) {
                idx = (ch[0] - 0xED) * 189 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp932.uni_4[idx];
            }
            else if ((0xFA <= ch[0]) && (ch[0] <= 0xFC)) {
                idx = (ch[0] - 0xFA) * 189 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp932.uni_5[idx];
            }
        }
        if (*uni != 0x0) return(2);
        break;
    }
#endif 
#if (FFS_CONFIG_SUPPORT_CP936 == 1)
    case NLS_CP936:
    {
        UINT16 idx;

        if ((0x81 <= ch[0]) && (ch[0] <= 0xA0)) {
            if ((0x40 <= ch[1]) && (ch[1] < 0xFE)) {
                idx = (ch[0] - 0x81) * 191 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp936.uni_1[idx];
            }
        } 
        else if ((0xA1 <= ch[1]) && (ch[1] <= 0xFE)) {
            if ((0xA1 <= ch[0]) && (ch[0] <= 0xA9)) {
                idx = (ch[0] - 0xA1) * 94 + (ch[1] - 0xA1);
                *uni = fs_nls_tbl.u.cp936.uni_2[idx];
            }
            else if ((0xB0 <= ch[0]) && (ch[0] <= 0xF7)) {
                idx = (ch[0] - 0xB0) * 94 + (ch[1] - 0xA1);
                *uni = fs_nls_tbl.u.cp936.uni_5[idx];
            }
        } 
        else if ((0x40 <= ch[1]) && (ch[1] <= 0xA0)) {
            if ((0xA8 <= ch[0]) && (ch[0] <= 0xA9)) {
                idx = (ch[0] - 0xA8) * 97 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp936.uni_3[idx];
            }
            else if ((0xAA <= ch[0]) && (ch[0] <= 0xFE)) {
                idx = (ch[0] - 0xAA) * 97 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp936.uni_4[idx];
            }
        }
        if (*uni != 0x0) return(2);
        break;
    }
#endif
#if (FFS_CONFIG_SUPPORT_CP949 == 1)
    case NLS_CP949:
    {
        UINT16 idx;

        if ((0x41 <= ch[1]) && (ch[1] <= 0xA0)) {
            if ((0x81 <= ch[0]) && (ch[0] <= 0xC6)) {
                idx = (ch[0] - 0x81) * 96 + (ch[1] - 0x41);
                *uni = fs_nls_tbl.u.cp949.uni_1[idx];
            }
        } 
        else if ((0xA1 <= ch[1]) && (ch[1] <= 0xFE)) {
            if ((0x81 <= ch[0]) && (ch[0] <= 0xA0)) {
                idx = (ch[0] - 0x81) * 94 + (ch[1] - 0xA1);
                *uni = fs_nls_tbl.u.cp949.uni_2[idx];
            }
            else if ((0xA1 <= ch[0]) && (ch[0] <= 0xAC)) {
                idx = (ch[0] - 0xA1) * 94 + (ch[1] - 0xA1);
                *uni = fs_nls_tbl.u.cp949.uni_3[idx];
            }
            else if ((0xB0 <= ch[0]) && (ch[0] <= 0xC8)) {
                idx = (ch[0] - 0xB0) * 94 + (ch[1] - 0xA1);
                *uni = fs_nls_tbl.u.cp949.uni_4[idx];
            }
            else if ((0xCA <= ch[0]) && (ch[0] <= 0xFD)) {
                idx = (ch[0] - 0xCA) * 94 + (ch[1] - 0xA1);
                *uni = fs_nls_tbl.u.cp949.uni_5[idx];
            }
        }
        if (*uni != 0x0) return(2);
        break;
    }
#endif
#if (FFS_CONFIG_SUPPORT_CP950 == 1)
    case NLS_CP950:
    {
        UINT16 idx;
        
        if ((0x40 <= ch[1]) && (ch[1] <= 0x7E)) {
            if ((0xA1 <= ch[0]) && (ch[0] <= 0xC6)) {
                idx = (ch[0] - 0xA1) * 63 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp950.uni_1[idx];
            }
            else if ((0xC9 <= ch[0]) && (ch[0] <= 0xF9)) {
                idx = (ch[0] - 0xC9) * 63 + (ch[1] - 0x40);
                *uni = fs_nls_tbl.u.cp950.uni_3[idx];
            }
        } 
        else if ((0xA1 <= ch[1]) && (ch[1] <= 0xFE)) {
            if ((0xA1 <= ch[0]) && (ch[0] <= 0xC5)) {
                idx = (ch[0] - 0xA1) * 94 + (ch[1] - 0xA1);
                *uni = fs_nls_tbl.u.cp950.uni_2[idx];
            }
            else if ((0xC9 <= ch[0]) && (ch[0] <= 0xF9)) {
                idx = (ch[0] - 0xC9) * 94 + (ch[1] - 0xA1);
                *uni = fs_nls_tbl.u.cp950.uni_4[idx];
            }
        }
        if (*uni != 0x0) return(2);
        break;
    }
#endif
#if (FFS_CONFIG_SUPPORT_UTF8 == 1)
    case NLS_UTF8 :
        if ((0xC0 <= ch[0]) && (ch[0] < 0xE0)) {
            if ((0x80 <= ch[1]) && (ch[1] < 0xC0)) {
                *uni = ((ch[0] ^ 0xC0) << 6) | 
                        (ch[1] ^ 0x80);
                return(2);
            }
        }
        else if ((0xE0 <= ch[0]) && (ch[0] < 0xF0)) {
            if ((0x80 <= ch[1]) && (ch[1] < 0xC0) && 
                (0x80 <= ch[2]) && (ch[2] < 0xC0)) {
                *uni = ((ch[0] ^ 0xE0) << 12) | 
                       ((ch[1] ^ 0x80) << 6)  |
                        (ch[2] ^ 0x80);
                return(3);
            }
        }
        break;
#endif
    }

    /* conversion failed */
    *uni = (UINT16) '_';
    if (nls == NLS_UTF8) return(1);
    else return(2);
} /* end of convert_ch_to_uni */

static INT32 convert_uni_to_ch(UINT32 nls, UINT8 *ch, UINT16 uni)
{
    ch[0] = 0x0;
    
    if (uni < 0x0080) {
        ch[0] = (UINT8) uni;
        return(1);
    }

    switch(nls) {
#if (FFS_CONFIG_SUPPORT_CP1250 == 1)
    case NLS_CP1250:
        ch[0] = bin_search1(fs_nls_tbl.u.cp1250.map, NUM_CP1250-5, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1251 == 1)
    case NLS_CP1251:
        ch[0] = bin_search1(fs_nls_tbl.u.cp1251.map, NUM_CP1251-1, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1252 == 1)
    case NLS_CP1252:
        ch[0] = bin_search1(fs_nls_tbl.u.cp1252.map, NUM_CP1252-5, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1253 == 1)
    case NLS_CP1253:
        ch[0] = bin_search1(fs_nls_tbl.u.cp1253.map, NUM_CP1253-17, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1254 == 1)
    case NLS_CP1254:
        ch[0] = bin_search1(fs_nls_tbl.u.cp1254.map, NUM_CP1254-7, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1255 == 1)
    case NLS_CP1255:
        ch[0] = bin_search1(fs_nls_tbl.u.cp1255.map, NUM_CP1255-23, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1256 == 1)
    case NLS_CP1256:
        ch[0] = bin_search1(fs_nls_tbl.u.cp1256.map, NUM_CP1256, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1257 == 1)
    case NLS_CP1257:
        ch[0] = bin_search1(fs_nls_tbl.u.cp1257.map, NUM_CP1257-12, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP1258 == 1)
    case NLS_CP1258:
        ch[0] = bin_search1(fs_nls_tbl.u.cp1258.map, NUM_CP1258-9, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP874 == 1)
    case NLS_CP874:
        ch[0] = bin_search1(fs_nls_tbl.u.cp874.map, NUM_CP874-31, uni);
        if (ch[0] != 0x0) return(1);
        break;
#endif
#if (FFS_CONFIG_SUPPORT_CP932 == 1)
    case NLS_CP932:
    {
        UINT16 tmp;
        
        if ((0xFF61 <= uni) && (uni <= 0xFF9F)) {
            ch[0] = (uni - 0xFF61) + 0xA1;
            if (ch[0] != 0x0) return(1);
            break;
        }
        if (((0x4E00 <= uni) && (uni <= 0x9FFF)) || 
            ((0xF900 <= uni) && (uni <= 0xFAFF))) {
            tmp = bin_search2(fs_nls_tbl.u.cp932.map_c, NUM_CP932_c, uni);
        }
        else {
            tmp = bin_search2(fs_nls_tbl.u.cp932.map_s, NUM_CP932_s, uni);
        }
        ch[0] = (UINT8)(tmp >> 8);
        ch[1] = (UINT8)(tmp);
        if (ch[0] != 0x0) return(2);
        break;
    }
#endif
#if (FFS_CONFIG_SUPPORT_CP936 == 1)
    case NLS_CP936:
    {
        INT32  idx;
        UINT16 tmp;
        
        if (((0x4E00 <= uni) && (uni <= 0x9FFF)) || 
            ((0xF900 <= uni) && (uni <= 0xFAFF))) {
            idx = bin_search3(fs_nls_tbl.u.cp936.uni_1, NUM_CP936_1, uni);
            if (idx >= 0) {
                ch[0] = (UINT8)(idx / 191 + 0x81);
                ch[1] = (UINT8)(idx % 191 + 0x40);
            }
            else {
                idx = bin_search3(fs_nls_tbl.u.cp936.uni_4, NUM_CP936_4, uni);
                if (idx >= 0) {
                    ch[0] = (UINT8)(idx / 97 + 0xAA);
                    ch[1] = (UINT8)(idx % 97 + 0x40);
                }
                else {
                    tmp = bin_search2(fs_nls_tbl.u.cp936.map_c, NUM_CP936_c, uni);
                    ch[0] = (UINT8)(tmp >> 8);
                    ch[1] = (UINT8)(tmp);
                }
            }
        }                
        else {
            tmp = bin_search2(fs_nls_tbl.u.cp936.map_s, NUM_CP936_s, uni);
            ch[0] = (UINT8)(tmp >> 8);
            ch[1] = (UINT8)(tmp);
        }
        if (ch[0] != 0x0) return(2);
        break;
    }
#endif
#if (FFS_CONFIG_SUPPORT_CP949 == 1)
    case NLS_CP949:
    {
        INT32  idx;
        UINT16 tmp;
        
        if ((0xAC00 <= uni) && (uni <= 0xD7AF)) {
            idx = bin_search3(fs_nls_tbl.u.cp949.uni_1, NUM_CP949_1, uni);
            if (idx >= 0){
                ch[0] = (UINT8)(idx / 96 + 0x81);
                ch[1] = (UINT8)(idx % 96 + 0x41);
            }
            else {
                idx = bin_search3(fs_nls_tbl.u.cp949.uni_2, NUM_CP949_2, uni);
                if (idx >= 0) {
                    ch[0] = (UINT8)(idx / 94 + 0x81);
                    ch[1] = (UINT8)(idx % 94 + 0xA1);
                }
                else {
                    idx = bin_search3(fs_nls_tbl.u.cp949.uni_4, NUM_CP949_4, uni);
                    if (idx >= 0) {
                        ch[0] = (UINT8)(idx / 94 + 0xB0);
                        ch[1] = (UINT8)(idx % 94 + 0xA1);
                    }
                    else {
                        ch[0] = ch[1] = 0x0;
                    }
                }
            }
        }
        else {
            if (((0x4E00 <= uni) && (uni <= 0x9FFF)) || 
                ((0xF900 <= uni) && (uni <= 0xFAFF))) {
                tmp = bin_search2(fs_nls_tbl.u.cp949.map_c, NUM_CP949_c, uni);
            }
            else {
                tmp = bin_search2(fs_nls_tbl.u.cp949.map_s, NUM_CP949_s, uni);
            }
            ch[0] = (UINT8)(tmp >> 8);
            ch[1] = (UINT8)(tmp);
        }
        if (ch[0] != 0x0) return(2);
        break;
    }
#endif
#if (FFS_CONFIG_SUPPORT_CP950 == 1)
    case NLS_CP950:
    {
        UINT16 tmp;
        
        if (((0x4E00 <= uni) && (uni <= 0x9FFF)) || 
            ((0xF900 <= uni) && (uni <= 0xFAFF))) {
            tmp = bin_search2(fs_nls_tbl.u.cp950.map_c, NUM_CP950_c, uni);
        }
        else {
            tmp = bin_search2(fs_nls_tbl.u.cp950.map_s, NUM_CP950_s, uni);
        }
        ch[0] = (UINT8)(tmp >> 8);
        ch[1] = (UINT8)(tmp);
        if (ch[0] != 0x0) return(2);
        break;
    }
#endif
#if (FFS_CONFIG_SUPPORT_UTF8 == 1)
    case NLS_UTF8 :
        if (uni < 0x800) {
            ch[0] = 0xC0 | (uni >> 6);
            ch[1] = 0x80 | (uni & 0x3F);
            return(2);
        }
        else {
            ch[0] = 0xE0 | (uni >> 12);
            ch[1] = 0x80 | ((uni >> 6) & 0x3F);
            ch[2] = 0x80 | (uni & 0x3F);
            return(3);
        }
        break;
#endif
    }

    /* conversion failed */
    ch[0] = '_';
    return(1);
} /* end of convert_uni_to_ch */

static UINT8 bin_search1(struct map_1* map, INT32 num, UINT16 uni)
{
    INT32 lb, ub, idx;

    lb = 0;
    ub = num - 1;

    while (lb <= ub) {
        idx = (lb + ub) / 2;

        if (map[idx].uni < uni) 
            lb = idx + 1;
    
        else if (map[idx].uni > uni) 
            ub = idx - 1;

        else 
            return(map[idx].ch);
    }

    return(0);
} /* end of bin_search1 */

static UINT16 bin_search2(struct map_2* map, INT32 num, UINT16 uni)
{
    INT32 lb, ub, idx;

    lb = 0;
    ub = num - 1;

    while (lb <= ub) {
        idx = (lb + ub) / 2;

        if (map[idx].uni < uni) 
            lb = idx + 1;
        
        else if (map[idx].uni > uni) 
            ub = idx - 1;
        
        else 
            return(map[idx].ch);
    }

    return(0);
} /* end of bin_search2 */

static INT32 bin_search3(UINT16* map, INT32 num, UINT16 uni)
{
    INT32 lb, ub, idx;

    lb = 0;
    ub = num - 1;

    while (lb <= ub) {
        idx = (lb + ub) / 2;

        if (map[idx] < uni) 
            lb = idx + 1;

        else if (map[idx] > uni) 
            ub = idx - 1;

        else 
            return(idx);
    }

    return(-1);
} /* end of bin_search3 */

/* end of exfat_nls.c */
