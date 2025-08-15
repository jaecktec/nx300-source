#ifndef __BOARD_CONFIG_H__
#define __BOARD_CONFIG_H__



//#define __FPGA_BOARD__
#undef __FPGA_BOARD__
#define __ES_CHIP__


//
// Memory Map Constant
//
#define DRAM_START_ADDR			0xC0000000
#define DRAM_SIZE				0x20000000
#define DRAM_END_ADDR			(0xE0000000)

#define MSRAM_START_ADDR		0x70200000
#define MSRAM_SIZE				0x20000 	// 128KB
#define MSRAM_END_ADDR			(MSRAM_START_ADDR + MSRAM_SIZE)

// Application Image
//#define APP_IMAGE_START_ADDR	(DRAM_START_ADDR)	
//#define APP_IMAGE_SIZE		(MB(64))	
//#define APP_IMAGE_END_ADDR	(APP_IMAGE_START_ADDR+APP_IMAGE_SIZE)	

// Heap area ( Cachable, bufferable Region)
//#define SYS_MEM_START_ADDR	APP_IMAGE_END_ADDR
//#define SYS_MEM_SIZE			(MB(64))
//#define SYS_MEM_END_ADDR		(APP_IMAGE_END_ADDR + SYS_MEM_SIZE)

// Non-Cachable Non-Bufferable, DMA Region
//#define OTHER_NCNB_START_ADDR	(APP_IMAGE_END_ADDR)
//#define OTHER_NCNB_SIZE		(MB(64))	
//#define OTHER_NCNB_END_ADDR	(OTHER_NCNB_START_ADDR+OTHER_NCNB_SIZE)	



// MMU Translation Table
#define MMU_PAGE_TABLE_SIZE		(MB(1))			/* 16[KB] <=> For 1[MB] Section Unit Mapping, thus allocate 1[MB](One Section) */
#define MMU_PAGE_TABLE_BASE		(DRAM_END_ADDR-MMU_PAGE_TABLE_SIZE)	// 0x3FF0_0000

// Stack
#define SVC_STACK_SIZE			(KB(16))		// 16[KB]
//#define IRQ_STACK_SIZE		(KB(16))		// 16[KB]
//#define FIQ_STACK_SIZE		(KB(1))			// 1[KB]
//#define ABORT_STACK_SIZE		(KB(1))			// 1[KB]
//#define UNDEF_STACK_SIZE		(KB(1))			// 1[KB]
//#define USER_STACK_SIZE		(KB(1))			// 1[KB]

#define SVC_STACK_BASE			(0x70220000-4)	// 0x7021_FFFF
//#define SVC_STACK_BASE		(MSRAM_END_ADDR)	// 0x7021_FFFF
//#define SVC_STACK_BASE		(DRAM_END_ADDR - MMU_PAGE_TABLE_SIZE)	// 0x3FF0_0000
//#define IRQ_STACK_BASE		(SVC_STACK_BASE -SVC_STACK_SIZE)			// 0x3FEF_C000
//#define FIQ_STACK_BASE		(IRQ_STACK_BASE -IRQ_STACK_SIZE)			// 0x3FEF_8000
//#define ABORT_STACK_BASE		(FIQ_STACK_BASE -FIQ_STACK_SIZE)			// 0x3FEF_7C00
//#define UNDEF_STACK_BASE		(ABORT_STACK_BASE -ABORT_STACK_SIZE)	// 0x3FEF_F000
//#define SYS_STACK_BASE		(UNDEF_STACK_BASE -UNDEF_STACK_SIZE)	// 0x3FEF_7800

#define STACK_START_ADDR		(SVC_STACK_BASE)							// 0x3FF0_0000
//#define STACK_END_ADDR		(SYS_STACK_BASE - USER_STACK_SIZE)		// 0x3FEF_7400
#define STACK_END_ADDR			(STACK_START_ADDR - SVC_STACK_SIZE)		// 0x3FEF_7400


// Address map for DRIMe4
#include "D4_RegAddr.h"

//
// clock Constant
//

// Peri clock (uart ref. clock)
#ifdef __FPGA_BOARD__
#define _P_CLK					40000000	// 40MHz
#else
#define _P_CLK					133000000	// 133MHz
#define _UART_CLK				100000000	// 100MHz
#endif
#define UART_BAUD_RATE			115200

#define CONSOLE_MODE_POLL		0
#define CONSOLE_MODE_INT		1


//
// uart config
//
//#define SYS_CONSOLE_TX_MODE	CONSOLE_MODE_INT
//#define SYS_CONSOLE_RX_MODE	CONSOLE_MODE_INT
#define SYS_CONSOLE_TX_MODE		CONSOLE_MODE_POLL
#define SYS_CONSOLE_RX_MODE		CONSOLE_MODE_POLL
#define SYS_CONSOLE_BUF_SIZE	80


//
// flash config
//
#define BLOCK_PROTECT			0x01
#define BLOCK_UNPROTECT			0x00

