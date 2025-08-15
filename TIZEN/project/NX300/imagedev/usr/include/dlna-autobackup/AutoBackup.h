#ifndef _AUTOBACKUP_MANAGER_H
#define _AUTOBACKUP_MANAGER_H

#include "SMPDataTypeUI.h"
#include "UploadHandleManager.h"




#if defined(_USE_TFS4_FILE_SYSTEM_) || (defined(_USE_FMEDIA_FILE_SYSTEM_) && defined( _FILE_SYSTEM_TFS4_))
	#define UPNP_CONFIG_FILE_PATH		"/b/config/UPnPConfig.xml"
	#define MSCP_CONFIG_FILE_PATH		"/b/config/DMC/MSCP/xml"
	#define AUTOBACKUP_PC_INFO_FILE_PATH  "/b/dlna_web_root/SAMSUNGAutoBackupDESC.ini"
#else
// edward 2012.08.08 code fix for porting from D3 to linux
	#if defined(_VXWORKS)
		#define MSCP_CONFIG_FILE_PATH		"/ext/sd0/config/DMC/MSCP/xml"
		#define AUTOBACKUP_PC_INFO_FILE_PATH  "/ext/sd0/dlna_web_root/SAMSUNGAutoBackupDESC.ini"
	#elif defined(_LINUX)
		#define UPNP_CONFIG_FILE_PATH		"/mnt/mmc/config/UPnPConfig.xml"
		#define MSCP_CONFIG_FILE_PATH		"/mnt/mmc/config/DMC/MSCP/xml"
		#define AUTOBACKUP_PC_INFO_FILE_PATH  "/mnt/mmc/dlna_web_root/SAMSUNGAutoBackupDESC.ini"		//20120712 chance
	#endif	// _VXWORKS : _LINUX#define UPNP_CONFIG_FILE_PATH		"/ext/sd0/config/UPnPConfig.xml"
#endif

#define AUTOBACKUP_PROTOCOL_ADDINFO_PHOTO		"DLNA.ORG_PN=JPEG_LRG;DLNA.ORG_CI=0"
#define AUTOBACKUP_PROTOCOL_ADDINFO_VIDEO		"DLNA.ORG_PN=AVC_MP4_BL_CIF15_AAC_520;DLNA.ORG_CI=0"


#define AUTOBACKUP_SUPPORT_MEDIAPROFILE			"http-get:*:image/jpeg:DLNA.ORG_PN=JPEG_TN;DLNA.ORG_OP=01;DLNA.ORG_CI=1;DLNA.ORG_FLAGS=00f00000000000000000000000000000, \
								http-get:*:image/jpeg:DLNA.ORG_PN=JPEG_SM;DLNA.ORG_OP=01;DLNA.ORG_CI=1;DLNA.ORG_FLAGS=00f00000000000000000000000000000, \
								http-get:*:image/jpeg:DLNA.ORG_PN=JPEG_MED;DLNA.ORG_OP=01;DLNA.ORG_CI=1;DLNA.ORG_FLAGS=00f00000000000000000000000000000, \
								http-get:*:image/jpeg:DLNA.ORG_PN=JPEG_LRG;DLNA.ORG_OP=01;DLNA.ORG_CI=1;DLNA.ORG_FLAGS=00f00000000000000000000000000000,\
								http-get:*:image/jpeg:DLNA.ORG_PN=JPEG_SM_ICO;DLNA.ORG_CI=1;DLNA.ORG_FLAGS=00f00000000000000000000000000000,\
								http-get:*:image/jpeg:DLNA.ORG_PN=JPEG_LRG_ICO;DLNA.ORG_CI=1;DLNA.ORG_FLAGS=00f00000000000000000000000000000,\
								http-get:*:audio/mpeg:DLNA.ORG_PN=MP3;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:audio/mp4:DLNA.ORG_PN=AAC_ISO;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:audio/3gpp:DLNA.ORG_PN=AAC_ISO;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:audio/vnd.dlna.adts:DLNA.ORG_PN=AAC_ADTS;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:audio/mp4:DLNA.ORG_PN=AAC_ISO_320;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:audio/3gpp:DLNA.ORG_PN=AAC_ISO_320;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:audio/vnd.dlna.adts:DLNA.ORG_PN=AAC_ADTS_320;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:video/mp4:DLNA.ORG_PN=AVC_MP4_BL_CIF15_AAC;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:video/mp4:DLNA.ORG_PN=AVC_MP4_BL_CIF15_AAC_520;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:video/mp4:DLNA.ORG_PN=AVC_MP4_BL_L2_CIF30_AAC;DLNA.ORG_OP=11;DLNA.ORG_FLAGS=01700000000000000000000000000000,\
								http-get:*:audio/mpeg:*,http-get:*:audio/x-ms-wma:*,http-get:*:audio/wav:*,http-get:*:audio/mp4:*,http-get:*:application/ogg:*,\
								http-get:*:image/jpeg:*,http-get:*:image/gif:*,http-get:*:video/mpeg:*,http-get:*:video/x-msvideo:*,http-get:*:video/avi:*,http-get:*:video/x-ms-wvx:*,http-get:*:video/x-ms-wmv:*"


