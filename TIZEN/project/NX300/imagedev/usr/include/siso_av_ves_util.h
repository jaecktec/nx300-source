/*
 *  Video player
*
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
*
 * Contact: JongDong Lee <jongdong.lee@samsung.com>, ChangSun Lee <cs78.lee@samsung.com>
*
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
*
 * http://www.apache.org/licenses/LICENSE-2.0
*
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */
 
#ifndef VES_UTIL_H_
#define VES_UTIL_H_

/* Provide C linkage for symbols declared here .. */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*================================ SYSTEM IDENTIFICATION ================================*/

/*================================ INCLUDES ================================*/


/*----------------------------------------------------------
    Define : Common Typedefs for Multimdia Modules
-----------------------------------------------------------*/
typedef unsigned char       avtBool;
typedef unsigned char       avtUchar;
typedef unsigned char       avtUint8;
typedef unsigned char       avtByte;
typedef unsigned short      avtUint16;
typedef unsigned int        avtUint32;
typedef unsigned long       avtUint64;
typedef signed char         avtInt8;
typedef char		        avtChar;
typedef signed short        avtInt16;
typedef signed int          avtInt32;
typedef signed long         avtLong;
typedef signed int          avtHandle;
typedef float				avtFloat;
typedef double				avtDouble;
//typedef void*				mmMutexHandle;
typedef int 		    HObj;

typedef HObj		    HFile;

typedef struct	_fstat
{
      avtInt32 fileSize;
}VE_FileAttribute;

typedef struct
{
	avtInt32		second;
	avtInt32 	millisecond;
}tsVE_Time;

/*----------------------------------------------------------------------------
    Define : TRUE/FALSE for boolean operations
----------------------------------------------------------------------------*/
#ifndef TRUE
    #define TRUE    1
#endif
#ifndef FALSE
    #define FALSE   0
#endif
#ifndef NULL
#define NULL        0
#endif
/*----------------------------------------------------------
    Define : File Operations for Multimdia Modules
-----------------------------------------------------------*/
#define avtUlong   avtUint64
#define INVALID_FILE_HDLR           -1
#define INVALID_DIR_HDLR            -1
#define siso_av_printf                   sprintf
#define SISO_AVT_sprintf 		        siso_av_printf
#define VIDEO_NO_ERROR              0x00
#define  VT_NULLSTR ("")

/*=============================MEMORY MAPPINGS==============================*/

#define UTL_FXN_ENTRY(A)
#define UTL_LOG_PROFILE(A, B, C, D)
#define UTL_FXN_EXIT()
#if 0
typedef enum
{
	FILE_FORMAT_NONE = 0,
	FILE_FORMAT_3GP,
	FILE_FORMAT_AMR,
	FILE_FORMAT_MP3=16
}SISO_AVT_FILE_TYPE;


#define SISO_AVT_malloc(size)            siso_av_malloc((avtInt32) (size),__FILE__, __LINE__)
#define SISO_AVT_calloc(sz,nelement)     siso_av_calloc((avtInt32) (sz), (avtInt32) (nelement),__FILE__, __LINE__)
#define SISO_AVT_free(ptr)               siso_av_free((void*) (ptr),__FILE__, __LINE__)
#define SISO_AVT_realloc(ptr, sz)        siso_av_realloc((void*) (ptr), (avtInt32) (sz),__FILE__, __LINE__)
#endif
/* Handy macro to allocate an instance of a particular type */
#define SISO_AVT_NEW(ty_)            					(ty_ *)siso_av_malloc((avtInt32) (sizeof(ty_)),__FILE__, __LINE__)
/* Macro to allocate an array of 'ty_' type elements. */
#define SISO_AVT_NEWA(ty_,n)         					(ty_ *) siso_av_malloc((avtInt32)(sizeof (ty_) * (n)),__FILE__, __LINE__)
/* Macro to allocate a zero initialized item of type 'ty_' */
#define SISO_AVT_NEWZ(ty_)           					(ty_ *) siso_av_calloc (1, (avtInt32)(sizeof (ty_)),__FILE__, __LINE__)
/* Macro to allocate a zero initialized array of type 'ty_' items */
#define SISO_AVT_NEWZA(ty_,n)        				(ty_ *) siso_av_calloc((n),(avtInt32)( sizeof (ty_)),__FILE__, __LINE__)
/* Macro to 'realloc' an array 'ptr' of items of type 'ty_' */
#define SISO_AVT_RENEWA(ptr,ty_,n)   				(ty_ *) siso_av_realloc (ptr, (avtInt32)((n) * sizeof(ty_)),__FILE__, __LINE__)
/* Corresponding macro to "free" an item obtained via NEWx macros. */
#define DEL(ptr)         do {                    \
                                if ( ptr ) {     \
                                    siso_av_free ((void*)(ptr),__FILE__, __LINE__);  \
                                    ptr = 0;     \
                                }                \
                            } while (0)

