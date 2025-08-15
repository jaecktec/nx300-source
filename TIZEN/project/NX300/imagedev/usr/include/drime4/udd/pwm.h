/**
 * @file spi.h
 * @brief DRIMe4 high speed spi interface device driver header file
 * @author kyuchun han <kyuchun.han@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_PWM_H__
#define __U_PWM_H__

#include "pwm_type.h"

#ifdef __cplusplus
extern "C" {
#endif

struct pwm_ch_data *pwm_open(enum pwm_ch ch);
void pwm_close(struct pwm_ch_data *pwm_data);
void pwm_config(struct pwm_ch_data *pwm_data, struct pwm_conf_info *pwm_info);
void pwm_enable(struct pwm_ch_data *pwm_data);
void pwm_disable(struct pwm_ch_data *pwm_data);
void pwm_int_enable(struct pwm_ch_data *pwm_data, enum pwm_int_enable_type int_type);
void pwm_int_disable(struct pwm_ch_data *pwm_data);
void pwm_irq_set(struct pwm_ch_data *pwm_data);

void pwm_output_set(struct pwm_ch_data *pwm_data, enum pwm_output_set out_val);
void pwm_pad_set(struct pwm_ch_data *pwm_data, enum pwm_pad_set type);

void pwm_extinput_set(struct pwm_ch_data *pwm_data, enum pwm_extint input_num);
int pwm_wait_irq(struct pwm_ch_data *pwm_data, int waittime);

#ifdef __cplusplus
}
#endif

#endif /* __U_PWM_H__ */
