/*
 * wpa_supplicant/hostapd - Default include files
 * Copyright (c) 2005-2006, Jouni Malinen <j@w1.fi>
 *
 * This software may be distributed under the terms of the BSD license.
 * See README for more details.
 *
 * This header file is included into all C files so that commonly used header
 * files can be selected with OS specific ifdef blocks in one place instead of
 * having to have OS/C library specific selection in many files.
 */

#ifndef INCLUDES_H
#define INCLUDES_H

/* Include possible build time configuration before including anything else */
#include "build_config.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#ifndef _WIN32_WCE
#ifndef CONFIG_TI_COMPILER
#include <signal.h>
#include <sys/types.h>
#endif /* CONFIG_TI_COMPILER */
#include <errno.h>
#endif /* _WIN32_WCE */
#include <ctype.h>

#ifndef CONFIG_TI_COMPILER
#ifndef _MSC_VER
#include <unistd.h>
#endif /* _MSC_VER */
#endif /* CONFIG_TI_COMPILER */

#ifndef CONFIG_NATIVE_WINDOWS
#ifndef CONFIG_TI_COMPILER
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#ifndef __vxworks
#include <sys/uio.h>
#include <sys/time.h>
#endif /* __vxworks */
#endif /* CONFIG_TI_COMPILER */
#endif /* CONFIG_NATIVE_WINDOWS */

#ifdef CONFIG_LOG_UTIL //donghyeon.kim (2013-01-23 23:07:46)
/* Color Debug */
#define ESC_COLOR_NORMAL	"\033[m"
#define ESC_COLOR_RESET		"\033[0m"
#define ESC_COLOR_BLACK		"\033[30m"
#define ESC_COLOR_RED		"\033[31m"
#define ESC_COLOR_GREEN		"\033[32m"
#define ESC_COLOR_YELLOW	"\033[33m"
#define ESC_COLOR_BLUE		"\033[34m"
#define ESC_COLOR_MAGENTA	"\033[35m"
#define ESC_COLOR_CYAN		"\033[36m"
#define ESC_COLOR_WHITE		"\033[37m"

#define NORMAL( x )	ESC_COLOR_NORMAL x
#define BLACK( x )		ESC_COLOR_BLACK  x ESC_COLOR_NORMAL
#define MAGENTA( x )	ESC_COLOR_MAGENTA x ESC_COLOR_NORMAL
#define RED( x )		ESC_COLOR_RED    x ESC_COLOR_NORMAL
#define YELLOW( x )	ESC_COLOR_YELLOW x ESC_COLOR_NORMAL
#define GREEN( x )		ESC_COLOR_GREEN  x ESC_COLOR_NORMAL
#define BLUE( x )		ESC_COLOR_BLUE   x ESC_COLOR_NORMAL
#define CYAN( x )		ESC_COLOR_CYAN   x ESC_COLOR_NORMAL
#define WHITE( x )		ESC_COLOR_WHITE  x ESC_COLOR_NORMAL

#include <log.h>

#ifndef __LOGUTIL_MODULE_NAME__
#define __LOGUTIL_MODULE_NAME__		"wpa_supplicant"
#endif /* !__LOGUTIL_MODULE_NAME__ */

#ifdef __TERMINAL_DISPLAY__
#define printf(fmt, args...)	slpcam_print_info(__LOGUTIL_MODULE_NAME__, __FUNCTION__, __LINE__, LC_NORMAL, fmt, ##args)
#else
#define printf(fmt, args...)	slpcam_print_log(__LOGUTIL_MODULE_NAME__, __FUNCTION__, __LINE__, LC_NORMAL, fmt, ##args)
#endif /* __TERMINAL_DISPLAY__ */

#define DBUS_METHOD_ENTER(format, args...)	slpcam_print_log(__LOGUTIL_MODULE_NAME__, __FUNCTION__, __LINE__, LC_GREEN, "%s: dbus method >> %s("format")\n", __LOGUTIL_MODULE_NAME__, __FUNCTION__, ##args)
#define DBUS_METHOD_EXIT(format, args...)	slpcam_print_log(__LOGUTIL_MODULE_NAME__, __FUNCTION__, __LINE__, LC_GREEN, "%s: dbus method  << %s("format")\n", __LOGUTIL_MODULE_NAME__, __FUNCTION__, ##args)
#define DBUS_SIGNAL(format, args...)			slpcam_print_log(__LOGUTIL_MODULE_NAME__, __FUNCTION__, __LINE__, LC_YELLOW, "%s: dbus signal << %s("format")\n", __LOGUTIL_MODULE_NAME__, __FUNCTION__, ##args)
#define DBUS_PROPERTY(format, args...)		slpcam_print_log(__LOGUTIL_MODULE_NAME__, __FUNCTION__, __LINE__, LC_NORMAL, "%s: dbus property >> %s("format")\n", __LOGUTIL_MODULE_NAME__, __FUNCTION__, ##args)
#define DRIVER_INTF_ENTER(format, args...)	slpcam_print_log(__LOGUTIL_MODULE_NAME__, __FUNCTION__, __LINE__, LC_MAGENTA, "%s: driver intf >> %s("format")\n", "nl80211", __FUNCTION__, ##args)
#define DRIVER_INTF_EXIT(format, args...)	slpcam_print_log(__LOGUTIL_MODULE_NAME__, __FUNCTION__, __LINE__, LC_MAGENTA, "%s: driver intf  << %s("format")\n", "nl80211", __FUNCTION__, ##args)
#else
#define DBUS_METHOD_ENTER(format, args...)	do { } while(0)
#define DBUS_METHOD_EXIT(format, args...)	do { } while(0)
#define DBUS_SIGNAL(format, args...)			do { } while(0)
#define DBUS_PROPERTY(format, args...)		do { } while(0)
#define DRIVER_INTF_ENTER(format, args...)	do { } while(0)
#define DRIVER_INTF_EXIT(format, args...)	do { } while(0)
#endif /* CONFIG_ARCH_S5C7380_BCM4325 */

#endif /* INCLUDES_H */