#define MAX_TXT_FILENAME		13		/* SFN (8+1+3)  */
#define MAX_TXT_BLKNUM			5		/* 0~99999 block*/
#define MAX_IMAGE_NUMBER		10		/* divided image number */
#define MAX_IMAGE_SIZE			10		/* 0~999999999 byte */

#define MAX_BADBLOCK			80		/* bad ration : 2%.  1G -> 20blocks, 2G -> 40blocks */
#define MAX_NANDCS			4

#define RMAP_BLK_BASE			690		/* bad block remapping area */
#define RMAP_BLK_NUM			MAX_BADBLOCK	/* bad block remapping area */

#define MAX_TEXT_LOG			42




//
// Interrupt List
//
#define MAX_INTR_HNDLRS 		96

#define INTLEVEL_WDT			0
#define INTLEVEL_TIMER_0		1
#define INTLEVEL_TIMER_1		2
#define INTLEVEL_TIMER_2		3
#define INTLEVEL_PP_CORE		4
#define INTLEVEL_PP_SSIF		5
#define INTLEVEL_PP_A3			6
#define INTLEVEL_IPC_IPCM		7
#define INTLEVEL_IPC_IPCS		8
#define INTLEVEL_IPC_MD			9
#define INTLEVEL_IPC_LDC		10
#define INTLEVEL_EP_CORE		11
#define INTLEVEL_EP_DMA			12
#define INTLEVEL_BAYERe			13
#define INTLEVEL_GPU_S			14
#define INTLEVEL_GPU_M			15
#define INTLEVEL_GPU_C			16
#define INTLEVEL_DP_CORE		17
#define INTLEVEL_DP_DMA			18
#define INTLEVEL_CODEC_SRP		19
#define INTLEVEL_CODEC_MFC		20
#define INTLEVEL_JPEG			21
#define INTLEVEL_PDMA			22
#define INTLEVEL_PDMA_ABT		23
#define INTLEVEL_MDMA			24
#define INTLEVEL_MDMA_ABT		25
#define INTLEVEL_GPIO0			26
#define INTLEVEL_GPIO1			27
#define INTLEVEL_GPIO2			28
#define INTLEVEL_GPIO3			29
#define INTLEVEL_GPIO4			30	// GPIO4 ~ GPIO19
// Reserved						31 

#define INTLEVEL_TIMER_3		(32 + 0)
#define INTLEVEL_TIMER_4		(32 + 1)
#define INTLEVEL_TIMER_5		(32 + 2)
#define INTLEVEL_MIPI_RX		(32 + 3)
#define INTLEVEL_MIPI_TX		(32 + 4)
#define INTLEVEL_ADC			(32 + 5)
#define INTLEVEL_USB			(32 + 6)
#define INTLEVEL_SD0			(32 + 7)
#define INTLEVEL_SD1			(32 + 8)
#define INTLEVEL_HSIC			(32 + 9)
#define INTLEVEL_ATA			(32 + 10)
#define INTLEVEL_HDMI			(32 + 11)
#define INTLEVEL_PTC0			(32 + 12)
#define INTLEVEL_PTC1			(32 + 13)
#define INTLEVEL_RTC_PRI		(32 + 14)
#define INTLEVEL_RTC_ALM		(32 + 15)
#define INTLEVEL_UART0			(32 + 16)
#define INTLEVEL_UART1			(32 + 17)
#define INTLEVEL_PWM0			(32 + 18)
#define INTLEVEL_PWM1			(32 + 19)
#define INTLEVEL_PWM2			(32 + 20)
#define INTLEVEL_PWM3			(32 + 21)
#define INTLEVEL_PWM4			(32 + 22)
#define INTLEVEL_PWM5			(32 + 23)
#define INTLEVEL_PWM6			(32 + 24)
#define INTLEVEL_PWM7			(32 + 25)
#define INTLEVEL_PWM8			(32 + 26)
#define INTLEVEL_PWM9			(32 + 27)
#define INTLEVEL_PWM10			(32 + 28)
#define INTLEVEL_PWM11			(32 + 29)
#define INTLEVEL_NFC			(32 + 30)
#define INTLEVEL_NDMA			(32 + 31)

#define INTLEVEL_SPI0			(64 + 0)
#define INTLEVEL_SPI1			(64 + 1)
#define INTLEVEL_SPI2			(64 + 2)
#define INTLEVEL_SPI3			(64 + 3)
#define INTLEVEL_SPI4			(64 + 4)
#define INTLEVEL_SPI5			(64 + 5)
#define INTLEVEL_SPI6			(64 + 6)
#define INTLEVEL_SPI7			(64 + 7)
#define INTLEVEL_I2C0			(64 + 8)
#define INTLEVEL_I2C1			(64 + 9)
#define INTLEVEL_I2C2			(64 + 10)
#define INTLEVEL_I2C3			(64 + 11)
#define INTLEVEL_I2C4			(64 + 12)
#define INTLEVEL_I2C5			(64 + 13)
#define INTLEVEL_I2C6			(64 + 14)
#define INTLEVEL_I2S0			(64 + 15)
#define INTLEVEL_I2S1			(64 + 16)
#define INTLEVEL_I2S2			(64 + 17) 
#define INTLEVEL_PWM12			(64 + 18)
#define INTLEVEL_PWM13			(64 + 19) 
#define INTLEVEL_PWM14			(64 + 20) 
#define INTLEVEL_PWM15			(64 + 21) 
#define INTLEVEL_PWM16			(64 + 22) 
#define INTLEVEL_PWM17			(64 + 23) 
#define INTLEVEL_PCU			(64 + 24) 
// Reserved						(64 + 25) 
// Reserved						(64 + 26) 
// Reserved						(64 + 27) 
#define INTLEVEL_CA9_L2C		(64 + 28) 
#define INTLEVEL_CA9_PMU		(64 + 29) 
#define INTLEVEL_CS_CTI			(64 + 30) 
#define INTLEVEL_SONICS			(64 + 31) 

