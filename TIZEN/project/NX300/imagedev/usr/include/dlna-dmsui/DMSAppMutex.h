
#ifndef _DMSAppMutex_H_
#define _DMSAppMutex_H_


#include "SMPDataTypeUI.h"
#include "DMSAppString.h"

typedef enum{
	SMP_DMS_MUTEX_FAIL = 0,
	SMP_DMS_MUTEX_SUCCESS
	}DMSMutexErrorCode;

class DMSAppMutex
{

public:
	 /* Mutex */
	HSMPMutex 	CreatingMutex(DMSAppString *szMutexName);
	HSMPMutex 	CreatingMutex1(DMSAppString *szMutexName);

	SMPBool		DeletingMutex(HSMPMutex hMutex);
	SMPBool		DeletingMutex1(HSMPMutex hMutex);

	SMPBool		AcquiringMutex(HSMPMutex hMutex);
	SMPBool		AcquiringMutex1(HSMPMutex hMutex);

	SMPBool		ReleasingMutex(HSMPMutex hMutex);
	SMPBool		ReleasingMutex1(HSMPMutex hMutex);

	static DMSAppMutex* GetInstance();

	static SMPVoid DestroyInstance();


	~DMSAppMutex() ;

private:
	DMSAppMutex() ;

	static DMSAppMutex* m_pDMSAppMutex ;
// edward 2012.08.07 code fix for porting from D3 to linux
#if defined(_LINUX)
	pthread_mutexattr_t stMutexAttr;
#endif	// _VXWORKS : _LINUX
} ;

#endif /* _DMSAppMutex_H_ */
