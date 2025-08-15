



/*-----------------------------------------------------------------------------
|  VIC Control Registers
------------------------------------------------------------------------------*/

#define __PERI_AHB_BASE			0x20000000
#define __PERI_APB_BASE			0x30000000
#define __MM_APB_BASE			0x50000000
#define __MM_SONICS_BASE		0x70000000
#define __DRAM_BASE			0xC0000000

//  System/Memory   -----------------------------------------------------------
#define __FLASH_BASE			(0x00000000)
#define __ROM_BASE			(0x10000000)

//  Peri_AHB/AXI   ------------------------------------------------------------
#define __USB_BASE			(0x20000000)
#define __HSIC_BASE			(0x20100000)
#define __SD0_BASE 			(0x20200000)
#define __SD1_BASE 			(0x20300000)
#define __ATA_BASE			(0x20400000)
#define __NFCON_BASE			(0x20600000)
//  Peri_APB   ----------------------------------------------------------------
#define __PL352_BASE			(0x30000000)
#define __PDMA_BASE			(0x30010000)
#define __PWM_BASE			(0x30020000)
#define __PTC_BASE			(0x30030000)
#define __UART_BASE			(0x30040000)
#define __GPIO_BASE			(0x30050000)
#define __SPI_BASE			(0x30070000)
#define __I2C_BASE			(0x30080000)
#define __I2S_BASE			(0x30090000)
#define __ADC_BASE			(0x300A0000)
#define __TIMER_BASE			(0x300B0000)
#define __MCPU_TIMER_BASE		(__TIMER_BASE)
#define __EFS_CON_BASE			(0x300c0000)		//
#define __SD_CFG_BASE			(0x300D0000)
#define __NFDMA_BASE			(0x300E0000)
#define __PLATFORM_CTRL_BASE		(0x30100000)		// Plf Ctrl
#define __RESET_CTRL_BASE		(0x30110000)		// PMU/RMU
#define __CLOCK_CTRL_BASE		(0x30120000)		// CMU
#define __GLOBAL_CTRL_BASE		(0x30130000)		// GIOMU
#define __RTC_BASE			(0x30140000)
#define __PCU_BASE			(0x30150000)
#define __USB_CFG_BASE			(0x30160000)
#define __PERI_AXI_BASE			(0x30170000)
#define __ARM_DEBUG_BASE		(0x30180000)
#define __CORESIGHT_BASE		(0x30190000)
#define __CPU_SYSTEM_CONTROL_BASE	(0x301A0000)
#define __L2C_CTRL_BASE			(0x301b0000)
#define __CORTEX_A9MP_BASE		(0x40000000)

//  M/M_APB   -----------------------------------------------------------------
#define __LS_DDR_CTRL_BASE		(0x50000000)
#define __HS_DDR_CTRL_BASE		(0x50010000)
#define __PP_BASE			(0x50040000)
#define __IPCS_BASE			(0x50050000)
#define __IPCM_BASE			(0x50060000)
#define __EP_BASE			(0x50070000)
#define __BAYER_BASE			(0x50080000)
#define __CODEC_BASE			(0x50090000)
#define __JPEG_BASE			(0x500A0000)
#define __DP_BASE			(0x500B0000)
#define __MDMA_BASE			(0x500D0000)
#define __HDMI_BASE			(0x50100000)
#define __SONICS_CONF_BASE		(0x5E000000)

//  M/M_Sonics   --------------------------------------------------------------
#define __GPU_BASE			(0x70040000)
#define __INTR_CTRL_BASE		(0x70090000)
#define __MCPU_INTC_BASE		(__INTR_CTRL_BASE)
#define __MSRAM_BASE			(0x70200000)
#define __SRP_BASE			(0x70100000)



//------------------------------------------------------------------------------
//	VIC[Number]
//------------------------------------------------------------------------------
#define __VIC0BASE			(__MCPU_INTC_BASE)
#define __VIC1BASE			(__MCPU_INTC_BASE + 0x1000)
#define __VIC2BASE			(__MCPU_INTC_BASE + 0x2000)

