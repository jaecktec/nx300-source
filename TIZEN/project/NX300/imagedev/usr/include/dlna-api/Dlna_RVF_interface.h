
#ifndef __DLNA_RVF_INTERFACE_H__
#define __DLNA_RVF_INTERFACE_H__

#include "Dlna_RVF_Features.h"

#define IN
#define OUT
#define	MAX_DEVICE_MACADDR_LENGTH 18
#define	MAX_DMS_NUM	20
#define	MAX_DMR_NUM	20

// 2012.10.15 edward modify device name length 50 to 20
#define	MAX_DEVICE_NAME_LENGTH	50
#define	MAX_DEVICE_UDN_LENGTH	256
#define	MAX_FILE_PATH_LENGTH		1024

// Support for only one device.
#define SUPPORT_ONE_RVF


//--------------------------------------------------------------------
// for RVF APis
//--------------------------------------------------------------------
/*
 * System 으로부터 DLNA에 전달하는 이벤트
 * DlnaRVFEvent ()의 파라미터로 사용됨
 */
typedef enum {
        SYSEVT_CAMERA_SEARCHING_CANCEL,                                                                         // 취소함  두번째 아규먼트는 사용안함
        SYSEVT_CAMERA_MPEG_STARTED,                                                                                 // MPEG  쪽 패스가 생겨  이미지 DlanRVFStreamBufferReady 가 호출되기 시작함
        SYSEVT_CAMERA_MPEG_STOPED,                                                                                  // MPEG 패스가 닫김 DlanRVFStreamBufferReady 가 호출되지 않음
        SYSEVT_CAMERA_AFFINISHED,                                                                                       //Auto Focus 가 설정완료됨
        SYSEVT_CAMERA_AFRELEASEFINISHED,                                                                          //AF가 풀림 완료됨
        SYSEVT_CAMERA_SHOTFINIHED,                                                                                    // 카메라의 촬영이 끝남               2nd Argument  0 :  success, 1: No Space, 2: unknown error!
        SYSEVT_CAMERA_ROTATE,							// 두번째 아규먼트는 회전 방향
        SYSEVT_CAMERA_NETWORK,							// 두번째 아규먼트는  bool true/false
        SYSEVT_CAMERA_NOBATTERY	,						// 두번째 아규먼트는  없음
        SYSEVT_CAMERA_ZOOM_STOP,                                                                                      // 카메라 줌이 완료됨
        SYSEVT_CAMERA_FLASH_REMOVEABLE,   				// 카메라에 플랙시 장착 on/off
        SYSEVT_CAMERA_SHOT_FAIL,   						// Shot
        SYSEVT_CAMERA_SETQUALITY,
        SYSEVT_CAMERA_SETFLASH,
        SYSEVT_CAMERA_SETTOUCHAF,
        SYSEVT_CAMERA_TOUCHAFFINISHED,
        SYSEVT_CAMERA_AF_MODE_CHANGED,
        SYSEVT_CAMERA_ZOOM_START,
        SYSEVT_CAMERA_NOTIFY_ZOOM_STEP,
} SMP_RVF_SYSTEM_EVENT;


/*
 * 카메라로부터 촬영정보를 가져오기위한 구조체
 * WB850 시나리오에서  사용여부 확인 필요
 * SH100 의 경우 카메라로부터 정보를 가지고 오는 기능을 사용하지 않음
 * 스마트폰에서 기본값으로 설정되어 있음-카메라에서 값을 변경했을 경우 일치시키는 기능은 없음 (2011.12.07)
 */
typedef struct {
	bool bflash_set;								//플래시 설정 정보 - 0:발광금지, 1: 자동 발광, 2: 강제 발광
	int nTimer_time;								//타이머 설정 정보 - 0:off , 1: 2초, 2:10초
	int nPhotosize_width;							//사진해상도 width   ex)4320
	int nPhotosize_height;							//사진해상도 height  ex) 3240
	int nZoom_level;								//카메라  zoom level  0~9
} SMP_RVF_CAMERA_INFO;



