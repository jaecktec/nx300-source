/*
 *; $Copyright (c) 2008, ARM Ltd. All rights reserved.
 *; -------------------------------------------------------
 *; File:     cache.s
 *; $; 
 *; Cache initialisation and maintenance routines
 */

    .include "BoardConfig.inc"

    .global cache_init
    .global clean_dcache_line_setway
    .global clean_dcache_line_mva
    .global clean_invalidate_dcache_line
    .global flush_tlb
    .global flush_prefetch_buffer
    .global flush_bt_cache
    .global invalidate_icache_line_mva
    .global get_cr
    .global set_cr
    .global _nop
    .global _dsb
    .global _dmb
    .global v7_flush_cache_all
    .global cache_flush2
    .global l2_cache_enable
    .global l2_cache_disable
    .global invalidate_dcache
	
	.text
	.code 32
    
cache_init:
    MRC     p15, 0, r1, c1, c0, 0 		@; get control register (c1)
    ORR     r1, r1, #(1 << 0)    		@; M bit (MMU enabled)
    BIC     r1, r1, #(1 << 1)    		@; A bit (Strict aligment checking)
@;;;;    ORR     r1, r1, #(1 << 2) 		@; C bit (Data cache)
    ORR     r1, r1, #(1 << 11)    		@; Z bit (Branch prediction)
    ORR     r1, r1, #(1 << 12)     		@; I bit (Instruction cache)
    ORR     r1, r1, #(1 << 22)     		@; U bit (enables unaligned data access)
    ORR     r1, r1, #(1 << 23)     		@; XP bit (Extended page tables)  
    MCR     p15, 0, r1, c1, c0, 0
    NOP
    NOP
    BX      lr

clean_dcache_line_setway:
    MCR     p15, 0, r0, c7, c10, 2		@; clean dcache line by set/way
    BX      lr
    
clean_dcache_line_mva:
    MCR     p15, 0, r0, c7, c10, 1 		@; clean dcache line by mva
    BX      lr

clean_invalidate_dcache_line:
    MCR     p15, 0, r0, c7, c10, 2 		@; clean line by set/way
    MCR     p15, 0, r0, c7, c6,  2 		@; invalidate line by set/way
    BX      lr

flush_tlb:
    MOV     r0, #0
    MCR     p15, 0, r0, c8, c7, 0 		@; flush Translation look-aside buffer
    BX      lr

flush_prefetch_buffer:
    MOV     r0, #0
    MCR     p15, 0, r0, c7, c5, 4 		@; flush prefetch buffer
    BX      lr

flush_bt_cache:
    MOV     r0, #0
    MCR     p15, 0, r0, c7, c5, 6
    BX      lr

invalidate_icache_line_mva:
    MCR     p15, 0, r0, c7, c5, 1
    BX      lr

get_cr:
	mrc p15, 0, r0, c1, c0, 0			@; get CR
	BX      lr

set_cr:
	mcr p15, 0, r0, c1, c0, 0			@; set CR
	mov r0, #0
	mcr p15, 0, r0, c7, c5, 4			@; ISB
	BX      lr

_nop:
	mov r0, r0
	nop
	BX      lr

_dsb:
	mov r0, #0
	mcr p15, 0, r0, c7, c10, 4			@; DSB
	BX      lr

_dmb:
	mov r0, #0
	mcr p15, 0, r0, c7, c10, 5			@; DMB
	BX      lr

v7_flush_dcache_all:
	mrc	p15, 1, r0, c0, c0, 1			@; read clidr
	ands	r3, r0, #0x7000000			@; extract loc from clidr
	mov	r3, r3, lsr #23					@; left align loc bit field
	beq	finished						@; if loc is 0, then no need to clean
	mov	r10, #0							@; start clean at cache level 0
