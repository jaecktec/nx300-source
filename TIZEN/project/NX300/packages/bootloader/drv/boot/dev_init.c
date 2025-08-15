#include "BoardConfig.h"
#include "typedef.h"
#include "params.h"
#include "dev_init.h"
#include "memory.h"
#include "cmd_bootss.h"
#include "board_primitive_api.h"
#include "errno.h"
#include "version_information.h"
#include "delay.h"
#include <drv/gpio.h>


#define panic(arg...)		do { } while (0)

#define BUG() do { \
	printf("BUG: failure at %s:%d/%s()!\n", __FILE__, __LINE__, __FUNCTION__); \
	panic("BUG!"); \
} while (0)
#define BUG_ON(condition) do { if ((condition)!=0) BUG(); } while(0)

struct outer_cache_fns outer_cache;

void __iomem *l2x0_base;
static uint32_t l2x0_way_mask;	/* Bitmask of active ways */
static uint32_t l2x0_size;

static inline void cache_wait_way(void __iomem *reg, unsigned long mask)
{
	/* wait for cache operation by line or way to complete */
	while (readl_relaxed(reg) & mask)
		;
}

#ifdef CONFIG_CACHE_PL310
static inline void cache_wait(void __iomem *reg, unsigned long mask)
{
	/* cache operations by line are atomic on PL310 */
}
#else
#define cache_wait	cache_wait_way
#endif

static inline void cache_sync(void)
{
	void __iomem *base = l2x0_base;

#ifdef CONFIG_ARM_ERRATA_753970
	/* write to an unmmapped register */
	writel_relaxed(0, base + L2X0_DUMMY_REG);
#else
	writel_relaxed(0, base + L2X0_CACHE_SYNC);
#endif
	cache_wait(base + L2X0_CACHE_SYNC, 1);
}

static void l2x0_cache_sync(void)
{
	cache_sync();
}

static void l2x0_inv_all(void)
{
	/* Invalidating when L2 is enabled is a nono */
	BUG_ON(readl(l2x0_base + L2X0_CTRL) & 1);
	writel_relaxed(l2x0_way_mask, l2x0_base + L2X0_INV_WAY);
	cache_wait_way(l2x0_base + L2X0_INV_WAY, l2x0_way_mask);
	cache_sync();
}

static void __init l2x0_init(void __iomem *base, __u32 aux_val, __u32 aux_mask)
{
	__u32 reg;
	__u32 aux;
	__u32 cache_id;
	__u32 way_size = 0;
	int ways;
	const char *type;

	l2x0_base = base;

	cache_id = readl_relaxed(l2x0_base + L2X0_CACHE_ID);
	reg = readl_relaxed(l2x0_base + L2X0_CTRL);
	aux = readl_relaxed(l2x0_base + L2X0_AUX_CTRL);

	printf("l2x0 cache id: 0x%x\n", cache_id);
	printf("l2x0 ctrl: 0x%x\n", reg);
	printf("l2x0 aux ctrl: 0x%x\n", aux);

	aux &= aux_mask;
	aux |= aux_val;

	printf("l2x0 aux: 0x%x\n", aux);

	/* Determine the number of ways */
	switch (cache_id & L2X0_CACHE_ID_PART_MASK) {
	case L2X0_CACHE_ID_PART_L310:
		if (aux & (1 << 16))
			ways = 16;
		else
			ways = 8;
		type = "L310";
		break;
	case L2X0_CACHE_ID_PART_L210:
		ways = (aux >> 13) & 0xf;
		type = "L210";
		break;
	default:
		/* Assume unknown chips have 8 ways */
		ways = 8;
		type = "L2x0 series";
		break;
	}

	l2x0_way_mask = (1 << ways) - 1;

	/*
	 * L2 cache Size =  Way size * Number of ways
	 */
	way_size = (aux & L2X0_AUX_CTRL_WAY_SIZE_MASK) >> 17;
	way_size = 1 << (way_size + 3);
	l2x0_size = ways * way_size * SZ_1K;

	/*
	 * Check if l2x0 controller is already enabled.
	 * If you are booting from non-secure mode
	 * accessing the below registers will fault.
	 */
	if (!(readl_relaxed(l2x0_base + L2X0_CTRL) & 1)) {

		/* l2x0 controller is disabled */
		writel_relaxed(aux, l2x0_base + L2X0_AUX_CTRL);

		l2x0_inv_all();

//		printf("don't turn on l2 cache\n");

		/* enable L2X0 */
		writel_relaxed(1, l2x0_base + L2X0_CTRL);
	}

	outer_cache.sync = l2x0_cache_sync;

	printk(KERN_INFO "%s cache controller enabled\n", type);
	printk(KERN_INFO "l2x0: %d ways, CACHE_ID 0x%08x, AUX_CTRL 0x%08x, Cache size: %d B\n",
			ways, cache_id, aux, l2x0_size);
}

void __init drime4_init_cache(void)
{
#ifdef CONFIG_CACHE_L2X0
	void __iomem *l2x0_base;
	__u32 reg;

	printf("cache init\n");

	l2x0_base = (void __iomem *)DRIME4_VA_L2C_CTRL;

	/* Prefetch Control register */
	reg = readl_relaxed(l2x0_base + 0xf60);
	reg |= (0x1 << 30);
	reg |= (0x1 << 29);
	reg |= (0x1 << 24);
	reg |= (0x1 << 23);
	reg &= ~(0x1f << 0);
	writel_relaxed(reg, l2x0_base + 0xf60);

	/* TAG RAM Control register */
	reg = readl_relaxed(l2x0_base + 0x108);
	reg &= ~(0x7 << 8);
	reg &= ~(0x7 << 4);
	reg &= ~(0x7 << 0);
	writel_relaxed(reg, l2x0_base + 0x108);
	/* DATA RAM Control register */
	reg = readl_relaxed(l2x0_base + 0x10C);
	reg &= ~(0x7 << 8);
	reg &= ~(0x7 << 4);
	reg &= ~(0x7 << 0);
	writel_relaxed(reg, l2x0_base + 0x10C);

	asm("dmb");
	asm("dsb");
	asm("isb");

	l2x0_init(l2x0_base, 0x40000001, 0x0);
#endif
}

static void vic_ack_irq(void __iomem *base, unsigned int d_irq)
{
	unsigned int irq = d_irq & 31;

	writel(1 << irq, base + VIC_INT_ENABLE_CLEAR);
	/* moreover, clear the soft-triggered, in case it was the reason */
	writel(1 << irq, base + VIC_INT_SOFT_CLEAR);
}

static void __init vic_disable(void __iomem *base)
{
	writel(0, base + VIC_INT_SELECT);
	writel(0, base + VIC_INT_ENABLE);
	writel(~0, base + VIC_INT_ENABLE_CLEAR);
	writel(0, base + VIC_IRQ_STATUS);
	writel(0, base + VIC_ITCR);
	writel(~0, base + VIC_INT_SOFT_CLEAR);
}

static void __init vic_clear_interrupts(void __iomem *base)
{
	unsigned int i;

	/* FIXME : D4 VIC is PL192. But this is PL190... */
	writel(0, base + VIC_PL190_VECT_ADDR);
	for (i = 0; i < 19; i++) {
		unsigned int value;

		value = readl(base + VIC_PL190_VECT_ADDR);
		writel(value, base + VIC_PL190_VECT_ADDR);
	}
}

/**
 * vic_init2 - common initialisation code
 * @base: Base of the VIC.
 *
 * Common initialisation code for registration
 * and resume.
*/
static void vic_init2(void __iomem *base)
{
	int i;

	for (i = 0; i < 16; i++) {
		void __iomem *reg = base + VIC_VECT_CNTL0 + (i * 4);
		writel(VIC_VECT_CNTL_ENABLE | i, reg);
	}

	writel(32, base + VIC_PL190_DEF_VECT_ADDR);
}

/**
 * vic_init - initialise a vectored interrupt controller
 * @base: iomem base address
 * @irq_start: starting interrupt number, must be muliple of 32
 * @vic_sources: bitmask of interrupt sources to allow
 * @resume_sources: bitmask of interrupt sources to allow for resume
 */
static void __init vic_init(void __iomem *base, unsigned int irq_start,
		     u32 vic_sources, u32 resume_sources)
{
	unsigned int i;
	u32 cellid = 0;
	enum amba_vendor vendor;

	/* Identify which VIC cell this one is, by reading the ID */
	for (i = 0; i < 4; i++) {
		u32 addr = ((u32)base & PAGE_MASK) + 0xfe0 + (i * 4);
		cellid |= (readl(addr) & 0xff) << (8 * i);
	}
	vendor = (cellid >> 12) & 0xff;
	//printk(KERN_INFO "VIC @%p: id 0x%08x, vendor 0x%02x\n",
	       //base, cellid, vendor);

	/* Disable all interrupts initially. */
	vic_disable(base);

	/* Make sure we clear all existing interrupts */
	vic_clear_interrupts(base);

	vic_init2(base);
}

void __init drime4_init_irq(void)
{
	//printf("irq init\n");

	vic_init((void __iomem *)DRIME4_VA_VIC0, IRQ_INTC0_START,
		IRQ_INTC0_VALID_MASK, 0);
	vic_init((void __iomem *)DRIME4_VA_VIC1, IRQ_INTC1_START,
		IRQ_INTC1_VALID_MASK, 0);
	vic_init((void __iomem *)DRIME4_VA_VIC2, IRQ_INTC2_START,
		IRQ_INTC2_VALID_MASK, 0);
}

void __iomem *clkevt_base = (void __iomem *)DRIME4_TIMER(DRIME4_TIMER2);
void __iomem *clksrc_base = (void __iomem *)DRIME4_TIMER(DRIME4_TIMER1);

static unsigned long clk_rate;
static unsigned long clk_scale;
static unsigned long clk_cnt_per_tick;

static void drime4_timer_start(void __iomem *base, unsigned int ctrl,
		unsigned long cycles)
{
	unsigned int reg = __raw_readl(clkevt_base + TIMER_CTR_OFFSET);
	__raw_writel(reg & ~TIMER_CTR_ENABLE_TIMER, base + TIMER_CTR_OFFSET);
	__raw_writel(cycles, base + TIMER_LDR_OFFSET);
	__raw_writel(reg | TIMER_CTR_ENABLE_TIMER | ctrl,
			base + TIMER_CTR_OFFSET);
}

static void __init drime4_clocksource_init(void)
{
	drime4_timer_start(clksrc_base, TIMER_CTR_PERIODIC_MODE, 0xffff);
}

static void __init drime4_clockevent_init(void)
{
	drime4_timer_start(clkevt_base, TIMER_CTR_PERIODIC_MODE, 0x1394);
}

void __init drime4_timer_init(void)
{
	int i;

	printf("timer init\n");

	/* Initialize variables about clock */
	clk_rate = TIMER_CLOCK_HZ;		/* Clock - 133MHz*/
	clk_scale = clk_rate / 1000000;		/* Divider- 133 */
	clk_cnt_per_tick = (TIMER_CLOCK_HZ / clk_scale) / HZ;
	if (clk_cnt_per_tick > 65535)
		panic("could not set ldr value higher than 65535\n");

	/* Initialize timer[0-4] */
	for (i = 0 ; i < DRIME4_TIMER_COUNT ; i++) {
		__raw_writew(0x00, DRIME4_TIMER(i) + TIMER_CTR_OFFSET);

		/* PCLK = 133,333,333 / PRESCALER(=133) => 100,025 (1 Mhz)
		 * - If LDR value is 5012, timer irq is generated by 5ms,
		 *   because the range of LDR register is below 65535.
		 * - If HZ is 200, timer irq is generated by 5ms. (period = 1/HZ)
		 */

		/* TIMER_PRESCALER (PSR) */
		__raw_writew(clk_scale - 1,
			DRIME4_TIMER(i) + TIMER_PSR_OFFSET);
	}

	drime4_clocksource_init();
	drime4_clockevent_init();
}

static void __iomem *reg_clk_base = (void __iomem *)DRIME4_VA_CLOCK_CTRL;
static void __iomem *reg_platform_base = (void __iomem *)DRIME4_VA_PLATFORM_CTRL;

static struct clk_reg CLK_REG(u32 r, u32 s, u32 m)
{
	static struct clk_reg c_reg;
	c_reg.reg = r;
	c_reg.shift = s;
	c_reg.mask = m;
	return c_reg;
}

static inline void set_clk_reg_val(u32 *reg, struct clk_reg *c_reg, u32 val)
{
	*reg &= ~(c_reg->mask << c_reg->shift);
	*reg |= (val << c_reg->shift);
}

static inline void clear_clk_reg_val(u32 *reg, struct clk_reg *c_reg)
{
	*reg &= ~(c_reg->mask << c_reg->shift);
}

static u32 clk_readl2(u32 reg)
{
	u32 val = __raw_readl((u32)reg_clk_base + (reg));
	printk(KERN_INFO "clk read base: 0x%x, reg: 0x%x, val: 0x%x\n",
		(u32)reg_clk_base, reg, val);
	return val;
}

static void clk_writel2(u32 val, u32 reg)
{
	__raw_writel(val, (u32)reg_clk_base + (reg));
	printk(KERN_INFO "clk write base: 0x%x, reg: 0x%x, val: 0x%x\n",
		(u32)reg_clk_base, reg, val);
}

static u32 pf_readl2(u32 reg)
{
	u32 val = __raw_readl((u32)reg_platform_base + (reg));
	printk(KERN_INFO "pf read base: 0x%x, reg: 0x%x, val: 0x%x\n",
		(u32)reg_platform_base, reg, val);
	return val;
}

static void pf_writel2(u32 val, u32 reg)
{
	__raw_writel(val, (u32)reg_platform_base + (reg));
	printk(KERN_INFO "pf write base: 0x%x, reg: 0x%x, val: 0x%x\n",
		(u32)reg_platform_base, reg, val);
}

static void drime4_peri_clk_enable(struct clk *clk)
{
	u32 reg;

	if (clk->flags & CLK_GCON) {
		reg = clk_readl2(clk->con_reg.reg);
		set_clk_reg_val(&reg, &clk->con_reg, 1);
		clk_writel2(reg, clk->con_reg.reg);
	}

	if (clk->flags & CLK_PF_GATE) {
		reg = pf_readl2(clk->gate_reg.reg);
		set_clk_reg_val(&reg, &clk->gate_reg, 1);
		pf_writel2(reg, clk->gate_reg.reg);
	}

	if (clk->flags & CLK_PF_RESET) {
		reg = pf_readl2(clk->reset_reg.reg);
		set_clk_reg_val(&reg, &clk->reset_reg, 1);
		pf_writel2(reg, clk->reset_reg.reg);
	}
}

static void drime4_peri_clk_disable(struct clk *clk)
{
	u32 reg;

	if (clk->flags & CLK_GCON) {
		reg = clk_readl2(clk->con_reg.reg);
		clear_clk_reg_val(&reg, &clk->con_reg);
		clk_writel2(reg, clk->con_reg.reg);
	}

	if (clk->flags & CLK_PF_GATE) {
		reg = pf_readl2(clk->gate_reg.reg);
		clear_clk_reg_val(&reg, &clk->gate_reg);
		pf_writel2(reg, clk->gate_reg.reg);
	}
}

static void drime4_peri_clk_setrate(struct clk *clk, u32 val)
{
	u32 reg;

	reg = clk_readl2(clk->freq_reg.reg);
	set_clk_reg_val(&reg, &clk->freq_reg, val);
	clk_writel2(reg, clk->freq_reg.reg);
}

#define GPIO_DATA	0x3FC
#define GPIO_DIR	0x400
#define GPIO_SET_OUT0(group_num, pin_num) \
{ \
	*((volatile unsigned long *)(DRIME4_VA_GPIO_BASE(group_num) + GPIO_DIR))  |=  (1 << (pin_num)); \
	*((volatile unsigned long *)(DRIME4_VA_GPIO_BASE(group_num) + GPIO_DATA)) &= ~(1 << (pin_num)); \
}

void drime4_d4es_init(void)
{
	/*
	 * initialize gpio
	 */

	/**
	 *
	 * Initialize unused i/o as GPIO to avoid outside hardware signal effect.
	 * 
	 */

	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x0010)) = 0x30843; // DRIME4_GPIO0(4)
	GPIO_SET_OUT0(0, 4);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x00E8)) = 0x30843; // 	DRIME4_GPIO7(2)
	GPIO_SET_OUT0(7, 2);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x00EC)) = 0x30843; // 	DRIME4_GPIO7(2)
	GPIO_SET_OUT0(7, 3);

	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x0120)) = 0x30843; // DRIME4_GPIO9(0)
	GPIO_SET_OUT0(9, 0);

	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x0124)) = 0x30843; // DRIME4_GPIO9(1)
	GPIO_SET_OUT0(9, 1);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x0128)) = 0x30843; // DRIME4_GPIO9(2)
	GPIO_SET_OUT0(9, 2);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x012C)) = 0x30843; // DRIME4_GPIO9(3)
	GPIO_SET_OUT0(9, 3);

	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x01D8)) = 0x30843; // DRIME4_GPIO12(2)
	GPIO_SET_OUT0(12, 2);

	#ifdef CONFIG_PROJECT_NX300
 	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x01DC)) = 0x30843; // DRIME4_GPIO12(3)
	GPIO_SET_OUT0(12, 3);
	#endif
	
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x0244)) = 0x30843; // DRIME4_GPIO15(5)
	GPIO_SET_OUT0(15, 5);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x0248)) = 0x30843; // DRIME4_GPIO15(6)
	GPIO_SET_OUT0(15, 6);

	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x03A4)) = 0x30843; // DRIME4_GPIO22(2)
	GPIO_SET_OUT0(22, 2);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x03A8)) = 0x30843; // DRIME4_GPIO22(3)
	GPIO_SET_OUT0(22, 3);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x03AC)) = 0x30843; // DRIME4_GPIO22(4)
	GPIO_SET_OUT0(22, 4);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x03B0)) = 0x30843; // DRIME4_GPIO22(5)
	GPIO_SET_OUT0(22, 5);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x03B4)) = 0x30843; // DRIME4_GPIO22(6)
	GPIO_SET_OUT0(22, 6);
	*((volatile unsigned long *)(DRIME4_VA_GLOBAL_CTRL + 0x03B8)) = 0x30843; // DRIME4_GPIO22(7)
	GPIO_SET_OUT0(22, 7);
}

/* Register map */
#define DRIME4_ADC_STBY		0x0
#define DRIME4_ADC_INTR_MASK	0x8

#define DRIME4_ADC_STBY_PD_ENABLE	(0)
#define DRIME4_ADC_STBY_PD_DISABLE	(1)
#define DRIME4_ADC_INT_ALL_DISABLE	(0x3FF)

static inline void drime4_adc_power(void __iomem *base, enum adc_state power)
{
	if (power == ADC_POWER_ON)
		writel(DRIME4_ADC_STBY_PD_ENABLE, base + DRIME4_ADC_STBY);
	else
		writel(DRIME4_ADC_STBY_PD_DISABLE, base + DRIME4_ADC_STBY);
}

static inline void drime4_adc_int_all_disable(void __iomem *base)
{
	writel(DRIME4_ADC_INT_ALL_DISABLE, base + DRIME4_ADC_INTR_MASK);
}

static void drime4_adc_conf_init(void __iomem *base)
{
	drime4_adc_int_all_disable(base);
	drime4_adc_power(base, ADC_POWER_ON);
}

void drime4_adc_init(void)
{
	struct clk clk;

	printf("adc init\n");

	/* clk enable */
	clk.flags = CLK_PF_GATE;
	clk.gate_reg = CLK_REG(ADC_CLK_GATE, 0, 1);
	drime4_peri_clk_enable(&clk);

	drime4_adc_conf_init((void __iomem *)DRIME4_PA_ADC);
}

void drime4_pwm_init(void)
{
	struct clk clk;

	printf("pwm init\n");

	/* clk enable */
	clk.flags = CLK_PF_GATE;
	clk.gate_reg = CLK_REG(PWM_CLK_GATE, 0, 1);
	drime4_peri_clk_enable(&clk);
}


static const unsigned mlcd_pins[] = {11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
	21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
	31, 32, 33, 34, 35, 36, 37, 38};