#define N_VICS			3
#define N_IRQS			MAX_INTR_HNDLRS


#define CONFIG_BOOTLOADER_SNAPSHOT
//#define CONFIG_FASTBOOT_TEST

#ifdef CONFIG_BOOTLOADER_SNAPSHOT
#define CONFIG_USE_IRQ
#define CONFIG_PARALLELIZATION
#endif

#ifdef CONFIG_USE_IRQ
#define CONFIG_STACKSIZE_IRQ   (4*1024)
#define CONFIG_STACKSIZE_FIQ   (4*1024)
#endif

#define CONFIG_LZO

/* mainly time profiling feature */
//#define CONFIG_SCORE_TEST

#define CONFIG_DRIME4_REAL_BOARD

/* Page Directory End */
#define CONFIG_SYS_PAGE_DIR_END		(DRAM_START_ADDR + 0x0f000000)

/* SNAPSHOT Base */
#define CONFIG_SYS_SNAPSHOT_BASE	(DRAM_START_ADDR + 0x10000000)

/* PFN Base */
#define CONFIG_SYS_PFN_BASE			(DRAM_START_ADDR + 0x14000000)

/* UNC Base */
#define CONFIG_SYS_UNC_BASE			(DRAM_START_ADDR + 0x15000000)

/* CMP Base */
#define CONFIG_SYS_CMP_BASE			(DRAM_START_ADDR + 0x16000000)

/* IRQ SP Base */
#define CONFIG_SYS_IRQ_SP_BASE		(DRAM_START_ADDR + 0x1f000000)

/*
128k + 128k + 128k + 10MB + 400MB + 20MB + 5MB + 10MB + 128k
1 + 1 + 1 + 80 + 3200 + 160 + 40 + 80 + 1 = 3284 = 0xDEC
*/
#define CONFIG_NAND_SZ_IPL			(       128 / 128)	// 128 KB
#define CONFIG_NAND_SZ_PNLBL		(       128 / 128)	// 128 KB
#define CONFIG_NAND_SZ_RESERVED0	(       128 / 128)	// 128 KB
#define CONFIG_NAND_SZ_KERNEL		( 10 * 1024 / 128)	//  10 MB
#define CONFIG_NAND_SZ_ROOTFS		(400 * 1024 / 128)	// 400 MB
#define CONFIG_NAND_SZ_RESERVED1	( 20 * 1024 / 128)	//  20 MB
#define CONFIG_NAND_SZ_RWVOL		(  5 * 1024 / 128)	//   5 MB
#define CONFIG_NAND_SZ_ADJVOL		( 10 * 1024 / 128)	//  10 MB
#define CONFIG_NAND_SZ_RESERVED2	(       128 / 128)	// 128 KB

#define NAND_CL_BASE_BLK	\
( \
	CONFIG_NAND_SZ_IPL + \
	CONFIG_NAND_SZ_PNLBL + \
	CONFIG_NAND_SZ_RESERVED0 + \
	CONFIG_NAND_SZ_KERNEL + \
	CONFIG_NAND_SZ_ROOTFS \
) // 0xCD3

#define NAND_SS_BASE_BLK	\
( \
	CONFIG_NAND_SZ_IPL + \
	CONFIG_NAND_SZ_PNLBL + \
	CONFIG_NAND_SZ_RESERVED0 + \
	CONFIG_NAND_SZ_KERNEL + \
	CONFIG_NAND_SZ_ROOTFS + \
	CONFIG_NAND_SZ_RESERVED1 + \
	CONFIG_NAND_SZ_RWVOL + \
	CONFIG_NAND_SZ_ADJVOL + \
	CONFIG_NAND_SZ_RESERVED2 \
) // 0xDEC

#define CONFIG_NAND_SZ_BAD_MAX		(   7 * 128 / 128)	// 1MB - 128 KB

#define printf(arg...)		do { } while (0)

#define DIV_ROUND_UP(n,d) (((n) + (d) - 1) / (d))

#define HZ		200
#define BL_HZ		1000	/* Tick frequency in bootloader */
#define jiffies_to_ticks(j)	((j) * ((BL_HZ)/(HZ)))

#endif
