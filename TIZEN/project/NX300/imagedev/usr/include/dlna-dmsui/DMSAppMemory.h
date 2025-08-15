#ifndef DMS_APP_MEM_H
#define DMS_APP_MEM_H

#include "SMPDataTypeUI.h"


class DMSAppMem
{

public:
	void* DMSAppMemAllocMA(SMPUint32 size);

    void DMSAppMemFree(void *ptr);

	void* DMSAppMemCallocMA(SMPUint32 count , SMPUint32 size);

	void* DMSAppMemReallocMA(void *p , SMPUint32 size);

	void* DMSAppMemSet(void *p, SMPInt value, SMPUint32 size);

	void* DMSAppMemCpy(void *p1, const void *p2, SMPUint32 size);

	void* DMSAppMemmove(void* pDest, const void* pSrc, SMPSize length);

	static DMSAppMem* GetInstance() ;

	~DMSAppMem() ;

	static SMPVoid DestroyInstance();

private:

	DMSAppMem() ;

	static DMSAppMem* m_pDMSAppMem ;
};

#endif 

