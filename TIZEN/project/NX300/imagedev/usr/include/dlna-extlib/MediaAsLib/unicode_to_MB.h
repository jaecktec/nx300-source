/**
* This program is subject to copyright protection in
* accordance with the applicable law. It must not, except
* where allowed by law, by any means or in any form be
* reproduced, distributed or lent. Moreover, no part
* of the program may be used, viewed, printed, disassembled
* or otherwise interfered with in any form, except where
* allowed by law, without the express written consent
* of the copyright holder.
*
* Copyright (C) 2004 Samsung Elec
* All Rights Reserved.
*/

/*! @file		unicode_to_MB.h
*	@brief		Converting unicode to multibyte
*	@version	1.0
*	@date		23/07/2009
*/
#if defined(TV_UNIX) || defined(_VXWORKS)

#ifndef UNICODE_MB_H
#define UNICODE_MB_H

#ifdef __cplusplus
extern "C" {
#endif

char* UnicodeToMultiByte(unsigned short* src, int srcLength) ;
char* convert_MB_to_UTF8( char* strTcharString, int ilen  ) ;

#ifdef __cplusplus
	}
#endif

#endif
#endif