#define SISO_AVT_memcpy(d,s,n)          			siso_av_memcpy((void *)(d), (const void *)(s), (avtInt32)(n),__FILE__, __LINE__)
#define SISO_AVT_memset(d,v,n)           			siso_av_memset((void *)(d), (avtInt32)(v), (avtInt32) (n),__FILE__, __LINE__)
#define SISO_AVT_memcmp(m1,m2,sz)        		siso_av_memcmp((void *)(m1), (void *)(m2), (avtInt32) (sz))
#define SISO_AVT_memmove(pdst, psrc, len) 		siso_av_memmove((void*)(pdst), (const void*)(psrc), (avtInt32)(len))
#define SISO_AVT_strcmp(szDest,szSrc)			siso_av_strcmp((avtChar*)(szDest),(avtChar*)(szSrc))
#define SISO_AVT_strlen(szDest)		        		siso_av_strlen((avtChar*)(szDest))
#define SISO_AVT_strcpy(szDest,szSrc)		siso_av_strcpy((avtChar*)(szDest),(avtChar*)(szSrc))


avtChar* siso_av_strcpy(avtChar *p_dst, avtChar *p_src);
avtUint32 siso_av_strlen(avtChar* szString);
avtBool siso_av_strcmp(avtChar *szDest ,avtChar *szSrc);
void* siso_av_malloc(avtInt32 size, char *pcFileName, avtInt32 s32line);
void* siso_av_calloc(avtInt32 size, avtInt32 num_elements, char *pcFileName, avtInt32 s32line);
void  siso_av_free(void* ptr, char *pcFileName, avtInt32 s32line);
void* siso_av_realloc(void* ptr, avtInt32 new_size, char *pcFileName, avtInt32 s32line);
void* siso_av_memcpy(void *p_dest, const void *p_src, avtInt32 size, char *pcFileName, avtInt32 s32line);
void* siso_av_memset(void *p_dest, int val, avtInt32 size, char *pcFileName, avtInt32 s32line);
avtBool siso_av_memcmp(void *pMem1,void *pMem2, avtInt32 size);
void* siso_av_memmove(void*pdst, const void* psrc, avtInt32 s32len);
/*=============================MEMORY MAPPINGS==============================*/

/*============================ FILE FUNCTIONS ===============================*/

#define FM_READ			    0x02
#define FM_WRITE 		    0x04
#define FM_CREATE		    0x01


#define SISO_AVT_OPEN_RDONLY     FM_READ
#define SISO_AVT_OPEN_WRONLY    FM_WRITE
#define SISO_AVT_OPEN_RDWR       FM_WRITE | FM_READ
#define SISO_AVT_CREATE_FILE     FM_CREATE | FM_WRITE | FM_READ

#define SISO_AVT_SEEK_SET            0
#define SISO_AVT_SEEK_CUR            1
#define SISO_AVT_SEEK_END            2
#define FILE_ATTRIB_STRUCT    VE_FileAttribute

