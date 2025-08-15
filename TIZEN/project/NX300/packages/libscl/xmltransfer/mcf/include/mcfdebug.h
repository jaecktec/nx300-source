/*
 * Copyright 2012-2013 Samsung Electronics Co., Ltd.
 *
 * Licensed under the Flora License, Version 1.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://floralicense.org/license/
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef __MCF_DEBUG_H__
#define __MCF_DEBUG_H__

#include <stdlib.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

#if 0
#define MCF_DEBUG_ON
    /* Definition for debug message trace */
#define mcfdebugc(m_code)						"\x1b[" # m_code
#define mcfdebug_sync()							(void)fflush(stdout)
#define mcfdebug_puts(m_code)					(void)fputs(m_code,stdout)
#define mcfdebug_clear_screen()					mcfdebug_puts(mcfdebugc(H) mcfdebugc(J))
#define mcfdebug_move(m_x,m_y)					mcfdebug_puts(mcfdebugc(m_y;m_x ## H))
#define mcfdebug_move_x(m_y)					mcfdebug_puts(mcfdebugc(;m_y ## H))
#define mcfdebug_move_y(m_y)					mcfdebug_puts(mcfdebugc(m_y ## d))
#define mcfdebug_puts_xy(m_x,m_y,m_message)	mcfdebug_puts(mcfdebugc(m_y;m_x ## H) m_message)
#define mc_normal		mcfdebugc(0m)
#define mc_black		mcfdebugc(1;30m)
#define mc_red			mcfdebugc(1;31m)
#define mc_green		mcfdebugc(1;32m)
#define mc_yellow		mcfdebugc(1;33m)
#define mc_blue			mcfdebugc(1;34m)
#define mc_magenta		mcfdebugc(1;35m)
#define mc_cyan		mcfdebugc(1;36m)
#define mc_white		mcfdebugc(1;37m)

#define MEASURE_START	0
#define MEASURE_END	1

    /* assert macro */
#define mcf_assert(_e) \
	if(!(_e)) printf(mc_red "mcf assert!(%s) failed at file :%s, line %04d, func: %s" mc_normal "\n", #_e, __FILE__, __LINE__, __FUNCTION__);

#define mcf_assert_return(_e) \
	if(!(_e)) { printf(mc_red "mcf assert!(%s) failed at file :%s, line %04d, func: %s" mc_normal "\n", #_e, __FILE__, __LINE__, __FUNCTION__); \
       return;}

#define mcf_assert_return_false(_e) \
	if(!(_e)) {printf(mc_red "mcf assert!(%s) failed at file :%s, line %04d, func: %s" mc_normal "\n", #_e, __FILE__, __LINE__, __FUNCTION__); \
       return 0;}

#define mcf_assert_return_null mcf_assert_return_false

    /* Measure elapased time */
    float
    MCF_DEBUG_TIME(const char* fileStr, int line, const char* str);

    /* Measure elapased time */
    float
    MCF_DEBUG_ELAPASED_TIME(const char* fileStr, int line, const char* str, int type);

#define MCF_DEBUG_ELAPASED_TIME_START() MCF_DEBUG_ELAPASED_TIME(__FILE__, __LINE__, __FUNCTION__, MEASURE_START);

#define MCF_DEBUG_ELAPASED_TIME_END() MCF_DEBUG_ELAPASED_TIME(__FILE__, __LINE__, __FUNCTION__, MEASURE_END);

//#define MCF_DEBUG() MCF_DEBUG_TIME(__FILE__, __LINE__, __FUNCTION__ );
#define MCF_DEBUG() NULL;

#define MCF_DEBUG_START() \
    static struct timeval t0;\
    static struct timeval t1;\
    gettimeofday(&t0, NULL);\
    printf("[%-20.20s][%04d][" mc_blue "%s" mc_normal "]\n", __FILE__, __LINE__, __FUNCTION__);

#define MCF_DEBUG_END() \
    gettimeofday(&t1, NULL);\
    float etime;\
    etime = ((t1.tv_sec * 1000000 + t1.tv_usec) - (t0.tv_sec * 1000000 + t0.tv_usec))/1000000.0;\
    printf("[%-20.20s][%04d][%s] E: " mc_green "%f" mc_normal " (S:%u) \n", __FILE__, __LINE__, __FUNCTION__, etime, (t0.tv_sec * 1000000 + t0.tv_usec) );

#define IO_TEST

#else
#define MCF_DEBUG_ELAPASED_TIME_START()
#define MCF_DEBUG_ELAPASED_TIME_END()
#define MCF_DEBUG()
#define MCF_DEBUG_START()
#define MCF_DEBUG_END()
//#define IO_TEST

#define mcf_assert(_e)
#define mcf_assert_return(_e)
#define mcf_assert_return_false(_e)
#define mcf_assert_return_null mcf_assert_return_false

#endif

#define mcf_check_arrindex(idx, arrsize) ((idx >= 0) && (idx < arrsize))

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif	/* __MCF_DEBUG_H__ */
