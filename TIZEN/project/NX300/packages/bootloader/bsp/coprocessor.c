#include "typedef.h"
#include "cp15_slib.h"
#include "coprocessor.h"
#include "BoardConfig.h"


// Set MMU First Level Section Translation Table Entry
void MMU_SetL1STTE(u32 uiVaStart, u32 uiVaEnd, u32 uiPaStart, u32 uiAttr)
{
	u32 i;	
	u32 *pTTB=((u32 *)MMU_PAGE_TABLE_BASE)+(uiVaStart>>20);
	// Use 0x1000 => For SFR Region
	u32 EntryNum=(0x1000+(uiVaEnd>>20)-(uiVaStart>>20))%0x1000;

	for(i=0; i<EntryNum; i++)
	{
		(*(pTTB++))=((uiVaStart+(i<<20))|uiAttr);
	}
}

void MMU_Cache_Init(u32 uiEnICache)
{
	int i, j;
	
	CoDisableICache();
	CoDisableDCache();
	CoInvalidateICache();
	// [ Invalidate Entire D-cache ]
	///CoCleanAndInvalidateDCacheVA(0);
	// ARM9 L1 Dcache - NumWays=64, SetsPerWay=8 (offset = 26, 5)
	// C100 L1 Dcache - NumWays=4, SetsPerWay=128 (offset = 30, 6)
	for(i=0;i<4;i++)
		for(j=0;j<128;j++)
			CoCleanAndInvalidateDCacheIndex((i<<30)|(j<<6));
				// If write-back is used, the D-cache should be cleared.
	CoDisableMmu();
	CoInvalidateDTlb();

	CoDisableBranchPrediction();

	//MMU_SetL1STTE(APP_IMAGE_START_ADDR, APP_IMAGE_END_ADDR, APP_IMAGE_START_ADDR, RW_WB);	/* 0x0000_0000~0x0200_0000 */
	//MMU_SetL1STTE(SYS_MEM_START_ADDR, SYS_MEM_END_ADDR, SYS_MEM_START_ADDR, RW_WB);	/* 0x0200_0000~0x0400_0000 */
	//MMU_SetL1STTE(OTHER_NCNB_START_ADDR, OTHER_NCNB_END_ADDR, OTHER_NCNB_START_ADDR, RW_NCNB);	/* 0x2800_0000~0x3A00_0000 */
	//MMU_SetL1STTE(MMU_PAGE_TABLE_BASE, DRAM_END_ADDR, MMU_PAGE_TABLE_BASE, RW_WT);					/* 0x3FF0_0000~0x3FFF_FFFF */

	CoSetTTBase(MMU_PAGE_TABLE_BASE);
	CoSetDomain(0x55555550|(DOMAIN_NO_ACCESS<<2)|(DOMAIN_CLIENT));
	
	CoEnableMmu();
	CoEnableICache();
	CoEnableDCache();
	CoEnableBranchPrediction();

	CoEnableL2Cache();
}

