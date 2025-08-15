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

/*! @file		scan_generic.h
*	@brief		Header file of geenric file handler
*	@version	1.2
*	@date		02/2007
*/

#ifndef SCAN_GENERIC_H
#define SCAN_GENERIC_H

#include "upnp_compatibility_layer.h"
#include "upnp_db_external_object.h"

DBCreateObject *db_add_albumart(char *strFileName,DBCreateObject *pObject);

void db_check_albumart_file(char **strFilename,long *pOffset,long *pLength);

#endif  // SCAN_GENERIC_H

