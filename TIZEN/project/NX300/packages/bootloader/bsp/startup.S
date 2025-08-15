/*
 *;==============================================================================
 *; C Run-Time Start-Up
 *;==============================================================================
 */
#include "BoardConfig.h"

	.include "BoardConfig.inc"

	.extern	Main
	.extern	uart_putc

	.global _start

	.text
	.code 32

_start:

/*
 * Exception Vector
 */
ResetVector:	b 	ResetHandler
UndefVector:	b	UndefHandler
SWIVector:		b 	SWIHandler
PAbortVector:	b 	PAbortHandler
DAboartVector:	b	DAbortHandler
Reserved:		b	.
IRQVector:		b	IRQHandler
FIQVector:		b 	FIQHandler



ResetHandler:
	CPS	#19				@; For FPGA Undef Start !!!  -> 19(0x13):supervisor mode

#if 0
/*
 *;------------------------------------------------------------------------
 *;  RTC WakeUp Interrupt Clear
 *;  - RTC WakeUp Check
 *;  - RTC WakeUp PreDefine Value Set
 *;  - PCU Power Off
 *;------------------------------------------------------------------------
 *;	b   	NomalSeq
 */
 
@;Write Enable set
	ldr 	r1, =RTC_CTRL
	ldr 	r0, =0x3
	str 	r0, [r1]

@;Compare Year
	ldr 	r1, =RTC_AYEAR
	ldr 	r0, =PD_YEAR
	ldr 	r2, [r1]
	cmp 	r0, r2
	bne 	WakeUpOff

@;Compare Month
	ldr 	r1, =RTC_AMON
	ldr 	r0, =PD_MON
	ldr 	r2, [r1]
	cmp 	r0, r2
	bne 	WakeUpOff
/*
 *;@;Compare week
 *;	ldr 	r1, =RTC_AWEEK
 *;	ldr 	r0, =PD_WEEK
 *;	ldr 	r2, [r1]
 *;	cmp 	r0, r2
 *;	bne 	WakeUpOff
*/
@;Compare date
	ldr 	r1, =RTC_ADATE
	ldr 	r0, =PD_DATE
	ldr 	r2, [r1]
	cmp 	r0, r2
	bne 	WakeUpOff
	b   	NomalSeq

@;Power Off
WakeUpOff:
	ldr 	r1, =RTC_INTCLR
	ldr 	r0, =0x0
	str	r0, [r1]

	bl	Delayloop

	ldr 	r1, =RTC_AYEAR
	ldr 	r0, =PD_YEAR
	str 	r0, [r1]

	bl	Delayloop

	ldr 	r1, =RTC_AMON
	ldr 	r0, =PD_MON
	str 	r0, [r1]

	bl	Delayloop

	ldr 	r1, =RTC_AWEEK
	ldr 	r0, =PD_WEEK
	str 	r0, [r1]

	bl	Delayloop

	ldr 	r1, =RTC_ADATE
	ldr 	r0, =PD_DATE
	str 	r0, [r1]

	bl	Delayloop

	ldr 	r1, =RTC_CTRL
	ldr 	r0, =0x0
	str 	r0, [r1]

	bl	Delayloop

	ldr 	r1, =PCU_CTRL
	ldr 	r0, [r1]
	ldr 	r2, =0x00000080	@; DPOH -> High
	orr 	r0, r0, r2
	str 	r0, [r1]
	
	ldr 	r0, [r1]
	ldr 	r2, =0xFFFFFFFC	@; All reset -> Low
	and 	r0, r0, r2
	str 	r0, [r1]

	ldr 	r0, [r1]
	ldr 	r2, =0xFFFFFFFE	@; set PCU DCON to LOW
	and 	r0, r0, r2
	str 	r0, [r1]

	ldr 	r0, [r1]
	ldr 	r2, =0x00000001	@; set PCU DCON to HIGH
	orr 	r0, r0, r2
	str 	r0, [r1]
	bl	Delayloopp

	ldr 	r0, [r1]
	ldr 	r2, =0xFFFFFFFC	@; set PCU DCON to LOW
	and 	r0, r0, r2
	str 	r0, [r1]

	ldr 	r1, =PCU_CTRL
	ldr 	r0, [r1]
	ldr 	r2, =0xFFFFFF7F	@; DPOH -> Low
	and 	r0, r0, r2
	str 	r0, [r1]

NomalSeq:

	@; Disable memory system

	ldr 	r1, =RTC_INTCLR
	ldr 	r0, =0x0
	str	r0, [r1]

	ldr 	r1, =RTC_CTRL
	ldr 	r0, =0x0
	str 	r0, [r1]

