
#ifndef __DLNA_INTERFACE_H__
#define __DLNA_INTERFACE_H__

#include "stdio.h"

// edward 2012.08.07 code fix for porting from D3 to linux
#if defined(_VXWORKS)
	#include "DataType.h"
#elif defined(_LINUX)

#endif	// _VXWORKS : _LINUX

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
#define SUPPORT_ONE_MOBILELINK

// Support for only one device.
#define ACCEPT_USERCONFIRM_ALL_EVENT		0x0000FFFF
#define ACCEPT_USERCONFIRM_YES_EVENT		0x00000001
#define ACCEPT_USERCONFIRM_NO_EVENT		    0x00000002

/* Add Selective Push Function */
#define USE_FEATURE_SELECTIVE_PUSH

#if defined(_USE_TFS4_FILE_SYSTEM_) || (defined(_USE_FMEDIA_FILE_SYSTEM_) && defined( _FILE_SYSTEM_TFS4_))
#define DLNA_UPNP_CONFIG_FILE_PATH     "/b/config/UPnPConfig.xml"
#define DLNA_MRCP_XML_FILE_PATH          "/b/config/DMC/MRCP/xml"
#define DLNA_DMS_XML_PATH                      "/b/config/DMS/xml"
#define DLNA_DMS_DEVICE_DESCRIPTION_PATH "/b/config/DMS/xml/DeviceDescription.xml"
#else
// edward 2012.08.07 code fix for porting from D3 to linux
	#if defined(_VXWORKS)
		#define DLNA_UPNP_CONFIG_FILE_PATH     "/ext/sd0/config/UPnPConfig.xml"
		#define DLNA_MRCP_XML_FILE_PATH          "/ext/sd0/config/DMC/MRCP/xml"
		#define DLNA_DMS_XML_PATH                      "/ext/sd0/config/DMS/xml"
		#define DLNA_DMS_DEVICE_DESCRIPTION_PATH "/ext/sd0/config/DMS/xml/DeviceDescription.xml"
	#elif defined(_LINUX)
		#define DLNA_UPNP_CONFIG_FILE_PATH     		"/mnt/mmc/config/UPnPConfig.xml"
		#define DLNA_MRCP_XML_FILE_PATH          	"/mnt/mmc/config/DMC/MRCP/xml"
		#define DLNA_DMS_XML_PATH                   "/mnt/mmc/config/DMS/xml"
		#define DLNA_DMS_DEVICE_DESCRIPTION_PATH 	"/mnt/mmc/config/DMS/xml/DeviceDescription.xml"
	#endif	// _VXWORKS : _LINUX
#endif

//--------------------------------------------------------------------
// Structure Definition
//--------------------------------------------------------------------
/*MRCP */
typedef struct stDmrInfo
{
	unsigned int deviceID;
	char deviceName[MAX_DEVICE_NAME_LENGTH];
	char deviceUDN[MAX_DEVICE_UDN_LENGTH];
}DLNA_DMR_T;

/*MSCP */
typedef struct stDmsInfo
{
	unsigned int deviceID;
	unsigned int deviceType;	// PC or DLNA Device
	unsigned int sysoff; // add AutoBackup System off option
	unsigned int overwrite; // add AutoBackup FileOverwrite
	char deviceName[MAX_DEVICE_NAME_LENGTH];
	char deviceUDN[MAX_DEVICE_UDN_LENGTH];
	char deviceMacAddress[MAX_DEVICE_MACADDR_LENGTH]; // add AutoBackup Target Set argument
}DLNA_DMS_T;

// added for H500
#if 1
typedef struct stMetadata
{
    char *objectID;             // contents ID, ex) 3$6
    char *parentID;             // Parents ID, ex) 10
    char *contentTitle;         // Contents Name, ex) HDV_0010
    char *contentType;          // Contents Type, ex) 3
    char *contentMimetype;      // MimeType, ex) video/mp4
    unsigned int  contentDuration;      // Duration, ex) 0:52:07 -> 0052007
    char *contentSize;          // Size, ex) 92372992
	// add for autobackup
    char *date;             // contents date, ex) 2011-03-11
    char *uri;             // contents uri, ex)
    char *contentclass;         // Contents class, ex)
    char *dlnaProfile;          // Contents dlnaprofile, ex)
}DLNA_CONTENT_META_T;
#endif


