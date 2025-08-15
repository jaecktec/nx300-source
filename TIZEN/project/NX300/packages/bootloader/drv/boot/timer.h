#ifndef _TIMER_H_
#define _TIMER_H_

extern volatile unsigned int __ticks;
extern volatile int timer_counting;

#define get_msec()		(__ticks)

int __timer_init(void);
void init_timer0();
void init_timer1();
void init_timer5();
void init_intr_timer0();
void init_intr_timer1();
void start_timer0();
void timer0_isr(void *data);
void timer1_isr(void *data);
int set_timer1(unsigned long);

#define __check_timer()		(timer_counting)

#define DRIME4_MCLK		133333333

/* impoted from linux kernel include/linux/jiffies.h */
#define time_after(a,b)		\
	(((long)(b) - (long)(a) < 0))

#endif