loop1:
	add	r2, r10, r10, lsr #1			@; work out 3x current cache level
	mov	r1, r0, lsr r2					@; extract cache type bits from clidr
	and	r1, r1, #7						@; mask of the bits for current cache only
	cmp	r1, #2							@; see what cache we have at this level
	blt	skip							@; skip if no cache, or just i-cache
	mcr	p15, 2, r10, c0, c0, 0			@; select current cache level in cssr
	mcr	p15, 0, r10, c7, c5, 4			@; flush prefetch buffer,
										@; with armv7 this is 'isb',
										@; but we compile with armv5
	mrc	p15, 1, r1, c0, c0, 0			@; read the new csidr
	and	r2, r1, #7						@; extract the length of the cache lines
	add	r2, r2, #4						@; add 4 (line length offset)
	ldr	r4, =0x3ff
	ands	r4, r4, r1, lsr #3			@; find maximum number on the way size
	clz	r5, r4							@; find bit position of way size increment
	ldr	r7, =0x7fff
	ands	r7, r7, r1, lsr #13			@; extract max number of the index size
loop2:
	mov	r9, r4							@; create working copy of max way size
loop3:
	orr	r11, r10, r9, lsl r5			@; factor way and cache number into r11
	orr	r11, r11, r7, lsl r2			@; factor index number into r11
	mcr	p15, 0, r11, c7, c14, 2			@; clean & invalidate by set/way
	subs	r9, r9, #1					@; decrement the way
	bge	loop3
	subs	r7, r7, #1					@; decrement the index
	bge	loop2
skip:
	add	r10, r10, #2					@; increment cache number
	cmp	r3, r10
	bgt	loop1
finished:
	mov	r10, #0							@; swith back to cache level 0
	mcr	p15, 2, r10, c0, c0, 0			@; select current cache level in cssr
	mcr	p15, 0, r10, c7, c5, 4			@; flush prefetch buffer,
										@; with armv7 this is 'isb',
										@; but we compile with armv5
	BX      lr

v7_flush_cache_all:
	stmfd	sp!, {r0-r7, r9-r11, lr}
	bl	v7_flush_dcache_all
	mov	r0, #0
	mcr	p15, 0, r0, c7, c5, 0			@; I+BTB cache invalidate
	ldmfd	sp!, {r0-r7, r9-r11, lr}
	BX      lr

cache_flush2:
	mov	r0, #0
	mcr p15, 0, r0, c7, c5, 0
	BX      lr

l2_cache_enable:
	push	{r0, r1, r2, lr}
	mrc	p15, 0, r0, c1, c0, 1
	orr	r0, r0, #2
	mcr	p15, 0, r0, c1, c0, 1
	pop	{r0, r1, r2, pc}

l2_cache_disable:
	push	{r0, r1, r2, lr}
	mrc	p15, 0, r0, c1, c0, 1
	bic	r0, r0, #2
	mcr	p15, 0, r0, c1, c0, 1
	pop	{r0, r1, r2, pc}

invalidate_dcache:
	stmfd	r13!, {r0 - r5, r7, r9 - r12, r14}

	mrc	p15, 1, r0, c0, c0, 1			@; read clidr
	ands	r3, r0, #0x7000000			@; extract loc from clidr
	mov	r3, r3, lsr #23					@; left align loc bit field
	beq	finished_inval					@; if loc is 0, then no need to
										@; clean
	mov	r10, #0							@; start clean at cache level 0
inval_loop1:
	add	r2, r10, r10, lsr #1			@; work out 3x current cache
										@; level
	mov	r1, r0, lsr r2					@; extract cache type bits from
										@; clidr
	and	r1, r1, #7						@; mask of the bits for current
										@; cache only
	cmp	r1, #2							@; see what cache we have at
										@; this level
	blt	skip_inval						@; skip if no cache, or just
										@; i-cache
	mcr	p15, 2, r10, c0, c0, 0			@; select current cache level
										@; in cssr
	mov	r2, #0							@; operand for mcr SBZ
	mcr	p15, 0, r2, c7, c5, 4			@; flush prefetch buffer to
										@; sych the new cssr&csidr,
										@; with armv7 this is 'isb',
										@; but we compile with armv5
	mrc	p15, 1, r1, c0, c0, 0			@; read the new csidr
	and	r2, r1, #7						@; extract the length of the
										@; cache lines
	add	r2, r2, #4						@; add 4 (line length offset)
	ldr	r4, =0x3ff
	ands	r4, r4, r1, lsr #3			@; find maximum number on the
										@; way size
	clz	r5, r4							@; find bit position of way
										@; size increment
	ldr	r7, =0x7fff
	ands	r7, r7, r1, lsr #13			@; extract max number of the
										@; index size
