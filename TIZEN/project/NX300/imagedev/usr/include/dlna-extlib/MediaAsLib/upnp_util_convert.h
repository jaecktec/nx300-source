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

/*! @file		upnp_util_convert.h
*	@brief		Header file of util funtions for conversions
*	@version	1.0
*	@date		04/2006
*/

#ifndef UPNP_UTIL_CONVERT_H
#define UPNP_UTIL_CONVERT_H


#ifndef PATH_DELIMITER

#ifdef TV_WIN32
#define PATH_DELIMITER '\\'
#endif

#ifdef TV_WINCE
#define PATH_DELIMITER '\\'
#endif

#ifdef TV_UNIX
#define PATH_DELIMITER '/'
#endif

#endif

char *upnp_util_convert_enhanced_ascii_to_utf8(char *strIn);

char *upnp_build_title_from_filename(char *strFilename);

// useful functions for CGI and plugins
char *get_cgi_param(char *query_string, char *param);
char *make_cache_path(char *cache, char *source);
#endif

