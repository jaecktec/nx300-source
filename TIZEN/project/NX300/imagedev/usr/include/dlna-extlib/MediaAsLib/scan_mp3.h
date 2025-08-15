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

/*! @file		scan_mp3.h
*	@brief		Header file of full MP3 ID3 parser
*	@version	1.0
*	@date		04/2004
*/

#ifndef SCAN_MP3_H
#define SCAN_MP3_H

// edward 2012.08.06 temporary definement
#define _EXCAM

#ifndef _EXCAM

char *mp3_getGenre(int nIndex);

boolean mp3_get_metadata(IN char *strFileName,
                      OUT char **pStrTitle,
                      OUT char **pStrArtist,
					  OUT char **pStrAlbumArtist,
                      OUT char **pStrAlbum,
                      OUT char **pStrGenre,
                      OUT char **pStrComposer,
                      OUT char **pStrDate,
                      OUT char **pStrDuration,
                      OUT int *pTrack,
                      OUT longlong *pSize,
                      OUT int *pAlbumArtOffset,
                      OUT int *pAlbumArtLength,
					  OUT int *pPartOfCompilation,
					  OUT long *pModificationTime,
					  OUT int *pBitrate,
					  OUT int *pChannels,
					  OUT int *pFrequency
					  );

void db_add_mp3(char *strFileName,int bIsCompilation);

#endif

#endif