inval_loop2:
	mov	r9, r4							@; create working copy of max
										@; way size
inval_loop3:
	orr	r11, r10, r9, lsl r5			@; factor way and cache number
										@; into r11
	orr	r11, r11, r7, lsl r2			@; factor index number into r11
	mcr	p15, 0, r11, c7, c6, 2			@; invalidate by set/way
	subs	r9, r9, #1					@; decrement the way
	bge	inval_loop3
	subs	r7, r7, #1					@; decrement the index
	bge	inval_loop2
skip_inval:
	add	r10, r10, #2					@; increment cache number
	cmp	r3, r10
	bgt	inval_loop1
finished_inval:
	mov	r10, #0							@; swith back to cache level 0
	mcr	p15, 2, r10, c0, c0, 0			@; select current cache level
										@; in cssr
	mcr	p15, 0, r10, c7, c5, 4			@; flush prefetch buffer,
										@; with armv7 this is 'isb',
										@; but we compile with armv5

	ldmfd	r13!, {r0 - r5, r7, r9 - r12, pc}


#ifdef CONFIG_PNLBL
.align 5
.global cache_on
.global cache_clean_flush
.global cache_off
.global __jump_to_resume

__setup_mmu:	sub	r3, r4, #16384		@ Page directory size
		bic	r3, r3, #0xff		@ Align the pointer
		bic	r3, r3, #0x3f00
/*
 * Initialise the page tables, turning on the cacheable and bufferable
 * bits for the RAM area only.
 */
		mov	r0, r3
		mov	r9, r0, lsr #28
		mov	r9, r9, lsl #28		@ start of RAM
		add	r10, r9, #0x20000000	@ a reasonable RAM size
		mov	r1, #0x12
		orr	r1, r1, #3 << 10
		add	r2, r3, #16384
1:		cmp	r1, r9			@ if virt > start of RAM
		orrhs	r1, r1, #0x0c		@ set cacheable, bufferable
		cmp	r1, r10			@ if virt > end of RAM
		bichs	r1, r1, #0x0c		@ clear cacheable, bufferable
		str	r1, [r0], #4		@ 1:1 mapping
		add	r1, r1, #1048576
		teq	r0, r2
		bne	1b
/*
 * If ever we are running from Flash, then we surely want the cache
 * to be enabled also for our execution instance...  We map 2MB of it
 * so there is no map overlap problem for up to 1 MB compressed kernel.
 * If the execution is in RAM then we would only be duplicating the above.
 */
		mov	r1, #0x1e
		orr	r1, r1, #3 << 10
		mov	r2, pc
		mov	r2, r2, lsr #20
		orr	r1, r1, r2, lsl #20
		add	r0, r3, r2, lsl #2
		str	r1, [r0]

#ifdef CONFIG_USE_GUARD_PAGE

		/* Set First-level descriptor for page mapping */
		ldr r1, sram_start_addr
		add r0, r3, r1, lsr #18
		sub r1, r3, #0x400	@ Second-level descriptor size
		mov r2, r1
		orr r1, r1, #1		@ Set attribute for page table
		str r1, [r0]

		/* Set Second-level descriptor */
		mov r0, r2
		ldr r1, sram_start_addr
		orr r1, #0x3F

second_level_desc:
		str r1, [r0], #4
		add r1, r1, #0x1000
		teq r0, r3
		bne second_level_desc

		/* Guard page setting base on __bss_end */
		ldr r0, =__bss_end
		ldr r1, sram_end_addr
		sub r1, r1, #0x2000		@ 2 pages ( Guard page and stack )
		cmp r0, r1				
		bgt memory_size_error

		ldr r1, sram_start_addr
		sub r1, r0, r1

		mov r0, r0, lsl #20
		cmp r0, #0
		addne r1, r1, #0x1000

		mov r0, r1, lsr #12
		add r0, r2, r0, lsl #2
		mov r1, #0
		str r1, [r0]

