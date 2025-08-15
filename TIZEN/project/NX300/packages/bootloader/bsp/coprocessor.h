#ifndef __COPROCESSOR_H__
#define __COPROCESSOR_H__

// 1's-Level Translation Table Descriptor Type Definition
#define DT_PAGE			(0<<4|0<<2|1)	/* Page Table, bit[4]=bit[2]=0(SBZ=Should Be Zero)*/
#define DT_SECTION		(0<<4|2)			/* Section Table, XN(eXecute Never)=0 */
#define DT_SUPER_SECT	(1<<18|0<<4|2)	/* Super Section, XN(eXecute Never)=0 */

// D-Cache Type Definition
// ARM Core D-Cache => Write Back Cache with Selectable Write-Through Behavior
// Thus, 'C' and 'B' bit is interpreted as below(When TEX[2:0]=000 in ARMv7)
#define NCNB			(0x0<<2)	/* Uncached <=> Unbuffered(ARMv7 : Strongly-Ordered)*/
#define NCB			(0x1<<2)	/* Uncached <=> Buffered(ARMv7 : Shareable Device) */
#define WT			(0x2<<2)	/* Write-Through Cached <=> Buffered(ARMv7 : Outer and Inner WT, No Write-Allocate) */
#define WB			(0x3<<2)	/* Write-Back Cached <=> Buffered(ARMv7 : Outer and Inner WB, No Write-Allocate) */

// Access Permission Bits Definition(When AP[2]=0 in ARMv7)
#define ALL_NO_ACCESS	(0<<10)	/* Previleged:No, User:No */
#define KERNEL_RO		(1<<10)	/* Previleged:RW, User:No */
#define USER_RO			(2<<10)	/* Previleged:RW, User:RO */
#define USER_RW			(3<<10)	/* Previleged:RW, User:RW */

// Domain Access Values Definition
#define DOMAIN_NO_ACCESS	(0)	/* Any access generate Domain Falut */
#define DOMAIN_CLIENT		(1)	/* Check AP(Access Permission) bits */
#define DOMAIN_RESERVED	(2)	
#define DOMAIN_MANAGER	(3)	/* No Check, No Falut */

// Domain Number Definition
#define DOMAIN0			(0x0<<5)
#define DOMAIN1			(0x0<<5)

// 1's-Level Translation Table Bit Field Definition
#define RW_WB			(USER_RW|DOMAIN0|WB|DT_SECTION)
#define RW_WT			(USER_RW|DOMAIN0|WT|DT_SECTION)
#define RW_NCB			(USER_RW|DOMAIN0|NCB|DT_SECTION)
#define RW_NCNB			(USER_RW|DOMAIN0|NCNB|DT_SECTION)
#define RW_NO_ACCESS	(USER_RW|DOMAIN1|NCNB|DT_SECTION)

void MMU_SetL1STTE(u32 uiVaStart, u32 uiVaEnd, u32 uiPaStart, u32 uiAttr);
void MMU_Cache_Init(u32 uiEnICache);

#endif