#endif
#if defined (CONFIG_IPL)

	mrc	p15, 0, r0, c1, c0, 0		@; Read CP15 register 1 into $reg
	bic	r0, r0, #(1 << 0)		@; Clear MMU enable
	bic	r0, r0, #(1 << 2)		@; Disable D-cache
	bic	r0, r0, #(1 << 12)		@; Disable I-cache
	mcr	p15, 0, r0, c1, c0, 0		@; Write value back

#elif defined (CONFIG_PNLBL) || defined (CONFIG_DNLOADER)
	/*
	 * Invalidate L1 I/D
	 */
	mov	r0, #0			@; set up for MCR
	mcr	p15, 0, r0, c8, c7, 0	@; invalidate TLBs
	mcr	p15, 0, r0, c7, c5, 0	@; invalidate icache

	/*
	 * disable MMU stuff and caches
	 */
	mrc	p15, 0, r0, c1, c0, 0
	bic	r0, r0, #0x00002000	@; clear bits 13 (--V-)
	bic	r0, r0, #0x00000007	@; clear bits 2:0 (-CAM)
	orr	r0, r0, #0x00000002	@; set bit 1 (--A-) Align
	orr	r0, r0, #0x00000800	@; set bit 12 (Z---) BTB
	mcr	p15, 0, r0, c1, c0, 0

	/* NEON Clock Enable */
	ldr	r0, =0x301a0000
	ldr	r1, [r0, #0x4]
	bic	r1, r1, #(0x1 << 28)
	str	r1, [r0, #0x4]
	
	/* NEON Reset release */
	ldr	r0, =0x301a0000
	ldr	r1, [r0, #0x4]
	orr	r1, r1, #0x10
	str	r1, [r0, #0x4]
	
	/* Clear the .bss section (zero init) */
	ldr 	r1, =__bss_start
	ldr		r2, =__bss_end
	mov		r3, #0x0
1:
	cmp		r1,	r2
	stmltia	r1!,{r3}
	blt		1b

#endif

/*	
 *;------------------------------------------------------------------------
 *;      Stack Initialization
 *;------------------------------------------------------------------------
 */
#if defined (CONFIG_IPL) 
	@;msr 	cpsr_c, #(IRQ_BIT|FIQ_BIT|SVC_MODE)
	msr 	cpsr_c, #(SVC_MODE)
	ldr 	r0, =SVC_STACK_BASE
	mov 	sp, r0
#elif defined (CONFIG_PNLBL) || defined(CONFIG_DNLOADER)
	@; Set up SVC stack pointer for each CPU
	msr		cpsr_c, #(IRQ_BIT|FIQ_BIT|SVC_MODE)
	ldr		r0, =SVC_STACK_BASE
	mov		sp, r0
	
	@; Set up IRQ stack pointer for each CPU
	msr		cpsr_c, #(IRQ_BIT|FIQ_BIT|IRQ_MODE)
	ldr		r0, =IRQ_STACK_BASE
	mov		sp, r0
#endif

    CPS    #19

/*
 *;------------------------------------------------------------------------
 *;      Branch to "C" Code Main Function
 *;------------------------------------------------------------------------
 */
#ifndef CONFIG_DNLOADER
#if 0
Check_DdrSleepFlag:
	ldr r1, =PCU_LATCH
	ldr r0, [r1]
	ldr r2, =0x00000004	@; PCU_LATCH[2] PCU StartUp 2 - battery boot case for Coldboot
	and r0, r0, r2
	cmp r0, r2
	beq Coldboot	@; if PCU_LATCH[2] == 1 then jump to normal boot(cold) sequence
				@; else jump to check PCU_LATCH[4:0] == 0 (0 mean is NOTHING to set PCU Startup)

	ldr r1, =PCU_LATCH
	ldr r0, [r1]
	ldr r2, =0x0			@; PCU_LATCH[4:0] PCU StartUp is Non case for Coldboot
	cmp r0, r2
	beq Coldboot	@; if PCU_LATCH[4:0] == 0 then jump to normal boot(cold) sequence
				@; else jump to check PCU_CTRL[10] == 1 (DDR Sleep Flag)

	ldr r1, =PCU_CTRL
	ldr r0, [r1]
	ldr r2, =0x00000400	@; Check PCU_CTRL[10] DDR Sleep Flag
	and r0, r0, r2
	cmp r0, r2
	beq Wakeup_Selfrefresh @; if PCU_CTRL[10]==1 then jump to set warm boot-up param (0x3)
						 @; else jump to normal boot(cold) sequence

	ldr	r0, =0x0
	b Branch_Main

Wakeup_Selfrefresh:
	ldr	r0, =0x3
	b Clear_DDRFlag @; jump to clear PCU_CTRL[10] (DDR Sleep Flag)

Coldboot:
	ldr	r0, =0x0

	ldr r1, =PCU_CTRL
	ldr r2, [r1]
	ldr r3, =0x00000400	@; Check PCU_CTRL[10] DDR Sleep Flag
	and r2, r2, r3
	cmp r2, r3
	beq Clear_DDRFlag	@; if PCU_CTRL[10]==1 then jump to clear DDR Sleep Flag
	b Branch_Main		@; else jump to main

Clear_DDRFlag:
#ifdef CONFIG_PNLBL
	/* clear sleep flag */
	ldr r1, =PCU_CTRL
	ldr r2, [r1]
	ldr r3,  = 0xfffffbff		@; Clear DDR Sleep Flag PCU_CTRL[10] = 0
	and r2, r2, r3
	str	r2, [r1]
#endif

Branch_Main	:
#endif
#endif

	bl	Main
/*
 *;------------------------------------------------------------------------
 *;      Jump to DDR 0xC0000000h then start bootloader
 *;------------------------------------------------------------------------
 */
	/* r0 = address -> get address from C file's return value*/
	mov	pc, r0;

#if 0
/*
 *;------------------------------------------------------------------------
 *;	Delay Funcion
 *;------------------------------------------------------------------------
 */
Delayloop:
	ldr	r1, =1000
	ldr	r0, =0
count1:
	add	r0, r0, #1
	cmp	r1, r0
	bne	count1
	mov	pc, lr
#endif


/*
 *;------------------------------------------------------------------------------
 *;      IRQ Assembly code
 *;------------------------------------------------------------------------------
 */

#ifdef CONFIG_PNLBL
@
@ IRQ stack frame.
@
#define S_FRAME_SIZE	72

#define S_PC		60

/*
 * use bad_save_user_regs for abort/prefetch/undef/swi ...
 * use irq_save_user_regs / irq_restore_user_regs for IRQ/FIQ handling
 */

	.macro	irq_save_user_regs
	sub	sp, sp, #S_FRAME_SIZE
	stmia	sp, {r0 - r12}			@ Calling r0-r12
	add	r8, sp, #S_PC			@ !! R8 NEEDS to be saved !!
						@ a reserved stack spot would
						@ be good.
	stmdb	r8, {sp, lr}^			@ Calling SP, LR
	str	lr, [r8, #0]			@ Save calling PC
	mrs	r6, spsr
	str	r6, [r8, #4]			@ Save CPSR
	str	r0, [r8, #8]			@ Save OLD_R0
	mov	r0, sp
	.endm

	.macro	irq_restore_user_regs
	ldmia	sp, {r0 - lr}^			@ Calling r0 - lr
	mov	r0, r0
	ldr	lr, [sp, #S_PC]			@ Get PC
	add	sp, sp, #S_FRAME_SIZE
	subs	pc, lr, #4			@ return & move spsr_svc into
						@ cpsr
	.endm

	.macro get_irq_stack			@ setup IRQ stack
	ldr	sp, IRQ_STACK_START
	.endm

	.macro get_fiq_stack			@ setup FIQ stack
	ldr	sp, FIQ_STACK_START
	.endm
#endif
/*        
 *;------------------------------------------------------------------------------
 *;      Exception Handlers
 *;------------------------------------------------------------------------------
 */
UndefHandler:
	mov	r0, #'u'
	bl	uart_putc
	b .

SWIHandler:
	mov	r0, #'s'
	bl	uart_putc
	b . 

PAbortHandler:
	mov	r0, #'p'
	bl	uart_putc
	b .

DAbortHandler:
#if (defined (CONFIG_PNLBL) && defined(CONFIG_USE_GUARD_PAGE))
    get_irq_stack
	sub lr, lr, #8		@ Aborted instruction address
	mov r0, lr
	b data_abort_handler
#else
	mov	r0, #'d'
	bl	uart_putc
	b .
#endif

#if (defined (CONFIG_PNLBL) && defined(CONFIG_USE_IRQ))

	.align	5
IRQHandler:
	get_irq_stack
	irq_save_user_regs
	bl	do_irq
	irq_restore_user_regs

#else

IRQHandler:
	sub	sp, sp, #4
	stmfd	sp!, {r0}
	ldr	r0, =VIC0_ADDRESS
	ldr	r0, [r0, #0]
	str	r0, [sp, #4]
	ldmfd	sp!, {r0, pc}

#endif

FIQHandler:
	mov	r0, #'f'
	bl	uart_putc
	b .

@;------------------------------------------------------------------------------

#ifdef CONFIG_PNLBL
#ifdef CONFIG_USE_IRQ
/* IRQ stack memory (calculated at run-time) */
.globl IRQ_STACK_START
IRQ_STACK_START:
	.word	0x0badc0de

/* IRQ stack memory (calculated at run-time) */
.globl FIQ_STACK_START
FIQ_STACK_START:
	.word 0x0badc0de
#endif

/* IRQ stack memory (calculated at run-time) + 8 bytes */
.globl IRQ_STACK_START_IN
IRQ_STACK_START_IN:
	.word	0x0badc0de
#endif

	.end