static const unsigned sd0_pins[] = {77, 78, 79, 80, 81, 82, 83, 84};
static const unsigned sd0_pwr_pins[] = {85, 86};
static const unsigned slcd_pins[] = {43, 44, 45, 46, 47, 48, 49, 50, 51, 52,
	53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69,
	70, 71, 72};
static const unsigned i2c0_pins[] = {146, 147};
static const unsigned i2c1_pins[] = {148, 149};
static const unsigned i2c2_pins[] = {87, 88};
static const unsigned i2c3_pins[] = {89, 90};
static const unsigned i2c4_pins[] = {44, 45};
static const unsigned i2c5_pins[] = {57, 58};
static const unsigned i2c6_pins[] = {273, 274};
static const unsigned i2c7_pins[] = {275, 276};
static const unsigned bt656i0_pins[] = {46, 47, 48, 49, 50, 51, 52, 53,
	54, 55, 56};
static const unsigned bt656i1_pins[] = {219, 220, 221, 222, 223,
	224, 225, 226, 227, 228, 229};
static const unsigned i2s1_pins[] = {57, 58, 59, 60, 61};
static const unsigned i2s2_pins[] = {62, 63, 64, 65, 66};
static const unsigned i2s3_pins[] = {114, 115, 116, 117, 118};
static const unsigned i2s4_pins[] = {119, 120, 121, 130, 131};
static const unsigned ccd0_pins[] = {234, 235, 236, 237, 238, 239, 243,
	244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255,
	256, 257, 258, 259};
static const unsigned ccd1_pins[] = {59, 60, 61, 62, 63, 64, 65, 66, 67,
	68, 69, 70, 71, 72};
static const unsigned ata_gr1_pins[] = {91, 92, 93, 94};
static const unsigned ata_gr2_pins[] = {243, 244, 245, 246, 247, 248, 249,
	250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263,
	264, 265, 266};
#ifdef CONFIG_DRIME4_EMMC
static const unsigned sd1_pins[] = {240, 241, 269, 270, 271, 272, 273, 274,
	275, 276, 277, 278, 279};
#else
static const unsigned sd1_pins[] = {269, 270, 271, 272,	277, 278 };
#endif
static const unsigned efs0_pins[] = {75, 76};
static const unsigned efs1_pins[] = {277, 278};
static const unsigned ptc0_gr1_pins[] = {73, 74};
static const unsigned ptc0_gr2_pins[] = {134, 135};
static const unsigned ptc1_gr1_pins[] = {75, 76};
static const unsigned ptc1_gr2_pins[] = {136, 137};
static const unsigned spi0_pins[] = {4, 5, 6, 7};
static const unsigned spi1_pins[] = {39, 40, 41, 42};
static const unsigned spi2_pins[] = {91, 92, 93, 94};
static const unsigned spi3_pins[] = {134, 135, 136, 137};
static const unsigned spi4_pins[] = {138, 139, 140, 141};
static const unsigned spi5_pins[] = {142, 143, 144, 145};
static const unsigned spi6_pins[] = {67, 68, 69, 70};
static const unsigned spi7_pins[] = {269, 270, 271, 272};
static const unsigned spi8_pins[] = {114, 115, 116, 117};
static const unsigned spi9_pins[] = {118, 119, 120, 121};
static const unsigned pwm0_pins[] = {122};
static const unsigned pwm1_pins[] = {123};
static const unsigned pwm2_pins[] = {124};
static const unsigned pwm3_pins[] = {125};
static const unsigned pwm4_pins[] = {126};
static const unsigned pwm5_pins[] = {127};
static const unsigned pwm6_pins[] = {128};
static const unsigned pwm7_pins[] = {129};
static const unsigned pwm8_pins[] = {130};
static const unsigned pwm9_pins[] = {131};
static const unsigned pwm10_pins[] = {132};
static const unsigned pwm11_pins[] = {133};
static const unsigned pwm12_pins[] = {71};
static const unsigned pwm13_pins[] = {72};
static const unsigned pwm14_pins[] = {267};
static const unsigned pwm15_pins[] = {268};
static const unsigned pwm16_pins[] = {148};
static const unsigned pwm17_pins[] = {149};
static const unsigned uart1_pins[] = {109, 110, 111, 112};
static const unsigned slvds_pins[] = {186, 187, 188, 189, 190, 191, 192,
	193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205,
	206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218,
	219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231,
	232, 233};
static const unsigned srp1_pins[] = {234, 235, 236, 237, 238, 239};
static const unsigned srp2_pins[] = {109, 110, 111, 112, 132, 133};

static const struct drime4_pin_group drime4_pin_groups[] = {
	DEF_PIN_GROUP("sd0grp", sd0_pins, FUNC1),  // 0
	DEF_PIN_GROUP("sd0_pwr_grp", sd0_pwr_pins, FUNC1),
	DEF_PIN_GROUP("slcdgrp", slcd_pins, FUNC1),
	DEF_PIN_GROUP("i2c0grp", i2c0_pins, FUNC1),
	DEF_PIN_GROUP("i2c1grp", i2c1_pins, FUNC1),
	DEF_PIN_GROUP("i2c2grp", i2c2_pins, FUNC1),
	DEF_PIN_GROUP("i2c3grp", i2c3_pins, FUNC1),
	DEF_PIN_GROUP("i2c4grp", i2c4_pins, FUNC2),
	DEF_PIN_GROUP("i2c5grp", i2c5_pins, FUNC3),
	DEF_PIN_GROUP("i2c6grp", i2c6_pins, FUNC2),
	DEF_PIN_GROUP("i2c7grp", i2c7_pins, FUNC2),  // 10
	DEF_PIN_GROUP("bt656i0grp", bt656i0_pins, FUNC2),
	DEF_PIN_GROUP("bt656I1grp", bt656i1_pins, FUNC2),
	DEF_PIN_GROUP("i2s1grp", i2s1_pins, FUNC2),
	DEF_PIN_GROUP("i2s2grp", i2s2_pins, FUNC2),
	DEF_PIN_GROUP("i2s3grp", i2s3_pins, FUNC2),
	DEF_PIN_GROUP("i2s4grp", i2s4_pins, FUNC2),
	DEF_PIN_GROUP("ccd0grp", ccd0_pins, FUNC2),
	DEF_PIN_GROUP("ccd1grp", ccd1_pins, FUNC3),
	DEF_PIN_GROUP("atagrp1", ata_gr1_pins, FUNC2),
	DEF_PIN_GROUP("atagrp2", ata_gr2_pins, FUNC1),  // 20
	DEF_PIN_GROUP("sd1grp", sd1_pins, FUNC1),
	DEF_PIN_GROUP("efs0grp", efs0_pins, FUNC2),
	DEF_PIN_GROUP("efs1grp", efs1_pins, FUNC2),
	DEF_PIN_GROUP("ptc0grp1", ptc0_gr1_pins, FUNC1),
	DEF_PIN_GROUP("ptc0grp2", ptc0_gr2_pins, FUNC2),
	DEF_PIN_GROUP("ptc1grp1", ptc1_gr1_pins, FUNC1),
	DEF_PIN_GROUP("ptc1grp2", ptc1_gr2_pins, FUNC2),
	DEF_PIN_GROUP("spi0grp", spi0_pins, FUNC1),
	DEF_PIN_GROUP("spi1grp", spi1_pins, FUNC1),
	DEF_PIN_GROUP("spi2grp", spi2_pins, FUNC1),  // 30
	DEF_PIN_GROUP("spi3grp", spi3_pins, FUNC1),
	DEF_PIN_GROUP("spi4grp", spi4_pins, FUNC1),
	DEF_PIN_GROUP("spi5grp", spi5_pins, FUNC1),
	DEF_PIN_GROUP("spi6grp", spi6_pins, FUNC2),
	DEF_PIN_GROUP("spi7grp", spi7_pins, FUNC2),
	DEF_PIN_GROUP("spi8grp", spi8_pins, FUNC3),
	DEF_PIN_GROUP("spi9grp", spi9_pins, FUNC3),
	DEF_PIN_GROUP("pwm0grp", pwm0_pins, FUNC1),
	DEF_PIN_GROUP("pwm1grp", pwm1_pins, FUNC1),
	DEF_PIN_GROUP("pwm2grp", pwm2_pins, FUNC1),  // 40
	DEF_PIN_GROUP("pwm3grp", pwm3_pins, FUNC1),
	DEF_PIN_GROUP("pwm4grp", pwm4_pins, FUNC1),
	DEF_PIN_GROUP("pwm5grp", pwm5_pins, FUNC1),
	DEF_PIN_GROUP("pwm6grp", pwm6_pins, FUNC1),
	DEF_PIN_GROUP("pwm7grp", pwm7_pins, FUNC1),
	DEF_PIN_GROUP("pwm8grp", pwm8_pins, FUNC1),
	DEF_PIN_GROUP("pwm9grp", pwm9_pins, FUNC1),
	DEF_PIN_GROUP("pwm10grp", pwm10_pins, FUNC1),
	DEF_PIN_GROUP("pwm11grp", pwm11_pins, FUNC1),
	DEF_PIN_GROUP("pwm12grp", pwm12_pins, FUNC2),  // 50
	DEF_PIN_GROUP("pwm13grp", pwm13_pins, FUNC2),
	DEF_PIN_GROUP("pwm14grp", pwm14_pins, FUNC2),
	DEF_PIN_GROUP("pwm15grp", pwm15_pins, FUNC2),
	DEF_PIN_GROUP("pwm16grp", pwm16_pins, FUNC2),
	DEF_PIN_GROUP("pwm17grp", pwm17_pins, FUNC2),
	DEF_PIN_GROUP("uart1grp", uart1_pins, FUNC1),
	DEF_PIN_GROUP("slvdsgrp", slvds_pins, FUNC1),
	DEF_PIN_GROUP("srp1grp", srp1_pins, FUNC1),
	DEF_PIN_GROUP("srp2grp", srp2_pins, FUNC2),
	DEF_PIN_GROUP("mlcdcon", mlcd_pins, FUNC1),  // 60
};

static void __iomem *virtbase = (void __iomem *)DRIME4_PA_GLOBAL_CTRL;

static inline void pmx_writel(u32 value, unsigned pin)
{
	__raw_writel(value, virtbase + (pin - 1) * 4);
	printf("[%s] reg: 0x%p, val: 0x%x\n", __FUNCTION__, virtbase + (pin - 1) * 4,
	value);
}

static inline u32 pmx_readl(unsigned pin)
{
	u32 val;
	val = __raw_readl(virtbase + (pin - 1) * 4);
	return val;
}

static int drime4_get_group_pins(unsigned selector,
			       const unsigned **pins,
			       unsigned *num_pins)
{
	if (selector >= ARRAY_SIZE(drime4_pin_groups)) {
		printf("Wrong selector value of pinmux: %d\n", selector);
		return 1;
	}
	*pins = (unsigned *) drime4_pin_groups[selector].pins;
	*num_pins = drime4_pin_groups[selector].num_pins;
	return 0;
}

static void drime4_pmx_endisable(unsigned int selector, unsigned int group, int enable)
{
	u32 regval;
	const struct drime4_pin_group *pgrp =
		&drime4_pin_groups[group];
	const unsigned *pins = NULL;
	unsigned num_pins = 0;
	int i;

	drime4_get_group_pins(group, &pins, &num_pins);

	for (i = 0; i < num_pins; i++) {
		regval = pmx_readl(pins[i]);
		regval &= ~FUNC_MASK;
		regval |= DRIME4_PMX_CON_FUNC_WRT | pgrp->func;
		pmx_writel(regval, pins[i]);
	}
}

static void drime4_pmx_enable(unsigned int num_groups, unsigned int group, unsigned int selector)
{
	int i;

	for (i = 0; i < num_groups; i++)
		drime4_pmx_endisable(selector, group + i, 1);
}

int drime4_pmx_gpio_request_enable(unsigned int offset)
{
	u32 regval;

	regval = pmx_readl(offset);
	regval &= ~FUNC_MASK;
	regval |= DRIME4_PMX_CON_FUNC_WRT | FUNC4;
	pmx_writel(regval, offset);

	return 0;
}

static void drime4_pmx_pcon_set(u32 pin, u32 mask, u32 val)
{
	u32 regval;

	regval = pmx_readl(pin);
	regval &= ~mask;
	regval |= DRIME4_PMX_CON_PCON_WRT | val;
	pmx_writel(regval, pin);
}

static void drime4_pmx_pcon_set_group(unsigned int group, u32 mask, u32 val)
{
	int ret;
	const unsigned *pins = NULL;
	unsigned num_pins = 0;
	int i;

	ret = drime4_get_group_pins(group, &pins, &num_pins);
	if (ret)
		return;

	for (i = 0; i < num_pins; i++)
		drime4_pmx_pcon_set(pins[i], mask, val);
}


struct port_select {
	unsigned char id;
	unsigned char port_num_clk;
	unsigned char port_num_di;
	unsigned char port_num_do;
	unsigned char port_num_cs;
};

struct port_select port_num[] = 
{
	{ 0, DRIME4_GPIO0(3), DRIME4_GPIO0(4), DRIME4_GPIO0(5), DRIME4_GPIO0(6) },
	{ 1, DRIME4_GPIO4(6), DRIME4_GPIO4(7), DRIME4_GPIO5(0), DRIME4_GPIO5(1) },
	{ 2, DRIME4_GPIO10(0), 	DRIME4_GPIO10(1), DRIME4_GPIO10(2), DRIME4_GPIO10(3) },
	{ 3, DRIME4_GPIO14(1), DRIME4_GPIO14(2), DRIME4_GPIO14(3), DRIME4_GPIO14(4) },
	{ 4, DRIME4_GPIO14(5), DRIME4_GPIO14(6), DRIME4_GPIO14(7), DRIME4_GPIO15(0) },
	{ 5, DRIME4_GPIO15(1), DRIME4_GPIO15(2), DRIME4_GPIO15(3), DRIME4_GPIO15(4) },
	{ 6, DRIME4_GPIO8(2), DRIME4_GPIO8(3), DRIME4_GPIO8(4), DRIME4_GPIO8(5) },
	{ 7, DRIME4_GPIO26(5), DRIME4_GPIO26(6), DRIME4_GPIO26(7), DRIME4_GPIO27(0) }, 
};

static void hs_spi_hw_init(u32 dev_num)
{
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI(dev_num);

	__raw_writel(0x20, base + SPI_CH_CFG);
	__raw_writel(0x00, base + SPI_CH_CFG);
}

static void hs_spi_pad_val_set(int dev_num)
{
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI(dev_num);
	unsigned int val;

	val = __raw_readl(base + SPI_CH_CFG);
	drime4_gpio_direction_output(port_num[dev_num].port_num_clk, ((val >> 3) & 0x1));

	val = __raw_readl(base + SPI_SIG_CTRL);
	drime4_gpio_direction_output(port_num[dev_num].port_num_cs, ~((val >> 2) & 0x1));
}

static void hs_spi_pad_set(u32 off_clk, u32 off_cs, u32 num_groups, u32 group, u32 selector, enum hs_spi_fix val)
{
	if (val == SH_SPI_FIX_EN) {
		drime4_pmx_enable(num_groups, group, selector);
	} else {
		drime4_pmx_gpio_request_enable(off_clk);
		drime4_pmx_gpio_request_enable(off_cs);
	}
}

static void hs_spi_reset(int dev_num)
{
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI(dev_num);
	unsigned int val;

	val = __raw_readl(base + SPI_CH_CFG);

	SPI_CH_CFG_SW_RST(val, SPI_REG_ENABLE);
	__raw_writel(val, base + SPI_CH_CFG);

	SPI_CH_CFG_SW_RST(val, SPI_REG_DISABLE);
	__raw_writel(val, base + SPI_CH_CFG);
}

static void hs_spi_config(int dev_num, u32 prescale, u32 mode, u32 bpw, u32 
setup_select, enum d4_spi_tran_type ttype, u32 delay, u32 off_clk, u32 off_cs, u32 num_groups, u32 group, u32 selector)
{
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI(dev_num);
	unsigned int val;

	/*Set Prescale */
	if ((setup_select & 0x01) == SH_SPI_SPEED) {
		val = prescale;
		__raw_writel(val, base + SPI_CLK_PS);
	}

	/*SPI CPHA_CPOL MODE SETUP*/
	if ((setup_select & 0x02) == SH_SPI_WAVEMODE) {
		val = __raw_readl(base + SPI_CH_CFG);
		SPI_CH_CFG_CPHA(val, (mode&0x1));
		SPI_CH_CFG_CPOL(val, ((mode>>0x1)&0x1));
		SPI_CH_CFG_MST_SLV(val, 0);
		__raw_writel(val, base + SPI_CH_CFG);
	}

	/*FIFO WIDTH SETUP*/
	if ((setup_select & 0x04) == SH_SPI_BPW) {
		u32 cur_bpw;
		if (bpw <= 8)
			cur_bpw = 8;
		else if ((bpw > 8) && (bpw <= 16))
			cur_bpw = 16;
		else
			cur_bpw = 32;
		
		val = __raw_readl(base + SPI_FIFO_CFG);
		SPI_FIFO_CFG_FIFO_WIDTH(val, (cur_bpw>>4));
		SPI_FIFO_CFG_CH_WIDTH(val, (cur_bpw>>4));
		__raw_writel(val, base + SPI_FIFO_CFG);
	}

	/* auto mode */
	val = __raw_readl(base + SPI_SIG_CTRL);
	SPI_SIG_CTRL_SS_MODE(val, SPI_REG_ENABLE);
	__raw_writel(val, base + SPI_SIG_CTRL);

	if ((setup_select & 0x10) == SH_SPI_BURST) {
		/* set toggle disable */
		if (ttype == D4_SPI_TRAN_BURST_ON) {
			val = __raw_readl(base + SPI_SIG_CTRL);
			SPI_SIG_CTRL_SS_TOGG_DIS(val, D4_SPI_TOGG_DISABLE_ON);
			__raw_writel(val, base + SPI_SIG_CTRL);
		} else {
			val = __raw_readl(base + SPI_SIG_CTRL);
			SPI_SIG_CTRL_SS_TOGG_DIS(val, D4_SPI_TOGG_DISABLE_OFF);
			__raw_writel(val, base + SPI_SIG_CTRL);
		}
	}

	if ((setup_select & 0x40) == HS_SPI_DELAY) {
		/* delay time set*/
		val = delay;
		__raw_writel(val, base + SPI_SIG_CTRL);
	}

	hs_spi_pad_val_set(dev_num);
	hs_spi_pad_set(off_clk, off_cs, num_groups, group, selector, SH_SPI_FIX_DIS);
	hs_spi_reset(dev_num);
	hs_spi_pad_set(off_clk, off_cs, num_groups, group, selector, SH_SPI_FIX_EN);
}

static void spi_fifo_clear(void __iomem *base)
{
	while (SPI_STATUS_RX_FIFO_LVL(readl(base + SPI_STATUS)) != 0)
		readw(base + SPI_RX_DATA);
	writel(SPI_PENDING_ALL_CLEAR, base + SPI_PENDING_CLR);
}

