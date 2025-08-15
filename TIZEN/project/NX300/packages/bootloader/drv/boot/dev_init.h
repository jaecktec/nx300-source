#ifndef _DEV_INIT_H_
#define _DEV_INIT_H_

#include "params.h"
#include "memory.h"
#include "cmd_bootss.h"

typedef                __u32           uint32_t;

extern unsigned int flag_nDMA_state;

#define m_delay(msec)		({  if (flag_nDMA_state == 0) \
									DelayMillisecond(msec); \
								else \
									copy_image_mdelay(CONFIG_SYS_SNAPSHOT_BASE, msec);  })

#define CONFIG_CACHE_L2X0
#define CONFIG_CACHE_PL310
#define CONFIG_DRIME4_SPI0
#define CONFIG_DRIME4_SPI1
#define CONFIG_DRIME4_SPI2
#define CONFIG_DRIME4_SPI3
#define CONFIG_DRIME4_SPI4
#define CONFIG_DRIME4_SPI5
#define CONFIG_DRIME4_I2C0
#define CONFIG_DRIME4_I2C1
#define CONFIG_DRIME4_I2C2
#define CONFIG_DRIME4_I2C3
#define CONFIG_DRIME4_I2C4
#define CONFIG_DRIME4_I2C6

#define printk			printf
#define KERN_INFO		"Info: "

#define __init
#define __iomem

#ifndef NULL
#define NULL 0
#endif

/* handy sizes */
#define SZ_1K                           0x00000400

#define PAGE_SIZE		4096
#define PAGE_MASK		(~(PAGE_SIZE-1))

struct outer_cache_fns {
	void (*inv_range)(unsigned long, unsigned long);
	void (*clean_range)(unsigned long, unsigned long);
	void (*flush_range)(unsigned long, unsigned long);
	void (*flush_all)(void);
	void (*inv_all)(void);
	void (*disable)(void);
	void (*sync)(void);
	void (*set_debug)(unsigned long);
};

extern struct outer_cache_fns outer_cache;

static inline void outer_sync(void)
{
	if (outer_cache.sync)
		outer_cache.sync();
}

#define isb()		asm("isb" : : : "memory")
#define dsb()		asm("dsb" : : : "memory")
#define mb()		do { dsb(); outer_sync(); } while (0)
#define rmb()		dsb()
#define wmb()		mb()
#define __iormb()		rmb()
#define __iowmb()		wmb()
#define __raw_readl(c)			(*(volatile unsigned int *)(c))
#define __raw_readw(c)			(*(volatile unsigned short *)(c))
#define __raw_readb(c)			(*(volatile unsigned char *)(c))
#define __raw_writel(v,c)		(*(volatile unsigned int *)(c) = (v))
#define __raw_writew(v,c)		(*(volatile unsigned short *)(c) = (v))
#define __raw_writeb(v,c)		(*(volatile unsigned char *)(c) = (v))
#define readl_relaxed(c)		({ u32 __v = __raw_readl(c); __v; })
#define readw_relaxed(c)		({ u16 __v = __raw_readw(c); __v; })
#define readb_relaxed(c)		({ u8  __v = __raw_readb(c); __v; })
#define writel_relaxed(v,c)		((void)__raw_writel(v,c))
#define writeb_relaxed(v,c)		((void)__raw_writeb(v,c))
#define readl(c)				({ u32 __v = readl_relaxed(c); __iormb(); __v; })
#define readw(c)				({ u16 __v = readw_relaxed(c); __iormb(); __v; })
#define readb(c)				({ u8  __v = readb_relaxed(c); __iormb(); __v; })
#define writel(v,c)				({ __iowmb(); writel_relaxed(v,c); })
#define writeb(v,c)				({ __iowmb(); writeb_relaxed(v,c); })

#define DATA_BIT_1		(0x1)
#define DATA_BIT_2		(0x3)
#define DATA_BIT_3		(0x7)
#define DATA_BIT_4		(0xF)
#define DATA_BIT_5		(0x1F)
#define DATA_BIT_6		(0x3F)
#define DATA_BIT_7		(0x7F)
#define DATA_BIT_8		(0xFF)
#define DATA_BIT_9		(0x1FF)
#define DATA_BIT_10		(0x3FF)
#define DATA_BIT_11		(0x7FF)
#define DATA_BIT_12		(0xFFF)
#define DATA_BIT_13		(0x1FFF)
#define DATA_BIT_14		(0x3FFF)
#define DATA_BIT_15		(0x7FFF)
#define DATA_BIT_16		(0xFFFF)
#define DATA_BIT_17		(0x1FFFF)
#define DATA_BIT_18		(0x3FFFF)
#define DATA_BIT_19		(0x7FFFF)
#define DATA_BIT_20		(0xFFFFF)
#define DATA_BIT_21		(0x1FFFFF)
#define DATA_BIT_22		(0x3FFFFF)
#define DATA_BIT_23		(0x7FFFFF)
#define DATA_BIT_24		(0xFFFFFF)
#define DATA_BIT_25		(0x1FFFFFF)
#define DATA_BIT_26		(0x3FFFFFF)
#define DATA_BIT_27		(0x7FFFFFF)
#define DATA_BIT_28		(0xFFFFFFF)
#define DATA_BIT_29		(0x1FFFFFFF)
#define DATA_BIT_30		(0x3FFFFFFF)
#define DATA_BIT_31		(0x7FFFFFFF)
#define DATA_BIT_32		(0xFFFFFFFF)