#endif	/* CONFIG_USE_GUARD_PAGE */

		mov	pc, lr

#ifdef CONFIG_USE_GUARD_PAGE
sram_start_addr:
		.word SRAM_START_ADDR
sram_end_addr:
		.word SRAM_END_ADDR
#endif /* CONFIG_USE_GUARD_PAGE */

__armv7_mmu_cache_on:
		mov	r12, lr
		mrc	p15, 0, r11, c0, c1, 4	@ read ID_MMFR0
		tst	r11, #0xf		@ VMSA
		blne	__setup_mmu
		mov	r0, #0
		mcr	p15, 0, r0, c7, c10, 4	@ drain write buffer
		tst	r11, #0xf		@ VMSA
		mcrne	p15, 0, r0, c8, c7, 0	@ flush I,D TLBs
		mrc	p15, 0, r0, c1, c0, 0	@ read control reg
		orr	r0, r0, #0x5000		@ I-cache enable, RR cache replacement
		orr	r0, r0, #0x003c		@ write buffer
		orrne	r0, r0, #1		@ MMU enabled
		movne	r1, #-1
		mcrne	p15, 0, r3, c2, c0, 0	@ load page table pointer
		mcrne	p15, 0, r1, c3, c0, 0	@ load domain access control
		mcr	p15, 0, r0, c1, c0, 0	@ load control register
		mrc	p15, 0, r0, c1, c0, 0	@ and read it back
		mov	r0, #0
		mcr	p15, 0, r0, c7, c5, 4	@ ISB
		mov	pc, r12

cache_on:
		stmfd	sp!, {r1-r4, r9-r12, lr}
		mov r4, r0			@ Page directory end address
		bl	__armv7_mmu_cache_on
		ldmfd	sp!, {r1-r4, r9-r12, lr}
		mov	pc, lr

__armv7_mmu_cache_flush:
		mrc	p15, 0, r10, c0, c1, 5	@ read ID_MMFR1
		tst	r10, #0xf << 16		@ hierarchical cache (ARMv7)
		mov	r10, #0
		beq	hierarchical
		mcr	p15, 0, r10, c7, c14, 0	@ clean+invalidate D
		b	iflush
hierarchical:
		mcr	p15, 0, r10, c7, c10, 5	@ DMB
		stmfd	sp!, {r0-r7, r9-r11}
		mrc	p15, 1, r0, c0, c0, 1	@ read clidr
		ands	r3, r0, #0x7000000	@ extract loc from clidr
		mov	r3, r3, lsr #23		@ left align loc bit field
		beq	_finished		@ if loc is 0, then no need to clean
		mov	r10, #0			@ start clean at cache level 0
_loop1:
		add	r2, r10, r10, lsr #1	@ work out 3x current cache level
		mov	r1, r0, lsr r2		@ extract cache type bits from clidr
		and	r1, r1, #7		@ mask of the bits for current cache only
		cmp	r1, #2			@ see what cache we have at this level
		blt	_skip			@ skip if no cache, or just i-cache
		mcr	p15, 2, r10, c0, c0, 0	@ select current cache level in cssr
		mcr	p15, 0, r10, c7, c5, 4	@ isb to sych the new cssr&csidr
		mrc	p15, 1, r1, c0, c0, 0	@ read the new csidr
		and	r2, r1, #7		@ extract the length of the cache lines
		add	r2, r2, #4		@ add 4 (line length offset)
		ldr	r4, =0x3ff
		ands	r4, r4, r1, lsr #3	@ find maximum number on the way size
		clz	r5, r4			@ find bit position of way size increment
		ldr	r7, =0x7fff
		ands	r7, r7, r1, lsr #13	@ extract max number of the index size
_loop2:
		mov	r9, r4			@ create working copy of max way size
_loop3:
		orr	r11, r10, r9, lsl r5	@ factor way and cache number into r11
		orr	r11, r11, r7, lsl r2	@ factor index number into r11
		mcr	p15, 0, r11, c7, c14, 2	@ clean & invalidate by set/way
		subs	r9, r9, #1		@ decrement the way
		bge	_loop3
		subs	r7, r7, #1		@ decrement the index
		bge	_loop2
