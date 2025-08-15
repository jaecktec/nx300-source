/*
* Samsung UPnP Framework ver 1.1 developed by TNR&D, Multimedia Lab
* =========================================================
* Copyright
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information").  You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung.
*/

/**
* @file	UPnPCDSRVFSystemFunctions.h
* @brief
* @author	esan
* @version	$1.0$
*/
#include "Dlna_interface.h"
#include "Dlna_RVF_interface.h"

typedef enum {
        RVF_TO_BRIDGE_NONE,
        RVF_TO_BRIDGE_ASYNC_EVENT,
        RVF_TO_BRIDGE_SHOT,
        RVF_TO_BRIDGE_AVAIL_SHOTCOUNT,
        RVF_TO_BRIDGE_ROTATION_STATUS,
        RVF_TO_BRIDGE_RECENTSHOTURL,
        RVF_TO_BRIDGE_SETFLASH,
        RVF_TO_BRIDGE_SETTIMER,
        RVF_TO_BRIDGE_MULTIAF,
        RVF_TO_BRIDGE_MULTIAF_RELEASE,
        RVF_TO_BRIDGE_SCREENNAIL,
        RVF_TO_BRIDGE_MPEGSTART,
        RVF_TO_BRIDGE_MPEGSTOP,
        RVF_TO_BRIDGE_ZOOM,

} LAST_CALLED_FUNCTION;

typedef enum {
		RVF_FLASH_ACTION_DETACHED,
        RVF_FLASH_ACTION_ATTACHED,
}RVF_FLASH_ACTIONS;

#if 1
typedef enum {
		RVF_SYSTEM_FLASH_ACTIONS_OFF,
        RVF_SYSTEM_FLASH_ACTIONS_AUTO,
}RVF_SYSTEM_FLASH_ACTIONS;
#endif

typedef enum {
		RVF_AF_MODE_AF,
        RVF_AF_MODE_MF,
}RVF_AF_MODE;


typedef enum {
		RVF_SHOT_ACTION_SUCCESS,
        RVF_SHOT_ACTION_FAIL,
}RVF_SHOT_ACTIONS;

/*
 *  함수명 : CDSRVF_Sysfunc_send_RVF_event
 *  파라미터:  event - event 종류
 *                 data1 -
 *                 data2 -
 *  리턴 :    결과값
 *  설명:
 *      시스템에 비동기 이벤트를 전달 한다.   SMP_CALLBACK_EVENT중에 RVF 관련 이벤트 ...
 */
int CDSRVF_Sysfunc_send_RVF_async_event (SMP_CALLBACK_EVENT event , char *data1, int data2);




 /*
 *  함수명 : CDSRVF_Sysfunc_set_resolution
 *  파라미터:
 *  리턴 :    사진 촬영 해상도를 바 꾼 다
 *  설명:
 *      시스템(bridge)에 가능한 샷의 수를 얻어온다.
 */
 int CDSRVF_Sysfunc_set_resolution (int nIndex) ;


 /*
  *  함수명 : CDSRVF_Sysfunc_shot
  *  파라미터:
  *  리턴 :    함수 수행 여부
  *  설명:
  *      시스템(bridge)에 사진 촬영을 진행한다.
  *      사진 촬령 결과는 SYSEVT_CAMERA_SHOTFINIHED 를 통해 비동기적으로 얻어옴
  */
 BOOL CDSRVF_Sysfunc_shot (SMP_RVF_GPS_INFO IN north, SMP_RVF_GPS_INFO IN east);



/*
 *  함수명 : CDSRVF_Sysfunc_get_avaiable_shotcount
 *  파라미터:
 *  리턴 :    추가로 촬영 가능한 사진 샷 수
 *  설명:
 *      시스템(bridge)에 가능한 샷의 수를 얻어온다.
 */
int CDSRVF_Sysfunc_get_avaiable_shotcount (void);



/*
 *  함수명 : CDSRVF_Sysfunc_get_rotation_status
 *  파라미터:
 *  리턴 :    카메라의 현재 상태
 *  설명:
 *      시스템(bridge)에 카메라의 현재 상태를 얻어온다.
 */
int CDSRVF_Sysfunc_get_rotation_status (void);


/*
 *  함수명 : CDSRVF_Sysfunc_get_recent_shot_url
 *  파라미터:
 *  리턴 :    카메라가 마지막으로 찍은 이미지의 uri
 *  설명:
 *      시스템(bridge)에 카메라의 마지막 찍은 사진의 uri 를 얻어온다
 */
char* CDSRVF_Sysfunc_get_recent_shot_url (void);



