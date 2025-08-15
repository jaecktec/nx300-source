//==============================================================================
// DRIMe4 
//
//	0.7  IPL & PNLBL & DNLOADER merge
//
//==============================================================================
//==============================================================================
// Main Routine for IPL (Initial Program Load)
//
//	0.5   2011.12.xx   apply lpddr2 dram inital code
//	0.6   2012.01.03   add test code for warm boot ( under working )
//==============================================================================
//==============================================================================
// DRIMe4 PNLBL Ver0.4
//    Nand Bootloader ( Second Stage Loader )
//    For SLP Booting
//	20120120  remove wait key input dummy code - request from 김원정책임 
//	20120127  add bus tunning for movie recode - request from 김진동선임
//==============================================================================
//==============================================================================
// DRIMe4 FLASH Programming
//
//	0.1  Initial Version
//	0.3  Modify All block erase to calculate erase block
//	0.5  Modify Max Erase Block Number Calculate. Bad block erasing shift in block erase function.
//	0.6  Modify for Block Erase(erase before write) & Boot mode detection. (ignore SYS_CFG1)
//
//==============================================================================
#include "typedef.h"
#include "BoardConfig.h"
#include "D4_RegAddr.h"
#include "board_primitive_api.h"
#include "PNL.h"
#include "common.h"
#include "params.h"
#include "config.h"
#if defined (CONFIG_PNLBL)
#include "memory.h"
#include "cmd_bootss.h"
#include "interrupts.h"
#include "nfc.h"
#include "dev_init.h"
#include "tff.h"
#elif defined (CONFIG_DNLOADER)
#include "coprocessor.h"
#include "romfs.h"
#endif
#include "sdmmc.h"
#include "version_information.h"

uart_putc_type uart_putc;
uart_getc_type uart_getc; 

//int key =0;

/******************************************************************************/
/*  Local Definition                                                          */
/******************************************************************************/
#define WBOOT_RESUME_ADDRESS	(__DRAM_BASE + 0x1FFFFFE0)
#define RESUME_POINT_MAGIC  (0x2bedf00d)

#define WBOOT_SDMMC_DMA_ADDRESS	(__DRAM_BASE + 0x1FFFFFE4)

#define WBOOT_BOOTTYPE_ADDRESS	(__MSRAM_BASE + 0xFFFF0)
#define BOOTTYPE_PW_MAGIC  (0x34dc9220) /* power */
#define BOOTTYPE_SHT_MAGIC  (0xac96d313) /* shutter */
#define BOOTTYPE_SD_MAGIC  (0x00d28b3f) /* sd card */
#define BOOTTYPE_BTR_MAGIC  (0x3c922ff3) /* battery */

#define BOOTTYPE_CLR_MAGIC  (0xceb4c2d1) /* init */
#define BOOTTYPE_ERR_MAGIC  (0x3fa394f2) /* error */

#define BOOT_BOOTMODE_ADDRESS	(__MSRAM_BASE + 0x1FFE0)
#define BOOTMODE_COLDBOOT_MAGIC  (0x434f4c44) /* cold boot */
#define BOOTMODE_SNAPSHOT_MAGIC  (0x534e4150) /* snapshot boot */

#define WBOOT_SDIO_DMA_ADDRESS	(__DRAM_BASE + 0x1FFFFFEC)
#define WBOOT_EVENT_BUFF_DMA_ADDRESS	(__DRAM_BASE + 0x1FFFFFF0)
#define WBOOT_CTRL_BUFF_DMA_ADDRESS	(__DRAM_BASE + 0x1FFFFFF4)
#define WBOOT_EP0_TRB_DMA_ADDRESS	(__DRAM_BASE + 0x1FFFFFF8)

#define FLASH_SECTOR_SIZE	512

#ifndef DDR_TYPE_DEF
#error You must define DDR TYPE. Check config.h
#endif

#define PMU_ISOEN DRIME4_PA_PWMAN_CTRL + 0x30
#define PMU_SCPRE DRIME4_PA_PWMAN_CTRL + 0x34
#define PMU_SCALL DRIME4_PA_PWMAN_CTRL + 0x38
#define PMU_HW_GPU 0x1;

#define CMU_GCLKCON1 DRIME4_PA_CLOCK_CTRL + 0x20
#define CMU_GCLKCON1_GPU (1<<21)


#define BOOTMODE_PARAM_ENABLE			// Peter

#define BOOTMODE_PARAM_ADDRESS			(0x702FFFF4)
#define BOOTMODE_PARAM_SNAPSHOT			(0x20121017)
#define BOOTMODE_PARAM_WARMBOOT			(0x20000101)
#define BOOTMODE_PARAM_COLDBOOT			(0x19500625)
#define BOOTMODE_PARAM_MODECLEAR		(0x0)

#define BATT_STARTLEV_CHECK


/******************************************************************************/
/*  Internal Data Structure Definition                                        */
/******************************************************************************/

typedef enum D4_BOOT_STATE
{
	BOOTROM_OK,
	BOOTROM_PROC_DONE 		= BOOTROM_OK,
	
	BOOTROM_UNSUPPORT_MODE,
	BOOTROM_FLASH_INIT_FAIL,
	BOOTROM_SD_INIT_FAIL,

	BOOTROM_FS_MOUNT_FAIL,
	BOOTROM_FILEOPEN_FAIL,
	BOOTROM_FILEWRITE_FAIL,
	
	BOOTROM_STATE_MAX 		= 0Xff,
	
}BOOTSTATE;

typedef enum BOOT_CONFIG
{
	NOR_BOOT    	= 0x0,	// 0000
	NOR_PROGRAM 	= 0x1,	// 0001
	NAND_BOOT 		= 0x2,	// 0010
	NAND_PROGRAM	= 0x3,	// 0011
	eMMC_PROGRAM	= 0x5,	// 0101
	eMMC_BOOT		= 0x7,	// 0111
	BOOT_MAX		= 0xF	// 1111

}BOOTCONFIG;

enum DDR_DQ_CAL
{	
	DDR_DQ_CAL_OK,
	DDR_DQ_CAL_FAIL,
	DDR_DQ_CAL_MAX 	
};



/******************************************************************************/
/*  Internal Variables                                                        */
/******************************************************************************/

BOOTMODE g_boot_mode = BOOT_MODE_MAX;
unsigned int ImgInfo[INFO_TBL_SIZE];		/* total 512byte..  refer to WINFO  */

//#if defined (CONFIG_DNLOADER)
unsigned int FLASH_BadList[MAX_BADBLOCK] = {0, };		/* bad block list */
unsigned int FLASH_numBadBlk = 0; 			/* number of badblock */
unsigned int FLASH_BadCnt = 0;;				/* current bad block count */
//#endif

extern int do_bootloader_prompt();

/*
	----------------------------------------------------------------
	ImgInfo[00] : Image number (IPL+Loader(uBoot/PNLBL)+kernel+datafile etc..)
	----------------------------------------------------------------
	ImgInfo[01] : IPL(1st) start block
	ImgInfo[02] : IPL(1st) address
	ImgInfo[03] : IPL(1st) size
	----------------------------------------------------------------
	ImgInfo[04] : Loader(2nd) start block
	ImgInfo[05] : Loader(2nd) address
	ImgInfo[06] : Loader(2nd) size
	----------------------------------------------------------------
	ImgInfo[07] : Kernel(3rd) start block
	ImgInfo[08] : Kernel(3rd) address
	ImgInfo[09] : Kernel(3rd) size
	 ----------------------------------------------------------------
	   -
	   -
	   -
	----------------------------------------------------------------
	ImgInfo[28] : 10th image start block
	ImgInfo[29] : 10th image address
	ImgInfo[30] : 10th image size
	----------------------------------------------------------------
	ImgInfo[31] : Bad block number
	----------------------------------------------------------------
	ImgInfo[32] : Bad block List ( 80 )
	   -
	ImgInfo[111] : Bad block List
	----------------------------------------------------------------
	ImgInfo[112] : unused block
	   -
	ImgInfo[127] : D4 e-Fuse Data (for d4 core voltage control)
	----------------------------------------------------------------
	
*/


