#ifndef __BSP_H___
#define  __BSP_H___

#if defined (CONFIG_PNLBL)
unsigned int BatteryLevelCheck(unsigned int * uiBattLev);
#endif
void UART0_Baudrate(void);
void UART0_Init(void);

/* UART 관련 함수 	see uart.c */
typedef int (*uart_putc_type)(char c);
typedef char (*uart_getc_type)(void);

int uart_putc_poll(char c);
int uart_putc_int(char c);

char uart_getc_poll( void);
char uart_getc_int( void);
//void uart_put_int(u32 input);
void uart_put_dec_to_hex(u32 input);
#define uart_put_int uart_put_dec_to_hex

extern uart_putc_type uart_putc;
extern uart_getc_type uart_getc; 

void uart_puts(const char *str);

#if defined(CONFIG_DNLOADER) || defined(CONFIG_PNLBL)
void Uart_Printf(const s8 *fmt,...);
#else
#define Uart_Printf(...)
#endif

void VIC_Init(void);
void VIC_EnableIRQ(unsigned int uiIntNum);
void VIC_DisableIRQ(unsigned int uiIntNum);
//void VIC_SetupISR(unsigned int uiIntNum, void (*pISR)(void) __irq);
//void VIC_SetupISRandEnableIRQ(unsigned int uiIntNum, void (*pISR)(void) __irq);
void VIC_PendingClear(unsigned int uiIntNum);

void DelayMicrosecond(int usec);
void DelayMillisecond(int msec); /* mili seconds timer */
void DelaySecond(int sec); 		/* seconds timer */

//__irq void  Timer0_Handler(void);
void InitTimer(void);
int StartTimer(int timer_id, unsigned long per);
int StopTimer(int timer_id, unsigned long per);
void TimerSetValue(int timer_id, unsigned long clock_Hz, unsigned long tick_usec );
void Timer0Init( unsigned long clock_Hz, unsigned long tick_usec );
void Timer1Init( unsigned long clock_Hz, unsigned long tick_usec );
void Timer2Init( unsigned long clock_Hz, unsigned long tick_usec );
void Timer3Init( unsigned long clock_Hz, unsigned long tick_usec );
void Timer4Init( unsigned long clock_Hz, unsigned long tick_usec );
void Timer5Init( unsigned long clock_Hz, unsigned long tick_usec );

void SetClockFreqeunce(void);
void SetSDPadControl(void);

#endif    // __BSP_H___

