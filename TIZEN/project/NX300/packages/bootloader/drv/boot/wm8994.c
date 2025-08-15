#include "BoardConfig.h"
#include "typedef.h"
#include "delay.h"
#include "dev_init.h"
#include "i2c.h"
#include "wm8994_core.h"
#include "wm8994_pdata.h"
#include "errno.h"
#include <drv/gpio.h>

static inline unsigned short __arch_swab16(unsigned short x)
{
        __asm__ ("rev16 %0, %1" : "=r" (x) : "r" (x));
        return x;
}

static unsigned short 
be16_to_cpu(unsigned short x)
{
	return __arch_swab16(x);
}

static unsigned short 
cpu_to_be16(unsigned short x)
{
	return __arch_swab16(x);
}

static int wm8994_i2c_read_device(struct wm8994 *wm8994, unsigned short reg,
                                  int bytes, void *dest)
{
        struct i2c_client *i2c = wm8994->control_data;
        int ret;
        u16 r = cpu_to_be16(reg);

        ret = i2c_master_send(i2c, (char *)&r, 2);
        if (ret < 0)
                return ret;
        if (ret != 2)
                return -EIO;

        ret = i2c_master_recv(i2c, dest, bytes);
        if (ret < 0)
                return ret;
        if (ret != bytes)
                return -EIO;
        return 0;
}

static int wm8994_i2c_write_device(struct wm8994 *wm8994, unsigned short reg,
                                   int bytes, const void *src)
{
        struct i2c_client *i2c = wm8994->control_data;
        struct i2c_msg xfer[2];
        int ret;

        reg = cpu_to_be16(reg);

        xfer[0].addr = i2c->addr;
        xfer[0].flags = 0;
        xfer[0].len = 2;
        xfer[0].buf = (__u8 *)&reg;

        xfer[1].addr = i2c->addr;
        xfer[1].flags = I2C_M_NOSTART;
        xfer[1].len = bytes;
        xfer[1].buf = (__u8 *)src;

        ret = i2c_transfer(i2c->adapter, xfer, 2);
        if (ret < 0)
                return ret;
        if (ret != 2)
                return -EIO;

        return 0;
}

static int wm8994_read(struct wm8994 *wm8994, unsigned short reg,
                       int bytes, void *dest)
{
        int ret;

        ret = wm8994_i2c_read_device(wm8994, reg, bytes, dest);
        if (ret < 0)
                return ret;

        return 0;
}

static int wm8994_write(struct wm8994 *wm8994, unsigned short reg,
                        int bytes, const void *src)
{
        return wm8994_i2c_write_device(wm8994, reg, bytes, src);
}

/**
 * wm8994_reg_read: Read a single WM8994 register.
 *
 * @wm8994: Device to read from.
 * @reg: Register to read.
 */
int wm8994_reg_read(struct wm8994 *wm8994, unsigned short reg)
{
	unsigned short val;
	int ret;

	ret = wm8994_read(wm8994, reg, 2, &val);

	if (ret < 0)
		return ret;
	else
		return be16_to_cpu(val);
}

/**
 * wm8994_reg_write: Write a single WM8994 register.
 *
 * @wm8994: Device to write to.
 * @reg: Register to write to.
 * @val: Value to write.
 */
int wm8994_reg_write(struct wm8994 *wm8994, unsigned short reg,
		     unsigned short val)
{
	int ret;

	val = cpu_to_be16(val);

	ret = wm8994_write(wm8994, reg, 2, &val);

	return ret;
}

/**
 * wm8994_set_bits: Set the value of a bitfield in a WM8994 register
 *
 * @wm8994: Device to write to.
 * @reg: Register to write to.
 * @mask: Mask of bits to set.
 * @val: Value to set (unshifted)
 */
static int
wm8994_set_bits(struct wm8994 *wm8994, unsigned short reg,
                    unsigned short mask, unsigned short val)
{
	int ret = 0;
	u16 r;

	ret = wm8994_read(wm8994, reg, 2, &r);
	if (ret < 0)
		goto out;

	r = be16_to_cpu(r);

	r &= ~mask;
	r |= val;

	r = cpu_to_be16(r);

	ret = wm8994_write(wm8994, reg, 2, &r);

out:
	return ret;
}

extern struct i2c_client __wm8994_i2c_client;
extern struct drime4_i2c __wm8994_drime4_i2c;
struct wm8994 __wm8994;

int
drime4_wm8994_suspend(void)
{
	struct wm8994 *wm8994 = &__wm8994;
	int ret;

	printf("wm8994 suspend\n");

	/* Don't actually go through with the suspend if the CODEC is
	 * still active (eg, for audio passthrough from CP. */
	ret = wm8994_reg_read(wm8994, WM8994_POWER_MANAGEMENT_1);
	if (ret < 0) {
		printf("Failed to read power status: %d\n", ret);
	} else if (ret & WM8994_VMID_SEL_MASK) {
		printf("CODEC still active, ignoring suspend\n");
		return 0;
	}

	/* GPIO configuration state is saved here since we may be configuring
	 * the GPIO alternate functions even if we're not using the gpiolib
	 * driver for them.
	 */
	ret = wm8994_read(wm8994, WM8994_GPIO_1, WM8994_NUM_GPIO_REGS * 2,
			  &wm8994->gpio_regs);
	if (ret < 0)
		printf("Failed to save GPIO registers: %d\n", ret);

	/* For similar reasons we also stash the regulator states */
	ret = wm8994_read(wm8994, WM8994_LDO_1, WM8994_NUM_LDO_REGS * 2,
			  &wm8994->ldo_regs);
	if (ret < 0)
		printf("Failed to save LDO registers: %d\n", ret);

	/* Explicitly put the device into reset in case regulators
	 * don't get disabled in order to ensure consistent restart.
	 */
	wm8994_reg_write(wm8994, WM8994_SOFTWARE_RESET, 0x8994);

	return 0;
}

void
drime4_wm8994_i2c_init(void)
{
	struct wm8994 *wm8994 = &__wm8994;
	int i;

	printf("wm8994 i2c init\n");
	
	wm8994->control_data = &__wm8994_i2c_client;
	((struct i2c_client*)(wm8994->control_data))->adapter = &(__wm8994_drime4_i2c.adap);
	__wm8994_drime4_i2c.adap.algo_data = &__wm8994_drime4_i2c;
	
	/* wm8994 chip power enable for DRIMe4 */	
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO25(0)));
	drime4_gpio_direction_output(DRIME4_GPIO25(0), 1);
	udelay(700);	

	for (i = 0; i < WM8994_NUM_LDO_REGS; i++) {
                wm8994_set_bits(wm8994, WM8994_LDO_1 + i,
                          	WM8994_LDO1_DISCH, 0);
        }
}