/******************************************************************************/
/*  Local Function Definition                                                 */
/******************************************************************************/

/******************************************************************************/
#if defined(CONFIG_IPL)
static inline void mlcd_gpio_init()
{
// lcd gpio init
	*(volatile unsigned int *)(0x3013001C) = 0x00030800;	// MLCD RESET GPIO
	*(volatile unsigned int *)(0x30130024) = 0x00030800;	// MLCD POWER GPIO
	*(volatile unsigned int *)(0x30050400) |= (1<<7);		// MLCD RESET OUTPUT
	*(volatile unsigned int *)(0x30051400) |= (1<<1);		// MLCD POWER OUTPUT

// lcd panel power enable
	*(volatile unsigned int *)(0x300503FC) &= ~(1<<7);		// MLCD RESET LOW
	*(volatile unsigned int *)(0x300513FC) |= (1<<1);		// MLCD POWER ON

// touch power gpio init
	*(volatile unsigned int *)(0x301303C8) = 0x00030800;	// TOUCH POWER GPIO
	*(volatile unsigned int *)(0x30067400) |= (1<<3);	// TOUCH POWER OUTPUT
	*(volatile unsigned int *)(0x300673FC) &= ~(1<<3);		// TOUCH POWER LOW
}

static inline void mlcd_reset()
{
#ifdef CONFIG_PROJECT_NX300
	// MLCD RESET HIGH
	*(volatile unsigned int *)(0x300503FC) |= (1<<7);
#endif
	// TOUCH POWER HIGH
	*(volatile unsigned int *)(0x300673FC) |= (1<<3);
}
#endif

static int CheckBatteryStartLevel(void)
{
	int iRet = 0;
	unsigned int uiTmp, uiBattChkStat, uiBattLev, uiBattLevStart = 1333;

	uiBattChkStat = BatteryLevelCheck(&uiTmp);
	uiBattLev = ((uiTmp * 100) / 2275) * 10;

#ifdef CONFIG_PROJECT_NX2000
	if(GetBoardVersion() >= eBdVer_PV1)
	{
		uiBattLevStart = 1251;
	}
#elif defined (CONFIG_PROJECT_NX300)
	if(GetBoardVersion() >= eBdVer_PV4)
	{
		uiBattLevStart = 1251;
	}
#endif

	while((uiBattChkStat == 1) || (uiBattLev <= uiBattLevStart))
	{
		iRet++;
		DelayMillisecond(50);
		
		uiBattChkStat = BatteryLevelCheck(&uiTmp);
		uiBattLev = ((uiTmp * 100) / 2275) * 10;
		
		uart_puts("[PMS] Battery Start Level : ");
		uart_put_dec_to_hex(uiBattLev);
		uart_puts("\n");
		
		if(iRet >= 4)
		{
			if(uiBattChkStat == 1)
			{
				iRet = -1;
				uart_puts("[PMS] Battery Start Level Check Error!\n");
				break;
			}
			else
			{
				pcu_hold_set();
				d4_pcu_ddrdpoh_set();
				d4_pcu_off_set();
				while(1);
			}
		}
		else
		{}
	}

	return iRet;
}


static inline int ChkDev_NAND(void)
{
	int ret = 0;
#ifndef CONFIG_T32
#ifndef CONFIG_PNLBL
	/* in case pnlbl, nand controller has already initialized */
	init_nand_controller();
#endif
	PNL_Init();
	ret = PNL_Open();
	if( ret )
	{
		uart_puts("PNL open failed !!\n");
		while (1);
	}
#endif
#ifdef CONFIG_DNLOADER
	{
		uart_puts("> Check Nand Status\n");
		unsigned int bad = nand_ChkInitialBadBlk();
		uart_puts("> Number of Bad : ");
		uart_put_int(bad);
		uart_putc('\n');
#if 0
		if( bad )
		{
			uart_puts("> Erase Whole Nand \n");
			nand_EraseBlocks(0, 4096);
			uart_puts("> Check Nand Status\n");
			bad = nand_ChkInitialBadBlk();
			uart_puts("> Number of Bad : ");
			uart_put_int(bad);
			uart_putc('\n');
		}
#endif
	}
#endif

	return ret;
}

#if defined (CONFIG_DNLOADER)
static void display_Status(BOOTSTATE Result)
{
	/* show error status */

	switch(Result){
		case  BOOTROM_PROC_DONE :
			uart_puts("> Finish\n");
			break;

		case  BOOTROM_FILEOPEN_FAIL :
			uart_puts("> FILE OPEN ERR\n");
			break;
		case  BOOTROM_FLASH_INIT_FAIL :
			uart_puts("> Init Fail\n");
			break;
		case  BOOTROM_FILEWRITE_FAIL :
			uart_puts("> WRITE ERR\n");
			break;

		default :
			break;
	}
}
#endif

#if defined (CONFIG_IPL) || (CONFIG_DNLOADER)
static int sysMem_Setup(void)
{
	/* gpio 10ch, 5bit 0 -> 1 for DDR setting */
	__REGw(0x3005a400) = 0x00000020;
	__REGw(0x3005a3fc) = 0x00000020;
	DelayMillisecond(1);
	 
#ifdef CONFIG_PROJECT_NX2000
	#include "init_ddr3_400M.h"
#else
	#if defined(CONFIG_DNLOADER)
		#include "init_lpddr2_400M.h"
	#else
		#if (DDR_TYPE_DEF == DDR3_400MHZ)
		#include "init_ddr3_400M.h"
		#elif (DDR_TYPE_DEF == DDR3_533MHZ)
		#include "init_ddr3_533M.h"
		#elif (DDR_TYPE_DEF == LPDDR2_400MHZ)
		#include "init_lpddr2_400M.h"
		#elif (DDR_TYPE_DEF == LPDDR2_480MHZ)
		#include "init_lpddr2_480M.h"
		#elif (DDR_TYPE_DEF == LPDDR2_500MHZ)
		#include "init_lpddr2_500M.h"
		#elif (DDR_TYPE_DEF == LPDDR2_533MHZ)
		#include "init_lpddr2_533M.h"
		#else	
		uart_puts("DDR Type Not Defined!!\n");
		#endif
	#endif
#endif
}
#endif

static inline void sysMem_Wakeup(void)
{

#ifdef CONFIG_PROJECT_NX2000
	#include "wakeup_ddr3_400M.h"
#else
	#if defined(CONFIG_DNLOADER)
		#include "wakeup_lpddr2_400M.h"
	#else
		#if (DDR_TYPE_DEF == DDR3_400MHZ)
		#include "wakeup_ddr3_400M.h"
		#elif (DDR_TYPE_DEF == DDR3_533MHZ)
		#include "wakeup_ddr3_533M.h"
		#elif (DDR_TYPE_DEF == LPDDR2_400MHZ)
		#include "wakeup_lpddr2_400M.h"
		#elif (DDR_TYPE_DEF == LPDDR2_480MHZ)
		#include "wakeup_lpddr2_480M.h"
		#elif (DDR_TYPE_DEF == LPDDR2_500MHZ)
		#include "wakeup_lpddr2_500M.h"
		#elif (DDR_TYPE_DEF == LPDDR2_533MHZ)
		#include "wakeup_lpddr2_533M.h"
		#else	
		uart_puts("DDR Type Not Defined!!\n");
		#endif
	#endif
#endif
}

