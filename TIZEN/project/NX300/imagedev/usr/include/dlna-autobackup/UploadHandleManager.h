#ifndef _UPLOAD_HANDLE_MANAGER_H
#define _UPLOAD_HANDLE_MANAGER_H

#include "SMPDataTypeUI.h"
#include "CommPAL.h"
//#include "SMPString.h"
#include "SMPMSCPHelper.h"
#include "SMPHTTPUILib.h"

typedef enum eUPLOAD_STATE
{
	UPLOAD_STATE_READY,
	UPLOAD_STATE_CREATEOBJECT,
	UPLOAD_STATE_SENDREADY,
	UPLOAD_STATE_SEND
}eUPLOAD_STATE;

typedef enum eUPLOAD_EVENT
{
	UPLOAD_EVT_NOTIFY_PROGRESS,
	UPLOAD_EVT_TRANSFER_COMPLETE,
	UPLOAD_EVT_TRANSFER_FAIL,
}eUPLOAD_EVENT;

class UploadHandleManager
{
public:
	UploadHandleManager();
	virtual ~UploadHandleManager();

	static UploadHandleManager *GetInstance();
	static void DestroyInstance();
	
	void intializeUploader();
	bool StartUpload();
	bool StopUpload();
    
        SMPBool Pause();
        SMPBool Resume();
        void PauseFileUpload();

private:
	//callback
	static void HttpSendResponseInfoNotify(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode);
	static void HttpReceiveRequestInfoNotify(IN SMPInt profileId, IN SMPInt ConnectionID, IN eHTTPVersion HTTPVer, IN SMPInt nSize, IN eHTTPMessageType MsgType, IN SMPChar* URI, IN BufferPtr* PayLoad, IN SMPBool bFinishedRecv, IN SMP_ERROR_CODE ErrorCode);
	static void HttpExceptionNotify(IN SMPInt profileId, IN SMPInt ConnectionID, IN eExceptionType ExceptionType);
	static void HttpRequestHeaderInfoNotify(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode);
	static void HttpConnectNotify(IN SMPInt profileId, IN SMPInt ProfileConnectionID, IN SMPInt NewConnectionID, IN SMP_ERROR_CODE ErrorCode);
	static void HttpSendMoreRequestData(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSentSize, IN eHTTPMessageType MsgType,  IN SMPChar* URI, IN SMP_ERROR_CODE ErrorCode);
	static void HttpResponseHeaderInfoNotify(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPHeaderInfo pHeaderInfo, IN SMP_ERROR_CODE ErrorCode);
	static void HttpReceiveResponseInfoNotify(IN SMPInt profileId, IN SMPInt ConnectionID, IN SMPInt nSize, IN eHTTPMessageType MsgType,  IN BufferPtr* PayLoad, IN SMPBool bEndOfResp, IN SMP_ERROR_CODE ErrorCode);
	static void DisplayAdditionalHeaders(SMPHeaderInfo pAddResHeader);



	SMPHTTPRequestHeaderInfo* __FormHeaderMA();
	SMPInt __GetPortNumber(IN const SMPString *pUrl);

	SMPInt __GetUrlInfo(IN const SMPChar * pServerUrl, OUT SMPString *pHost,  OUT SMPInt *pPort);
	SMPUint64 GetTheFileSize(INCONST HSMPFile fd);

	SMPBool SendRequestPacket();

	bool isSendProgressEventToUI(SMPUint nSize);
	bool SendEventToUI(eUPLOAD_EVENT eEvent, SMPUint param1, SMPUint param2 ); //send Event to UI

	SMPString* __GetContetFeatures(SMPString* pTagVal);
	
public:
	SMPUint GetCurrentState();
	SMPVoid SetCurrentState(eUPLOAD_STATE nCurrState );
	
	/* Destination DMS udn */
	SMPString *GetDmsUdn();
	SMPVoid SetDmsUdn(SMPChar *pDmsUdn );

