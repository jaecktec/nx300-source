//
//
//

#include <stdarg.h>
#include "typedef.h"
#include "BoardConfig.h"
#include "D4_RegAddr.h"
#include "board_primitive_api.h"
#include "config.h"
#include "../drv/boot/delay.h"


#ifdef ENABLE_VIC
volatile unsigned int InterruptCount[MAX_INTR_HNDLRS];
#endif
unsigned long uart_baud_rate = UART_BAUD_RATE;
unsigned int UART0_Init_Done = 0;

#define CLOCK_Hz	_P_CLK
#define TICK_PER_SEC	1000
volatile unsigned int	timetick = 0;
unsigned int		Usage_Ticks = 1;

typedef struct{
	volatile unsigned long timer_control;
	volatile unsigned long timer_prescaler;
	volatile unsigned long timer_counter;
	volatile unsigned long timer_int_state;
}timer_reg;

#define TIMER_OFFSET	0x10

// This value is for 800MHz CPU configuration,
// & calibrated from linux kernel.
unsigned long loops_per_tick = 3977216 / 5; 

void UART0_Baudrate(void)
{
	//unsigned int temp;
	unsigned int divider;
	//unsigned int remainder;
	unsigned int fraction;
	
	// baudrate auto config gets from Uboot by HKS*/
	//temp = 16 * uart_baud_rate;

	divider = 54;//_UART_CLK / temp;
	//remainder = 467200;//_UART_CLK % temp;
	
	//temp = (8 * remainder) / uart_baud_rate;
	fraction = 16;//(temp >> 1) + (temp & 1) ;

	// BaudRate Inter assign
	rUART0_IBRD = divider;	
	// BaudRate Fractional assign
	rUART0_FBRD = fraction; 
	
	rUART0_LCR_H = (0<<7)|(3<<5)|(0<<4)|(0<<3)|(0<<2)|(0<<1)|0x0;	 
}

#if defined (CONFIG_PNLBL)
unsigned int BatteryLevelCheck(unsigned int * uiBattLev)
{
	volatile unsigned int r_uiMsk, r_uiSel;
	unsigned int uiRet = 0, cnt = 0;

	// Set Power Enable
	rADC_PWR_DN = 0;
	rPlatform_adc_rst = 0x1;

	r_uiSel = rADC_CHA_SEL;
	rADC_CHA_SEL = 0x05;	

	rADC_INT_CLR = 0x20;

	rADC_CHT_INT(5) = ((0x37 << 25) | (0x9c4 << 12) | 0xa);
	
	r_uiMsk = rADC_INT_MSK;
	rADC_INT_MSK = ~0x20;		// BATT_LEV = AD_CH5

	while(((rADC_INT_PND & 0x20) == 0) && (cnt < 0xfffff))
	{
		cnt++;
	}

	if(cnt >= 0xfffff)
	{
		uiRet = 1;
		uart_puts("[PMS] Battery ADC Inttrupt Error!!!\n");
	}

	*uiBattLev = rADC_CUR_VOLT(5);

	rADC_INT_MSK = r_uiMsk;
	rADC_CHA_SEL = r_uiSel;
	rADC_INT_CLR = 0x20;
	rPlatform_adc_rst = 0x0;
	rADC_PWR_DN = 1;

	return uiRet;
}
#endif

void UART0_Init(void)
{

	rUART0_CR = rUART0_CR & ~(0x1); // Uart Diable

	UART0_Baudrate(); // Setting Baud Rate

	rUART0_IFLS = (2<<3)|(2<<0);

	rUART0_IMSC = (1<<8)|(1<<7)|(1<<6)|(1<<5)|(1<<4);

	rUART0_DMACR = 0x0; //0x50000048<=0

	rUART0_CR = (1<<9)|(1<<8);
	rUART0_CR = rUART0_CR | 0x1; // enable
	
}