static void BSP_Init(void)
{
	/* clock initialize -> Reset only arm clock */
	SetClockFreqeunce();

#if defined (CONFIG_IPL)	
	#ifdef CONFIG_PROJECT_NX2000
		// DSP Core Voltage Change (1.01V -> 0.98V)
		*(volatile unsigned int *)(0x301300f8) = 0x00010800;
		*(volatile unsigned int *)(0x301300fc) = 0x00010800;		
		*(volatile unsigned int *)(0x30057400) |= 0x000000c0;		// Output Direction : OUT
		
		if(GetBoardVersion() == eBdVer_PV1 || GetBoardVersion() == eBdVer_PV1B)
		{
			*(volatile unsigned int *)(0x301301e0) = 0x00030840;		// LCD_ESD_RESET : GPIO_12(4)	
			*(volatile unsigned int *)(0x3005c400) &= 0xef; 			// LCD_ESD_RESET : GPIO_12(4)	Input
		}
		else
		{
			*(volatile unsigned int *)(0x301301dc) = 0x00030840;		// LCD_ESD_RESET : GPIO_12(3)	Input
			*(volatile unsigned int *)(0x301301e0) = 0x00030800;		// TP105 : GPIO_12(4)	
			*(volatile unsigned int *)(0x3005c400)  &= 0xf7; 			// LCD_ESD_RESET : GPIO_12(3)	Input
			*(volatile unsigned int *)(0x3005c400) |= 0x10; 			// TP105 : GPIO_12(4)	Ountput
		}

		*(volatile unsigned int *)(0x301303ec) = 0x00030800;		// TP30 : GPIO_24(4)	
		*(volatile unsigned int *)(0x30068400) |= 0x10; 			// GPIO_24G Direction		
	#else
		*(volatile unsigned int *)(0x301301e0) = 0x00030840;		// TP105 : GPIO_12(4)	
		*(volatile unsigned int *)(0x3005c400) |= 0x10;				// GPIO_12G Direction

		*(volatile unsigned int *)(0x301303ec) = 0x00030800;		// TP30 : GPIO_24(4)	
		*(volatile unsigned int *)(0x30068400) |= 0x10;				// GPIO_24G Direction		
	#endif

	mlcd_gpio_init();
#endif

	SW_DBG_P0_HIGH();

#ifdef CONFIG_DNLOADER
	*(volatile unsigned int *)(0x30130010) = 0x3084B;				// GPIO_0(4) LCD FLIP gpio pull down
	*(volatile unsigned int *)(0x30050400) &= ~(1<<4);				// GPIO_0(4) LCD FLIP input
	SetSDPadControl();
#endif
	//VIC_Init();
	//InitTimer();

#if defined (CONFIG_IPL)		
	rADC_PWR_DN = 0;
#endif

	UART0_Init();
	uart_putc=uart_putc_poll;
	uart_getc=uart_getc_poll;

#if defined (CONFIG_PNLBL)
	//EnableIRQ();

	// Sonics bus tune -> API 가 없음.
	*(volatile unsigned long *)0x5e002900 = 0xff; 		// IPCM QoS
	*(volatile unsigned long *)0x5e003100 = 0x10; 		// EP QoS

	// DREX tune -> API 없음.
	*(volatile unsigned long *)0x50000000 &= ~(0xffff0000);
	*(volatile unsigned long *)0x50000000 |= 0x00ff0000;

	int data;
	/* Off HSIC*/
	Inp32(__CLOCK_CTRL_BASE+ 0x20,data);
	data |= 0x10;
	Outp32(__CLOCK_CTRL_BASE+ 0x20,data);
	
	Outp32(__PLATFORM_CTRL_BASE+ 0x304,0x00000001);
	Outp32(__HSIC_BASE+ 0xF0008,0x00000003);
	Outp32(__HSIC_BASE+ 0xF001C,0x00000005);
	
	Inp32(__CLOCK_CTRL_BASE+ 0x20,data);
	data &= ~(0x10);
	Outp32(__CLOCK_CTRL_BASE+ 0x20,data);
	Outp32(__PLATFORM_CTRL_BASE+ 0x304,0x00000000);

#endif

	VersionInfo_Initialize();

}

#if 0
static unsigned long __get_old_ddr_checksum()
{
	return __REGw(WBOOT_RESUME_ADDRESS + 0x1C);
}

static void __clr_old_ddr_checksum()
{
	__REGw(WBOOT_RESUME_ADDRESS + 0x1C) = 0;
}

static unsigned long __get_ddr_checksum()
{
    unsigned long addr = 0xc0000000;
    unsigned long sum = 0;

    for (; addr < 0xe0000000; addr += 4)
    {
        sum += *(volatile unsigned long *)addr; 
    }

    return sum;
}
#endif

#if defined (CONFIG_PNLBL)
static inline u32 do_warm_boot(void)
{
	u32 resume_point=0, image_check=0;
	struct swsusp_header sw_hdr;

    resume_point = __REGw(WBOOT_RESUME_ADDRESS);
    uart_puts("resume point:\t");
    uart_put_int(resume_point);

    if (!(resume_point >= DRAM_START_ADDR && 
		resume_point < DRAM_END_ADDR))
		return 0;
    
	sw_hdr.sdmmc_dma = __REGw(WBOOT_SDMMC_DMA_ADDRESS);
	sw_hdr.sdio_dma = __REGw(WBOOT_SDIO_DMA_ADDRESS);
	sw_hdr.event_buff_dma = __REGw(WBOOT_EVENT_BUFF_DMA_ADDRESS);
	sw_hdr.ctrl_buff_dma = __REGw(WBOOT_CTRL_BUFF_DMA_ADDRESS);
	sw_hdr.ep0_trb_dma = __REGw(WBOOT_EP0_TRB_DMA_ADDRESS);

    image_check = __REGw(resume_point - 0x4);
    uart_puts("resume point magic number:\t");
    uart_put_int(image_check);
    
    if (image_check == RESUME_POINT_MAGIC) {
		g_boot_mode = WARM_BOOT;
		outer_cache.sync = NULL;
		cleanup_before_linux();

		// Platform device re-init for warm-boot
		
		drime4_init_cache();
		drime4_init_irq();
		drime4_timer_init();
		drime4_ss_udc_modinit();
		drime4_dev_init(&sw_hdr);

		drime4_led_suspend();
		drime4_nand_suspend();
		drime4_spi_suspend();

		// Jump to resume point
		uart_puts("Resume point found\n");
		//m_delay(700);
		drime4_init(&sw_hdr);

#ifdef BOOTMODE_PARAM_ENABLE
		*(volatile unsigned int *)BOOTMODE_PARAM_ADDRESS = BOOTMODE_PARAM_WARMBOOT;
#endif	

		#ifdef BATT_STARTLEV_CHECK			// For Warm Boot
		CheckBatteryStartLevel();
		drime4_adc_init();
		#endif

		SW_DBG_P0_LOW();
		return resume_point;
	}
	else {
		uart_puts("Resume point broken\n");
	}
	return 0;
}

extern void cache_on(unsigned int pg_dir_end);
extern void cache_off(void);
extern void cache_clean_flush(void);
#endif

static inline void print_bootloader(void)
{
	uart_puts("\n");
	uart_puts("=======================================\n");
#if defined (CONFIG_IPL)	
	uart_puts("  DRIMe4 IPL                           \n");	
#elif defined (CONFIG_PNLBL)
	uart_puts("  DRIMe4 PNLBL           \n");	
#elif defined (CONFIG_DNLOADER)
	uart_puts("  DRIMe4 FLASH DOWNLOADER              \n");	
#endif
	uart_puts("     ");
	uart_puts(VERSION);
	uart_puts("     ");
	uart_puts(DATE);
	uart_puts("\n");
	uart_puts("=======================================\n");
	uart_puts("\n");
}

static inline void print_armclock(void)
{
#if defined(ARM_800Mhz)
	uart_puts("> DRIMe4 ARM Core Clock (800Mhz)\n"); 
#elif defined(ARM_700Mhz)
	uart_puts("> DRIMe4 ARM Core Clock (700Mhz)\n"); 
#elif defined(ARM_600Mhz)
	uart_puts("> DRIMe4 ARM Core Clock (600Mhz)\n"); 
#elif defined(ARM_500Mhz)
	uart_puts("> DRIMe4 ARM Core Clock (500Mhz)\n"); 
#elif defined(ARM_400Mhz)
	uart_puts("> DRIMe4 ARM Core Clock (400Mhz)\n"); 
#elif defined(ARM_200Mhz)
	uart_puts("> DRIMe4 ARM Core Clock (200Mhz)\n"); 
#else
#error You must define ARM Core Clock
#endif
}

