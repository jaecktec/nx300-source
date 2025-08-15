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
* Copyright (C) 2006 Samsung Elec
* All Rights Reserved.
*/

/*! @file		scan_video.h
*	@brief		Header file of generic video import handler
*	@version	1.0
*	@date		04/2005
*/

#ifndef SCAN_VIDEO_H
#define SCAN_VIDEO_H

/**
	db_add_video:
	add a generic video file to the database
*/
void db_add_video(char *strFileName,int bIsCompilation);

/* special case for vdr files */
void db_add_vdr(char *strFileName,int bIsCompilation);

#if 0
/* special case for DVDs files */
void db_add_ifo(char *strFileName,int bIsCompilation);
#endif 

#endif