char uart_getc_poll(void)
{
	u32 ch; 

	while(!(rUART0_FR & 0x40)) {
	} //Receive data ready
	ch = rUART0_DR;
	
	if (ch & 0xFFFFFF00) {
		/* Clear the error */
		rUART0_ECR = 0xFFFFFFFF;
	}
	return (char)ch; 
}

int uart_putc_poll(char c)
{
	if(c=='\n') {
		while(rUART0_FR & 0x20 /*FR_TXFF*/);
		rUART0_DR = '\r';
	}
	while(rUART0_FR & 0x20 /*FR_TXFF*/);
	rUART0_DR = c;
	return c;
}

void uart_puts(const char *str)
{
	int len = 0;
	while (*str && (len < 512))
	{
		uart_putc(*str++);
		len++;
	}
}

void uart_put_dec_to_hex(u32 input)
{
	int i;
	u32 tmp;

	uart_putc('0');
	uart_putc('x');

	for (i=7; i>=0; i--)
	{
		tmp = (input >> i*4) & 0xf;
		
		switch (tmp)
		{
			case 0: uart_putc('0'); break;
			case 1: uart_putc('1'); break;
			case 2: uart_putc('2'); break;
			case 3: uart_putc('3'); break;
			case 4: uart_putc('4'); break;
			case 5: uart_putc('5'); break;
			case 6: uart_putc('6'); break;
			case 7: uart_putc('7'); break;
			case 8: uart_putc('8'); break;
			case 9: uart_putc('9'); break;
			case 10: uart_putc('a'); break;
			case 11: uart_putc('b'); break;
			case 12: uart_putc('c'); break;
			case 13: uart_putc('d'); break;
			case 14: uart_putc('e'); break;
			case 15: uart_putc('f'); break;
			default:
				break;
		}
	}
}


#if defined(CONFIG_DNLOADER)

extern int d_vsprintf(char *buf, const char *fmt, va_list args);
void Uart_Printf(const s8 *fmt,...)
{
    va_list ap;
    s8 string[256];

    va_start(ap, fmt);
    //vsprintf(string, fmt, ap);
	d_vsprintf(string, fmt, ap);
    //Uart_PutString(string);
	uart_puts(string);
    va_end(ap);
}
#endif

/* micro seconds timer */
void DelayMicrosecond(int usec)
{
	if(usec == 0) return;
	
	rT4ISR = 0;
	rT4TCR = 0;

	//rT4PSR = (CLOCK_Hz / 1000000) -1; // divided of Micro second unit_
	rT4PSR = (133) -1; // divided of Micro second unit_
	rT4LDR = usec - 1;
	rT4TCR = 0x3;                     // interrupt enable, timer enable

	while(!rT4ISR); 	// wait for interrupt of timer chanel 4
	
	rT4ISR = 0;  // Interrupt clear
	rT4TCR = 0;
	rT4PSR = 0;
	rT4LDR = 0;

}
/* mili seconds timer */
void DelayMillisecond(int msec)
{
	unsigned int i;
	
	if(msec == 0) return;
	
	for(i=0;i<msec;i++)
	{	
		DelayMicrosecond(1000);
	}
}

#define CLK_HZ_SCALER           (4)
#define _ARM_CPU_CLK       		400000000	// 100Mhz / 200Mhz / 400Mhz / 800Mhz
#define _1USEC_CLK_HZ           (_ARM_CPU_CLK / 1000000)
#define _1USEC_CLK_HZ_SCALED    (_1USEC_CLK_HZ / CLK_HZ_SCALER)
#define _1MSEC_CLK_HZ           (_ARM_CPU_CLK / 1000)
#define _1MSEC_CLK_HZ_SCALED    (_1MSEC_CLK_HZ / CLK_HZ_SCALER)

#if defined (CONFIG_PNLBL) || (CONFIG_DNLOADER)
void Bad_IRQ_Generation(void)
{
	//Uart_Printf("Bad IRQ Generation");
	for(;;);
}