static inline void print_boardversion(void)
{
#if defined (CONFIG_IPL) || (CONFIG_DNLOADER)
	#ifdef CONFIG_PROJECT_NX2000
	uart_puts("> Board Version is NX2000 ");
	#else
	uart_puts("> Board Version is NX300 ");
	#endif
	uart_puts(GetBoardVersionName());
	uart_puts("!\n");
#endif
}


#if defined (CONFIG_PNLBL)
#define GPU 0x1
#define PP 0x2
#define IPCM 0x4
#define IPCS 0x8
#define EP 0x10
#define BAYER 0x20
#define DP 0x40
#define JPEG 0x80
#define CODEC 0x100

static inline int gpu_off(void)
{
	int data;
#if ! defined(_CONTROL_PMU_)
/* ISOEN */
	Inp32(PMU_ISOEN, data);
	data = data | PMU_HW_GPU;
	Outp32(PMU_ISOEN, data);

/* SCPRE */
	Inp32(PMU_SCPRE, data);
	data = data | PMU_HW_GPU;
	Outp32(PMU_SCPRE, data);

/* SCALL */
	Inp32(PMU_SCALL, data);
	data = data | PMU_HW_GPU;
	Outp32(PMU_SCALL, data);

/* Clock Gating*/
	Inp32(CMU_GCLKCON1, data);
	data = data & (~CMU_GCLKCON1_GPU);
	Outp32(CMU_GCLKCON1, data);
#else
//	uart_puts("gpu control\n");

/* ISOEN */
	Inp32(PMU_ISOEN, data);
	data = data | IPCM | PP | IPCS | BAYER | /*JPEG | CODEC*/ GPU;
	Outp32(PMU_ISOEN, data);

/* SCPRE */
	Inp32(PMU_SCPRE, data);
	data = data | IPCM | PP | IPCS |  BAYER | /*JPEG | CODEC*/ GPU;
	Outp32(PMU_SCPRE, data);

/* SCALL */
	Inp32(PMU_SCALL, data);
	data = data | IPCM | PP | IPCS |  BAYER | /*JPEG | CODEC*/ GPU;
	Outp32(PMU_SCALL, data);

/* Clock Gating*/
	Inp32(CMU_GCLKCON1, data);
	data = data & (~CMU_GCLKCON1_GPU);
	Outp32(CMU_GCLKCON1, data);

#if 0
/* SDIO1  Off */
	Inp32(DRIME4_VA_PLATFORM_CTRL+SD_CLK_GATE, data);
	data = data & ~(0x1<<1);
	Outp32(DRIME4_VA_PLATFORM_CTRL+SD_CLK_GATE, data);

	Inp32(DRIME4_VA_CLOCK_CTRL+0x20, data);
	data = data & ~(0x1<<1);
	Outp32(DRIME4_VA_CLOCK_CTRL+0x20, data);
#endif
#endif
	return 0;
}

#if 0
static inline int test_rtc_reset()
{
	int value = 0;
	int y,m,d,w;
	y=m=d=w=0;

	Outp32(__RTC_BASE+0x0,0x3);

	// year
	Inp32(__RTC_BASE+0x20, y);
	Uart_Printf("year %x\n", y);
	// mon
	Inp32(__RTC_BASE+0x1c, m);
	Uart_Printf("mon %x\n", m);	
	// day
	Inp32(__RTC_BASE+0x14, d);
	Uart_Printf("day %x\n", d);	
	// week
	Inp32(__RTC_BASE+0x18, w);
	Uart_Printf("week %x\n", w);	

	Outp32(__RTC_BASE+0x0,0x0);

	if (y != 0x5555 || m !=0xa || d != 0x35 ){
		Uart_Printf("rtc reset ");

		Outp32(__RTC_BASE+0x0,0x3);

		Outp32(__RTC_BASE+0x4c, 0x0);
		
		// year
		Outp32(__RTC_BASE+0x20, 0x5555);
		// mon
		Outp32(__RTC_BASE+0x1c, 0xa);
		// day
		Outp32(__RTC_BASE+0x14, 0x35);
		// week
		Outp32(__RTC_BASE+0x18, 0x5);


		Outp32(__RTC_BASE+0x0,0x0);

		/* shutdown*/
		uart_puts("shutdown\n");
		d4_pcu_ddrdpoh_set();
		d4_pcu_off_set();
	}
}
#endif

static inline int check_pw_type(BOOTMODE bootmode)
{
	int pwon_type = 0;
	int key = 0;
#if defined (CONFIG_T32)
	Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_PW_MAGIC);
	uart_puts("on by pow t32\n");
	return 0;
#endif
	pwon_type = get_pcu_startup();
	pcu_hold_set();
	
	/* register clear */
	Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_CLR_MAGIC);
	
	/* set power key 1_0 to gpio */
	Inp32(__GPIO_BASE+0x13FC, key);
	key = key & 0x1;
#if 0	
	if(pwon_type == -1){
		uart_puts("power on error !!!\n");
		return -1;
	}
#endif


#if defined (CONFIG_PROJECT_NX300)
		if ( (bootmode == WARM_BOOT) && (pwon_type == 4) && (GetBoardVersion() < eBdVer_PR1B) )
#else
		if (bootmode == WARM_BOOT && (pwon_type == 4))
#endif
		{
			/* 4 - internal rtc, 3 - external rtc boot */
			/* shutdown*/
			uart_puts("- shutdown -\n");
			d4_pcu_ddrdpoh_set();
			d4_pcu_off_set();
		} else {
			/* write power on tye to DDR */
			if (key == 1){ /*power lever off*/
				//uart_puts("pw lever off\n");
				drime4_gpio_led_init(0);
				switch(pwon_type){
					case 0:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_PW_MAGIC);
						uart_puts("on by pow 0\n");
						break;
					case 1:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_SHT_MAGIC);
						uart_puts("on by shu 1\n");
						break;
					case 2:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_BTR_MAGIC);
						uart_puts("on by bat 2\n");
						break;
					case 3:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_SD_MAGIC);
						uart_puts("on by ex-rtc 3\n");
						break;
					case 4:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_BTR_MAGIC);
						uart_puts("on by rtc 4\n");
						break;

					default :
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_BTR_MAGIC);
						uart_puts("boot type error\n");
				}
			}else{ /*power lever on*/
				drime4_gpio_led_init(1);
				switch(pwon_type){
					case 0:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_PW_MAGIC);
						uart_puts("on by pow 0\n");
						break;
					case 1:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_SHT_MAGIC);
						uart_puts("on by shu 1\n");
						break;
					case 2:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_PW_MAGIC);
						uart_puts("on by pow 2\n");
						break;
					case 3:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_PW_MAGIC);
						uart_puts("on by ex-rtc 3\n");
						break;
					case 4:
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_PW_MAGIC);
						uart_puts("on by rtc 4\n");
						break;

					default :
						Outp32(WBOOT_BOOTTYPE_ADDRESS, BOOTTYPE_BTR_MAGIC);
						uart_puts("boot type error\n");
				}
			}
		}
	

	return 0;
}
#endif

