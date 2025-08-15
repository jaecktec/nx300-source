/*
* Copyright (c) 2008 TN R&D center, Samsung Electronics, Inc.
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*/

/************************************************************************/
/* RVFStreamingThruGet.h															*/
/*@author : Bharadwaj J	bharadwaj.j@samsung.com	*/
/*@author :Ashok Channa	ashok.channa@samsung.com	*/
/************************************************************************/

#ifndef RVF_STTREAMING_THRU_GET
#define RVF_STTREAMING_THRU_GET

#include "Dlna_RVF_Features.h"
#include "SendFileThruGet.h"


#define STR_RVF_STREAMING_URL "/livestream.avi"
#define STR_RVF_QVGA_STREAMING_URL "/qvga_livestream.avi"
#define STR_RVF_STREAMING_URL_THUMB "_SM"

class RVFStreamingThruGet : public SendFileThruGet
{
public:

	RVFStreamingThruGet(SMPInt ProfileID, SMPInt ConnectionID);

	virtual ~RVFStreamingThruGet();

	SMPBool HandleHeader(IN SMPHeaderInfo headerInfo);

	SMPBool HandlePayload(SMPInt profileId, IN SMPInt ConnectionID, IN eHTTPVersion HTTPVer, IN SMPInt nSize,
                IN eHTTPMessageType MsgType, IN SMPChar *URI, IN BufferPtr *PayLoad, IN SMPBool bFinishedRecv);

	SMPBool SendResponse ( SMPInt RespType );

        static void setBufferPtr (void *pBuf, SMPInt64 nSize);
        static void setStreamingStop(BOOL isStop);
        static void setSNInfo (SMPInt32 offset, SMPInt32 len);
        static void pause_streaming (void);
        static void resume_streaming (void);
        static void stop_streaming (void);

public :
        static DMSAppString *m_strLastTakenPhotoname;           // 마지막으로 찍힌 사진 명
        static SMPInt32 m_nSNOffset;
        static SMPInt32 m_nSNFileSize;
private :
        static BOOL m_bStopStreaming;
        static BOOL m_bPauseStreaming;
        static void* m_ptrFrameBuf;
        static SMPInt64 m_nFrameBufSize;

        BOOL m_bStreamResponse;                         //Screen nail 요청인지 Streming 요청인지 값을 가지고 있음
        BOOL m_bFirstisHeader;                        // 첫째 패킷이 224인지 검사하기 위해 ...


private:

        /*
         *  함수명 :start_RVF_streaming
         *  파라미터:
         *  리턴:  함수 수행 여부
         *  생성일: 2011-11-23
         *  설명:
         *        ㅡMPEG 모듈이 Streming을 시작한다.
         *       실행 결과는 비동기로 받는다. (SYSEVT_CAMERA_MPEG_STARTED)
         *
         */
        SMPBool start_RVF_streaming (SMPVoid);


        /*
        *  함수명 :stop_RVF_streaming
        *  파라미터:
        *  리턴:
        *  생성일: 2011-12-08
        *  설명:
        *        ㅡMPEG 모듈이 Streming을 정지한다.
        *        함수 수행 결과 (mpeg stop) 은 비동기로 받는다. (SYSEVT_CAMERA_MPEG_STOPTED)
        *
        */
        SMPBool stop_RVF_streaming (SMPVoid);

         /*
        *  함수명 :setStreamingQuality
        *  파라미터: pUrl
        *  리턴: SMPBool
        *  생성일: 2011-12-08
        *  설명:
        *        ㅡMPEG 모듈이 Streming을 정지 한 후 VGA/QVGA setting
        *
        */
        SMPBool setStreamingQuality(DMSAppString* pUrl);

    #if defined( STREAMING_HOT_SWAP	 )
        /*
        *  함수명 :stopStreamBufferReady
        *  파라미터: void
        *  리턴: SMPBool
        *  생성일: 2013-02-14
        *  설명:
        *        ㅡStreaming quality 변경 시 DlanRVFStreamBufferReady() 함수를 stop 시켜
        *          Mpeg stop이 되도록 처리함
        *
        */
        SMPBool stopStreamBufferReady(SMPVoid);
    #endif
};

#endif