/*
 *  함수명 : CDSRVF_Sysfunc_setflash
 *  파라미터:  0: OFF, 1: AUTO
 *  리턴 :   수행 여부
 *  설명:
 *      카메라에 플래시 값을 설정하고 그 수행 여부  결과 값을 비동기 이벤트를 통해 얻어 온다.
 *      결과값은 SYSEVT_CAMERA_SETFLASH 를 통해 받는다
 */
BOOL CDSRVF_Sysfunc_setflash (int nFlash);



/*
 *  함수명 : CDSRVF_Sysfunc_settimer
 *  파라미터:  0: OFF, 2: 2초, 10:10초
 *  리턴 :   수행 여부
 *  설명:
 *      카메라에 타이머 를 설정하고  그 수행 여부  결과 값은  동기적으로 얻어 온다.
 *
 */
BOOL CDSRVF_Sysfunc_settimer (int nTime);



/*
 *  함수명 : CDSRVF_Sysfunc_multiaf
 *  파라미터:
 *  리턴 :   수행 여부
 *  설명:
 *      카메라에 멀티 AF를 수행하고 그 수행 여부  결과 값을 비동기 이벤트를 통해 얻어 온다.
 *      결과값은 SYSEVT_CAMERA_AFFINISHED 를 통해 받는다
 */
BOOL CDSRVF_Sysfunc_multiaf (void);


/*
 *  함수명 : CDSRVF_Sysfunc_multiafRelease
 *  파라미터:
 *  리턴 :   수행 여부
 *  설명:
 *      카메라에 멀티 AF Release를  수행하고 그 수행 여부  결과 값을 비동기 이벤트를 통해 얻어 온다.
 *      결과값은 SYSEVT_CAMERA_AFRELEASEFINISHED 를 통해 받는다
 */
BOOL CDSRVF_Sysfunc_multiafRelease (void) ;


/*
 *  함수명 : CDSRVF_Mpegfunc_mpeg_start
 *  파라미터:
 *  리턴 :
 *  설명:
 *      라이브스트림을 시작요청함.
 *      결과값은 SYSEVT_CAMERA_MPEG_STARTED 를 통해 비동기적으로 얻어옴 ,
 */
BOOL CDSRVF_Mpegfunc_mpeg_start (void) ;


/*
 *  함수명 : CDSRVF_Mpegfunc_mpeg_stop
 *  파라미터:
 *  리턴 :
 *  설명:
 *      라이브스트림을 종료요청함.
 *      함수의 수행 결과는 SYSEVT_CAMERA_MPEG_STOPED 를 통해 비동기적으로 얻어옴
 */
BOOL CDSRVF_Mpegfunc_mpeg_stop (void) ;


/*
 *  함수명 : CDSRVF_req_ScreenNailInfo
 *  파라미터:
 *  리턴 :
 *  설명:
 *      카메라에 사진의 스크린네일값을  요청한다.  파일의 오프셋과 길이를 값을 비동기 이벤트를 통해 얻어 온다.
 *      결과값은 SYSEVT_CAMERA_AFFINISHED 를 통해 받는다
 */
BOOL CDSRVF_req_ScreenNailInfo (const char* strFileName) ;

 /*
 *  함수명 : CDSRVF_Sysfunc_setStreamQuality
 *  파라미터:
 *  리턴 :
 *  설명:
 *      App에서 설정 된 streaming quality 정보를 UI에 전달 한다
 */
BOOL CDSRVF_Sysfunc_setStreamQuality(int nQuality);

 /*
 *  함수명 : CDSRVF_Sysfunc_get_display_flash_status
 *  파라미터:
 *  리턴 : current flash status
 *  설명:
 *      현재 display 되는 flash 상태를 얻어 온 후 상태 값을 return
 */
int CDSRVF_Sysfunc_get_display_flash_status ();


#if defined( SUPPORT_RVF_SMART_AUTO_FLASH )
    /*
     *  함수명 : CDSRVF_Sysfunc_get_system_flash_status
     *  파라미터:
     *  리턴 : current system flash status
     *  설명:
     *      현재 system flash 상태를 얻어 온 후 상태 값을 return
     */
    int CDSRVF_Sysfunc_get_system_flash_status ();
#endif

#if defined( STREAMING_HOT_SWAP	 )
 /*
 *  함수명 : CDSRVF_Sysfunc_get_Isvideo_hotswap
 *  파라미터:
 *  리턴 : current streaming quality change status
 *  설명:
 *      streaming quality 변경 상태를 return
 */
BOOL CDSRVF_Sysfunc_get_Isvideo_hotswap();

 /*
 *  함수명 : CDSRVF_Sysfunc_set_Isvideo_hotswap
 *  파라미터:
 *  리턴 : void
 *  설명:
 *      streaming quality가 변경 상태를 저장
 */