#if defined (CONFIG_IPL)
static inline u32 do_ipl(void)
{
	u32 loader_size = 0;	/* block or page number */
	u32 page_size;

//        unsigned int ImgInfo[INFO_TBL_SIZE] = { 0x3, 0x0, 0x0, 0x2000, 0x1,
//                                        0x70200000,0x10000, 0x3,
 //                                       0xC0007FC0,0x700000, };
	
	nand_getImgInfo(ImgInfo);

#ifdef CONFIG_PROJECT_NX2000
	if(GetBoardVersion() >= eBdVer_PV1)
	{
		unsigned int EfuseMode;
		
		/*
			Type	IDS(mA)							-------------------------------------------------------------------
			-----------------											DEF (AB27)		TOL (AB25) 		DSP Core Voltage
			0		Not Fused						-------------------------------------------------------------------
			1		     ~  20							Mode0 ( ~ 40mA)		H 				H 				1.00V 
			2	 	 21 ~  30							Mode1 (41~50mA)		H 				L 				0.98V 
			                   ...							Mode2 (51~60mA)	 	L 				H 				0.95V 
			14		141 ~ 150						Mode3 (61mA ~ )		L 				L				0.93V 
			15		151 ~   (or Error Chip)				-------------------------------------------------------------------		
		*/

		switch(ImgInfo[WINFO_D4_EFUSE_TYPE])
		{
			case 1:
			case 2:
			case 3:	
				EfuseMode = 0;
				*(volatile unsigned int *)(0x300573fc) |= 0x000000c0;		// AB27(GPIO7_6) : H,	AB25(GPIO7_7) : H
				break;

			case 4:
				EfuseMode = 1;
				*(volatile unsigned int *)(0x300573fc) |= 0x00000040;		// AB27(GPIO7_6) : H
				*(volatile unsigned int *)(0x300573fc) &= 0x0000007f;		// AB25(GPIO7_7) : L	
				break;
				
			case 5:
				EfuseMode = 2;
				*(volatile unsigned int *)(0x300573fc) &= 0x000000bf;		// AB27(GPIO7_6) : L
				*(volatile unsigned int *)(0x300573fc) |= 0x00000080;		// AB25(GPIO7_7) : H
				break;

			case 15:
				uart_puts("[D4 e-Fuse] Warning! IDS over than 151mA or D4 Chip Error!\n");				
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
				EfuseMode = 3;
				*(volatile unsigned int *)(0x300573fc) &= 0x0000003f;		// AB27(GPIO7_6) : L,	AB25(GPIO7_7) : L
				break;
				
			default:
				EfuseMode = 1;
				*(volatile unsigned int *)(0x300573fc) |= 0x00000040;		// AB27(GPIO7_6) : H
				*(volatile unsigned int *)(0x300573fc) &= 0x0000007f;		// AB25(GPIO7_7) : L	
				uart_puts("[D4 e-Fuse] Warning! No e-Fuse Data!\n");
				break;

		}
		
		uart_puts("[D4 e-Fuse] Data: ");
		uart_put_dec_to_hex(ImgInfo[WINFO_D4_EFUSE_TYPE]);
		uart_puts(",   Mode: ");
		uart_put_dec_to_hex(EfuseMode);
		uart_puts("\n");	
	}
#endif		

	page_size = Get_Nand_SctPerPag()*FLASH_SECTOR_SIZE;
	// byte >> Sector >> page >> block  + 1
	loader_size = ((ImgInfo[WINFO_LOADER_SIZE] >> 9) >> Get_SftSctperPage()) + 1 ;	
	if((ImgInfo[WINFO_LOADER_SIZE] & (page_size-1)) == 0)
	{
		loader_size = loader_size - 1;	// page size면 +1 한걸 없앤다.
	}
	uart_puts("Loading PNLBL Image\n");
	loader(ImgInfo[WINFO_LOADER_START], loader_size, ImgInfo[WINFO_LOADER_ADDR]);	
	uart_puts("=======================================\n");

	mlcd_reset();

	SW_DBG_P0_LOW();
	return ImgInfo[WINFO_LOADER_ADDR];
}
#elif defined (CONFIG_PNLBL)


#define INPUT_DISABLE(add, data) \
	Inp32(add  ,data); \
	data = data & ~(1<<6);  \
	Outp32(add  ,data); 

static inline int do_gpio_init()
{
	int data;

	int offset_pwm4 = 0x01F4;
	//int cur_pwkey = 0;

	Inp32(__GLOBAL_CTRL_BASE+offset_pwm4, data);
	data = data | 0x10008;//PCON_WRT Enable, PE Enalbe
	data = data & (~(1<<2)); //PS 0 (pull down)
	Outp32(__GLOBAL_CTRL_BASE+offset_pwm4, data);

	/* power key 1_0 */
	Outp32(__GLOBAL_CTRL_BASE+ 0x20,0x00030840);
	Inp32(__GPIO_BASE+0x1400, data);
	data = data & 0xFFFFFFFE; 
	Outp32(__GPIO_BASE+0x1400,data);

/*
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x0C, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x14, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x1C, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x28, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0xA8, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0xB4, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x10C, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x110, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x114, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x118, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x120, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x124, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x128, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x12C, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x1B8, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x1EC, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x1F0, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3C8, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3CC, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3D0, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3D4, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3D8, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3DC, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3E0, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3E4, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3E8, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3F0, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3F4, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3F8, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x3FC, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x400, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x404, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x408, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x40C, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x410, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x418, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x428, data);
	INPUT_DISABLE(__GLOBAL_CTRL_BASE+0x42C, data);


	Outp32(__GLOBAL_CTRL_BASE+0x8    ,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x10  ,0x3084D);
	Outp32(__GLOBAL_CTRL_BASE+0x24  ,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0xE8  ,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0xEC  ,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0xF4  ,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0xF8  ,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0xFC  ,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x100,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x104,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x108,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x174,0x30148);
	Outp32(__GLOBAL_CTRL_BASE+0x1B4,0x30148);
	Outp32(__GLOBAL_CTRL_BASE+0x1D8,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x1DC,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x1E0,0x3084D);
	Outp32(__GLOBAL_CTRL_BASE+0x1E4,0x30148);
	Outp32(__GLOBAL_CTRL_BASE+0x1E8,0x30148);
	Outp32(__GLOBAL_CTRL_BASE+0x208,0x30148);
	Outp32(__GLOBAL_CTRL_BASE+0x20C,0x30148);
	Outp32(__GLOBAL_CTRL_BASE+0x210,0x30148);
	Outp32(__GLOBAL_CTRL_BASE+0x244,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0x248,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0x3A4,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0x3A8,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0x3AC,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0x3B0,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0x3B4,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0x3B8,0x30840);
	Outp32(__GLOBAL_CTRL_BASE+0x3BC,0x30148);
	Outp32(__GLOBAL_CTRL_BASE+0x3C4,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x3EC,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x414,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x428,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x42C,0x30848);
	Outp32(__GLOBAL_CTRL_BASE+0x440,0x30248);
	Outp32(__GLOBAL_CTRL_BASE+0x444,0x30248);
	Outp32(__GLOBAL_CTRL_BASE+0x448,0x30248);
	Outp32(__GLOBAL_CTRL_BASE+0x44C,0x30248);
*/
	return 0;
}

extern int g_load_state;
int g_nBadBlks;

extern void drime4_led_on_for_update(void);

#ifdef CONFIG_SNAPSHOT_CRC
extern u32 crc32;
#endif /* CONFIG_SNAPSHOT_CRC */