static int hs_spi_polling_write(void __iomem *base, void *wbuffer, unsigned 
int data_len, unsigned int set_bpw)
{
	unsigned int val;
	unsigned int cnt;
	unsigned int temp;
	int rtval = 0;
	unsigned int wait_time = 10000;
	u32 cur_bpw;
	if (set_bpw <= 8)
		cur_bpw = 8;
	else if ((set_bpw > 8) && (set_bpw <= 16))
		cur_bpw = 16;
	else
		cur_bpw = 32;

	spi_fifo_clear(base);

	/* set valid bit for controller */
	if (set_bpw < cur_bpw) {
		val = 0;
		SPI_VALID_BITS_EN(val, SPI_REG_ENABLE);
		SPI_VALID_BITS_SET(val, set_bpw);
		__raw_writel(val, base + SPI_VALID_BITS);
	}

	val = 0;
	SPI_CH_ON_TX_CH(val, SPI_REG_ENABLE);
	SPI_CH_ON_RX_CH(val, SPI_REG_ENABLE);
	__raw_writel(val, base + SPI_CH_ON);

	for (cnt = 0; cnt < data_len; cnt++) {
		switch (cur_bpw) {
		case 8:
			__raw_writeb(*((u8 *) wbuffer + cnt), base
					+ SPI_TX_DATA);
			break;
		case 16:
			__raw_writew(*((u16 *) wbuffer + cnt), base
					+ SPI_TX_DATA);
			break;
		default:
			__raw_writel(*((u32 *) wbuffer + cnt), base
					+ SPI_TX_DATA);
			break;
		}

		do {
			temp = __raw_readl(base + SPI_STATUS);
			temp = (temp >> 1) & 0x1;
		} while (!temp && --wait_time);

		if (!wait_time) {
			rtval = -1;
			goto out_func;
		}

		switch (cur_bpw) {
		case 8:
			__raw_readb(base + SPI_RX_DATA);
			break;
		case 16:
			__raw_readw(base + SPI_RX_DATA);
			break;
		default:
			__raw_readl(base + SPI_RX_DATA);
			break;
		}
	}

	wait_time = 10000;
	do {
		temp = __raw_readl(base + SPI_STATUS);
		temp = temp >> 15;
	} while ((temp) && --wait_time);

	if (temp) {
		printf("SPI POLLING WRITE&READ ERROR\n");
		rtval = -1;

	}
out_func:
	__raw_writel(0xFF, base + SPI_PENDING_CLR);
	return rtval;
}

static void spi_init_dev(u32 mask, u32 shift, u32 num_groups, u32 selector, u32 group)
{
	struct clk clk;

	/* clk enable */
	clk.flags = CLK_PF_GATE;
	clk.gate_reg = CLK_REG(SPI_CLK_GATE, shift, mask);
	drime4_peri_clk_enable(&clk);

	/* pinmux enable */
	drime4_pmx_enable(num_groups, group, selector);

	/* reset (dev num == shift) */
	hs_spi_hw_init(shift);
}

static void spi_suspend_dev(u32 mask, u32 shift)
{
	struct clk clk;

	/* clk disable */
	clk.flags = CLK_PF_GATE;
	clk.gate_reg = CLK_REG(SPI_CLK_GATE, shift, mask);
	drime4_peri_clk_disable(&clk);
}

void drime4_spi_init(void)
{
	printf("spi init\n");

#ifdef CONFIG_DRIME4_SPI0
	spi_init_dev(1, 0, 1, 22, 28);
#endif
#ifdef CONFIG_DRIME4_SPI1
	spi_init_dev(1, 1, 1, 23, 29);
#endif
#ifdef CONFIG_DRIME4_SPI2
	spi_init_dev(1, 2, 1, 24, 30);
#endif
#ifdef CONFIG_DRIME4_SPI3
	spi_init_dev(1, 3, 1, 25, 31);
#endif
#ifdef CONFIG_DRIME4_SPI4
	spi_init_dev(1, 4, 1, 26, 32);
#endif
#ifdef CONFIG_DRIME4_SPI5
#ifdef CONFIG_DRIME4_REAL_BOARD
	spi_init_dev(1, 5, 1, 27, 33);
#endif
#endif
#ifdef CONFIG_DRIME4_SPI7
	spi_init_dev(1, 7, 1, 29, 35);
#endif
}

void drime4_spi_suspend(void)
{
	printf("spi suspend\n");

#ifdef CONFIG_DRIME4_SPI0
	spi_suspend_dev(1, 0);
#endif
#ifdef CONFIG_DRIME4_SPI1
	spi_suspend_dev(1, 1);
#endif
#ifdef CONFIG_DRIME4_SPI2
	spi_suspend_dev(1, 2);
#endif
#ifdef CONFIG_DRIME4_SPI3
	spi_suspend_dev(1, 3);
#endif
#ifdef CONFIG_DRIME4_SPI4
	spi_suspend_dev(1, 4);
#endif
#ifdef CONFIG_DRIME4_SPI5
#ifdef CONFIG_DRIME4_REAL_BOARD
	spi_suspend_dev(1, 5);
#endif
#endif
#ifdef CONFIG_DRIME4_SPI7
	spi_suspend_dev(1, 7);
#endif
}

void drime4_keys_init(void)
{
	printf("keys init\n");

	// Power Key
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO1(0)));
	drime4_gpio_irq_type(DRIME4_GPIO1(0), IRQ_TYPE_EDGE_BOTH);

	// S1 Key
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO6(0)));
	drime4_gpio_irq_type(DRIME4_GPIO6(0), IRQ_TYPE_EDGE_BOTH);

	// S2 Key
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO6(1)));
	drime4_gpio_irq_type(DRIME4_GPIO6(1), IRQ_TYPE_EDGE_BOTH);

	// Jog L
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO7(2)));
	drime4_gpio_irq_type(DRIME4_GPIO7(2), IRQ_TYPE_EDGE_BOTH);

	// Jog R
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO7(3)));

}

/* 1.8 refv = 4095 */
static inline unsigned int convert_to_refvolt(unsigned int mvolt)
{
	return 2275 * mvolt / 100;
}

/* 55 mv = 127 */
static inline unsigned int convert_to_datadiff(unsigned int mvolt)
{
	return 127 * mvolt / 55;
}

static void drime4_adc_start(unsigned int channel)
{
	unsigned int chatt_int;
	unsigned int ref_mvolt = 10;
	unsigned int time_margin = 2500;
	unsigned int data_diff = 55;
	void __iomem *base = (void __iomem *)DRIME4_PA_ADC;

	ref_mvolt = convert_to_refvolt(ref_mvolt);
	data_diff = convert_to_datadiff(data_diff);

	chatt_int = (ref_mvolt & 0xfff) | (time_margin & 0x1fff) << 12
			| (data_diff & 0x7f) << 25;
	channel = (channel > 8) ? 8 : channel;

	writel(chatt_int, base + DRIME4_ADC_CHATT_INT(channel));
}

void drime4_keys_polled_init(void)
{
	printf("keys polled init\n");

	drime4_adc_start(1);
	drime4_adc_start(2);
	drime4_adc_start(0);
	drime4_adc_start(7);
}

static void drime4_ss_udc_phy_set(void)
{
	void __iomem *phy_regs = (void __iomem *)DRIME4_PA_USB_CFG;
	void __iomem *regs = (void __iomem *)DRIME4_PA_USB;
	u32 reg;

	/* PHY initialization */

	writel(0, phy_regs + DRIME4_PHY_CFG1);
	reg = DRIME4_PHY_CFG4_REFSSP_EN | DRIME4_PHY_CFG4_RETENABLE_EN	|
		DRIME4_PHY_CFG4_MPLL_100M;
	writel(reg, phy_regs + DRIME4_PHY_CFG4);
	reg = DRIME4_PHY_CFG3_FSEL_100M | DRIME4_PHY_CFG3_REFCLK_PAD |
		DRIME4_PHY_CFG3_COMMON_ONN;
	writel(reg, phy_regs + DRIME4_PHY_CFG3);
	/* Wait 1ms for pll locked*/
	m_delay(1);

	reg = DRIME4_LINK_CTRL0_BUS_RST | DRIME4_LINK_CTRL0_CORE_RST |
		DRIME4_LINK_CTRL0_POWERON_RST;
	writel(reg, phy_regs + DRIME4_LINK_CTRL0);

	__orr32(regs + DRIME4_USB3_GCTL, DRIME4_USB3_GCTL_CoreSoftReset);
	__orr32(regs + DRIME4_USB3_GUSB2PHYCFG(0),
				DRIME4_USB3_GUSB2PHYCFGx_PHYSoftRst);
	__orr32(regs + DRIME4_USB3_GUSB3PIPECTL(0),
				DRIME4_USB3_GUSB3PIPECTLx_PHYSoftRst);

	__bic32(regs + DRIME4_USB3_GUSB2PHYCFG(0),
				DRIME4_USB3_GUSB2PHYCFGx_PHYSoftRst);
	__bic32(regs + DRIME4_USB3_GUSB3PIPECTL(0),
				DRIME4_USB3_GUSB3PIPECTLx_PHYSoftRst);
	__bic32(regs + DRIME4_USB3_GCTL, DRIME4_USB3_GCTL_CoreSoftReset);


	__bic32(regs + DRIME4_USB3_GUSB2PHYCFG(0),
		DRIME4_USB3_GUSB2PHYCFGx_SusPHY |
		DRIME4_USB3_GUSB2PHYCFGx_EnblSlpM |
		DRIME4_USB3_GUSB2PHYCFGx_USBTrdTim_MASK);
	__orr32(regs + DRIME4_USB3_GUSB2PHYCFG(0),
		DRIME4_USB3_GUSB2PHYCFGx_USBTrdTim(9));

	__bic32(regs + DRIME4_USB3_GUSB3PIPECTL(0),
				DRIME4_USB3_GUSB3PIPECTLx_SuspSSPhy);
}

void drime4_ss_udc_modinit(void)
{
	struct clk clk;

	printf("ss udc modinit\n");

	clk.flags = CLK_GCON | CLK_PF_GATE | CLK_PF_RESET;
	clk.con_reg = CLK_REG(GCLKCON1, 6, 1);
	clk.gate_reg = CLK_REG(USB3_CLK_GATE, 0, 1);
	clk.reset_reg = CLK_REG(USB3_CLK_RESET, 0, 1);
	drime4_peri_clk_disable(&clk);
	drime4_peri_clk_enable(&clk);

	drime4_ss_udc_phy_set();
}

// not used
/*
static bool drime4_ss_udc_poll_bit_set(void __iomem *ptr, u32 val,
	int timeout)
{
	u32 reg;

	do {
		reg = readl(ptr);
	} while (!(reg & val) && timeout-- > 0);

	if (reg & val)
		return true;

	return false;
}
*/

static bool drime4_ss_udc_poll_bit_clear(void __iomem *ptr, u32 val,
	int timeout)
{
	u32 reg;

	do {
		reg = readl(ptr);
	} while ((reg & val) && timeout-- > 0);

	if (reg & val)
		return false;

	return true;
}

static int drime4_ss_udc_corereset(void)
{
	void __iomem *regs = (void __iomem *)DRIME4_PA_USB;
	bool res;

	/* issue soft reset */
	__orr32(regs + DRIME4_USB3_DCTL, DRIME4_USB3_DCTL_CSftRst);

	res = drime4_ss_udc_poll_bit_clear(regs + DRIME4_USB3_DCTL,
					DRIME4_USB3_DCTL_CSftRst,
					1000);
	if (!res) {
		uart_puts("Failed to get CSftRst asserted\n");
		return -EINVAL;
	}

	return 0;
}

static bool drime4_ss_udc_issue_cmd(void __iomem *regs,
				 struct drime4_ss_udc_ep_command *epcmd)
{
	bool res;
	u32 depcmd;

	/* If some of parameters are not in use, we will write it anyway
	   for simplification */
	writel(epcmd->param0, regs + DRIME4_USB3_DEPCMDPAR0(epcmd->ep));
	writel(epcmd->param1, regs + DRIME4_USB3_DEPCMDPAR1(epcmd->ep));
	writel(epcmd->param2, regs + DRIME4_USB3_DEPCMDPAR2(epcmd->ep));

	depcmd = epcmd->cmdtyp | epcmd->cmdflags;
	writel(depcmd, regs + DRIME4_USB3_DEPCMD(epcmd->ep));

	res = drime4_ss_udc_poll_bit_clear(regs +
					   DRIME4_USB3_DEPCMD(epcmd->ep),
					   DRIME4_USB3_DEPCMDx_CmdAct,
					   1000);
	return res;
}

struct drime4_ss_udc_ep_command udc_epcmd;

static void drime4_ss_udc_ep0_activate(void __iomem *regs)
{
	struct drime4_ss_udc_ep_command *epcmd = &udc_epcmd;
	bool res;

	/* Start New Configuration */
	epcmd->ep = 0;
	epcmd->cmdtyp = DRIME4_USB3_DEPCMDx_CmdTyp_DEPSTARTCFG;
	epcmd->cmdflags = DRIME4_USB3_DEPCMDx_CmdAct;


	res = drime4_ss_udc_issue_cmd(regs, epcmd);
	if (!res)
		uart_puts("Failed to start new configuration\n");

	/* Configure Physical Endpoint 0 */
	epcmd->ep = 0;
	epcmd->param0 = DRIME4_USB3_DEPCMDPAR0x_MPS(0x200);
	epcmd->param1 = DRIME4_USB3_DEPCMDPAR1x_XferNRdyEn |
			DRIME4_USB3_DEPCMDPAR1x_XferCmplEn;
	epcmd->cmdtyp = DRIME4_USB3_DEPCMDx_CmdTyp_DEPCFG;
	epcmd->cmdflags = DRIME4_USB3_DEPCMDx_CmdAct;

	res = drime4_ss_udc_issue_cmd(regs, epcmd);
	if (!res)
		uart_puts("Failed to configure physical EP0\n");

	/* Configure Physical Endpoint 1 */
	epcmd->ep = 1;
	epcmd->param0 = DRIME4_USB3_DEPCMDPAR0x_MPS(0x200);
	epcmd->param1 = DRIME4_USB3_DEPCMDPAR1x_EpDir |
			DRIME4_USB3_DEPCMDPAR1x_XferNRdyEn |
			DRIME4_USB3_DEPCMDPAR1x_XferCmplEn;
	epcmd->cmdtyp = DRIME4_USB3_DEPCMDx_CmdTyp_DEPCFG;
	epcmd->cmdflags = DRIME4_USB3_DEPCMDx_CmdAct;

	res = drime4_ss_udc_issue_cmd(regs, epcmd);
	if (!res)
		uart_puts("Failed to configure physical EP1\n");

	/* Configure Pysical Endpoint 0 Transfer Resource */
	epcmd->ep = 0;
	epcmd->param0 = DRIME4_USB3_DEPCMDPAR0x_NumXferRes(1);
	epcmd->cmdtyp = DRIME4_USB3_DEPCMDx_CmdTyp_DEPXFERCFG;
	epcmd->cmdflags = DRIME4_USB3_DEPCMDx_CmdAct;

	res = drime4_ss_udc_issue_cmd(regs, epcmd);
	if (!res)
		uart_puts("Failed to configure physical EP0 transfer resource\n");

	/* Configure Pysical Endpoint 1 Transfer Resource */
	epcmd->ep = 1;
	epcmd->param0 = DRIME4_USB3_DEPCMDPAR0x_NumXferRes(1);
	epcmd->cmdtyp = DRIME4_USB3_DEPCMDx_CmdTyp_DEPXFERCFG;
	epcmd->cmdflags = DRIME4_USB3_DEPCMDx_CmdAct;

	res = drime4_ss_udc_issue_cmd(regs, epcmd);
	if (!res)
		uart_puts("Failed to configure physical EP1 transfer resource\n");

	/* Enable Physical Endpoints 0 and 1 */
	writel(3, regs + DRIME4_USB3_DALEPENA);
}

#define CONFIG_USB_GADGET_DRIME4_SS_UDC_SSMODE

static void drime4_ss_udc_init(unsigned long event_buff_dma)
{
	void __iomem *regs = (void __iomem *)DRIME4_PA_USB;
	u32 reg;
	u16 release;

	reg = readl(regs + DRIME4_USB3_GSNPSID);
	release = reg & 0xffff;
	//dev_info(udc->dev, "drime4_ss_udc_init - Core ID Number: 0x%04x\n", reg >> 16);
	//dev_info(udc->dev, "drime4_ss_udc_init - Release Number: 0x%04x\n", release);

	/*
	 * WORKAROUND: DWC3 revisions <1.90a have a bug
	 * when The device fails to connect at SuperSpeed
	 * and falls back to high-speed mode which causes
	 * the device to enter in a Connect/Disconnect loop
	 */
	if (release < 0x190a)
		__orr32(regs + DRIME4_USB3_GCTL,
			DRIME4_USB3_GCTL_U2RSTECN);

	writel(DRIME4_USB3_GSBUSCFG0_INCR16BrstEna,
	       regs + DRIME4_USB3_GSBUSCFG0);
	writel(DRIME4_USB3_GSBUSCFG1_BREQLIMIT(3),
	       regs + DRIME4_USB3_GSBUSCFG1);

	/* Event buffer */
	writel(0, regs + DRIME4_USB3_GEVNTADR_63_32(0));
	writel(event_buff_dma,
		regs + DRIME4_USB3_GEVNTADR_31_0(0));
	/* Set Event Buffer size */
	writel(DRIME4_USB3_EVENT_BUFF_BSIZE,
		regs + DRIME4_USB3_GEVNTSIZ(0));

	writel(DRIME4_USB3_DCFG_NumP(1) | DRIME4_USB3_DCFG_PerFrInt(2) |
#if defined(CONFIG_USB_GADGET_DRIME4_SS_UDC_SSMODE)
		   DRIME4_USB3_DCFG_DevSpd(4),
#else
		   DRIME4_USB3_DCFG_DevSpd(0),
#endif
	       regs + DRIME4_USB3_DCFG);

	/* Flush any pending events */
	__orr32(regs + DRIME4_USB3_GEVNTSIZ(0),
		DRIME4_USB3_GEVNTSIZx_EvntIntMask);

	reg = readl(regs + DRIME4_USB3_GEVNTCOUNT(0));
	writel(reg, regs + DRIME4_USB3_GEVNTCOUNT(0));

	__bic32(regs + DRIME4_USB3_GEVNTSIZ(0),
		DRIME4_USB3_GEVNTSIZx_EvntIntMask);

	/* Enable events */
	writel(DRIME4_USB3_DEVTEN_ULStCngEn | DRIME4_USB3_DEVTEN_ConnectDoneEn |
		DRIME4_USB3_DEVTEN_USBRstEn | DRIME4_USB3_DEVTEN_DisconnEvtEn,
		regs + DRIME4_USB3_DEVTEN);

	drime4_ss_udc_ep0_activate(regs);

	/* Start the device controller operation */
	__orr32(regs + DRIME4_USB3_DCTL, DRIME4_USB3_DCTL_Run_Stop);
}

static void ss_udc_handle_interrupt(unsigned int d_irq, unsigned long event_buff_dma)
{
	void __iomem *vic_base = (void __iomem *)DRIME4_VA_VIC(d_irq / 32);
	unsigned int irq = d_irq & 31;
	void __iomem *regs = (void __iomem *)DRIME4_PA_USB;
	int gevntcount;
	u32 event;
	int count = 1000;

	do {
		gevntcount = readl(regs + DRIME4_USB3_GEVNTCOUNT(0)) &
				DRIME4_USB3_GEVNTCOUNTx_EVNTCount_MASK;
		count--;
	} while (gevntcount == 0 && count > 0);

	if (readl(vic_base + VIC_RAW_STATUS) & (1 << irq)) {
		vic_ack_irq(vic_base, d_irq);

		event = *(unsigned long *)event_buff_dma;

		/* We processed 1 event (4 bytes) */
		writel(4, regs + DRIME4_USB3_GEVNTCOUNT(0));
	}
}

static void drime4_ss_udc_start_req(struct swsusp_header *sw_hdr)
{
	void __iomem *regs = (void __iomem *)DRIME4_PA_USB;
	struct drime4_ss_udc_trb *trb = (struct drime4_ss_udc_trb *)(sw_hdr->ep0_trb_dma);
	struct drime4_ss_udc_ep_command *epcmd = &udc_epcmd;
	bool res;
	u8 tri;

	/* Fill TRB */
	trb->buff_ptr_low = (u32) (sw_hdr->ctrl_buff_dma);
	trb->buff_ptr_high = 0;
	trb->param1 = DRIME4_USB3_TRB_BUFSIZ(0x200);  // from xfer_length
	trb->param2 = DRIME4_USB3_TRB_IOC | DRIME4_USB3_TRB_LST |
			DRIME4_USB3_TRB_HWO | DRIME4_USB3_TRB_TRBCTL(2);  // from trb_type

	/* Start Transfer */
	epcmd->ep = 0;
	epcmd->param0 = 0;
	epcmd->param1 = sw_hdr->ep0_trb_dma;
	epcmd->cmdtyp = DRIME4_USB3_DEPCMDx_CmdTyp_DEPSTRTXFER;
	epcmd->cmdflags = DRIME4_USB3_DEPCMDx_CmdAct;

	res = drime4_ss_udc_issue_cmd(regs, epcmd);
	if (!res)
		uart_puts("Failed to start transfer\n");

	tri = (readl(regs + DRIME4_USB3_DEPCMD(epcmd->ep)) >>
				DRIME4_USB3_DEPCMDx_EventParam_SHIFT) &
				DRIME4_USB3_DEPCMDx_XferRscIdx_LIMIT;

	/* Handle Interrupt */
	ss_udc_handle_interrupt(38, sw_hdr->event_buff_dma);
}

