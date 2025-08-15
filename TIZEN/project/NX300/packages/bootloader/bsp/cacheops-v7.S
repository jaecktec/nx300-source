/*
 *;  $Copyright (c) 2008, ARM Ltd. All rights reserved.
 *;  -------------------------------------------------------
 *;  File:     cacheops-v7.s
 *;  $;
 *;  Architecture specific cache operations
 */

    .global clear_caches
    .global clean_dcache
    .global clean_invalidate_dcache
        
.macro DO_CACHE_OP crm
        
    @; Must iterate over the caches in order to synthesize a complete clean
    @; of data/unified cache
    MRC     p15, 1, r0, c0, c0, 1      @; read clidr
    ANDS    r3, r0, #0x7000000         @; extract loc from clidr
    MOV     r3, r3, lsr #23            @; left align loc bit field
    BEQ     5f			               @; if loc is 0, then no need to clean
    MOV     r10, #0                    @; start clean at cache level 0 (in r10)
1:	@$label.loop1
    ADD     r2, r10, r10, lsr #1       @; work out 3x current cache level
    MOV     r12, r0, lsr r2            @; extract cache type bits from clidr
    AND     r12, r12, #7               @; mask of the bits for current cache only
    CMP     r12, #2                    @; see what cache we have at this level
    BLT     4f                         @; skip if no cache, or just i-cache
    MCR     p15, 2, r10, c0, c0, 0     @; select current cache level in cssr
    ISB
    MRC     p15, 1, r12, c0, c0, 0     @; read the new csidr
    AND     r2, r12, #7                @; extract the length of the cache lines
    ADD     r2, r2, #4                 @; add 4 (line length offset)
    LDR     r6, =0x3ff
    ANDS    r6, r6, r12, lsr #3        @; find maximum number on the way size
    CLZ     r5, r6                     @; find bit position of way size increment
    LDR     r7, =0x7fff
    ANDS    r7, r7, r12, lsr #13       @; extract max number of the index size
2:	@$label.loop2
    MOV     r8, r6                     @; create working copy of max way size
3:	@$label.loop3
    LSL     r8, r5
    ORR     r11, r10, r8               @; factor way and cache number into r11
    LSL     r7, r2
    ORR     r11, r11, r7               @; factor index number into r11
    MCR     p15, 0, r11, c7, \crm, 2   @; invalidate/clean/both by set/way
    SUBS    r8, r8, #1                 @; decrement the way
    BGE     3b
    SUBS    r7, r7, #1                 @; decrement the index
    BGE     2b
4:	@$label.skip
    ADD     r10, r10, #2               @; increment cache number
    CMP     r3, r10
    BGT     1b
5:	@$label.finished
    MOV     r10, #0
    MCR     p15, 0, r10, c7, c10, 4    @; drain write buffer 

    MCR     p15, 0, r10, c8, c7, 0     @; invalidate I + D TLBs
    MCR     p15, 0, r10, c2, c0, 2     @; TTB control register

.endm    
        
clear_caches:
    MOV     r0, #0
    MCR     p15, 0, r0, c7, c5, 0     @; invalidate I cache
@i   do_cache_op c6      
	DO_CACHE_OP c6
    BX      lr

clean_dcache:
    STMFD    sp!, {r0-r12}
@c   do_cache_op c10
	DO_CACHE_OP c10
    LDMFD    sp!, {r0-r12}
    BX       lr
                
clean_invalidate_dcache:
    STMFD    sp!, {r0-r12}
@ci  do_cache_op c14     
	DO_CACHE_OP c14
    LDMFD    sp!, {r0-r12}
    BX       lr