void NESTED_IRQ_MASK(int mask)
{
	static volatile unsigned int back0, back1, back2; 

	if(mask)
	{
		back0 = rVICINTENABLE(0);
		back1 = rVICINTENABLE(1);
		back2 = rVICINTENABLE(2);
		
		rVICINTENCLEAR(0) = 0xffffffff;
		rVICINTENCLEAR(1) = 0xffffffff;
		rVICINTENCLEAR(2) = 0xffffffff;
	}
	
	else
	{
		rVICINTENABLE(0) = back0;
		rVICINTENABLE(1) = back1;
		rVICINTENABLE(2) = back2;
	}
}

void IRQ_ISR_Handler(void)
{
	cmd_entry_func_type handler0, handler1, handler2;

	handler0 = (cmd_entry_func_type)rVICADDRESS(0); 
	handler1 = (cmd_entry_func_type)rVICADDRESS(1); 
	handler2 = (cmd_entry_func_type)rVICADDRESS(2); 
	
	if (handler0) ((cmd_entry_func_type)(handler0))();
	else if (handler1) ((cmd_entry_func_type)(handler1))();
	else if (handler2) ((cmd_entry_func_type)(handler2))();
}
#endif

#ifdef ENABLE_VIC
void VIC_Init(void)
{
	int i;

	// Disable All Interrupt
	rVICINTENCLEAR(0) = 0xFFFFFFFF;
	rVICINTENCLEAR(1) = 0xFFFFFFFF;
	rVICINTENCLEAR(2) = 0xFFFFFFFF;

	// Clear All Interrupt Pending
	rVICADDRESS(0) = 0;
	rVICADDRESS(1) = 0;
	rVICADDRESS(2) = 0;

	for(i=0; i<MAX_INTR_HNDLRS; i++) {
		InterruptCount[i] = 0;
	}	
}

void VIC_EnableIRQ(unsigned int uiIntNum)
{
	if (uiIntNum<32) {
		rVICINTENABLE(0) = (1<<uiIntNum);
	} else if (uiIntNum<64) {
		rVICINTENABLE(1) = (1<<(uiIntNum-32));
	} else {
		rVICINTENABLE(2) = (1<<(uiIntNum-64));
	}
}

void VIC_DisableIRQ(u32 uiIntNum)
{
	if(uiIntNum<32) {		
		rVICINTENCLEAR(0) = (1<<uiIntNum);
	} else if (uiIntNum<64) {
		rVICINTENCLEAR(1) = (1<<(uiIntNum-32));
	} else {
		rVICINTENCLEAR(2) = (1<<(uiIntNum-64));
	}

}

void VIC_SetupISR(unsigned int uiIntNum, void (*pISR)(void) __irq)
{
	if (uiIntNum<32) {
		REGw(VICVECTADDR0(0)+(uiIntNum<<2))=(unsigned int)pISR;
	} else if (uiIntNum<64) {
		REGw(VICVECTADDR0(1)+((uiIntNum-32)<<2))=(unsigned int)pISR;
	} else {
		REGw(VICVECTADDR0(2)+((uiIntNum-64)<<2))=(unsigned int)pISR;
	}
}

void VIC_SetupISRandEnableIRQ(unsigned int uiIntNum, void (*pISR)(void) __irq)
{
	VIC_SetupISR(uiIntNum, pISR);
	VIC_EnableIRQ(uiIntNum);
}

void VIC_PendingClear(unsigned int uiIntNum)
{
	InterruptCount[uiIntNum]++;

	rVICADDRESS(0) = 0;
	rVICADDRESS(1) = 0;
	rVICADDRESS(2) = 0;
}
#endif


#ifdef ENABLE_TIMER
__irq void  Timer0_Handler(void)
{
	timetick++;
	
	rT0ISR = 0x0;
	VIC_PendingClear(INTLEVEL_TIMER_0);
	Uart_Printf("timer0 int\n");
}