static int drime4_ss_udc_start(struct swsusp_header *sw_hdr)
{
	int ret;

	ret = drime4_ss_udc_corereset();
	if (ret) {
//		dev_err(udc->dev, "%s coreset failed\n",
//				udc->gadget.name);
		return ret;
	}

	drime4_ss_udc_init(sw_hdr->event_buff_dma);

	drime4_ss_udc_start_req(sw_hdr);

	return 0;
}

// not used
/*
static void drime4_ss_udc_run_stop(int is_on)
{
	void __iomem *regs = (void __iomem *)DRIME4_PA_USB;
	bool res;

	if (is_on) {

		__orr32(regs + DRIME4_USB3_DCTL,
			DRIME4_USB3_DCTL_Run_Stop);
		res = drime4_ss_udc_poll_bit_clear(regs + DRIME4_USB3_DSTS,
						   DRIME4_USB3_DSTS_DevCtrlHlt,
						   1000);
	} else {

		__bic32(regs + DRIME4_USB3_DCTL,
			DRIME4_USB3_DCTL_Run_Stop);
		res = drime4_ss_udc_poll_bit_set(regs + DRIME4_USB3_DSTS,
						   DRIME4_USB3_DSTS_DevCtrlHlt,
						   1000);
	}

	if (!res)
		uart_puts("Failed Connect by software\n");
}
*/

// not used
/*
static int drime4_ss_udc_pullup(int is_on)
{
	if (is_on)
	{
		drime4_ss_udc_run_stop(is_on);
	}
	else
	{
		drime4_ss_udc_run_stop(is_on);
	}
	return 0;
}
*/

void drime4_init(struct swsusp_header *sw_hdr)
{
//	struct clk clk;
	printf("init\n");

	memset(&udc_epcmd, 0, sizeof(struct drime4_ss_udc_ep_command));

	drime4_ss_udc_start(sw_hdr);

	//drime4_ss_udc_pullup(1);

	/*
	// USB3 CLK DISABLE
	clk.flags = CLK_GCON | CLK_PF_GATE | CLK_PF_RESET;
	clk.con_reg = CLK_REG(GCLKCON1, 6, 1);
	clk.gate_reg = CLK_REG(USB3_CLK_GATE, 0, 1);
	clk.reset_reg = CLK_REG(USB3_CLK_RESET, 0, 1);
	drime4_peri_clk_disable(&clk);
	*/
}

void drime4_melfas_ts_init(void)
{
	printf("melfas ts init\n");
	/* set drive strength */
	drime4_pmx_pcon_set_group(7, 3, 3);

	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO6(5))); 
	drime4_gpio_direction_input(DRIME4_GPIO6(5));
}

/* irq clear/enable/disable functions */
static inline void drime4_i2c_clear_irq(void __iomem *base)
{
	unsigned long tmp;

	tmp = readl(base + DRIME4_I2CCON);
	writel(tmp | DRIME4_I2CCON_IRQCLEAR, base + DRIME4_I2CCON);
}

static void i2c_handle_interrupt(u32 id, unsigned int d_irq)
{
	void __iomem *base = (void __iomem *)DRIME4_PA_I2C_BASE(id);
	void __iomem *vic_base = (void __iomem *)DRIME4_VA_VIC(d_irq / 32);
	unsigned int irq = d_irq & 31;
	unsigned long status;
	unsigned long tmp;

	printf("vic raw status: 0x%x, irq: %d\n", readl(vic_base + VIC_RAW_STATUS), irq);
	if (readl(vic_base + VIC_RAW_STATUS) & (1 << irq)) {
		vic_ack_irq(vic_base, d_irq);

		drime4_i2c_clear_irq(base);

		status = readl(base + DRIME4_I2CSTAT);

		printf("i2c status: 0x%x\n", status);

		tmp = readl(base + DRIME4_I2CCON);
		tmp &= ~DRIME4_I2CCON_IRQPEND;
		writel(tmp, base + DRIME4_I2CCON);
	}
}

static void i2c_init_dev(u32 id, u32 mask, u32 shift, u32 num_groups,
	u32 selector, u32 group, u32 int_hndl_en, u32 d_irq)
{
	struct clk clk;
	void __iomem *base = (void __iomem *)DRIME4_PA_I2C_BASE(id);
	unsigned int pad_val;
	unsigned long i2con = DRIME4_I2CCON_IRQEN | DRIME4_I2CCON_ACKEN;
	u32 i2ccon;

	/* clk enable */
	clk.flags = CLK_PF_GATE | CLK_PF_RESET;
	clk.gate_reg = CLK_REG(I2C_CLK_GATE, shift, mask);
	clk.reset_reg = CLK_REG(I2C_CLK_RESET, shift, mask);
	drime4_peri_clk_enable(&clk);

	pad_val = __raw_readl(DRIME4_VA_PLATFORM_CTRL + I2C_CLK_RESET);
	pad_val &= ~(1 << id);
	__raw_writel(pad_val, DRIME4_VA_PLATFORM_CTRL + I2C_CLK_RESET);

	/* pinmux enable */
	drime4_pmx_enable(num_groups, group, selector);

	/* write slave address */
	writeb(0x10, base + DRIME4_I2CADD);
	writel(i2con, base + DRIME4_I2CCON);

	/* i2c clockrate */
	i2ccon = readl(base + DRIME4_I2CCON);
	i2ccon &= ~(DRIME4_I2CCON_SCALEMASK | DRIME4_I2CCON_TXDIV_256);
	i2ccon |= 0x52;

	printk(KERN_INFO "i2ccon: 0x%x\n", i2ccon);
	writel(i2ccon, base + DRIME4_I2CCON);

	if (int_hndl_en)
		i2c_handle_interrupt(id, d_irq);

	/* clk disable */
//	clk.flags = CLK_PF_GATE;
//	clk.gate_reg = CLK_REG(I2C_CLK_GATE, shift, mask);
//	drime4_peri_clk_disable(&clk);
}

void drime4_i2c_init(void)
{
	printf("i2c init\n");

#ifdef CONFIG_DRIME4_I2C0
	i2c_init_dev(0, 1, 0, 1, 2, 3, 1, 72);
#endif
#ifdef CONFIG_DRIME4_I2C1
	i2c_init_dev(1, 1, 1, 1, 3, 4, 1, 73);
#endif
#ifdef CONFIG_DRIME4_I2C2
	i2c_init_dev(2, 1, 2, 1, 4, 5, 1, 74);
#endif
#ifdef CONFIG_DRIME4_I2C3
	i2c_init_dev(3, 1, 3, 1, 5, 6, 1, 75);
#endif
#ifdef CONFIG_DRIME4_I2C4
	i2c_init_dev(4, 1, 4, 1, 6, 7, 1, 76);
#endif
#ifdef CONFIG_DRIME4_I2C6
	i2c_init_dev(6, 1, 6, 1, 8, 9, 1, 78);
#endif
}

void drime4_muic(void)
{
	printf("drime4_muic\n");
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO6(7)));
	drime4_gpio_direction_input(DRIME4_GPIO6(7));
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO9(4)));
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO9(5)));
	drime4_gpio_direction_output(DRIME4_GPIO9(4), 0);
	drime4_gpio_direction_output(DRIME4_GPIO9(5), 0);
}

void drime4_d4_dr_init(void)
{
	printf("d4 dr init\n");

	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO24(3)));
	drime4_gpio_direction_output(DRIME4_GPIO24(3), 0);
}

static void lcd_panel_spi_init(void)
{
	/**< Main LCD 1 SPI Setting */
	hs_spi_config(0, 0x13, 3, 0x09, 
		SH_SPI_SPEED|SH_SPI_BPW|SH_SPI_WAVEMODE|SH_SPI_WAITTIME|SH_SPI_INVERT|SH_SPI_BURST, 
		D4_SPI_TRAN_BURST_ON, 0, 4, 7, 1, 28, 22);
}

#ifdef CONFIG_PROJECT_NX2000

/**< LCD panel control value */

static const unsigned short panel_init_set_address_mode_table[] = {
		0x036,
		0x10A
};

static const unsigned short panel_init_manufacturer_command_table[] = {
		0x0B0,
		0x100
};

static const unsigned short panel_init_panel_driving_table[] = {
		0x0C0,
		0x128, 0x108
};

static const unsigned short panel_init_score_control_table[] = {
		0x0C1,
		0x101, 0x130, 0x115, 0x105, 0x122
};

static const unsigned short panel_init_gate_interface_table[] = {
		0x0C4,
		0x110, 0x101, 0x100
};

static const unsigned short panel_init_display_h_timming_table[] = {
		0x0C5,
		0x106, 0x155, 0x103, 0x107, 0x10B, 0x133, 0x100, 0x101, 0x103
};

static const unsigned short panel_init_rgb_sync_option_table[] = {
		0x0C6,
		0x101
};

static const unsigned short panel_init_gamma_set_red_table[] = {
		0x0C8,
		0x100, 0x17A, 0x109, 0x111, 0x11F, 0x127, 0x127, 0x12E, 0x12E, 0x138, 
		0x145, 0x146, 0x148, 0x146, 0x14F, 0x15A, 0x15A, 0x15D, 0x13C, 0x100,
		0x17A, 0x109, 0x111, 0x11F, 0x127, 0x127, 0x12E, 0x12E, 0x138, 0x145, 
		0x146, 0x148, 0x146, 0x14F, 0x15A, 0x15A, 0x15D, 0x13C
};

static const unsigned short panel_init_gamma_set_green_table[] = {
		0x0C9,
		0x100, 0x141, 0x113, 0x120, 0x134, 0x141, 0x144, 0x146, 0x14A, 0x154, 
		0x15C, 0x15D, 0x15D, 0x15A, 0x15E, 0x165, 0x164, 0x165, 0x13E, 0x100,
		0x141, 0x113, 0x120, 0x134, 0x141, 0x144, 0x146, 0x14A, 0x154, 0x15C, 
		0x15D, 0x15D, 0x15A, 0x15E, 0x165, 0x164, 0x165, 0x13E
};

static const unsigned short panel_init_gamma_set_blue_table[] = {
		0x0CA,
		0x100, 0x128, 0x115, 0x125, 0x13B, 0x14A, 0x14D, 0x150, 0x154, 0x15E, 
		0x166, 0x166, 0x166, 0x162, 0x167, 0x16B, 0x169, 0x168, 0x140, 0x100,
		0x128, 0x115, 0x125, 0x13B, 0x14A, 0x14D, 0x150, 0x154, 0x15E, 0x166, 
		0x166, 0x166, 0x162, 0x167, 0x16B, 0x169, 0x168, 0x140
};

static const unsigned short panel_init_bias_current_control_table[] = {
		0x0D1,
		0x133, 0x113
};

static const unsigned short panel_init_ddv_control_table[] = {
		0x0D2,
		0x111, 0x100, 0x100
};


static const unsigned short panel_init_gamma_control_ref_table[] = {
		0x0D3,
		0x14F, 0x14E
};

static const unsigned short panel_vcomdc_control_table[] = {
		0x0D4,
		0x157, 0x157
};

static const unsigned short panel_init_dcdc_control_table[] = {
		0x0D5,
		0x12F, 0x111, 0x11E, 0x146
};


static const unsigned short panel_init_vcl_control_table[] = {
		0x0D6,
		0x111, 0x10A	
};

static const unsigned short nvm_load1_table[] = {
		0x0F8,
		0x101, 0x1F5, 0x1F2, 0x171, 0x144	
};

static const unsigned short nvm_load2_table[] = {
		0x0FC,
		0x100, 0x108	
};


#else

#if 0
static const unsigned short dynamic_elvss_on[] = {
		0x0B1,
		0x10D
};

/**< LCD panel control value */
static const unsigned char panel_display_ctrl_table[] = {
	0x0A, 0x03, 0x01, 0xF8, 0x02, 0x51, 0x03, 0x1B, 0x04, 0x40, 0x05, 0x40,
	0x06, 0x40, 0x07, 0x40, 0x08, 0x40, 0x09, 0x40, 0x0B, 0x77, 0x0C, 0xCC,
	0x0D, 0xCC, 0x0E, 0xAC, 0x0F, 0x8A, 0x10, 0x0A, 0x11, 0xCC, 0x12, 0xCC,
	0x13, 0xAC, 0x14, 0x8A, 0x15, 0x0A, 0x16, 0xCC, 0x17, 0xCC, 0x18, 0xAC,
	0x19, 0x8A, 0x1A, 0x0A, ENDDEF, 0x00
};
#endif

static const unsigned short panel_condition_set_table[] = {
		0x0F8,
		0x101, 0x127, 0x127, 0x107, 0x107, 0x154, 0x19F, 0x163, 0x186, 0x11A,
		0x133, 0x10D, 0x100, 0x100
};

static const unsigned short display_condition_1_set_table[] = {
		0x0F2,
		0x102, 0x103, 0x137, 0x11C, 0x111 /**< VBP:3, VHB:55, HBP:28, HFP:17 */
};

static const unsigned short display_condition_2_set_table[] = {
		0x0F7,
		0x100, 0x100, 0x120
};

static const unsigned short gamma_set_table[] = {
		0x0FA, //270ccd 
        0x102, 0x117, 0x113, 0x115,	0x1CF, 0x1C9, 0x1C7, 0x1CA,	0x1CC, 0x1C4, 0x1BE,
        0x1BF, 0x1BA, 0x1C8, 0x1CA,	0x1C5, 0x100, 0x1B5, 0x100,	0x1AB, 0x100, 0x1D5
};

static const unsigned short gamma_update_table[] = {
		0x0FA,
		0x103
};

static const unsigned short etc_condition_1_table[] = {
		0x0F6,
		0x100, 0x18E, 0x10F
};

static const unsigned short etc_condition_2_table[] = {
		0x0B3,
		0x10C
};

static const unsigned short etc_condition_3_table[] = {
		0x0B5,
		0x108, 0x108, 0x108, 0x108, 0x110, 0x110, 0x120, 0x120, 0x12E, 0x119,
		0x12E, 0x127, 0x121, 0x11E, 0x11A, 0x119, 0x12C, 0x127, 0x124, 0x121,
		0x13B, 0x134, 0x130, 0x12C, 0x128, 0x126, 0x124, 0x122, 0x121, 0x11F,
		0x11E, 0x11C
};

static const unsigned short etc_condition_4_table[] = {
		0x0B6,
		0x100, 0x100, 0x111, 0x122, 0x133, 0x144, 0x144, 0x144, 0x155, 0x155,
		0x166, 0x166, 0x166, 0x166, 0x166, 0x166
};

static const unsigned short etc_condition_5_table[] = {
		0x0B7,
		0x108, 0x108, 0x108, 0x108, 0x110, 0x110, 0x120, 0x120, 0x12E, 0x119,
		0x12E, 0x127, 0x121, 0x11E, 0x11A, 0x119, 0x12C, 0x127, 0x124, 0x121,
		0x13B, 0x134, 0x130, 0x12C, 0x128, 0x126, 0x124, 0x122, 0x121, 0x11F,
		0x11E, 0x11C
};

static const unsigned short etc_condition_6_table[] = {
		0x0B8,
		0x100, 0x100, 0x111, 0x122, 0x133, 0x144, 0x144, 0x144, 0x155, 0x155,
		0x166, 0x166, 0x166, 0x166, 0x166, 0x166
};

static const unsigned short etc_condition_7_table[] = {
		0x0B9,
		0x108, 0x108, 0x108, 0x108, 0x110, 0x110, 0x120, 0x120, 0x12E, 0x119,
		0x12E, 0x127, 0x121, 0x11E, 0x11A, 0x119, 0x12C, 0x127, 0x124, 0x121,
		0x13B, 0x134, 0x130, 0x12C, 0x128, 0x126, 0x124, 0x122, 0x121, 0x11F,
		0x11E, 0x11C
};

static const unsigned short etc_condition_8_table[] = {
		0x0BA,
		0x100, 0x100, 0x111, 0x122, 0x133, 0x144, 0x144, 0x144, 0x155, 0x155,
		0x166, 0x166, 0x166, 0x166, 0x166, 0x166
};

static const unsigned short dynamic_elvss_off[] = {
		0x0B1,
		0x10A
};
#endif

#if 0

static int d4_ht_pwm_get_conf_value(void __iomem *base,
		struct pwm_conf_value *setval)
{
	unsigned int period, duty, prescale;
	unsigned int val;

	if (setval->fre_type > HTPWM_TYPE2)
		return -EINVAL;

	/* hard coded */
	prescale = 0xc;
	period = 0xf062;
	duty = 0x0;

	if (setval->fre_type == HTPWM_TYPE1) {
		val = __raw_readl(base + PWM_CH_PRE);
		PWM_CH_PRE_SET1(val, prescale);
		__raw_writel(val, base + PWM_CH_PRE);

		val = __raw_readl(base + PWM_CH_CYCLE1);
		PWM_CH_CYCLE1_PERIOD(val, period);
		PWM_CH_CYCLE1_DUTY(val, duty);
		__raw_writel(val, base + PWM_CH_CYCLE1);

	} else {
		val = __raw_readl(base + PWM_CH_PRE);
		PWM_CH_PRE_SET2(val, prescale);
		__raw_writel(val, base + PWM_CH_PRE);

		val = __raw_readl(base + PWM_CH_CYCLE2);
		PWM_CH_CYCLE2_PERIOD(val, period);
		PWM_CH_CYCLE2_DUTY(val, duty);
		__raw_writel(val, base + PWM_CH_CYCLE2);
	}
	return 0;
}

static int d4_ht_pwm_config(int _pwm_no, struct ht_pwm_conf_info *pwm_info)
{
	void __iomem *base = (void __iomem *)(DRIME4_PA_PWM + D4_PWM_ADD_OFFSET(_pwm_no));

	struct ht_pwm_conf_info *ch = pwm_info;
	struct pwm_conf_value conf_freq1, conf_freq2;

	unsigned int ctrl, conf, val;

/*
	if (ch->opmode > CONTINUE_PULSE)
		return -EINVAL;
*/
	/* Channel Stop & Control Register Clear */
	__raw_writel(PWM_DISABLE, base + PWM_CH_CTRL);
	__raw_writel(PWM_DISABLE, base + PWM_CH_CONFIG);
	__raw_writel(PWM_DISABLE, base + PWM_CH_PRE);
	__raw_writel(PWM_DISABLE, base + PWM_CH_CYCLE1);
	__raw_writel(PWM_DISABLE, base + PWM_CH_CYCLE2);

	ctrl = 0;
	conf = 0;

	switch (ch->opmode) {
	case CONTINUE_PULSE:
		conf_freq1.duty_sec = ch->freq1.duty;
		conf_freq1.period_sec = ch->freq1.period;
		conf_freq1.fre_type = HTPWM_TYPE1;
		d4_ht_pwm_get_conf_value(base, &conf_freq1);
		PWM_CH_CTRL_CONTINUE(ctrl, PWM_ENABLE);
		__raw_writel(ctrl, base + PWM_CH_CTRL);
		break;
	case MIX_PULSE:
		conf_freq1.duty_sec = ch->freq1.duty;
		conf_freq1.period_sec = ch->freq1.period;
		conf_freq1.fre_type = HTPWM_TYPE1;
		d4_ht_pwm_get_conf_value(base, &conf_freq1);
		PWM_CH_CONFIG_NUM_CYCLE1(conf, ch->freq1.count);
		conf_freq2.duty_sec = ch->freq2.duty;
		conf_freq2.period_sec = ch->freq2.period;
		conf_freq2.fre_type = HTPWM_TYPE2;
		d4_ht_pwm_get_conf_value(base, &conf_freq2);
		PWM_CH_CONFIG_NUM_CYCLE2(conf, ch->freq2.count);
		break;
	case ONETYPE_PULSE:
		conf_freq2.duty_sec = ch->freq2.duty;
		conf_freq2.period_sec = ch->freq2.period;
		conf_freq2.fre_type = HTPWM_TYPE2;
		d4_ht_pwm_get_conf_value(base, &conf_freq2);
		PWM_CH_CONFIG_NUM_CYCLE2(conf, ch->freq2.count);
		break;

	default:
		break;
	}

	if (ch->ivt_time == INVERT_CONFIG) {
		val = __raw_readl(base + PWM_CH_CTRL);
		PWM_CH_CTRL_INVERT(val, ch->invert);
		__raw_writel(val, base + PWM_CH_CTRL);
	}

	PWM_CH_CONFIG_MODE0(conf, ch->starttype);
	PWM_CH_CONFIG_MODE1(conf, ch->resource);
	PWM_CH_CONFIG_MODE2(conf, ch->trigtype);

	if (ch->invert == INVERT_ON)
		PWM_CH_CONFIG_MODE3(conf, ~ch->endtype);
	else
		PWM_CH_CONFIG_MODE3(conf, ch->endtype);

	__raw_writel(conf, base + PWM_CH_CONFIG);
	return 0;
}

