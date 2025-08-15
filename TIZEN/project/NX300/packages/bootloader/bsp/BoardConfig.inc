/*
 *;==============================================================================
 *; Board Configuration Constant  Definition
 *;==============================================================================
 */

/*
 *;
 *; Memory Map Constant
 *;
 */
.equ SRAM_START_ADDR		,0x70200000
.equ SRAM_END_ADDR			,(0x70220000)	@; 128[KB]
.equ DRAM_START_ADDR		,(0xC0000000)

/*
 *@; Memory Region Size
 */
.equ SVC_STACK_SIZE			,(16*1024)	@; 16[KB]
@;.equ IRQ_STACK_SIZE		,(16*1024)	@; 16[KB]
@;.equ FIQ_STACK_SIZE		,(1*1024)	@; 1[KB]
@;.equ ABORT_STACK_SIZE		,(1*1024)	@; 1[KB]
@;.equ UNDEF_STACK_SIZE		,(1*1024)	@; 1[KB]
@;.equ USER_STACK_SIZE		,(1*1024)	@; 1[KB]

.ifdef MMU_PAGE_MAPPING
.equ MMU_PAGE_TABLE_SIZE	,(4*1024*1024+16*1024)	@; 4[MB] + 16[KB] <=> For 4[KB] Page Unit Mapping
.else
.equ MMU_PAGE_TABLE_SIZE	,(16*1024)		@; 16[KB] <=> For 1[MB] Section Unit Mapping
.endif
	

/*
 *@; Memory Region Address
 */
.equ SVC_STACK_BASE			,(0x70220000-4)
@;.equ SVC_STACK_BASE		,(SRAM_END_ADDR)
@;.equ SVC_STACK_BASE		,(SRAM_END_ADDR - MMU_PAGE_TABLE_SIZE)
.equ IRQ_STACK_BASE		,(SVC_STACK_BASE -SVC_STACK_SIZE)
@;.equ FIQ_STACK_BASE		,(IRQ_STACK_BASE -IRQ_STACK_SIZE)
@;.equ ABORT_STACK_BASE	    ,(FIQ_STACK_BASE -FIQ_STACK_SIZE)
@;.equ UNDEF_STACK_BASE		,(ABORT_STACK_BASE -ABORT_STACK_SIZE)
@;.equ SYS_STACK_BASE		,(UNDEF_STACK_BASE -UNDEF_STACK_SIZE)

.equ STACK_START_ADDR		,(SVC_STACK_BASE)
@;.equ STACK_END_ADDR		,(SYS_STACK_BASE - SYS_STACK_BASE)
.equ STACK_END_ADDR			,(STACK_START_ADDR - SVC_STACK_SIZE)

@;.equ HEAP_END_ADDR			,(STACK_END_ADDR - 4)
@;.equ HEAP_START_ADDR		,((|Image$$ZI$$Limit|+ 0x7)&0x7)

/*
 *@; CPSR Bit Field Definition
 */
.equ USER_MODE			 	,0x10
.equ FIQ_MODE		 		,0x11
.equ IRQ_MODE				,0x12
.equ SVC_MODE				,0x13
.equ MONITOR_MOD			,0x16
.equ ABORT_MODE				,0x17
.equ UNDEF_MODE				,0x1B
.equ SYS_MODE				,0x1F

.equ MODE_BITS				,0x1F
.equ IRQ_BIT				,(1<<7)
.equ FIQ_BIT				,(1<<6)


.equ UCOS_BOOT_ADDRESS		,(DRAM_START_ADDR)

.equ UBOOT_ADDRESS			,(DRAM_START_ADDR + 0x4800000)
.equ UIMAGE_ADDRESS			,(DRAM_START_ADDR + 0x0007FC0)


/*
 *;---------------------------------------------------
 *; RTC Control Registers
 *;---------------------------------------------------
 */
.equ RTC_BASE				,0x30140000
.equ RMU_BASE				,0x30110000

.equ RTC_CTRL				,(RTC_BASE+0x00)
.equ RTC_AYEAR				,(RTC_BASE+0x20)
.equ RTC_AMON				,(RTC_BASE+0x1C)
.equ RTC_AWEEK				,(RTC_BASE+0x18)
.equ RTC_ADATE				,(RTC_BASE+0x14)
.equ RTC_INTCLR				,(RTC_BASE+0x4C)

.equ PCU_CTRL				,(RMU_BASE+0x100)
.equ PCU_STATE				,(RMU_BASE+0x104)
.equ PCU_LATCH				,(RMU_BASE+0x108)

.equ PD_YEAR				,0x5555
.equ PD_MON					,0xA
.equ PD_DATE				,0x35
.equ PD_WEEK				,0x7

/*
 *;---------------------------------------------------
 *; Vectored Interrupt Controller(VIC) Control Registers
 *;---------------------------------------------------
 */
.equ VIC0_ADDRESS			,0x70090000
@;---------------------------------------------------