void CDSRVF_Sysfunc_set_Isvideo_hotswap(BOOL bhotSwap);

 /*
 *  함수명 : CDSRVF_Sysfunc_get_Streaming_stop_status
 *  파라미터:
 *  리턴 : current streaming stop status
 *  설명:
 *      streaming stop 상태 return
 */
BOOL CDSRVF_Sysfunc_get_Streaming_stop_status();

 /*
 *  함수명 : CDSRVF_Sysfunc_set_Streaming_stop_status
 *  파라미터:
 *  리턴 : void
 *  설명:
 *      streaming stop 상태를 저장
 */
void CDSRVF_Sysfunc_set_Streaming_stop_status(BOOL bStopStatus);
#endif

 /*
 *  함수명 : CDSRVF_Sysfunc_adjustStream
 *  파라미터:
 *  리턴 :
 *  설명:
 *      App에서 설정 된 streaming quality 정보를 UI에 전달 한다
 */
BOOL CDSRVF_Sysfunc_adjustStream (int nAdjustStream);

  /*
 *  함수명 : CDSRVF_Sysfunc_setTouchAFOption
 *  파라미터:
 *  리턴 :
 *  설명:
 *      App에서 설정 된 TouchAF option 정보를 UI에 전달 한다
 */
BOOL CDSRVF_Sysfunc_setTouchAFOption (int nTouchAF);
 /*
 *  함수명 : CDSRVF_Sysfunc_touchAF
 *  파라미터:
 *  리턴 :
 *  설명:
 *      App에서 설정 된 TouchAF 좌표 정보를 UI에 전달 한다
 */
BOOL CDSRVF_Sysfunc_touchAF (const char * AF_POSITION);

 /*
 *  함수명 : CDSRVF_Sysfunc_get_system_afmode_status
 *  파라미터:
 *  리턴 :
 *  설명:
 *      현재 AF 상태를 얻어온다.
 */
int CDSRVF_Sysfunc_get_system_afmode_status();

 #if defined( SUPPORT_RVF_TOUCH_AF )
/*
 *  함수명 : CDSRVF_Sysfunc_get_TouchAF_FocusString
 *  파라미터: void
 *  리턴 :   AF 상태 정보 return
 *  설명: Touch AF 시 저장 되는 AF 상태 정보를 Get 하는 함수
 *
 */
char* CDSRVF_Sysfunc_get_TouchAF_FocusString();

/*
 *  함수명 : CDSRVF_Sysfunc_set_TouchAF_FocusString
 *  파라미터: strFocus
 *  리턴 :   void
 *  설명: Touch AF 시 저장 되는 AF 상태 정보를 Set 하는 함수
 *
 */
void CDSRVF_Sysfunc_set_TouchAF_FocusString( char *strFocus );

/*
 *  함수명 : CDSRVF_Sysfunc_set_TouchAF_OptionResult
 *  파라미터: nOptionResult
 *  리턴 :   void
 *  설명: Touch AF On / Off 설정 상태를 Set 하는 함수
 *
 */
void CDSRVF_Sysfunc_set_TouchAF_OptionResult( int nOptionResult );

/*
 *  함수명 : CDSRVF_Sysfunc_get_TouchAF_OptionResult
 *  파라미터: void
 *  리턴 :   Touch AF On / Off 설정 상태
 *  설명: Touch AF On / Off 설정 상태를 Get 하는 함수
 *
 */
int CDSRVF_Sysfunc_get_TouchAF_OptionResult();
#endif

/*
*  함수명 : CDSRVF_Sysfunc_zoomstart
*  파라미터: nZoomDirection Value
*  리턴 :    bResult
*  설명:
*      Zoom Start 를 UI로 전달 한다
*/
/* USE_FEATURE_RVF_LONG_ZOOM */
BOOL CDSRVF_Sysfunc_zoomstart(int nZoomDirection);

/*
*  함수명 : CDSRVF_Sysfunc_zoomstop
*  파라미터: nZoomDirection Value
*  리턴 :    bResult
*  설명:
*      Zoom Stop 을 UI로 전달 한다
*/
/* USE_FEATURE_RVF_LONG_ZOOM */
BOOL CDSRVF_Sysfunc_zoomstop(int nZoomDirection);

/*
*  함수명 : CDSRVF_Sysfunc_get_zoom_value
*  파라미터:
*  리턴 : current Zoom Step value
*  설명:
*      현재 Zoom Step value를 return
*/
/* USE_FEATURE_RVF_LONG_ZOOM */
char* CDSRVF_Sysfunc_get_zoom_value();

