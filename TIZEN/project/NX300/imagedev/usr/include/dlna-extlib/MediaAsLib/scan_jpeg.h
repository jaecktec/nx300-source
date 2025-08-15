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

/*! @file		scan_jpeg.h
*	@brief		Header file of jpeg import handler
*	@version	1.0
*	@date		04/2005
*/

#ifndef SCAN_JPEG_H
#define SCAN_JPEG_H

/**
	db_add_jpg:
	add a JPEG file to the database
	return DBCreateObject
*/
void db_add_jpg(char *strFileName,int bIsCompilation);


// generic picture addition 
void db_add_picture(char *strFileName,int bIsCompilation);

#endif