/*
  * GPS정보를 전달하기 위한 자료구조
  */
typedef struct {
        bool isNorthInfo;                        // N value true :  남북 좌표값, false : 동서 좌표값
        char nDegree;                           // 도
        char nMinute;                            // 분
        char nSecond;                           //초

} SMP_RVF_GPS_INFO;

/*
  * Resolution 정보를 전달하기 위한 자료구조
  */
 typedef struct structResultion{
        int nWidth;
        int nHeight;
}  STRUCTRESOLUTION;


/*
  *  RVF 시작시 기본 값 설정용
  */
typedef struct {
        //Zoom Info
        int nMinZoomLevel ;                     //Zoom 최소값
        int nMaxZoomLevel ;                     //Zoom 최대값
        int nDefZoomLevel;                      // 기본 Zoom 값

    #if 0
		//Flash Status
		int nCurFlashStatus;					// Flash Status [0 : off] [1 : auto]  [2 : detached]
    #endif
        //해상도
        STRUCTRESOLUTION resolution [2]; //지원 해상도 일단 2개로 고정 . 나중에 변경해야 것이요 ... :2012-03-05 :안은석

} SMP_RVF_SYS_PARAM;


/*
 * control functions for MPEG
 * this is used as a params of func_livestream ()
 */
typedef enum {
        MPEG_OPEN,
        MPEG_START,
        MPEG_STOP,
        MPEG_CLOSE,
        MPEG_ACTION_ERR,
}MPEG_ACTION;



/*
  * 카메라 정보 가지고 오기
  */
typedef enum {
        CAMERACONF_SHOTLEFT,                                                                    //더 찍을수 있는 사진 개수
        CAMERACONF_ROTATION,                                                                    // 카메라의 방향 상태
        CAMERACONF_FLASHSTATUS,
    #if defined( SUPPORT_RVF_SMART_AUTO_FLASH )
        CAMERACONF_SYSTEM_FLASHSTATUS,
    #endif
    #if defined(SUPPORT_RVF_TOUCH_AF)
        CAMERACONF_AF_MODE,
    #endif
        CAMERACONF_ZOOM_STEP,
} CAMERA_CONF;



typedef int (*pSMP_RVF_MpegControlfn)    (void);
typedef int (*pSMP_RVF_SetControlfn)    (int IN arg);
typedef int (*pSMP_RVF_ShotGPSfn)    (SMP_RVF_GPS_INFO IN north, SMP_RVF_GPS_INFO IN east);
typedef int (*pSMP_RVF_GetControlfn)    (void** OUT arg2);
typedef int (*pSMP_RVF_GetConfControlfn)    (CAMERA_CONF IN arg1, void** OUT arg2);
typedef int (*pSMP_RVF_ReqControlfn)    (char* IN arg);
typedef int (*pSMP_RVF_ReqControl2Argfn)  (int IN arg1, int IN arg2);

/*
 * DlnaRVFSet_Control_Function 첫번째 파라미터로 사용되는 구조체
 * 제어함수의 function pointer를 포함함
 */
