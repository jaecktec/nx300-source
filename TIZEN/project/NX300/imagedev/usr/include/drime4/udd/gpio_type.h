/**
 * @file d4_spi_config.h
 * @brief DRIMe4 spi Structure&Enumeration Define
 * @author kyuchun han <kyuchun.han@samsung.com>
 * 2010 Samsung Electronics
 */
#ifndef _U_GPIO_TYPE_H
#define _U_GPIO_TYPE_H


enum data_type {
    GPIO_LOW,
    GPIO_HIGH
};

enum dir_type {
    GPIO_INPUT,
    GPIO_OUTPUT
};

enum trigger_lvl {
	GPIO_RISING_TRG = 1,
	GPIO_FALLING_TRG = 2,
	GPIO_BOTH_TRG = 3,
};

enum int_set {
	GPIO_INT_ENABLE,
	GPIO_INT_DISABLE
};

struct ugpio_data {
	int fd;
	unsigned int group;
	unsigned int vaddr;
	unsigned int ipsize;
	void *irq_event;
};

#endif /* _U_GPIO_TYPE_H */