#define rVICIRQSTATUS(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x00)	//Status Register 0x00000000
#define rVICFIQSTATUS(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x04)	//FIQ Status Register 0x00000000
#define rVICRAWINTR(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x08)	//Raw Interrupt Status Register -
#define rVICINTSELECT(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x0C)	//Interrupt Select Register 0x00000000
#define rVICINTENABLE(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x10)	//Interrupt Enable Register 0x00000000
#define rVICINTENCLEAR(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x14)	//Interrupt Enable Clear Register -
#define rVICSOFTINT(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x18)	//Software Interrupt Register 0x00000000
#define rVICSOFTINTCLEAR(Number)	__REGw(__VIC0BASE+(Number*0x1000)+0x1C)	//Software Interrupt Clear Register -
#define rVICPROTECTION(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x20)	//Protection Enable Register 0x0
#define rVICSWPRIORITYMASK(Number)	__REGw(__VIC0BASE+(Number*0x1000)+0x24)	//Software Priority Mask Register 0xFFFF
#define rVICPRIORITYDAISY(Number)	__REGw(__VIC0BASE+(Number*0x1000)+0x28)	//Vector Priority Register for Daisy Chain 0xF
#define rVICVECTADDR0(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x100)//Vector Address 0 Register 0x00000000
#define rVICVECPRIORITY0(Number)	__REGw(__VIC0BASE+(Number*0x1000)+0x200)// Vector Priority 0 Register 0xF
#define rVICADDRESS(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0xF00)// Vector Address Register 0x00000000
#define VICVECTADDR0(Number)		__REGw(__VIC0BASE+(Number*0x1000)+0x100)//Vector Address 0 Register 0x00000000

#define BIT_ALLMASK			(0xffffffff)


//------------------------------------------------------------------------------
//	ADC
//------------------------------------------------------------------------------
#define	rADC_PWR_DN			__REGw(__ADC_BASE + 0x00)
#define	rADC_INT_PND			__REGw(__ADC_BASE + 0x04)
#define	rADC_INT_MSK			__REGw(__ADC_BASE + 0x08)
#define	rADC_INT_CLR			__REGw(__ADC_BASE + 0x0c)
#define	rADC_CHT_INT(x)		__REGw(__ADC_BASE + (0x14 + ((x) * 4)))
#define	rADC_RAW_DAT(x)		__REGw(__ADC_BASE + (0x3c + ((x) * 4)))
#define	rADC_CUR_VOLT(x)		__REGw(__ADC_BASE + (0x64 + ((x) * 4)))
#define	rADC_CHA_SEL			__REGw(__ADC_BASE + 0x8c)



//------------------------------------------------------------------------------
//	UART0
//------------------------------------------------------------------------------
#define __UART0_BASE			(__UART_BASE)
#define __UART1_BASE			(__UART_BASE+0x1000)

#define	rUART0_DR			__REGw(__UART0_BASE + 0x00)
#define	rUART0_RSR			__REGw(__UART0_BASE + 0x04)
#define	rUART0_ECR			__REGw(__UART0_BASE + 0x04)
#define	rUART0_FR			__REGw(__UART0_BASE + 0x18)
#define	rUART0_ILPR			__REGw(__UART0_BASE + 0x20)
#define	rUART0_IBRD			__REGw(__UART0_BASE + 0x24)
#define	rUART0_FBRD			__REGw(__UART0_BASE + 0x28)
#define	rUART0_LCR_H			__REGw(__UART0_BASE + 0x2c)
#define	rUART0_CR			__REGw(__UART0_BASE + 0x30)
#define	rUART0_IFLS			__REGw(__UART0_BASE + 0x34)
#define	rUART0_IMSC			__REGw(__UART0_BASE + 0x38)
#define	rUART0_RIS			__REGw(__UART0_BASE + 0x3c)
#define	rUART0_MIS			__REGw(__UART0_BASE + 0x40)
#define	rUART0_ICR			__REGw(__UART0_BASE + 0x44)
#define	rUART0_DMACR			__REGw(__UART0_BASE + 0x48)