	/* Container Id where to Copy */
	SMPString* GetContainerId();
	SMPVoid SetContainerId(SMPChar* pContainer );

	/*  Object title */
	SMPString *GetTitle();
	SMPVoid SetTitle( SMPChar* pTitle );
	
	SMPString* GetObjectType();
	SMPVoid SetObjectType(SMPChar* pObjectType);


	/* Created Object  Id where to Copy */
	SMPString* GetObjectId();
	SMPVoid SetObjectId(SMPChar* pObjectId);


	/* Brief object mime - "audio", "video", "image" */
	SMPString* GetMimeType();
	SMPVoid SetMimeType(SMPChar* pMime );

	SMPString* Get4thField();
	SMPVoid Set4thField(SMPChar* p4thField );

	/* Object Import Uri generated */
	SMPString *GetImportUri();
	SMPVoid SetImportUri(SMPChar *pImportUri );



	SMPString *GetClassInfo();
	SMPVoid SetClassInfo(SMPString *pClass );

	SMPString *GetProtoinfo();
	SMPVoid SetProtoInfo(SMPString *pProtoInfo );

	/* connection ID to send action request */
	SMPUint GetConnectionId();
	SMPVoid SetConnectionId(SMPUint nConnectionId);

	SMPString *GetTargetIP();
	SMPVoid SetTargetIP(SMPChar *pIpAddr);
	SMPInt GetTargetPort();
	SMPVoid SetTargetPort(SMPInt nPort );
	SMPString *GetTargetDestPath();
	SMPVoid SetTargetDestPath(SMPChar *pDestPath);


	SMPString *GetFilePath();
	SMPVoid SetFilePath(SMPChar *pFilePath);
	
	SMPUint64 GetStartOffSet();
	SMPVoid SetStartOffSet(SMPUint64 nStartOffSet);


	//SMPBool GetTransferProgress( SMPString* pTransferID, SMPCDSWL_FILETRANSFER_STATUS* pTransferStatus, SMPUint64* pTransferredLength,
	//								SMPUint64* pTotalLength ) ;

	void setUiEventCallBack(void (*pCallBack)(eUPLOAD_EVENT, SMPUint, SMPUint));

	//static UploadHandleManager *m_pThisInstance;
	//static SMP_HTTP_INIT_T  m_pCallback;

private:
	
	static UploadHandleManager *m_pThisInstance;
	static SMP_HTTP_INIT_T  m_pCallback;

	eUPLOAD_STATE m_nUploadState;


	SMPString* m_pszDmsUDN ;		/*Destination DMS Device Udn */

	SMPString* m_pszContainerId;		/*Destination Container Idd*/

	SMPString* m_pszTitle;			/*Title of the create oject*/

	SMPString* m_pszObjectType;		/* "IMAGE" "VIDEO"*/
	
	SMPString* m_pszMimeType;		/*Mime type of the object to be created */

	SMPString* m_psz4thField;



	SMPString* m_pszImportUri;		/*Import Uri Generated for the creat object */

	SMPString* m_pszObjectId;		/*Createed object Id */

	SMPString* m_pszTargetIP;

	SMPInt m_nTargetPort;

	SMPString* m_pszTargetDestPath;

	

	SMPString* m_pszClass ;

	SMPString* m_pszProtoInfo;

	SMPInt m_nConnectionID;
	SMPInt m_nProfileID;




	
	SMPString* m_pFilePath;



	void (*m_pUIEventCallback)(eUPLOAD_EVENT, SMPUint, SMPUint);
public:

	BufferPtr *m_pBuffer;
	
	SMPUint64 m_nTotalSize;
	SMPUint64 m_nSentSize;
	SMPUint64 m_nStartOffSet;
	SMPUint m_nMidtermSize;
	
	HSMPFile m_fpFile;

	HSMPMutex m_Lock;

        HSMPMutex m_PauseLock;
        SMPBool m_bPauseFlag;

};

#endif //_UPLOAD_HANDLE_MANAGER_H