static void d4_ht_pwm_int_set(void __iomem *base, enum ht_pwm_int_enable_type int_type)
{
	unsigned int val;

	val = __raw_readl(base + PWM_CH_CONFIG);

	switch (int_type) {
	case ALL_PERIOD:
		PWM_CH_CONFIG_INTEN1(val, PWM_ENABLE);
		PWM_CH_CONFIG_INTEN2(val, PWM_ENABLE);
		PWM_CH_CONFIG_INTEN(val, PWM_ENABLE);
		break;
	case MIX_FIRST_PERIOD:
		PWM_CH_CONFIG_INTEN1(val, PWM_ENABLE);
		PWM_CH_CONFIG_INTEN(val, PWM_ENABLE);
		break;
	case MIX_SECOND_PERIOD:
		PWM_CH_CONFIG_INTEN2(val, PWM_ENABLE);
		PWM_CH_CONFIG_INTEN(val, PWM_ENABLE);
		break;
	case MIX_LAST_END:
		PWM_CH_CONFIG_INTEN(val, PWM_ENABLE);
		break;
	case NOT_USED:
		PWM_CH_CONFIG_INTEN(val, PWM_DISABLE);
		PWM_CH_CONFIG_INTEN1(val, PWM_DISABLE);
		PWM_CH_CONFIG_INTEN2(val, PWM_DISABLE);
		break;
	default:
		break;
	}
	__raw_writel(val, base + PWM_CH_CONFIG);
}

static void d4_ht_pwm_enable(int _pwm_no, struct ht_pwm_conf_info *ch)
{
	void __iomem *base = (void __iomem *)(DRIME4_PA_PWM + D4_PWM_ADD_OFFSET(_pwm_no));
	unsigned int val;

	val = 0;

	val = __raw_readl(base + PWM_CH_CTRL);
	PWM_CH_CTRL_INTCLEAR(val, PWM_ENABLE);

	__raw_writel(val, base + PWM_CH_CTRL);

	d4_ht_pwm_int_set(base, NOT_USED);


	val = __raw_readl(base + PWM_CH_CTRL);

	if (ch->ivt_time == INVERT_START) {
		PWM_CH_CTRL_INVERT(val, ch->invert);
	}

	PWM_CH_CTRL_START(val, PWM_ENABLE);
	__raw_writel(val, base + PWM_CH_CTRL);
}

static struct ht_pwm_conf_info pwm_setup;


struct ht_pwm_device *pwm13;

static void d4_ht_pwm_pad_set(unsigned int val)
{
	if (val == 1) {
		drime4_pmx_enable(1, 51, 45);
	} else {
//		drime4_pmx_gpio_request_enable(72);
	}
}

static void mlcd_1_ctrl_bl_on(void)
{
	/*
	 * LCD_BL_ON
	 */
	/* assume pwm13 */
	d4_ht_pwm_pad_set(0);
	d4_ht_pwm_pad_set(1);

	memset(&pwm_setup, 0, sizeof(struct ht_pwm_conf_info));
	pwm_setup.opmode = CONTINUE_PULSE;
	pwm_setup.trigtype = SW_TRIGGER;
	pwm_setup.freq1.period = 6000000;
	pwm_setup.freq1.duty = 0;
	pwm_setup.freq1.count = 0;

	d4_ht_pwm_config(13, &pwm_setup);
	d4_ht_pwm_enable(13, &pwm_setup);
}
#endif

static int mlcd_set_table_value(const unsigned short * wbuf, unsigned int param_cnt)
{
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI0;
	int ret = 0;
	ret = hs_spi_polling_write(base, (void *)wbuf, (param_cnt), 9);

	return ret;
}
#define CALC_PARAM_CNT(x)	((sizeof(x) + 1) / 2)

void drime4_mlcd_1_panel_init(void)
{
	unsigned short set_value = 0;
	
	/**< Main LCD1 SPI init */
	lcd_panel_spi_init();

#ifdef CONFIG_PROJECT_NX2000
	printf("mlcd 1 reset\n");
	m_delay(10);
	drime4_gpio_direction_output(DRIME4_GPIO0(7), 1);	
	m_delay(10);

	mlcd_set_table_value(panel_init_set_address_mode_table, CALC_PARAM_CNT(panel_init_set_address_mode_table));
	mlcd_set_table_value(panel_init_manufacturer_command_table, CALC_PARAM_CNT(panel_init_manufacturer_command_table));
	mlcd_set_table_value(panel_init_panel_driving_table, CALC_PARAM_CNT(panel_init_panel_driving_table));
	mlcd_set_table_value(panel_init_score_control_table, CALC_PARAM_CNT(panel_init_score_control_table));
	mlcd_set_table_value(panel_init_gate_interface_table, CALC_PARAM_CNT(panel_init_gate_interface_table));
	mlcd_set_table_value(panel_init_display_h_timming_table, CALC_PARAM_CNT(panel_init_display_h_timming_table));
	mlcd_set_table_value(panel_init_rgb_sync_option_table, CALC_PARAM_CNT(panel_init_rgb_sync_option_table));
	mlcd_set_table_value(panel_init_gamma_set_red_table, CALC_PARAM_CNT(panel_init_gamma_set_red_table));
	mlcd_set_table_value(panel_init_gamma_set_green_table, CALC_PARAM_CNT(panel_init_gamma_set_green_table));
	mlcd_set_table_value(panel_init_gamma_set_blue_table, CALC_PARAM_CNT(panel_init_gamma_set_blue_table));
	mlcd_set_table_value(panel_init_bias_current_control_table, CALC_PARAM_CNT(panel_init_bias_current_control_table));
	mlcd_set_table_value(panel_init_ddv_control_table, CALC_PARAM_CNT(panel_init_ddv_control_table));
	mlcd_set_table_value(panel_init_gamma_control_ref_table, CALC_PARAM_CNT(panel_init_gamma_control_ref_table)); 
	mlcd_set_table_value(panel_init_dcdc_control_table, CALC_PARAM_CNT(panel_init_dcdc_control_table));
	mlcd_set_table_value(panel_init_vcl_control_table, CALC_PARAM_CNT(panel_init_vcl_control_table));


	/**< Sleep out */
	set_value = 0x011;
	mlcd_set_table_value(&set_value, 1);

	m_delay(10);
	
	/**< NVM load */

	mlcd_set_table_value(nvm_load1_table, CALC_PARAM_CNT(nvm_load1_table));
	mlcd_set_table_value(nvm_load2_table, CALC_PARAM_CNT(nvm_load2_table));
	
	m_delay(120);
	
	set_value = 0x029;
	mlcd_set_table_value(&set_value, 1);	
	
#else	
	mlcd_set_table_value(panel_condition_set_table, CALC_PARAM_CNT(panel_condition_set_table));

	mlcd_set_table_value(display_condition_1_set_table, CALC_PARAM_CNT(display_condition_1_set_table));
	mlcd_set_table_value(display_condition_2_set_table, CALC_PARAM_CNT(display_condition_2_set_table));

	/**< Gamma Setting */
	mlcd_set_table_value(gamma_set_table, CALC_PARAM_CNT(gamma_set_table));
	mlcd_set_table_value(gamma_update_table, CALC_PARAM_CNT(gamma_update_table));

	mlcd_set_table_value(etc_condition_1_table, CALC_PARAM_CNT(etc_condition_1_table));
	mlcd_set_table_value(etc_condition_2_table, CALC_PARAM_CNT(etc_condition_2_table));
	mlcd_set_table_value(etc_condition_3_table, CALC_PARAM_CNT(etc_condition_3_table));
	mlcd_set_table_value(etc_condition_4_table, CALC_PARAM_CNT(etc_condition_4_table));
	mlcd_set_table_value(etc_condition_5_table, CALC_PARAM_CNT(etc_condition_5_table));
	mlcd_set_table_value(etc_condition_6_table, CALC_PARAM_CNT(etc_condition_6_table));
	mlcd_set_table_value(etc_condition_7_table, CALC_PARAM_CNT(etc_condition_7_table));
	mlcd_set_table_value(etc_condition_8_table, CALC_PARAM_CNT(etc_condition_8_table));

	/**< ELVSS Setting */
	#if 1
		/**< ELVSS OFF */
	mlcd_set_table_value(dynamic_elvss_off, CALC_PARAM_CNT(dynamic_elvss_off));
	/**< Sleep out */
	set_value = 0x011;
	mlcd_set_table_value(&set_value, 1);
	#else
		/**< ELVSS ON */
	mlcd_set_table_value(dynamic_elvss_210_300_table, CALC_PARAM_CNT(dynamic_elvss_210_300_table));
	mlcd_set_table_value(dynamic_elvss_on, CALC_PARAM_CNT(dynamic_elvss_on));
	#endif
#endif

}

void drime4_mlcd_1_pcon_set(void)
{
	printf("mlcd 1 pcon ste\n");
	/* set drive strength */
	drime4_pmx_pcon_set_group(28, 3, 2);	// spi0 strength
#ifdef CONFIG_PROJECT_NX2000
	drime4_pmx_pcon_set_group(60, 3, 0);	// mlcd strength
#else
	drime4_pmx_pcon_set_group(60, 3, 3);	// mlcd strength
#endif
}

void drime4_sensor_init(void)
{
	struct clk clk;

	printf("sensor init\n");

	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO24(5)));
	drime4_gpio_direction_output(DRIME4_GPIO24(5), 1);

	/* clk setrate */
	clk.freq_reg = CLK_REG(GCLKSEL4, 0x14, 0xf);
	drime4_peri_clk_setrate(&clk, 0x7);

#if defined CONFIG_DRIME4_REAL_BOARD
	hs_spi_config(5, 0x12, 0, 0x20, 0x3f, D4_SPI_TRAN_BURST_OFF, 0, 142, 145, 1, 33, 27);
#else
	hs_spi_config(7, 0x12, 0, 0x20, 0x3f, D4_SPI_TRAN_BURST_OFF, 0, 142, 145, 1, 33, 27);  // correct ??
#endif
}

void drime4_nx_lens_comm_init(void)
{
	//uart_puts("drime4_nx_lens_comm_init()\n");

	/*
	 * initialize gpio
	 */

	/* GPIO_LENS_DET */
	drime4_gpio_irq_type(DRIME4_GPIO11(0), IRQ_TYPE_EDGE_BOTH);
	drime4_gpio_irq_disable(DRIME4_GPIO11(0));

	/* GPIO_LENS_RB */
	drime4_gpio_irq_type(DRIME4_GPIO6(6), IRQ_TYPE_EDGE_BOTH);
	drime4_gpio_irq_disable(DRIME4_GPIO6(6));
	
	/* GPIO_LENS_3_3V_ON */
	drime4_gpio_direction_output(DRIME4_GPIO25(1), 0);
	/* GPIO_LENS_5_0V_ON */
	drime4_gpio_direction_output(DRIME4_GPIO25(2), 0);
	
	/* GPIO_LENS_RB */
	drime4_gpio_direction_input(DRIME4_GPIO6(6));
		
	/* GPIO_LENS_DET */
	drime4_gpio_direction_input(DRIME4_GPIO11(0));

	/* GPIO_LENS_SYNC_EN1 */
	drime4_gpio_direction_output(DRIME4_GPIO23(7), 0);

	/* GPIO_LENS_SYNC_EN2 */
	drime4_gpio_direction_output(DRIME4_GPIO24(0), 0);

	/* GPIO_LENS_SCK */	
//	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO10(0)));
	drime4_gpio_direction_output(DRIME4_GPIO10(0), 0);
	/* GPIO_LENS_DIN */
//	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO10(1)));
	drime4_gpio_direction_output(DRIME4_GPIO10(1), 0);
	/* GPIO_LENS_DOUT */
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO10(2)));
	drime4_gpio_direction_output(DRIME4_GPIO10(2), 0);
}

void drime4_bma222_init(void)
{
	printf("bma222 init\n");

	hs_spi_config(3, 0x37, 3, 0x10, 0x3f, D4_SPI_TRAN_BURST_OFF, 0, 134, 137, 1, 31, 25);
}

void drime4_str_ctrl_init(void)
{
	printf("str ctrl init\n");

	hs_spi_config(4, 0x36, 3, 8, 0x7f, D4_SPI_TRAN_BURST_ON, 0xb000009a, 138, 141, 1, 32, 26);

	/* det */
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO7(0)));
	drime4_gpio_direction_input(DRIME4_GPIO7(0));

	/* trig */	
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO5(5)));
	drime4_gpio_direction_output(DRIME4_GPIO5(5), 0);

	/* vccon */
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO24(6)));
	drime4_gpio_direction_output(DRIME4_GPIO24(6), 0);
}

static int drime4_nand_setrate(void __iomem *base)
{
	int tacls_max = 8;
	int tacls, twrph0, twrph1;
	unsigned long set, cfg, mask;
	unsigned long flags;

	tacls = 1;
	twrph0 = 4;
	twrph1 = 2;

	mask = (DRIME4_NFCONF_TACLS(tacls_max - 1) |
		DRIME4_NFCONF_PAGE_SIZE |
		DRIME4_NFCONF_NANDBOOT |
		DRIME4_NFCONF_BUSWIDTH |
		DRIME4_NFCONF_LSG_LENGTH |
		DRIME4_NFCONF_ECC_TYPE_MASK |
		DRIME4_NFCONF_TWRPH0(7) |
		DRIME4_NFCONF_TWRPH1(7));

	set = DRIME4_NFCONF_TACLS(tacls - 1);
	set |= DRIME4_NFCONF_TWRPH0(twrph0 - 1);
	set |= DRIME4_NFCONF_TWRPH1(twrph1 - 1);
	set |= DRIME4_NFCONF_ADDR_CYCLE;

	local_irq_save(flags);

	cfg = __raw_readl(base + DRIME4_NFCONF);
	cfg &= ~mask;
	cfg |= set;

	__raw_writel(cfg, base + DRIME4_NFCONF);

	local_irq_restore(flags);

	return 0;
}

static int drime4_nand_inithw(void __iomem *base)
{
	int ret;
	uint32_t conf;
	uint32_t ctrl;

	ret = drime4_nand_setrate(base);

	if (ret < 0)
		return ret;

	conf = __raw_readl(base + DRIME4_NFCONF);
	ctrl = __raw_readl(base + DRIME4_NFCONT);

	conf |= (DRIME4_NFCONF_ECC_TYPE(DRIME4_NFECC_MLC4BIT)
		| DRIME4_NFCONF_MLCFLASH
		| DRIME4_NFCONF_BUSWIDTH_8);


	ctrl = (DRIME4_NFCONT_ECCEN_INT
		| DRIME4_NFCONT_ILLEGALACC_EN
		| DRIME4_NFCONT_RNBINT_EN
		| DRIME4_NFCONT_nFCE3
		| DRIME4_NFCONT_nFCE2
		| DRIME4_NFCONT_nFCE1
		| DRIME4_NFCONT_ENABLE);

	__raw_writel(conf, base + DRIME4_NFCONF);
	__raw_writel(ctrl, base + DRIME4_NFCONT);

	return 0;
}

void drime4_nand_init(void)
{
	struct clk clk;
	void __iomem *base = (void __iomem *)DRIME4_PA_NFCON;
	int err = 0;

	printf("nand init\n");

	/* clk enable */
	clk.flags = CLK_PF_GATE;
	clk.gate_reg = CLK_REG(NAND_CLK_GATE, 0, 1);
	drime4_peri_clk_enable(&clk);

	/* initialize the hardware */
	err = drime4_nand_inithw(base);
	if (err != 0)
		uart_puts("nand hw init error !!\n");

	/* nand init chip */
//	drime4_pmx_pcon_set_group(61, 3, 3);
}

void drime4_nand_suspend(void)
{
	struct clk clk;
	void __iomem *base = (void __iomem *)DRIME4_PA_NFCON;
	unsigned long save_sel;
	int sel_bit = DRIME4_NFCONT_nCE;

	printf("nand suspend\n");

	save_sel = readl(base + DRIME4_NFCONT);
	writel(save_sel | sel_bit, base + DRIME4_NFCONT);

	/* clk disable */
	clk.flags = CLK_PF_GATE;
	clk.gate_reg = CLK_REG(NAND_CLK_GATE, 0, 1);
	drime4_peri_clk_disable(&clk);
}

void drime4_pp_core_init(void)
{
	struct clk clk;

	printf("pp core init\n");

	/* clk enable */
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0x10, 1);
	drime4_peri_clk_enable(&clk);

	/* clk setrate */
	clk.freq_reg = CLK_REG(GCLKSEL2, 0x8, 0x1f);
	drime4_peri_clk_setrate(&clk, 0x1);
}

void drime4_pp_ssif_init(void)
{
	struct clk clk;

	printf("pp ssif init\n");

	/* pinmux enable (from pp_ssif_probe) */
	drime4_pmx_enable(1, 57, 51);

	/* clk enable (from pp_ssif_ioctl_probe) */
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0xf, 1);
	drime4_peri_clk_enable(&clk);
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0xe, 1);
	drime4_peri_clk_enable(&clk);
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0xa, 1);
	drime4_peri_clk_enable(&clk);
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0xb, 1);
	drime4_peri_clk_enable(&clk);
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0xc, 1);
	drime4_peri_clk_enable(&clk);
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0xd, 1);
	drime4_peri_clk_enable(&clk);

	/* set rate */
	clk.freq_reg = CLK_REG(GCLKSEL4, 0x14, 0xf);
	drime4_peri_clk_setrate(&clk, 0x7);

	/* set parent */
	clk.freq_reg = CLK_REG(GCLKSEL4, 0x10, 0xf);
	drime4_peri_clk_setrate(&clk, 0xc);
	clk.freq_reg = CLK_REG(GCLKSEL4, 0x0, 0xf);
	drime4_peri_clk_setrate(&clk, 0x4);
	clk.freq_reg = CLK_REG(GCLKSEL4, 0x4, 0xf);
	drime4_peri_clk_setrate(&clk, 0x4);
	clk.freq_reg = CLK_REG(GCLKSEL4, 0x8, 0xf);
	drime4_peri_clk_setrate(&clk, 0x4);
	clk.freq_reg = CLK_REG(GCLKSEL4, 0xc, 0xf);
	drime4_peri_clk_setrate(&clk, 0x4);
}

void drime4_ipcs_init(void)
{
	struct clk clk;

	printf("ipcs init\n");

	/* clk enable */
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0x12, 1);
	drime4_peri_clk_enable(&clk);

	/* clk setrate */
	clk.freq_reg = CLK_REG(GCLKSEL2, 0x18, 0x1f);
	drime4_peri_clk_setrate(&clk, 0x0);
}

void drime4_ipcm_init(void)
{
	struct clk clk;

	printf("ipcm init\n");

	/* clk enable */
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0x11, 1);
	drime4_peri_clk_enable(&clk);

	/* clk setrate */
	clk.freq_reg = CLK_REG(GCLKSEL2, 0x10, 0x1f);
	drime4_peri_clk_setrate(&clk, 0x1);
}

