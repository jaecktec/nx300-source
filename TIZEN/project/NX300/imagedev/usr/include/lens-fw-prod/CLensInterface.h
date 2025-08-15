


#ifndef __LENS_INTERFACE_H__
#define __LENS_INTERFACE_H__

#include <diosal/PlatDataTypes.h>
#include <capture-fw-plat/Callback.h>
#include "LensServiceCallbackId.h"
#include "LensDataTable.h" 
#include "LensCodeSet.h"


class CLensInterface
{

public:
	static CLensInterface* GetInstance(void);

public:
	static int	RegisterCallback(unsigned long lId, ICallback *pClient);
	static void SetUICallbackFunc(void *cb);
	static void SetFocusLimitProperty(void);


	typedef enum
	{
		eIRIS_IDLE =0 ,
		eIRIS_WAIT_COMP
	}eIRIS;
	typedef enum
	{
		eLens_DET = 0,
		eLens_RB,
		eLens_CLK,
		eLens_DIN,
		eLens_DOUT,
		eLens_3VON,
		eLens_5VON,
		eLens_SYNC_EN1,
		eLens_SYNC_EN2
	}eLensPinNum;
	
	typedef struct{
		ULONG ulTx;
		ULONG ulTotalTx;
		ULONG ulRx;
		ULONG ulTotalRx; 
		ULONG ulEvent;
	}CommDebugInfo;
	
	static BYTE GetIrisStatus(void);


	static unsigned char CheckOISProperty(void);


	static void AFFocusPositionUpdateToUI(void);

	static void StartPolling(void);

	static void StopPolling(void);

	static INT DoThreeDimDrive(bool bThreeDimDrive, bool bThreeDimForce = false);
	static BYTE GetThreeDimPosition (void);
	static BYTE GetThreeDimPositionByBL(void);
	static BYTE	GetSyncStatus(void);
	static INT DriveThreeDimButterFly(void);
	static INT DriveThreeDimLOpen(void);
	static INT DriveThreeDimROpen(void);
	static INT DriveThreeDimBothOpen(void);
	static INT DriveThreeDimBothClose(void);
	static void SetOISType(int iOisType);
	static void SetThreeDimSingleShotMode(bool bThreeDimSingleShot);
	static bool GetThreeDimSwitchMode(void);
	static bool GetThreeDimStatus(void);
	static INT IsModuleReady(void);
	static void SetMovieState(bool mState);


/*LensAdjustment*/
	static void OISHaltTestSet(void);
	static void WidezoomSet(void);
	static void TelezoomSet(void);	
	static void MRSensorSetting(void);
	static void GetCommDebugInfo(CommDebugInfo *Info);
	static void SaveLog(bool SD);
	static void LensPinDataGet(unsigned long* pData, eLensPinNum PinNum);
	static void WriteColorAdjustData(BYTE *pData, UINT32 ulLength);
    static void GetWideZoomADC(WORD *wData);
    static void GetTeleZoomADC(WORD *wData);
    static void GetCurRealADC(WORD *wData);
    static void WriteAFINFData(WORD *wDataArray, INT iNum);

	
private:
	static CLensInterface* m_pInstance;

private:
	CLensInterface();
	
};







#endif

