/*
 * Copyright (c) 2012 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL
 *
 * This software is the confidential and proprietary information of
 * SAMSUNG ELECTRONICS ("Confidential Information"). You agree and
 * acknowledge that this software is owned by Samsung and you shall
 * not disclose such Confidential Information and shall use it only
 * in accordance with the terms of the license agreement you entered
 * into with SAMSUNG ELECTRONICS. SAMSUNG make no representations or
 * warranties about the suitability of the software, either express
 * or implied, including but not limited to the implied warranties
 * of merchantability, fitness for a particular purpose, or
 * non-infringement. SAMSUNG shall not be liable for any damages
 * suffered by licensee arising out of or related to this software.
 *
 */

#ifndef __SCL_TYPES_H__
#define __SCL_TYPES_H__

#define SCL_BEGIN_DECLS extern "C" {
#define SCL_END_DECLS }

#ifndef	FALSE
#define	FALSE (0)
#endif

#ifndef	TRUE
#define	TRUE (!FALSE)
#endif

#ifndef	NOT_USED
#define	NOT_USED -1
#endif

#ifndef	USED
#define	USED 1
#endif

typedef signed char scl8;
typedef signed short scl16;
typedef signed int scl32;

typedef unsigned char sclu8;
typedef unsigned short sclu16;
typedef unsigned int sclu32;

typedef char sclchar;
typedef short sclshort;
typedef long scllong;
typedef int sclint;
typedef char sclboolean;

typedef unsigned char sclbyte;
typedef unsigned char scluchar;
typedef unsigned short sclushort;
typedef unsigned long sclulong;
typedef unsigned int scluint;

typedef float sclfloat;
typedef double scldouble;

/* sclwindow should be a struct - containing a flag whether it is a virtual window or not*/
#define SCLWINDOW_INVALID 0
#define SCLWINDOW_VIRTUAL_DIM -1
#define SCLWINDOW_VIRTUAL_MAGNIFIER -2

typedef enum _SCLEventReturnType {
    SCL_EVENT_PASS_ON, /* This event needs further handling of default SCL event handler */
    SCL_EVENT_DONE,    /* We're done with this event, do not call any other default SCL event handlers */
} SCLEventReturnType;
/*
typedef struct _SclWindow {
	operator =(void *ptr) {is = false}
    sclboolean isVirtual;
    void* ptr;
} SclWindow;*/

typedef void* sclwindow;
typedef void* sclimage;
typedef void* sclfont;
typedef void* scldrawctx;
typedef sclint scltouchdevice;
#define SCLTOUCHDEVICE_INVALID -1

typedef struct _SclPoint {
    sclint x, y;
}SclPoint;

typedef struct _SclSize {
    sclint width, height;
}SclSize;

typedef struct _SclRect {
    sclint left, top, right, bottom;
}SclRect;

typedef struct _SclRectangle {
    sclint x, y, width, height;
}SclRectangle;

typedef struct _SclColor {
    sclbyte r, g, b, a;
}SclColor;

#define SCL_MAKEWORD(low, high) ((sclu16)(((sclu8)(low)) | ((sclu16)((sclu8)(high))) << 8))
#define SCL_MAKELONG(low, high) ((sclu32)(((sclu16)(low)) | ((sclu32)((sclu16)(high))) << 16))
#define SCL_LOWORD(i32) ((sclu16)((i32) & 0xFFFF))
#define SCL_HIWORD(i32) ((sclu16)(((sclu32)(i32) >> 16) & 0xFFFF))
#define SCL_LOBYTE(i16) ((sclu8)((i16) & 0xFF))
#define SCL_HIBYTE(i16) ((sclu8)(((sclu16)(i16) >> 8) & 0xFF))


#endif //__SCL_TYPES_H__