static void ep_top_path_init(void)
{
	unsigned int value;
	void __iomem *reg_base_top = (void __iomem *)DRIME4_PA_EP;

	value = 0x1ff;
	WRITE_EPTOP_REG(reg_base_top, D4_EP_TOP_SW_RESET, value);
	WRITE_EPTOP_REG(reg_base_top, D4_EP_TOP_IP_SINIT, value);
}

void drime4_ep_init(void)
{
	struct clk clk;

	printf("ep init\n");

	/* clk enable */
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0x13, 1);
	drime4_peri_clk_enable(&clk);

	ep_top_path_init();
}

void drime4_jpeg_init(void)
{
	struct clk clk;

	printf("jpeg init\n");

	/* clk enable */
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0x9, 1);
	drime4_peri_clk_enable(&clk);
}

void drime4_bayer_init(void)
{
	struct clk clk;

	printf("bayer init\n");

	/* clk enable */
	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 0x14, 1);
	drime4_peri_clk_enable(&clk);

	/* clk setrate */
	clk.freq_reg = CLK_REG(GCLKSEL3, 4, 0xf);
	drime4_peri_clk_setrate(&clk, 0);
}

void drime4_mfc_init(void)
{
	struct clk clk;

	printf("mfc init\n");

	/* clk setrate */
	clk.freq_reg = CLK_REG(GCLKSEL2, 0, 0xf);
	drime4_peri_clk_setrate(&clk, 9);
}

static int mci_wait_reset(void __iomem *base)
{
	unsigned long timeout = 1;
	unsigned int ctrl, status;

	mci_writel(base, CTRL, SDMMC_CTRL_RESET_ALL);

	/* wait till resets clear */
	do {
		ctrl = mci_readl(base, CTRL);
		if (!(ctrl & SDMMC_CTRL_RESET_ALL)) {
			status = mci_readl(base, STATUS);
			if (!(status & SDMMC_DATA_BUSY))
				return 1;
			else
				mci_writel(base, CTRL, SDMMC_CTRL_RESET_ALL);
		}
	} while (timeout);

	return 0;
}

void drime4_sdmmc_init(unsigned long sdmmc_dma)
{
#if 1
	/* from pin_config_group_set */
	drime4_pmx_pcon_set_group(0, 3, 3);
#else
	struct clk clk;
	unsigned int reg;
	void __iomem *base = (void __iomem *)DRIME4_PA_SD0;

	//uart_puts("drime4_sdmmc_init()\n");

	/* from sdmmc_init */
	/* clk enable */
	clk.flags = CLK_GCON | CLK_PF_GATE;
	clk.con_reg = CLK_REG(GCLKCON1, 0, 1);
	clk.gate_reg = CLK_REG(SD_CLK_GATE, 0, 1);
	drime4_peri_clk_enable(&clk);

	/* clk setrate */
	clk.freq_reg = CLK_REG(GCLKSEL1, 0xc, 0x7);
	drime4_peri_clk_setrate(&clk, 0);

	/* from sdmmc_set_clk_phase */
	reg = readl(DRIME4_VA_SD_CFG);
	reg &= (~(1<<31));
	writel(reg, DRIME4_VA_SD_CFG);

	reg = readl(DRIME4_VA_SD_CFG);
	reg |= ((1<<31) | (0<<4) | 2);
	writel(reg, DRIME4_VA_SD_CFG);

	/* from pin_config_group_set */
	drime4_pmx_pcon_set_group(0, 3, 3);

	/* idmac init */
	/* Mask out interrupts - get Tx & Rx complete only */
	mci_writel(base, IDINTEN, SDMMC_IDMAC_INT_NI | SDMMC_IDMAC_INT_RI |
		   SDMMC_IDMAC_INT_TI);

	/* Set the descriptor base address */
	mci_writel(base, DBADDR, sdmmc_dma);

	/* Reset all blocks */
	if (!mci_wait_reset(base)) {
		printf("mci wait reset error\n");
		return;
	}

	/* Clear the interrupts for the host controller */
	mci_writel(base, RINTSTS, 0xFFFFFFFF);
	mci_writel(base, INTMASK, 0); /* disable all mmc interrupt first */

	/* Put in max timeout */
	mci_writel(base, TMOUT, 0xFFFFFFFF);

	/*
	 * FIFO threshold settings	RxMark	= fifo_size / 2 - 1,
	 *							Tx Mark = fifo_size / 2 DMA Size = 8
	 */
	mci_writel(base, FIFOTH, 0x303f0040);

	/* disable clock to CIU */
	mci_writel(base, CLKENA, 0);
	mci_writel(base, CLKSRC, 0);
#endif
}

void drime4_sdio_init(unsigned long sdio_dma)
{
	struct clk clk;
	unsigned int reg;
	void __iomem *base = (void __iomem *)DRIME4_PA_SD1;

	printf("sdio init\n");

	/* from sdio_init */
	/* clk enable */
	clk.flags = CLK_GCON | CLK_PF_GATE;
	clk.con_reg = CLK_REG(GCLKCON1, 1, 1);
	clk.gate_reg = CLK_REG(SD_CLK_GATE, 1, 1);
	drime4_peri_clk_enable(&clk);

	/* clk setrate */
	clk.freq_reg = CLK_REG(GCLKSEL1, 0x10, 0x7);
	drime4_peri_clk_setrate(&clk, 1);

	/* from pinmux_enable */
	drime4_pmx_enable(1, 21, 19);

	/* from pin_config_group_set */
	drime4_pmx_pcon_set_group(21, 3, 3);


#ifdef CONFIG_PROJECT_NX2000
	drime4_gpio_direction_output(DRIME4_GPIO8(2), 1);			// WIFI Power On
	drime4_gpio_set_value(DRIME4_GPIO8(2), 0);
#endif

	drime4_gpio_direction_output(DRIME4_GPIO27(7), 1);
	drime4_gpio_set_value(DRIME4_GPIO27(7), 0);
//	m_delay(300);
//	drime4_gpio_set_value(DRIME4_GPIO27(7), 1);
//	m_delay(300);

	reg = readl(DRIME4_VA_SD_CFG + 0x4);
	reg &= (~(1<<31));
	writel(reg, DRIME4_VA_SD_CFG + 0x4);

	reg = readl(DRIME4_VA_SD_CFG + 0x4);
	reg |= ((1<<31) | (0<<4) | 2);
	writel(reg, DRIME4_VA_SD_CFG + 0x4);

	/* idmac init */
	/* Mask out interrupts - get Tx & Rx complete only */
	mci_writel(base, IDINTEN, SDMMC_IDMAC_INT_NI | SDMMC_IDMAC_INT_RI |
		   SDMMC_IDMAC_INT_TI);

	/* Set the descriptor base address */
	mci_writel(base, DBADDR, sdio_dma);

	/* Reset all blocks */
	if (!mci_wait_reset(base)) {
		printf("mci wait reset error\n");
		return;
	}

	/* Clear the interrupts for the host controller */
	mci_writel(base, RINTSTS, 0xFFFFFFFF);
	mci_writel(base, INTMASK, 0); /* disable all mmc interrupt first */

	/* Put in max timeout */
	mci_writel(base, TMOUT, 0xFFFFFFFF);

	/*
	 * FIFO threshold settings	RxMark	= fifo_size / 2 - 1,
	 *							Tx Mark = fifo_size / 2 DMA Size = 8
	 */
	mci_writel(base, FIFOTH, 0x303f0040);

	/* disable clock to CIU */
	mci_writel(base, CLKENA, 0);
	mci_writel(base, CLKSRC, 0);
}

void drime4_gpio_led_init(int isCardLedOn)
{
	printf("gpio led init\n");	
	/* AF_LED */
	drime4_gpio_direction_output(DRIME4_GPIO24(1), 0);

	if(isCardLedOn)
	{
		/* CARD_LED ON */
		drime4_gpio_direction_output(DRIME4_GPIO24(2), 0);
	}
	else
	{
		/* CARD_LED OFF */
		drime4_gpio_direction_output(DRIME4_GPIO24(2), 1);
	}

#if defined(CONFIG_PROJECT_NX300)
	if (GetBoardVersion() >= eBdVer_PV2) {
		/* CHARGE_LED */
		drime4_gpio_direction_output(DRIME4_GPIO25(5), 1);
	}
#elif defined(CONFIG_PROJECT_NX2000)
	if (GetBoardVersion() >= eBdVer_DV2) {
		/* CHARGE_LED */
		drime4_gpio_direction_output(DRIME4_GPIO25(5), 1);
	}
#endif
}

/* FIXME : this capability is redundant
+	comparing with drime4_gpio_led_init */
void drime4_led_suspend(void)
{
	printf("led suspend\n");
	/* AF_LED */
	drime4_gpio_direction_output(DRIME4_GPIO24(1), 0);
	/* CARD_LED */
	drime4_gpio_direction_output(DRIME4_GPIO24(2), 0);
}

void drime4_i2s_init(void)
{
	struct clk clk;

	printf("i2s init\n");

	clk.flags = CLK_GCON;
	clk.con_reg = CLK_REG(GCLKCON1, 2, 1);
	drime4_peri_clk_enable(&clk);
}

#define CPACC_FULL(n)		(3 << (n * 2))

static inline unsigned int get_copro_access(void)
{
	unsigned int val;
	asm("mrc p15, 0, %0, c1, c0, 2 @ get copro access"
	  : "=r" (val) : : "cc");
	return val;
}

static inline void set_copro_access(unsigned int val)
{
	asm volatile("mcr p15, 0, %0, c1, c0, 2 @ set copro access"
	  : : "r" (val) : "cc");
	isb();
}

static void vfp_enable(void)
{
	u32 access;

	access = get_copro_access();

	/*
	 * Enable full access to VFP (cp10 and cp11)
	 */
	set_copro_access(access | CPACC_FULL(10) | CPACC_FULL(11));
}

void drime4_vfp_init(void)
{
	printf("vfp init\n");

	vfp_enable();
}

static void aquila_sensor_power_on(void)
{
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO23(4)));
	drime4_gpio_direction_output(DRIME4_GPIO23(4), 1);
	/**< delay for sensor power on */
	m_delay(5);
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO23(5)));
	drime4_gpio_direction_output(DRIME4_GPIO23(5), 1);
	/**< delay for sensor power on */
	m_delay(5);
	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO23(6)));
	drime4_gpio_direction_output(DRIME4_GPIO23(6), 1);
	/**< delay for sensor power on */
	m_delay(5);

	drime4_pmx_gpio_request_enable(DRIME4_PIN_NUM(DRIME4_GPIO8(3)));
	drime4_gpio_direction_output(DRIME4_GPIO8(3), 1);
	m_delay(5);
	
}

static void aquila_sensor_reset(void)
{
	drime4_gpio_direction_output(DRIME4_GPIO25(4), 1);
	/**< delay for sensor reset */
	m_delay(5);
	drime4_gpio_direction_output(DRIME4_GPIO25(4), 0);
	/**< delay for sensor reset */
	m_delay(5);
	drime4_gpio_direction_output(DRIME4_GPIO25(4), 1);
	/**< delay for sensor reset */
	m_delay(5);
}

/**< Register Base Address */
static unsigned int sub_lvds_ctrl_reg_base;

inline void write_sub_lvds_register(unsigned int offset, unsigned int val)
{
	__raw_writel(val, (sub_lvds_ctrl_reg_base + offset));
}

inline unsigned int read_sub_lvds_register(unsigned int offset)
{
    return __raw_readl(sub_lvds_ctrl_reg_base + offset);
}

static void sub_lvds_set_info(void)
{
	unsigned int slvds_ctrl = 0;
	unsigned int mode, bit_width;

	slvds_ctrl = 0;
	mode = 12;
	bit_width = 1;

	slvds_ctrl = read_sub_lvds_register(SLVDS_CTRL);
	D4_SLVDS_CTRL_MODE_SEL(slvds_ctrl, mode);
	D4_SLVDS_CTRL_BW_SEL(slvds_ctrl, bit_width);

	write_sub_lvds_register(SLVDS_CTRL, slvds_ctrl);

	/**< Mode, Bandwidth ?ìš©???„í•´ */
	D4_SLVDS_CTRL_REG_SET(slvds_ctrl, 0x1);
	write_sub_lvds_register(SLVDS_CTRL, slvds_ctrl);
}

static void sub_lvds_onoff(enum ssif_onoff onoff)
{
	unsigned int slvds_onoff = 0;

	slvds_onoff = 0;

	slvds_onoff = read_sub_lvds_register(SLVDS_CTRL);
	if (onoff == SSIF_OFF) {
		D4_SLVDS_CTRL_POWER_DOWN(slvds_onoff, 0x1);
	} else if (onoff == SSIF_ON) {
		D4_SLVDS_CTRL_POWER_DOWN(slvds_onoff, 0x0);
	}
	write_sub_lvds_register(SLVDS_CTRL, slvds_onoff);

	/**<  subLVDS RX control setting */
	write_sub_lvds_register(SLVDS_RX_CTRL_1, 0x88888888);
	write_sub_lvds_register(SLVDS_RX_CTRL_2, 0x88888888);
	write_sub_lvds_register(SLVDS_RX_CTRL_3, 0x00008888);
}

static void s5kct1fx_spi_write(unsigned char addr_0, unsigned char addr_1,
                        unsigned char data_0, unsigned char data_1)
{
#ifdef CONFIG_DRIME4_REAL_BOARD
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI5;
#else
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI7;
#endif
    unsigned char spi_buffer[4] = {0, };

    spi_buffer[0] = data_1;
	spi_buffer[1] = data_0;
	spi_buffer[2] = addr_1;
	spi_buffer[3] = addr_0;

    hs_spi_polling_write(base, spi_buffer, 1, 32);
	m_delay(1);/*mdelay(1);*/
}

static void s5kct1fx_spi_write2(unsigned short addr, unsigned short data)
{
#ifdef CONFIG_DRIME4_REAL_BOARD
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI5;
#else
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI7;
#endif
#if 0
    unsigned char spi_buffer[4] = {0, };

    spi_buffer[0] = data    && 0x00ff;
	spi_buffer[1] = data>>8 && 0x00ff;
	spi_buffer[2] = addr    && 0x00ff;
	spi_buffer[3] = addr>>8 && 0x00ff;
#else
    unsigned short spi_buffer[2] = {0, };
    spi_buffer[0] = data;
	spi_buffer[1] = addr;
#endif

    hs_spi_polling_write(base, spi_buffer, 2, 16);
	m_delay(1);/*mdelay(1);*/
}

static void s5kct1fx_initial_window(void)
{
	#if 0 /* 2011.04.28,PI EVT1 */
	s5kct1fx_spi_write(0x32, 0x52, 0x80, 0x08);
	s5kct1fx_spi_write(0x31, 0x32, 0x80, 0x08);
	#endif
	/* tgr_h_desc0 */
	s5kct1fx_spi_write2(0x3202, 0x0000);
	s5kct1fx_spi_write2(0x3102, 0x8010);
	s5kct1fx_spi_write2(0x3122, 0x0000);
	/* tgr_h_desc3 2011.08.19 */
	s5kct1fx_spi_write2(0x3132, 0x8002);
	/* 0x0000 -> 0x8004 2011.08.08 */
	s5kct1fx_spi_write2(0x3172, 0x8004);
	/* 0x5000 2011.08.08 -> 0x500c 2011.08.26 */
	s5kct1fx_spi_write2(0x3180, 0x500c);
	/* 0x0000 -> 0x8004 2011.08.08 */
	s5kct1fx_spi_write2(0x3182, 0x8004);
	s5kct1fx_spi_write2(0x3192, 0x0000);
	s5kct1fx_spi_write2(0x31a2, 0x0000);
	/* AAC 0x8002 -> 0x8004 2011.08.08 */
	s5kct1fx_spi_write2(0x31b2, 0x8004);
	/* tgr_v_desc8 2011.08.08 */
	s5kct1fx_spi_write2(0x31c2, 0x8004);

	s5kct1fx_spi_write2(0x31d2, 0x0000);
	s5kct1fx_spi_write2(0x31e2, 0x0000);
	s5kct1fx_spi_write2(0x31f2, 0x0000);
}

static void s5kct1fx_setup_window(int iOffsetH,
int iOffsetV, int iSizeH, int iSizeV)
{
	unsigned char spidata[8];
	spidata[0] = 0x00ff&(~0x80&(iOffsetH>>8));
	spidata[1] = 0x00ff&iOffsetH;
	spidata[2] = 0x00ff&(~0x80&((iOffsetH+iSizeH-1)>>8));
	spidata[3] = 0x00ff&(iOffsetH+iSizeH-1);
	spidata[4] = 0x00ff&(~0x80&(iOffsetV>>8));
	spidata[5] = 0x00ff&iOffsetV;
	spidata[6] = 0x00ff&(~0x80&((iOffsetV+iSizeV-1)>>8));
	spidata[7] = 0x00ff&(iOffsetV+iSizeV-1);

	s5kct1fx_spi_write(0x31, 0x38, spidata[0], spidata[1]);
	s5kct1fx_spi_write(0x31, 0x3a, spidata[2], spidata[3]);
	s5kct1fx_spi_write(0x31, 0xc8, spidata[4], spidata[5]);
	s5kct1fx_spi_write(0x31, 0xca, spidata[6], spidata[7]);
}

static void s5kct1fx_setup_skipping(int iIncrementEvenH,
int iIncrementOddH, int iIncrementEvenV, int iIncrementOddV)
{
	unsigned char incData[8];
	incData[0] = 0x00ff&(~0x80&(iIncrementEvenH>>8));
	incData[1] = 0x00ff&iIncrementEvenH;
	incData[2] = 0x00ff&(~0x80&(iIncrementOddH>>8));
	incData[3] = 0x00ff&iIncrementOddH;
	incData[4] = 0x00ff&(~0x80&(iIncrementEvenV>>8));
	incData[5] = 0x00ff&iIncrementEvenV;
	incData[6] = 0x00ff&(~0x80&(iIncrementOddV>>8));
	incData[7] = 0x00ff&iIncrementOddV;

	s5kct1fx_spi_write(0x31, 0x34, incData[0], incData[1]);
	s5kct1fx_spi_write(0x31, 0x36, incData[2], incData[3]);

	s5kct1fx_spi_write(0x31, 0xc4, incData[4], incData[5]);
	s5kct1fx_spi_write(0x31, 0xc6, incData[6], incData[7]);
}

static void s5kct1fx_setup_frameInfo(unsigned int uiHdCntPerVd,
unsigned int uiClockCntPerHd)
{
	unsigned char hdcnt[2];
	unsigned char clkcnt[2];

	hdcnt[0] = 0x00ff&(~0x80&(uiHdCntPerVd>>8));
	hdcnt[1] = 0x00ff&uiHdCntPerVd;

	clkcnt[0] = 0x00ff&(~0x80&(uiClockCntPerHd>>8));
	clkcnt[1] = 0x00ff&uiClockCntPerHd;

	/*Frame length line setting */
	s5kct1fx_spi_write(0x03, 0x40, hdcnt[0], hdcnt[1]);

	/* 1-H time setting */
	s5kct1fx_spi_write(0x03, 0x42, clkcnt[0], clkcnt[1]);
}

static const unsigned int cnuiHdCountLiveview   = 1432u;
static const unsigned int cnuiClkCountLiveview  = 3540u;

static void s5kct1fx_setup_liveview_mod_1r2s(int imageStartX,
int imageStartY, int cniImageSizeH, int cniImageSizeV)
{
	/* [CIS] 1864 * 1242, 1R2S, 60fps, 6.08 Dongmin,Kim */

	/* Window setting */
	s5kct1fx_setup_window(imageStartX, imageStartY,
	cniImageSizeH, cniImageSizeV);

	s5kct1fx_setup_skipping(3, 3, 3, 3);

	s5kct1fx_setup_frameInfo(cnuiHdCountLiveview,
	cnuiClkCountLiveview);

	/* FADLC TOP OB */
	/* tgr_v_desc0_mask */
	s5kct1fx_spi_write(0x31, 0x42, 0x00, 0x00);
	/* tgr_v_desc4_mask,2011.07.18 8000 -> 0x8004 2011.08.08 */
	s5kct1fx_spi_write(0x31, 0x82, 0x80, 0x04);

	/* Vertical */
	/* DSP TOP OB : Vertical Skipping */
	#if 0
	/* tgr_s_desc1_even_inc */
	s5kct1fx_spi_write(0x31, 0x84, 0x00, 0x01);
	/* tgr_s_desc1_odd_inc */
	s5kct1fx_spi_write(0x31, 0x86, 0x00, 0x01);
	#endif

	/* Horizontal */
	/* DSP TOP OB : Horizontal Skipping */
	/* tgr_s_desc1_even_inc */
	s5kct1fx_spi_write(0x32, 0x24, 0x00, 0x03);
	/* tgr_s_desc1_odd_inc */
	s5kct1fx_spi_write(0x32, 0x26, 0x00, 0x03);
	/* tgr_s_desc1_addr_start [76]    08.29 74->76 */
	s5kct1fx_spi_write(0x32, 0x28, 0x00, 0x4c);
	/* tgr_s_desc1_addr_end   [5665]  08.29 5592->5665 */
	s5kct1fx_spi_write(0x32, 0x2A, 0x16, 0x21);
}

