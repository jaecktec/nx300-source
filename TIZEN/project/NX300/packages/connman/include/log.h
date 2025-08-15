/*
 *
 *  Connection Manager
 *
 *  Copyright (C) 2007-2010  Intel Corporation. All rights reserved.
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License version 2 as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 */

#ifndef __CONNMAN_LOG_H
#define __CONNMAN_LOG_H

#ifdef __cplusplus
extern "C" {
#endif

#if 1 //donghyeon.kim (2013-01-30 01:08:37)
#define CONFIG_LOG_UTIL
#endif /* CONFIG_ARCH_S5C7380_BCM4325 */

#if 1 //donghyeon.kim (2013-01-30 12:50:16)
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
#endif /* CONFIG_ARCH_S5C7380_BCM4325 */

/**
 * SECTION:log
 * @title: Logging premitives
 * @short_description: Functions for logging error and debug information
 */

#ifndef CONFIG_LOG_UTIL //donghyeon.kim (2013-01-30 01:08:37)
void connman_info(const char *format, ...)
				__attribute__((format(printf, 1, 2)));
void connman_warn(const char *format, ...)
				__attribute__((format(printf, 1, 2)));
void connman_error(const char *format, ...)
				__attribute__((format(printf, 1, 2)));
void connman_debug(const char *format, ...)
				__attribute__((format(printf, 1, 2)));

#define DBUS_METHOD_ENTER(format, args...)	do { } while(0)
#define DBUS_METHOD_EXIT(format, args...)	do { } while(0)
#define DBUS_SIGNAL(format, args...)			do { } while(0)
#else
/* logutil */
#define LC_NORMAL   0
#define LC_BLACK    1
#define LC_RED      2
#define LC_GREEN    3
#define LC_YELLOW   4
#define LC_BLUE     5
#define LC_MAGENTA  6
#define LC_CYAN     7
#define LC_WHITE    8
 
#define LC_MAX      9

extern void slpcam_print_log(const char * module, const char * func, const int ln, int color, const char * format, ...);

#define CONNMAN_MID "connman"

#define connman_info(format, args...)		slpcam_print_log(CONNMAN_MID, __FUNCTION__, __LINE__, LC_NORMAL, "[%d:%s()] "format, __LINE__, __FUNCTION__, ##args)
#define connman_warn(format, args...)	slpcam_print_log(CONNMAN_MID, __FUNCTION__, __LINE__, LC_NORMAL, "[%d:%s()] "format, __LINE__, __FUNCTION__, ##args)
#define connman_error(format, args...)	slpcam_print_log(CONNMAN_MID, __FUNCTION__, __LINE__, LC_NORMAL, "[%d:%s()] "format, __LINE__, __FUNCTION__, ##args)
#define connman_debug(format, args...)	do { } while(0)

#define DBUS_METHOD_ENTER(format, args...)	slpcam_print_log(CONNMAN_MID, __FUNCTION__, __LINE__, LC_GREEN, "%s: dbus method >> %s("format")\n", CONNMAN_MID, __FUNCTION__, ##args)
#define DBUS_METHOD_EXIT(format, args...)	slpcam_print_log(CONNMAN_MID, __FUNCTION__, __LINE__, LC_GREEN, "%s: dbus method  << %s("format")\n", CONNMAN_MID, __FUNCTION__, ##args)
#define DBUS_SIGNAL(format, args...)			slpcam_print_log(CONNMAN_MID, __FUNCTION__, __LINE__, LC_YELLOW, "%s: dbus signal << %s("format")\n", CONNMAN_MID, __FUNCTION__, ##args)
#endif /* CONFIG_ARCH_S5C7380_BCM4325 */

struct connman_debug_desc {
	const char *name;
	const char *file;
#if defined TIZEN_EXT
#define CONNMAN_DEBUG_FLAG_DEFAULT (1)
#else
#define CONNMAN_DEBUG_FLAG_DEFAULT (0)
#endif
#define CONNMAN_DEBUG_FLAG_PRINT   (1 << 0)
#define CONNMAN_DEBUG_FLAG_ALIAS   (1 << 1)
	unsigned int flags;
} __attribute__((aligned(8)));

#define CONNMAN_DEBUG_DEFINE(name) \
	static struct connman_debug_desc __debug_alias_ ## name \
	__attribute__((used, section("__debug"), aligned(8))) = { \
		#name, __FILE__, CONNMAN_DEBUG_FLAG_ALIAS \
	};

/**
 * DBG:
 * @fmt: format string
 * @arg...: list of arguments
 *
 * Simple macro around connman_debug() which also include the function
 * name it is called in.
 */
#define DBG(fmt, arg...) do { \
	static struct connman_debug_desc __connman_debug_desc \
	__attribute__((used, section("__debug"), aligned(8))) = { \
		.file = __FILE__, .flags = CONNMAN_DEBUG_FLAG_DEFAULT, \
	}; \
	if (__connman_debug_desc.flags & CONNMAN_DEBUG_FLAG_PRINT) \
		connman_debug("%s:%s() " fmt, \
					__FILE__, __FUNCTION__ , ## arg); \
} while (0)

#if 0 //wonjoons.cho (2013-02-02 14:03:15)
void __connman_backtrace(void);
#endif /* CONFIG_ARCH_S5C7380_BCM4325 */ //wonjoons.cho (2013-02-02 14:03:15) 

#ifdef __cplusplus
}
#endif

#endif /* __CONNMAN_LOG_H */
