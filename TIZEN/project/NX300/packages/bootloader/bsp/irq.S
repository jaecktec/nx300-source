
/*
 *;------------------------------------------------------------------------------
 *;      IRQ Assembly code
 *;------------------------------------------------------------------------------
 */

	.include "BoardConfig.inc"
	.text
	.code 32

	.global EnableIRQ
	.global DisableIRQ

EnableIRQ:
	MRS		r0, CPSR
	BIC		r0, r0, #(1<<7)
	MSR		CPSR_c, r0		
	MOV		r0, r0
	MOV		r0, r0
	MOV		r0, r0
	MOV		pc, lr	

	
DisableIRQ:
	MRS	r0, CPSR
	ORR	r0, r0, #(1<<7)
	MSR	CPSR_c, r0		
	MOV	r0, r0
	MOV	r0, r0
	MOV	r0, r0
	MOV	pc, lr	

IRQ_ISR:
	MSR	CPSR_c, #(0xC0 | 0x12)
	STMFD	SP!, {R1-R3}
	MOV	R1, SP
	ADD	SP, SP,#12
	SUB	R2, LR,#4
	MRS	R3, SPSR
	MSR	CPSR_c, #(0xC0 | 0x13)

	STMFD	SP!, {R2}
	STMFD	SP!, {LR}
	STMFD	SP!, {R4-R12}

	LDMFD	R1!, {R4-R6}
	STMFD	SP!, {R4-R6}
	STMFD	SP!, {R0}
	STMFD	SP!, {R3}

	@;LDR	R0, =IntNesting
	@;LDRB	R1, [R0]
	@;ADD	R1, R1,#1
	@;STRB	R1, [R0]

	@;CMP	R1, #1 
	@;BNE	IRQ_ISR_1

	@;LDR	R4, =OSTCBCur
	@;LDR	R5, [R4]
	@;STR	SP, [R5]

@;IRQ_ISR_1
	MSR	CPSR_c, #(0x80 | 0x12)

	LDR	R0, =IRQ_ISR_Handler
	MOV	LR, PC
	BX	R0

	MSR	CPSR_c, #(0xC0 | 0x13)

	@;LDR	R0, =OSIntExit
	@;MOV	LR, PC
	@;BX	R0

	LDMFD	SP!, {R4}
	MSR	SPSR_cxsf, R4
	LDMFD	SP!, {R0-R12,LR,PC}^

	.end