static void s5kct1fx_setup_skipping_shadow(int iIncrementEvenH_shadow,
int iIncrementOddH_shadow, int iIncrementEvenV_shadow,
int iIncrementOddV_shadow)
{
	unsigned char incData[8];
	incData[0] = 0x00ff&(~0x80&(iIncrementEvenH_shadow>>8));
	incData[1] = 0x00ff&iIncrementEvenH_shadow;
	incData[2] = 0x00ff&(~0x80&(iIncrementOddH_shadow>>8));
	incData[3] = 0x00ff&iIncrementOddH_shadow;
	incData[4] = 0x00ff&(~0x80&(iIncrementEvenV_shadow>>8));
	incData[5] = 0x00ff&iIncrementEvenV_shadow;
	incData[6] = 0x00ff&(~0x80&(iIncrementOddV_shadow>>8));
	incData[7] = 0x00ff&iIncrementOddV_shadow;

	s5kct1fx_spi_write(0x32, 0x54, incData[0], incData[1]);
	s5kct1fx_spi_write(0x32, 0x56, incData[2], incData[3]);

	s5kct1fx_spi_write(0x32, 0x74, incData[4], incData[5]);
	s5kct1fx_spi_write(0x32, 0x76, incData[6], incData[7]);
}

static void s5kct1fx_setup_window_shadow(int iOffsetHs,
int iOffsetVs, int iSizeHs, int iSizeVs)
{
	unsigned char spidata[8];
	spidata[0] = 0x00ff&(~0x80&(iOffsetHs>>8));
	spidata[1] = 0x00ff&iOffsetHs;
	spidata[2] = 0x00ff&(~0x80&((iOffsetHs+iSizeHs-1)>>8));
	spidata[3] = 0x00ff&(iOffsetHs+iSizeHs-1);
	spidata[4] = 0x00ff&(~0x80&(iOffsetVs>>8));
	spidata[5] = 0x00ff&iOffsetVs;
	spidata[6] = 0x00ff&(~0x80&((iOffsetVs+iSizeVs-1)>>8));
	spidata[7] = 0x00ff&(iOffsetVs+iSizeVs-1);

	s5kct1fx_spi_write(0x32, 0x58, spidata[0], spidata[1]);
	s5kct1fx_spi_write(0x32, 0x5a, spidata[2], spidata[3]);
	s5kct1fx_spi_write(0x32, 0x78, spidata[4], spidata[5]);
	s5kct1fx_spi_write(0x32, 0x7a, spidata[6], spidata[7]);
}

static void s5kct1fx_setup_wait_mode(void)
{
	/* lgh3002@acroem.com modify capture wait func */
	#if 1
	/* Wait VD Sync */
	/* tgr_sync_frame_x_size *//* 2508 */
	s5kct1fx_spi_write(0x32, 0xb0, 0x09, 0xcc);
	/* tgr_sync_frame_y_size */ /* 33 */
	s5kct1fx_spi_write(0x32, 0xb2, 0x00, 0x21);
	/* tgr_hs_start *//* 0 */
	s5kct1fx_spi_write(0x32, 0xb4, 0x00, 0x00);
	/* tgr_hs_width *//* 1254 */
	s5kct1fx_spi_write(0x32, 0xb6, 0x04, 0xe6);
	/* tgr_vs_start *//* 0 */
	s5kct1fx_spi_write(0x32, 0xb8, 0x00, 0x00);
	/* tgr_vs_width *//* 22 */
	s5kct1fx_spi_write(0x32, 0xba, 0x00, 0x16);
	/* tgr_sync_polarity */
	s5kct1fx_spi_write(0x32, 0xbc, 0x00, 0x00);
	#elif 0 /* wait vd 2ms 0811 add yun */
	/* tgr_sync_frame_x_size *//* 7600 -> 0x1db0 */
	s5kct1fx_spi_write(0x32, 0xb0, 0x1d, 0xb0);
	/* tgr_sync_frame_y_size *//* 20 -> 14 */
	s5kct1fx_spi_write(0x32, 0xb2, 0x00, 0x14);
	/* tgr_hs_start *//* 0 */
	s5kct1fx_spi_write(0x32, 0xb4, 0x00, 0x00);
	/* tgr_hs_width *//* 5320 -> 0x14c8 */
	s5kct1fx_spi_write(0x32, 0xb6, 0x14, 0xc8);
	/* tgr_vs_start *//* 0 */
	s5kct1fx_spi_write(0x32, 0xb8, 0x00, 0x00);
	/* tgr_vs_width *//* 7 */
	s5kct1fx_spi_write(0x32, 0xba, 0x00, 0x07);
	/* tgr_sync_polarity */
	s5kct1fx_spi_write(0x32, 0xbc, 0x00, 0x00);
	#else /* wait vd 3ms  0811 add yun */
	/* tgr_sync_frame_x_size */
	s5kct1fx_spi_write(0x32, 0xb0,  7600);
	/* tgr_sync_frame_y_size */
	s5kct1fx_spi_write(0x32, 0xb2,    30);
	/* tgr_hs_start */
	s5kct1fx_spi_write(0x32, 0xb4,     0);
	/* tgr_hs_width */
	s5kct1fx_spi_write(0x32, 0xb6,  5320);
	/* tgr_vs_start */
	s5kct1fx_spi_write(0x32, 0xb8,     0);
	/* tgr_vs_width */
	s5kct1fx_spi_write(0x32, 0xba,    10);
	/* tgr_sync_polarity */
	s5kct1fx_spi_write(0x32, 0xbc, 0x00, 0x00);
	#endif
}

static void s5kct1fx_initialize_shadow_function(void)
{
	#if 0
	/*
	0000h: shadow register disable,
	0001h: shadow register enable (default)
	*/
	s5kct1fx_spi_write(0x32, 0x82, 0x00, 0x00);
	#endif

	/* 2011.05.26 */
	static const int cniImageSizeHs_shadow = 5592+42;
	static const int cniImageSizeVs_shadow = 3728;

	s5kct1fx_setup_skipping_shadow(1, 1, 1, 1);
	#if 0
	s5kct1fx_setup_window_shadow(74, 34,
	cniImageSizeHs_shadow, cniImageSizeVs_shadow);
	#endif
	/* 0821 wsdma error fixed yun */
	s5kct1fx_setup_window_shadow(42, 34,
	cniImageSizeHs_shadow, cniImageSizeVs_shadow);
	#if 0
	s5kct1fx_setup_flipmirror_shadow(1, 1);
	#endif

	s5kct1fx_setup_wait_mode();

	/* ATX width */
	#if 0
	/* tgr_accuracy_control */
	s5kct1fx_spi_write(0x32, 0x84, 0x00, 0x01);
	#endif
	/* tgr_atx_width */
	s5kct1fx_spi_write(0x32, 0x8c, 0x0c, 0x62);

	#if 1
	s5kct1fx_spi_write(0x32, 0x52, 0x80, 0x08);
	s5kct1fx_spi_write(0x32, 0x62, 0x00, 0x00);
	s5kct1fx_spi_write(0x32, 0x72, 0x80, 0x04);
	/* 2011.08.29 */
	s5kct1fx_spi_write(0x32, 0x22, 0x80, 0x02);
	/* LAT time change */
	s5kct1fx_spi_write(0x35, 0x2c, 0xF4, 0x21);
	#endif
}

static void s5kct1fx_cd_stiming_EVT1(void)
{
	s5kct1fx_spi_write2(0x3484, 0x0048);
	s5kct1fx_spi_write2(0x3486, 0x017b);
	s5kct1fx_spi_write2(0x3488, 0x0048);
	s5kct1fx_spi_write2(0x348a, 0x0072);
	s5kct1fx_spi_write2(0x344e, 0x002b);

	s5kct1fx_spi_write2(0x3450, 0x0041);
	s5kct1fx_spi_write2(0x3452, 0x0064);
	s5kct1fx_spi_write2(0x3454, 0x003c);
	s5kct1fx_spi_write2(0x3456, 0x0041);
	s5kct1fx_spi_write2(0x3458, 0x0002);

	s5kct1fx_spi_write2(0x345a, 0x004c);
	s5kct1fx_spi_write2(0x345c, 0x004c);
	s5kct1fx_spi_write2(0x345e, 0x0039);
	s5kct1fx_spi_write2(0x3460, 0x0032);
	s5kct1fx_spi_write2(0x3462, 0x0027);

	s5kct1fx_spi_write2(0x3464, 0x0005);
	s5kct1fx_spi_write2(0x3468, 0x004e);
	s5kct1fx_spi_write2(0x346a, 0x011b);
	s5kct1fx_spi_write2(0x346c, 0x4206);
	s5kct1fx_spi_write2(0x346e, 0x5408);

	s5kct1fx_spi_write2(0x344c, 0x0005);
	s5kct1fx_spi_write2(0x3410, 0x007f);
	s5kct1fx_spi_write2(0x3412, 0x007f);
}

static void s5kct1fx_set_efs_reset(void)
{
	/* EFS Reset Setting 20110718 */
	#if 0
	 /* tgr_efs_reset_addr_start */
	s5kct1fx_spi_write(0x32, 0xC2, 0x00, 0x00);
	/* tgr_efs_reset_addr_end */
	s5kct1fx_spi_write(0x32, 0xC4, 0x07, 0x5B);
	/* tgr_efs_reset_addr_inc */
	s5kct1fx_spi_write(0x32, 0xC6, 0x00, 0x01);
	/* tgr_efs_section1_addr_start */
	s5kct1fx_spi_write(0x32, 0xC8, 0x00, 0x01);
	/* tgr_efs_section1_addr_end */
	s5kct1fx_spi_write(0x32, 0xCA, 0x00, 0x00);
	/* tgr_efs_section1_addr_inc */
	s5kct1fx_spi_write(0x32, 0xCC, 0x00, 0x00);
	/* tgr_efs_section2_addr_start */
	s5kct1fx_spi_write(0x32, 0xCE, 0x00, 0x00);
	/* tgr_efs_section2_addr_end */
	s5kct1fx_spi_write(0x32, 0xD0, 0x00, 0x00);
	/* tgr_efs_section2_addr_inc */
	s5kct1fx_spi_write(0x32, 0xD2, 0x00, 0x00);
	/* tgr_efs_section3_addr_start */
	s5kct1fx_spi_write(0x32, 0xD4, 0x00, 0x00);
	/* tgr_efs_section3_addr_end */
	s5kct1fx_spi_write(0x32, 0xD6, 0x00, 0x00);
	/* tgr_efs_section3_addr_inc */
	s5kct1fx_spi_write(0x32, 0xD8, 0x00, 0x00);
	/* tgr_efs_section4_addr_start */
	s5kct1fx_spi_write(0x32, 0xDA, 0x00, 0x00);
	/* tgr_efs_section4_addr_end */
	s5kct1fx_spi_write(0x32, 0xDC, 0x00, 0x00);
	/* tgr_efs_section4_addr_inc */
	s5kct1fx_spi_write(0x32, 0xDE, 0x00, 0x00);
	/* tgr_efs_section5_addr_start */
	s5kct1fx_spi_write(0x32, 0xE0, 0x00, 0x00);
	/* tgr_efs_section5_addr_end */
	s5kct1fx_spi_write(0x32, 0xE2, 0x00, 0x00);
	/* tgr_efs_section5_addr_inc */
	s5kct1fx_spi_write(0x32, 0xE4, 0x00, 0x00);
	/* tgr_efs_number_of_reset_pulse */
	s5kct1fx_spi_write(0x32, 0xE8, 0x07, 0x5C);
	/* tgr_efs_number_of_section1_pulse */
	s5kct1fx_spi_write(0x32, 0xEA, 0x00, 0x00);
	/* tgr_efs_number_of_section2_pulse */
	s5kct1fx_spi_write(0x32, 0xEC, 0x00, 0x00);
	/* tgr_efs_number_of_section3_pulse */
	s5kct1fx_spi_write(0x32, 0xEE, 0x00, 0x00);
	/* tgr_efs_number_of_section4_pulse */
	s5kct1fx_spi_write(0x32, 0xF0, 0x00, 0x00);
	/* tgr_efs_number_of_section5_pulse */
	s5kct1fx_spi_write(0x32, 0xF2, 0x00, 0x00);
	/* tgr_efs_stx_width */
	s5kct1fx_spi_write(0x32, 0xF4, 0x00, 0x41);
	/* tgr_efs_mode */
	s5kct1fx_spi_write(0x32, 0xC0, 0x00, 0x01);
	#endif
}

static void s5kct1fx_enable_stream(void)
{
	//s5kct1fx_spi_write(0x01, 0x00, 0x00, 0x01);
	s5kct1fx_spi_write2(0x0100, 0x0001);
}

static void s5kct1fx_initialize_10bit(void)
{
	int imageStartX = 76;
	int imageStartY = 34;
	int cniImageSizeH = 5590;/* 5592->5590 */
	int cniImageSizeV = 3728;

	/* AAC */
	m_delay(1);
	/* Streaming OFF */
	s5kct1fx_spi_write2(0x0100, 0x0000);
	/* Shadow Register Off */
	s5kct1fx_spi_write2(0x3282, 0x0000);

	/* PLL PMS Setting ,(28/0x7002)*0x7006 = 448
	Mhz -> SubLVDS CLK 112Mhz (Target : 200Mhz) */
	s5kct1fx_spi_write2(0x7002, 0x0007);
	/* 760Mhz,5M,30fps */
	s5kct1fx_spi_write2(0x7004, 0x00BE);
	#if 0
	/* 456Mhz,5M,30fps */
	s5kct1fx_spi_write(0x70, 0x04, 0x00, 0x72);
	/* 30fps */
	s5kct1fx_spi_write(0x70, 0x04, 0x00, 0x70);
	#endif
	s5kct1fx_spi_write2(0x7006, 0x0000);

	/* SubLVDS setting for 10 bit */
	/* Clock Generator Setting  for 10 bit */
	s5kct1fx_spi_write2(0x700C, 0x021A);
	/* 10-bit mode: 0000h, 12-bit mode: 0001h (default) */
	s5kct1fx_spi_write2(0x3400, 0x0000);
	/* 10-bit mode: 0040h, 12-bit mode: 0080h (default) */
	s5kct1fx_spi_write2(0x6100, 0x0040);
	/* 10-bit mode: 0084h, 12-bit mode: 00A4h (default) */
	s5kct1fx_spi_write(0x70, 0x2C, 0x02, 0x84);
	/* 10-bit mode: 0002h, 12-bit mode: 0003h (default) */
	s5kct1fx_spi_write(0x70, 0x32, 0x00, 0x02);

	/* SubLVDS driver current tuning */
	/* [3:0]Data0 / [7:4]Data1, [11:8]Data2, [12:15]Data3 */
	s5kct1fx_spi_write(0x70, 0x1C, 0xbb, 0xbb);
	/* [3:0]Data4 / [7:4]Data5 ,[11:8]Data6 ,[12:15]Data7 */
	s5kct1fx_spi_write(0x70, 0x1E, 0xbb, 0xbb);
	/* [3:0] CLK0 / [7:4] CLK1 SubLVDS driver current tuning */
	s5kct1fx_spi_write(0x70, 0x20, 0xaa, 0xaa);

	/* initialize window */
	s5kct1fx_initial_window();
	#if 0
	s5kct1fx_setup_liveview_mod_2r2s();/* 2R2S(H,V) */
	#endif
	/* 1R2S(H,V) */
	s5kct1fx_setup_liveview_mod_1r2s(imageStartX,
	imageStartY, cniImageSizeH, cniImageSizeV);
	#if 0
	/* 04.19 1R2S  1R2S(H)+1R4S(V) */
	s5kct1fx_setup_liveview_mod_1r4s();
	#endif

	/* Shadow regsiter mode */
	s5kct1fx_initialize_shadow_function();

	/* CDS option setting EVT1.2 */
	s5kct1fx_spi_write(0x34, 0x16, 0xa0, 0x00);
	s5kct1fx_cd_stiming_EVT1();

	/* Ramp rst_off EVT1.1 */
	/* seokweon.seo_111212 0x11 -> 0x0b */
	s5kct1fx_spi_write(0x34, 0x02, 0x00, 0x0b);

	/* Bias current setting 876mW */
	/* 1st comparator bias current (5uA) */
	s5kct1fx_spi_write(0x34, 0x2a, 0x00, 0x07);
	/* 2nd comparator bias current (2 uA) */
	s5kct1fx_spi_write(0x34, 0x2c, 0x00, 0x03);
	/* Pixel bias current (5.57 uA) */
	s5kct1fx_spi_write(0x34, 0x2e, 0x00, 0x05);

	/* Shutter setting */
	/* Please change if necessary!!! */
	/* Shutter off: 0000h, Shutter on: 0001h (default) */
	s5kct1fx_spi_write(0x33, 0x62, 0x00, 0x01);
	/* Coarse integration time */
	s5kct1fx_spi_write(0x02, 0x02, 0x01, 0x00);
	/* Fine integration time */
	s5kct1fx_spi_write(0x02, 0x00, 0x07, 0x00);

	/* AAC setting */
	/* AAC operation is not used in 12-bit normal mode */
	/* AAC on: 0001h */
	s5kct1fx_spi_write(0x34, 0x26, 0x00, 0x01);

	/*Binning setting */
	#if 0
	s5kct1fx_spi_write(0x34, 0x0E, 0x00, 0x01);/* V-AVG */
	#endif
	s5kct1fx_spi_write(0x34, 0x28, 0x00, 0x01);/* H-AVG */

	/* ADLC setting */
	/* ADLC on: 0092h (Total frame ADLC) */
	/* ADLC off: 0000h (0x6306,0x00D2) */
	s5kct1fx_spi_write(0x63, 0x06, 0x00, 0xd2);
	/* Dithering on: (007Ch or 0024h) off (0078h) */
	s5kct1fx_spi_write(0x63, 0x2e, 0x00, 0x24);
	/* ADLC data depedestal for noise
	measurement: 7F00h (default) */
	s5kct1fx_spi_write(0x63, 0x04, 0x00, 0x00);
	/* Channel-wise LADLC */
	s5kct1fx_spi_write(0x63, 0x00, 0x00, 0x10);
	/* IIR filter coefficient for frame ADLC */
	s5kct1fx_spi_write(0x63, 0x10, 0x3e, 0x01);

	/* 2011.07.11 */
	/* Frame ADLC refresh 0x0007->0x000f */
	s5kct1fx_spi_write(0x63, 0x20, 0x00, 0x0f);
	/* Frame ADLC refresh 0x0080->0x0010 */
	s5kct1fx_spi_write(0x63, 0x22, 0x00, 0x10);
	/* Frame ADLC refresh 0x0021->0x0003 */
	s5kct1fx_spi_write(0x63, 0x0e, 0x00, 0x03);

	/* Clamp & pixel boosting setting */
	/* Clamp operation is not used in 12-bit mode */
	/* Clamp enable & pix. boosting disable: 2900h */
	/* Clamp disable & pix. boosting disable: 2100h */
	s5kct1fx_spi_write(0x34, 0x74, 0x29, 0x00);
	/* Clamp level circuit power up */
	s5kct1fx_spi_write(0x34, 0x32, 0x00, 0x00);
	/* 0x0004 -> 0x0071 */
	s5kct1fx_spi_write(0x34, 0x30, 0x00, 0x71);
	/* LAT time */
	/* LAT time change */
	s5kct1fx_spi_write2(0x3470, 0xf421);

	s5kct1fx_set_efs_reset();/* 20110718 */

#if 0 /* Image flip setting for the only active window */
	/* Left <-> right, Normal: 0000h, Flip: 0001h */
	s5kct1fx_spi_write(0x32, 0x5C, 0x00, 0x01);
	/* Left <-> right, Normal: 0000h, Flip: 0001h */
	s5kct1fx_spi_write(0x31, 0x3C, 0x00, 0x01);
	/* Top <-> bottom, Normal: 0000h, Flip: 0001h */
	s5kct1fx_spi_write(0x32, 0x7C, 0x00, 0x01);
	/* Top <-> bottom, Normal: 0000h, Flip: 0001h */
	s5kct1fx_spi_write(0x31, 0xCC, 0x00, 0x01);
#endif
	s5kct1fx_spi_write(0x63, 0x32, 0x00, 0x33);

#if 0	/* SHBN CLAMP circuit test */
	/* Clamp enable & pix. boosting disable: 2900h */
	/* Clamp disable & pix. boosting disable: 2100h */
	s5kct1fx_spi_write(0x34, 0x74, 0x21, 0x00);
	/* Clamp level circuit power up */
	s5kct1fx_spi_write(0x34, 0x32, 0x00, 0x00);
	/* VCLP level 2.78V */
	s5kct1fx_spi_write(0x34, 0x30, 0x00, 0x3F);
	/* 2nd CDS cap disable &
	Limiter enable for clamp operation */
	s5kct1fx_spi_write(0x34, 0x16, 0xE0, 0x01);
#endif

#if 0	/* ADC teg test */
	/* APS out flowting */
	/* cds option turn off LD TR */
	s5kct1fx_spi_write(0x34, 0x16, 0x00, 0x02);
	/* All row line de-selct */
	s5kct1fx_spi_write(0x34, 0x3C, 0x00, 0x01);
	s5kct1fx_spi_write(0x34, 0x74, 0x01, 0x00);
	/* PD APS */
	s5kct1fx_spi_write(0x34, 0x38, 0x00, 0x01);
	/* ADC teg test en */
	s5kct1fx_spi_write(0x34, 0x78, 0x00, 0x01);
	/* ADLC on: 0092h (Total frame ADLC), ADLC off: 0000h */
	s5kct1fx_spi_write(0x63, 0x06, 0x00, 0x00);
	/* ADLC data pedestal */
	s5kct1fx_spi_write(0x63, 0x02, 0x00, 0x00);
	/* ADC OFFSET even */
	s5kct1fx_spi_write(0x61, 0x02, 0x00, 0x80);
	/* ADC OFFSET odd */
	s5kct1fx_spi_write(0x61, 0x04, 0x00, 0x80);
	/* ADC SAT */
	s5kct1fx_spi_write(0x34, 0x04, 0x00, 0xD9);
	/* ADC SAT Shadow */
	s5kct1fx_spi_write(0x35, 0x02, 0x00, 0xD9);
#endif

#if 0 /* Picel output level */
	/* APS out GND */
	/* cds option turn off LD TR */
	s5kct1fx_spi_write(0x34, 0x16, 0x00, 0x06);
	/* All row line de-selct */
	s5kct1fx_spi_write(0x34, 0x3C, 0x00, 0x01);
	s5kct1fx_spi_write(0x34, 0x74, 0x21, 0x00);
	/* PD APS */
	s5kct1fx_spi_write(0x34, 0x38, 0x00, 0x01);
#endif

#if 0 /* TX_OFF Test */
	/* ADLC on: 0092h (Total frame ADLC), ADLC off: 0000h */
	s5kct1fx_spi_write(0x63, 0x06, 0x00, 0x00);
	/* ADLC data pedestal */
	s5kct1fx_spi_write(0x63, 0x02, 0x00, 0x00);
	/* 2:TX OFF operation 0:Normal operation */
	s5kct1fx_spi_write(0x34, 0x3C, 0x00, 0x02);
#endif

#if 0 /* Analog monitoring */
	/* Amonitor ramp en */
	s5kct1fx_spi_write(0x34, 0x24, 0x00, 0x80);
	/* Amonitor out */
	s5kct1fx_spi_write(0x34, 0x34, 0x00, 0x03);
	/* Amonitor other en 2:VCLP */
	s5kct1fx_spi_write(0x34, 0x32, 0x00, 0x02);
#endif

	s5kct1fx_spi_write2(0x4022, 0x004F);
	/* Stream on */
	/* 0000h: stream off, 0001h: stream on */
	//s5kct1fx_spi_write(0x01, 0x00, 0x00, 0x01);
    s5kct1fx_enable_stream();
}

