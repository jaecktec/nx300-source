#ifndef _INTERRUPTS_H_
#define _INTERRUPTS_H_

void set_ISR(int n, void (*func)(void*), void *data);
void enable_IRQ(unsigned int n);
void disable_IRQ(unsigned int n);
int interrupt_init (void);
void enable_interrupts (void);
int disable_interrupts (void);

#endif

