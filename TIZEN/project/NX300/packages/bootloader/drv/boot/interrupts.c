#include "typedef.h"
#include "BoardConfig.h"
#include "timer.h"
#include "dev_init.h"

#define DRIME4_VIC0_BASE        0x70090000
#define DRIME4_VIC1_BASE        0x70091000
#define DRIME4_VIC2_BASE        0x70092000

#define VIC0INTENABLE	(DRIME4_VIC0_BASE + 0x10)
#define VIC0INTENCLEAR  (DRIME4_VIC0_BASE + 0x14)

#define VIC1INTENABLE	(DRIME4_VIC1_BASE + 0x10)
#define VIC1INTENCLEAR  (DRIME4_VIC1_BASE + 0x14)

#define VIC2INTENABLE	(DRIME4_VIC2_BASE + 0x10)
#define VIC2INTENCLEAR  (DRIME4_VIC2_BASE + 0x14)

struct _irq_handler {
	void                *m_data;
	void (*m_func)( void *data);
};

/*#################   REGISTER INTERFACE #################*/

#define GET_REG(reg)       (*((volatile u32 *)(reg)))
#define PUT_REG(reg, val)  (*((volatile u32 *)(reg)) = ((u32)(val)))
#define SET_REG(reg, mask) (PUT_REG((reg), GET_REG((reg)) |  (mask)))

#ifdef CONFIG_USE_IRQ
static struct _irq_handler IRQ_HANDLER[N_IRQS];
void _start();

struct pt_regs {
	long uregs[18];
};

void
do_irq (struct pt_regs *pt_regs)
{
	unsigned int status[N_VICS];
	int i, s_i;

	status[0] = GET_REG(VIC0IRQSTATUS);
	status[1] = GET_REG(VIC1IRQSTATUS);
	status[2] = GET_REG(VIC2IRQSTATUS);

	for (i=0; i<N_IRQS; i++) {
		s_i = i >> 5;

		if ( ((status[s_i] >> (i & 0x1f)) & 1 ) && (IRQ_HANDLER[i].m_func != NULL) ) {
			IRQ_HANDLER[i].m_func( IRQ_HANDLER[i].m_data );
		}
	}
}

void 
set_ISR(int n, void (*func)(void*), void *data)
{
	IRQ_HANDLER[n].m_data = (void*)data;
	IRQ_HANDLER[n].m_func = func;	
}

void
enable_IRQ(unsigned int n)
{
	if ((n >= 0) &&  (n < 32) ) {
		SET_REG(VIC0INTENABLE, 0x1 << n);
	}
	else if ((n >= 32) && (n < 64)) {
		SET_REG(VIC1INTENABLE, 0x1 << (n-32));
	}
	else if ((n >= 64) && (n <N_IRQS)) {
		SET_REG(VIC2INTENABLE, 0x1 << (n-64));
	}
}

void
disable_IRQ(unsigned int n)
{
	if ((n >= 0) &&  (n < 32) ) {
		SET_REG(VIC0INTENCLEAR, 0x1 << n);
	}
	else if ((n >= 32) && (n < 64)) {
		SET_REG(VIC1INTENCLEAR, 0x1 << (n-32));
	}
	else if ((n >= 64) && (n < N_IRQS)) {
		SET_REG(VIC2INTENCLEAR, 0x1 << (n-64));
	}
}

void
set_VBAR(unsigned long VBAR)
{
	__asm__ __volatile__ ("mcr p15, 0, %0, c12, c0, 0"
				:
				: "r" (VBAR)
				: "memory");
}

int 
arch_interrupt_init (void)
{
	int i;

	/* set VBAR here, after relocation of uboot. */
	set_VBAR((unsigned long)_start);	
	//printf("VBAR=%x\n", get_VBAR());

	/* install default interrupt handlers */
	for ( i = 0; i < N_IRQS; i++) {
		IRQ_HANDLER[i].m_data = NULL;
		IRQ_HANDLER[i].m_func = NULL;
	}

	SET_REG(VIC0INTENCLEAR, 0xffffffff);
	SET_REG(VIC1INTENCLEAR, 0xffffffff);
	SET_REG(VIC2INTENCLEAR, 0xffffffff);

	/* these functions should be called after relocation.
	  or in no relocation configuration.
	  so these functions are not called in timer_init(). */
	__timer_init();
	init_timer0();
	init_timer1();
	init_timer5();

	init_intr_timer0();
	init_intr_timer1();

	start_timer0();

	return 0;
}

#endif /* CONFIG_USE_IRQ */

#ifdef CONFIG_USE_IRQ
extern ulong IRQ_STACK_START;	/* top of IRQ stack */
extern ulong FIQ_STACK_START;	/* top of FIQ stack */
extern ulong IRQ_STACK_START_IN;	/* 8 bytes in IRQ stack */

int interrupt_init (void)
{
	unsigned long irq_sp = CONFIG_SYS_IRQ_SP_BASE;
	/*
	 * setup up stacks if necessary
	 */
	IRQ_STACK_START = irq_sp - 4;
	IRQ_STACK_START_IN = irq_sp + 8;
	FIQ_STACK_START = IRQ_STACK_START - CONFIG_STACKSIZE_IRQ;

	return arch_interrupt_init();
}

/* enable IRQ interrupts */
void enable_interrupts (void)
{
	unsigned long temp;
	__asm__ __volatile__("mrs %0, cpsr\n"
			     "bic %0, %0, #0x80\n"
			     "msr cpsr_c, %0"
			     : "=r" (temp)
			     :
			     : "memory");
}


/*
 * disable IRQ/FIQ interrupts
 * returns true if interrupts had been enabled before we disabled them
 */
int disable_interrupts (void)
{
	unsigned long old,temp;
	__asm__ __volatile__("mrs %0, cpsr\n"
			     "orr %1, %0, #0xc0\n"
			     "msr cpsr_c, %1"
			     : "=r" (old), "=r" (temp)
			     :
			     : "memory");
	return (old & 0x80) == 0;
}
#else
int interrupt_init (void)
{
	/*
	 * setup up stacks if necessary
	 */
	return 0;
}

void enable_interrupts (void)
{
	return;
}
int disable_interrupts (void)
{
	return 0;
}
#endif

