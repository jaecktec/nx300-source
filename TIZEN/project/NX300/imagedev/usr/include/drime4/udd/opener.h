/**
 * @file opener.h
 * @brief DRIMe4 opener interface device driver header file
 * @author Wooram Son <wooram.son@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_OPENER_H__
#define __U_OPENER_H__

#include "opener_type.h"

#ifdef __cplusplus
extern "C" {
#endif

int opener_get_open_cnt(enum kdd_devices dev);
int opener_reset_open_cnt(enum kdd_devices dev);
int opener_print_open_pid_list(enum kdd_devices dev);

#ifdef __cplusplus
}
#endif

#endif /* __U_OPENER_H__ */