/* Device Information Structure */
typedef struct DeviceInfo
{
	char *Name;
	char *UDN;
	char *IP;
	char *Manufacturer;
	char *ModelName;
	char *ModelNumber;
}DEVICE_INFOMATION_T;

struct filetypeinfo
{
	unsigned char *list;
	int list_size;
	int type_offset;
	int files_count;
};

struct filetypelist {
	struct filetypeinfo vfile_list;
	struct filetypeinfo pfile_list;
};


typedef enum
{
	DLNA_ACL_MODE_ALL_PERMIT=0, //Permit all CP
	DLNA_ACL_MODE_NO_NEW_CP_PERMIT, //Not USed ??
	DLNA_ACL_MODE_REJECT_AND_PERMIT, //Reject and then allow [depends on application callback],
	DLNA_ACL_MODE_TURNOFF, //TURNOFF
	DLNA_ACL_MODE_UNKNOWN //UNKNOWN initial Value
} DLNATvLinkAclMode; //SMPAclMode

typedef enum
{
	MODE_NONE = 0,
	MODE_TVLINK,
	MODE_SMARTPHONELINK,
#if defined( USE_FEATURE_SELECTIVE_PUSH )
    MODE_SELECTIVE_PUSH,
#endif
	MODE_RVF,
	MODE_PCBACKUP
} ALL_SHARE_MODE;

typedef enum
{
	/* SMPGetContentURI() */
	DERR_NO_ERR =0,
	DERR_GET_IP_FAIL = 801,
	DERR_OPEN_DB_FAIL = 802,
	DERR_NO_DB = 803,
	DERR_GET_CONTENT_ID_FAIL = 804,
	DERR_GET_DB_ELEMENT_FAIL = 805,
	DERR_WRONG_DB_ELEMENT_VALUE = 806,

} API_ERROR_CODE;

#define _CALL
#ifdef _CALL