_skip:
		add	r10, r10, #2		@ increment cache number
		cmp	r3, r10
		bgt	_loop1
_finished:
		ldmfd	sp!, {r0-r7, r9-r11}
		mov	r10, #0			@ swith back to cache level 0
		mcr	p15, 2, r10, c0, c0, 0	@ select current cache level in cssr
iflush:
		mcr	p15, 0, r10, c7, c10, 4	@ DSB
		mcr	p15, 0, r10, c7, c5, 0	@ invalidate I+BTB
		mcr	p15, 0, r10, c7, c10, 4	@ DSB
		mcr	p15, 0, r10, c7, c5, 4	@ ISB
		mov	pc, lr

cache_clean_flush:
		stmfd	sp!, {r0-r7, r9-r11, lr}
		bl	__armv7_mmu_cache_flush
		ldmfd	sp!, {r0-r7, r9-r11, lr}
		mov	pc, lr

__armv7_mmu_cache_off:
		mrc	p15, 0, r0, c1, c0
		bic	r0, r0, #0x000d
		mcr	p15, 0, r0, c1, c0	@ turn MMU and cache off
		mov	r12, lr
		bl	__armv7_mmu_cache_flush
		mov	r0, #0
		mcr	p15, 0, r0, c8, c7, 0	@ invalidate whole TLB
		mcr	p15, 0, r0, c7, c5, 6	@ invalidate BTC
		mcr	p15, 0, r0, c7, c10, 4	@ DSB
		mcr	p15, 0, r0, c7, c5, 4	@ ISB
		mov	pc, r12

cache_off:
		stmfd	sp!, {r0-r7, r9-r12, lr}
		bl	__armv7_mmu_cache_off
		ldmfd	sp!, {r0-r7, r9-r12, lr}
		mov	pc, lr



/*
 *	__v7_flush_dcache_all()
 *
 *	Flush the whole D-cache.
 *
 *	Corrupted registers: r0-r7, r9-r11 (r6 only in Thumb mode)
 *
 *	- mm    - mm_struct describing address space
 */
__v7_flush_dcache_all:
	dmb					@ ensure ordering with previous memory accesses
	mrc	p15, 1, r0, c0, c0, 1		@ read clidr
	ands	r3, r0, #0x7000000		@ extract loc from clidr
	mov	r3, r3, lsr #23			@ left align loc bit field
	beq	__finished			@ if loc is 0, then no need to clean
	mov	r10, #0				@ start clean at cache level 0
__loop1:
	add	r2, r10, r10, lsr #1		@ work out 3x current cache level
	mov	r1, r0, lsr r2			@ extract cache type bits from clidr
	and	r1, r1, #7			@ mask of the bits for current cache only
	cmp	r1, #2				@ see what cache we have at this level
	blt	__skip				@ skip if no cache, or just i-cache
	mcr	p15, 2, r10, c0, c0, 0		@ select current cache level in cssr
	isb					@ isb to sych the new cssr&csidr
	mrc	p15, 1, r1, c0, c0, 0		@ read the new csidr
	and	r2, r1, #7			@ extract the length of the cache lines
	add	r2, r2, #4			@ add 4 (line length offset)
	ldr	r4, =0x3ff
	ands	r4, r4, r1, lsr #3		@ find maximum number on the way size
	clz	r5, r4				@ find bit position of way size increment
	ldr	r7, =0x7fff
	ands	r7, r7, r1, lsr #13		@ extract max number of the index size
__loop2:
	mov	r9, r4				@ create working copy of max way size
__loop3:
	orr	r11, r10, r9, lsl r5	@ factor way and cache number into r11
	orr	r11, r11, r7, lsl r2	@ factor index number into r11
	mcr	p15, 0, r11, c7, c14, 2		@ clean & invalidate by set/way
	subs	r9, r9, #1			@ decrement the way
	bge	__loop3
	subs	r7, r7, #1			@ decrement the index
	bge	__loop2
__skip:
	add	r10, r10, #2			@ increment cache number
	cmp	r3, r10
	bgt	__loop1