#define SET_REGISTER_VALUE(val, x, bit, size) \
		do { \
			val = ((val & ~(DATA_BIT_##size << bit)) |\
			(((x) & DATA_BIT_##size) << bit)); \
		}  while (0)

#define GET_REGISTER_VALUE(val, bit, size) \
				((val & (DATA_BIT_##size << bit)) >> bit)

static inline unsigned long arch_local_irq_save(void)
{
	unsigned long flags;

	asm volatile(
		"	mrs	%0, cpsr	@ arch_local_irq_save\n"
		"	cpsid	i"
		: "=r" (flags) : : "memory", "cc");
	return flags;
}

/*
 * restore saved IRQ & FIQ state
 */
static inline void arch_local_irq_restore(unsigned long flags)
{
	asm volatile(
		"	msr	cpsr_c, %0	@ local_irq_restore"
		:
		: "r" (flags)
		: "memory", "cc");
}

#define local_irq_save(flags)			\
	do {						\
		flags = arch_local_irq_save();		\
	} while (0)
#define local_irq_restore(flags)			\
	do {						\
		arch_local_irq_restore(flags);		\
	} while (0)

/* SPI */
#define	DRIME4_SPI_CH_OFF		(0x1000)
#define DRIME4_PA_SPI(spi)		(DRIME4_PA_SPI0 + \
						(spi)*DRIME4_SPI_CH_OFF)

/* Peri_AHB/AXI base address */
#define DRIME4_PA_USB           0x20000000
#define	DRIME4_PA_SD0			0x20200000
#define DRIME4_PA_SD1           0x20300000
#define	DRIME4_PA_NFCON			0x20600000

#define DRIME4_PA_PWM			0x30020000
#define	DRIME4_PA_GPIO			0x30050000

#define	DRIME4_PA_SPI0			0x30070000
#define	DRIME4_PA_SPI5			DRIME4_PA_SPI(5)
#define	DRIME4_PA_SPI7			DRIME4_PA_SPI(7)

#define	DRIME4_PA_I2C			0x30080000

#define	DRIME4_PA_ADC			0x300A0000
#define	DRIME4_PA_TIMER			0x300B0000
#define	DRIME4_VA_TIMER			DRIME4_PA_TIMER
#define	DRIME4_PA_SD_CFG		0x300D0000
#define	DRIME4_VA_SD_CFG		DRIME4_PA_SD_CFG

#define	DRIME4_PA_PLATFORM_CTRL		0x30100000
#define	DRIME4_VA_PLATFORM_CTRL		DRIME4_PA_PLATFORM_CTRL
#define	DRIME4_PA_RESET_CTRL		0x30110000
#define	DRIME4_VA_RESET_CTRL		DRIME4_PA_RESET_CTRL

#define	DRIME4_PA_CLOCK_CTRL		0x30120000
#define	DRIME4_VA_CLOCK_CTRL		DRIME4_PA_CLOCK_CTRL

#define	DRIME4_PA_GLOBAL_CTRL		0x30130000
#define	DRIME4_VA_GLOBAL_CTRL		DRIME4_PA_GLOBAL_CTRL

#define	DRIME4_PA_PWMAN_CTRL		0x30150000
#define	DRIME4_VA_PWMAN_CTRL		DRIME4_PA_PWMAN_CTRL
#define DRIME4_PA_USB_CFG       0x30160000

#define	DRIME4_PA_L2C_CTRL		0x301B0000
#define	DRIME4_VA_L2C_CTRL		DRIME4_PA_L2C_CTRL

#define	DRIME4_PA_SLVDS			    0x50048020
#define	DRIME4_PA_EP			0x50070000

#define	DRIME4_PA_SONICS_VIC_CTRL	0x70090000
#define	DRIME4_VA_SONICS_VIC_CTRL	DRIME4_PA_SONICS_VIC_CTRL

#define	DRIME4_TIMER_CH_OFF		(0x10)
#define	DRIME4_TIMER(timer)		(DRIME4_VA_TIMER +  \
						((timer) * DRIME4_TIMER_CH_OFF))

#define	DRIME4_VIC_CH_OFF		(0x1000)
#define	DRIME4_VA_VIC(vic)		(DRIME4_VA_SONICS_VIC_CTRL +  \
						((vic) * DRIME4_VIC_CH_OFF))

#define DRIME4_GPIO_OFFSET		(0x1000)
#define DRIME4_PA_GPIO_BASE(gpio)	(DRIME4_PA_GPIO + \
						((gpio) * DRIME4_GPIO_OFFSET))
#define DRIME4_VA_GPIO_BASE(gpio)	DRIME4_PA_GPIO_BASE(gpio)

#define DRIME4_I2C_OFFSET		(0x1000)
#define DRIME4_PA_I2C_BASE(x)		(DRIME4_PA_I2C + \
						((x)*DRIME4_I2C_OFFSET))

#define	DRIME4_VA_VIC0			DRIME4_VA_VIC(0)
#define	DRIME4_VA_VIC1			DRIME4_VA_VIC(1)
#define	DRIME4_VA_VIC2			DRIME4_VA_VIC(2)

/* INTC0 - interrupt controller 0 */
#define IRQ_INTC0_START		0
#define IRQ_INTC1_START		32
#define IRQ_INTC2_START		64

#define IRQ_INTC0_VALID_MASK	0xffffffff
#define IRQ_INTC1_VALID_MASK	0xffffffff
#define IRQ_INTC2_VALID_MASK	0xffffffff

#define L2X0_CACHE_ID			0x000
#define L2X0_CTRL				0x100
#define L2X0_AUX_CTRL			0x104
#define L2X0_CACHE_SYNC			0x730
#define L2X0_DUMMY_REG			0x740
#define L2X0_INV_WAY			0x77C

/* Registers shifts and masks */
#define L2X0_CACHE_ID_PART_MASK		(0xf << 6)
#define L2X0_CACHE_ID_PART_L210		(1 << 6)
#define L2X0_CACHE_ID_PART_L310		(3 << 6)

#define L2X0_AUX_CTRL_WAY_SIZE_MASK		(0x3 << 17)

enum amba_vendor {
	AMBA_VENDOR_ARM = 0x41,
	AMBA_VENDOR_ST = 0x80,
};

#define VIC_IRQ_STATUS				0x00
#define VIC_RAW_STATUS				0x08
#define VIC_INT_SELECT				0x0c	/* 1 = FIQ, 0 = IRQ */
#define VIC_INT_ENABLE				0x10	/* 1 = enable, 0 = disable */
#define VIC_INT_ENABLE_CLEAR		0x14
#define VIC_INT_SOFT_CLEAR			0x1c
#define VIC_PL190_VECT_ADDR			0x30	/* PL190 only */
#define VIC_PL190_DEF_VECT_ADDR		0x34	/* PL190 only */

#define VIC_VECT_CNTL0				0x200	/* 0 to 15 (0..31 PL192) */
#define VIC_ITCR					0x300	/* VIC test control register */

#define VIC_VECT_CNTL_ENABLE		(1 << 5)

#define VIC0IRQSTATUS	(DRIME4_VA_VIC0 + 0x0)
#define VIC1IRQSTATUS	(DRIME4_VA_VIC1 + 0x0)
#define VIC2IRQSTATUS	(DRIME4_VA_VIC2 + 0x0)

enum {
	IRQ_TYPE_NONE		= 0x00000000,
	IRQ_TYPE_EDGE_RISING	= 0x00000001,
	IRQ_TYPE_EDGE_FALLING	= 0x00000002,
	IRQ_TYPE_EDGE_BOTH	= (IRQ_TYPE_EDGE_FALLING | IRQ_TYPE_EDGE_RISING),
	IRQ_TYPE_LEVEL_HIGH	= 0x00000004,
	IRQ_TYPE_LEVEL_LOW	= 0x00000008,
	IRQ_TYPE_LEVEL_MASK	= (IRQ_TYPE_LEVEL_LOW | IRQ_TYPE_LEVEL_HIGH),
	IRQ_TYPE_SENSE_MASK	= 0x0000000f,

	IRQ_TYPE_PROBE		= 0x00000010,

	IRQ_LEVEL		= (1 <<  8),
	IRQ_PER_CPU		= (1 <<  9),
	IRQ_NOPROBE		= (1 << 10),
	IRQ_NOREQUEST		= (1 << 11),
	IRQ_NOAUTOEN		= (1 << 12),
	IRQ_NO_BALANCING	= (1 << 13),
	IRQ_MOVE_PCNTXT		= (1 << 14),
	IRQ_NESTED_THREAD	= (1 << 15),
};

#define TIMER_CLOCK_HZ		133333333

enum DRIME4_TIMER_NUM {
	DRIME4_TIMER0,
	DRIME4_TIMER1,
	DRIME4_TIMER2,
	DRIME4_TIMER3,
	DRIME4_TIMER4,
	DRIME4_TIMER_COUNT,
};

#define TIMER_CTR_OFFSET		(0x00)
#define TIMER_PSR_OFFSET		(0x04)
#define TIMER_LDR_OFFSET		(0x08)

/* Timer control register */
#define TIMER_CTR_ENABLE_TIMER		(1 << 0)	/* Enable Timer			*/
#define TIMER_CTR_PERIODIC_MODE		(1 << 8)	/* Periodic timer mode		*/

#define DRIME4_ADC_CHATT_INT(x)	(0x14 + ((x) * 4))

enum adc_state {
	ADC_POWER_ON, ADC_POWER_OFF,
};

struct clk_reg {
	u32			reg;
	u32			shift;
	u32			mask;
};

struct clk {
	struct clk_reg		freq_reg;
	struct clk_reg		con_reg;
	struct clk_reg		gate_reg;
	struct clk_reg		reset_reg;

	u32			flags;
};

/* flag definitions */
#define CLK_GCON		(0x4)
#define CLK_PF_GATE		(0x8)
#define CLK_PF_RESET		(0x20)

#define GCLKSEL1	0x0
#define GCLKSEL2	0x4
#define GCLKSEL3	0x8
#define GCLKSEL4	0xC
#define GCLKSEL5	0x10
#define GCLKCON1	0x20

#define PWM_CLK_GATE	0x208
#define SPI_CLK_GATE	0x21C
#define I2C_CLK_GATE	0x220
#define ADC_CLK_GATE	0x228
#define SD_CLK_GATE		0x234
#define NAND_CLK_GATE	0x238
#define USB3_CLK_GATE	0x300

#define I2C_CLK_RESET	0x420
#define USB3_CLK_RESET	0x500

#define DRIME4_PMX_CON_FUNC_WRT		(1 << 17)
#define DRIME4_PMX_CON_PCON_WRT		(1 << 16)

#define FUNC_MASK				(0xf << 8)
#define FUNC1					(1 << 8)
#define FUNC2					(1 << 9)
#define FUNC3					(1 << 10)
#define FUNC4					(1 << 11)

struct drime4_pin_group {
	const char *name;
	const unsigned int *pins;
	const unsigned num_pins;
	const unsigned func;
};

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))

#define DEF_PIN_GROUP(_name, _pins, _func)	\
	{			\
		.name = _name,	\
		.pins = _pins,	\
		.num_pins = ARRAY_SIZE(_pins),	\
		.func = _func,	\
	}

#define DRIME4_I2CCON	(0x00)
#define DRIME4_I2CSTAT	(0x04)
#define DRIME4_I2CADD	(0x08)

#define DRIME4_I2CCON_IRQCLEAR		(1<<8)
#define DRIME4_I2CCON_ACKEN		(1<<7)
#define DRIME4_I2CCON_TXDIV_256		(1<<6)
#define DRIME4_I2CCON_IRQEN		(1<<5)
#define DRIME4_I2CCON_IRQPEND		(1<<4)	/* Only for READ */
#define DRIME4_I2CCON_SCALEMASK		(0xf)

#define DRIME4_NFCONF		0x00
#define DRIME4_NFCONT		0x04

#define DRIME4_NFECC_MLC4BIT		0x2

#define DRIME4_NFCONF_NANDBOOT		(1<<31)
#define DRIME4_NFCONF_LSG_LENGTH	(1<<25)
#define DRIME4_NFCONF_ECC_TYPE(x)	((x)<<23)
#define DRIME4_NFCONF_ECC_TYPE_MASK	(3<<23)
#define DRIME4_NFCONF_TACLS(x)		((x)<<12)
#define DRIME4_NFCONF_TWRPH0(x)		((x)<<8)
#define DRIME4_NFCONF_TWRPH1(x)		((x)<<4)
#define DRIME4_NFCONF_MLCFLASH		(1<<3)
#define DRIME4_NFCONF_PAGE_SIZE		(1<<2)
#define DRIME4_NFCONF_ADDR_CYCLE	(1<<1)
#define DRIME4_NFCONF_BUSWIDTH		(1<<0)
#define DRIME4_NFCONF_BUSWIDTH_8	(0<<0)

#define DRIME4_NFCONT_ECCEN_INT		(1<<15)
#define DRIME4_NFCONT_ILLEGALACC_EN	(1<<12)
#define DRIME4_NFCONT_RNBINT_EN		(1<<11)
#define DRIME4_NFCONT_nCE		(1<<5)
#define DRIME4_NFCONT_nFCE3		(1<<4)
#define DRIME4_NFCONT_nFCE2		(1<<3)
#define DRIME4_NFCONT_nFCE1		(1<<2)
#define DRIME4_NFCONT_ENABLE		(1<<0)

#define BIT(nr)			(1UL << (nr))

/**< SubLVDS Control */

#define SLVDS_CTRL				0x0000
#define SLVDS_RX_CTRL_1			0x0010
#define SLVDS_RX_CTRL_2			0x0014
#define SLVDS_RX_CTRL_3			0x0018

#define D4_SLVDS_CTRL_BW_SEL(val, x) \
    SET_REGISTER_VALUE(val, x, 20, 3)
#define D4_SLVDS_CTRL_MODE_SEL(val, x) \
    SET_REGISTER_VALUE(val, x, 24, 4)
#define D4_SLVDS_CTRL_POWER_DOWN(val, x) \
	SET_REGISTER_VALUE(val, x, 28, 1)
#define D4_SLVDS_CTRL_REG_SET(val, x) \
	SET_REGISTER_VALUE(val, x, 31, 1)

enum ssif_onoff {
	SSIF_OFF,	/**< ?™ìž‘ ë°?? íƒ OFF ë¥??„í•œ ?¸ìž */
	SSIF_ON		/**< ?™ìž‘ ë°?? íƒ ON ???„í•œ ?¸ìž */
};

/* Register Read/Write Macros */
#define D4_EP_REG(x) (x)
#define WRITE_EPTOP_REG(reg_base, offset, val) writel(val, reg_base + offset)

/* EP TOP Registers */
#define D4_EP_TOP_SW_RESET			D4_EP_REG(0x0)
#define D4_EP_TOP_IP_SINIT			D4_EP_REG(0x4)

#define SDMMC_CTRL			0x000
#define SDMMC_CLKSRC		0x00c
#define SDMMC_CLKENA		0x010
#define SDMMC_TMOUT			0x014
#define SDMMC_INTMASK		0x024
#define SDMMC_RINTSTS		0x044
#define SDMMC_STATUS		0x048
#define SDMMC_FIFOTH		0x04c
#define SDMMC_DBADDR		0x088
#define SDMMC_IDINTEN		0x090

#define SDMMC_CTRL_DMA_RESET		BIT(2)
#define SDMMC_CTRL_FIFO_RESET		BIT(1)
#define SDMMC_CTRL_RESET			BIT(0)

#define SDMMC_CTRL_RESET_ALL	(SDMMC_CTRL_DMA_RESET |\
			SDMMC_CTRL_FIFO_RESET | SDMMC_CTRL_RESET)