#define AUTOBACKUP_MAX_DEVICE_MACADDR_BINARY_LENGTH 6
#define AUTOBACKUP_MAX_DEVICE_MACADDR_STRING_LENGTH 18

#define AUTOBACKUP_FILE_PATH_MAXSIZE		128

#define AUTOBACKUP_SERVICE_STARTED	1
#define AUTOBACKUP_SERVICE_STOPPED	0

#define AUTOBACKUP_MAX_DEVICE_LIST	20
#define AUTOBACKUP_MAX_DEVICE_NAME_LENGTH	50
#define AUTOBACKUP_MAX_DEVICE_UDN_LENGTH	256

#define AUTOBACKUP_DB_NOTYET		"0"
#define AUTOBACKUP_DB_DONE		"1"
#define AUTOBACKUP_DB_REMAIN		"2"

#define AUTOBACKUP_CONNECT_RETRY_COUNT	3


typedef struct _ContentBackupList{
	char szFileName[128];
	char szFullPath[256];
	struct _ContentBackupList* next;
} _ContentBackupList, *PSTSENDBACKUPLIST;

typedef struct _stAutoBackupServerInfo 
{
	unsigned int deviceID;
	unsigned int deviceType;	// PC or DLNA Device
	unsigned int sysoff; // add AutoBackup System off option
	unsigned int overwrite; // add AutoBackup FileOverwrite
	char deviceName[AUTOBACKUP_MAX_DEVICE_NAME_LENGTH];
	char deviceUDN[AUTOBACKUP_MAX_DEVICE_UDN_LENGTH];
	char deviceMacAddress[AUTOBACKUP_MAX_DEVICE_MACADDR_STRING_LENGTH];
} STAUTOBACKUPSERVINFO, *PSTAUTOBACKUPSERVINFO;

enum eAUTOBACKUP_STATE
{
	/* 0  */AUTOBACKUP_STATE_READY,
	/* 1  */AUTOBACKUP_STATE_STARTED,
	/* 2  */AUTOBACKUP_STATE_NO_SERVERS,
	/* 3  */AUTOBACKUP_STATE_FOUND_SERVER,
	/* 4  */AUTOBACKUP_STATE_FOUND_TARGET,
	/* 5  */AUTOBACKUP_STATE_CONNECTED,
	/* 6  */AUTOBACKUP_STATE_PREPAREREADY,
	/* 7  */AUTOBACKUP_STATE_PREPARED,
	/* 8  */AUTOBACKUP_STATE_GETOBJECT,
	/* 9  */AUTOBACKUP_STATE_SENDREADY,
	/* 10 */AUTOBACKUP_STATE_SENDING,
	/* 11 */AUTOBACKUP_STATE_SENT,
	/* 12 */AUTOBACKUP_STATE_DISCONNECTED,
	/* 13 */AUTOBACKUP_STATE_CANCELED,
	/* 14 */AUTOBACKUP_STATE_PAUSED,
};

enum eAUTOBACKUP_ACTIONMODE
{
	/* 0  */AUTOBACKUP_ACTION_START,
	/* 1  */AUTOBACKUP_ACTION_SEARCH_SERVER,
	/* 2  */AUTOBACKUP_ACTION_SEARCH_TARGET,
	/* 3  */AUTOBACKUP_ACTION_CONNECT,
	/* 4  */AUTOBACKUP_ACTION_PREPARE,
	/* 5  */AUTOBACKUP_ACTION_GETOBJECT,
	/* 6  */AUTOBACKUP_ACTION_FILETRANSFER,
	/* 7  */AUTOBACKUP_ACTION_CANCEL,
	/* 8  */AUTOBACKUP_ACTION_COMPLETE,
	/* 9  */AUTOBACKUP_ACTION_INVALIDATE_PCINFO,
};