void InitTimer(void)
{
	//Timer0Init(CLOCK_Hz, 10);				// tick = 10 msec
	Timer0Init(CLOCK_Hz, 1000/TICK_PER_SEC);  
	VIC_SetupISRandEnableIRQ(INTLEVEL_TIMER_0,Timer0_Handler);
}

int StartTimer(int timer_id, unsigned long per)
{
	TimerSetValue(timer_id, CLOCK_Hz, per);			// tick = 1000 usec
	VIC_EnableIRQ(timer_id);

	return 0;
}

int StopTimer(int timer_id, unsigned long per)
{
	VIC_DisableIRQ(timer_id);
	Timer0Init(CLOCK_Hz, 1);			// tick = 1000 usec

	return 0;
}

void TimerSetValue(int timer_id, unsigned long clock_Hz, unsigned long tick_usec )
{
	volatile timer_reg *p_timer;
		
	p_timer	=(timer_reg *)(__MCPU_TIMER_BASE + (timer_id)*TIMER_OFFSET);

	p_timer->timer_prescaler = clock_Hz / 1000000 - 1;	// Set prescaler value
	p_timer->timer_counter = 1000000 / tick_usec - 1;	// Set counter value
	p_timer->timer_control  = 0x103; //01_0000_0011;	// enable timer (periodic mode with down-counting)
}


void Timer0Init( unsigned long clock_Hz, unsigned long tick_usec )
{
	rT0PSR = clock_Hz / 1000000 - 1;	// Set prescaler value
	rT0LDR = 1000 * tick_usec - 1;	// Set counter value
	rT0TCR = 0x103; //01_0000_0011;	// enable timer (periodic mode with down-counting)
}

void Timer1Init( unsigned long clock_Hz, unsigned long tick_usec )
{
	rT1PSR = clock_Hz / 1000000 - 1;	// Set prescaler value
	rT1LDR = 1000 * tick_usec - 1;	// Set counter value
	rT1TCR = 0x103; //01_0000_0011;	// enable timer (periodic mode with down-counting)
}
#endif

// Default ARMPLL is 800MHz
#define A9_CLK_DIV_2	0
#define A9_CLK_DIV_4	1
#define A9_CLK_DIV_8	2
#define A9_CLK_ARMPLL	3

#define L2_CLK_A9	0
#define L2_CLK_A9_DIV2	1

#define BUS_CLK_A9	0
#define BUS_CLK_A9_DIV2	1

#define CS_CLK_A9	0
#define CS_CLK_A9_DIV2	1

#define CPU_CLK_ARMPLL	0
#define CPU_CLK_LCDPLL	1
#define CPU_CLK_XTAL	2

#define CPU_CLK_SRC	16	/* Top clock source select   0:ARMPLL 1:LCDPLL */
#define L2_CLK_DIV	12	/* L2 Cache clk divide sel.  0:1/1, 1:1/2 */
#define CORE_CLK_DIV	8	/* Core clock divide select  0:1/2, 1:1/4, 2:1/8, 3:1/1 */
#define ACLK_DIV	4	/* Bus clock divide select   0:1/1, 1:1/2 */
#define CSCLK_DIV	0	/* coresight clk divide sel. 0:1/1, 1:1/2, 2~3:1/4 */

#define PLLCON_DCC_EN	31
#define PLLCON_FEED_EN	30
#define PLLCON_LOCK_EN	29
#define PLLCON_M	19
#define PLLCON_P	13
#define PLLCON_S	10
#define PLLCON_EXTAFC	5
#define PLLCON_AFC_EN	4
#define PLLCON_FSEL	3
#define PLLCON_BYPASS	2
#define PLLCON_RESV1	1
#define PLLCON_RESV0	0

#define PLLCON_LOCK_IN	6
#define PLLCON_LOCK_OUT	4
#define PLLCON_LOCK_DLY	0

#define PLL_LOCK_ARM	3
#define PLL_LOCK_LCD	2
#define PLL_LOCK_SYS2	1
#define PLL_LOCK_SYS	0

