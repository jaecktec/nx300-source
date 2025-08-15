#ifndef __DMSAPPMAIN_H__
#define __DMSAPPMAIN_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef SMPVoid (*FnHttpConnectionCallback)( IN SMPInt profileId, IN SMPInt ConnectionID );

typedef struct
{
	SMPChar* pMediaDBPath; // Eg: "../../deployment/linux/User/DLNA/DMS/media.db"
	SMPChar* pTempThumbnaiDir; // Here the temp files created for thumbnail will be kept.
	SMPChar* pSharedMediaFolder; // The folder where all the media
	SMPChar* pProfileDescPath; // The folder where all the media
	SMPInt HTTPPort; // The Port number of HTTP Server
}DMSConfig;

/**
	Addtional Feature
	initialize ACL
	add by jaekyung on 2012/07/13
*/
typedef enum
{
	DMS_ACL_MODE_ALL_PERMIT=0, //Permit all CP
	DMS_ACL_MODE_NO_NEW_CP_PERMIT, //Not USed ??
	DMS_ACL_MODE_REJECT_AND_PERMIT, //Reject and then allow [depends on application callback],
	DMS_ACL_MODE_TURNOFF, //TURNOFF
	DMS_ACL_MODE_UNKNOWN //UNKNOWN initial Value
} DMSAclMode; //SMPAclMode

//Apply ACL for DMS.. add by jaekyung on 2012/07/13
typedef enum _ACCESS_CONTROL_STATE
{
	UI_ACL_IDLE,
	UI_ACL_COMFIRM
} ACCESS_CONTROL_STATE;

SMPBool DMSAppInitialize(SMPUint* DMSConnectionID,DMSConfig* pConfig);

SMPVoid DMSAppTerminate();

SMPBool DMSAppStopTimerThread();

SMPBool DMSAppStart( DMSAclMode mode );

SMPBool DMSAppStop();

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

SMPVoid DMSDeleteMediaDB(SMPChar* szDBPath);

// edward 2012.08.21 merge from D3
/**
	Addtional Feature
	Send Alive Packet only one time via All NICs
	add by jaekyung on 2012/05/25
*/
SMPBool DMSAppSendAliveTemporary();

/**
	Addtional Feature
	initialize ACL
	add by jaekyung on 2012/07/13
*/
SMPBool DmsAppACLInitialize();
SMPBool DmsAppACLTerminate();
SMPBool DmsAppACLSetMode(DMSAclMode aclMode);
SMPBool	DmsAppACLAddDevNameFilterRule(SMPChar* pattern , SMPInt b_include, SMPChar* reject_chars );
SMPBool	DmsAppACLAddEntry(IN SMPInt acl_type,IN SMPChar* mac_addr );

#ifdef __cplusplus
	}
#endif

#endif