// Events who is sent to UI from DLNA
typedef enum
{
	/* -1 */ ERR_UNKNOWN = -1,
	/*  0 */ ERR_MRCP_INVALID_RESPONSE = 0,
	/*  1 */ ERR_MRCP_RENDERER_DISCONNECT,
	/*  2 */ ERR_MRCP_AP_DISCONNECT,
	/*  3 */ ERR_DMS_INTERNAL_ERROR ,
	/*  4 */ EVT_DMS_COMPLETE,
	/*  5 */ EVT_DMS_DB_START,
	/*  6 */ EVT_DMS_DB_COMPLETE,
// edward 2012.08.21 merge from D3
	/*  7 */ EVT_DMS_TV_CONNECTION_REQUEST, //Modified by dwheo_20120521 TvLink New Concept.
	/*  8 */ EVT_DMS_UNSUBSCRIBE_FROM_PEER, //add by jaekyung for Mobile link exit when Iphone send unsubscribe
	/*  9 */ EVT_DMS_SPL_STARTED,
	/* 10 */ EVT_DMS_SPL_NFC_STARTED,

	/* 15 */ EVT_MRCP_REFRESH_DMR_LIST = 15,
	/* 16 */ EVT_MRCP_SELECTED_DMR_BYEBYE,
	/* 17 */ EVT_MRCP_PLAY_STARTED,
	/* 18 */ EVT_MRCP_PLAY_PAUSED,
	/* 19 */ EVT_MRCP_PLAY_RESUMED,
	/* 20 */ EVT_MRCP_PLAY_COMPLETE,
	/* 21 */ EVT_MRCP_PLAY_STOP,

	/* 30 */ EVT_MSCP_AUTOBACKUP_REFRESH_SERVER_LIST = 30,
	/* 31 */ EVT_MSCP_AUTOBACKUP_SELECTED_TARGET_BYEBYE,
	/* 32 */ EVT_MSCP_AUTOBACKUP_BYEBYE_SERVER,
	/* 33 */ EVT_MSCP_AUTOBACKUP_ERROR,
	/* 34 */ EVT_MSCP_AUTOBACKUP_STARTED,
	/* 35 */ EVT_MSCP_AUTOBACKUP_FOUND_SERVER,
	/* 36 */ EVT_MSCP_AUTOBACKUP_FOUND_TARGET,
	/* 37 */ EVT_MSCP_AUTOBACKUP_CONNECTED_SERVER,
	/* 38 */ EVT_MSCP_AUTOBACKUP_PREPARED_SEND,
	/* 39 */ EVT_MSCP_AUTOBACKUP_FILESEND_READY,
	/* 40 */ EVT_MSCP_AUTOBACKUP_FILESEND_PROGRESS,
	/* 41 */ EVT_MSCP_AUTOBACKUP_FILESEND_FLAGSET,
	/* 42 */ EVT_MSCP_AUTOBACKUP_COMPLETE_SEND,
	/* 43 */ EVT_MSCP_AUTOBACKUP_CANCELED,
	/* 44 */ EVT_MSCP_AUTOBACKUP_CONNECT_RETRY,
	/* 45 */ EVT_MSCP_AUTOBACKUP_PAUSED,

	/* 50 */ EVT_RVF_INITIALIZED = 50,
	/* 51 */ EVT_RVF_STARTED,
	/* 52 */ EVT_RVF_NFC_STARTED,
	/* 53 */ EVT_RVF_VIEWERFOUND,            //arg2 = NULL, arg3 =NULL
	/* 54 */ EVT_RVF_BYEBYE,
	/* 55 */ EVT_RVF_COMPLETE,

#if defined( USE_FEATURE_SELECTIVE_PUSH )
	/* 60 */ EVT_DMS_SPL_SELECTIVE_PUSH_SVR_START_FAIL = 60,
	/* 61 */ EVT_DMS_SPL_SELECTIVE_PUSH_APP_STARTED,
	/* 62 */ EVT_DMS_SPL_SELECTIVE_PUSH_NFC_STARTED,
	/* 63 */ EVT_DMS_SPL_SELECTIVE_PUSH_APP_CLOSE,
	/* 64 */ EVT_DMS_SPL_SELECTIVE_PUSH_SEND_FILE_COMPELETED,
	/* 65 */ EVT_DMS_SPL_SELECTIVE_PUSH_SEND_PROCESS,
	/* 66 */ EVT_DMS_SPL_SELECTIVE_PUSH_SEND_FAIL,
	/* 67 */ EVT_DMS_SPL_SELECTIVE_PUSH_CLIENT_MEMORY_FULL,
#endif

    EVT_CALLBACK_MAX
}
SMP_CALLBACK_EVENT;

typedef void (*pSMPCallback) (SMP_CALLBACK_EVENT event, char *data1, int data2);

#endif

