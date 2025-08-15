#ifndef __CP15_SLIB_H__
#define __CP15_SLIB_H__

#ifdef __cplusplus
extern "C" {
#endif

void CoEnableIrq(void);
void CoEnableFiq(void);
void CoDisableIrq(void);
void CoDisableFiq(void);
u32  CoSetIF(void); // The return value is the current CPSR
void CoWrIF(u32 cpsr);
void CoClrIF(void);

void CoSetProcessId(u32 uId);
void CoStartMmuAndDCache(void);
void CoStopMmuAndDCache(void);
void CoStartICacheOnly(void);
void CoStartICache(void);
void CoStartL2Cache(void);

void CoEnableVectoredInt(void);
void CoDisableVectoredInt(void);

void CoEnableAlignFault(void);
void CoDisableAlignFault(void);
void CoEnableUnalignedAccess(void);
void CoDisableUnalignedAccess(void);

void CoSetFastBusMode(void); // ARM920 Only, FCLK=BCLK
void CoSetAsyncBusMode(void); // ARM920 Only, FCLK!=BCLK

void CoEnableICache(void);
void CoEnableDCache(void);
void CoDisableDCache(void);
void CoDisableICache(void);

void CoEnableVfp(void);
void CoEnableNeon(void);

void CoEnableBranchPrediction(void);
void CoDisableBranchPrediction(void);
void CoInvalidateICache(void);
void CoPrefetchICacheLineVA(u32 va);
void CoInvalidateDCache(void);
void CoInvalidateDCacheVA(u32 va);
void CoInvalidateDCacheIndex(u32 index);
void CoCleanDCacheVA(u32 va);
void CoCleanDCacheIndex(u32 index);
void CoDataSyncBarrier(void);
void CoCleanAndInvalidateDCacheVA(u32 va);
void CoCleanAndInvalidateDCacheIndex(u32 index);
void CoInvalidateDCacheForV7(void);
void CoWaitForInterrupt(void); // Valid for ARMv5
void CoSetDCacheLockdownBase(u32 base);
void CoSetICacheLockdownBase(u32 base);
void CoSetDTlbLockdown(u32 baseVictim);
void CoSetITlbLockdown(u32 baseVictim);

void CoEnableMmu(void);
void CoDisableMmu(void);
void CoSetTTBase(u32 base);
void CoSelTTBReg0(void);
void CoSetDomain(u32 domain);
void CoInvalidateITlb(void);
void CoInvalidateITlbVA(u32 va);
void CoInvalidateDTlb(void);
void CoInvalidateDTlbVA(u32 va);
void CoInvalidateBothTlbs(void);

void CoStartMmu(void); ///

void CoEnableL2Cache(void);
void CoSetL2CacheAuxCrtlReg(u32 uRegValue);
void CoSetL2CacheLines(u32 uNumOfLinesTransferred); // 1 line = 64 bytes
void CoCopyToL2Cache(u32 uAddr, u32 uWayNum, u32 uNumOfLines);
void CoCopyFromL2Cache(u32 uAddr, u32 uWayNum, u32 uNumOfLines);
void CoStopPLE(void);
void CoNonSecureAccCtrl(void);
//void CoGetCacheSizeID(u32& uSizeId);
//void CoGetPAreg(u32& uReg);
//void CoGetNormalMemRemapReg(u32& uReg);
void CoLockL2Cache(u32 uWayNum);
void CoUnLockL2Cache(u32 uWayNum);
void CoSetExceptonVectoerBase(u32 uBaseAddr);

#ifdef __cplusplus
}
#endif

#endif