enum eAUTOBACKUP_EVENT
{
	/*  0  */EVT_AUTOBACKUP_STARTED,
	/*  1  */EVT_AUTOBACKUP_FOUND_SERVER,
	/*  2  */EVT_AUTOBACKUP_FOUND_TARGET,
	/*  3  */EVT_AUTOBACKUP_CONNECTED_SERVER,
	/*  4  */EVT_AUTOBACKUP_PREPARED_SEND,
	/*  5  */EVT_AUTOBACKUP_FILESEND_READY,
	/*  6  */EVT_AUTOBACKUP_FILESEND_PROGRESS,
	/*  7  */EVT_AUTOBACKUP_FILESEND_FLAGSET,
	/*  8  */EVT_AUTOBACKUP_COMPLETE_SEND,
	/*  9  */EVT_AUTOBACKUP_REFRESH_SERVER_LIST, 
	/* 10 */EVT_AUTOBACKUP_SELECTED_TARGET_BYEBYE, 
	/* 11 */EVT_AUTOBACKUP_BYEBYE_SERVER,
	/* 12 */EVT_AUTOBACKUP_ERROR,
	/* 13 */EVT_AUTOBACKUP_CANCELED,
	/* 14 */EVT_AUTOBACKUP_PAUSED,
	/* 15 */EVT_AUTOBACKUP_CREATEOBJECT_RETRY,
	/* 16 */EVT_AUTOBACKUP_CONNECT_RETRY,
};

enum eAUTOBACKUP_ERROR_STATE
{
	/* 0  */AUTOBACKUP_ERROR_UNKNOWN = 0,
	/* 1  */AUTOBACKUP_ERROR_NO_BACKUP_FILE_EXIST = 1,
	/* 2  */AUTOBACKUP_ERROR_CONNECTED_TARGET_BYEBYE = 2,
	/* 3  */AUTOBACKUP_ERROR_FILE_TRANSFER_FAILED = 3,
	/* 4  */AUTOBACKUP_ERROR_BACKUP_ACTION_COMMAND_FAILED = 4,
	/* 5  */AUTOBACKUP_ERROR_X_BACKUP_START_ACTION_FAILED = 5,
};

class AutoBackup
{
public:
	AutoBackup();
	virtual ~AutoBackup();

	static AutoBackup *GetInstance();
	static void DestroyInstance();
	
	void Initialize();
	void InitializeforFile();
	bool StartAutoBackupbyThread(IN SMPChar* pDir);
	bool StartAutoBackup(IN SMPChar* pDir);
	bool StopAutoBackup();
    bool GetPCInfo(SMPChar** pFriendlyName, SMPChar** pUDN);
	bool InvalidatePCInfo();
	bool SearchServer(OUT SMPUint* SearchedServCnt , OUT  void** SearchedServList);
	bool SaveAutobackupServer(int index);
	bool RegisterTargetServer(IN SMPChar *pTargetUdn, IN SMPChar* pMACAddress);
	bool VerifyTargetServer(IN SMPChar *pTargetUdn);
	bool WakeOnLan(IN SMPString* destMacAddress);
	bool Connect(IN SMPInt nSysoff, IN SMPInt nOverwrite);
	bool Prepare();
	bool GetObject();
	bool CreatObject();
	bool CreatObjectbyThread();
	bool Browse();
	bool FileUpload();
	bool Cancel();
	bool Complete(IN SMPInt nSysoff);
	bool Resume(void);
	bool Pause(void);
	bool RemoveDB(void);
	bool DeletePCInfo(void);

private:
    void AutoBackupStopThread();
	bool CreateSendBackupFileList();
	void ReleaseSendBackupFileList();
	bool CheckStatus(eAUTOBACKUP_ACTIONMODE eCurrentActionMode);

	bool GetTheFileInfo( IN SMPChar* pszFilePath);
	bool SetNextSendFile();
	bool ThreadCreate(void* ThreadFunc(void *), int priority,void* arg);
        SMPChar* getUIEventString(eAUTOBACKUP_EVENT event);