#ifdef __cplusplus
extern "C" {
#endif



//--------------------------------------------------------------------
// for DMS APis
//--------------------------------------------------------------------
bool DlnaTVLinkStart(IN pSMPCallback pCallback, IN char *pDirs,IN DLNATvLinkAclMode E_AclMode);
bool DlnaTVLinkTerminate(void);
bool DlnaDmsGetFriendlyName(OUT char** pFriendlyName);
bool DlnaDmsSetFriendlyName(IN char* pFriendlyName);


/*	2013.02.19	dw.kwon	파생 모델 처리	*/
bool DlnaSetModelName(IN const char *pModelName);

bool DlnaDmsCancel(void);
#if !defined(_VXWORKS) && !defined(_LINUX)
bool DlnaDmsGetThumbBuffer(IN const char* pFilePath, IN int nThumbWidth, IN int nThumbHeight, OUT char** pBuffer, OUT unsigned int *nSize);
#endif

//--------------------------------------------------------------------
// for FileShare APis
//--------------------------------------------------------------------
bool DlnaSmartphoneLinkStart(IN pSMPCallback pCallback, IN char *pDirs, IN char **pSelected, IN unsigned long IPAddr);
bool DlnaSmartphoneLinkTerminate(void);

// Support for only one device
#ifdef SUPPORT_ONE_MOBILELINK
	unsigned int DlnaSPLWaitingUserStartEvent( unsigned int* a_EventFlag );
	unsigned int DlnaSPLSendUserStartEvent( IN bool IsConfirm );
#endif

/* ENABLE_ACL define Enable */
#if !defined(ENABLE_ACL)
    // edward 2012.08.21 merge from D3 <<
    //Modified by dwheo_20120521 TvLink New Concept. _start
    #define MAX_TVLINK_CONNECTED_DEVICE_NAME_LENGTH	128
    #define MAX_TVLINK_CONNECTED_DEVICE_COUNT	10

    #define TYPE_TVCONNECTNONE           0
    #define TYPE_TVCONNECTALLOWED        1
    #define TYPE_TVCONNECTNOTALLOWED     2

    typedef struct ConnectedTvDeviceInfo
    {
    	char UseAgent[MAX_TVLINK_CONNECTED_DEVICE_NAME_LENGTH];
    	char MacAddress[18];
        int  Type;
    } tConnectedTvDeviceInfo;

    typedef struct TvLinkDevice
    {
        tConnectedTvDeviceInfo TvLinkConnectedDeviceList[MAX_TVLINK_CONNECTED_DEVICE_COUNT];
    } tTvLinkDevice;
    // edward 2012.08.22 merge from D3
    extern tTvLinkDevice			m_TvLinkDevice;

bool FindConnectedTvLinkDeviceFromList(const char* UserAgent, const char* MacAddr);
bool AddConnectedTvLinkDeviceToList(const char* UserAgent, const char* MacAddr);
bool UpdateConnectTypeToList(const char* MacAddr, bool updateType);
int GetTypeTvLinkDeviceFromList(const char* UserAgent, const char* MacAddr);
#endif

bool DlnaTVLinkSetConnectionState(bool resultEvent, char* macAddr);

//Modified by dwheo_20120521 TvLink New Concept. _ended
// edward 2012.08.21 merge from D3 >>
//--------------------------------------------------------------------
// for MRCP APis
//--------------------------------------------------------------------
bool DlnaMrcpStart(IN pSMPCallback pCallback, IN char *pDirs);
bool DlnaMrcpTerminate(void);
bool DlnaMrcpGetDmrList(OUT unsigned int *pNumOfDmr, OUT DLNA_DMR_T **pDmrList);
bool DlnaMrcpSetDmr(IN unsigned int deviceID, IN char *pDeviceUDN);
bool DlnaMrcpPlayFile(IN char *pFilePath);
bool DlnaMrcpPauseFile(void);
bool DlnaMrcpResumeFile(void);
bool DlnaMrcpStopFile(void);
bool DlnaMrcpSeekFile(int currPos);
bool DlnaMrcpGetPositionInfo(void);

//--------------------------------------------------------------------
// for MSCP AutoBackup APis
//--------------------------------------------------------------------
bool DlnaMscpAutoBackupGetPCInfo(OUT char** pFriendlyName, OUT char** pUDN ); //in VXWORKS
bool DlnaMscpAutobackupInvalidatePCInfo(void);
bool DlnaMscpAutoBackupStart(IN pSMPCallback pCallback, IN char *pDirs);
bool DlnaMscpAutoBackupTerminate(void);
bool DlnaMscpAutoBackupGetDmsList(OUT unsigned int *pNumOfDms, OUT DLNA_DMS_T **pDmsList);
bool DlnaMscpAutoBackupSaveServerInfo(int index);
bool DlnaMscpAutoBackupCancel(void);
bool DlnaMscpAutoBackupConnect(IN  int nSysOnOff,IN  int nOverwrite);
bool DlnaMscpAutoBackupComplete(IN  int nSysOnOff);
bool DlnaMscpAutoBackupSearchTarget(IN DLNA_DMS_T* pstTargetInfo);
//bool DlnaMscpAutoBackupSearchServer(void);
bool DlnaMscpAutoBackupPrepare(void);
bool DlnaMscpAutoBackupGetObject(void);
//bool DlnaMscpAutoBackupCreateObject(void);
//bool DlnaMscpAutoBackupBrowse(void);
bool DlnaMscpAutoBackupFileUpload(void);
bool DlnaMscpAutoBackupPause(void);
bool DlnaMscpAutoBackupResume(void);
bool DlnaMscpAutoBackupRemoveDB(void);
bool DlnaMscpAutoBackupDeletePCInfo(void);

API_ERROR_CODE DlnaGetContentUri(IN char* pFilePath, OUT char** pContentURI);
char* __GetMyIP(void);
API_ERROR_CODE SMPGetMetadataFromDB(IN char* pFilePath, OUT DLNA_CONTENT_META_T* pContentMetaInfo);	// added for H500

bool SMPDeleteItemInDB(IN char* pFilePath, IN char* pConfigFilePath); 	// added for H500

// edward 2012.08.07 code fix for porting from D3 to linux
#if defined(_VXWORKS)
	void* DlnaDmsStartThread(void *arg1, void *arg2);
#elif defined(_LINUX)
	void* DlnaDmsStartThread(void *arg1);
#endif	// _VXWORKS : _LINUX

bool DmsSendEventToUI(IN SMP_CALLBACK_EVENT eEvent, IN int param1, IN int param2 ); //send Event to UI

ALL_SHARE_MODE GetAllShareMode(void);
void SetAllShareMode(ALL_SHARE_MODE mode);

#if defined(_LINUX)
/* Mobile Link Select Image Path Get/Set Function Add */
void SetSelectImagePath( int pSelect );
int GetSelectImagePath();

/* TV Link ACL Mode Set */
void SetACLMode( DLNATvLinkAclMode mode );
DLNATvLinkAclMode GetACLMode();
#endif

// edward 2012.08.21 merge from D3
bool DlnaTVLinkSendAlive(void);

#if defined( USE_FEATURE_SELECTIVE_PUSH )
bool DlnaSelectivePush_ServerStart( IN pSMPCallback pCallback, IN char *pDirs );
bool DlnaSelectivePush_Close(IN char *FilePath);
bool DlnaSelectivePush_Terminate( void );
bool DlnaSelectivePush_SendFile(IN char *FilePath);
unsigned int DlnaSelectivePush_WaitingUserStartEvent( unsigned int* a_EventFlag );
unsigned int DlnaSelectivePush_SendUserStartEvent( IN bool IsConfirm );
bool SelectivePushSendEventToUI(IN SMP_CALLBACK_EVENT eEvent, IN int param1, IN int param2 );
#endif





//Mode Server 
typedef enum
{
	MODE_SERVER_NONE = 0,
	MODE_SERVER_SMARTPHONELINK,
	MODE_SERVER_RVF,
	MODE_SERVER_AUTO_SHARE,
  	MODE_SERVER_SELECTIVE_PUSH,
  	MODE_SERVER_GROUP_SHARE
} eNETWORK_SERVER_MODE;


typedef enum eModeServerControlEvent
{
	eEVENT_NONE = 0,

	eEVENT_NEW_DEVICE,       // Smartphone app이 연결 될 경우..

	eEVENT_INTERNAL_ERROR

}eMODE_SERVER_EVENT;


typedef void  (*pModeServerCallback)( eMODE_SERVER_EVENT event, char *data1, int data2);

void ModeServerStart(IN pModeServerCallback pCallback, IN eNETWORK_SERVER_MODE currentMode);
void ModeServerTerminate();

#ifdef __cplusplus
}
#endif

#endif //__DLNA_INTERFACE_H__

