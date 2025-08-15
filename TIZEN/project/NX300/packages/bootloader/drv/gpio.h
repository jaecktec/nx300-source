///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) Samsung Electronics Co., LTD., All Rights Reserved.
//!@file			drv/gpio.h
//!@brief			utility function for gpio
//!@note			utility function for gpio<br>
//!					F/W, H/W, ... etc.
//!@author			Jeon, seungchul
//!@date			Modification<br>
//					2012/10/09	First Draft.<br>
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __GPIO_H__
#define __GPIO_H__

#include <bsp/typedef.h>
#include <drv/boot/dev_init.h>

extern unsigned short gpio_reg[];

#define DRIME4_GPIO_NR			8
#define DRIME4_GPIO_GROUP_NR	28

#define DRIME4_GPIO0(nr)	(nr)
#define DRIME4_GPIO1(nr)	(DRIME4_GPIO_NR + (nr))
#define DRIME4_GPIO2(nr)	(DRIME4_GPIO_NR * 2 + (nr))
#define DRIME4_GPIO3(nr)	(DRIME4_GPIO_NR * 3 + (nr))
#define DRIME4_GPIO4(nr)	(DRIME4_GPIO_NR * 4 + (nr))
#define DRIME4_GPIO5(nr)	(DRIME4_GPIO_NR * 5 + (nr))
#define DRIME4_GPIO6(nr)	(DRIME4_GPIO_NR * 6 + (nr))
#define DRIME4_GPIO7(nr)	(DRIME4_GPIO_NR * 7 + (nr))
#define DRIME4_GPIO8(nr)	(DRIME4_GPIO_NR * 8 + (nr))
#define DRIME4_GPIO9(nr)	(DRIME4_GPIO_NR * 9 + (nr))
#define DRIME4_GPIO10(nr)	(DRIME4_GPIO_NR * 10 + (nr))
#define DRIME4_GPIO11(nr)	(DRIME4_GPIO_NR * 11 + (nr))
#define DRIME4_GPIO12(nr)	(DRIME4_GPIO_NR * 12 + (nr))
#define DRIME4_GPIO13(nr)	(DRIME4_GPIO_NR * 13 + (nr))
#define DRIME4_GPIO14(nr)	(DRIME4_GPIO_NR * 14 + (nr))
#define DRIME4_GPIO15(nr)	(DRIME4_GPIO_NR * 15 + (nr))
#define DRIME4_GPIO16(nr)	(DRIME4_GPIO_NR * 16 + (nr))
#define DRIME4_GPIO17(nr)	(DRIME4_GPIO_NR * 17 + (nr))
#define DRIME4_GPIO18(nr)	(DRIME4_GPIO_NR * 18 + (nr))
#define DRIME4_GPIO19(nr)	(DRIME4_GPIO_NR * 19 + (nr))
#define DRIME4_GPIO20(nr)	(DRIME4_GPIO_NR * 20 + (nr))
#define DRIME4_GPIO21(nr)	(DRIME4_GPIO_NR * 21 + (nr))
#define DRIME4_GPIO22(nr)	(DRIME4_GPIO_NR * 22 + (nr))
#define DRIME4_GPIO23(nr)	(DRIME4_GPIO_NR * 23 + (nr))
#define DRIME4_GPIO24(nr)	(DRIME4_GPIO_NR * 24 + (nr))
#define DRIME4_GPIO25(nr)	(DRIME4_GPIO_NR * 25 + (nr))
#define DRIME4_GPIO26(nr)	(DRIME4_GPIO_NR * 26 + (nr))
#define DRIME4_GPIO27(nr)	(DRIME4_GPIO_NR * 27 + (nr))

#define DRIME4_PIN_NUM(gpio_num)	(gpio_reg[gpio_num] + 1)

extern void drime4_gpio_init(void);
extern void drime4_gpio_irq_type(unsigned int gpio_num, unsigned int trigger);
extern void drime4_gpio_irq_disable(unsigned int gpio_num);
extern void drime4_gpio_direction_input(unsigned int gpio_num);
extern void drime4_gpio_direction_output(unsigned int gpio_num, int value);
extern void drime4_gpio_set_value(unsigned int gpio_num, int value);

#endif // __GPIO_H__

