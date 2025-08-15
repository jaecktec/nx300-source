#ifndef __RVFAPPMAIN_H__
#define __RVFAPPMAIN_H__

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#include "BasicPAL.h"


//SMP related include
#include "SMPType.h"
#include "SMPMain.h"
#include "SMPStartUpUI.h"
#include "SMPDMSUI.h"
#include "SMPHTTPUILib.h"
#include "SMPGenericCommonHelper.h"


//DLNA related include`
#include "Dlna_interface.h"

//DMS related include
#include "DMSAppMain.h"
#include "DMSAppHelper.h"
#include "DMSAppXmlTester.h"

//CDS
#include "UPnPAppCDS.h"
#include "UPnPCDSUtils.h"
#include "UPnPCDSImplManager.h"


//SOAP
#include "SOAPAppGenerator.h"

//HTTP
#include "ServerToHandleFileTransfer.h"

//DEFINES
#define DEFAULT_STREAMING_PORT (7679)                                           //HTTP STRING SERVER PORT

#if defined(_VXWORKS)
#if defined(_USE_TFS4_FILE_SYSTEM_) || (defined(_USE_FMEDIA_FILE_SYSTEM_) && defined( _FILE_SYSTEM_TFS4_))
#define UPNPCONFIGFILEPATH      _T("/b/config/UPnPConfig.xml")
#else
    #define UPNPCONFIGFILEPATH      _T("/ext/sd0/config/UPnPConfig.xml")
#endif
#elif defined(_LINUX)
    #define UPNPCONFIGFILEPATH      _T("/mnt/mmc/config/UPnPConfig.xml")
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * DLNA tiny State Machine
 * 간단한 상태를 파익하기 위해 사용
 */
typedef enum {
        DLNA_TINYSM_READY,
        DLNA_TINYSM_STARTED,
        DLNA_TINYSM_NOBATTERY,
        DLNA_TINYSM_NONETWORK,
} DLNA_TINYSM;
DLNA_TINYSM  gDlna_tiny_statemachine = DLNA_TINYSM_READY;


//declearation
SMPBool RVFAppInitialize(SMPUint* RMSConnectionID, DMSConfig* pConfig);
SMPBool RVFAppStart();
SMPVoid RVFAppTerminate();
SMPVoid RVFAppSemaphoreDestory(void) ;
SMPVoid RVFAppSemaphoreInit(void);

SMP_ERROR_CODE RVFStartDevice();
SMP_ERROR_CODE RVFAppStop();

static SMPVoid RVFCDSActionRequest(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);
static SMPVoid RVFCDSExceptionCallback(SMPExceptionInfo ExepttionResp, SMPInt nConnectionID);

/*	2013.02.19	dw.kwon	파생 모델 처리	*/
bool RVFSetFriendlyName(IN const SMPChar* pPath, IN const SMPChar* pDeviceName);

typedef SMPVoid (*FnHttpConnectionCallback)( IN SMPInt profileId, IN SMPInt ConnectionID );

SMPBool RVFAppInitialize(SMPUint* DMSConnectionID,DMSConfig* pConfig);
SMP_ERROR_CODE StartRVFDevice(pSMPCallback pCallback);
SMPVoid terminateRVF();

SMPBool RVFAppStart();
SMP_ERROR_CODE RVFAppStop();
SMPVoid RVFAppTerminate();

SMPBool RVFAppSendFlashStatusEvent (int nStatus);
SMPBool RVFAppSendAFModeEvent (SMPInt nStatus);

SMPVoid RVFNotifyDeviceRotationEvent (SMPChar* strDirection);


/**
* @brief	This API is called to set the callback to be called when any Get or POST request is recieved at the
* 		Http server. The callback function will receive the profileid and the connectionid for that connection
*/
SMPVoid DMSSetHttpConnectionRequestCallback( FnHttpConnectionCallback pConnectionCallback );

/**
* @brief	This API is used to stop the progress of any ongoing HTTP Get or POST connections
*/
SMPVoid DMSStopHttpTransfer(IN SMPInt profileId, IN SMPInt ConnectionID);

/**
* This API is used to set the Default container values to the DMS.
* This will modify the "DefaultContainer" field of UPnPConfig.xml confguration file.
* The user can enable/disable, audio, video, image containers from the UI.
* These new setting will apply the next DMS browse action.
*
* @return	None
*
* @param [in] nImage : non zero value if image container should be enabled. 0 if image container is disabled.
* @param [in] nAudio  : non zero value if audio container should be enabled. 0 if audio container is disabled.
* @param [in] nVideo  : non zero value  if video container should be enabled. 0 if video container is disabled.
* @remark
* @see SMPInitializeSMP
* @ingroup SMPStartUpUI
*
*/
SMPVoid SMPSetDefaultContainer(SMPInt nImage, SMPInt nAudio, SMPInt nVideo ) ;

SMPInt DMSGetConnectionID();

char* DMSGetItemObjectID(char *fullPathName);

SMPBool RVFAppSendZoomStepEvent( SMPChar* step );

#ifdef __cplusplus
	}
#endif

#endif

