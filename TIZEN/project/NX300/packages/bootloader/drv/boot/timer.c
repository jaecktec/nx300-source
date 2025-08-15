#include "typedef.h"
#include "timer.h"
#include "D4_RegAddr.h"
#include "interrupts.h"
#include "BoardConfig.h"

static unsigned long clk_rate;
static unsigned long clk_scale;
static unsigned long clk_cnt_per_tick;
volatile unsigned int __ticks;
volatile unsigned int timer_remain_time; 
volatile int timer_counting;

int
__timer_init()
{
	clk_rate = DRIME4_MCLK;					/* Clock - 133MHz*/
	clk_scale = clk_rate / 10000000;		/* Divider- 13 */
	clk_cnt_per_tick = (DRIME4_MCLK / clk_scale) / BL_HZ;
	if (clk_cnt_per_tick > 65535) {
		printf("could not set ldr value higher than 65535\n");
		while(1);
	}
	__ticks = 0;
	return 0;
}

inline void 
init_timer0()
{
	/* timer 0 : tick frequency is 1000 Hz */
	rT0TCR = 0;
	rT0PSR = clk_scale - 1;
	rT0ISR = 0;
}

inline void
init_timer1()
{
	rT1TCR = 0;
	rT1PSR = clk_scale - 1;
	rT1ISR = 0;
}

inline void
init_timer5()
{
	/* timer 5 : for delay function */
	rT5TCR = 0;
	rT5PSR = clk_scale - 1;
	rT5ISR = 0;
}

inline void
init_intr_timer0()
{
	set_ISR(INT_TIMER0, timer0_isr, NULL);
	enable_IRQ(INT_TIMER0);
}

inline void
init_intr_timer1()
{
	set_ISR(INT_TIMER1, timer1_isr, NULL);
	enable_IRQ(INT_TIMER1);
}

inline void
start_timer0()
{
	rT0LDR = clk_cnt_per_tick - 1;
	rT0TCR = 0x103;
}

inline void
start_timer1()
{
	rT1LDR = clk_cnt_per_tick - 1;
	rT1TCR = 0x103;
}

inline void
clr_intr_timer0()
{
	rT0ISR = 0;
}

inline void
clr_intr_timer1()
{
	rT1ISR = 0;
}

inline void
stop_timer1()
{
	rT1TCR = 0;
}

void
timer0_isr(void *data)
{
	++__ticks;

	clr_intr_timer0();
}

void
timer1_isr(void *data)
{
	timer_remain_time --;
	if (timer_remain_time == 0) {
		timer_counting = 0;
		clr_intr_timer1();
		stop_timer1();
	}
	else {
		clr_intr_timer1();
	}
}

int
set_timer1(unsigned long msec)
{
	if (msec == 0)
		return 0;

	if (timer_counting)
		return -1;

	timer_remain_time = msec;
	timer_counting = 1;
	start_timer1();

	return 0;
}