int do_boot_kernel(BOOTMODE bootmode)
{
	u32 loader_size = 0;	/* block or page number */
	u32 page_size;

#ifndef CONFIG_T32
	int r;
	unsigned int nBlk;
	struct swsusp_header *sw_hdr = (struct swsusp_header *)CONFIG_SYS_SNAPSHOT_BASE;
	unsigned int nNewBlks, nNewPbn;

	nand_getImgInfo(ImgInfo);

	/* set up exceptions */
	interrupt_init();
	/* enable exceptions */
	enable_interrupts();

	outer_cache.sync = NULL;
	cleanup_before_linux();

	cache_on(CONFIG_SYS_PAGE_DIR_END);
	enable_interrupts();

	copy_image_init();

	nDMA_InitIntr();

#ifdef CONFIG_SCORE_TEST
	/* Enable GPIO24-port0 */
	*(volatile unsigned int *)0x30068400 = *(volatile unsigned int *)0x30068400 | 0x01;
	/* Set GPIO24-port0 */
	*(volatile unsigned int *)0x30068004 = 0x01;
#endif

	nNewBlks = Find_GoodBlks(NAND_SS_BASE_BLK, CONFIG_NAND_SZ_BAD_MAX, &nNewPbn);
	g_nBadBlks = nNewPbn - NAND_SS_BASE_BLK;
	if (!nNewBlks || g_nBadBlks > CONFIG_NAND_SZ_BAD_MAX) {
		uart_puts("Too many contiguous bad blocks in snapshot partition start: ");
		uart_put_int(g_nBadBlks);
		while(1);
	}

	/* load 1st block of snapshot image */
	nBlk = NAND_SS_BASE_BLK + g_nBadBlks;
	loader_start(nBlk, 1, CONFIG_SYS_SNAPSHOT_BASE);
	if (loader_wait()) {
		uart_puts("Error: Can't load snapshot header using NAND DMA\n");
                bootmode = COLD_BOOT_NORESUME;                  // Peter
                goto coldboot;
	}
	
	if (bootmode == COLD_BOOT_NORESUME ||
		bootmode == COLD_BOOT_RESUME ||
		memcmp(SWSUSP_SIG, sw_hdr->sig, 10)) {
coldboot:
		*(volatile u32 *)BOOT_BOOTMODE_ADDRESS = BOOTMODE_COLDBOOT_MAGIC;

		nDMA_ResetIntr();

		disable_interrupts();

		cache_clean_flush();

		cache_off();

		uart_puts("Info: No snapshot image present --> cold boot\n");

		/* cold boot */
		page_size = Get_Nand_SctPerPag()*FLASH_SECTOR_SIZE;
		// byte >> Sector >> page >> block  + 1
		loader_size = ((ImgInfo[WINFO_KERNEL_SIZE] >> 9) >> Get_SftSctperPage()) + 1 ;	
		if((ImgInfo[WINFO_KERNEL_SIZE] & (page_size-1)) == 0)
		{
			loader_size = loader_size - 1;	// page size면 +1 한걸 없앤다.
		}

		uart_puts("Loading Kernel Image\n");

		loader(ImgInfo[WINFO_KERNEL_START], loader_size, 0xc0007fc0);	
		uart_puts("=======================================\n");

		drime4_led_on_for_update();
	} 
	
	else 
	{
		drime4_ss_udc_modinit();
#if 1
		uart_puts("Info: snapshot image present --> snapshot boot\n");
#endif

		*(volatile u32 *)BOOT_BOOTMODE_ADDRESS = BOOTMODE_SNAPSHOT_MAGIC;

		g_load_state = COPY_GOING;

		/* snapshot boot */
		unsigned int erase_size = Get_Nand_SctPerBlk() * FLASH_SECTOR_SIZE;  //  correct ??
		loader_start(nBlk + 1, (sw_hdr->image_tail << 12) >> 17, 
				CONFIG_SYS_SNAPSHOT_BASE + erase_size);

#ifdef CONFIG_PARALLELIZATION
		drime4_dev_init(sw_hdr);
//		drime4_pp_core_resume();

		if (g_load_state == COPY_GOING) {
			r = copy_image(CONFIG_SYS_SNAPSHOT_BASE);
			if (r) {
				uart_puts("Error: Can't copy snapshot image to DDR (parallel, ");
				uart_put_int(r);
				uart_puts(")\n");
			}
		} else if (g_load_state == COPY_ERROR) {
			uart_puts("Error: Decompress fail in m_delay\n");
		}
#endif
		if (loader_wait()) {
			uart_puts("Error: Can't load snapshot image using NAND DMA\n");
			bootmode = COLD_BOOT_NORESUME;               // Peter
			goto coldboot;
		}

		if (g_load_state == COPY_ERROR) {
			bootmode = COLD_BOOT_NORESUME;
			goto coldboot;
		}

		nDMA_ResetIntr();

		r = check_sig(sw_hdr);
		if (r) {
			uart_puts("specifed address is not valid image header\n");
			bootmode = COLD_BOOT_NORESUME;			// Peter
			goto coldboot;
		}

#if 0
		printf("Header dump \n");
		printf("\timage_tail: %d\n", sw_hdr->image_tail);
		printf("\tresume: 0x%p\n", sw_hdr->resume);
		printf("\timage: %llu\n", sw_hdr->image);
		printf("\tflags: %x\n", sw_hdr->flags);
		printf("\torig_sig: %s\n", sw_hdr->orig_sig);
		printf("\tsig: %s\n", sw_hdr->sig);
#endif

#ifndef CONFIG_PARALLELIZATION
		r = copy_image(CONFIG_SYS_SNAPSHOT_BASE);
		if (r) {
			uart_puts("Error: Can't copy snapshot image to DDR (not parallel)\n");
			bootmode = COLD_BOOT_NORESUME;			// Peter
			goto coldboot;
		}

		drime4_dev_init(sw_hdr);
//		drime4_pp_core_resume();

#if 0
		//drime4_ch2330_resume();			// for Jig2 Board OLED
		drime4_a030vvn01_3_resume();
#endif
#endif

#ifdef CONFIG_SNAPSHOT_CRC
		r = check_crc(sw_hdr, crc32);
		uart_puts("Info: Header CRC32 = 0x");
		uart_put_int(sw_hdr->crc32);
		uart_puts("Info: Calculated CRC32 = 0x");
		uart_put_int(crc32);
		if (r) {
			uart_puts("Error: Invalid image CRC32!\n");
			bootmode = COLD_BOOT_NORESUME;
			goto coldboot;
		}
		uart_puts("Info: CRC check success\n");
#endif /* CONFIG_SNAPSHOT_CRC */

		#ifdef BATT_STARTLEV_CHECK			// For Snapshot Boot
		CheckBatteryStartLevel();
		drime4_adc_init();
		#endif

		disable_interrupts();

		cache_clean_flush();

		cache_off();

#ifdef CONFIG_SCORE_TEST
	/* Set GPIO24-port0 */
	*(volatile unsigned int *)0x30068004 = 0x00;
#endif

		//drime4_wm8994_suspend();
//		drime4_led_suspend();
		drime4_nand_suspend();
		drime4_spi_suspend();
		drime4_init(sw_hdr);
		drime4_init_cache();
		drime4_init_irq();
		drime4_timer_init();

#ifdef BOOTMODE_PARAM_ENABLE
		*(volatile unsigned int *)BOOTMODE_PARAM_ADDRESS = BOOTMODE_PARAM_SNAPSHOT;
#endif	
		SW_DBG_P0_LOW();
		jump_to_resume(sw_hdr->resume);

		/* unreachable code */
		return 0;
	}
#endif /* not CONFIG_T32 */

#ifdef BOOTMODE_PARAM_ENABLE
		*(volatile unsigned int *)BOOTMODE_PARAM_ADDRESS = BOOTMODE_PARAM_COLDBOOT;
#endif	

	#ifdef BATT_STARTLEV_CHECK		// For Cold Boot
	CheckBatteryStartLevel();
	drime4_adc_init();
	#endif

	uart_puts("Kernel Parameter Set\n");
        set_param_linux(bootmode);
	//uart_puts("Parameter Set End\n");
	//return ImgInfo[WINFO_KERNEL_ADDR];
	return 0;

}