//------------------------------------------------------------------------------
//   Timer INTERFACE (0~5)
//------------------------------------------------------------------------------
#define	rT0TCR				__REGw(__TIMER_BASE + 0x00)
#define	rT0PSR				__REGw(__TIMER_BASE + 0x04)
#define	rT0LDR				__REGw(__TIMER_BASE + 0x08)
#define	rT0LVR				__REGw(__TIMER_BASE + 0x08)
#define	rT0ISR				__REGw(__TIMER_BASE + 0x0c)

#define	rT1TCR				__REGw(__TIMER_BASE + 0x10)
#define	rT1PSR				__REGw(__TIMER_BASE + 0x14)
#define	rT1LDR				__REGw(__TIMER_BASE + 0x18)
#define	rT1LVR				__REGw(__TIMER_BASE + 0x18)
#define	rT1ISR				__REGw(__TIMER_BASE + 0x1c)

#define	rT2TCR				__REGw(__TIMER_BASE + 0x20)
#define	rT2PSR				__REGw(__TIMER_BASE + 0x24)
#define	rT2LDR				__REGw(__TIMER_BASE + 0x28)
#define	rT2LVR				__REGw(__TIMER_BASE + 0x28)
#define	rT2ISR				__REGw(__TIMER_BASE + 0x2c)

#define	rT3TCR				__REGw(__TIMER_BASE + 0x30)
#define	rT3PSR				__REGw(__TIMER_BASE + 0x34)
#define	rT3LDR				__REGw(__TIMER_BASE + 0x38)
#define	rT3LVR				__REGw(__TIMER_BASE + 0x38)
#define	rT3ISR				__REGw(__TIMER_BASE + 0x3c)

#define	rT4TCR				__REGw(__TIMER_BASE + 0x40)
#define	rT4PSR				__REGw(__TIMER_BASE + 0x44)
#define	rT4LDR				__REGw(__TIMER_BASE + 0x48)
#define	rT4LVR				__REGw(__TIMER_BASE + 0x48)
#define	rT4ISR				__REGw(__TIMER_BASE + 0x4c)

#define	rT5TCR				__REGw(__TIMER_BASE + 0x50)
#define	rT5PSR				__REGw(__TIMER_BASE + 0x54)
#define	rT5LDR				__REGw(__TIMER_BASE + 0x58)
#define	rT5LVR				__REGw(__TIMER_BASE + 0x58)
#define	rT5ISR				__REGw(__TIMER_BASE + 0x5c)
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
//   RMU/PCU Register
//------------------------------------------------------------------------------
#define  rSWRST_IP			__REGw(__RESET_CTRL_BASE + 0x00)
#define  rSWRST_PLL			__REGw(__RESET_CTRL_BASE + 0x04)
#define  rHW_STS			__REGw(__RESET_CTRL_BASE + 0x20)
#define  rPLL_MON			__REGw(__RESET_CTRL_BASE + 0x24)
#define  rPCU_CTRL			__REGw(__RESET_CTRL_BASE + 0x100)
#define  rPCU_STATE			__REGw(__RESET_CTRL_BASE + 0x104)
#define  rPCU_LATCH			__REGw(__RESET_CTRL_BASE + 0x108)
#define  rPCU_INT			__REGw(__RESET_CTRL_BASE + 0x10C)


