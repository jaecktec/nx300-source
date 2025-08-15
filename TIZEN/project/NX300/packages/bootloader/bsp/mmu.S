; $Copyright (c) 2008, ARM Ltd. All rights reserved.
; -------------------------------------------------------
; File:     mmu.s
; $;
; MMU Page Tables Entries


    EXPORT MMU_PageTable

    AREA PageTable_data, DATA, READONLY, ALIGN=14 
    
    ; ALIGN=14 implies 2^14 byte (16kb) boundary alignment
    ; This is required since the only bits [31:14] of the Translation Table Base Register 
    ; (CP15 register 2), which holds the physical address of the base of the first-level table, 
    ; are significant. Bits [13:0] Should Be Zero.
    
MMU_PageTable
    GBLA    count16


; Definitions for section descriptors

S_NGLOBAL          EQU  (1 << 17)
S_SHARED           EQU  (1 << 16)
S_APX              EQU  (1 << 15)
S_TEX1             EQU  (1 << 12)
S_AP0              EQU  (1 << 10)
S_AP1              EQU  (1 << 11)
S_PARITY           EQU  (1 << 9)
S_XN               EQU  (1 << 4)
S_CACHE            EQU  (1 << 3)
S_BUFFER           EQU  (1 << 2)

IS_A_SECTION       EQU  (1 << 1)

S_NORMAL                  EQU  (S_TEX1 | S_CACHE | S_BUFFER | S_AP0 | S_AP1 | IS_A_SECTION)
S_SHARED_NORMAL           EQU  (S_NORMAL | S_SHARED)
S_SHARED_DEVICE           EQU  (S_BUFFER | S_SHARED | S_AP0 | S_AP1 | IS_A_SECTION | S_XN)
S_SHARED_STRONGLY_ORDERED EQU  (S_SHARED | S_AP0 | S_AP1 | IS_A_SECTION)
S_NO_ACCESS               EQU  (IS_A_SECTION)

; Definitions for page descriptors

P_NGLOBAL          EQU  (1 << 11)
P_SHARED           EQU  (1 << 10)
P_APX              EQU  (1 << 9)
P_TEX1             EQU  (1 << 6)
P_AP1              EQU  (1 << 5)
P_AP0              EQU  (1 << 4)
P_CACHE            EQU  (1 << 3)
P_BUFFER           EQU  (1 << 2)
IS_A_PAGE          EQU  (1 << 1)
P_XN               EQU  (1 << 0)

IS_A_PAGETABLE     EQU  (1 << 0)

P_NORMAL                  EQU (P_TEX1 | P_CACHE | P_BUFFER | IS_A_PAGE | P_AP0 | P_AP1)
P_SHARED_NORMAL           EQU (P_NORMAL | P_SHARED)
P_SHARED_STRONGLY_ORDERED EQU (P_SHARED | P_AP0 | P_AP1 | IS_A_PAGE)

                
  IF :DEF:WITH_LINUX_SMP
  ; Memory configuration for an AMP system where an SMP subsystem controlled 
  ; by this u-kernel communicates via a shared channel with a primary OS 
  ; which dispatches jobs for concurrent processing. 
  ; See documentation for further details.

count16 SETA    0
    WHILE   count16 < 0x7F      ; (virtual 0-127MB , physical 128-255MB) Shared Memory
        DCD ((128+count16) << 20) | S_SHARED_NORMAL
count16 SETA    count16 + 1
    WEND

    WHILE   count16 < 0x80      ; (virtual 127-128MB, physical 255-256MB) Strongly Ordered
        DCD ((128+count16) << 20) | S_SHARED_STRONGLY_ORDERED
count16 SETA    count16 + 1
    WEND

                                ; WHILE   count16 < 0xFF ;0x81
    WHILE   count16 < 0xFE      ; Aliased so that we have same physical & virtual addresses
        DCD ((count16) << 20) | S_SHARED_NORMAL
count16 SETA    count16 + 1
    WEND
        
    WHILE   count16 < 0x100     ; Shared buffer from 0xFE...
                                ; DCD ((count16-128) << 20) | S_SHARED_STRONGLY_ORDERED 
        DCD ((count16-128) << 20) | S_SHARED_NORMAL
count16 SETA    count16 + 1
    WEND

    WHILE   count16 < 0x1000    ; rest of memory is Device
        DCD (count16 << 20) | S_SHARED_DEVICE
count16 SETA    count16 + 1
    WEND

  ELIF :DEF: CORTEX_A9_TC       ; A9 TESTCHIP MEMORY MAP
        
count16 SETA    0
    WHILE   count16 < 0x1       ; 0-256MB Shared Memory (not accessed)
        DCD (count16 << 20) | S_NO_ACCESS
count16 SETA    count16 + 1         
    WEND

    WHILE   count16 < 0x400     ; External Peripherals (not accessed)
        DCD (count16 << 20) | S_NO_ACCESS
count16 SETA    count16 + 1         
    WEND

    WHILE   count16 < 0x4bf     ; SMC  memory, but leaving flag area (and TZ) uncached
        DCD (count16 << 20) | S_SHARED_NORMAL
count16 SETA    count16 + 1         
    WEND

    WHILE   count16 < 0x600     ; SMC device area
        DCD (count16 << 20) | S_SHARED_DEVICE
count16 SETA    count16 + 1         
    WEND

    WHILE   count16 < 0x1000    ; rest of memory is No Access
        DCD (count16 << 20) | S_NO_ACCESS
count16 SETA    count16 + 1         
    WEND

   ELSE                         ; VANILLA MPCORE

count16 SETA    0       
    WHILE   count16 < 0xFF      ; 0-255MB Shared Memory
        DCD (count16 << 20) | S_SHARED_NORMAL
count16 SETA    count16 + 1         
    WEND

    WHILE   count16 < 0x100     ; 255-256MB Strongly Ordered
        DCD (count16 << 20) | S_SHARED_STRONGLY_ORDERED
count16 SETA    count16 + 1         
    WEND

    WHILE   count16 < 0x200      ; Device area
        DCD (count16 << 20) | S_SHARED_DEVICE
count16 SETA    count16 + 1         
    WEND

    WHILE   count16 < 0x1000     ; rest of memory is No Access
        DCD (count16 << 20) | S_NO_ACCESS
count16 SETA    count16 + 1         
    WEND

  ENDIF


    AREA PageTable_code, CODE, READONLY
    CODE32
    
    EXPORT mmu_set_section
    
mmu_set_section ; (r0 = section, r1 = attr)
    LDR    r2, =MMU_PageTable
    ORR    r1, r1, r0, LSL #20 ; prepare new page table entry;
                               ; the shift inherently ensures that the
                               ; section is within 4Gb address space
    ADD    r2, r2, r0, LSL #2  ; work out destination address
    STR    r1, [r2]
    
    MCR     p15, 0, r1, c7, c10, 4 ; Data Synchronization Barrier (DSB)
    
    ; All explicit memory accesses before DSB must be completed
    ; All cache, TLB and branch predictor maintenance operations must be completed
    ; No other instruction can start
    
    BX     lr
    
    END

