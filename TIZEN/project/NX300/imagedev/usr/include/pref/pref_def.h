/*
 *  prefman
 *
 * Copyright (c) 2000 - 2012 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: Hyeog Man Kwon <hman.kwon@samsung.com>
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

#ifndef __PREF_DEF_H__
#define __PREF_DEF_H__

#include <stddef.h>

#ifndef __ASM__

typedef unsigned char  	    u8;	/**< UNSIGNED 8-bit data type */
typedef unsigned short 	   u16; /**< UNSIGNED 16-bit data type */
typedef unsigned int   	   u32;	/**< UNSIGNED 32-bit data type */
typedef unsigned long long u64; /**< UNSIGNED 64-bit data type */
typedef signed char         s8;	/**< SIGNED 8-bit data type */
typedef signed short       s16;	/**< SIGNED 16-bit data type */
typedef signed int         s32;	/**< SIGNED 32-bit data type */

#ifndef _BSDTYPES_DEFINED
typedef unsigned char	u_char;
typedef unsigned short	u_short;
typedef unsigned int	u_int;
typedef unsigned long	u_long;
#define _BSDTYPES_DEFINED
#define UINT_ALREADY
#endif


#if defined(__GNUC__)
/* GNU Compiler Setting */
#ifndef __ATTRIB_PACK__
#define __ATTRIB_PACK__  __attribute__ ((packed))
#endif
#ifndef __ARMCC_PACK__
#define __ARMCC_PACK__
#endif
#ifndef __GNU_ALIGN
#define __GNU_ALIGN(x)	__attribute__ ((aligned(x)))
#endif
#ifndef __ARMCC_ALIGN
#define __ARMCC_ALIGN(x)
#endif
#ifndef __ATTRIB_WEAK__
#define __ATTRIB_WEAK__	__attribute__((weak))
#endif
#ifndef __ARMCC_WEAK__
#define __ARMCC_WEAK__
#endif
#else
/* Unknown compiler */
#ifndef __ATTRIB_PACK__
#define __ATTRIB_PACK__
#endif
#ifndef __ARMCC_PACK__
#define __ARMCC_PACK__
#endif
#ifndef __GNU_ALIGN
#define __GNU_ALIGN(x)
#endif
#ifndef __ARMCC_ALIGN
#define __ARMCC_ALIGN(x)
#endif
#ifndef __ATTRIB_WEAK__
#define __ATTRIB_WEAK__
#endif
#ifndef __ARMCC_WEAK__
#define __ARMCC_WEAK__
#endif
#endif

#ifdef  __cplusplus
#ifndef __BEGIN_C_PROTO__
#define __BEGIN_C_PROTO__ extern "C" {
#endif
#ifndef __END_C_PROTO__
#define __END_C_PROTO__ }
#endif
#else
#ifndef __BEGIN_C_PROTO__
#define __BEGIN_C_PROTO__
#endif
#ifndef __END_C_PROTO__
#define __END_C_PROTO__
#endif
#endif

#endif  /* !__ASM__ */

#define MAX_PREF_NAME 80

typedef struct pref_info_s 
{
	u8 name[MAX_PREF_NAME];
	u32 offset;
	u32 size;
} pref_info_t;


#define PREF_OFFSET(st, item)  offsetof(st, item) //(u32)((s8*)&(((st*)0)->item-(s8*)0))
#define PREF_SIZE(st, item)    sizeof(((st*)0)->item)
#define PREF_NAME(item)	       (#item)


typedef struct pref_header_s {
	u32 magic;
	u32 crc;
} __ATTRIB_PACK__ pref_header_t;


#endif
