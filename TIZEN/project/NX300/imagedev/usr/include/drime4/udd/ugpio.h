/**
 * @file ugpio.h
 * @brief DRIMe4 high speed spi interface device driver header file
 * @author kyuchun han <kyuchun.han@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_GPIO_UDD_H__
#define __U_GPIO_UDD_H__

#include "gpio_type.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ugpio_data *gpio_open(unsigned int group);
void gpio_close(struct ugpio_data *data);

void gpio_init(struct ugpio_data *data, unsigned int pin_num);
void gpio_port_set(struct ugpio_data *data, unsigned int pin_num, enum dir_type val);
void gpio_data_set(struct ugpio_data *data, unsigned int pin_num, enum data_type val);
unsigned int gpio_data_get(struct ugpio_data *data, unsigned int pin_num);
void gpio_int_req(struct ugpio_data *data, unsigned int pin_num);
void gpio_int_type_set(struct ugpio_data *data, unsigned int pin_num, enum trigger_lvl val);
void gpio_int_set(struct ugpio_data *data, unsigned int pin_num, enum int_set val);
void gpio_set_pad(struct ugpio_data *data,  unsigned int pin_num);
void gpio_free_pad(struct ugpio_data *data, unsigned int pin_num);
int gpio_wait_irq(struct ugpio_data *data, int waittime);

/*speed test*/
void test_data_high_set(struct ugpio_data *data);
void test_data_low_set(struct ugpio_data *data);


#ifdef __cplusplus
}
#endif

#endif /* __U_GPIO_UDD_H__ */