	/* callback function */
	static void MscpDeviceCommandResponseCallback( SMPInt nConnectionID, const SMPChar* pActionName, SMP_ERROR_CODE nErr, SMPResponse pCpResponse);
	static void MscpDeviceStatusNotificationCallback(SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pEvent);
	static void MscpDeviceInfoNotification( SMPInt nConnectionID, SMPChar* pType, SMP_ERROR_CODE nErr, SMPInfo pDeviceInfo);
	static void MscpExceptionNotification(int nProfileID, SMPExceptionInfo pParamList);
	static void FileTransferProgress(eUPLOAD_EVENT eEvent, SMPUint param1, SMPUint param2);

public:
	bool UpdateBackupStatus(IN const SMPChar* pszElementName, IN const SMPChar* pszUpdateValue);
	bool GetBackupStatus(IN const SMPChar* pszElementName, IN SMPChar* pszFullPath, OUT SMPChar** pszGetStatus);
	bool SendEventToUI(IN eAUTOBACKUP_EVENT eEvent, IN SMPUint param1, IN SMPUint param2 ); //send Event to UI
	void setUiEventCallBack(void (*pCallBack)(eAUTOBACKUP_EVENT, SMPUint, SMPUint));
	bool CheckConnectRetry();
        
	inline eAUTOBACKUP_STATE GetCurrentState(){
		return this->m_eAutoBackupState;
	};
	SMPVoid SetCurrentState(IN eAUTOBACKUP_STATE eCurrState );

	inline SMPInt GetConnectionID(){
		return this->m_nConnectionID;	
	};
	inline SMPVoid SetConnectionID(SMPInt nConnectionID){
		this->m_nConnectionID = nConnectionID;
	};

	inline SMPString *GetTitle(){
		return this->m_pszTitle;	
	};
	inline SMPVoid SetTitle(IN const SMPChar* pTitle ){
		if ( this->m_pszTitle ){
			delete this->m_pszTitle;
			this->m_pszTitle = NULL;
		}
		this->m_pszTitle = new SMPString ( pTitle );
	};
	
	inline SMPString* GetObjectType(){
		return this->m_pszObjectType;	
	};
	inline SMPVoid SetObjectType(IN const SMPChar* pObjectType){
		if ( this->m_pszObjectType ){
			delete this->m_pszObjectType;
			this->m_pszObjectType = NULL;
		}
		this->m_pszObjectType = new SMPString ( pObjectType );
	};

	inline SMPString* GetObjectId(){
		return this->m_pszObjectId;	
	};
	inline SMPVoid SetObjectId(IN const SMPChar* pObjectId){
		if ( this->m_pszObjectId ){
			delete this->m_pszObjectId;
			this->m_pszObjectId = NULL;
		}
		this->m_pszObjectId = new SMPString ( pObjectId );
	};

	inline SMPString* GetMimeType(){
		return this->m_pszMimeType;	
	};
	inline SMPVoid SetMimeType(IN const SMPChar* pMime ){
		if ( this->m_pszMimeType ){
			delete this->m_pszMimeType;
			this->m_pszMimeType = NULL;
		}
		this->m_pszMimeType = new SMPString ( pMime );
	};

	inline SMPString* Get4thField(){
		return this->m_psz4thField;	
	};
	inline SMPVoid Set4thField(IN const SMPChar* p4thField ){
		if ( this->m_psz4thField ){
			delete this->m_psz4thField;
			this->m_psz4thField = NULL;
		}
		this->m_psz4thField = new SMPString ( p4thField );
	};

	inline SMPString *GetImportUri(){
		return this->m_pszImportUri;	
	};
	inline SMPVoid SetImportUri(IN const SMPChar *pImportUri ){
		if ( this->m_pszImportUri ){
			delete this->m_pszImportUri;
			this->m_pszImportUri = NULL;
		}
		this->m_pszImportUri = new SMPString ( pImportUri );
	};

	inline SMPString* GetParentId(){
		return this->m_pszParentId;	
	};
	inline SMPVoid SetParentId(IN const SMPChar* pParentIId){
		if ( this->m_pszParentId ){
			delete this->m_pszParentId;
			this->m_pszParentId = NULL;
		}
		this->m_pszParentId = new SMPString ( pParentIId );
	};

	inline SMPString* GetContentSize(){
		return this->m_pszContentSize;	
	};
	inline SMPVoid SetContentSize(IN const SMPChar* pContentSize){
		if ( this->m_pszContentSize ){
			delete this->m_pszContentSize;
			this->m_pszContentSize = NULL;
		}
		this->m_pszContentSize = new SMPString ( pContentSize );
	};

	inline SMPString* GetDate(){
		return this->m_pszDate;	
	};
	inline SMPVoid SetDate(IN const SMPChar* pDate ){
		if ( this->m_pszDate ){
			delete this->m_pszDate;
			this->m_pszDate = NULL;
		}
		this->m_pszDate = new SMPString ( pDate );
	};

