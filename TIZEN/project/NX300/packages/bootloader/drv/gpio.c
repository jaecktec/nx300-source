///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) Samsung Electronics Co., LTD., All Rights Reserved.
//!@file			drv/gpio.c
//!@brief			utility function for gpio
//!@note			utility function for gpio<br>
//!					F/W, H/W, ... etc.
//!@author			Jeon, seungchul
//!@date			Modification<br>
//					2012/10/09	First Draft.<br>
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <bsp/BoardConfig.h>
#include "gpio.h"
#include "version_information.h"

unsigned short gpio_reg[] =
{
	  0,   1,   2,   3,   4,   5,   6,   7,   8,   9, 
	 10,  11,  12,  13,  14,  15,  16,  17,  18,  19,
	 20,  21,  22,  23,  24,  25,  26,  27,  28,  29,
	 30,  31,  32,  33,  34,  35,  36,  37,  38,  39,
	 40,  41,  42,  43,  44,  45,  46,  47,  48,  49,
	 50,  51,  52,  53,  54,  55,  56,  57,  58,  59,
	 60,  61,  62,  63,  64,  65,  66,  67,  68,  69,
	 70,  71,  72,  73,  74,  75,  86,  87,  88,  89,
	 90,  91,  92,  93,  98, 105, 106, 107, 108, 109,
	110, 111, 112, 113, 114, 115, 116, 117, 118, 119,
	120, 121, 122, 123, 124, 125, 126, 127, 128, 129,
	130, 131, 132, 133, 134, 135, 136, 137, 138, 139,
	140, 141, 142, 143, 144, 145, 146, 147, 148, 149,
	                         185, 186, 187, 188, 189, 
	190, 191, 192, 193, 194, 195, 196, 197, 198, 199,
	200, 201, 202, 203, 204, 205, 206, 207, 208, 209,
	210, 211, 212, 213, 214, 215, 216, 217, 218, 219,
	220, 221, 222, 223, 224, 225, 226, 227, 228, 229,
	230, 231, 232, 233, 234, 235, 236, 237, 238, 239,
	240, 241, 242, 243, 244, 245, 246, 247, 248, 249,
	250, 251, 252, 253, 254, 255, 256, 257, 258, 259,
	260, 261, 262, 263, 264, 265, 266, 267, 268, 269,
	270, 271, 272, 273, 274, 275, 276, 277, 278 
};


#define GPIODIR 0x400
#define GPIOIBE 0x408
#define GPIOIE  0x410

#define PL061_GPIO_NR	8
#define DRIME4_GPIO_GROUP_NR	28

static int pl061_direction_input(void __iomem *base, unsigned offset)
{
	unsigned char gpiodir;

	if (offset >= PL061_GPIO_NR) {
		printf("Wrong offset value of gpio: %d\n", offset);
		return 1;
	}

	gpiodir = readb(base + GPIODIR);
	gpiodir &= ~(1 << offset);
	writeb(gpiodir, base + GPIODIR);

	return 0;
}

static int pl061_direction_output(void __iomem *base, unsigned offset,
		int value)
{
	unsigned char gpiodir;

	writeb(!!value << offset, base + (1 << (offset + 2)));
	gpiodir = readb(base + GPIODIR);
	gpiodir |= 1 << offset;
	writeb(gpiodir, base + GPIODIR);

	/*
	 * gpio value is set again, because pl061 doesn't allow to set value of
	 * a gpio pin before configuring it in OUT mode.
	 */
	writeb(!!value << offset, base + (1 << (offset + 2)));

	return 0;
}

static void pl061_set_value(void __iomem *base, unsigned offset, int value)
{
	writeb(!!value << offset, base + (1 << (offset + 2)));
}

static void pl061_irq_disable(void __iomem *base, unsigned offset)
{
	u8 gpioie;

	gpioie = readb(base + GPIOIE);
	gpioie &= ~(1 << offset);
	writeb(gpioie, base + GPIOIE);
}

static void pl061_irq_type(void __iomem *base, unsigned offset, unsigned trigger)
{
	u8 gpioibe;

	gpioibe = readb(base + GPIOIBE);
	if ((trigger & IRQ_TYPE_EDGE_BOTH) == IRQ_TYPE_EDGE_BOTH)
		gpioibe |= 1 << offset;
	writeb(gpioibe, base + GPIOIBE);
}

void drime4_gpio_init(void)
{
	int i, j;
	void __iomem *base;

	printf("gpio init\n");

	for (j = 0; j < DRIME4_GPIO_GROUP_NR; j++) {
		base = (void __iomem *)DRIME4_PA_GPIO_BASE(j);
		writeb(0, base + GPIOIE); /* disable irqs */
		for (i = 0; i < PL061_GPIO_NR; i++) {

			#ifdef CONFIG_PROJECT_NX2000
			if(j == 7 && i >= 6)
				continue;
			#endif

			#ifdef CONFIG_SCORE_TEST
			if ((j == 23 && i == 2) || (j == 24 && i == 0))
				continue;
			#endif

			// Set SW Debug Port Output
			#ifdef CONFIG_PROJECT_NX2000
			if(GetBoardVersion() == eBdVer_PV1 || GetBoardVersion() == eBdVer_PV1B)
			{
				if(j == 24 && i == 4)
					continue;
			}
			else
			{
				if((j == 12 && i == 4) || (j == 24 && i == 4))
					continue;
			}
			
			#else
			if((j == 12 && i == 4) || (j == 24 && i == 4))
				continue;
			#endif
			// Led port
			if((j == 24 && i == 1) || (j == 24 && i == 2) || (j == 25 && i == 5) || (j == 0 && i == 7) || (j == 1 && i == 1) || (j == 23 && i == 3))
				continue;
			
			pl061_direction_input(base, i);
		}
	}
}

void drime4_gpio_irq_type(unsigned int gpio_num, unsigned int trigger)
{
	void __iomem *base;

	unsigned int chip   = gpio_num >> 3;
	unsigned int offset = gpio_num & 0x7;
	base = (void __iomem *)DRIME4_PA_GPIO_BASE(chip);
	pl061_irq_type(base, offset, trigger);
}

void drime4_gpio_irq_disable(unsigned int gpio_num)
{
	void __iomem *base;

	unsigned int chip   = gpio_num >> 3;
	unsigned int offset = gpio_num & 0x7;
	base = (void __iomem *)DRIME4_PA_GPIO_BASE(chip);
	pl061_irq_disable(base, offset);
}

void drime4_gpio_direction_input(unsigned int gpio_num)
{
	void __iomem *base;

	unsigned int chip   = gpio_num >> 3;
	unsigned int offset = gpio_num & 0x7;
	base = (void __iomem *)DRIME4_PA_GPIO_BASE(chip);
	pl061_direction_input(base, offset);
}

void drime4_gpio_direction_output(unsigned int gpio_num, int value)
{
	void __iomem *base;

	unsigned int chip   = gpio_num >> 3;
	unsigned int offset = gpio_num & 0x7;
	base = (void __iomem *)DRIME4_PA_GPIO_BASE(chip);
	pl061_direction_output(base, offset, value);
}

void drime4_gpio_set_value(unsigned int gpio_num, int value)
{
	void __iomem *base;

	unsigned int chip   = gpio_num >> 3;
	unsigned int offset = gpio_num & 0x7;
	base = (void __iomem *)DRIME4_PA_GPIO_BASE(chip);
	pl061_set_value(base, offset, value);
}