static inline u32 do_pnlbl(BOOTMODE bootmode)
{
	unsigned int count = 0;
	
	/* turn off GPU Unit */
	gpu_off(); 
	do_gpio_init();

	check_pw_type(bootmode);

	/*
	if (bootmode == COLD_BOOT_NORESUME) {
	   uart_puts(" Cold boot (noresume)\n");
	}else if (bootmode == COLD_BOOT_RESUME) {
	   uart_puts(" Cold boot (resume)\n");
	}else if (bootmode == BOOTLOADER_SNAPSHOT_BOOT) {
	   uart_puts(" Snapshot boot\n");
	}else if (bootmode == WARM_BOOT) {
	   uart_puts(" Warm boot\n");
	}
	*/

#if 0
	/* Calcuate checksum & waiting for DDR dumming. */
	if (bootmode == WARM_BOOT) {
		u32 old_checksum = __get_old_ddr_checksum();
		u32 new_checksum;
		uart_puts("OldChecksum:");
		uart_put_int(old_checksum);
		__clr_old_ddr_checksum();
		new_checksum = __get_ddr_checksum();
		uart_puts("\nChecksum:");
		uart_put_int(new_checksum);
		if (old_checksum == new_checksum)
			uart_puts("\nSAME checksum!\n");
		else
			uart_puts("\nNot SAME checksum!\n");

		//uart_puts("Dumping...\n");
		//uart_getc();
	}
#endif

	if (bootmode == WARM_BOOT) {
		u32 ret = do_warm_boot();
		if (ret != 0)
			return ret;
	}

	/**
	 * check Enter key at the beginning time of bootloader
	 */
	count = 10;
	while (count > 0)
	{
		if (rUART0_FR & 0x40)
		{
			if (rUART0_DR == 0xd)
			{
				do_bootloader_prompt();
				return 0;
			}
		}
		count--;
	}

#ifdef CONFIG_FASTBOOT_TEST
	{
		char c;

check_boot:
		uart_puts("Enter for next step\n");
		uart_puts("(1) Cold boot (noresume)\n");
		uart_puts("(2) Cold boot (resume)\n");
		uart_puts("(3) Snapshot boot\n");
		c = uart_getc();

		if (c == '1')
			bootmode = COLD_BOOT_NORESUME;
		else if (c == '2')
			bootmode = COLD_BOOT_RESUME;
		else if (c == '3')
			bootmode = BOOTLOADER_SNAPSHOT_BOOT;
		else
			goto check_boot;
	}
#else
	bootmode = BOOTLOADER_SNAPSHOT_BOOT;
#endif

	do_boot_kernel(bootmode);
	return 0;
}
#elif defined (CONFIG_DNLOADER)

static inline u32 do_dnloader(void)
{
	//int i=0;
	ROMFILE_LIST file_info;
	//int nRdPag;
	//unsigned int buffer[128];
	int ret;
	u8 cnt=0;

	unsigned int filp_gpio = (*(volatile unsigned int *)(0x300503fc)) & (1<<4);

	if(filp_gpio != 0)
	{
		Uart_Printf("this is not nx300 board exit\n");
		while(1);
	}

	Uart_Printf("> Checked Device\n");
	InitFs();

	/* zero initialize (Except D4 e-Fuse Data) */
	for (cnt = 0; cnt < WINFO_D4_EFUSE_TYPE; cnt++) 
	{
		ImgInfo[cnt] = 0x0;
	}

	/* save badblock list & number by clark 20120413*/
	ImgInfo[WINFO_NUM_BBLK] = FLASH_numBadBlk;
	for(cnt = 0; cnt < FLASH_numBadBlk; cnt++) {
		ImgInfo[WINFO_BADLIST+cnt] = FLASH_BadList[cnt];
#ifdef _DEBUG_MSG
		Uart_Printf("> Badblock List[%d]:%d\n", cnt, FLASH_BadList[cnt]);
#endif
	}
	
	if (CopyFwfsImage2DDR(SLP_FW_NAME, 0xc0007fc0, 0xa00000) == 0)
	{
		nand_EraseBlocks(0, 1);
		nand_setImgInfo(ImgInfo, sizeof(ImgInfo));

		uart_puts(" - OK \n");
		uart_puts("> Kernel Parameter Set\n");
		MMC_disk_finalize();
		set_param_linux(BOOT_MODE_MAX);
		while(1);
		return 0;
	}

	/* 
	  Get the information related to dnloader 
	  form ROM.txt (file name ,sector num, address, size)
	 */
	ret = Get_RomfileInfo(&file_info);			
	if( ret != FLASH_OK ){
		display_Status(BOOTROM_FILEOPEN_FAIL);
		goto fail;
	}
	
	Uart_Printf("> read ROM.txt\n");
	Uart_Printf("> file list : %d\n",file_info.numList);

	ImgInfo[WINFO_NUM_IMG] = file_info.numList;

	/* Copy file to NAND (IPL, PNLBL, uImage) */
	for(cnt = 0; cnt < file_info.numList  ; cnt++)
	{
		Uart_Printf("> Writing %s", file_info.fileList[cnt].r_file1);

		/* write image file information save */
		ImgInfo[1 + cnt*3 +0] = file_info.fileList[cnt].start;
		ImgInfo[1 + cnt*3 +1] = file_info.fileList[cnt].tg_addr;
		ImgInfo[1 + cnt*3 +2] = file_info.fileList[cnt].tg_size;
		
		Uart_Printf("0x%x, 0x%x, 0x%x", file_info.fileList[cnt].start,
			file_info.fileList[cnt].tg_addr,
			file_info.fileList[cnt].tg_size);

		ret = CopyImage2PNL(file_info.fileList[cnt].r_file1, 
			(file_info.fileList[cnt].start)*nand_GetNumPgsPerBLK());
		if(ret == FLASH_SUCCESS){
			Uart_Printf(" - OK \n");
		}
		else {
			Uart_Printf(" - Fail \n");
			display_Status(BOOTROM_FILEWRITE_FAIL);
			goto fail;
		}
	}

	/*
	 The image info and badblock info are written in 
	 the 0th block of page #63
	*/
	nand_setImgInfo(ImgInfo, sizeof(ImgInfo));

	uart_puts("=======================================\n");
	uart_puts("           Download Done               \n");
	uart_puts("=======================================\n");

#if 0	
	{
		char c;
		if(check_production()  != FR_OK)
		{
			uart_puts(">>> Press any key to burn platform.img \n");
			c = uart_getc();
		}
	}
#else
	{
		char c;
		uart_puts(">>> Press any key to burn platform.img \n");
		c = uart_getc();
	}
#endif

	/* Copy ramfile kernel to RAM */
	Uart_Printf("> Copy from ramfs' kernel to RAM ");
	if(CopyImage2DDR("xImage",	0xc0007fc0,	0xa00000) == 0)
	{
		Uart_Printf(" - OK \n");
		Uart_Printf("> Kernel Parameter Set\n");
		MMC_disk_finalize();
		set_param_linux(BOOT_MODE_MAX);
		
		while(1);
		return 0;
	}

	uart_puts("=======================================\n");
	uart_puts("       Fail burning platform.img       \n");
	uart_puts("=======================================\n");
	while(1);
	return 0;
	
fail:
	uart_puts("=======================================\n");
	uart_puts("           Download Fail               \n");
	uart_puts("=======================================\n");
	while(1);
	return 0;
}
#endif

#if defined (CONFIG_PNLBL)
extern u32 do_update(char *filename);

static inline u32 do_fw_dnloader(char *filename)
{
    static FATFS fatfs[1];
	drime4_led_on_for_update();

    f_mount(MMC0, &fatfs[MMC0]);
	if (do_update(filename) != 0)
	{
		goto fail;
	}

	uart_puts("> Copy Firmware Loader to RAM ");

	if (CopyFwfsImage2DDR(filename, 0xc0007fc0, 0xa00000) == 0)
	{
		uart_puts(" - OK \n");
		uart_puts("> Kernel Parameter Set\n");
		MMC_disk_finalize();
		set_param_linux(BOOT_MODE_MAX);
		while(1);
		return 0;
	}

fail:
//	uart_puts("=======================================\n");
	uart_puts("       Fail Loading Firmware image       \n");
//	uart_puts("=======================================\n");
	while(1);
	return 0;
}
#endif