__finished:
	mov	r10, #0				@ swith back to cache level 0
	mcr	p15, 2, r10, c0, c0, 0		@ select current cache level in cssr
	dsb
	isb
	mov	pc, lr


/**
 * mmu_init 
 */
#define TTB_RGN_OC_WB	(3 << 3)
#define TTB_IRGN_WB	((1 << 0) | (1 << 6))

/* PTWs cacheable, inner WB not shareable, outer WB not shareable */
#define TTB_FLAGS_UP	TTB_IRGN_WB|TTB_RGN_OC_WB

.equ	PRRR,	0xff0a81a8
.equ	NMRR,	0x40e040e0
.equ	SCTLR,	0x10c53c7d
.equ	TTB,	0xc0004059

__jump_to_resume:
	mov	r13, r0
	ldr	r4, =TTB			@ TTB
	bl	__v7_setup
	b	__enable_mmu

/*
 * Setup common bits before finally enabling the MMU.  Essentially
 * this is just loading the page table pointer and domain access
 * registers.
 *
 *  r0  = cp#15 control register
 *  r1  = machine ID
 *  r2  = atags pointer
 *  r4  = page table pointer
 *  r9  = processor ID
 *  r13 = *virtual* address to jump to upon completion
 */
__enable_mmu:
	orr	r0, r0, #2		@ CR_A
	mov	r5, #0x15
	mcr	p15, 0, r5, c3, c0, 0		@ load domain access register
	mcr	p15, 0, r4, c2, c0, 0		@ load page table pointer
	b	__turn_mmu_on

/*
 * Enable the MMU.  This completely changes the structure of the visible
 * memory space.  You will not be able to trace execution through this.
 * If you have an enquiry about this, *please* check the linux-arm-kernel
 * mailing list archives BEFORE sending another post to the list.
 *
 *  r0  = cp#15 control register
 *  r1  = machine ID
 *  r2  = atags pointer
 *  r9  = processor ID
 *  r13 = *virtual* address to jump to upon completion
 *
 * other registers depend on the function called upon completion
 */
	.align	5
__turn_mmu_on:
	mov	r0, r0
	mcr	p15, 0, r0, c1, c0, 0		@ write control reg
	mrc	p15, 0, r3, c0, c0, 0		@ read id reg
	mov	r3, r3
	mov	r3, r13
	mov	pc, r3

__v7_setup:
	adr	r12, __v7_setup_stack		@ the local stack
	stmia	r12, {r0-r5, r7, r9, r11, lr}
	bl	__v7_flush_dcache_all
	ldmia	r12, {r0-r5, r7, r9, r11, lr}

	mrc	p15, 0, r0, c0, c0, 0		@ read main ID register
	and	r10, r0, #0xff000000		@ ARM?
	teq	r10, #0x41000000
	bne	3f
	and	r5, r0, #0x00f00000		@ variant
	and	r6, r0, #0x0000000f		@ revision
	orr	r6, r6, r5, lsr #20-4		@ combine variant and revision
	ubfx	r0, r0, #4, #12			@ primary part number

	/* Cortex-A8 Errata */
	ldr	r10, =0x00000c08		@ Cortex-A8 primary part number
	teq	r0, r10
	bne	2f
	b	3f

	/* Cortex-A9 Errata */
2:	ldr	r10, =0x00000c09		@ Cortex-A9 primary part number
	teq	r0, r10
	bne	3f

3:	mov	r10, #0
	dsb
	mcr	p15, 0, r10, c8, c7, 0		@ invalidate I + D TLBs
	mcr	p15, 0, r10, c2, c0, 2		@ TTB control register
	orr	r4, r4, #TTB_FLAGS_UP
	mcr	p15, 0, r4, c2, c0, 1		@ load TTB1
	ldr	r5, =PRRR			@ PRRR
	ldr	r6, =NMRR			@ NMRR
	mcr	p15, 0, r5, c10, c2, 0		@ write PRRR
	mcr	p15, 0, r6, c10, c2, 1		@ write NMRR
	ldr	r0, =SCTLR			@ SCTLR
	mov	pc, lr				@ return to head.S:__ret

__v7_setup_stack:
	.space	4 * 11				@ 11 registers
#endif

	.end
