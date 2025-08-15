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

/*! @file		scan_exif.h
*	@brief		Header file of simple EXIF parser
*	@version	1.0
*	@date		04/2004
*/

#ifndef SCAN_EXIF_H
#define SCAN_EXIF_H

#include "upnp_compatibility_layer.h"

// due to lack of info stored in Exif Headers use this simple API now
// christian 3/18/2004
/**
	exif_get_metadata:
	- parse a JPEG file with an EXIF header and return the required information
	@param IN strFname:			the full qualified filename of the JPEG file
	@param OUT pSize:			size of the JPEG in bytes
	@param OUT pWidth:			the witdth of the JPEG in pixel
	@param OUT pHeight:			the height of the JPEG in pixel
	@param OUT pThumbOffset:	offset of the thumbnail in the file - 0 if none
	@param OUT pThumblen:		length of thumbnail data
	@param OUT pThumbWidth:		width of thumbnail, 0 if unknown
	@param OUT pThumbHeight:	height of thumbnail, 0 if unknown
	@param OUT strDate:			the date when the picture was taken / preallocated 11 bytes
	@param OUT pModificationTime: last time the file was modified
	@param OUT pstrDescription: description field
*/
boolean exif_get_metadata(IN char *strFname,
					   OUT longlong *pSize,	//modified by Cui
					   OUT int *pWidth,
					   OUT int *pHeight,
					   OUT int *pThumbOffset,
					   OUT int *pThumblen,
					   OUT int *pThumbWidth,
					   OUT int *pThumbHeight,
					   OUT int *pOrientation,
					   OUT char **strDate,
					   OUT long *pModificationTime,
					   OUT char **pDescription
					   );
#endif