void enable_watchdog(int sec)
{
	*(volatile unsigned int *)(0x300b1000) = 0x0;
	*(volatile unsigned int *)(0x300b1004) = 0xFFFF;
	*(volatile unsigned int *)(0x300b1008) = sec*63;
	*(volatile unsigned int *)(0x300b1000) = 7;
	uart_puts("\n>enable watchdog!!\n");
}
#if defined (CONFIG_IPL)
void check_invalid_boot(void)
{
	unsigned int val;
#if defined (CONFIG_PROJECT_NX300)
	if(GetBoardVersion() >= eBdVer_PR2){
		return 0;
	}
#endif
#if defined (CONFIG_PROJECT_NX2000)
	if(GetBoardVersion() >= eBdVer_PV1){
		return 0;
	}
#endif


	(*(volatile unsigned int *)(0x30140000)) = 0x3; // RTC CTRL 0x3

	if( (*(volatile unsigned int *)(0x30140020)) != 0x5555){ // check year
		goto ERR_PCUOFF;
	}
	if( (*(volatile unsigned int *)(0x3014001C)) != 0xA){ // check mon
		goto ERR_PCUOFF;
	}
	if( (*(volatile unsigned int *)(0x30140014)) != 0x35){ // check date
		goto ERR_PCUOFF;
	}
	(*(volatile unsigned int *)(0x3014004C)) = 0x0; // RTC Interrupt clear
	(*(volatile unsigned int *)(0x30140000)) = 0x0; // RTC CTRL 0x0

	return ;

ERR_PCUOFF:

	(*(volatile unsigned int *)(0x30140020)) = 0x5555; //write year
	(*(volatile unsigned int *)(0x3014001C)) = 0xA; //write mon
	(*(volatile unsigned int *)(0x30140014)) = 0x35; //write date
	(*(volatile unsigned int *)(0x30140018)) = 0x7; //write week

	(*(volatile unsigned int *)(0x30140000)) = 0x5; // RTC CTRL 0x5
	(*(volatile unsigned int *)(0x30140000)) = 0x1; // RTC CTRL 0x1
	(*(volatile unsigned int *)(0x30140000)) = 0x3; // RTC CTRL 0x3
	(*(volatile unsigned int *)(0x30140048)) = 0x0; // RTC Pending Clear

	(*(volatile unsigned int *)(0x3014004C)) = 0x0; // RTC Interrupt clear
	(*(volatile unsigned int *)(0x30140000)) = 0x0; // RTC CTRL 0x0

	uart_puts("> invalid boot\n");

	//****** pcu off *******//
	val = (*(volatile unsigned int *)(0x30110100));
	val |= (0x1 << 7);
	(*(volatile unsigned int *)(0x30110100)) = val; // DPOH 1

	val = (*(volatile unsigned int *)(0x30110100));
	val &= ~(0x1 << 1);
	(*(volatile unsigned int *)(0x30110100)) = val; // all reset 0	

	val = (*(volatile unsigned int *)(0x30110100));
	val &= ~(0x1);
	(*(volatile unsigned int *)(0x30110100)) = val; // DCON 0

	val = (*(volatile unsigned int *)(0x30110100));
	val |= (0x1);
	(*(volatile unsigned int *)(0x30110100)) = val; // DCON 1
	
	DelayMillisecond(10);

	val = (*(volatile unsigned int *)(0x30110100));
	val &= ~(0x1);
	(*(volatile unsigned int *)(0x30110100)) = val; // DCON 0	

	val = (*(volatile unsigned int *)(0x30110100));
	val &= ~(0x1<<7);
	(*(volatile unsigned int *)(0x30110100)) = val; // DPOH 0	

	while(1);
}

#endif

#ifndef CONFIG_DNLOADER
BOOTMODE check_bootmode(void)
{
	unsigned int val;
	BOOTMODE bootmode;
	
	uart_put_int((*(volatile unsigned int *)(0x30110100)));

	/*>> check startup source in IPL & PNLBL  */
	val = (*(volatile unsigned int *)(0x30110108));
	if(val & (0x1 << 0))
		uart_puts("> pcu 0\n");
	if(val & (0x1 << 1))
		uart_puts("> pcu 1\n");
	if(val & (0x1 << 2))
		uart_puts("> pcu 2\n");
	if(val & (0x1 << 3))
		uart_puts("> pcu 3\n");
	if(val & (0x1 << 4))
		uart_puts("> pcu 4\n");
	if(val == 0x0)
		uart_puts("> pcu NON!\n");


#if defined (CONFIG_PROJECT_NX300)
	if(GetBoardVersion() >= eBdVer_PV3){
		val = (*(volatile unsigned int *)(0x30110108));
		if((val & (0x1 << 2)) || (val == 0) ){ 			//battery , none case -> normal boot
			bootmode = COLD_BOOT_NORESUME;
			val = (*(volatile unsigned int *)(0x30110100));
			if(val & (0x1 << 10)){			// if sleep flag was high
#if defined (CONFIG_PNLBL)
				val &= (~(0x1<<10));		// just clear
				(*(volatile unsigned int *)(0x30110100)) = val;
#endif
			}
		} else {
			val = (*(volatile unsigned int *)(0x30110100));
			if(val & (0x1 << 10)){			// if sleep flag was high
#if defined (CONFIG_PNLBL)
				val &= (~(0x1<<10));		// clear
				(*(volatile unsigned int *)(0x30110100)) = val;
#endif
				bootmode = WARM_BOOT; // warm boot
			}else{
				bootmode = COLD_BOOT_NORESUME; // normal boot
			}
		}

	}else {
		val = (*(volatile unsigned int *)(0x30110100));
		if(val & (0x1 << 10)){			// if sleep flag was high
#if defined (CONFIG_PNLBL)
			val &= (~(0x1<<10));		// clear
			(*(volatile unsigned int *)(0x30110100)) = val;
#endif
			bootmode = WARM_BOOT; // warm boot
		}else{
			bootmode = COLD_BOOT_NORESUME; // normal boot
		}
	}
#elif defined (CONFIG_PROJECT_NX2000)
	{
		val = (*(volatile unsigned int *)(0x30110100));
		if(val & (0x1 << 10)){			// if sleep flag was high
#if defined (CONFIG_PNLBL)
			val &= (~(0x1<<10));		// clear
			(*(volatile unsigned int *)(0x30110100)) = val;
#endif
			bootmode = WARM_BOOT; // warm boot
		}else{
			bootmode = COLD_BOOT_NORESUME; // normal boot
		}
	}
#endif

	return bootmode;

}
#endif



u32 Main(BOOTMODE bootmode)
{
	BSP_Init();
#if defined (CONFIG_IPL)
	{
		u32 sys_cfg = 0;
		u32 sys_remap = 0;
		BOOTCONFIG bootConfig;

		/* Check Boot mode register */
		sys_cfg = (rHW_STS>>24) & 0x1;
		sys_remap = (rHW_STS>>19) & 0x3;
		bootConfig = (BOOTCONFIG)((sys_cfg<<2) + sys_remap);
		if(bootConfig != NAND_BOOT) {
			uart_puts("\n>Check Boot mode!!\n");
			while(1);
		}
	}
#endif
	/* print message */
	print_bootloader();
	print_boardversion();

#ifndef CONFIG_DNLOADER

#if defined (CONFIG_IPL)
	check_invalid_boot();
#endif
	bootmode = check_bootmode();
#endif
//	print_armclock();

#if defined (CONFIG_IPL) || (CONFIG_DNLOADER)
	/* setup memory */
	if (bootmode == WARM_BOOT) {
        sysMem_Wakeup();
		/*
        uart_puts("\nPress any key to continue warm boot\n");
        uart_getc();
		*/
	} else {
		sysMem_Setup();
	}
#endif

	/* check nand */
	ChkDev_NAND();

#if defined (CONFIG_IPL)
	return do_ipl();

#elif defined (CONFIG_PNLBL)
//	enable_watchdog(230);
#if 0
	nand_getFwUpgradeInfo();

	if (nand_IsFwUpgradeMode())
	{
		uart_puts("\n> Firmware Upgrade Mode...\n");
		return do_fw_dnloader(SLP_FW_NAME);
	}
	else
	{
//		Uart_Printf("0x%x\n",(*(volatile unsigned int *)(0x30110100)));

		return do_pnlbl(bootmode);
	}
#else
	return do_pnlbl(bootmode);
#endif

#elif defined (CONFIG_DNLOADER)
#if 0
    static FATFS fatfs[1];
    f_mount(MMC0, &fatfs[MMC0]);
	if (Check_One_Firmware() == 0) {
		return do_fw_dnloader(SLP_FW_NAME);
	} else {
		return do_dnloader();
	}
#endif
	return do_dnloader();

#endif

}