static void s5kct1fx_set_tgrlens(unsigned short wHsStart,
unsigned short wHsWidth, unsigned short wVsStart,
unsigned short wVsWidth)
{
	unsigned char spidata[8];
	spidata[0] = 0x00ff&(~0x80&(wHsStart>>8));
	spidata[1] = 0x00ff&wHsStart;
	spidata[2] = 0x00ff&(~0x80&(wHsWidth>>8));
	spidata[3] = 0x00ff&wHsWidth;
	spidata[4] = 0x00ff&(~0x80&(wVsStart>>8));
	spidata[5] = 0x00ff&wVsStart;
	spidata[6] = 0x00ff&(~0x80&(wVsWidth>>8));
	spidata[7] = 0x00ff&wVsWidth;

	s5kct1fx_spi_write(0x32, 0xa4, spidata[0], spidata[1]);
	s5kct1fx_spi_write(0x32, 0xa6, spidata[2], spidata[3]);
	s5kct1fx_spi_write(0x32, 0xa8, spidata[5], spidata[6]);
	s5kct1fx_spi_write(0x32, 0xaa, spidata[6], spidata[7]);
}

static void s5kct1fx_set_integration_time(int eMode, int uiTime)
{
	unsigned int uiHdCount;
	unsigned int frameLengthLine;
	unsigned char Data[4];

	uiHdCount = 0xa7b;
	frameLengthLine = 0x598;

	Data[0] = 0x00ff&(~0x80&(uiHdCount>>8));
	Data[1] = 0x00ff&uiHdCount;
	Data[2] = 0x00ff&(~0x80&(frameLengthLine>>8));
	Data[3] = 0x00ff&frameLengthLine;
	/*printk("data0 = %x, data1 = %x, data2 = %x, data3 = %x",
	Data[0], Data[1], Data[2], Data[3]);*/
	s5kct1fx_spi_write(0x02, 0x02, Data[0], Data[1]);
	s5kct1fx_spi_write(0x02, 0x00, 0x00, 0x00);
	s5kct1fx_spi_write(0x03, 0x40, Data[2], Data[3]);
}

static void s5kct1fx_set_exposure_time(unsigned int uiTimeUs, int ForceSet)
{
	/* TODO: Exposuer time */
	#if 0 /* lgh3002@acroem.com modify func exposure time */
	/* Temp: Hardcoding */
	/* hd_count (1432 -> 0x598) */
	s5kct1fx_spi_write(0x02, 0x02, 0x05, 0x98);
	s5kct1fx_spi_write(0x02, 0x00, 0x00, 0x00);
	/* hd_count*1vd(60fps) (1432 * 1 -> 0x598) */
	s5kct1fx_spi_write(0x03, 0x40, 0x05, 0x98);
	#endif
	unsigned int eSensorMode = 0x8;

	s5kct1fx_set_integration_time(eSensorMode, uiTimeUs);
}

static void s5kct1fx_set_gain(int eGain)
{
	unsigned short analogGain    = 0x0020;
	unsigned short offsetVoltage = 0x0005;

	switch (eGain) {

	case eCIS_GAIN_X32:
		analogGain      = 0x0400;
		offsetVoltage   = 0x000b;
		break;

	case eCIS_GAIN_X24:
	case eCIS_GAIN_X16:
		analogGain      = 0x0200;
		offsetVoltage   = 0x000a;
		break;

	case eCIS_GAIN_X12:
	case eCIS_GAIN_X8:
		analogGain      = 0x0100;
		offsetVoltage   = 0x0009;
		break;

	case eCIS_GAIN_X6:
	case eCIS_GAIN_X4:
		analogGain      = 0x0080;
		offsetVoltage   = 0x0006;
		break;

	case eCIS_GAIN_X3:
	case eCIS_GAIN_X2:
		analogGain      = 0x0040;
		offsetVoltage   = 0x0006;
		break;

	case eCIS_GAIN_X1:
		analogGain      = 0x0020;
		offsetVoltage   = 0x0005;
		break;

	default:
		break;
	}
	s5kct1fx_spi_write2(0x0204, analogGain);
	s5kct1fx_spi_write2(0x3500, offsetVoltage);
}

static void s5kct1fx_set_gain_assist_value(int tru, int eGain)
{
	if (tru) {
		switch (eGain) {
		case eCIS_GAIN_X1:
		case eCIS_GAIN_X2:
		case eCIS_GAIN_X3:
		case eCIS_GAIN_X4:
		case eCIS_GAIN_X6:
			s5kct1fx_spi_write2(0x3434, 0x0000);
			s5kct1fx_spi_write2(0x3416, 0xa000);
			break;
		case eCIS_GAIN_X8:
		case eCIS_GAIN_X12:
		case eCIS_GAIN_X16:
		case eCIS_GAIN_X24:
		case eCIS_GAIN_X32:
			s5kct1fx_spi_write2(0x3434, 0x0008);
			s5kct1fx_spi_write2(0x3416, 0xa400);
			break;
		default:
			break;
		}
	} else {
		s5kct1fx_spi_write2(0x3434, 0x0000);
		s5kct1fx_spi_write2(0x3416, 0x2000);
	}
}

static void s5kct1fx_set_video_gain_register(int eGain)
{
	s5kct1fx_set_gain(eGain);
	s5kct1fx_set_gain_assist_value(1, eGain);
	/* lgh3002@acroem.com modify video gain func
	s5kct1fx_set_gain(eCisGainX8);
	s5kct1fx_set_gain_assist_value(0, eCisGainX8);
	*/
}

static void s5kct1fx_setup_liveview_mode(void)
{
	s5kct1fx_initialize_10bit();

	/* setup lens vsync */
	s5kct1fx_set_tgrlens(10, 0, 0, 30);
	s5kct1fx_set_exposure_time(31250, 1);
	s5kct1fx_set_video_gain_register(3);
	/* Aquila Sensor VD output o */
	s5kct1fx_spi_write2(0x4022, 0x003f);
}

void drime4_pp_core_resume(void)
{
	printf("pp core resume\n");

	/* from pp_ssif_probe */
	sub_lvds_ctrl_reg_base = DRIME4_PA_SLVDS;

#if 0
	/* clk enable, from drime4_spi_resume */
#ifdef CONFIG_DRIME4_REAL_BOARD
	clk.flags = CLK_PF_GATE;
	clk.gate_reg = CLK_REG(SPI_CLK_GATE, 5, 1);
	drime4_peri_clk_enable(&clk);
#else
	clk.flags = CLK_PF_GATE;
	clk.gate_reg = CLK_REG(SPI_CLK_GATE, 7, 1);
	drime4_peri_clk_enable(&clk);
#endif
#endif

	/* from pp_core_resume */
	aquila_sensor_power_on();

	aquila_sensor_reset();

//	aquila_sensor_mode_init_for_movie();
	s5kct1fx_setup_liveview_mode();

//	pp_ssif_reset();

	sub_lvds_set_info();

	sub_lvds_onoff(SSIF_ON);

//	aquila_sensor_mode_set(1);
}

#if 0
static void ch2330_spi_write(unsigned char address, unsigned char command)
{
	void __iomem *base = (void __iomem *)DRIME4_PA_SPI0;
	u16 buf[1];

	buf[0] = (address << 8) | command;

#if 1
	hs_spi_polling_write(base, buf, 1, 16);
#else
	drime4_spi_config_set(base, 3, 16, 2, 6);
	spi_polling_transfer(base, buf, 2, 16);
#endif
}

static void ch2330_panel_send_sequence(const unsigned short *wbuf)
{
	int i = 0;

	while ((wbuf[i] & DEFMASK) != ENDDEF) {
		if ((wbuf[i] & DEFMASK) != SLEEPMSEC)
			ch2330_spi_write(wbuf[i], wbuf[i + 1]);
		else
			m_delay(wbuf[i + 1] / 10);
		i += 2;
	}
}

static void ch2330_ldi_init(void)
{

#if defined (CONFIG_DRIME4_REAL_BOARD)
		// DISP_3_3V_ON
		drime4_gpio_direction_output(DRIME4_GPIO1(1), 1);
#endif

	ch2330_panel_send_sequence(OLED_SEQ_PANEL_DISPLAY_CONTROL);
	ch2330_panel_send_sequence(OLED_SEQ_PANEL_POWER_CONTROL);
	ch2330_panel_send_sequence(OLED_SEQ_PANEL_TIMING_CONTROL);
	ch2330_panel_send_sequence(OLED_SEQ_PANEL_GAMMA_CONTROL);

	m_delay(10);
}

static void ch2330_ldi_enable(void)
{
	ch2330_panel_send_sequence(OLED_SEQ_PANEL_STANDBY_OFF);
	ch2330_panel_send_sequence(OLED_SEQ_PANEL_DISPLAY_ON);
}

static void a030vvn01_3_init(void)
{

	ch2330_panel_send_sequence(LCD_SEQ_PANEL_DISPLAY_CONTROL);
	ch2330_panel_send_sequence(LCD_SEQ_PANEL_GAMMA_CONTROL);
	m_delay(10);
}

static void a030vvn01_3_enable(void)
{
	ch2330_panel_send_sequence(LCD_SEQ_PANEL_STANDBY_OFF);
	// LCD_BL_ON
	drime4_gpio_direction_output(DRIME4_GPIO8(7), 1);
}



void drime4_ch2330_resume(void)
{
	printf("ch2330 resume\n");

	/* clk enable, from drime4_spi_resume */
//	clk.flags = CLK_PF_GATE;
//	clk.gate_reg = CLK_REG(SPI_CLK_GATE, 0, 1);
//	drime4_peri_clk_enable(&clk);

	/* from ch2330_resume */
	ch2330_ldi_init();
	ch2330_ldi_enable();

}

void drime4_a030vvn01_3_resume(void)
{
	printf("a030vvn01_3 resume\n");
	
	/* from a030vvn01_3 */
	a030vvn01_3_init();
	a030vvn01_3_enable();
}
#endif


#if defined (CONFIG_PNLBL)
static void d4_pcu_intr_mask_set(void)
{
	void __iomem *base = (void *)DRIME4_PA_RESET_CTRL;
	unsigned int val;

	val = readl(base + PCU_CTRL);
	SET_REGISTER_VALUE(val, 0x0, 0, 1);
	writel(val, base + PCU_CTRL);

	val = readl(base + PCU_CTRL);
	SET_REGISTER_VALUE(val, 0x1, 0, 1);
	writel(val, base + PCU_CTRL);

	/* delay set*/
	DelayMillisecond(10);

	val = readl(base + PCU_CTRL);
	SET_REGISTER_VALUE(val, 0x0, 0, 1);
	writel(val, base + PCU_CTRL);

}


void pcu_hold_set(void)
{
	void __iomem *base = (void *)DRIME4_PA_RESET_CTRL;
	unsigned int val;

	val = readl(base + PCU_CTRL);
//	Outp32(0x301500A0, val);
	
 	PCU_DPOH(val, 0x1);
	writel(val, base + PCU_CTRL);

	val = readl(base + PCU_CTRL);
	PCU_DRSTA(val, 0x0);
	writel(val, base + PCU_CTRL);
}

void d4_pcu_off_set(void)
{
	void __iomem *base = (void *)DRIME4_PA_RESET_CTRL;
	unsigned int val;
	
	d4_pcu_intr_mask_set();

	val = readl(base + PCU_CTRL);
	PCU_DPOH(val, 0x0);
	writel(val, base + PCU_CTRL);
}


void d4_pcu_ddrdpoh_set(void)
{
	void __iomem *base = (void *)DRIME4_PA_RESET_CTRL;
	unsigned int val;

	val = readl(base + PCU_CTRL);
	PCU_DDRDPOH(val, 0x0);
	writel(val, base + PCU_CTRL);
}

static int d4_pcu_resource_get(enum pcu_resource power_type)
{
	void __iomem *base = (void *)DRIME4_PA_RESET_CTRL;
	unsigned int val;

	val = readl(base + PCU_LATCH);

	if ((val >> power_type) & 0x1)
		return 0;
	else
		return -1;
}

int get_pcu_startup(void)
{
	//int source = -1;
	if( d4_pcu_resource_get(PCU_POWERON_0) == 0)
		return 0;
	else if( d4_pcu_resource_get(PCU_POWERON_1) == 0)
		return 1;
	else if( d4_pcu_resource_get(PCU_POWERON_2) == 0)
		return 2;
	else if( d4_pcu_resource_get(PCU_POWERON_3) == 0)
		return 3;
	else if( d4_pcu_resource_get(PCU_POWERON_4) == 0)
		return 4;

	return -1;
}

void drime4_led_on_for_update(void)
{
	/* AF_LED */
	drime4_gpio_direction_output(DRIME4_GPIO24(1), 1);
	/* CARD_LED */
	drime4_gpio_direction_output(DRIME4_GPIO24(2), 0);
}



#include "i2c.h"

int r2051k02_master_send(const struct i2c_client *client, const char *buf, int count)
{
	int ret;
	struct i2c_adapter *adap = client->adapter;
	struct i2c_msg msg;

	msg.addr = client->addr;
	msg.flags = 0;
	msg.len = count;
	msg.buf = (char *)buf;

	ret = i2c_transfer(adap, &msg, 1);

	return (ret == 1) ? count : ret;
}

int r2051k02_master_recv(const struct i2c_client *client, char *buf, int count)
{
	struct i2c_adapter *adap = client->adapter;
	struct i2c_msg msg;
	int ret;

	msg.addr = client->addr;
	msg.flags = 0;
	msg.flags |= I2C_M_RD;
	msg.len = count;
	msg.buf = buf;

	ret = i2c_transfer(adap, &msg, 1);

	/*
	 * If everything went ok (i.e. 1 msg received), return #bytes received,
	 * else error code.
	 */
	return (ret == 1) ? count : ret;
}

static int r2051k02_write_register(struct i2c_client *i2c, unsigned char addr, 
	unsigned char *data, unsigned char count)
{
	int ret;
	unsigned char buf[17]={0,};
	int i;

	buf[0] = (addr<<4) & 0xF0;

	for(i = 0; i < count; i++)
		buf[i+1] = data[i];

	ret = r2051k02_master_send(i2c, buf, count+1);
	if (ret < 0) {
		dev_err(&i2c->dev, "I2C send failed - %d\n", ret);
		return -EIO;
	}

	return 0;
}
static int r2051k02_read_register(struct i2c_client *i2c, unsigned char *data,
	unsigned char count)
{
	int ret;
	unsigned char temp[16] ={0,};
	int i;
	
	ret = r2051k02_master_recv(i2c, temp, count);
	if (ret < 0) {
		dev_err(&i2c->dev, "I2C recv data failed - %d\n", ret);
		return -EIO;
	}

	for(i = 0; i < count-1; i++)
		data[i] = temp[i+1];

	data[15] = temp[0];
	
	return 0;
}


#define CTRL_1_ADDR		0xE
#define CTRL_2_ADDR		0xF
#define SLAVE_ADDR		0x32

extern struct i2c_client __r2051k02_i2c_client;
extern struct drime4_i2c __r2051k02_drime4_i2c;
void *control_data;

void r2051k02_rtc_alarm_irq_clear()
{
	unsigned char data[2], temp;
	struct i2c_client client;

	control_data = &__r2051k02_i2c_client;
	((struct i2c_client*)(control_data))->adapter = &(__r2051k02_drime4_i2c.adap);
	__r2051k02_drime4_i2c.adap.algo_data = &__r2051k02_drime4_i2c;
	
	data[0] = 0x20;
	data[1] = 0x20;
	
	r2051k02_write_register(&client, CTRL_1_ADDR, data,2 );

	return ;
}

#endif