typedef struct {
	pSMP_RVF_GetConfControlfn   func_get_camera_conf;		  //카메라 정보 가저오기 arg1:RVF_CONTROL_GET_CAMERA_INFO, arg2 = 해당 값
	                                                                                                    // ex.  - arg1:CAMERACONF_SHOTLEFT, arg2:"234"
	pSMP_RVF_SetControlfn   func_set_flash_conf;                                 // 플래시 모드를 설정함.
	pSMP_RVF_SetControlfn   func_set_timer_conf;                                 //타이머를 설정함
	pSMP_RVF_SetControlfn   func_set_photosize_conf;                           // 사진 해상도를 설정함
	pSMP_RVF_SetControlfn   func_set_zoom_conf;                                // Zoom 을 수행함. 결과는 별도로 받지 않음
	pSMP_RVF_SetControlfn   func_start_af;                                           // Multi AF를 시작함  결과는 이벤트로 알려줌
	pSMP_RVF_ShotGPSfn      func_shutter;                                            // 쵤영 시작  - 결과는 이벤트로 전달받음
	pSMP_RVF_GetControlfn   func_get_last_photoname;                         // 마지막 촬영한 사진의 이름을 얻어오는 함수
	pSMP_RVF_ReqControlfn   func_req_sn_info;                                      // 마지막 촬영한 사진의 스크린네일 정보를 요청하는 함수
	pSMP_RVF_SetControlfn   func_set_stream_quality;                                      // 마지막 촬영한 사진의 스크린네일 정보를 요청하는 함수
#if defined(SUPPORT_RVF_TOUCH_AF)
    pSMP_RVF_SetControlfn   func_set_touchAFOption;
	pSMP_RVF_ReqControl2Argfn func_req_touchAF;                                 // App에서 보낸 Touch AF 좌표를 카메라로 전달하여 AF 결과 값을 받음
#endif
    pSMP_RVF_SetControlfn     func_start_zoom;
    pSMP_RVF_SetControlfn     func_stop_zoom;
} SMP_RVF_CONTROL_FUNCTIONS;



/*
 * DlnaRVFSet_Mpeg_Function 첫번째 파라미터로 사용되는 구조체
 * Mpeg Block 을 제어함수의 function pointer를 포함함
 */
typedef struct {
	pSMP_RVF_MpegControlfn   func_mpeg_open;
	pSMP_RVF_MpegControlfn   func_mpeg_start;
	pSMP_RVF_MpegControlfn   func_mpeg_stop;
	pSMP_RVF_MpegControlfn   func_mpeg_close;
} SMP_RVF_MPEG_FUNCTIONS;