#define SDMMC_DATA_BUSY			BIT(9)

#define SDMMC_IDMAC_INT_NI		BIT(8)
#define SDMMC_IDMAC_INT_RI		BIT(1)
#define SDMMC_IDMAC_INT_TI		BIT(0)

/* Register access macros */
#define mci_readl(base, reg)			\
	__raw_readl(base + SDMMC_##reg)
#define mci_writel(base, reg, value)			\
	__raw_writel((value), (base) + SDMMC_##reg)

/**< HS SPI Registers */
#define SPI_CH_CFG			(0x00)
#define SPI_CLK_PS			(0x04)
#define SPI_FIFO_CFG		(0x08)
#define SPI_SIG_CTRL		(0x0C)
#define SPI_STATUS			(0x14)
#define SPI_TX_DATA			(0x18)
#define SPI_PENDING_CLR		(0x24)
#define SPI_CH_ON			(0x30)
#define SPI_VALID_BITS		(0x34)
#define SPI_RX_DATA			(0xF0)

/**< SPI CHANNEL CONFIGURATION REGISTER */
#define SPI_CH_CFG_CPHA(val, x) \
	SET_REGISTER_VALUE(val, x, 2, 1)
#define SPI_CH_CFG_CPOL(val, x) \
	SET_REGISTER_VALUE(val, x, 3, 1)
#define SPI_CH_CFG_MST_SLV(val, x) \
	SET_REGISTER_VALUE(val, x, 4, 1)
#define SPI_CH_CFG_SW_RST(val, x) \
	SET_REGISTER_VALUE(val, x , 5, 1)

/**< SPI FIFO CONFIGURATION REGISTER */
#define SPI_FIFO_CFG_FIFO_WIDTH(val, x) \
	SET_REGISTER_VALUE(val, x, 20, 3)
#define SPI_FIFO_CFG_CH_WIDTH(val, x) \
	SET_REGISTER_VALUE(val, x, 22, 3)

/**< SPI SIGNAL CONTROL SIGNAL REGISTER */
#define SPI_SIG_CTRL_SS_MODE(val, x) \
	SET_REGISTER_VALUE(val, x, 1, 1)
#define SPI_SIG_CTRL_SS_TOGG_DIS(val, x) \
	SET_REGISTER_VALUE(val, x, 3, 1)

/**< SPI STATUS/INTERRUPT REASON REGISTER */
#define SPI_STATUS_RX_FIFO_LVL(val) \
	GET_REGISTER_VALUE(val, 15, 6)

/**< SPI CHANNEL ON REGISTER */
#define SPI_CH_ON_TX_CH(val, x) \
	SET_REGISTER_VALUE(val, x, 0, 1)
#define SPI_CH_ON_RX_CH(val, x) \
	SET_REGISTER_VALUE(val, x, 1, 1)

/**< SPI VALID BITS REGISTER */
#define SPI_VALID_BITS_SET(val, x) \
	SET_REGISTER_VALUE(val, x, 0, 6)
#define SPI_VALID_BITS_EN(val, x) \
	SET_REGISTER_VALUE(val, x, 8, 1)


#define SPI_REG_DISABLE     0
#define SPI_REG_ENABLE      1
#define SPI_PENDING_ALL_CLEAR   0xFF

enum d4_spi_tran_type {
	D4_SPI_TRAN_BURST_ON,
	D4_SPI_TRAN_BURST_OFF
};

enum d4_spi_ss_togg_set {
	D4_SPI_TOGG_DISABLE_OFF,
	D4_SPI_TOGG_DISABLE_ON
};

enum hs_spi_select {
	SH_SPI_SPEED			= 0x1,
	SH_SPI_WAVEMODE 	= 0x2,
	SH_SPI_BPW					= 0x4,
	SH_SPI_INVERT			= 0x8,
	SH_SPI_BURST			= 0x10,
	SH_SPI_WAITTIME		= 0x20,
	HS_SPI_DELAY			= 0x40,
	SH_SPI_ALL					= 0x7F
};

enum hs_spi_fix {
	SH_SPI_FIX_EN,
	SH_SPI_FIX_DIS
};

/* Sensor Gain */
enum ECisGain {
	eCIS_GAIN_X1,		/* iso 100 */
	eCIS_GAIN_X2,		/* iso - 200 */
	eCIS_GAIN_X3,		/* iso - 000 */
	eCIS_GAIN_X4,		/* iso - 000 */
	eCIS_GAIN_X6,		/* iso - 000 */
	eCIS_GAIN_X8,		/* default value iso - 800 */
	eCIS_GAIN_X12,		/* iso - 0000 */
	eCIS_GAIN_X16,		/* iso - 0000 */
	eCIS_GAIN_X24,		/* iso - 0000 */
	eCIS_GAIN_X32		/* iso - 0000 */
};



/* PCU */
#define PCU_CTRL            (0x100)
#define PCU_LATCH          (0x108)

#define PCU_DPOH(val, x) \
    SET_REGISTER_VALUE(val, x, 7, 1)

#define PCU_DDRDPOH(val, x) \
    SET_REGISTER_VALUE(val, x, 11, 1)

#define PCU_DRSTA(val, x) \
    SET_REGISTER_VALUE(val, x, 1, 1)

enum pcu_resource {
    PCU_POWERON_0,
    PCU_POWERON_1,
    PCU_POWERON_2,
    PCU_POWERON_3,
    PCU_POWERON_4
};
    
/* PHY registers */
#define DRIME4_PHY_CFG1			0x0004
#define DRIME4_PHY_CFG3			0x000C
#define DRIME4_PHY_CFG4			0x0010
#define DRIME4_LINK_CTRL0		0x0040

#define DRIME4_PHY_CFG3_FSEL_100M	(0x27 << 8)
#define DRIME4_PHY_CFG3_REFCLK_PAD	(2 << 4)
#define DRIME4_PHY_CFG3_COMMON_ONN	(1 << 0)

#define DRIME4_PHY_CFG4_REFSSP_EN	(1 << 12)
#define DRIME4_PHY_CFG4_RETENABLE_EN	(1 << 7)
#define DRIME4_PHY_CFG4_MPLL_100M	(0x19)

#define DRIME4_LINK_CTRL0_BUS_RST	(1 << 0)
#define DRIME4_LINK_CTRL0_CORE_RST	(1 << 1)
#define DRIME4_LINK_CTRL0_POWERON_RST	(1 << 2)

/* Link Layer registers */

#define DRIME4_USB3_REG(x) (x)

/* Global registers */
#define DRIME4_USB3_GSBUSCFG0		DRIME4_USB3_REG(0xC100)
#define DRIME4_USB3_GSBUSCFG0_INCR16BrstEna		(1 << 3)

#define DRIME4_USB3_GSBUSCFG1		DRIME4_USB3_REG(0xC104)

#define DRIME4_USB3_GSBUSCFG1_BREQLIMIT(_x)		((_x) << 8)

#define DRIME4_USB3_GCTL		DRIME4_USB3_REG(0xC110)

#define DRIME4_USB3_GCTL_U2RSTECN			(1 << 16)

#define DRIME4_USB3_GCTL_CoreSoftReset			(1 << 11)

#define DRIME4_USB3_GSNPSID		DRIME4_USB3_REG(0xC120)

#define DRIME4_USB3_GUSB2PHYCFG(_a)	DRIME4_USB3_REG(0xC200 + ((_a) * 0x04))
#define DRIME4_USB3_GUSB2PHYCFGx_PHYSoftRst		(1 << 31)

#define DRIME4_USB3_GUSB2PHYCFGx_USBTrdTim_MASK		(0xf << 10)
#define DRIME4_USB3_GUSB2PHYCFGx_USBTrdTim(_x)		((_x) << 10)

#define DRIME4_USB3_GUSB2PHYCFGx_EnblSlpM		(1 << 8)
#define DRIME4_USB3_GUSB2PHYCFGx_SusPHY			(1 << 6)

#define DRIME4_USB3_GUSB3PIPECTL(_a)	DRIME4_USB3_REG(0xC2C0 + ((_a) * 0x04))
#define DRIME4_USB3_GUSB3PIPECTLx_PHYSoftRst		(1 << 31)

#define DRIME4_USB3_GUSB3PIPECTLx_SuspSSPhy		(1 << 17)

#define DRIME4_USB3_GEVNTADR_31_0(_a)	DRIME4_USB3_REG(0xC400 + ((_a) * 0x10))
#define DRIME4_USB3_GEVNTADR_63_32(_a)	DRIME4_USB3_REG(0xC404 + ((_a) * 0x10))

#define DRIME4_USB3_GEVNTSIZ(_a)	DRIME4_USB3_REG(0xC408 + ((_a) * 0x10))
#define DRIME4_USB3_GEVNTSIZx_EvntIntMask		(1 << 31)

#define DRIME4_USB3_GEVNTCOUNT(_a)	DRIME4_USB3_REG(0xC40C + ((_a) * 0x10))

#define DRIME4_USB3_GEVNTCOUNTx_EVNTCount_MASK		(0xffff << 0)

#define DRIME4_USB3_DCFG_NumP(_x)			((_x) << 17)

#define DRIME4_USB3_DCFG_PerFrInt(_x)			((_x) << 10)

#define DRIME4_USB3_DCFG_DevSpd(_x)			((_x) << 0)

/* Device registers */
#define DRIME4_USB3_DCFG		DRIME4_USB3_REG(0xC700)

#define DRIME4_USB3_DCTL		DRIME4_USB3_REG(0xC704)
#define DRIME4_USB3_DCTL_Run_Stop			(1 << 31)
#define DRIME4_USB3_DCTL_CSftRst			(1 << 30)

#define DRIME4_USB3_DEVTEN		DRIME4_USB3_REG(0xC708)
#define DRIME4_USB3_DEVTEN_ULStCngEn			(1 << 3)
#define DRIME4_USB3_DEVTEN_ConnectDoneEn		(1 << 2)
#define DRIME4_USB3_DEVTEN_USBRstEn			(1 << 1)
#define DRIME4_USB3_DEVTEN_DisconnEvtEn			(1 << 0)

#define DRIME4_USB3_DSTS		DRIME4_USB3_REG(0xC70C)
#define DRIME4_USB3_DSTS_DevCtrlHlt			(1 << 22)

/* TODO: not finished */
#define DRIME4_USB3_DALEPENA		DRIME4_USB3_REG(0xC720)

#define DRIME4_USB3_DEPCMDPAR2(_a)	DRIME4_USB3_REG(0xC800 + ((_a) * 0x10))

#define DRIME4_USB3_DEPCMDPAR1(_a)	DRIME4_USB3_REG(0xC804 + ((_a) * 0x10))

#define DRIME4_USB3_DEPCMDPAR1x_EpDir			(1 << 25)

#define DRIME4_USB3_DEPCMDPAR1x_XferNRdyEn		(1 << 10)
#define DRIME4_USB3_DEPCMDPAR1x_XferCmplEn		(1 << 8)

#define DRIME4_USB3_DEPCMDPAR0(_a)	DRIME4_USB3_REG(0xC808 + ((_a) * 0x10))

#define DRIME4_USB3_DEPCMDPAR0x_MPS(_x)			((_x) << 3)

/* DEPXFERCFG command parameter 0 */
#define DRIME4_USB3_DEPCMDPAR0x_NumXferRes(_x)		((_x) << 0)

#define DRIME4_USB3_DEPCMD(_a)		DRIME4_USB3_REG(0xC80C + ((_a) * 0x10))

#define DRIME4_USB3_DEPCMDx_EventParam_SHIFT		(16)

#define DRIME4_USB3_DEPCMDx_XferRscIdx_LIMIT		(0x7f)

#define DRIME4_USB3_DEPCMDx_CmdAct			(1 << 10)

/* Physical Endpoint commands */
#define DRIME4_USB3_DEPCMDx_CmdTyp_DEPCFG		(0x1 << 0)
#define DRIME4_USB3_DEPCMDx_CmdTyp_DEPXFERCFG		(0x2 << 0)
#define DRIME4_USB3_DEPCMDx_CmdTyp_DEPSTRTXFER		(0x6 << 0)
#define DRIME4_USB3_DEPCMDx_CmdTyp_DEPSTARTCFG		(0x9 << 0)

/* Transfer Request Block */
#define DRIME4_USB3_TRB_BUFSIZ(_x)			((_x) << 0)

#define DRIME4_USB3_TRB_IOC				(1 << 11)

#define DRIME4_USB3_TRB_TRBCTL(_x)			((_x) << 4)

#define DRIME4_USB3_TRB_LST				(1 << 1)
#define DRIME4_USB3_TRB_HWO				(1 << 0)

/* Has to be multiple of four */
#define DRIME4_USB3_EVENT_BUFF_WSIZE	256
#define DRIME4_USB3_EVENT_BUFF_BSIZE	(DRIME4_USB3_EVENT_BUFF_WSIZE << 2)

static inline void __orr32(void __iomem *ptr, u32 val)
{
	writel(readl(ptr) | val, ptr);
}

static inline void __bic32(void __iomem *ptr, u32 val)
{
	writel(readl(ptr) & ~val, ptr);
}

/**
 * struct drime4_ss_udc_ep_command - endpoint command.
 * @queue: The list of commands for the endpoint.
 * @ep: physical endpoint number.
 * @param0: Command parameter 0.
 * @param1: Command parameter 1.
 * @param2: Command parameter 2.
 * @cmdtype: Command to issue.
 * @cmdflags: Command flags.
 */
struct drime4_ss_udc_ep_command {
//	struct list_head	queue;
	int ep;
	u32 param0;
	u32 param1;
	u32 param2;
	u32 cmdtyp;
	u32 cmdflags;
};

/**
 * struct drime4_ss_udc_trb - transfer request block (TRB)
 * @buff_ptr_low: Buffer pointer low.
 * @buff_ptr_high: Buffer pointer high.
 * @param1: TRB parameter 1.
 * @param2: TRB parameter 2.
 */
struct drime4_ss_udc_trb {
	u32 buff_ptr_low;
	u32 buff_ptr_high;
	u32 param1;
	u32 param2;
};

enum lpm_onoff {
	LPM_OFF,
	LPM_ON
};

enum ht_pwm_op_mode {
	ONETYPE_PULSE,     /**< Just using one pulse type */
	MIX_PULSE,         /**< Just using mix pulse type */
	CONTINUE_PULSE     /**< Just using continuous pulse type */
};

enum ht_pwm_trigger_type {
	SW_TRIGGER,        /**< Start Type for PWM Trigger is Enable bit setting */
	HW_TRIGGER						/**< Start Type for PWM Trigger is External or VD Input */
};

enum ht_pwm_trigger_sor {
	VD_TRIGGER,       /**< HW_TRIGGER VD Sync Input source */
	EXT_TRIGGER       /**< HW_TRIGGER External Input source */
};

enum ht_pwm_start_edge {
	RISING_EDGE,			/**< Rising edge Trigger */
	FALLING_EDGE    	/**< Falling edge Trigger */
};

enum ht_pwm_end_type {
	LOW_END,
	HIGH_END
};

enum ht_pwm_invert_type {
	INVERT_OFF,			/**< Output Signal Invert Off */
	INVERT_ON				/**< Output Signal Invert On */
};

enum ht_pwm_invert_time {
	INVERT_CONFIG,			/**< Invert enable time is config set */
	INVERT_START			/**< Invert enable time is pwm enable time */
};

enum ht_pwm_int_enable_type {
	ALL_PERIOD,							/**< all period interrupt enable */
	MIX_FIRST_PERIOD,				/**< just first signal period interrupt enable */
	MIX_SECOND_PERIOD,		  /**< just second signal period interrupt enable */
	MIX_LAST_END,						/**< just only last time interrupt enable */
	NOT_USED
};

struct ht_pwm_cyc_info {
	unsigned long long	period;	/**<  PWM Period value set*/
	unsigned long long	duty;			/**<  PWM Duty value set*/
	unsigned char count;					/**<  PWM number of plus set*/
};

struct ht_pwm_conf_info {
	enum ht_pwm_op_mode					opmode;
	enum ht_pwm_trigger_type	trigtype;
	struct ht_pwm_cyc_info			freq1;
	struct ht_pwm_cyc_info			freq2;
	enum ht_pwm_trigger_sor		resource;
	enum ht_pwm_start_edge			starttype;
	enum ht_pwm_end_type				endtype;
	enum ht_pwm_invert_type		invert;
	enum ht_pwm_invert_time		ivt_time;
};

enum fretype {
	HTPWM_TYPE1, HTPWM_TYPE2
};

struct pwm_conf_value {
	unsigned long long period_sec;
	unsigned long long duty_sec;
	enum fretype fre_type;
};

#define D4_PWM_OFFSET(_pwm_no)	\
	((((_pwm_no/8)*8)+(_pwm_no%8)) < 9 ? 0x100*(_pwm_no) : 0x100*(_pwm_no-9)) \

#define D4_PWM_CH_OFFSET(_pwm_no)	\
	((((_pwm_no/8)*8) + (_pwm_no%8)) < 9 ? 0x0000 : 0x1000) \

#define D4_PWM_ADD_OFFSET(_pwm_no) \
	(D4_PWM_OFFSET(_pwm_no) + D4_PWM_CH_OFFSET(_pwm_no))

#define PWM_ENABLE		1
#define PWM_DISABLE		0

/**< HT PWM Registers */
#define PWM_CH_CTRL			(0x00)
#define PWM_CH_CONFIG		(0x04)
#define PWM_CH_PRE			(0x08)
#define PWM_CH_CYCLE1		(0x0C)
#define PWM_CH_CYCLE2		(0x10)

/**< PWM CHANNEL CONTROL REGISTER */
#define PWM_CH_CTRL_START(val, x) \
	SET_REGISTER_VALUE(val, x, 0, 1)
#define PWM_CH_CTRL_INTCLEAR(val, x) \
	SET_REGISTER_VALUE(val, x, 2, 1)
#define PWM_CH_CTRL_CONTINUE(val, x) \
	SET_REGISTER_VALUE(val, x, 3, 1)
#define PWM_CH_CTRL_INVERT(val, x) \
	SET_REGISTER_VALUE(val, x, 4, 1)

/**< PWM CHANNEL CONFIGURE REGISTER */
#define PWM_CH_CONFIG_MODE0(val, x) \
	SET_REGISTER_VALUE(val, x, 0, 1)
#define PWM_CH_CONFIG_MODE1(val, x) \
	SET_REGISTER_VALUE(val, x, 1, 1)
#define PWM_CH_CONFIG_MODE2(val, x) \
	SET_REGISTER_VALUE(val, x, 2, 1)
#define PWM_CH_CONFIG_MODE3(val, x) \
	SET_REGISTER_VALUE(val, x, 3, 1)
#define PWM_CH_CONFIG_INTEN(val, x) \
	SET_REGISTER_VALUE(val, x, 4, 1)
#define PWM_CH_CONFIG_INTEN1(val, x) \
	SET_REGISTER_VALUE(val, x, 5, 1)
#define PWM_CH_CONFIG_INTEN2(val, x) \
	SET_REGISTER_VALUE(val, x, 6, 1)
#define PWM_CH_CONFIG_NUM_CYCLE2(val, x) \
	SET_REGISTER_VALUE(val, x, 16, 8)
#define PWM_CH_CONFIG_NUM_CYCLE1(val, x) \
	SET_REGISTER_VALUE(val, x, 24, 8)

/**< PWM CHANNEL PRE REGISTER */
#define PWM_CH_PRE_SET1(val, x) \
	SET_REGISTER_VALUE(val, x, 16, 16)
#define PWM_CH_PRE_SET2(val, x) \
	SET_REGISTER_VALUE(val, x, 0, 16)

/**< PWM CHANNEL CYCLE1 REGISTER */
#define PWM_CH_CYCLE1_PERIOD(val, x) \
	SET_REGISTER_VALUE(val, x, 0, 16)
#define PWM_CH_CYCLE1_DUTY(val, x) \
	SET_REGISTER_VALUE(val, x, 16, 16)

/**< PWM CHANNEL CYCLE2 REGISTER */
#define PWM_CH_CYCLE2_PERIOD(val, x) \
	SET_REGISTER_VALUE(val, x, 0, 16)
#define PWM_CH_CYCLE2_DUTY(val, x) \
	SET_REGISTER_VALUE(val, x, 16, 16)

/**< define for LCD setting */
#define SLEEPMSEC		0x10
#define ENDDEF			0xFE
#define	DEFMASK			0xFF


/* platform device initialization */
extern void __init drime4_init_cache(void);
extern void __init drime4_init_irq(void);
extern void __init drime4_timer_init(void);
extern void drime4_d4es_init(void);
extern void drime4_adc_init(void);
extern void drime4_pwm_init(void);
extern void drime4_gpio_init(void);
extern void drime4_spi_init(void);
extern void drime4_spi_suspend(void);
extern void drime4_keys_init(void);
extern void drime4_keys_polled_init(void);
extern void drime4_ss_udc_modinit(void);
extern void drime4_init(struct swsusp_header *sw_hdr);
extern void drime4_melfas_ts_init(void);
extern void drime4_i2c_init(void);
extern void drime4_muic(void);
extern void drime4_d4_dr_init(void);
extern void drime4_mlcd_1_panel_init(void);
extern void drime4_mlcd_1_pcon_set(void);
extern void drime4_sensor_init(void);
extern void drime4_nx_lens_comm_init(void);
extern void drime4_bma222_init(void);
extern void drime4_str_ctrl_init(void);
extern void drime4_wm8994_i2c_init(void);
extern void drime4_nand_init(void);
extern void drime4_nand_suspend(void);
extern void drime4_pp_core_init(void);
extern void drime4_pp_ssif_init(void);
extern void drime4_ipcs_init(void);
extern void drime4_ipcm_init(void);
extern void drime4_ep_init(void);
extern void drime4_jpeg_init(void);
extern void drime4_bayer_init(void);
extern void drime4_mfc_init(void);
extern void drime4_sdmmc_init(unsigned long sdmmc_dma);
extern void drime4_sdio_init(unsigned long sdio_dma);
extern void drime4_gpio_led_init(int isCardLedOn);
extern void drime4_led_suspend(void);
extern void drime4_i2s_init(void);
extern void drime4_vfp_init(void);

/* fast device activation */
extern void drime4_pp_core_resume(void);
extern int drime4_pmx_gpio_request_enable(unsigned int);

#define dev_dbg(dev, format, arg...)		do { } while (0)
#define dev_err(dev, format, arg...)		do { } while (0)
#define dev_warn(dev, format, arg...)		do { } while (0)

#if defined (CONFIG_PNLBL)
extern void pcu_hold_set(void);
extern void d4_pcu_off_set(void);
extern int get_pcu_startup(void);
#endif

#endif