//------------------------------------------------------------------------------
//   CMU Register
//------------------------------------------------------------------------------
#define  rGCLKSEL1			__REGw(__CLOCK_CTRL_BASE + 0x00)
#define  rGCLKSEL2			__REGw(__CLOCK_CTRL_BASE + 0x04)
#define  rGCLKSEL3			__REGw(__CLOCK_CTRL_BASE + 0x08)
#define  rGCLKSEL4			__REGw(__CLOCK_CTRL_BASE + 0x0C)
#define  rGCLKSEL5			__REGw(__CLOCK_CTRL_BASE + 0x10)
#define  rGCLKCON1			__REGw(__CLOCK_CTRL_BASE + 0x20)
#define  rGCLKCMD1			__REGw(__CLOCK_CTRL_BASE + 0x28)
#define  rSYSPLL1_CON1			__REGw(__CLOCK_CTRL_BASE + 0x30)
#define  rSYSPLL1_CON2			__REGw(__CLOCK_CTRL_BASE + 0x34)
#define  rSYSPLL2_CON1			__REGw(__CLOCK_CTRL_BASE + 0x38)
#define  rSYSPLL2_CON2			__REGw(__CLOCK_CTRL_BASE + 0x3C)
#define  rLCDPLL_CON1			__REGw(__CLOCK_CTRL_BASE + 0x40)
#define  rLCDPLL_CON2			__REGw(__CLOCK_CTRL_BASE + 0x44)
#define  rARMPLL_CON1			__REGw(__CLOCK_CTRL_BASE + 0x48)
#define  rARMPLL_CON2			__REGw(__CLOCK_CTRL_BASE + 0x4C)
#define  rAUDPLL_CON1			__REGw(__CLOCK_CTRL_BASE + 0x58)
#define  rAUDPLL_CON2			__REGw(__CLOCK_CTRL_BASE + 0x5C)
#define  rPLL_LOCK_STS			__REGw(__CLOCK_CTRL_BASE + 0x80)
#define  rXTLSRC_SEL			__REGw(__CLOCK_CTRL_BASE + 0x84)


//------------------------------------------------------------------------------
//   Platform control Register
//------------------------------------------------------------------------------
#define  rPlatform_nor_en		__REGw(__PLATFORM_CTRL_BASE + 0x200)
#define  rPlatform_nor_rst		__REGw(__PLATFORM_CTRL_BASE + 0x400)
#define  rPlatform_pwm_en		__REGw(__PLATFORM_CTRL_BASE + 0x208)
#define  rPlatform_pwm_rst		__REGw(__PLATFORM_CTRL_BASE + 0x408)
#define  rPlatform_uart_en		__REGw(__PLATFORM_CTRL_BASE + 0x210)
#define  rPlatform_uart_rst		__REGw(__PLATFORM_CTRL_BASE + 0x410)
#define  rPlatform_gpio_en		__REGw(__PLATFORM_CTRL_BASE + 0x214)
#define  rPlatform_gpio_rst		__REGw(__PLATFORM_CTRL_BASE + 0x414)
#define  rPlatform_spi_en		__REGw(__PLATFORM_CTRL_BASE + 0x21C)
#define  rPlatform_spi_rst		__REGw(__PLATFORM_CTRL_BASE + 0x41C)
#define  rPlatform_i2c_en		__REGw(__PLATFORM_CTRL_BASE + 0x220)
#define  rPlatform_i2c_rst		__REGw(__PLATFORM_CTRL_BASE + 0x420)
#define  rPlatform_i2s_en		__REGw(__PLATFORM_CTRL_BASE + 0x224)
#define  rPlatform_i2s_rst		__REGw(__PLATFORM_CTRL_BASE + 0x424)
#define  rPlatform_adc_en		__REGw(__PLATFORM_CTRL_BASE + 0x228)
#define  rPlatform_adc_rst		__REGw(__PLATFORM_CTRL_BASE + 0x428)
#define  rPlatform_timer_en		__REGw(__PLATFORM_CTRL_BASE + 0x22c)
#define  rPlatform_timer_rst		__REGw(__PLATFORM_CTRL_BASE + 0x42c)
#define  rPlatform_nand_en		__REGw(__PLATFORM_CTRL_BASE + 0x238)
#define  rPlatform_nand_rst		__REGw(__PLATFORM_CTRL_BASE + 0x438)



#define  rCPUSYS_CPU_CLKSEL		__REGw(__CPU_SYSTEM_CONTROL_BASE + 0x00)
//------------------------------------------------------------------------------
//   SD CON Register
//------------------------------------------------------------------------------
#define  rSD0_CLKCON			__REGw(__SD_CFG_BASE + 0x00)
#define  rSD1_CLKCON			__REGw(__SD_CFG_BASE + 0x04)

#define SD_CLK_0			0x00
#define SD_CLK_90			0x01
#define SD_CLK_180			0x10
#define SD_CLK_270			0x11

#define SD_GCLK_EN_BIT			0x1f //31
#define SD_SAMPLE_BIT			0x04
#define SD_DRIVE_BIT			0x00

#define INT_TIMER0	1
#define INT_TIMER1	2