	inline SMPChar* GetBackupDir(){
		return this->m_pBackupDir;	
	};
	inline SMPVoid SetBackupDir(IN SMPChar *pBackupDir){
		this->m_pBackupDir = pBackupDir;
	};

	inline SMPUint GetSendFileCnt(){
		return this->m_nBackupFileCnt;
	};
	inline SMPVoid SetSendFileCnt(IN SMPUint nFileCnt ){
		this->m_nBackupFileCnt =nFileCnt;
	};

	inline PSTSENDBACKUPLIST GetCurrentSendFile(){
		return this->m_pstCurrentSendFileInfo;
	};
	inline SMPVoid SetCurrentSendFile(IN PSTSENDBACKUPLIST pFileInfo ){
		this->m_pstCurrentSendFileInfo =pFileInfo;
	};

	inline SMPUint64 GetUploadedFileSize(){
		return this->m_nUploadedFileSize;
	};
	inline SMPVoid SetUploadedFileSize(IN SMPUint32 nUploadedFileSize ){
		this->m_nUploadedFileSize = (SMPUint64)nUploadedFileSize;
	};

	inline SMPInt GetContentDuration(){
		return this->m_psznContentDuration;	
	};
	inline SMPVoid SetContentDuration(IN SMPInt nContentDuration){
		this->m_psznContentDuration = nContentDuration;
	};

	inline SMPChar* GetDataBasePath(){
		return this->m_pDataBasePath;	
	};
	
	inline SMPUint GetCurrentFileNum(){
		return this->m_nCurrentBackupFileNum;	
	};
	inline SMPVoid SetNextFileNum(){
		this->m_nCurrentBackupFileNum = this->m_nCurrentBackupFileNum + 1;
		m_nBackupFileCnt = m_nBackupFileCnt - m_nCurrentBackupFileNum;
	};
	inline SMPBool GetCancelStatus(){
		return this->m_bCancelFlag;	
	};

        inline SMPInt GetErrno(){
		return this->m_nBackupErrno;
	};

	inline SMPVoid SetErrno(IN SMPInt Errno){
		this->m_nBackupErrno = Errno;
	};

private:
	static AutoBackup* m_pAutoBackupInstance;
	eAUTOBACKUP_STATE m_eAutoBackupState;
	eAUTOBACKUP_STATE m_ePreAutoBackupState;
	void (*m_pUIEventCallback)(eAUTOBACKUP_EVENT, SMPUint, SMPUint);
	
	SMPString* m_pszTitle;			/*Title of the create object*/

	SMPString* m_pszDate;			/* Date of the create object */

	SMPString* m_pszContentSize;		/* Content Size of the create object */

	SMPString* m_pszObjectType;		/* "IMAGE" "VIDEO"*/
	
	SMPString* m_pszMimeType;		/*Mime type of the object to be created */

	SMPString* m_psz4thField;

	SMPString* m_pszImportUri;		/*Import Uri Generated for the creat object */

	SMPString* m_pszObjectId;		/*Created object Id */

	SMPString* m_pszParentId;

	SMPString* m_pszTargetUdn;		/* AutoBackup Target Server Udn */

	SMPString* m_pszTargetMacAddr;	/* Wake on Lan Target MacAddress */

	SMPInt m_nBackupErrno;
	
	SMPInt m_nConnectionID;

	SMPInt m_nCommandID;

	SMPInt m_nBackupFileCnt;

	SMPUint m_nCurrentBackupFileNum;

	SMPInt m_nIsMscpStarted;

	SMPInt m_nIsSMPStarted;

        SMPInt m_nIsSMPHTTPStarted;

	SMPInt m_nFileOverwrite;

	SMPUint m_nConnectRetryCnt;

	SMPInt m_psznContentDuration;

	SMPBool	m_bCancelFlag;
    

        SMPBool	m_bPauseFlag;


	SMPChar* m_pBackupDir;

	SMPChar* m_pDataBasePath;

	PSTSENDBACKUPLIST m_pstBackupList;

	PSTSENDBACKUPLIST m_pstCurrentSendFileInfo;
	
public:
	
	SMPUint64 m_nTotalSize;
	SMPUint64 m_nSentSize;
	SMPUint64 m_nUploadedFileSize;
	SMPUint m_nMidtermSize;

	HSMPMutex m_Lock;

};

#endif //_AUTOBACKUP_MANAGER_H
