/******************************************************************************/
/**
* <B><I>
* Copyright 2010 by Samsung Electronics, Inc.<br>
* 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyungki-Do, Korea. All rights reserved.<br>
* <br>This software is the confidential and proprietary information of Samsung Electronics, Inc.
*  ("Confidential Information").<br>
* You shall not disclose such Confidential Information and shall use it only in
* accordance with the terms of the license agreement you entered into with Samsung.
* <br><br></I></B>
*
* @file		log.h
* @brief	log utility
*
* @author	Jeon, Seungchul
* @date		2012. 8. 1.
* @history
*   - 2012. 8. 1. sc.jun
* 	  - Create first version
*******************************************************************************/

#ifndef __LOG_H__
#define __LOG_H__


#ifdef __cplusplus
extern "C"
{
#endif

#define LC_NORMAL	0
#define LC_BLACK	1
#define LC_RED		2
#define LC_GREEN	3
#define LC_YELLOW	4
#define LC_BLUE		5
#define LC_MAGENTA	6
#define LC_CYAN		7
#define LC_WHITE	8

#define LC_MAX		9

/**
 *
 * This macro function can print out log message to console and DLOG buffer also.
 * In addition, You can control ON and OFF of print out to console with environ variables.
 * The environ variable can be DEBUG_module.
 *
 * module 	the module name as c string type
 *		    This module name's length should be under 10
 * color  	0 : no color
 *			otherwise : defined as above color definitions
 *
 */
#define PRINT_LOG(module, color, fmt, arg...) 	slpcam_print_log(module, __FUNCTION__, __LINE__, color, fmt, ##arg)
#define PRINT_INFO(module, color, fmt, arg...) 	slpcam_print_info(module, __FUNCTION__, __LINE__, color, fmt, ##arg)
#define PRINT_ERROR(module, fmt, arg...) 		slpcam_print_error(module, __FUNCTION__, __LINE__, fmt, ##arg)

#define Assert(a,b) { if(!(a)) \
						{ \
							print_backtrace(); \
							assert( a && b ); \
						} \
					} 

extern void slpcam_print_log(const char * module, const char * func, const int ln, int color, const char * format, ...);
extern void slpcam_print_info(const char * module, const char * func, const int ln, int color, const char * format, ...);
extern void slpcam_print_error(const char * module, const char * func, const int ln, const char * format, ...);

extern void slpcam_debug_log(const char * module, int color, const char * format, ...);
extern void slpcam_debug_info(const char * module, int color, const char * format, ...);
extern void slpcam_debug_error(const char * module, const char * format, ...);

extern void enable_slpcam_print(int enable);
extern int get_slpcam_print(void);

extern void print_backtrace(void);

/**
 * enable module's debug message
 * module_name can be 
 *   - CAP, IQ, LENS
 *
 */
extern void enable_debug_module(const char * module_name, int b_enable);
extern void enable_debug_module_all(int b_enable);
extern void show_debug_module_status();

#ifdef __cplusplus
}
#endif

#endif // __LOG_H__