void SetClockFreqeunce(void)
{
	volatile u32 tmp = 0;

	/* 20120307. Reset State of all PLLs set to normal state */
	rSWRST_PLL = 0x0;
	rSWRST_IP = 0x0;

	// ARM Sub-system : default value use..
	// ARM : 400Mhz
	//rCPUSYS_CPU_CLKSEL = 0x0;
	// ARM : 200Mhz
	//rCPUSYS_CPU_CLKSEL = 0x100;
	// ARM : 100Mhz
	//rCPUSYS_CPU_CLKSEL = 0x200;
#if defined(ARM_800Mhz)
	rCPUSYS_CPU_CLKSEL = 	((L2_CLK_A9_DIV2<<L2_CLK_DIV) \
				|(A9_CLK_ARMPLL<<CORE_CLK_DIV) \
				|(BUS_CLK_A9_DIV2<<ACLK_DIV) \
				|(CS_CLK_A9_DIV2<<CSCLK_DIV) \
				);
	//uart_puts("> DRIMe4 ARM (800Mhz)\n"); 
#elif defined(ARM_700Mhz)
	// 1. Clock Source Change ARMPLL to LCDPLL(324Mhz)
	rCPUSYS_CPU_CLKSEL =	((CPU_CLK_LCDPLL<<CPU_CLK_SRC) \
				|(L2_CLK_A9<<L2_CLK_DIV) \
				|(A9_CLK_DIV_2<<CORE_CLK_DIV) \
				|(BUS_CLK_A9<<ACLK_DIV) \
				|(CS_CLK_A9<<CSCLK_DIV) \
				);
	// 2. ARM PLL Change
	rSWRST_PLL |= 		1<<1;			// RST_PLL_ARM Reset state
	rARMPLL_CON1 =		((1<<PLLCON_LOCK_EN) \
				|(13<<PLLCON_P) \
				|(674<<PLLCON_M) \
				|(1<<PLLCON_S) \
				|(1<<PLLCON_RESV0) \
				);
	rSWRST_PLL &= 		~((u32)(1<<1));		// RST_PLL_ARM Normal state
	
	// 3. Wait ARMPLL Stable
	//while(!(rPLL_LOCK_STS&(1<<PLL_LOCK_ARM)));			// Peter
	udelay(500);
	
	// 4. Clock Source Change LCDPLL to ARMPLL
	rCPUSYS_CPU_CLKSEL = 	((CPU_CLK_ARMPLL<<CPU_CLK_SRC) \
				|(L2_CLK_A9<<L2_CLK_DIV) \
				|(A9_CLK_ARMPLL<<CORE_CLK_DIV) \
				|(BUS_CLK_A9_DIV2<<ACLK_DIV) \
				|(CS_CLK_A9_DIV2<<CSCLK_DIV) \
				);
	//uart_puts("> DRIMe4 ARM (700Mhz)\n"); 
#elif defined(ARM_600Mhz)
	// 1. Clock Source Change ARMPLL to LCDPLL(324Mhz)
	rCPUSYS_CPU_CLKSEL =	((CPU_CLK_LCDPLL<<CPU_CLK_SRC) \
				|(L2_CLK_A9<<L2_CLK_DIV) \
				|(A9_CLK_DIV_2<<CORE_CLK_DIV) \
				|(BUS_CLK_A9<<ACLK_DIV) \
				|(CS_CLK_A9<<CSCLK_DIV) \
				);
	// 2. ARM PLL Change
	rSWRST_PLL |=		1<<1;			// RST_PLL_ARM Reset state
	rARMPLL_CON1 =		((1<<PLLCON_LOCK_EN) \
				|(9<<PLLCON_P) \
				|(400<<PLLCON_M) \
				|(1<<PLLCON_S) \
				|(1<<PLLCON_RESV0) \
				);
	rSWRST_PLL &=		~((u32)(1<<1)); 	// RST_PLL_ARM Normal state
	
	// 3. Wait ARMPLL Stable
	//while(!(rPLL_LOCK_STS&(1<<PLL_LOCK_ARM)));			// Peter
	udelay(500);
	
	// 4. Clock Source Change LCDPLL to ARMPLL
	rCPUSYS_CPU_CLKSEL =	((CPU_CLK_ARMPLL<<CPU_CLK_SRC) \
				|(L2_CLK_A9<<L2_CLK_DIV) \
				|(A9_CLK_ARMPLL<<CORE_CLK_DIV) \
				|(BUS_CLK_A9_DIV2<<ACLK_DIV) \
				|(CS_CLK_A9_DIV2<<CSCLK_DIV) \
				);
	//uart_puts("> DRIMe4 ARM (600Mhz)\n"); 
#elif defined(ARM_500Mhz)
	// 1. Clock Source Change ARMPLL to LCDPLL(324Mhz)
	rCPUSYS_CPU_CLKSEL =	((CPU_CLK_LCDPLL<<CPU_CLK_SRC) \
				|(L2_CLK_A9<<L2_CLK_DIV) \
				|(A9_CLK_DIV_2<<CORE_CLK_DIV) \
				|(BUS_CLK_A9<<ACLK_DIV) \
				|(CS_CLK_A9<<CSCLK_DIV) \
				);
	// 2. ARM PLL Change
	rSWRST_PLL |=		1<<1;			// RST_PLL_ARM Reset state
	rARMPLL_CON1 =		((1<<PLLCON_LOCK_EN) \
				|(5<<PLLCON_P) \
				|(185<<PLLCON_M) \
				|(1<<PLLCON_S) \
				|(1<<PLLCON_RESV0) \
				);
	rSWRST_PLL &=		~((u32)(1<<1)); 	// RST_PLL_ARM Normal state
	
	// 3. Wait ARMPLL Stable
	//while(!(rPLL_LOCK_STS&(1<<PLL_LOCK_ARM)));			// Peter
	udelay(500);
	
	// 4. Clock Source Change LCDPLL to ARMPLL
	rCPUSYS_CPU_CLKSEL =	((CPU_CLK_ARMPLL<<CPU_CLK_SRC) \
				|(L2_CLK_A9<<L2_CLK_DIV) \
				|(A9_CLK_ARMPLL<<CORE_CLK_DIV) \
				|(BUS_CLK_A9_DIV2<<ACLK_DIV) \
				|(CS_CLK_A9_DIV2<<CSCLK_DIV) \
				);
	//uart_puts("> DRIMe4 ARM (500Mhz)\n"); 
#elif defined(ARM_400Mhz)
	rCPUSYS_CPU_CLKSEL =    ((L2_CLK_A9<<L2_CLK_DIV) \
				|(A9_CLK_DIV_2<<CORE_CLK_DIV) \
				|(BUS_CLK_A9<<ACLK_DIV) \
				|(CS_CLK_A9<<CSCLK_DIV) \
				);
#elif defined(ARM_200Mhz)
	rCPUSYS_CPU_CLKSEL =    ((L2_CLK_A9<<L2_CLK_DIV) \
				|(A9_CLK_DIV_4<<CORE_CLK_DIV) \
				|(BUS_CLK_A9<<ACLK_DIV) \
				|(CS_CLK_A9<<CSCLK_DIV) \
				);
	//uart_puts("> DRIMe4 ARM (200Mhz)\n"); 
#else
#error You must define ARM Core Clock
	//uart_puts("> DRIMe4 ARM (400Mhz)\n"); 
#endif


	//UART0,SD0,SD1,SPI,COD,Flash Clock control
	tmp = rGCLKCON1;
	//tmp |= (1<<0x05)|(1<<0x1)|(1<<0x0);
	tmp |= (0x1<<5)|(0x1<<1)|(0x1<<0)|(0x7<<28)|/*(0x1<<8)|*/(0x1<<7);
	// dp clock enable
	tmp |= (0x1<<22)|(0x1<<24)|(0x1<<25);
	tmp &= 0xffffff7f;		//Set GCLKCON1[7] = FLASH_CLK_CON(7) 			// Peter
	rGCLKCON1 = tmp;	// SD1_CLK_CON[1]:1(ON, default)
	
	*(volatile unsigned int *)(0x30100200) = 0;		//Set Platform Control Reg.  Nor Clock Disable		// Peter
	
				// SD0_CLK_CON[0]:1(ON, default)
	tmp = rGCLKSEL1;
	tmp |=(0x1<<16)|(0x0<<12);
	rGCLKSEL1 = tmp;	// SD1_CKSEL [18:16] = 000:81Mhz(LCDPLL),001:100Mhz(SYSPLL2),other:27Mhz(XTLCLK)
				// SD0_CKSEL [15:12] = 000:100Mhz(SYSPLL2),001:200Mhz(SYSPLL2),010:324Mhz(LCDPLL),011:400Mhz(SYSPLL2),other

	// dp bus clock 162MHz
	tmp = rGCLKSEL3;
	tmp &= ~(0x0f << 12);
	tmp |= (3<<12);
	rGCLKSEL3 = tmp;

	// mlcd out clock
	tmp = rGCLKSEL5;
	tmp &= ~(0x3f << 0);
#if defined (CONFIG_PROJECT_NX300)
	tmp |= 0x17;	// 27MHz
#else
	tmp |= 0x19;	// 25.92MHz
#endif

	rGCLKSEL5 = tmp;

	rSD0_CLKCON = (1<<31)+(1<<SD_SAMPLE_BIT)+(1<<SD_DRIVE_BIT);
	rSD1_CLKCON = (1<<31)+(1<<SD_SAMPLE_BIT)+(1<<SD_DRIVE_BIT);


	// platform control reg set
	rPlatform_uart_en = 0x1;
	rPlatform_uart_rst = 0x1;
	rPlatform_gpio_en = 0xFFFFFFF;
	rPlatform_gpio_rst = 0xFFFFFFF;
	rPlatform_timer_en = 0x1;
	rPlatform_timer_rst = 0x1;

	rPlatform_spi_en = 0xFF;
	rPlatform_spi_rst = 0xFF;
	rPlatform_i2s_en = 0x7;
	rPlatform_i2s_rst = 0x7;
	rPlatform_i2c_en = 0x7F;
	rPlatform_i2c_rst = 0x7F;
	rPlatform_adc_en = 0x1;
	rPlatform_adc_rst = 0x1;
	rPlatform_pwm_en = 0x1;
	rPlatform_pwm_rst = 0x1;

	//rPlatform_nor_en = 0x1;
	//rPlatform_nor_rst = 0x1;
	rPlatform_nand_en = 0x1;
	rPlatform_nand_rst = 0x1;

}

#ifdef CONFIG_DNLOADER
void SetSDPadControl(void)
{
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x130) = 0x30143;	// DS : 3
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x134) = 0x30143;	// DS : 3
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x138) = 0x30143;	// DS : 3
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x13C) = 0x30143;	// DS : 3
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x140) = 0x30143;	// DS : 3
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x144) = 0x30143;	// DS : 3
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x148) = 0x30143;	// DS : 3
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x14C) = 0x30143;	// DS : 3
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x150) = 0x30143;	// DS : 3
	*(volatile unsigned int *)(__GLOBAL_CTRL_BASE + 0x154) = 0x30143;	// DS : 3

}
#endif

#if defined(CONFIG_PNLBL) && defined(CONFIG_USE_GUARD_PAGE)
void data_abort_handler(u32 fault_addr)
{
	uart_puts("WARNING : Guard page is accessed. Fault address = 0x");
	uart_put_int(fault_addr);
	while(1);
}

void memory_size_error(void)
{
	uart_puts("ERROR : Memory size too large. Please check 'PNLBL' and '.bss' section size.\n");
	while(1);
}
#endif
