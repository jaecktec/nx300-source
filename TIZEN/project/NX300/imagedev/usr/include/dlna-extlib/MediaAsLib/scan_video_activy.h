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

/*! @file		scan_video_activy.h
*	@brief		Header file of video handler for Fujitsu/Siemens Activy box
*	@version	1.0
*	@date		02/2006
*/

#ifndef SCAN_VIDEO_ACTIVY_H
#define SCAN_VIDEO_ACTIVY_H

#define ACTIVY_RECORDING_NAME "Recover.xml"
#define ACTIVY_RECORDING_VIDEO "Rec_0.mpg"


int db_file_is_in_activy_folder(char *strFileName);


/* special case for fujitsu/siemens activy recorded files */
void db_add_activy_recording(char *strFileName,int bIsCompilation);

#endif