#ifdef __cplusplus
extern "C" {
#endif

/*
 *  함수명 : DlnaMrcpStart
 *  파라미터:  pCallback  - 이벤트를 전달 받을  함수의   function  pointer
 *  리턴 :    result -   true : 초기화 과정 시작
 *                       false: 초기화 과정 실패
 *  설명:
 *   DLNA Remove View Finder (RVF)를 초기화 한다.
 */
bool DlnaRVFStart(pSMPCallback pCallback);

/*
 *  함수명 : DmsSendEventToUI
 *  파라미터:  eEvent  - 이벤트
               param1
               param2
 *  리턴 :    result -   true : callback event 전달 성공
 *                       false: callback event 전달 실패
 *  설명:
 *   RVF 실행 시 callback event를 UI로 전달하는 함수
 */
bool RVFSendEventToUI(IN SMP_CALLBACK_EVENT eEvent, IN int param1, IN int param2 );

/*
 *  함수명 :DlnaRVFSet_Control_Function
 *  파라미터:  pControlFunction - 시스템(카메라)를 제어할때 호출한 제어 함수
 *  리턴:  함수 등록 성공/실패 여부
 *  설명:
 *         DLNA에서 카메라를 제어하기 위하여 호출할 함수를 등록 하는 함수
 */
bool DlnaRVFSet_Control_Function (IN SMP_RVF_CONTROL_FUNCTIONS * pControlFunctions);

/*
 *  함수명 :DlnaRVFSet_MPeg_Function
 *  파라미터:  pMpegFunction - MPeg 제어를 위해 호출할 제어 함수를 등록
 *  리턴:  함수 등록 성공/실패 여부
 *  설명:
 *         DLNA에서 카메라를 제어하기 위하여 호출할 함수를 등록 하는 함수
 */
bool DlnaRVFSet_Mpeg_Function (IN SMP_RVF_MPEG_FUNCTIONS * pMpegFunctions);


/*
 *  함수명 :DlnaRVFTerminate
 *  파라미터:
 *  리턴:
 *  설명:
 *        DLNA를 종료한다.
 */
bool DlnaRVFTerminate (void);


/*
 *  함수명 : DlnaRVFCaptureEnd
 *  파라미터:
 *  리턴:  함수 등록 성공/실패 여부
 *  설명:
 *         카메라 모듈에서 카메라 촬영이 정상적으로 종료되었음을 알려주는 함수
*/
bool DlnaRVFCaptureEnd (int nResult);


/*
 *  함수명 :DlnaRVFCaptureEnd
 *  파라미터:  event -  이벤트 종류
 *                  value -   이벤트와 관련된 값
 *  리턴:  함수 등록 성공/실패 여부
 *  설명:
 *       카메라에서 발생한 이벤트 (eg. Rotation)  를  알려주는 함수
 *        event - SYSEVT_CAMERA_AFFINISHED,  SYSEVT_CAMERA_ROTATE 이외의 경우 value 는 무시함
 */
bool DlnaRVFEvent (IN SMP_RVF_SYSTEM_EVENT event, IN char* value);


/*
 *  함수명 :release_all_rvf_blocking
 *  파라미터:
 *  리턴:
 *  설명:
 *        RVF Semaphore release
 */
void release_all_rvf_blocking (void);


/*
 *  함수명 :DlanRVFStreamBufferReady
 *  파라미터:  pBuf - 동영상 프레임을 저장하고 있는 포인터
 *             nSize -   프레임의 크기
 *  리턴:  함수 호출  성공/실패 여부
 *  설명:
 *       스트리밍에 필요한 동영상 데이터가 준비되어 있음을 알려주는 메소드
 *       비동기 함수로 호출 즉시 return 함. 데이터의 전송은 별도의 쓰레드에서
 *       진행
*/
bool DlanRVFStreamBufferReady (IN void* pBuf, IN int nSize);


/*
 *  함수명 :DlanRVFLastPicScreenNailInfo
 *  파라미터:  nScreenNailStartOffset -스크린네일 시작 오프셋
 *                 nScreenNailSize  -  스크린 네일 크기
 *  리턴:  함수 호출  성공/실패 여부
 *  설명:
 *       마자막 촬영한 사진의  스크린 네일의 시작오프셋과 길이를 전달해
 *       스크린네일을 출력할수 있도록 한다.
 *
*/
bool DlanRVFLastPicScreenNailInfo (IN int nScreenNailStartOffset, IN int nScreenNailSize);


// Support for only one device
#ifdef SUPPORT_ONE_RVF
/*
 *  함수명 :DlnaRVFWaitingUserStartEvent
 *  파라미터:  a_EventFlag - 연결 수락 / 거부
 *  리턴:
 *  설명:
 *       RVF 실행 시 연결 수락을 대기 하기 위해 만든 함수
 *
*/
unsigned int DlnaRVFWaitingUserStartEvent( unsigned int* a_EventFlag );

/*
 *  함수명 :DlnaRVFSendUserStartEvent
 *  파라미터:  IsConfirm - 연결 수락 / 거부
 *  리턴:
 *  설명:
 *        연결 수락을 대기 상태에서 수락 / 거부 값을 보내어 해제 시키는 함수
 *
*/
unsigned int DlnaRVFSendUserStartEvent( IN bool IsConfirm );
#endif

/*
 *  함수명 :DlnaRVFSetSysParams
 *  파라미터:  pParam - 설정값
 *  리턴:
 *  설명:
 *       RVF를 여러 모델에서 사용하기 위해 기본 값들이 변경되어야 하며 이를 설정하는 함수
 *
*/

void DlnaRVFSetSysParams (IN SMP_RVF_SYS_PARAM *pParam);

/*
 *  함수명 :DlnaRVFSetUIWaitTimeStatus
 *  파라미터:  pParam - 설정값
 *  리턴:
 *  설명:
 *       UI에서 Timer로 RVF 종료 되는 status를 저장 하는 함수. Status를 판단하여 RVF 실행 여부 판단
 *
*/

void DlnaRVFSetUIWaitTimeStatus (IN bool isOn);



#ifdef __cplusplus
}
#endif

//----------END RVF ----------------------------



#endif //__DLNA_INTERFACE_H__