#define SISO_AVT_create(file,flag)               (avtInt32)siso_av_create_file((avtChar *)(file), (avtInt32)(flag))
#define SISO_AVT_open(file,flag, Z)              siso_av_open_file((avtChar *)(file), (avtInt32)(flag))
#define SISO_AVT_read(fd,buf,sz,pLen)            siso_av_read((avtInt32) (fd), (void*)(buf),(avtInt32)(sz), (avtInt32*)(pLen))
#define SISO_AVT_write(fd,buf,sz)                siso_av_write((avtInt32)(fd), (void*)(buf),(avtInt32)(sz))
#define SISO_AVT_close(fd)                       siso_av_close_file((avtInt32)(fd))
#define SISO_AVT_remove(path)                    siso_av_remove_file((avtChar*)(path))
#define SISO_AVT_lseek(fd,off,typ)               siso_av_lseek((avtInt32)(fd), (avtInt32)(off), (avtInt32)(typ))
//#define VES_rename(old,newpath)             ve_rename_file((mmChar*)(old), (mmChar*)(newpath))
#define SISO_AVT_TELL(fd)                        siso_av_tell((avtInt32)(fd))
//#define VES_copy(pOrig,pNew,bfail)          ve_file_copy((mmChar*)(pOrig), (mmChar*)(pNew), (mmBool)(bfail))
#define SISO_AVT_sleep(X) siso_av_sleep(X)


void siso_av_sleep(avtUint32 ms);
//mmUint32 ve_getTickCount(void);
avtInt32 siso_av_create_file(avtChar *file_name, avtInt32 create_flag);
avtInt32 siso_av_open_file(avtChar * file_name, avtInt32 flags);
avtBool siso_av_close_file (avtInt32 fd);
avtBool siso_av_read (avtInt32 fd, void *buf, avtInt32 size, avtInt32 *pReadlen);
avtBool siso_av_write (avtInt32 fd, void *buf, avtInt32 size);
avtBool siso_av_lseek (avtInt32 fd, avtInt32 off, avtInt32 type);
avtInt32 siso_av_tell (avtInt32 fd);
//mmBool ve_file_copy (mmChar *szOrigFileName, mmChar* szNewFileName, mmBool bFailIfExists);
avtBool siso_av_remove_file(avtChar *path);
//mmBool ve_rename_file(mmChar *old_path, mmChar *new_path);
avtUint32  siso_av_lseek_siso (avtInt32 fd, avtInt32 off, avtInt32 type);
avtUint32 siso_av_read_siso(avtInt32 fd, void *buf, avtInt32 size, avtInt32 *pReadlen);


/*============================ FUNCTION HEADER ===============================
*
* Function Name  : compare_4_bytes
*
* Description    :Function to compare 4 bytes with a 4 byte word
*
* Input(s)       : i      -> Input bytes to compare
*                : a[]    -> bytes to compare with
*
*
* Value Returned : TRUE  if compare success
                   FALSE if unsuccessful
*
============================================================================*/
avtBool
siso_av_compare_4_bytes
(
    avtUint32                    i,
    avtUchar                     a[]
);

/*============================ FUNCTION HEADER ===============================
*
* Function Name  : read_4_bytes_buf
*
* Description    : Function to alligns the 4 bytes passed to big endian fashion
*
* Input(s)       : *c input buffer to be alligned
*
* Value Returned : returns the alligned buffer
*
============================================================================*/
avtUint32
siso_av_read_4_bytes_buf
(
    avtByte                      *c
);

/*============================ FUNCTION HEADER ===============================
*
* Function Name   : write_4_bytes_buf
*
* Description     : Function to alligns the 4 bytes passed to little endian fashion
*
* Input(s)        : *c buffer containing alligned data
*                 : i  the data to be alligned
*
* Value Returned  : returns the alligned buffer
*
============================================================================*/
void
siso_av_write_4_bytes_buf
(
    avtByte                      *c,
    avtUint32                    i
);

void
siso_av_get_file_ext
(
avtChar *fileName,
avtChar *ext
);

void
SISO_AVT_getdate
(
avtUchar * siso_av_udta_box
);
/*
mmChar *
VT_get_tempfilename_time
(
 mmChar *pcDirPath,
 mmChar *pcExtn
);*/
void
siso_av_printf_ve(

const char *str,...
);

void
printf_ve(

const char *str,...
);

void
siso_av_printf_ve_ver
(
const char *str,...
);

avtUint64 siso_av_get_system_tick(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* VES_UTIL_H_ */


/*========================= End of File Ves_Util.h =========================*/
